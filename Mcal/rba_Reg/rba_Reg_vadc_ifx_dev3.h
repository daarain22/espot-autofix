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

#ifndef RBA_VADC_IFX_DEV3_H
#define RBA_VADC_IFX_DEV3_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_VADC_UL(x) x##UL

#define RBA_REG_VADC_NUM_CHL    (8)
#define RBA_REG_VADC_NUM_RSLT    (16)
#define RBA_REG_VADC_NUM_REQST    (8)
#define RBA_REG_VADC_NUM_UNIT    (8)

/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module VADC on TC27xA
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 GxARBCFG;
    volatile uint32 GxARBPR;
    volatile uint32 GxCHASS;
    volatile uint32 RESERVED0[5];
    volatile uint32 GxICLASS0;
    volatile uint32 GxICLASS1;
    volatile uint32 RESERVED1[2];
    volatile uint32 GxALIAS;
    volatile uint32 RESERVED2[1];
    volatile uint32 GxBOUND;
    volatile uint32 RESERVED3[1];
    volatile uint32 GxSYNCTR;
    volatile uint32 RESERVED4[1];
    volatile uint32 GxBFL;
    volatile uint32 GxBFLS;
    volatile uint32 GxBFLC;
    volatile uint32 RESERVED5[11];
    volatile uint32 GxQCTRL0;
    volatile uint32 GxQMR0;
    volatile uint32 GxQSR0;
    volatile uint32 GxQ0R0;
    volatile uint32 GxQBUR0_QINR0;
    volatile uint32 RESERVED6[3];
    volatile uint32 GxASCTRL;
    volatile uint32 GxASMR;
    volatile uint32 GxASSEL;
    volatile uint32 GxASPND;
    volatile uint32 RESERVED7[20];
    volatile uint32 GxCEFLAG;
    volatile uint32 GxREFLAG;
    volatile uint32 GxSEFLAG;
    volatile uint32 RESERVED8[1];
    volatile uint32 GxCEFCLR;
    volatile uint32 GxREFCLR;
    volatile uint32 GxSEFCLR;
    volatile uint32 RESERVED9[1];
    volatile uint32 GxCEVNP0;
    volatile uint32 RESERVED10[3];
    volatile uint32 GxREVNP0;
    volatile uint32 GxREVNP1;
    volatile uint32 RESERVED11[2];
    volatile uint32 GxSEVNP;
    volatile uint32 RESERVED12[1];
    volatile uint32 GxSRACT;
    volatile uint32 RESERVED13[9];
    volatile uint32 GxEMUXCTR;
    volatile uint32 RESERVED14[1];
    volatile uint32 GxVFR;
    volatile uint32 RESERVED15[1];
    volatile uint32 GxCHCTR[RBA_REG_VADC_NUM_CHL];
    volatile uint32 RESERVED16[24];
    volatile uint32 GxRCR[RBA_REG_VADC_NUM_RSLT];
    volatile uint32 RESERVED17[16];
    volatile uint32 GxRES[RBA_REG_VADC_NUM_RSLT];
    volatile uint32 RESERVED18[16];
    volatile uint32 GxRESD[RBA_REG_VADC_NUM_RSLT];
    volatile uint32 RESERVED19[48];
} rba_Reg_VADC_Unit_tst;

typedef struct
{
    volatile uint32 CLC;                                             //[0xF0020000] : Clock Control Register
    volatile uint32 RESERVED0[1];                                    //[0xF0020004...0xF0020007] : reserved space
    volatile uint32 ID;                                              //[0xF0020008] : Module Identification Register
    volatile uint32 RESERVED1[7];                                    //[0xF002000C...0xF0020027] : reserved space
    volatile uint32 OCS;                                             //[0xF0020028] : OCDS Control and Status Register
    volatile uint32 KRSTCLR;                                         //[0xF002002C] : Kernel Reset Status Clear Register
    volatile uint32 KRST1;                                           //[0xF0020030] : Kernel Reset Register 1
    volatile uint32 KRST0;                                           //[0xF0020034] : Kernel Reset Register 0
    volatile uint32 RESERVED2[1];                                    //[0xF0020038...0xF002003B] : reserved space
    volatile uint32 ACCEN0;                                          //[0xF002003C] : Access Enable Register 0
    volatile uint32 RESERVED3[16];                                   //[0xF0020040...0xF002007F] : reserved space
    volatile uint32 GLOBCFG;                                         //[0xF0020080] : Global Configuration Register
    volatile uint32 RESERVED4[1];                                    //[0xF0020084...0xF0020087] : reserved space
    volatile uint32 ACCPROT0;                                        //[0xF0020088] : Access Protection Register
    volatile uint32 ACCPROT1;                                        //[0xF002008C] : Access Protection Register
    volatile uint32 RESERVED5[4];                                    //[0xF0020090...0xF002009F] : reserved space
    volatile uint32 GLOBICLASS0;                                     //[0xF00200A0] : Input Class Register 0, Global
    volatile uint32 GLOBICLASS1;                                     //[0xF00200A4] : Input Class Register 1, Global
    volatile uint32 RESERVED6[4];                                    //[0xF00200A8...0xF00200B7] : reserved space
    volatile uint32 GLOBBOUND;                                       //[0xF00200B8] : Global Boundary Select Register
    volatile uint32 RESERVED7[9];                                    //[0xF00200BC...0xF00200DF] : reserved space
    volatile uint32 GLOBEFLAG;                                       //[0xF00200E0] : Global Event Flag Register
    volatile uint32 RESERVED8[23];                                   //[0xF00200E4...0xF002013F] : reserved space
    volatile uint32 GLOBEVNP;                                        //[0xF0020140] : Global Event Node Pointer Register
    volatile uint32 RESERVED9[7];                                    //[0xF0020144...0xF002015F] : reserved space
    volatile uint32 GLOBTF;                                          //[0xF0020160] : Global Test Functions Register
    volatile uint32 RESERVED10[7];                                   //[0xF0020164...0xF002017F] : reserved space
    volatile uint32 BRSSEL[RBA_REG_VADC_NUM_REQST];                  //[0xF0020180...0xF002019C] : Background Request Source Channel Select Register, Group 0
    volatile uint32 RESERVED11[8];                                   //[0xF00201A0...0xF00201BF] : reserved space
    volatile uint32 BRSPND[RBA_REG_VADC_NUM_REQST];                  //[0xF00201C0...0xF00201DC] : Background Request Source Pending Register, Group 0
    volatile uint32 RESERVED12[8];                                   //[0xF00201E0...0xF00201FF] : reserved space
    volatile uint32 BRSCTRL;                                         //[0xF0020200] : Background Request Source Control Register
    volatile uint32 BRSMR;                                           //[0xF0020204] : Background Request Source Mode Register
    volatile uint32 RESERVED13[30];                                  //[0xF0020208...0xF002027F] : reserved space
    volatile uint32 GLOBRCR;                                         //[0xF0020280] : Global Result Control Register
    volatile uint32 RESERVED14[31];                                  //[0xF0020284...0xF00202FF] : reserved space
    volatile uint32 GLOBRES;                                         //[0xF0020300] : Global Result Register
    volatile uint32 RESERVED15[31];                                  //[0xF0020304...0xF002037F] : reserved space
    volatile uint32 GLOBRESD;                                        //[0xF0020380] : Global Result Register, Debug
    volatile uint32 RESERVED16[27];                                  //[0xF0020384...0xF00203EF] : reserved space
    volatile uint32 EMUXSEL;                                         //[0xF00203F0] : External Multiplexer Select Register
    volatile uint32 RESERVED17[35];                                  //[0xF00203F4...0xF002047F] : reserved space
} rba_Reg_VADC_Cmn_tst;

typedef struct
{
    rba_Reg_VADC_Cmn_tst           CMN;
    rba_Reg_VADC_Unit_tst          UNIT[RBA_REG_VADC_NUM_UNIT];
} rba_Reg_VADC_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_VADC_tst VADC            RBA_REG_ATTR_MEM_BSS_SECTION;
#define GxQINR0 GxQBUR0_QINR0
#define GxQBUR0 GxQBUR0_QINR0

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

/* RBA_REG_VADC_CLC_DISR (rw) */
#define RBA_REG_VADC_CLC_DISR_POS                                          RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_CLC_DISR_LEN                                          RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_CLC_DISS (r) */
#define RBA_REG_VADC_CLC_DISS_POS                                          RBA_REG_VADC_UL(1)
#define RBA_REG_VADC_CLC_DISS_LEN                                          RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_CLC_EDIS (rw) */
#define RBA_REG_VADC_CLC_EDIS_POS                                          RBA_REG_VADC_UL(3)
#define RBA_REG_VADC_CLC_EDIS_LEN                                          RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ID_MODREV (r) */
#define RBA_REG_VADC_ID_MODREV_POS                                         RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_ID_MODREV_LEN                                         RBA_REG_VADC_UL(8)

/* RBA_REG_VADC_ID_MODTYPE (r) */
#define RBA_REG_VADC_ID_MODTYPE_POS                                        RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_ID_MODTYPE_LEN                                        RBA_REG_VADC_UL(8)

/* RBA_REG_VADC_ID_MODNUMBER (r) */
#define RBA_REG_VADC_ID_MODNUMBER_POS                                      RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_ID_MODNUMBER_LEN                                      RBA_REG_VADC_UL(16)

/* RBA_REG_VADC_OCS_TGS (rw) */
#define RBA_REG_VADC_OCS_TGS_POS                                           RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_OCS_TGS_LEN                                           RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_OCS_TGB (rw) */
#define RBA_REG_VADC_OCS_TGB_POS                                           RBA_REG_VADC_UL(2)
#define RBA_REG_VADC_OCS_TGB_LEN                                           RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_OCS_TG_P (w) */
#define RBA_REG_VADC_OCS_TG_P_POS                                          RBA_REG_VADC_UL(3)
#define RBA_REG_VADC_OCS_TG_P_LEN                                          RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_OCS_SUS (rw) */
#define RBA_REG_VADC_OCS_SUS_POS                                           RBA_REG_VADC_UL(24)
#define RBA_REG_VADC_OCS_SUS_LEN                                           RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_OCS_SUS_P (w) */
#define RBA_REG_VADC_OCS_SUS_P_POS                                         RBA_REG_VADC_UL(28)
#define RBA_REG_VADC_OCS_SUS_P_LEN                                         RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_OCS_SUSSTA (rh) */
#define RBA_REG_VADC_OCS_SUSSTA_POS                                        RBA_REG_VADC_UL(29)
#define RBA_REG_VADC_OCS_SUSSTA_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_KRSTCLR_CLR (w) */
#define RBA_REG_VADC_KRSTCLR_CLR_POS                                       RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_KRSTCLR_CLR_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_KRST1_RST (rwh) */
#define RBA_REG_VADC_KRST1_RST_POS                                         RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_KRST1_RST_LEN                                         RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_KRST0_RST (rwh) */
#define RBA_REG_VADC_KRST0_RST_POS                                         RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_KRST0_RST_LEN                                         RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_KRST0_RSTSTAT (rh) */
#define RBA_REG_VADC_KRST0_RSTSTAT_POS                                     RBA_REG_VADC_UL(1)
#define RBA_REG_VADC_KRST0_RSTSTAT_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN0 (rw) */
#define RBA_REG_VADC_ACCEN0_EN0_POS                                        RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_ACCEN0_EN0_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN1 (rw) */
#define RBA_REG_VADC_ACCEN0_EN1_POS                                        RBA_REG_VADC_UL(1)
#define RBA_REG_VADC_ACCEN0_EN1_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN2 (rw) */
#define RBA_REG_VADC_ACCEN0_EN2_POS                                        RBA_REG_VADC_UL(2)
#define RBA_REG_VADC_ACCEN0_EN2_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN3 (rw) */
#define RBA_REG_VADC_ACCEN0_EN3_POS                                        RBA_REG_VADC_UL(3)
#define RBA_REG_VADC_ACCEN0_EN3_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN4 (rw) */
#define RBA_REG_VADC_ACCEN0_EN4_POS                                        RBA_REG_VADC_UL(4)
#define RBA_REG_VADC_ACCEN0_EN4_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN5 (rw) */
#define RBA_REG_VADC_ACCEN0_EN5_POS                                        RBA_REG_VADC_UL(5)
#define RBA_REG_VADC_ACCEN0_EN5_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN6 (rw) */
#define RBA_REG_VADC_ACCEN0_EN6_POS                                        RBA_REG_VADC_UL(6)
#define RBA_REG_VADC_ACCEN0_EN6_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN7 (rw) */
#define RBA_REG_VADC_ACCEN0_EN7_POS                                        RBA_REG_VADC_UL(7)
#define RBA_REG_VADC_ACCEN0_EN7_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN8 (rw) */
#define RBA_REG_VADC_ACCEN0_EN8_POS                                        RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_ACCEN0_EN8_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN9 (rw) */
#define RBA_REG_VADC_ACCEN0_EN9_POS                                        RBA_REG_VADC_UL(9)
#define RBA_REG_VADC_ACCEN0_EN9_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN10 (rw) */
#define RBA_REG_VADC_ACCEN0_EN10_POS                                       RBA_REG_VADC_UL(10)
#define RBA_REG_VADC_ACCEN0_EN10_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN11 (rw) */
#define RBA_REG_VADC_ACCEN0_EN11_POS                                       RBA_REG_VADC_UL(11)
#define RBA_REG_VADC_ACCEN0_EN11_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN12 (rw) */
#define RBA_REG_VADC_ACCEN0_EN12_POS                                       RBA_REG_VADC_UL(12)
#define RBA_REG_VADC_ACCEN0_EN12_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN13 (rw) */
#define RBA_REG_VADC_ACCEN0_EN13_POS                                       RBA_REG_VADC_UL(13)
#define RBA_REG_VADC_ACCEN0_EN13_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN14 (rw) */
#define RBA_REG_VADC_ACCEN0_EN14_POS                                       RBA_REG_VADC_UL(14)
#define RBA_REG_VADC_ACCEN0_EN14_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN15 (rw) */
#define RBA_REG_VADC_ACCEN0_EN15_POS                                       RBA_REG_VADC_UL(15)
#define RBA_REG_VADC_ACCEN0_EN15_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN16 (rw) */
#define RBA_REG_VADC_ACCEN0_EN16_POS                                       RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_ACCEN0_EN16_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN17 (rw) */
#define RBA_REG_VADC_ACCEN0_EN17_POS                                       RBA_REG_VADC_UL(17)
#define RBA_REG_VADC_ACCEN0_EN17_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN18 (rw) */
#define RBA_REG_VADC_ACCEN0_EN18_POS                                       RBA_REG_VADC_UL(18)
#define RBA_REG_VADC_ACCEN0_EN18_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN19 (rw) */
#define RBA_REG_VADC_ACCEN0_EN19_POS                                       RBA_REG_VADC_UL(19)
#define RBA_REG_VADC_ACCEN0_EN19_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN20 (rw) */
#define RBA_REG_VADC_ACCEN0_EN20_POS                                       RBA_REG_VADC_UL(20)
#define RBA_REG_VADC_ACCEN0_EN20_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN21 (rw) */
#define RBA_REG_VADC_ACCEN0_EN21_POS                                       RBA_REG_VADC_UL(21)
#define RBA_REG_VADC_ACCEN0_EN21_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN22 (rw) */
#define RBA_REG_VADC_ACCEN0_EN22_POS                                       RBA_REG_VADC_UL(22)
#define RBA_REG_VADC_ACCEN0_EN22_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN23 (rw) */
#define RBA_REG_VADC_ACCEN0_EN23_POS                                       RBA_REG_VADC_UL(23)
#define RBA_REG_VADC_ACCEN0_EN23_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN24 (rw) */
#define RBA_REG_VADC_ACCEN0_EN24_POS                                       RBA_REG_VADC_UL(24)
#define RBA_REG_VADC_ACCEN0_EN24_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN25 (rw) */
#define RBA_REG_VADC_ACCEN0_EN25_POS                                       RBA_REG_VADC_UL(25)
#define RBA_REG_VADC_ACCEN0_EN25_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN26 (rw) */
#define RBA_REG_VADC_ACCEN0_EN26_POS                                       RBA_REG_VADC_UL(26)
#define RBA_REG_VADC_ACCEN0_EN26_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN27 (rw) */
#define RBA_REG_VADC_ACCEN0_EN27_POS                                       RBA_REG_VADC_UL(27)
#define RBA_REG_VADC_ACCEN0_EN27_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN28 (rw) */
#define RBA_REG_VADC_ACCEN0_EN28_POS                                       RBA_REG_VADC_UL(28)
#define RBA_REG_VADC_ACCEN0_EN28_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN29 (rw) */
#define RBA_REG_VADC_ACCEN0_EN29_POS                                       RBA_REG_VADC_UL(29)
#define RBA_REG_VADC_ACCEN0_EN29_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN30 (rw) */
#define RBA_REG_VADC_ACCEN0_EN30_POS                                       RBA_REG_VADC_UL(30)
#define RBA_REG_VADC_ACCEN0_EN30_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN31 (rw) */
#define RBA_REG_VADC_ACCEN0_EN31_POS                                       RBA_REG_VADC_UL(31)
#define RBA_REG_VADC_ACCEN0_EN31_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GLOBCFG_DIVA (rw) */
#define RBA_REG_VADC_GLOBCFG_DIVA_POS                                      RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GLOBCFG_DIVA_LEN                                      RBA_REG_VADC_UL(5)

/* RBA_REG_VADC_GLOBCFG_DCMSB (rw) */
#define RBA_REG_VADC_GLOBCFG_DCMSB_POS                                     RBA_REG_VADC_UL(7)
#define RBA_REG_VADC_GLOBCFG_DCMSB_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GLOBCFG_DIVD (rw) */
#define RBA_REG_VADC_GLOBCFG_DIVD_POS                                      RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_GLOBCFG_DIVD_LEN                                      RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_GLOBCFG_DIVWC (w) */
#define RBA_REG_VADC_GLOBCFG_DIVWC_POS                                     RBA_REG_VADC_UL(15)
#define RBA_REG_VADC_GLOBCFG_DIVWC_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GLOBCFG_DPCAL0 (rw) */
#define RBA_REG_VADC_GLOBCFG_DPCAL0_POS                                    RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_GLOBCFG_DPCAL0_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GLOBCFG_DPCAL1 (rw) */
#define RBA_REG_VADC_GLOBCFG_DPCAL1_POS                                    RBA_REG_VADC_UL(17)
#define RBA_REG_VADC_GLOBCFG_DPCAL1_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GLOBCFG_DPCAL2 (rw) */
#define RBA_REG_VADC_GLOBCFG_DPCAL2_POS                                    RBA_REG_VADC_UL(18)
#define RBA_REG_VADC_GLOBCFG_DPCAL2_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GLOBCFG_DPCAL3 (rw) */
#define RBA_REG_VADC_GLOBCFG_DPCAL3_POS                                    RBA_REG_VADC_UL(19)
#define RBA_REG_VADC_GLOBCFG_DPCAL3_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GLOBCFG_SUCAL (w) */
#define RBA_REG_VADC_GLOBCFG_SUCAL_POS                                     RBA_REG_VADC_UL(31)
#define RBA_REG_VADC_GLOBCFG_SUCAL_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT0_APC0 (rw) */
#define RBA_REG_VADC_ACCPROT0_APC0_POS                                     RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_ACCPROT0_APC0_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT0_APC1 (rw) */
#define RBA_REG_VADC_ACCPROT0_APC1_POS                                     RBA_REG_VADC_UL(1)
#define RBA_REG_VADC_ACCPROT0_APC1_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT0_APC2 (rw) */
#define RBA_REG_VADC_ACCPROT0_APC2_POS                                     RBA_REG_VADC_UL(2)
#define RBA_REG_VADC_ACCPROT0_APC2_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT0_APC3 (rw) */
#define RBA_REG_VADC_ACCPROT0_APC3_POS                                     RBA_REG_VADC_UL(3)
#define RBA_REG_VADC_ACCPROT0_APC3_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT0_APC4 (rw) */
#define RBA_REG_VADC_ACCPROT0_APC4_POS                                     RBA_REG_VADC_UL(4)
#define RBA_REG_VADC_ACCPROT0_APC4_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT0_APC5 (rw) */
#define RBA_REG_VADC_ACCPROT0_APC5_POS                                     RBA_REG_VADC_UL(5)
#define RBA_REG_VADC_ACCPROT0_APC5_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT0_APC6 (rw) */
#define RBA_REG_VADC_ACCPROT0_APC6_POS                                     RBA_REG_VADC_UL(6)
#define RBA_REG_VADC_ACCPROT0_APC6_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT0_APC7 (rw) */
#define RBA_REG_VADC_ACCPROT0_APC7_POS                                     RBA_REG_VADC_UL(7)
#define RBA_REG_VADC_ACCPROT0_APC7_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT0_APC8 (rw) */
#define RBA_REG_VADC_ACCPROT0_APC8_POS                                     RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_ACCPROT0_APC8_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT0_APC9 (rw) */
#define RBA_REG_VADC_ACCPROT0_APC9_POS                                     RBA_REG_VADC_UL(9)
#define RBA_REG_VADC_ACCPROT0_APC9_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT0_APC10 (rw) */
#define RBA_REG_VADC_ACCPROT0_APC10_POS                                    RBA_REG_VADC_UL(10)
#define RBA_REG_VADC_ACCPROT0_APC10_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT0_APC11 (rw) */
#define RBA_REG_VADC_ACCPROT0_APC11_POS                                    RBA_REG_VADC_UL(11)
#define RBA_REG_VADC_ACCPROT0_APC11_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT0_APC12 (rw) */
#define RBA_REG_VADC_ACCPROT0_APC12_POS                                    RBA_REG_VADC_UL(12)
#define RBA_REG_VADC_ACCPROT0_APC12_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT0_APC13 (rw) */
#define RBA_REG_VADC_ACCPROT0_APC13_POS                                    RBA_REG_VADC_UL(13)
#define RBA_REG_VADC_ACCPROT0_APC13_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT0_APC14 (rw) */
#define RBA_REG_VADC_ACCPROT0_APC14_POS                                    RBA_REG_VADC_UL(14)
#define RBA_REG_VADC_ACCPROT0_APC14_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT0_APEM (rw) */
#define RBA_REG_VADC_ACCPROT0_APEM_POS                                     RBA_REG_VADC_UL(15)
#define RBA_REG_VADC_ACCPROT0_APEM_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT0_API0 (rw) */
#define RBA_REG_VADC_ACCPROT0_API0_POS                                     RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_ACCPROT0_API0_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT0_API1 (rw) */
#define RBA_REG_VADC_ACCPROT0_API1_POS                                     RBA_REG_VADC_UL(17)
#define RBA_REG_VADC_ACCPROT0_API1_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT0_API2 (rw) */
#define RBA_REG_VADC_ACCPROT0_API2_POS                                     RBA_REG_VADC_UL(18)
#define RBA_REG_VADC_ACCPROT0_API2_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT0_API3 (rw) */
#define RBA_REG_VADC_ACCPROT0_API3_POS                                     RBA_REG_VADC_UL(19)
#define RBA_REG_VADC_ACCPROT0_API3_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT0_API4 (rw) */
#define RBA_REG_VADC_ACCPROT0_API4_POS                                     RBA_REG_VADC_UL(20)
#define RBA_REG_VADC_ACCPROT0_API4_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT0_API5 (rw) */
#define RBA_REG_VADC_ACCPROT0_API5_POS                                     RBA_REG_VADC_UL(21)
#define RBA_REG_VADC_ACCPROT0_API5_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT0_API6 (rw) */
#define RBA_REG_VADC_ACCPROT0_API6_POS                                     RBA_REG_VADC_UL(22)
#define RBA_REG_VADC_ACCPROT0_API6_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT0_API7 (rw) */
#define RBA_REG_VADC_ACCPROT0_API7_POS                                     RBA_REG_VADC_UL(23)
#define RBA_REG_VADC_ACCPROT0_API7_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT0_API8 (rw) */
#define RBA_REG_VADC_ACCPROT0_API8_POS                                     RBA_REG_VADC_UL(24)
#define RBA_REG_VADC_ACCPROT0_API8_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT0_API9 (rw) */
#define RBA_REG_VADC_ACCPROT0_API9_POS                                     RBA_REG_VADC_UL(25)
#define RBA_REG_VADC_ACCPROT0_API9_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT0_API10 (rw) */
#define RBA_REG_VADC_ACCPROT0_API10_POS                                    RBA_REG_VADC_UL(26)
#define RBA_REG_VADC_ACCPROT0_API10_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT0_API11 (rw) */
#define RBA_REG_VADC_ACCPROT0_API11_POS                                    RBA_REG_VADC_UL(27)
#define RBA_REG_VADC_ACCPROT0_API11_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT0_API12 (rw) */
#define RBA_REG_VADC_ACCPROT0_API12_POS                                    RBA_REG_VADC_UL(28)
#define RBA_REG_VADC_ACCPROT0_API12_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT0_API13 (rw) */
#define RBA_REG_VADC_ACCPROT0_API13_POS                                    RBA_REG_VADC_UL(29)
#define RBA_REG_VADC_ACCPROT0_API13_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT0_API14 (rw) */
#define RBA_REG_VADC_ACCPROT0_API14_POS                                    RBA_REG_VADC_UL(30)
#define RBA_REG_VADC_ACCPROT0_API14_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT0_APGC (rw) */
#define RBA_REG_VADC_ACCPROT0_APGC_POS                                     RBA_REG_VADC_UL(31)
#define RBA_REG_VADC_ACCPROT0_APGC_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT1_APS0 (rw) */
#define RBA_REG_VADC_ACCPROT1_APS0_POS                                     RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_ACCPROT1_APS0_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT1_APS1 (rw) */
#define RBA_REG_VADC_ACCPROT1_APS1_POS                                     RBA_REG_VADC_UL(1)
#define RBA_REG_VADC_ACCPROT1_APS1_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT1_APS2 (rw) */
#define RBA_REG_VADC_ACCPROT1_APS2_POS                                     RBA_REG_VADC_UL(2)
#define RBA_REG_VADC_ACCPROT1_APS2_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT1_APS3 (rw) */
#define RBA_REG_VADC_ACCPROT1_APS3_POS                                     RBA_REG_VADC_UL(3)
#define RBA_REG_VADC_ACCPROT1_APS3_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT1_APS4 (rw) */
#define RBA_REG_VADC_ACCPROT1_APS4_POS                                     RBA_REG_VADC_UL(4)
#define RBA_REG_VADC_ACCPROT1_APS4_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT1_APS5 (rw) */
#define RBA_REG_VADC_ACCPROT1_APS5_POS                                     RBA_REG_VADC_UL(5)
#define RBA_REG_VADC_ACCPROT1_APS5_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT1_APS6 (rw) */
#define RBA_REG_VADC_ACCPROT1_APS6_POS                                     RBA_REG_VADC_UL(6)
#define RBA_REG_VADC_ACCPROT1_APS6_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT1_APS7 (rw) */
#define RBA_REG_VADC_ACCPROT1_APS7_POS                                     RBA_REG_VADC_UL(7)
#define RBA_REG_VADC_ACCPROT1_APS7_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT1_APS8 (rw) */
#define RBA_REG_VADC_ACCPROT1_APS8_POS                                     RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_ACCPROT1_APS8_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT1_APS9 (rw) */
#define RBA_REG_VADC_ACCPROT1_APS9_POS                                     RBA_REG_VADC_UL(9)
#define RBA_REG_VADC_ACCPROT1_APS9_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT1_APS10 (rw) */
#define RBA_REG_VADC_ACCPROT1_APS10_POS                                    RBA_REG_VADC_UL(10)
#define RBA_REG_VADC_ACCPROT1_APS10_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT1_APS11 (rw) */
#define RBA_REG_VADC_ACCPROT1_APS11_POS                                    RBA_REG_VADC_UL(11)
#define RBA_REG_VADC_ACCPROT1_APS11_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT1_APS12 (rw) */
#define RBA_REG_VADC_ACCPROT1_APS12_POS                                    RBA_REG_VADC_UL(12)
#define RBA_REG_VADC_ACCPROT1_APS12_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT1_APS13 (rw) */
#define RBA_REG_VADC_ACCPROT1_APS13_POS                                    RBA_REG_VADC_UL(13)
#define RBA_REG_VADC_ACCPROT1_APS13_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT1_APS14 (rw) */
#define RBA_REG_VADC_ACCPROT1_APS14_POS                                    RBA_REG_VADC_UL(14)
#define RBA_REG_VADC_ACCPROT1_APS14_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT1_APTF (rw) */
#define RBA_REG_VADC_ACCPROT1_APTF_POS                                     RBA_REG_VADC_UL(15)
#define RBA_REG_VADC_ACCPROT1_APTF_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT1_APR0 (rw) */
#define RBA_REG_VADC_ACCPROT1_APR0_POS                                     RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_ACCPROT1_APR0_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT1_APR1 (rw) */
#define RBA_REG_VADC_ACCPROT1_APR1_POS                                     RBA_REG_VADC_UL(17)
#define RBA_REG_VADC_ACCPROT1_APR1_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT1_APR2 (rw) */
#define RBA_REG_VADC_ACCPROT1_APR2_POS                                     RBA_REG_VADC_UL(18)
#define RBA_REG_VADC_ACCPROT1_APR2_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT1_APR3 (rw) */
#define RBA_REG_VADC_ACCPROT1_APR3_POS                                     RBA_REG_VADC_UL(19)
#define RBA_REG_VADC_ACCPROT1_APR3_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT1_APR4 (rw) */
#define RBA_REG_VADC_ACCPROT1_APR4_POS                                     RBA_REG_VADC_UL(20)
#define RBA_REG_VADC_ACCPROT1_APR4_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT1_APR5 (rw) */
#define RBA_REG_VADC_ACCPROT1_APR5_POS                                     RBA_REG_VADC_UL(21)
#define RBA_REG_VADC_ACCPROT1_APR5_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT1_APR6 (rw) */
#define RBA_REG_VADC_ACCPROT1_APR6_POS                                     RBA_REG_VADC_UL(22)
#define RBA_REG_VADC_ACCPROT1_APR6_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT1_APR7 (rw) */
#define RBA_REG_VADC_ACCPROT1_APR7_POS                                     RBA_REG_VADC_UL(23)
#define RBA_REG_VADC_ACCPROT1_APR7_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT1_APR8 (rw) */
#define RBA_REG_VADC_ACCPROT1_APR8_POS                                     RBA_REG_VADC_UL(24)
#define RBA_REG_VADC_ACCPROT1_APR8_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT1_APR9 (rw) */
#define RBA_REG_VADC_ACCPROT1_APR9_POS                                     RBA_REG_VADC_UL(25)
#define RBA_REG_VADC_ACCPROT1_APR9_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT1_APR10 (rw) */
#define RBA_REG_VADC_ACCPROT1_APR10_POS                                    RBA_REG_VADC_UL(26)
#define RBA_REG_VADC_ACCPROT1_APR10_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT1_APR11 (rw) */
#define RBA_REG_VADC_ACCPROT1_APR11_POS                                    RBA_REG_VADC_UL(27)
#define RBA_REG_VADC_ACCPROT1_APR11_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT1_APR12 (rw) */
#define RBA_REG_VADC_ACCPROT1_APR12_POS                                    RBA_REG_VADC_UL(28)
#define RBA_REG_VADC_ACCPROT1_APR12_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT1_APR13 (rw) */
#define RBA_REG_VADC_ACCPROT1_APR13_POS                                    RBA_REG_VADC_UL(29)
#define RBA_REG_VADC_ACCPROT1_APR13_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT1_APR14 (rw) */
#define RBA_REG_VADC_ACCPROT1_APR14_POS                                    RBA_REG_VADC_UL(30)
#define RBA_REG_VADC_ACCPROT1_APR14_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GLOBICLASS0_STCS (rw) */
#define RBA_REG_VADC_GLOBICLASS0_STCS_POS                                  RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GLOBICLASS0_STCS_LEN                                  RBA_REG_VADC_UL(5)

/* RBA_REG_VADC_GLOBICLASS0_CMS (rw) */
#define RBA_REG_VADC_GLOBICLASS0_CMS_POS                                   RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_GLOBICLASS0_CMS_LEN                                   RBA_REG_VADC_UL(3)

/* RBA_REG_VADC_GLOBICLASS0_STCE (rw) */
#define RBA_REG_VADC_GLOBICLASS0_STCE_POS                                  RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_GLOBICLASS0_STCE_LEN                                  RBA_REG_VADC_UL(5)

/* RBA_REG_VADC_GLOBICLASS0_CME (rw) */
#define RBA_REG_VADC_GLOBICLASS0_CME_POS                                   RBA_REG_VADC_UL(24)
#define RBA_REG_VADC_GLOBICLASS0_CME_LEN                                   RBA_REG_VADC_UL(3)

/* RBA_REG_VADC_GLOBICLASS1_STCS (rw) */
#define RBA_REG_VADC_GLOBICLASS1_STCS_POS                                  RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GLOBICLASS1_STCS_LEN                                  RBA_REG_VADC_UL(5)

/* RBA_REG_VADC_GLOBICLASS1_CMS (rw) */
#define RBA_REG_VADC_GLOBICLASS1_CMS_POS                                   RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_GLOBICLASS1_CMS_LEN                                   RBA_REG_VADC_UL(3)

/* RBA_REG_VADC_GLOBICLASS1_STCE (rw) */
#define RBA_REG_VADC_GLOBICLASS1_STCE_POS                                  RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_GLOBICLASS1_STCE_LEN                                  RBA_REG_VADC_UL(5)

/* RBA_REG_VADC_GLOBICLASS1_CME (rw) */
#define RBA_REG_VADC_GLOBICLASS1_CME_POS                                   RBA_REG_VADC_UL(24)
#define RBA_REG_VADC_GLOBICLASS1_CME_LEN                                   RBA_REG_VADC_UL(3)

/* RBA_REG_VADC_GLOBBOUND_BOUNDARY0 (rw) */
#define RBA_REG_VADC_GLOBBOUND_BOUNDARY0_POS                               RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GLOBBOUND_BOUNDARY0_LEN                               RBA_REG_VADC_UL(12)

/* RBA_REG_VADC_GLOBBOUND_BOUNDARY1 (rw) */
#define RBA_REG_VADC_GLOBBOUND_BOUNDARY1_POS                               RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_GLOBBOUND_BOUNDARY1_LEN                               RBA_REG_VADC_UL(12)

/* RBA_REG_VADC_GLOBEFLAG_SEVGLB (rwh) */
#define RBA_REG_VADC_GLOBEFLAG_SEVGLB_POS                                  RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GLOBEFLAG_SEVGLB_LEN                                  RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GLOBEFLAG_REVGLB (rwh) */
#define RBA_REG_VADC_GLOBEFLAG_REVGLB_POS                                  RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_GLOBEFLAG_REVGLB_LEN                                  RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GLOBEFLAG_SEVGLBCLR (w) */
#define RBA_REG_VADC_GLOBEFLAG_SEVGLBCLR_POS                               RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_GLOBEFLAG_SEVGLBCLR_LEN                               RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GLOBEFLAG_REVGLBCLR (w) */
#define RBA_REG_VADC_GLOBEFLAG_REVGLBCLR_POS                               RBA_REG_VADC_UL(24)
#define RBA_REG_VADC_GLOBEFLAG_REVGLBCLR_LEN                               RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GLOBEVNP_SEV0NP (rw) */
#define RBA_REG_VADC_GLOBEVNP_SEV0NP_POS                                   RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GLOBEVNP_SEV0NP_LEN                                   RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GLOBEVNP_REV0NP (rw) */
#define RBA_REG_VADC_GLOBEVNP_REV0NP_POS                                   RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_GLOBEVNP_REV0NP_LEN                                   RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GLOBTF_CDCH (rw) */
#define RBA_REG_VADC_GLOBTF_CDCH_POS                                       RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GLOBTF_CDCH_LEN                                       RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GLOBTF_CDGR (rw) */
#define RBA_REG_VADC_GLOBTF_CDGR_POS                                       RBA_REG_VADC_UL(4)
#define RBA_REG_VADC_GLOBTF_CDGR_LEN                                       RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GLOBTF_CDEN (rw) */
#define RBA_REG_VADC_GLOBTF_CDEN_POS                                       RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_GLOBTF_CDEN_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GLOBTF_CDSEL (rw) */
#define RBA_REG_VADC_GLOBTF_CDSEL_POS                                      RBA_REG_VADC_UL(9)
#define RBA_REG_VADC_GLOBTF_CDSEL_LEN                                      RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_GLOBTF_CDWC (w) */
#define RBA_REG_VADC_GLOBTF_CDWC_POS                                       RBA_REG_VADC_UL(15)
#define RBA_REG_VADC_GLOBTF_CDWC_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GLOBTF_PDD (rw) */
#define RBA_REG_VADC_GLOBTF_PDD_POS                                        RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_GLOBTF_PDD_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GLOBTF_MDPD (rw) */
#define RBA_REG_VADC_GLOBTF_MDPD_POS                                       RBA_REG_VADC_UL(17)
#define RBA_REG_VADC_GLOBTF_MDPD_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GLOBTF_MDPU (rw) */
#define RBA_REG_VADC_GLOBTF_MDPU_POS                                       RBA_REG_VADC_UL(18)
#define RBA_REG_VADC_GLOBTF_MDPU_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GLOBTF_MDWC (w) */
#define RBA_REG_VADC_GLOBTF_MDWC_POS                                       RBA_REG_VADC_UL(23)
#define RBA_REG_VADC_GLOBTF_MDWC_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GLOBTF_TRSW (w) */
#define RBA_REG_VADC_GLOBTF_TRSW_POS                                       RBA_REG_VADC_UL(24)
#define RBA_REG_VADC_GLOBTF_TRSW_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GLOBTF_TREV (rwh) */
#define RBA_REG_VADC_GLOBTF_TREV_POS                                       RBA_REG_VADC_UL(25)
#define RBA_REG_VADC_GLOBTF_TREV_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GLOBTF_SRGMODE (rw) */
#define RBA_REG_VADC_GLOBTF_SRGMODE_POS                                    RBA_REG_VADC_UL(29)
#define RBA_REG_VADC_GLOBTF_SRGMODE_LEN                                    RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_GLOBTF_SRGWC (w) */
#define RBA_REG_VADC_GLOBTF_SRGWC_POS                                      RBA_REG_VADC_UL(31)
#define RBA_REG_VADC_GLOBTF_SRGWC_LEN                                      RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_BRSSELy_CHSELGY (rw) */
#define RBA_REG_VADC_BRSSELy_CHSELGY_POS                                   RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_BRSSELy_CHSELGY_LEN                                   RBA_REG_VADC_UL(32)

/* RBA_REG_VADC_BRSPNDy_CHPNDGY (rw) */
#define RBA_REG_VADC_BRSPNDy_CHPNDGY_POS                                   RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_BRSPNDy_CHPNDGY_LEN                                   RBA_REG_VADC_UL(32)

/* RBA_REG_VADC_BRSCTRL_SRCRESREG (rw) */
#define RBA_REG_VADC_BRSCTRL_SRCRESREG_POS                                 RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_BRSCTRL_SRCRESREG_LEN                                 RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_BRSCTRL_XTSEL (rw) */
#define RBA_REG_VADC_BRSCTRL_XTSEL_POS                                     RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_BRSCTRL_XTSEL_LEN                                     RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_BRSCTRL_XTLVL (rh) */
#define RBA_REG_VADC_BRSCTRL_XTLVL_POS                                     RBA_REG_VADC_UL(12)
#define RBA_REG_VADC_BRSCTRL_XTLVL_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_BRSCTRL_XTMODE (rw) */
#define RBA_REG_VADC_BRSCTRL_XTMODE_POS                                    RBA_REG_VADC_UL(13)
#define RBA_REG_VADC_BRSCTRL_XTMODE_LEN                                    RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_BRSCTRL_XTWC (w) */
#define RBA_REG_VADC_BRSCTRL_XTWC_POS                                      RBA_REG_VADC_UL(15)
#define RBA_REG_VADC_BRSCTRL_XTWC_LEN                                      RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_BRSCTRL_GTSEL (rw) */
#define RBA_REG_VADC_BRSCTRL_GTSEL_POS                                     RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_BRSCTRL_GTSEL_LEN                                     RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_BRSCTRL_GTLVL (rh) */
#define RBA_REG_VADC_BRSCTRL_GTLVL_POS                                     RBA_REG_VADC_UL(20)
#define RBA_REG_VADC_BRSCTRL_GTLVL_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_BRSCTRL_GTWC (w) */
#define RBA_REG_VADC_BRSCTRL_GTWC_POS                                      RBA_REG_VADC_UL(23)
#define RBA_REG_VADC_BRSCTRL_GTWC_LEN                                      RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_BRSMR_ENGT (rw) */
#define RBA_REG_VADC_BRSMR_ENGT_POS                                        RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_BRSMR_ENGT_LEN                                        RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_BRSMR_ENTR (rw) */
#define RBA_REG_VADC_BRSMR_ENTR_POS                                        RBA_REG_VADC_UL(2)
#define RBA_REG_VADC_BRSMR_ENTR_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_BRSMR_ENSI (rw) */
#define RBA_REG_VADC_BRSMR_ENSI_POS                                        RBA_REG_VADC_UL(3)
#define RBA_REG_VADC_BRSMR_ENSI_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_BRSMR_SCAN (rw) */
#define RBA_REG_VADC_BRSMR_SCAN_POS                                        RBA_REG_VADC_UL(4)
#define RBA_REG_VADC_BRSMR_SCAN_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_BRSMR_LDM (rw) */
#define RBA_REG_VADC_BRSMR_LDM_POS                                         RBA_REG_VADC_UL(5)
#define RBA_REG_VADC_BRSMR_LDM_LEN                                         RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_BRSMR_REQGT (rh) */
#define RBA_REG_VADC_BRSMR_REQGT_POS                                       RBA_REG_VADC_UL(7)
#define RBA_REG_VADC_BRSMR_REQGT_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_BRSMR_CLRPND (w) */
#define RBA_REG_VADC_BRSMR_CLRPND_POS                                      RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_BRSMR_CLRPND_LEN                                      RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_BRSMR_LDEV (w) */
#define RBA_REG_VADC_BRSMR_LDEV_POS                                        RBA_REG_VADC_UL(9)
#define RBA_REG_VADC_BRSMR_LDEV_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_BRSMR_RPTDIS (rw) */
#define RBA_REG_VADC_BRSMR_RPTDIS_POS                                      RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_BRSMR_RPTDIS_LEN                                      RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GLOBRCR_DRCTR (rw) */
#define RBA_REG_VADC_GLOBRCR_DRCTR_POS                                     RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_GLOBRCR_DRCTR_LEN                                     RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GLOBRCR_WFR (rw) */
#define RBA_REG_VADC_GLOBRCR_WFR_POS                                       RBA_REG_VADC_UL(24)
#define RBA_REG_VADC_GLOBRCR_WFR_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GLOBRCR_SRGEN (rw) */
#define RBA_REG_VADC_GLOBRCR_SRGEN_POS                                     RBA_REG_VADC_UL(31)
#define RBA_REG_VADC_GLOBRCR_SRGEN_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GLOBRES_RESULT (rwh) */
#define RBA_REG_VADC_GLOBRES_RESULT_POS                                    RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GLOBRES_RESULT_LEN                                    RBA_REG_VADC_UL(16)

/* RBA_REG_VADC_GLOBRES_GNR (rh) */
#define RBA_REG_VADC_GLOBRES_GNR_POS                                       RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_GLOBRES_GNR_LEN                                       RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GLOBRES_CHNR (rh) */
#define RBA_REG_VADC_GLOBRES_CHNR_POS                                      RBA_REG_VADC_UL(20)
#define RBA_REG_VADC_GLOBRES_CHNR_LEN                                      RBA_REG_VADC_UL(5)

/* RBA_REG_VADC_GLOBRES_EMUX (rh) */
#define RBA_REG_VADC_GLOBRES_EMUX_POS                                      RBA_REG_VADC_UL(25)
#define RBA_REG_VADC_GLOBRES_EMUX_LEN                                      RBA_REG_VADC_UL(3)

/* RBA_REG_VADC_GLOBRES_CRS (rh) */
#define RBA_REG_VADC_GLOBRES_CRS_POS                                       RBA_REG_VADC_UL(28)
#define RBA_REG_VADC_GLOBRES_CRS_LEN                                       RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_GLOBRES_FCR (rh) */
#define RBA_REG_VADC_GLOBRES_FCR_POS                                       RBA_REG_VADC_UL(30)
#define RBA_REG_VADC_GLOBRES_FCR_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GLOBRES_VF (rwh) */
#define RBA_REG_VADC_GLOBRES_VF_POS                                        RBA_REG_VADC_UL(31)
#define RBA_REG_VADC_GLOBRES_VF_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GLOBRESD_RESULT (rwh) */
#define RBA_REG_VADC_GLOBRESD_RESULT_POS                                   RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GLOBRESD_RESULT_LEN                                   RBA_REG_VADC_UL(16)

/* RBA_REG_VADC_GLOBRESD_GNR (rh) */
#define RBA_REG_VADC_GLOBRESD_GNR_POS                                      RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_GLOBRESD_GNR_LEN                                      RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GLOBRESD_CHNR (rh) */
#define RBA_REG_VADC_GLOBRESD_CHNR_POS                                     RBA_REG_VADC_UL(20)
#define RBA_REG_VADC_GLOBRESD_CHNR_LEN                                     RBA_REG_VADC_UL(5)

/* RBA_REG_VADC_GLOBRESD_EMUX (rh) */
#define RBA_REG_VADC_GLOBRESD_EMUX_POS                                     RBA_REG_VADC_UL(25)
#define RBA_REG_VADC_GLOBRESD_EMUX_LEN                                     RBA_REG_VADC_UL(3)

/* RBA_REG_VADC_GLOBRESD_CRS (rh) */
#define RBA_REG_VADC_GLOBRESD_CRS_POS                                      RBA_REG_VADC_UL(28)
#define RBA_REG_VADC_GLOBRESD_CRS_LEN                                      RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_GLOBRESD_FCR (rh) */
#define RBA_REG_VADC_GLOBRESD_FCR_POS                                      RBA_REG_VADC_UL(30)
#define RBA_REG_VADC_GLOBRESD_FCR_LEN                                      RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GLOBRESD_VF (rwh) */
#define RBA_REG_VADC_GLOBRESD_VF_POS                                       RBA_REG_VADC_UL(31)
#define RBA_REG_VADC_GLOBRESD_VF_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_EMUXSEL_EMUXGRP0 (rw) */
#define RBA_REG_VADC_EMUXSEL_EMUXGRP0_POS                                  RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_EMUXSEL_EMUXGRP0_LEN                                  RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_EMUXSEL_EMUXGRP1 (rw) */
#define RBA_REG_VADC_EMUXSEL_EMUXGRP1_POS                                  RBA_REG_VADC_UL(4)
#define RBA_REG_VADC_EMUXSEL_EMUXGRP1_LEN                                  RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxARBCFG_ANONC (rw) */
#define RBA_REG_VADC_GxARBCFG_ANONC_POS                                    RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxARBCFG_ANONC_LEN                                    RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_GxARBCFG_ARBRND (rw) */
#define RBA_REG_VADC_GxARBCFG_ARBRND_POS                                   RBA_REG_VADC_UL(4)
#define RBA_REG_VADC_GxARBCFG_ARBRND_LEN                                   RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_GxARBCFG_ARBM (rw) */
#define RBA_REG_VADC_GxARBCFG_ARBM_POS                                     RBA_REG_VADC_UL(7)
#define RBA_REG_VADC_GxARBCFG_ARBM_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxARBCFG_ANONS (rh) */
#define RBA_REG_VADC_GxARBCFG_ANONS_POS                                    RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_GxARBCFG_ANONS_LEN                                    RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_GxARBCFG_CAL (rh) */
#define RBA_REG_VADC_GxARBCFG_CAL_POS                                      RBA_REG_VADC_UL(28)
#define RBA_REG_VADC_GxARBCFG_CAL_LEN                                      RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxARBCFG_BUSY (rh) */
#define RBA_REG_VADC_GxARBCFG_BUSY_POS                                     RBA_REG_VADC_UL(30)
#define RBA_REG_VADC_GxARBCFG_BUSY_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxARBCFG_SAMPLE (rh) */
#define RBA_REG_VADC_GxARBCFG_SAMPLE_POS                                   RBA_REG_VADC_UL(31)
#define RBA_REG_VADC_GxARBCFG_SAMPLE_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxARBPR_PRIO0 (rw) */
#define RBA_REG_VADC_GxARBPR_PRIO0_POS                                     RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxARBPR_PRIO0_LEN                                     RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_GxARBPR_PRIO1 (rw) */
#define RBA_REG_VADC_GxARBPR_PRIO1_POS                                     RBA_REG_VADC_UL(4)
#define RBA_REG_VADC_GxARBPR_PRIO1_LEN                                     RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_GxARBPR_PRIO2 (rw) */
#define RBA_REG_VADC_GxARBPR_PRIO2_POS                                     RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_GxARBPR_PRIO2_LEN                                     RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_GxARBPR_CSM0 (rw) */
#define RBA_REG_VADC_GxARBPR_CSM0_POS                                      RBA_REG_VADC_UL(3)
#define RBA_REG_VADC_GxARBPR_CSM0_LEN                                      RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxARBPR_CSM1 (rw) */
#define RBA_REG_VADC_GxARBPR_CSM1_POS                                      RBA_REG_VADC_UL(7)
#define RBA_REG_VADC_GxARBPR_CSM1_LEN                                      RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxARBPR_CSM2 (rw) */
#define RBA_REG_VADC_GxARBPR_CSM2_POS                                      RBA_REG_VADC_UL(11)
#define RBA_REG_VADC_GxARBPR_CSM2_LEN                                      RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxARBPR_ASEN0 (rw) */
#define RBA_REG_VADC_GxARBPR_ASEN0_POS                                     RBA_REG_VADC_UL(24)
#define RBA_REG_VADC_GxARBPR_ASEN0_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxARBPR_ASEN1 (rw) */
#define RBA_REG_VADC_GxARBPR_ASEN1_POS                                     RBA_REG_VADC_UL(25)
#define RBA_REG_VADC_GxARBPR_ASEN1_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxARBPR_ASEN2 (rw) */
#define RBA_REG_VADC_GxARBPR_ASEN2_POS                                     RBA_REG_VADC_UL(26)
#define RBA_REG_VADC_GxARBPR_ASEN2_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH0 (rw) */
#define RBA_REG_VADC_GxCHASS_ASSCH0_POS                                    RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxCHASS_ASSCH0_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH1 (rw) */
#define RBA_REG_VADC_GxCHASS_ASSCH1_POS                                    RBA_REG_VADC_UL(1)
#define RBA_REG_VADC_GxCHASS_ASSCH1_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH2 (rw) */
#define RBA_REG_VADC_GxCHASS_ASSCH2_POS                                    RBA_REG_VADC_UL(2)
#define RBA_REG_VADC_GxCHASS_ASSCH2_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH3 (rw) */
#define RBA_REG_VADC_GxCHASS_ASSCH3_POS                                    RBA_REG_VADC_UL(3)
#define RBA_REG_VADC_GxCHASS_ASSCH3_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH4 (rw) */
#define RBA_REG_VADC_GxCHASS_ASSCH4_POS                                    RBA_REG_VADC_UL(4)
#define RBA_REG_VADC_GxCHASS_ASSCH4_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH5 (rw) */
#define RBA_REG_VADC_GxCHASS_ASSCH5_POS                                    RBA_REG_VADC_UL(5)
#define RBA_REG_VADC_GxCHASS_ASSCH5_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH6 (rw) */
#define RBA_REG_VADC_GxCHASS_ASSCH6_POS                                    RBA_REG_VADC_UL(6)
#define RBA_REG_VADC_GxCHASS_ASSCH6_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH7 (rw) */
#define RBA_REG_VADC_GxCHASS_ASSCH7_POS                                    RBA_REG_VADC_UL(7)
#define RBA_REG_VADC_GxCHASS_ASSCH7_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH8 (rw) */
#define RBA_REG_VADC_GxCHASS_ASSCH8_POS                                    RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_GxCHASS_ASSCH8_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH9 (rw) */
#define RBA_REG_VADC_GxCHASS_ASSCH9_POS                                    RBA_REG_VADC_UL(9)
#define RBA_REG_VADC_GxCHASS_ASSCH9_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH10 (rw) */
#define RBA_REG_VADC_GxCHASS_ASSCH10_POS                                   RBA_REG_VADC_UL(10)
#define RBA_REG_VADC_GxCHASS_ASSCH10_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH11 (rw) */
#define RBA_REG_VADC_GxCHASS_ASSCH11_POS                                   RBA_REG_VADC_UL(11)
#define RBA_REG_VADC_GxCHASS_ASSCH11_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH12 (rw) */
#define RBA_REG_VADC_GxCHASS_ASSCH12_POS                                   RBA_REG_VADC_UL(12)
#define RBA_REG_VADC_GxCHASS_ASSCH12_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH13 (rw) */
#define RBA_REG_VADC_GxCHASS_ASSCH13_POS                                   RBA_REG_VADC_UL(13)
#define RBA_REG_VADC_GxCHASS_ASSCH13_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH14 (rw) */
#define RBA_REG_VADC_GxCHASS_ASSCH14_POS                                   RBA_REG_VADC_UL(14)
#define RBA_REG_VADC_GxCHASS_ASSCH14_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH15 (rw) */
#define RBA_REG_VADC_GxCHASS_ASSCH15_POS                                   RBA_REG_VADC_UL(15)
#define RBA_REG_VADC_GxCHASS_ASSCH15_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH16 (rw) */
#define RBA_REG_VADC_GxCHASS_ASSCH16_POS                                   RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_GxCHASS_ASSCH16_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH17 (rw) */
#define RBA_REG_VADC_GxCHASS_ASSCH17_POS                                   RBA_REG_VADC_UL(17)
#define RBA_REG_VADC_GxCHASS_ASSCH17_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH18 (rw) */
#define RBA_REG_VADC_GxCHASS_ASSCH18_POS                                   RBA_REG_VADC_UL(18)
#define RBA_REG_VADC_GxCHASS_ASSCH18_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH19 (rw) */
#define RBA_REG_VADC_GxCHASS_ASSCH19_POS                                   RBA_REG_VADC_UL(19)
#define RBA_REG_VADC_GxCHASS_ASSCH19_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH20 (rw) */
#define RBA_REG_VADC_GxCHASS_ASSCH20_POS                                   RBA_REG_VADC_UL(20)
#define RBA_REG_VADC_GxCHASS_ASSCH20_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH21 (rw) */
#define RBA_REG_VADC_GxCHASS_ASSCH21_POS                                   RBA_REG_VADC_UL(21)
#define RBA_REG_VADC_GxCHASS_ASSCH21_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH22 (rw) */
#define RBA_REG_VADC_GxCHASS_ASSCH22_POS                                   RBA_REG_VADC_UL(22)
#define RBA_REG_VADC_GxCHASS_ASSCH22_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH23 (rw) */
#define RBA_REG_VADC_GxCHASS_ASSCH23_POS                                   RBA_REG_VADC_UL(23)
#define RBA_REG_VADC_GxCHASS_ASSCH23_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH24 (rw) */
#define RBA_REG_VADC_GxCHASS_ASSCH24_POS                                   RBA_REG_VADC_UL(24)
#define RBA_REG_VADC_GxCHASS_ASSCH24_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH25 (rw) */
#define RBA_REG_VADC_GxCHASS_ASSCH25_POS                                   RBA_REG_VADC_UL(25)
#define RBA_REG_VADC_GxCHASS_ASSCH25_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH26 (rw) */
#define RBA_REG_VADC_GxCHASS_ASSCH26_POS                                   RBA_REG_VADC_UL(26)
#define RBA_REG_VADC_GxCHASS_ASSCH26_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH27 (rw) */
#define RBA_REG_VADC_GxCHASS_ASSCH27_POS                                   RBA_REG_VADC_UL(27)
#define RBA_REG_VADC_GxCHASS_ASSCH27_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH28 (rw) */
#define RBA_REG_VADC_GxCHASS_ASSCH28_POS                                   RBA_REG_VADC_UL(28)
#define RBA_REG_VADC_GxCHASS_ASSCH28_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH29 (rw) */
#define RBA_REG_VADC_GxCHASS_ASSCH29_POS                                   RBA_REG_VADC_UL(29)
#define RBA_REG_VADC_GxCHASS_ASSCH29_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH30 (rw) */
#define RBA_REG_VADC_GxCHASS_ASSCH30_POS                                   RBA_REG_VADC_UL(30)
#define RBA_REG_VADC_GxCHASS_ASSCH30_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH31 (rw) */
#define RBA_REG_VADC_GxCHASS_ASSCH31_POS                                   RBA_REG_VADC_UL(31)
#define RBA_REG_VADC_GxCHASS_ASSCH31_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxICLASSx_STCS (RW) */
#define RBA_REG_VADC_GxICLASSx_STCS_POS                                    RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxICLASSx_STCS_LEN                                    RBA_REG_VADC_UL(5)

/* RBA_REG_VADC_GxICLASSx_CMS (RW) */
#define RBA_REG_VADC_GxICLASSx_CMS_POS                                     RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_GxICLASSx_CMS_LEN                                     RBA_REG_VADC_UL(3)

/* RBA_REG_VADC_GxICLASSx_STCE (RW) */
#define RBA_REG_VADC_GxICLASSx_STCE_POS                                    RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_GxICLASSx_STCE_LEN                                    RBA_REG_VADC_UL(5)

/* RBA_REG_VADC_GxICLASSx_CME (RW) */
#define RBA_REG_VADC_GxICLASSx_CME_POS                                     RBA_REG_VADC_UL(24)
#define RBA_REG_VADC_GxICLASSx_CME_LEN                                     RBA_REG_VADC_UL(3)

/* RBA_REG_VADC_GxALIAS_ALIAS0 (rw) */
#define RBA_REG_VADC_GxALIAS_ALIAS0_POS                                    RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxALIAS_ALIAS0_LEN                                    RBA_REG_VADC_UL(5)

/* RBA_REG_VADC_GxALIAS_ALIAS1 (rw) */
#define RBA_REG_VADC_GxALIAS_ALIAS1_POS                                    RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_GxALIAS_ALIAS1_LEN                                    RBA_REG_VADC_UL(5)

/* RBA_REG_VADC_GxBOUND_BOUNDARY0 (rw) */
#define RBA_REG_VADC_GxBOUND_BOUNDARY0_POS                                 RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxBOUND_BOUNDARY0_LEN                                 RBA_REG_VADC_UL(12)

/* RBA_REG_VADC_GxBOUND_BOUNDARY1 (rw) */
#define RBA_REG_VADC_GxBOUND_BOUNDARY1_POS                                 RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_GxBOUND_BOUNDARY1_LEN                                 RBA_REG_VADC_UL(12)

/* RBA_REG_VADC_GxSYNCTR_STSEL (rw) */
#define RBA_REG_VADC_GxSYNCTR_STSEL_POS                                    RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxSYNCTR_STSEL_LEN                                    RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_GxSYNCTR_EVALR1 (rw) */
#define RBA_REG_VADC_GxSYNCTR_EVALR1_POS                                   RBA_REG_VADC_UL(4)
#define RBA_REG_VADC_GxSYNCTR_EVALR1_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxSYNCTR_EVALR2 (rw) */
#define RBA_REG_VADC_GxSYNCTR_EVALR2_POS                                   RBA_REG_VADC_UL(5)
#define RBA_REG_VADC_GxSYNCTR_EVALR2_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxSYNCTR_EVALR3 (rw) */
#define RBA_REG_VADC_GxSYNCTR_EVALR3_POS                                   RBA_REG_VADC_UL(6)
#define RBA_REG_VADC_GxSYNCTR_EVALR3_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxBFL_BFL0 (rh) */
#define RBA_REG_VADC_GxBFL_BFL0_POS                                        RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxBFL_BFL0_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxBFL_BFL1 (rh) */
#define RBA_REG_VADC_GxBFL_BFL1_POS                                        RBA_REG_VADC_UL(1)
#define RBA_REG_VADC_GxBFL_BFL1_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxBFL_BFL2 (rh) */
#define RBA_REG_VADC_GxBFL_BFL2_POS                                        RBA_REG_VADC_UL(2)
#define RBA_REG_VADC_GxBFL_BFL2_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxBFL_BFL3 (rh) */
#define RBA_REG_VADC_GxBFL_BFL3_POS                                        RBA_REG_VADC_UL(3)
#define RBA_REG_VADC_GxBFL_BFL3_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxBFL_BFA0 (rw) */
#define RBA_REG_VADC_GxBFL_BFA0_POS                                        RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_GxBFL_BFA0_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxBFL_BFA1 (rw) */
#define RBA_REG_VADC_GxBFL_BFA1_POS                                        RBA_REG_VADC_UL(9)
#define RBA_REG_VADC_GxBFL_BFA1_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxBFL_BFA2 (rw) */
#define RBA_REG_VADC_GxBFL_BFA2_POS                                        RBA_REG_VADC_UL(10)
#define RBA_REG_VADC_GxBFL_BFA2_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxBFL_BFA3 (rw) */
#define RBA_REG_VADC_GxBFL_BFA3_POS                                        RBA_REG_VADC_UL(11)
#define RBA_REG_VADC_GxBFL_BFA3_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxBFL_BFI0 (rw) */
#define RBA_REG_VADC_GxBFL_BFI0_POS                                        RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_GxBFL_BFI0_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxBFL_BFI1 (rw) */
#define RBA_REG_VADC_GxBFL_BFI1_POS                                        RBA_REG_VADC_UL(17)
#define RBA_REG_VADC_GxBFL_BFI1_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxBFL_BFI2 (rw) */
#define RBA_REG_VADC_GxBFL_BFI2_POS                                        RBA_REG_VADC_UL(18)
#define RBA_REG_VADC_GxBFL_BFI2_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxBFL_BFI3 (rw) */
#define RBA_REG_VADC_GxBFL_BFI3_POS                                        RBA_REG_VADC_UL(19)
#define RBA_REG_VADC_GxBFL_BFI3_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxBFLS_BFC0 (w) */
#define RBA_REG_VADC_GxBFLS_BFC0_POS                                       RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxBFLS_BFC0_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxBFLS_BFC1 (w) */
#define RBA_REG_VADC_GxBFLS_BFC1_POS                                       RBA_REG_VADC_UL(1)
#define RBA_REG_VADC_GxBFLS_BFC1_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxBFLS_BFC2 (w) */
#define RBA_REG_VADC_GxBFLS_BFC2_POS                                       RBA_REG_VADC_UL(2)
#define RBA_REG_VADC_GxBFLS_BFC2_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxBFLS_BFC3 (w) */
#define RBA_REG_VADC_GxBFLS_BFC3_POS                                       RBA_REG_VADC_UL(3)
#define RBA_REG_VADC_GxBFLS_BFC3_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxBFLS_BFS0 (w) */
#define RBA_REG_VADC_GxBFLS_BFS0_POS                                       RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_GxBFLS_BFS0_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxBFLS_BFS1 (w) */
#define RBA_REG_VADC_GxBFLS_BFS1_POS                                       RBA_REG_VADC_UL(17)
#define RBA_REG_VADC_GxBFLS_BFS1_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxBFLS_BFS2 (w) */
#define RBA_REG_VADC_GxBFLS_BFS2_POS                                       RBA_REG_VADC_UL(18)
#define RBA_REG_VADC_GxBFLS_BFS2_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxBFLS_BFS3 (w) */
#define RBA_REG_VADC_GxBFLS_BFS3_POS                                       RBA_REG_VADC_UL(19)
#define RBA_REG_VADC_GxBFLS_BFS3_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxBFLC_BFM0 (rw) */
#define RBA_REG_VADC_GxBFLC_BFM0_POS                                       RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxBFLC_BFM0_LEN                                       RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxBFLC_BFM1 (rw) */
#define RBA_REG_VADC_GxBFLC_BFM1_POS                                       RBA_REG_VADC_UL(4)
#define RBA_REG_VADC_GxBFLC_BFM1_LEN                                       RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxBFLC_BFM2 (rw) */
#define RBA_REG_VADC_GxBFLC_BFM2_POS                                       RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_GxBFLC_BFM2_LEN                                       RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxBFLC_BFM3 (rw) */
#define RBA_REG_VADC_GxBFLC_BFM3_POS                                       RBA_REG_VADC_UL(12)
#define RBA_REG_VADC_GxBFLC_BFM3_LEN                                       RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxQCTRL0_SRCRESREG (rw) */
#define RBA_REG_VADC_GxQCTRL0_SRCRESREG_POS                                RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxQCTRL0_SRCRESREG_LEN                                RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxQCTRL0_XTSEL (rw) */
#define RBA_REG_VADC_GxQCTRL0_XTSEL_POS                                    RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_GxQCTRL0_XTSEL_LEN                                    RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxQCTRL0_XTLVL (rh) */
#define RBA_REG_VADC_GxQCTRL0_XTLVL_POS                                    RBA_REG_VADC_UL(12)
#define RBA_REG_VADC_GxQCTRL0_XTLVL_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxQCTRL0_XTMODE (rw) */
#define RBA_REG_VADC_GxQCTRL0_XTMODE_POS                                   RBA_REG_VADC_UL(13)
#define RBA_REG_VADC_GxQCTRL0_XTMODE_LEN                                   RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_GxQCTRL0_XTWC (w) */
#define RBA_REG_VADC_GxQCTRL0_XTWC_POS                                     RBA_REG_VADC_UL(15)
#define RBA_REG_VADC_GxQCTRL0_XTWC_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxQCTRL0_GTSEL (rw) */
#define RBA_REG_VADC_GxQCTRL0_GTSEL_POS                                    RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_GxQCTRL0_GTSEL_LEN                                    RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxQCTRL0_GTLVL (rh) */
#define RBA_REG_VADC_GxQCTRL0_GTLVL_POS                                    RBA_REG_VADC_UL(20)
#define RBA_REG_VADC_GxQCTRL0_GTLVL_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxQCTRL0_GTWC (w) */
#define RBA_REG_VADC_GxQCTRL0_GTWC_POS                                     RBA_REG_VADC_UL(23)
#define RBA_REG_VADC_GxQCTRL0_GTWC_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxQCTRL0_TMEN (rw) */
#define RBA_REG_VADC_GxQCTRL0_TMEN_POS                                     RBA_REG_VADC_UL(28)
#define RBA_REG_VADC_GxQCTRL0_TMEN_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxQCTRL0_TMWC (w) */
#define RBA_REG_VADC_GxQCTRL0_TMWC_POS                                     RBA_REG_VADC_UL(31)
#define RBA_REG_VADC_GxQCTRL0_TMWC_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxQMR0_ENGT (rw) */
#define RBA_REG_VADC_GxQMR0_ENGT_POS                                       RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxQMR0_ENGT_LEN                                       RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_GxQMR0_ENTR (rw) */
#define RBA_REG_VADC_GxQMR0_ENTR_POS                                       RBA_REG_VADC_UL(2)
#define RBA_REG_VADC_GxQMR0_ENTR_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxQMR0_CLRV (w) */
#define RBA_REG_VADC_GxQMR0_CLRV_POS                                       RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_GxQMR0_CLRV_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxQMR0_TREV (w) */
#define RBA_REG_VADC_GxQMR0_TREV_POS                                       RBA_REG_VADC_UL(9)
#define RBA_REG_VADC_GxQMR0_TREV_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxQMR0_FLUSH (w) */
#define RBA_REG_VADC_GxQMR0_FLUSH_POS                                      RBA_REG_VADC_UL(10)
#define RBA_REG_VADC_GxQMR0_FLUSH_LEN                                      RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxQMR0_CEV (w) */
#define RBA_REG_VADC_GxQMR0_CEV_POS                                        RBA_REG_VADC_UL(11)
#define RBA_REG_VADC_GxQMR0_CEV_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxQMR0_RPTDIS (rw) */
#define RBA_REG_VADC_GxQMR0_RPTDIS_POS                                     RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_GxQMR0_RPTDIS_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxQSR0_FILL (rh) */
#define RBA_REG_VADC_GxQSR0_FILL_POS                                       RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxQSR0_FILL_LEN                                       RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxQSR0_EMPTY (rh) */
#define RBA_REG_VADC_GxQSR0_EMPTY_POS                                      RBA_REG_VADC_UL(5)
#define RBA_REG_VADC_GxQSR0_EMPTY_LEN                                      RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxQSR0_REQGT (rh) */
#define RBA_REG_VADC_GxQSR0_REQGT_POS                                      RBA_REG_VADC_UL(7)
#define RBA_REG_VADC_GxQSR0_REQGT_LEN                                      RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxQSR0_EV (rh) */
#define RBA_REG_VADC_GxQSR0_EV_POS                                         RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_GxQSR0_EV_LEN                                         RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxQ0R0_REQCHNR (rh) */
#define RBA_REG_VADC_GxQ0R0_REQCHNR_POS                                    RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxQ0R0_REQCHNR_LEN                                    RBA_REG_VADC_UL(5)

/* RBA_REG_VADC_GxQ0R0_RF (rh) */
#define RBA_REG_VADC_GxQ0R0_RF_POS                                         RBA_REG_VADC_UL(5)
#define RBA_REG_VADC_GxQ0R0_RF_LEN                                         RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxQ0R0_ENSI (rh) */
#define RBA_REG_VADC_GxQ0R0_ENSI_POS                                       RBA_REG_VADC_UL(6)
#define RBA_REG_VADC_GxQ0R0_ENSI_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxQ0R0_EXTR (rh) */
#define RBA_REG_VADC_GxQ0R0_EXTR_POS                                       RBA_REG_VADC_UL(7)
#define RBA_REG_VADC_GxQ0R0_EXTR_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxQ0R0_V (rh) */
#define RBA_REG_VADC_GxQ0R0_V_POS                                          RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_GxQ0R0_V_LEN                                          RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxQBUR0_REQCHNR (rh) */
#define RBA_REG_VADC_GxQBUR0_REQCHNR_POS                                   RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxQBUR0_REQCHNR_LEN                                   RBA_REG_VADC_UL(5)

/* RBA_REG_VADC_GxQBUR0_RF (rh) */
#define RBA_REG_VADC_GxQBUR0_RF_POS                                        RBA_REG_VADC_UL(5)
#define RBA_REG_VADC_GxQBUR0_RF_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxQBUR0_ENSI (rh) */
#define RBA_REG_VADC_GxQBUR0_ENSI_POS                                      RBA_REG_VADC_UL(6)
#define RBA_REG_VADC_GxQBUR0_ENSI_LEN                                      RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxQBUR0_EXTR (rh) */
#define RBA_REG_VADC_GxQBUR0_EXTR_POS                                      RBA_REG_VADC_UL(7)
#define RBA_REG_VADC_GxQBUR0_EXTR_LEN                                      RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxQBUR0_V (rh) */
#define RBA_REG_VADC_GxQBUR0_V_POS                                         RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_GxQBUR0_V_LEN                                         RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxQBUR0_R (r) */
#define RBA_REG_VADC_GxQBUR0_R_POS                                         RBA_REG_VADC_UL(9)
#define RBA_REG_VADC_GxQBUR0_R_LEN                                         RBA_REG_VADC_UL(23)

/* RBA_REG_VADC_GxASCTRL_SRCRESREG (rw) */
#define RBA_REG_VADC_GxASCTRL_SRCRESREG_POS                                RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxASCTRL_SRCRESREG_LEN                                RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxASCTRL_XTSEL (rw) */
#define RBA_REG_VADC_GxASCTRL_XTSEL_POS                                    RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_GxASCTRL_XTSEL_LEN                                    RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxASCTRL_XTLVL (rh) */
#define RBA_REG_VADC_GxASCTRL_XTLVL_POS                                    RBA_REG_VADC_UL(12)
#define RBA_REG_VADC_GxASCTRL_XTLVL_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxASCTRL_XTMODE (rw) */
#define RBA_REG_VADC_GxASCTRL_XTMODE_POS                                   RBA_REG_VADC_UL(13)
#define RBA_REG_VADC_GxASCTRL_XTMODE_LEN                                   RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_GxASCTRL_XTWC (w) */
#define RBA_REG_VADC_GxASCTRL_XTWC_POS                                     RBA_REG_VADC_UL(15)
#define RBA_REG_VADC_GxASCTRL_XTWC_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxASCTRL_GTSEL (rw) */
#define RBA_REG_VADC_GxASCTRL_GTSEL_POS                                    RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_GxASCTRL_GTSEL_LEN                                    RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxASCTRL_GTLVL (rh) */
#define RBA_REG_VADC_GxASCTRL_GTLVL_POS                                    RBA_REG_VADC_UL(20)
#define RBA_REG_VADC_GxASCTRL_GTLVL_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxASCTRL_GTWC (w) */
#define RBA_REG_VADC_GxASCTRL_GTWC_POS                                     RBA_REG_VADC_UL(23)
#define RBA_REG_VADC_GxASCTRL_GTWC_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxASCTRL_TMEN (rw) */
#define RBA_REG_VADC_GxASCTRL_TMEN_POS                                     RBA_REG_VADC_UL(28)
#define RBA_REG_VADC_GxASCTRL_TMEN_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxASCTRL_TMWC (w) */
#define RBA_REG_VADC_GxASCTRL_TMWC_POS                                     RBA_REG_VADC_UL(31)
#define RBA_REG_VADC_GxASCTRL_TMWC_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxASMR_ENGT (rw) */
#define RBA_REG_VADC_GxASMR_ENGT_POS                                       RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxASMR_ENGT_LEN                                       RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_GxASMR_ENTR (rw) */
#define RBA_REG_VADC_GxASMR_ENTR_POS                                       RBA_REG_VADC_UL(2)
#define RBA_REG_VADC_GxASMR_ENTR_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxASMR_ENSI (rw) */
#define RBA_REG_VADC_GxASMR_ENSI_POS                                       RBA_REG_VADC_UL(3)
#define RBA_REG_VADC_GxASMR_ENSI_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxASMR_SCAN (rw) */
#define RBA_REG_VADC_GxASMR_SCAN_POS                                       RBA_REG_VADC_UL(4)
#define RBA_REG_VADC_GxASMR_SCAN_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxASMR_LDM (rw) */
#define RBA_REG_VADC_GxASMR_LDM_POS                                        RBA_REG_VADC_UL(5)
#define RBA_REG_VADC_GxASMR_LDM_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxASMR_REQGT (rh) */
#define RBA_REG_VADC_GxASMR_REQGT_POS                                      RBA_REG_VADC_UL(7)
#define RBA_REG_VADC_GxASMR_REQGT_LEN                                      RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxASMR_CLRPND (w) */
#define RBA_REG_VADC_GxASMR_CLRPND_POS                                     RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_GxASMR_CLRPND_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxASMR_LDEV (w) */
#define RBA_REG_VADC_GxASMR_LDEV_POS                                       RBA_REG_VADC_UL(9)
#define RBA_REG_VADC_GxASMR_LDEV_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxASMR_RPTDIS (rw) */
#define RBA_REG_VADC_GxASMR_RPTDIS_POS                                     RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_GxASMR_RPTDIS_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxASSEL_CHSEL (rw) */
#define RBA_REG_VADC_GxASSEL_CHSEL_POS                                     RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxASSEL_CHSEL_LEN                                     RBA_REG_VADC_UL(32)

/* RBA_REG_VADC_GxASPND_CHPND (rw) */
#define RBA_REG_VADC_GxASPND_CHPND_POS                                     RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxASPND_CHPND_LEN                                     RBA_REG_VADC_UL(32)

/* RBA_REG_VADC_GxCEFLAG_CEV0 (rwh) */
#define RBA_REG_VADC_GxCEFLAG_CEV0_POS                                     RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxCEFLAG_CEV0_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCEFLAG_CEV1 (rwh) */
#define RBA_REG_VADC_GxCEFLAG_CEV1_POS                                     RBA_REG_VADC_UL(1)
#define RBA_REG_VADC_GxCEFLAG_CEV1_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCEFLAG_CEV2 (rwh) */
#define RBA_REG_VADC_GxCEFLAG_CEV2_POS                                     RBA_REG_VADC_UL(2)
#define RBA_REG_VADC_GxCEFLAG_CEV2_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCEFLAG_CEV3 (rwh) */
#define RBA_REG_VADC_GxCEFLAG_CEV3_POS                                     RBA_REG_VADC_UL(3)
#define RBA_REG_VADC_GxCEFLAG_CEV3_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCEFLAG_CEV4 (rwh) */
#define RBA_REG_VADC_GxCEFLAG_CEV4_POS                                     RBA_REG_VADC_UL(4)
#define RBA_REG_VADC_GxCEFLAG_CEV4_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCEFLAG_CEV5 (rwh) */
#define RBA_REG_VADC_GxCEFLAG_CEV5_POS                                     RBA_REG_VADC_UL(5)
#define RBA_REG_VADC_GxCEFLAG_CEV5_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCEFLAG_CEV6 (rwh) */
#define RBA_REG_VADC_GxCEFLAG_CEV6_POS                                     RBA_REG_VADC_UL(6)
#define RBA_REG_VADC_GxCEFLAG_CEV6_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCEFLAG_CEV7 (rwh) */
#define RBA_REG_VADC_GxCEFLAG_CEV7_POS                                     RBA_REG_VADC_UL(7)
#define RBA_REG_VADC_GxCEFLAG_CEV7_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFLAG_REV0 (rwh) */
#define RBA_REG_VADC_GxREFLAG_REV0_POS                                     RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxREFLAG_REV0_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFLAG_REV1 (rwh) */
#define RBA_REG_VADC_GxREFLAG_REV1_POS                                     RBA_REG_VADC_UL(1)
#define RBA_REG_VADC_GxREFLAG_REV1_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFLAG_REV2 (rwh) */
#define RBA_REG_VADC_GxREFLAG_REV2_POS                                     RBA_REG_VADC_UL(2)
#define RBA_REG_VADC_GxREFLAG_REV2_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFLAG_REV3 (rwh) */
#define RBA_REG_VADC_GxREFLAG_REV3_POS                                     RBA_REG_VADC_UL(3)
#define RBA_REG_VADC_GxREFLAG_REV3_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFLAG_REV4 (rwh) */
#define RBA_REG_VADC_GxREFLAG_REV4_POS                                     RBA_REG_VADC_UL(4)
#define RBA_REG_VADC_GxREFLAG_REV4_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFLAG_REV5 (rwh) */
#define RBA_REG_VADC_GxREFLAG_REV5_POS                                     RBA_REG_VADC_UL(5)
#define RBA_REG_VADC_GxREFLAG_REV5_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFLAG_REV6 (rwh) */
#define RBA_REG_VADC_GxREFLAG_REV6_POS                                     RBA_REG_VADC_UL(6)
#define RBA_REG_VADC_GxREFLAG_REV6_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFLAG_REV7 (rwh) */
#define RBA_REG_VADC_GxREFLAG_REV7_POS                                     RBA_REG_VADC_UL(7)
#define RBA_REG_VADC_GxREFLAG_REV7_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFLAG_REV8 (rwh) */
#define RBA_REG_VADC_GxREFLAG_REV8_POS                                     RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_GxREFLAG_REV8_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFLAG_REV9 (rwh) */
#define RBA_REG_VADC_GxREFLAG_REV9_POS                                     RBA_REG_VADC_UL(9)
#define RBA_REG_VADC_GxREFLAG_REV9_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFLAG_REV10 (rwh) */
#define RBA_REG_VADC_GxREFLAG_REV10_POS                                    RBA_REG_VADC_UL(10)
#define RBA_REG_VADC_GxREFLAG_REV10_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFLAG_REV11 (rwh) */
#define RBA_REG_VADC_GxREFLAG_REV11_POS                                    RBA_REG_VADC_UL(11)
#define RBA_REG_VADC_GxREFLAG_REV11_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFLAG_REV12 (rwh) */
#define RBA_REG_VADC_GxREFLAG_REV12_POS                                    RBA_REG_VADC_UL(12)
#define RBA_REG_VADC_GxREFLAG_REV12_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFLAG_REV13 (rwh) */
#define RBA_REG_VADC_GxREFLAG_REV13_POS                                    RBA_REG_VADC_UL(13)
#define RBA_REG_VADC_GxREFLAG_REV13_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFLAG_REV14 (rwh) */
#define RBA_REG_VADC_GxREFLAG_REV14_POS                                    RBA_REG_VADC_UL(14)
#define RBA_REG_VADC_GxREFLAG_REV14_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFLAG_REV15 (rwh) */
#define RBA_REG_VADC_GxREFLAG_REV15_POS                                    RBA_REG_VADC_UL(15)
#define RBA_REG_VADC_GxREFLAG_REV15_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxSEFLAG_SEV0 (rwh) */
#define RBA_REG_VADC_GxSEFLAG_SEV0_POS                                     RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxSEFLAG_SEV0_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxSEFLAG_SEV1 (rwh) */
#define RBA_REG_VADC_GxSEFLAG_SEV1_POS                                     RBA_REG_VADC_UL(1)
#define RBA_REG_VADC_GxSEFLAG_SEV1_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCEFCLR_CEV0 (w) */
#define RBA_REG_VADC_GxCEFCLR_CEV0_POS                                     RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxCEFCLR_CEV0_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCEFCLR_CEV1 (w) */
#define RBA_REG_VADC_GxCEFCLR_CEV1_POS                                     RBA_REG_VADC_UL(1)
#define RBA_REG_VADC_GxCEFCLR_CEV1_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCEFCLR_CEV2 (w) */
#define RBA_REG_VADC_GxCEFCLR_CEV2_POS                                     RBA_REG_VADC_UL(2)
#define RBA_REG_VADC_GxCEFCLR_CEV2_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCEFCLR_CEV3 (w) */
#define RBA_REG_VADC_GxCEFCLR_CEV3_POS                                     RBA_REG_VADC_UL(3)
#define RBA_REG_VADC_GxCEFCLR_CEV3_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCEFCLR_CEV4 (w) */
#define RBA_REG_VADC_GxCEFCLR_CEV4_POS                                     RBA_REG_VADC_UL(4)
#define RBA_REG_VADC_GxCEFCLR_CEV4_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCEFCLR_CEV5 (w) */
#define RBA_REG_VADC_GxCEFCLR_CEV5_POS                                     RBA_REG_VADC_UL(5)
#define RBA_REG_VADC_GxCEFCLR_CEV5_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCEFCLR_CEV6 (w) */
#define RBA_REG_VADC_GxCEFCLR_CEV6_POS                                     RBA_REG_VADC_UL(6)
#define RBA_REG_VADC_GxCEFCLR_CEV6_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCEFCLR_CEV7 (w) */
#define RBA_REG_VADC_GxCEFCLR_CEV7_POS                                     RBA_REG_VADC_UL(7)
#define RBA_REG_VADC_GxCEFCLR_CEV7_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFCLR_REV0 (w) */
#define RBA_REG_VADC_GxREFCLR_REV0_POS                                     RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxREFCLR_REV0_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFCLR_REV1 (w) */
#define RBA_REG_VADC_GxREFCLR_REV1_POS                                     RBA_REG_VADC_UL(1)
#define RBA_REG_VADC_GxREFCLR_REV1_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFCLR_REV2 (w) */
#define RBA_REG_VADC_GxREFCLR_REV2_POS                                     RBA_REG_VADC_UL(2)
#define RBA_REG_VADC_GxREFCLR_REV2_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFCLR_REV3 (w) */
#define RBA_REG_VADC_GxREFCLR_REV3_POS                                     RBA_REG_VADC_UL(3)
#define RBA_REG_VADC_GxREFCLR_REV3_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFCLR_REV4 (w) */
#define RBA_REG_VADC_GxREFCLR_REV4_POS                                     RBA_REG_VADC_UL(4)
#define RBA_REG_VADC_GxREFCLR_REV4_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFCLR_REV5 (w) */
#define RBA_REG_VADC_GxREFCLR_REV5_POS                                     RBA_REG_VADC_UL(5)
#define RBA_REG_VADC_GxREFCLR_REV5_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFCLR_REV6 (w) */
#define RBA_REG_VADC_GxREFCLR_REV6_POS                                     RBA_REG_VADC_UL(6)
#define RBA_REG_VADC_GxREFCLR_REV6_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFCLR_REV7 (w) */
#define RBA_REG_VADC_GxREFCLR_REV7_POS                                     RBA_REG_VADC_UL(7)
#define RBA_REG_VADC_GxREFCLR_REV7_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFCLR_REV8 (w) */
#define RBA_REG_VADC_GxREFCLR_REV8_POS                                     RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_GxREFCLR_REV8_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFCLR_REV9 (w) */
#define RBA_REG_VADC_GxREFCLR_REV9_POS                                     RBA_REG_VADC_UL(9)
#define RBA_REG_VADC_GxREFCLR_REV9_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFCLR_REV10 (w) */
#define RBA_REG_VADC_GxREFCLR_REV10_POS                                    RBA_REG_VADC_UL(10)
#define RBA_REG_VADC_GxREFCLR_REV10_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFCLR_REV11 (w) */
#define RBA_REG_VADC_GxREFCLR_REV11_POS                                    RBA_REG_VADC_UL(11)
#define RBA_REG_VADC_GxREFCLR_REV11_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFCLR_REV12 (w) */
#define RBA_REG_VADC_GxREFCLR_REV12_POS                                    RBA_REG_VADC_UL(12)
#define RBA_REG_VADC_GxREFCLR_REV12_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFCLR_REV13 (w) */
#define RBA_REG_VADC_GxREFCLR_REV13_POS                                    RBA_REG_VADC_UL(13)
#define RBA_REG_VADC_GxREFCLR_REV13_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFCLR_REV14 (w) */
#define RBA_REG_VADC_GxREFCLR_REV14_POS                                    RBA_REG_VADC_UL(14)
#define RBA_REG_VADC_GxREFCLR_REV14_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFCLR_REV15 (w) */
#define RBA_REG_VADC_GxREFCLR_REV15_POS                                    RBA_REG_VADC_UL(15)
#define RBA_REG_VADC_GxREFCLR_REV15_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxSEFCLR_SEV0 (w) */
#define RBA_REG_VADC_GxSEFCLR_SEV0_POS                                     RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxSEFCLR_SEV0_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxSEFCLR_SEV1 (w) */
#define RBA_REG_VADC_GxSEFCLR_SEV1_POS                                     RBA_REG_VADC_UL(1)
#define RBA_REG_VADC_GxSEFCLR_SEV1_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCEVNP0_CEV0NP (rw) */
#define RBA_REG_VADC_GxCEVNP0_CEV0NP_POS                                   RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxCEVNP0_CEV0NP_LEN                                   RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxCEVNP0_CEV1NP (rw) */
#define RBA_REG_VADC_GxCEVNP0_CEV1NP_POS                                   RBA_REG_VADC_UL(4)
#define RBA_REG_VADC_GxCEVNP0_CEV1NP_LEN                                   RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxCEVNP0_CEV2NP (rw) */
#define RBA_REG_VADC_GxCEVNP0_CEV2NP_POS                                   RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_GxCEVNP0_CEV2NP_LEN                                   RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxCEVNP0_CEV3NP (rw) */
#define RBA_REG_VADC_GxCEVNP0_CEV3NP_POS                                   RBA_REG_VADC_UL(12)
#define RBA_REG_VADC_GxCEVNP0_CEV3NP_LEN                                   RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxCEVNP0_CEV4NP (rw) */
#define RBA_REG_VADC_GxCEVNP0_CEV4NP_POS                                   RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_GxCEVNP0_CEV4NP_LEN                                   RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxCEVNP0_CEV5NP (rw) */
#define RBA_REG_VADC_GxCEVNP0_CEV5NP_POS                                   RBA_REG_VADC_UL(20)
#define RBA_REG_VADC_GxCEVNP0_CEV5NP_LEN                                   RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxCEVNP0_CEV6NP (rw) */
#define RBA_REG_VADC_GxCEVNP0_CEV6NP_POS                                   RBA_REG_VADC_UL(24)
#define RBA_REG_VADC_GxCEVNP0_CEV6NP_LEN                                   RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxCEVNP0_CEV7NP (rw) */
#define RBA_REG_VADC_GxCEVNP0_CEV7NP_POS                                   RBA_REG_VADC_UL(28)
#define RBA_REG_VADC_GxCEVNP0_CEV7NP_LEN                                   RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxREVNP0_REV0NP (rw) */
#define RBA_REG_VADC_GxREVNP0_REV0NP_POS                                   RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxREVNP0_REV0NP_LEN                                   RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxREVNP0_REV1NP (rw) */
#define RBA_REG_VADC_GxREVNP0_REV1NP_POS                                   RBA_REG_VADC_UL(4)
#define RBA_REG_VADC_GxREVNP0_REV1NP_LEN                                   RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxREVNP0_REV2NP (rw) */
#define RBA_REG_VADC_GxREVNP0_REV2NP_POS                                   RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_GxREVNP0_REV2NP_LEN                                   RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxREVNP0_REV3NP (rw) */
#define RBA_REG_VADC_GxREVNP0_REV3NP_POS                                   RBA_REG_VADC_UL(12)
#define RBA_REG_VADC_GxREVNP0_REV3NP_LEN                                   RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxREVNP0_REV4NP (rw) */
#define RBA_REG_VADC_GxREVNP0_REV4NP_POS                                   RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_GxREVNP0_REV4NP_LEN                                   RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxREVNP0_REV5NP (rw) */
#define RBA_REG_VADC_GxREVNP0_REV5NP_POS                                   RBA_REG_VADC_UL(20)
#define RBA_REG_VADC_GxREVNP0_REV5NP_LEN                                   RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxREVNP0_REV6NP (rw) */
#define RBA_REG_VADC_GxREVNP0_REV6NP_POS                                   RBA_REG_VADC_UL(24)
#define RBA_REG_VADC_GxREVNP0_REV6NP_LEN                                   RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxREVNP0_REV7NP (rw) */
#define RBA_REG_VADC_GxREVNP0_REV7NP_POS                                   RBA_REG_VADC_UL(28)
#define RBA_REG_VADC_GxREVNP0_REV7NP_LEN                                   RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxREVNP1_REV8NP (rw) */
#define RBA_REG_VADC_GxREVNP1_REV8NP_POS                                   RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxREVNP1_REV8NP_LEN                                   RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxREVNP1_REV9NP (rw) */
#define RBA_REG_VADC_GxREVNP1_REV9NP_POS                                   RBA_REG_VADC_UL(4)
#define RBA_REG_VADC_GxREVNP1_REV9NP_LEN                                   RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxREVNP1_REV10NP (rw) */
#define RBA_REG_VADC_GxREVNP1_REV10NP_POS                                  RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_GxREVNP1_REV10NP_LEN                                  RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxREVNP1_REV11NP (rw) */
#define RBA_REG_VADC_GxREVNP1_REV11NP_POS                                  RBA_REG_VADC_UL(12)
#define RBA_REG_VADC_GxREVNP1_REV11NP_LEN                                  RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxREVNP1_REV12NP (rw) */
#define RBA_REG_VADC_GxREVNP1_REV12NP_POS                                  RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_GxREVNP1_REV12NP_LEN                                  RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxREVNP1_REV13NP (rw) */
#define RBA_REG_VADC_GxREVNP1_REV13NP_POS                                  RBA_REG_VADC_UL(20)
#define RBA_REG_VADC_GxREVNP1_REV13NP_LEN                                  RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxREVNP1_REV14NP (rw) */
#define RBA_REG_VADC_GxREVNP1_REV14NP_POS                                  RBA_REG_VADC_UL(24)
#define RBA_REG_VADC_GxREVNP1_REV14NP_LEN                                  RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxREVNP1_REV15NP (rw) */
#define RBA_REG_VADC_GxREVNP1_REV15NP_POS                                  RBA_REG_VADC_UL(28)
#define RBA_REG_VADC_GxREVNP1_REV15NP_LEN                                  RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxSEVNP_SEV0NP (rw) */
#define RBA_REG_VADC_GxSEVNP_SEV0NP_POS                                    RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxSEVNP_SEV0NP_LEN                                    RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxSEVNP_SEV1NP (rw) */
#define RBA_REG_VADC_GxSEVNP_SEV1NP_POS                                    RBA_REG_VADC_UL(4)
#define RBA_REG_VADC_GxSEVNP_SEV1NP_LEN                                    RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxSRACT_AGSR0 (w) */
#define RBA_REG_VADC_GxSRACT_AGSR0_POS                                     RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxSRACT_AGSR0_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxSRACT_AGSR1 (w) */
#define RBA_REG_VADC_GxSRACT_AGSR1_POS                                     RBA_REG_VADC_UL(1)
#define RBA_REG_VADC_GxSRACT_AGSR1_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxSRACT_AGSR2 (w) */
#define RBA_REG_VADC_GxSRACT_AGSR2_POS                                     RBA_REG_VADC_UL(2)
#define RBA_REG_VADC_GxSRACT_AGSR2_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxSRACT_AGSR3 (w) */
#define RBA_REG_VADC_GxSRACT_AGSR3_POS                                     RBA_REG_VADC_UL(3)
#define RBA_REG_VADC_GxSRACT_AGSR3_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxSRACT_ASSR0 (w) */
#define RBA_REG_VADC_GxSRACT_ASSR0_POS                                     RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_GxSRACT_ASSR0_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxSRACT_ASSR1 (w) */
#define RBA_REG_VADC_GxSRACT_ASSR1_POS                                     RBA_REG_VADC_UL(9)
#define RBA_REG_VADC_GxSRACT_ASSR1_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxSRACT_ASSR2 (w) */
#define RBA_REG_VADC_GxSRACT_ASSR2_POS                                     RBA_REG_VADC_UL(10)
#define RBA_REG_VADC_GxSRACT_ASSR2_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxSRACT_ASSR3 (w) */
#define RBA_REG_VADC_GxSRACT_ASSR3_POS                                     RBA_REG_VADC_UL(11)
#define RBA_REG_VADC_GxSRACT_ASSR3_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxEMUXCTR_EMUXSET (rw) */
#define RBA_REG_VADC_GxEMUXCTR_EMUXSET_POS                                 RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxEMUXCTR_EMUXSET_LEN                                 RBA_REG_VADC_UL(3)

/* RBA_REG_VADC_GxEMUXCTR_EMUXACT (rh) */
#define RBA_REG_VADC_GxEMUXCTR_EMUXACT_POS                                 RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_GxEMUXCTR_EMUXACT_LEN                                 RBA_REG_VADC_UL(3)

/* RBA_REG_VADC_GxEMUXCTR_EMUXCH (rw) */
#define RBA_REG_VADC_GxEMUXCTR_EMUXCH_POS                                  RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_GxEMUXCTR_EMUXCH_LEN                                  RBA_REG_VADC_UL(10)

/* RBA_REG_VADC_GxEMUXCTR_EMUXMODE (rw) */
#define RBA_REG_VADC_GxEMUXCTR_EMUXMODE_POS                                RBA_REG_VADC_UL(26)
#define RBA_REG_VADC_GxEMUXCTR_EMUXMODE_LEN                                RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_GxEMUXCTR_EMXCOD (rw) */
#define RBA_REG_VADC_GxEMUXCTR_EMXCOD_POS                                  RBA_REG_VADC_UL(28)
#define RBA_REG_VADC_GxEMUXCTR_EMXCOD_LEN                                  RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxEMUXCTR_EMXST (rw) */
#define RBA_REG_VADC_GxEMUXCTR_EMXST_POS                                   RBA_REG_VADC_UL(29)
#define RBA_REG_VADC_GxEMUXCTR_EMXST_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxEMUXCTR_EMXCSS (r) */
#define RBA_REG_VADC_GxEMUXCTR_EMXCSS_POS                                  RBA_REG_VADC_UL(30)
#define RBA_REG_VADC_GxEMUXCTR_EMXCSS_LEN                                  RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxEMUXCTR_EMXWC (w) */
#define RBA_REG_VADC_GxEMUXCTR_EMXWC_POS                                   RBA_REG_VADC_UL(31)
#define RBA_REG_VADC_GxEMUXCTR_EMXWC_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxVFR_VF0 (rwh) */
#define RBA_REG_VADC_GxVFR_VF0_POS                                         RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxVFR_VF0_LEN                                         RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxVFR_VF1 (rwh) */
#define RBA_REG_VADC_GxVFR_VF1_POS                                         RBA_REG_VADC_UL(1)
#define RBA_REG_VADC_GxVFR_VF1_LEN                                         RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxVFR_VF2 (rwh) */
#define RBA_REG_VADC_GxVFR_VF2_POS                                         RBA_REG_VADC_UL(2)
#define RBA_REG_VADC_GxVFR_VF2_LEN                                         RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxVFR_VF3 (rwh) */
#define RBA_REG_VADC_GxVFR_VF3_POS                                         RBA_REG_VADC_UL(3)
#define RBA_REG_VADC_GxVFR_VF3_LEN                                         RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxVFR_VF4 (rwh) */
#define RBA_REG_VADC_GxVFR_VF4_POS                                         RBA_REG_VADC_UL(4)
#define RBA_REG_VADC_GxVFR_VF4_LEN                                         RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxVFR_VF5 (rwh) */
#define RBA_REG_VADC_GxVFR_VF5_POS                                         RBA_REG_VADC_UL(5)
#define RBA_REG_VADC_GxVFR_VF5_LEN                                         RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxVFR_VF6 (rwh) */
#define RBA_REG_VADC_GxVFR_VF6_POS                                         RBA_REG_VADC_UL(6)
#define RBA_REG_VADC_GxVFR_VF6_LEN                                         RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxVFR_VF7 (rwh) */
#define RBA_REG_VADC_GxVFR_VF7_POS                                         RBA_REG_VADC_UL(7)
#define RBA_REG_VADC_GxVFR_VF7_LEN                                         RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxVFR_VF8 (rwh) */
#define RBA_REG_VADC_GxVFR_VF8_POS                                         RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_GxVFR_VF8_LEN                                         RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxVFR_VF9 (rwh) */
#define RBA_REG_VADC_GxVFR_VF9_POS                                         RBA_REG_VADC_UL(9)
#define RBA_REG_VADC_GxVFR_VF9_LEN                                         RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxVFR_VF10 (rwh) */
#define RBA_REG_VADC_GxVFR_VF10_POS                                        RBA_REG_VADC_UL(10)
#define RBA_REG_VADC_GxVFR_VF10_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxVFR_VF11 (rwh) */
#define RBA_REG_VADC_GxVFR_VF11_POS                                        RBA_REG_VADC_UL(11)
#define RBA_REG_VADC_GxVFR_VF11_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxVFR_VF12 (rwh) */
#define RBA_REG_VADC_GxVFR_VF12_POS                                        RBA_REG_VADC_UL(12)
#define RBA_REG_VADC_GxVFR_VF12_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxVFR_VF13 (rwh) */
#define RBA_REG_VADC_GxVFR_VF13_POS                                        RBA_REG_VADC_UL(13)
#define RBA_REG_VADC_GxVFR_VF13_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxVFR_VF14 (rwh) */
#define RBA_REG_VADC_GxVFR_VF14_POS                                        RBA_REG_VADC_UL(14)
#define RBA_REG_VADC_GxVFR_VF14_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxVFR_VF15 (rwh) */
#define RBA_REG_VADC_GxVFR_VF15_POS                                        RBA_REG_VADC_UL(15)
#define RBA_REG_VADC_GxVFR_VF15_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHCTRy_ICLSEL (rw) */
#define RBA_REG_VADC_GxCHCTRy_ICLSEL_POS                                   RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxCHCTRy_ICLSEL_LEN                                   RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_GxCHCTRy_BNDSELL (rw) */
#define RBA_REG_VADC_GxCHCTRy_BNDSELL_POS                                  RBA_REG_VADC_UL(4)
#define RBA_REG_VADC_GxCHCTRy_BNDSELL_LEN                                  RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_GxCHCTRy_BNDSELU (rw) */
#define RBA_REG_VADC_GxCHCTRy_BNDSELU_POS                                  RBA_REG_VADC_UL(6)
#define RBA_REG_VADC_GxCHCTRy_BNDSELU_LEN                                  RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_GxCHCTRy_CHEVMODE (rw) */
#define RBA_REG_VADC_GxCHCTRy_CHEVMODE_POS                                 RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_GxCHCTRy_CHEVMODE_LEN                                 RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_GxCHCTRy_SYNC (rw) */
#define RBA_REG_VADC_GxCHCTRy_SYNC_POS                                     RBA_REG_VADC_UL(10)
#define RBA_REG_VADC_GxCHCTRy_SYNC_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHCTRy_REFSEL (rw) */
#define RBA_REG_VADC_GxCHCTRy_REFSEL_POS                                   RBA_REG_VADC_UL(11)
#define RBA_REG_VADC_GxCHCTRy_REFSEL_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHCTRy_BNDSELX (rw) */
#define RBA_REG_VADC_GxCHCTRy_BNDSELX_POS                                  RBA_REG_VADC_UL(12)
#define RBA_REG_VADC_GxCHCTRy_BNDSELX_LEN                                  RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxCHCTRy_RESREG (rw) */
#define RBA_REG_VADC_GxCHCTRy_RESREG_POS                                   RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_GxCHCTRy_RESREG_LEN                                   RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxCHCTRy_RESTBS (rw) */
#define RBA_REG_VADC_GxCHCTRy_RESTBS_POS                                   RBA_REG_VADC_UL(20)
#define RBA_REG_VADC_GxCHCTRy_RESTBS_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHCTRy_RESPOS (rw) */
#define RBA_REG_VADC_GxCHCTRy_RESPOS_POS                                   RBA_REG_VADC_UL(21)
#define RBA_REG_VADC_GxCHCTRy_RESPOS_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHCTRy_BWDCH (rw) */
#define RBA_REG_VADC_GxCHCTRy_BWDCH_POS                                    RBA_REG_VADC_UL(28)
#define RBA_REG_VADC_GxCHCTRy_BWDCH_LEN                                    RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_GxCHCTRy_BWDEN (rw) */
#define RBA_REG_VADC_GxCHCTRy_BWDEN_POS                                    RBA_REG_VADC_UL(30)
#define RBA_REG_VADC_GxCHCTRy_BWDEN_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxRCRy_DRCTR (rw) */
#define RBA_REG_VADC_GxRCRy_DRCTR_POS                                      RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_GxRCRy_DRCTR_LEN                                      RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxRCRy_DMM (rw) */
#define RBA_REG_VADC_GxRCRy_DMM_POS                                        RBA_REG_VADC_UL(20)
#define RBA_REG_VADC_GxRCRy_DMM_LEN                                        RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_GxRCRy_WFR (rw) */
#define RBA_REG_VADC_GxRCRy_WFR_POS                                        RBA_REG_VADC_UL(24)
#define RBA_REG_VADC_GxRCRy_WFR_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxRCRy_FEN (rw) */
#define RBA_REG_VADC_GxRCRy_FEN_POS                                        RBA_REG_VADC_UL(25)
#define RBA_REG_VADC_GxRCRy_FEN_LEN                                        RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_GxRCRy_SRGEN (rw) */
#define RBA_REG_VADC_GxRCRy_SRGEN_POS                                      RBA_REG_VADC_UL(31)
#define RBA_REG_VADC_GxRCRy_SRGEN_LEN                                      RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxRESy_RESULT (rwh) */
#define RBA_REG_VADC_GxRESy_RESULT_POS                                     RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxRESy_RESULT_LEN                                     RBA_REG_VADC_UL(16)

/* RBA_REG_VADC_GxRESy_DRC (rh) */
#define RBA_REG_VADC_GxRESy_DRC_POS                                        RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_GxRESy_DRC_LEN                                        RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxRESy_CHNR (rh) */
#define RBA_REG_VADC_GxRESy_CHNR_POS                                       RBA_REG_VADC_UL(20)
#define RBA_REG_VADC_GxRESy_CHNR_LEN                                       RBA_REG_VADC_UL(5)

/* RBA_REG_VADC_GxRESy_EMUX (rh) */
#define RBA_REG_VADC_GxRESy_EMUX_POS                                       RBA_REG_VADC_UL(25)
#define RBA_REG_VADC_GxRESy_EMUX_LEN                                       RBA_REG_VADC_UL(3)

/* RBA_REG_VADC_GxRESy_CRS (rh) */
#define RBA_REG_VADC_GxRESy_CRS_POS                                        RBA_REG_VADC_UL(28)
#define RBA_REG_VADC_GxRESy_CRS_LEN                                        RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_GxRESy_FCR (rh) */
#define RBA_REG_VADC_GxRESy_FCR_POS                                        RBA_REG_VADC_UL(30)
#define RBA_REG_VADC_GxRESy_FCR_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxRESy_VF (rh) */
#define RBA_REG_VADC_GxRESy_VF_POS                                         RBA_REG_VADC_UL(31)
#define RBA_REG_VADC_GxRESy_VF_LEN                                         RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxRESDy_RESULT (rh) */
#define RBA_REG_VADC_GxRESDy_RESULT_POS                                    RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxRESDy_RESULT_LEN                                    RBA_REG_VADC_UL(16)

/* RBA_REG_VADC_GxRESDy_DRC (rh) */
#define RBA_REG_VADC_GxRESDy_DRC_POS                                       RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_GxRESDy_DRC_LEN                                       RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxRESDy_CHNR (rh) */
#define RBA_REG_VADC_GxRESDy_CHNR_POS                                      RBA_REG_VADC_UL(20)
#define RBA_REG_VADC_GxRESDy_CHNR_LEN                                      RBA_REG_VADC_UL(5)

/* RBA_REG_VADC_GxRESDy_EMUX (rh) */
#define RBA_REG_VADC_GxRESDy_EMUX_POS                                      RBA_REG_VADC_UL(25)
#define RBA_REG_VADC_GxRESDy_EMUX_LEN                                      RBA_REG_VADC_UL(3)

/* RBA_REG_VADC_GxRESDy_CRS (rh) */
#define RBA_REG_VADC_GxRESDy_CRS_POS                                       RBA_REG_VADC_UL(28)
#define RBA_REG_VADC_GxRESDy_CRS_LEN                                       RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_GxRESDy_FCR (rh) */
#define RBA_REG_VADC_GxRESDy_FCR_POS                                       RBA_REG_VADC_UL(30)
#define RBA_REG_VADC_GxRESDy_FCR_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxRESDy_VF (rh) */
#define RBA_REG_VADC_GxRESDy_VF_POS                                        RBA_REG_VADC_UL(31)
#define RBA_REG_VADC_GxRESDy_VF_LEN                                        RBA_REG_VADC_UL(1)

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

