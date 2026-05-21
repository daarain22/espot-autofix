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

#ifndef RBA_VADC_IFX_DEV4_H
#define RBA_VADC_IFX_DEV4_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_VADC_UL(x) x##UL
#define RBA_REG_VADC_NUM_CHL    (8)
#define RBA_REG_VADC_NUM_RSLT   (16)
#define RBA_REG_VADC_NUM_REQST  (11)
#define RBA_REG_VADC_NUM_UNIT   (11)
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module VADC on tc29x
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 GxARBCFG;                                        //Arbitration Configuration Register, Group 0
    volatile uint32 GxARBPR;                                         //Arbitration Priority Register, Group 0
    volatile uint32 GxCHASS;                                         //Channel Assignment Register, Group 0
    volatile uint32 GxRRASS;                                         //Result Assignment Register, Group 0
    volatile uint32 RESERVED18[4];                                   //reserved space
    volatile uint32 GxICLASS0;                                       //Input Class Register 0, Group 0
    volatile uint32 GxICLASS1;                                       //Input Class Register 0, Group 0
    volatile uint32 RESERVED19[2];                                   //reserved space
    volatile uint32 GxALIAS;                                         //Alias Register, Group 0
    volatile uint32 RESERVED20[1];                                   //reserved space
    volatile uint32 GxBOUND;                                         //Boundary Select Register, Group 0
    volatile uint32 RESERVED21[1];                                   //reserved space
    volatile uint32 GxSYNCTR;                                        //Synchronization Control Register, Group 0
    volatile uint32 RESERVED22[1];                                   //reserved space
    volatile uint32 GxBFL;                                           //Boundary Flag Register, Group 0
    volatile uint32 GxBFLS;                                          //Boundary Flag Software Register, Group 0
    volatile uint32 GxBFLC;                                          //Boundary Flag Control Register, Group 0
    volatile uint32 GxBFLNP;                                         //Boundary Flag Node Pointer Register, Group 0
    volatile uint32 RESERVED23[10];                                  //reserved space
    volatile uint32 GxQCTRL0;                                        //Queue 0 Source Control Register, Group 0
    volatile uint32 GxQMR0;                                          //Queue 0 Mode Register, Group 0
    volatile uint32 GxQSR0;                                          //Queue 0 Status Register, Group 0
    volatile uint32 GxQ0R0;                                          //Queue 0 Register 0, Group 0
    volatile uint32 GxQBUR0_QINR0;                                   //Queue 0 Backup Register, Group 0
    volatile uint32 RESERVED24[3];                                   //reserved space
    volatile uint32 GxASCTRL;                                        //Autoscan Source Control Register, Group 0
    volatile uint32 GxASMR;                                          //Autoscan Source Mode Register, Group 0
    volatile uint32 GxASSEL;                                         //Autoscan Source Channel Select Register, Group 0
    volatile uint32 GxASPND;                                         //Autoscan Source Pending Register, Group 0
    volatile uint32 RESERVED25[20];                                  //reserved space
    volatile uint32 GxCEFLAG;                                        //Channel Event Flag Register, Group 0
    volatile uint32 GxREFLAG;                                        //Result Event Flag Register, Group 0
    volatile uint32 GxSEFLAG;                                        //Source Event Flag Register, Group 0
    volatile uint32 RESERVED26[1];                                   //reserved space
    volatile uint32 GxCEFCLR;                                        //Channel Event Flag Clear Register, Group 0
    volatile uint32 GxREFCLR;                                        //Result Event Flag Clear Register, Group 0
    volatile uint32 GxSEFCLR;                                        //Source Event Flag Clear Register, Group 0
    volatile uint32 RESERVED27[1];                                   //reserved space
    volatile uint32 GxCEVNP0;                                        //Channel Event Node Pointer Register 0, Group 0
    volatile uint32 RESERVED28[3];                                   //reserved space
    volatile uint32 GxREVNP0;                                        //Result Event Node Pointer Register 0, Group 0
    volatile uint32 GxREVNP1;                                        //Result Event Node Pointer Register 1, Group 0
    volatile uint32 RESERVED29[2];                                   //reserved space
    volatile uint32 GxSEVNP;                                         //Source Event Node Pointer Register, Group 0
    volatile uint32 RESERVED30[1];                                   //reserved space
    volatile uint32 GxSRACT;                                         //Service Request Software Activation Trigger, Group 0
    volatile uint32 RESERVED31[9];                                   //reserved space
    volatile uint32 GxEMUXCTR;                                       //E0ternal Multiplexer Control Register, Group x
    volatile uint32 RESERVED32[1];                                   //reserved space
    volatile uint32 GxVFR;                                           //Valid Flag Register, Group 0
    volatile uint32 RESERVED33[1];                                   //reserved space
    volatile uint32 GxCHCTR[RBA_REG_VADC_NUM_CHL];                   //Group 0, Channel 0 Ctrl. Reg.
    volatile uint32 RESERVED34[24];                                  //reserved space
    volatile uint32 GxRCR[RBA_REG_VADC_NUM_RSLT];                    //Group 0 Result Control Reg. 0
    volatile uint32 RESERVED35[16];                                  //reserved space
    volatile uint32 GxRES[RBA_REG_VADC_NUM_RSLT];                    //Group 0 Result Register 0
    volatile uint32 RESERVED36[16];                                  //reserved space
    volatile uint32 GxRESD[RBA_REG_VADC_NUM_RSLT];                   //Group 0 Result Reg. 0, Debug
    volatile uint32 RESERVED37[48];                                  //reserved space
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
    volatile uint32 BRSSEL[RBA_REG_VADC_NUM_REQST];                  //[0xF0020180...0xF00201A8] : Background Request Source Channel Select Register, Group 0
    volatile uint32 RESERVED11[5];                                   //[0xF00201AC...0xF00201BF] : reserved space
    volatile uint32 BRSPND[RBA_REG_VADC_NUM_REQST];                  //[0xF00201C0...0xF00201E8] : Background Request Source Pending Register, Group 0
    volatile uint32 RESERVED12[5];                                   //[0xF00201EC...0xF00201FF] : reserved space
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
    volatile uint32 ID;                                              //Module Identification Register
    volatile uint32 RESERVED0[13];                                   //reserved space
    volatile uint32 SHSCFG;                                          //SHS Configuration Register
    volatile uint32 STEPCFG;                                         //Stepper Configuration Register
    volatile uint32 RESERVED1[14];                                   //reserved space
    volatile uint32 TIMCFG[4];                                       //Timing Configuration Register 0
    volatile uint32 RESERVED2[11];                                   //reserved space
    volatile uint32 CALCTR;                                          //Calibration Control Register
    volatile uint32 CALGC[4];                                        //Gain Calibration Control Register 0
    volatile uint32 RESERVED3[78];                                   //reserved space
} rba_Reg_VADC_Shs_tst;

typedef struct
{
    rba_Reg_VADC_Cmn_tst           CMN;
    rba_Reg_VADC_Unit_tst          UNIT[RBA_REG_VADC_NUM_UNIT];
    volatile uint32                  RESERVED177[2018];
    rba_Reg_VADC_Shs_tst           SHS[3];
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

/* RBA_REG_VADC_CLC_DISR (RW) */
#define RBA_REG_VADC_CLC_DISR_POS                                          RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_CLC_DISR_LEN                                          RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_CLC_DISS (R) */
#define RBA_REG_VADC_CLC_DISS_POS                                          RBA_REG_VADC_UL(1)
#define RBA_REG_VADC_CLC_DISS_LEN                                          RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_CLC_EDIS (RW) */
#define RBA_REG_VADC_CLC_EDIS_POS                                          RBA_REG_VADC_UL(3)
#define RBA_REG_VADC_CLC_EDIS_LEN                                          RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ID_MOD_REV (R) */
#define RBA_REG_VADC_ID_MODREV_POS                                         RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_ID_MODREV_LEN                                         RBA_REG_VADC_UL(8)

/* RBA_REG_VADC_ID_MOD_TYPE (R) */
#define RBA_REG_VADC_ID_MODTYPE_POS                                        RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_ID_MODTYPE_LEN                                        RBA_REG_VADC_UL(8)

/* RBA_REG_VADC_ID_MOD_NUMBER (R) */
#define RBA_REG_VADC_ID_MODNUMBER_POS                                      RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_ID_MODNUMBER_LEN                                      RBA_REG_VADC_UL(16)

/* RBA_REG_VADC_OCS_TGS (RW) */
#define RBA_REG_VADC_OCS_TGS_POS                                           RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_OCS_TGS_LEN                                           RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_OCS_TGB (RW) */
#define RBA_REG_VADC_OCS_TGB_POS                                           RBA_REG_VADC_UL(2)
#define RBA_REG_VADC_OCS_TGB_LEN                                           RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_OCS_TG_P (W) */
#define RBA_REG_VADC_OCS_TG_P_POS                                          RBA_REG_VADC_UL(3)
#define RBA_REG_VADC_OCS_TG_P_LEN                                          RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_OCS_SUS (RW) */
#define RBA_REG_VADC_OCS_SUS_POS                                           RBA_REG_VADC_UL(24)
#define RBA_REG_VADC_OCS_SUS_LEN                                           RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_OCS_SUS_P (W) */
#define RBA_REG_VADC_OCS_SUS_P_POS                                         RBA_REG_VADC_UL(28)
#define RBA_REG_VADC_OCS_SUS_P_LEN                                         RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_OCS_SUSSTA (RH) */
#define RBA_REG_VADC_OCS_SUSSTA_POS                                        RBA_REG_VADC_UL(29)
#define RBA_REG_VADC_OCS_SUSSTA_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_KRSTCLR_CLR (W) */
#define RBA_REG_VADC_KRSTCLR_CLR_POS                                       RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_KRSTCLR_CLR_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_KRST1_RST (RWH) */
#define RBA_REG_VADC_KRST1_RST_POS                                         RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_KRST1_RST_LEN                                         RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_KRST0_RST (RWH) */
#define RBA_REG_VADC_KRST0_RST_POS                                         RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_KRST0_RST_LEN                                         RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_KRST0_RSTSTAT (RH) */
#define RBA_REG_VADC_KRST0_RSTSTAT_POS                                     RBA_REG_VADC_UL(1)
#define RBA_REG_VADC_KRST0_RSTSTAT_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN0 (RW) */
#define RBA_REG_VADC_ACCEN0_EN0_POS                                        RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_ACCEN0_EN0_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN1 (RW) */
#define RBA_REG_VADC_ACCEN0_EN1_POS                                        RBA_REG_VADC_UL(1)
#define RBA_REG_VADC_ACCEN0_EN1_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN2 (RW) */
#define RBA_REG_VADC_ACCEN0_EN2_POS                                        RBA_REG_VADC_UL(2)
#define RBA_REG_VADC_ACCEN0_EN2_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN3 (RW) */
#define RBA_REG_VADC_ACCEN0_EN3_POS                                        RBA_REG_VADC_UL(3)
#define RBA_REG_VADC_ACCEN0_EN3_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN4 (RW) */
#define RBA_REG_VADC_ACCEN0_EN4_POS                                        RBA_REG_VADC_UL(4)
#define RBA_REG_VADC_ACCEN0_EN4_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN5 (RW) */
#define RBA_REG_VADC_ACCEN0_EN5_POS                                        RBA_REG_VADC_UL(5)
#define RBA_REG_VADC_ACCEN0_EN5_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN6 (RW) */
#define RBA_REG_VADC_ACCEN0_EN6_POS                                        RBA_REG_VADC_UL(6)
#define RBA_REG_VADC_ACCEN0_EN6_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN7 (RW) */
#define RBA_REG_VADC_ACCEN0_EN7_POS                                        RBA_REG_VADC_UL(7)
#define RBA_REG_VADC_ACCEN0_EN7_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN8 (RW) */
#define RBA_REG_VADC_ACCEN0_EN8_POS                                        RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_ACCEN0_EN8_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN9 (RW) */
#define RBA_REG_VADC_ACCEN0_EN9_POS                                        RBA_REG_VADC_UL(9)
#define RBA_REG_VADC_ACCEN0_EN9_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN10 (RW) */
#define RBA_REG_VADC_ACCEN0_EN10_POS                                       RBA_REG_VADC_UL(10)
#define RBA_REG_VADC_ACCEN0_EN10_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN11 (RW) */
#define RBA_REG_VADC_ACCEN0_EN11_POS                                       RBA_REG_VADC_UL(11)
#define RBA_REG_VADC_ACCEN0_EN11_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN12 (RW) */
#define RBA_REG_VADC_ACCEN0_EN12_POS                                       RBA_REG_VADC_UL(12)
#define RBA_REG_VADC_ACCEN0_EN12_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN13 (RW) */
#define RBA_REG_VADC_ACCEN0_EN13_POS                                       RBA_REG_VADC_UL(13)
#define RBA_REG_VADC_ACCEN0_EN13_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN14 (RW) */
#define RBA_REG_VADC_ACCEN0_EN14_POS                                       RBA_REG_VADC_UL(14)
#define RBA_REG_VADC_ACCEN0_EN14_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN15 (RW) */
#define RBA_REG_VADC_ACCEN0_EN15_POS                                       RBA_REG_VADC_UL(15)
#define RBA_REG_VADC_ACCEN0_EN15_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN16 (RW) */
#define RBA_REG_VADC_ACCEN0_EN16_POS                                       RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_ACCEN0_EN16_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN17 (RW) */
#define RBA_REG_VADC_ACCEN0_EN17_POS                                       RBA_REG_VADC_UL(17)
#define RBA_REG_VADC_ACCEN0_EN17_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN18 (RW) */
#define RBA_REG_VADC_ACCEN0_EN18_POS                                       RBA_REG_VADC_UL(18)
#define RBA_REG_VADC_ACCEN0_EN18_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN19 (RW) */
#define RBA_REG_VADC_ACCEN0_EN19_POS                                       RBA_REG_VADC_UL(19)
#define RBA_REG_VADC_ACCEN0_EN19_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN20 (RW) */
#define RBA_REG_VADC_ACCEN0_EN20_POS                                       RBA_REG_VADC_UL(20)
#define RBA_REG_VADC_ACCEN0_EN20_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN21 (RW) */
#define RBA_REG_VADC_ACCEN0_EN21_POS                                       RBA_REG_VADC_UL(21)
#define RBA_REG_VADC_ACCEN0_EN21_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN22 (RW) */
#define RBA_REG_VADC_ACCEN0_EN22_POS                                       RBA_REG_VADC_UL(22)
#define RBA_REG_VADC_ACCEN0_EN22_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN23 (RW) */
#define RBA_REG_VADC_ACCEN0_EN23_POS                                       RBA_REG_VADC_UL(23)
#define RBA_REG_VADC_ACCEN0_EN23_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN24 (RW) */
#define RBA_REG_VADC_ACCEN0_EN24_POS                                       RBA_REG_VADC_UL(24)
#define RBA_REG_VADC_ACCEN0_EN24_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN25 (RW) */
#define RBA_REG_VADC_ACCEN0_EN25_POS                                       RBA_REG_VADC_UL(25)
#define RBA_REG_VADC_ACCEN0_EN25_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN26 (RW) */
#define RBA_REG_VADC_ACCEN0_EN26_POS                                       RBA_REG_VADC_UL(26)
#define RBA_REG_VADC_ACCEN0_EN26_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN27 (RW) */
#define RBA_REG_VADC_ACCEN0_EN27_POS                                       RBA_REG_VADC_UL(27)
#define RBA_REG_VADC_ACCEN0_EN27_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN28 (RW) */
#define RBA_REG_VADC_ACCEN0_EN28_POS                                       RBA_REG_VADC_UL(28)
#define RBA_REG_VADC_ACCEN0_EN28_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN29 (RW) */
#define RBA_REG_VADC_ACCEN0_EN29_POS                                       RBA_REG_VADC_UL(29)
#define RBA_REG_VADC_ACCEN0_EN29_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN30 (RW) */
#define RBA_REG_VADC_ACCEN0_EN30_POS                                       RBA_REG_VADC_UL(30)
#define RBA_REG_VADC_ACCEN0_EN30_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCEN0_EN31 (RW) */
#define RBA_REG_VADC_ACCEN0_EN31_POS                                       RBA_REG_VADC_UL(31)
#define RBA_REG_VADC_ACCEN0_EN31_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GLOBCFG_DIVA (RW) */
#define RBA_REG_VADC_GLOBCFG_DIVA_POS                                      RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GLOBCFG_DIVA_LEN                                      RBA_REG_VADC_UL(5)

/* RBA_REG_VADC_GLOBCFG_DCMSB (RW) */
#define RBA_REG_VADC_GLOBCFG_DCMSB_POS                                     RBA_REG_VADC_UL(7)
#define RBA_REG_VADC_GLOBCFG_DCMSB_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GLOBCFG_DIVD (RW) */
#define RBA_REG_VADC_GLOBCFG_DIVD_POS                                      RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_GLOBCFG_DIVD_LEN                                      RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_GLOBCFG_DIVWC (W) */
#define RBA_REG_VADC_GLOBCFG_DIVWC_POS                                     RBA_REG_VADC_UL(15)
#define RBA_REG_VADC_GLOBCFG_DIVWC_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GLOBCFG_DPCAL0 (RW) */
#define RBA_REG_VADC_GLOBCFG_DPCAL0_POS                                    RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_GLOBCFG_DPCAL0_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GLOBCFG_DPCAL1 (RW) */
#define RBA_REG_VADC_GLOBCFG_DPCAL1_POS                                    RBA_REG_VADC_UL(17)
#define RBA_REG_VADC_GLOBCFG_DPCAL1_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GLOBCFG_DPCAL2 (RW) */
#define RBA_REG_VADC_GLOBCFG_DPCAL2_POS                                    RBA_REG_VADC_UL(18)
#define RBA_REG_VADC_GLOBCFG_DPCAL2_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GLOBCFG_DPCAL3 (RW) */
#define RBA_REG_VADC_GLOBCFG_DPCAL3_POS                                    RBA_REG_VADC_UL(19)
#define RBA_REG_VADC_GLOBCFG_DPCAL3_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GLOBCFG_DPCAL4 (RW) */
#define RBA_REG_VADC_GLOBCFG_DPCAL4_POS                                    RBA_REG_VADC_UL(20)
#define RBA_REG_VADC_GLOBCFG_DPCAL4_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GLOBCFG_DPCAL5 (RW) */
#define RBA_REG_VADC_GLOBCFG_DPCAL5_POS                                    RBA_REG_VADC_UL(21)
#define RBA_REG_VADC_GLOBCFG_DPCAL5_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GLOBCFG_DPCAL6 (RW) */
#define RBA_REG_VADC_GLOBCFG_DPCAL6_POS                                    RBA_REG_VADC_UL(22)
#define RBA_REG_VADC_GLOBCFG_DPCAL6_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GLOBCFG_DPCAL7 (RW) */
#define RBA_REG_VADC_GLOBCFG_DPCAL7_POS                                    RBA_REG_VADC_UL(23)
#define RBA_REG_VADC_GLOBCFG_DPCAL7_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GLOBCFG_DPCAL8 (RW) */
#define RBA_REG_VADC_GLOBCFG_DPCAL8_POS                                    RBA_REG_VADC_UL(24)
#define RBA_REG_VADC_GLOBCFG_DPCAL8_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GLOBCFG_DPCAL9 (RW) */
#define RBA_REG_VADC_GLOBCFG_DPCAL9_POS                                    RBA_REG_VADC_UL(25)
#define RBA_REG_VADC_GLOBCFG_DPCAL9_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GLOBCFG_DPCAL10 (RW) */
#define RBA_REG_VADC_GLOBCFG_DPCAL10_POS                                   RBA_REG_VADC_UL(26)
#define RBA_REG_VADC_GLOBCFG_DPCAL10_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GLOBCFG_SUCAL (W) */
#define RBA_REG_VADC_GLOBCFG_SUCAL_POS                                     RBA_REG_VADC_UL(31)
#define RBA_REG_VADC_GLOBCFG_SUCAL_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT0_APC0 (RW) */
#define RBA_REG_VADC_ACCPROT0_APC0_POS                                     RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_ACCPROT0_APC0_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT0_APC1 (RW) */
#define RBA_REG_VADC_ACCPROT0_APC1_POS                                     RBA_REG_VADC_UL(1)
#define RBA_REG_VADC_ACCPROT0_APC1_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT0_APC2 (RW) */
#define RBA_REG_VADC_ACCPROT0_APC2_POS                                     RBA_REG_VADC_UL(2)
#define RBA_REG_VADC_ACCPROT0_APC2_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT0_APC3 (RW) */
#define RBA_REG_VADC_ACCPROT0_APC3_POS                                     RBA_REG_VADC_UL(3)
#define RBA_REG_VADC_ACCPROT0_APC3_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT0_APC4 (RW) */
#define RBA_REG_VADC_ACCPROT0_APC4_POS                                     RBA_REG_VADC_UL(4)
#define RBA_REG_VADC_ACCPROT0_APC4_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT0_APC5 (RW) */
#define RBA_REG_VADC_ACCPROT0_APC5_POS                                     RBA_REG_VADC_UL(5)
#define RBA_REG_VADC_ACCPROT0_APC5_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT0_APC6 (RW) */
#define RBA_REG_VADC_ACCPROT0_APC6_POS                                     RBA_REG_VADC_UL(6)
#define RBA_REG_VADC_ACCPROT0_APC6_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT0_APC7 (RW) */
#define RBA_REG_VADC_ACCPROT0_APC7_POS                                     RBA_REG_VADC_UL(7)
#define RBA_REG_VADC_ACCPROT0_APC7_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT0_APC8 (RW) */
#define RBA_REG_VADC_ACCPROT0_APC8_POS                                     RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_ACCPROT0_APC8_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT0_APC9 (RW) */
#define RBA_REG_VADC_ACCPROT0_APC9_POS                                     RBA_REG_VADC_UL(9)
#define RBA_REG_VADC_ACCPROT0_APC9_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT0_APC10 (RW) */
#define RBA_REG_VADC_ACCPROT0_APC10_POS                                    RBA_REG_VADC_UL(10)
#define RBA_REG_VADC_ACCPROT0_APC10_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT0_APEM (RW) */
#define RBA_REG_VADC_ACCPROT0_APEM_POS                                     RBA_REG_VADC_UL(15)
#define RBA_REG_VADC_ACCPROT0_APEM_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT0_API0 (RW) */
#define RBA_REG_VADC_ACCPROT0_API0_POS                                     RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_ACCPROT0_API0_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT0_API1 (RW) */
#define RBA_REG_VADC_ACCPROT0_API1_POS                                     RBA_REG_VADC_UL(17)
#define RBA_REG_VADC_ACCPROT0_API1_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT0_API2 (RW) */
#define RBA_REG_VADC_ACCPROT0_API2_POS                                     RBA_REG_VADC_UL(18)
#define RBA_REG_VADC_ACCPROT0_API2_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT0_API3 (RW) */
#define RBA_REG_VADC_ACCPROT0_API3_POS                                     RBA_REG_VADC_UL(19)
#define RBA_REG_VADC_ACCPROT0_API3_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT0_API4 (RW) */
#define RBA_REG_VADC_ACCPROT0_API4_POS                                     RBA_REG_VADC_UL(20)
#define RBA_REG_VADC_ACCPROT0_API4_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT0_API5 (RW) */
#define RBA_REG_VADC_ACCPROT0_API5_POS                                     RBA_REG_VADC_UL(21)
#define RBA_REG_VADC_ACCPROT0_API5_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT0_API6 (RW) */
#define RBA_REG_VADC_ACCPROT0_API6_POS                                     RBA_REG_VADC_UL(22)
#define RBA_REG_VADC_ACCPROT0_API6_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT0_API7 (RW) */
#define RBA_REG_VADC_ACCPROT0_API7_POS                                     RBA_REG_VADC_UL(23)
#define RBA_REG_VADC_ACCPROT0_API7_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT0_API8 (RW) */
#define RBA_REG_VADC_ACCPROT0_API8_POS                                     RBA_REG_VADC_UL(24)
#define RBA_REG_VADC_ACCPROT0_API8_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT0_API9 (RW) */
#define RBA_REG_VADC_ACCPROT0_API9_POS                                     RBA_REG_VADC_UL(25)
#define RBA_REG_VADC_ACCPROT0_API9_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT0_API10 (RW) */
#define RBA_REG_VADC_ACCPROT0_API10_POS                                    RBA_REG_VADC_UL(26)
#define RBA_REG_VADC_ACCPROT0_API10_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT0_APGC (RW) */
#define RBA_REG_VADC_ACCPROT0_APGC_POS                                     RBA_REG_VADC_UL(31)
#define RBA_REG_VADC_ACCPROT0_APGC_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT1_APS0 (RW) */
#define RBA_REG_VADC_ACCPROT1_APS0_POS                                     RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_ACCPROT1_APS0_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT1_APS1 (RW) */
#define RBA_REG_VADC_ACCPROT1_APS1_POS                                     RBA_REG_VADC_UL(1)
#define RBA_REG_VADC_ACCPROT1_APS1_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT1_APS2 (RW) */
#define RBA_REG_VADC_ACCPROT1_APS2_POS                                     RBA_REG_VADC_UL(2)
#define RBA_REG_VADC_ACCPROT1_APS2_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT1_APS3 (RW) */
#define RBA_REG_VADC_ACCPROT1_APS3_POS                                     RBA_REG_VADC_UL(3)
#define RBA_REG_VADC_ACCPROT1_APS3_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT1_APS4 (RW) */
#define RBA_REG_VADC_ACCPROT1_APS4_POS                                     RBA_REG_VADC_UL(4)
#define RBA_REG_VADC_ACCPROT1_APS4_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT1_APS5 (RW) */
#define RBA_REG_VADC_ACCPROT1_APS5_POS                                     RBA_REG_VADC_UL(5)
#define RBA_REG_VADC_ACCPROT1_APS5_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT1_APS6 (RW) */
#define RBA_REG_VADC_ACCPROT1_APS6_POS                                     RBA_REG_VADC_UL(6)
#define RBA_REG_VADC_ACCPROT1_APS6_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT1_APS7 (RW) */
#define RBA_REG_VADC_ACCPROT1_APS7_POS                                     RBA_REG_VADC_UL(7)
#define RBA_REG_VADC_ACCPROT1_APS7_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT1_APS8 (RW) */
#define RBA_REG_VADC_ACCPROT1_APS8_POS                                     RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_ACCPROT1_APS8_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT1_APS9 (RW) */
#define RBA_REG_VADC_ACCPROT1_APS9_POS                                     RBA_REG_VADC_UL(9)
#define RBA_REG_VADC_ACCPROT1_APS9_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT1_APS10 (RW) */
#define RBA_REG_VADC_ACCPROT1_APS10_POS                                    RBA_REG_VADC_UL(10)
#define RBA_REG_VADC_ACCPROT1_APS10_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT1_APTF (RW) */
#define RBA_REG_VADC_ACCPROT1_APTF_POS                                     RBA_REG_VADC_UL(15)
#define RBA_REG_VADC_ACCPROT1_APTF_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT1_APR0 (RW) */
#define RBA_REG_VADC_ACCPROT1_APR0_POS                                     RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_ACCPROT1_APR0_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT1_APR1 (RW) */
#define RBA_REG_VADC_ACCPROT1_APR1_POS                                     RBA_REG_VADC_UL(17)
#define RBA_REG_VADC_ACCPROT1_APR1_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT1_APR2 (RW) */
#define RBA_REG_VADC_ACCPROT1_APR2_POS                                     RBA_REG_VADC_UL(18)
#define RBA_REG_VADC_ACCPROT1_APR2_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT1_APR3 (RW) */
#define RBA_REG_VADC_ACCPROT1_APR3_POS                                     RBA_REG_VADC_UL(19)
#define RBA_REG_VADC_ACCPROT1_APR3_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT1_APR4 (RW) */
#define RBA_REG_VADC_ACCPROT1_APR4_POS                                     RBA_REG_VADC_UL(20)
#define RBA_REG_VADC_ACCPROT1_APR4_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT1_APR5 (RW) */
#define RBA_REG_VADC_ACCPROT1_APR5_POS                                     RBA_REG_VADC_UL(21)
#define RBA_REG_VADC_ACCPROT1_APR5_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT1_APR6 (RW) */
#define RBA_REG_VADC_ACCPROT1_APR6_POS                                     RBA_REG_VADC_UL(22)
#define RBA_REG_VADC_ACCPROT1_APR6_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT1_APR7 (RW) */
#define RBA_REG_VADC_ACCPROT1_APR7_POS                                     RBA_REG_VADC_UL(23)
#define RBA_REG_VADC_ACCPROT1_APR7_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT1_APR8 (RW) */
#define RBA_REG_VADC_ACCPROT1_APR8_POS                                     RBA_REG_VADC_UL(24)
#define RBA_REG_VADC_ACCPROT1_APR8_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT1_APR9 (RW) */
#define RBA_REG_VADC_ACCPROT1_APR9_POS                                     RBA_REG_VADC_UL(25)
#define RBA_REG_VADC_ACCPROT1_APR9_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_ACCPROT1_APR10 (RW) */
#define RBA_REG_VADC_ACCPROT1_APR10_POS                                    RBA_REG_VADC_UL(26)
#define RBA_REG_VADC_ACCPROT1_APR10_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GLOBICLASS0_STCS (RW) */
#define RBA_REG_VADC_GLOBICLASS0_STCS_POS                                  RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GLOBICLASS0_STCS_LEN                                  RBA_REG_VADC_UL(5)

/* RBA_REG_VADC_GLOBICLASS0_CMS (RW) */
#define RBA_REG_VADC_GLOBICLASS0_CMS_POS                                   RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_GLOBICLASS0_CMS_LEN                                   RBA_REG_VADC_UL(3)

/* RBA_REG_VADC_GLOBICLASS0_STCE (RW) */
#define RBA_REG_VADC_GLOBICLASS0_STCE_POS                                  RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_GLOBICLASS0_STCE_LEN                                  RBA_REG_VADC_UL(5)

/* RBA_REG_VADC_GLOBICLASS0_CME (RW) */
#define RBA_REG_VADC_GLOBICLASS0_CME_POS                                   RBA_REG_VADC_UL(24)
#define RBA_REG_VADC_GLOBICLASS0_CME_LEN                                   RBA_REG_VADC_UL(3)

/* RBA_REG_VADC_GLOBICLASS1_STCS (RW) */
#define RBA_REG_VADC_GLOBICLASS1_STCS_POS                                  RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GLOBICLASS1_STCS_LEN                                  RBA_REG_VADC_UL(5)

/* RBA_REG_VADC_GLOBICLASS1_CMS (RW) */
#define RBA_REG_VADC_GLOBICLASS1_CMS_POS                                   RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_GLOBICLASS1_CMS_LEN                                   RBA_REG_VADC_UL(3)

/* RBA_REG_VADC_GLOBICLASS1_STCE (RW) */
#define RBA_REG_VADC_GLOBICLASS1_STCE_POS                                  RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_GLOBICLASS1_STCE_LEN                                  RBA_REG_VADC_UL(5)

/* RBA_REG_VADC_GLOBICLASS1_CME (RW) */
#define RBA_REG_VADC_GLOBICLASS1_CME_POS                                   RBA_REG_VADC_UL(24)
#define RBA_REG_VADC_GLOBICLASS1_CME_LEN                                   RBA_REG_VADC_UL(3)

/* RBA_REG_VADC_GLOBBOUND_BOUNDARY0 (RW) */
#define RBA_REG_VADC_GLOBBOUND_BOUNDARY0_POS                               RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GLOBBOUND_BOUNDARY0_LEN                               RBA_REG_VADC_UL(12)

/* RBA_REG_VADC_GLOBBOUND_BOUNDARY1 (RW) */
#define RBA_REG_VADC_GLOBBOUND_BOUNDARY1_POS                               RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_GLOBBOUND_BOUNDARY1_LEN                               RBA_REG_VADC_UL(12)

/* RBA_REG_VADC_GLOBEFLAG_SEVGLB (RWH) */
#define RBA_REG_VADC_GLOBEFLAG_SEVGLB_POS                                  RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GLOBEFLAG_SEVGLB_LEN                                  RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GLOBEFLAG_REVGLB (RWH) */
#define RBA_REG_VADC_GLOBEFLAG_REVGLB_POS                                  RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_GLOBEFLAG_REVGLB_LEN                                  RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GLOBEFLAG_SEVGLBCLR (W) */
#define RBA_REG_VADC_GLOBEFLAG_SEVGLBCLR_POS                               RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_GLOBEFLAG_SEVGLBCLR_LEN                               RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GLOBEFLAG_REVGLBCLR (W) */
#define RBA_REG_VADC_GLOBEFLAG_REVGLBCLR_POS                               RBA_REG_VADC_UL(24)
#define RBA_REG_VADC_GLOBEFLAG_REVGLBCLR_LEN                               RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GLOBEVNP_SEV0NP (RW) */
#define RBA_REG_VADC_GLOBEVNP_SEV0NP_POS                                   RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GLOBEVNP_SEV0NP_LEN                                   RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GLOBEVNP_REV0NP (RW) */
#define RBA_REG_VADC_GLOBEVNP_REV0NP_POS                                   RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_GLOBEVNP_REV0NP_LEN                                   RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GLOBTF_CDCH (RW) */
#define RBA_REG_VADC_GLOBTF_CDCH_POS                                       RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GLOBTF_CDCH_LEN                                       RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GLOBTF_CDGR (RW) */
#define RBA_REG_VADC_GLOBTF_CDGR_POS                                       RBA_REG_VADC_UL(4)
#define RBA_REG_VADC_GLOBTF_CDGR_LEN                                       RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GLOBTF_CDEN (RW) */
#define RBA_REG_VADC_GLOBTF_CDEN_POS                                       RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_GLOBTF_CDEN_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GLOBTF_CDSEL (RW) */
#define RBA_REG_VADC_GLOBTF_CDSEL_POS                                      RBA_REG_VADC_UL(9)
#define RBA_REG_VADC_GLOBTF_CDSEL_LEN                                      RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_GLOBTF_CDWC (W) */
#define RBA_REG_VADC_GLOBTF_CDWC_POS                                       RBA_REG_VADC_UL(15)
#define RBA_REG_VADC_GLOBTF_CDWC_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GLOBTF_PDD (RW) */
#define RBA_REG_VADC_GLOBTF_PDD_POS                                        RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_GLOBTF_PDD_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GLOBTF_MDPD (RW) */
#define RBA_REG_VADC_GLOBTF_MDPD_POS                                       RBA_REG_VADC_UL(17)
#define RBA_REG_VADC_GLOBTF_MDPD_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GLOBTF_MDPU (RW) */
#define RBA_REG_VADC_GLOBTF_MDPU_POS                                       RBA_REG_VADC_UL(18)
#define RBA_REG_VADC_GLOBTF_MDPU_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GLOBTF_MDWC (W) */
#define RBA_REG_VADC_GLOBTF_MDWC_POS                                       RBA_REG_VADC_UL(23)
#define RBA_REG_VADC_GLOBTF_MDWC_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_BRSSELx_CHSELGY (RW) */
#define RBA_REG_VADC_BRSSELx_CHSELGY_POS                                   RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_BRSSELx_CHSELGY_LEN                                   RBA_REG_VADC_UL(32)

/* RBA_REG_VADC_BRSPNDx_CHPNDGY (RW) */
#define RBA_REG_VADC_BRSPNDx_CHPNDGY_POS                                   RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_BRSPNDx_CHPNDGY_LEN                                   RBA_REG_VADC_UL(32)

/* RBA_REG_VADC_BRSCTRL_SRCRESREG (RW) */
#define RBA_REG_VADC_BRSCTRL_SRCRESREG_POS                                 RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_BRSCTRL_SRCRESREG_LEN                                 RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_BRSCTRL_XTSEL (RW) */
#define RBA_REG_VADC_BRSCTRL_XTSEL_POS                                     RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_BRSCTRL_XTSEL_LEN                                     RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_BRSCTRL_XTLVL (RH) */
#define RBA_REG_VADC_BRSCTRL_XTLVL_POS                                     RBA_REG_VADC_UL(12)
#define RBA_REG_VADC_BRSCTRL_XTLVL_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_BRSCTRL_XTMODE (RW) */
#define RBA_REG_VADC_BRSCTRL_XTMODE_POS                                    RBA_REG_VADC_UL(13)
#define RBA_REG_VADC_BRSCTRL_XTMODE_LEN                                    RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_BRSCTRL_XTWC (W) */
#define RBA_REG_VADC_BRSCTRL_XTWC_POS                                      RBA_REG_VADC_UL(15)
#define RBA_REG_VADC_BRSCTRL_XTWC_LEN                                      RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_BRSCTRL_GTSEL (RW) */
#define RBA_REG_VADC_BRSCTRL_GTSEL_POS                                     RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_BRSCTRL_GTSEL_LEN                                     RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_BRSCTRL_GTLVL (RH) */
#define RBA_REG_VADC_BRSCTRL_GTLVL_POS                                     RBA_REG_VADC_UL(20)
#define RBA_REG_VADC_BRSCTRL_GTLVL_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_BRSCTRL_GTWC (W) */
#define RBA_REG_VADC_BRSCTRL_GTWC_POS                                      RBA_REG_VADC_UL(23)
#define RBA_REG_VADC_BRSCTRL_GTWC_LEN                                      RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_BRSMR_ENGT (RW) */
#define RBA_REG_VADC_BRSMR_ENGT_POS                                        RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_BRSMR_ENGT_LEN                                        RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_BRSMR_ENTR (RW) */
#define RBA_REG_VADC_BRSMR_ENTR_POS                                        RBA_REG_VADC_UL(2)
#define RBA_REG_VADC_BRSMR_ENTR_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_BRSMR_ENSI (RW) */
#define RBA_REG_VADC_BRSMR_ENSI_POS                                        RBA_REG_VADC_UL(3)
#define RBA_REG_VADC_BRSMR_ENSI_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_BRSMR_SCAN (RW) */
#define RBA_REG_VADC_BRSMR_SCAN_POS                                        RBA_REG_VADC_UL(4)
#define RBA_REG_VADC_BRSMR_SCAN_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_BRSMR_LDM (RW) */
#define RBA_REG_VADC_BRSMR_LDM_POS                                         RBA_REG_VADC_UL(5)
#define RBA_REG_VADC_BRSMR_LDM_LEN                                         RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_BRSMR_REQGT (RH) */
#define RBA_REG_VADC_BRSMR_REQGT_POS                                       RBA_REG_VADC_UL(7)
#define RBA_REG_VADC_BRSMR_REQGT_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_BRSMR_CLRPND (W) */
#define RBA_REG_VADC_BRSMR_CLRPND_POS                                      RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_BRSMR_CLRPND_LEN                                      RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_BRSMR_LDEV (W) */
#define RBA_REG_VADC_BRSMR_LDEV_POS                                        RBA_REG_VADC_UL(9)
#define RBA_REG_VADC_BRSMR_LDEV_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_BRSMR_RPTDIS (RW) */
#define RBA_REG_VADC_BRSMR_RPTDIS_POS                                      RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_BRSMR_RPTDIS_LEN                                      RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GLOBRCR_DRCTR (RW) */
#define RBA_REG_VADC_GLOBRCR_DRCTR_POS                                     RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_GLOBRCR_DRCTR_LEN                                     RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GLOBRCR_WFR (RW) */
#define RBA_REG_VADC_GLOBRCR_WFR_POS                                       RBA_REG_VADC_UL(24)
#define RBA_REG_VADC_GLOBRCR_WFR_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GLOBRCR_SRGEN (RW) */
#define RBA_REG_VADC_GLOBRCR_SRGEN_POS                                     RBA_REG_VADC_UL(31)
#define RBA_REG_VADC_GLOBRCR_SRGEN_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GLOBRES_RESULT (RWH) */
#define RBA_REG_VADC_GLOBRES_RESULT_POS                                    RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GLOBRES_RESULT_LEN                                    RBA_REG_VADC_UL(16)

/* RBA_REG_VADC_GLOBRES_GNR (RH) */
#define RBA_REG_VADC_GLOBRES_GNR_POS                                       RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_GLOBRES_GNR_LEN                                       RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GLOBRES_CHNR (RH) */
#define RBA_REG_VADC_GLOBRES_CHNR_POS                                      RBA_REG_VADC_UL(20)
#define RBA_REG_VADC_GLOBRES_CHNR_LEN                                      RBA_REG_VADC_UL(5)

/* RBA_REG_VADC_GLOBRES_EMUX (RH) */
#define RBA_REG_VADC_GLOBRES_EMUX_POS                                      RBA_REG_VADC_UL(25)
#define RBA_REG_VADC_GLOBRES_EMUX_LEN                                      RBA_REG_VADC_UL(3)

/* RBA_REG_VADC_GLOBRES_CRS (RH) */
#define RBA_REG_VADC_GLOBRES_CRS_POS                                       RBA_REG_VADC_UL(28)
#define RBA_REG_VADC_GLOBRES_CRS_LEN                                       RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_GLOBRES_FCR (RH) */
#define RBA_REG_VADC_GLOBRES_FCR_POS                                       RBA_REG_VADC_UL(30)
#define RBA_REG_VADC_GLOBRES_FCR_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GLOBRES_VF (RWH) */
#define RBA_REG_VADC_GLOBRES_VF_POS                                        RBA_REG_VADC_UL(31)
#define RBA_REG_VADC_GLOBRES_VF_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GLOBRESD_RESULT (RWH) */
#define RBA_REG_VADC_GLOBRESD_RESULT_POS                                   RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GLOBRESD_RESULT_LEN                                   RBA_REG_VADC_UL(16)

/* RBA_REG_VADC_GLOBRESD_GNR (RH) */
#define RBA_REG_VADC_GLOBRESD_GNR_POS                                      RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_GLOBRESD_GNR_LEN                                      RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GLOBRESD_CHNR (RH) */
#define RBA_REG_VADC_GLOBRESD_CHNR_POS                                     RBA_REG_VADC_UL(20)
#define RBA_REG_VADC_GLOBRESD_CHNR_LEN                                     RBA_REG_VADC_UL(5)

/* RBA_REG_VADC_GLOBRESD_EMUX (RH) */
#define RBA_REG_VADC_GLOBRESD_EMUX_POS                                     RBA_REG_VADC_UL(25)
#define RBA_REG_VADC_GLOBRESD_EMUX_LEN                                     RBA_REG_VADC_UL(3)

/* RBA_REG_VADC_GLOBRESD_CRS (RH) */
#define RBA_REG_VADC_GLOBRESD_CRS_POS                                      RBA_REG_VADC_UL(28)
#define RBA_REG_VADC_GLOBRESD_CRS_LEN                                      RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_GLOBRESD_FCR (RH) */
#define RBA_REG_VADC_GLOBRESD_FCR_POS                                      RBA_REG_VADC_UL(30)
#define RBA_REG_VADC_GLOBRESD_FCR_LEN                                      RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GLOBRESD_VF (RWH) */
#define RBA_REG_VADC_GLOBRESD_VF_POS                                       RBA_REG_VADC_UL(31)
#define RBA_REG_VADC_GLOBRESD_VF_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_EMUXSEL_EMUXGRP0 (RW) */
#define RBA_REG_VADC_EMUXSEL_EMUXGRP0_POS                                  RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_EMUXSEL_EMUXGRP0_LEN                                  RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_EMUXSEL_EMUXGRP1 (RW) */
#define RBA_REG_VADC_EMUXSEL_EMUXGRP1_POS                                  RBA_REG_VADC_UL(4)
#define RBA_REG_VADC_EMUXSEL_EMUXGRP1_LEN                                  RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxARBCFG_ANONC (RW) */
#define RBA_REG_VADC_GxARBCFG_ANONC_POS                                    RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxARBCFG_ANONC_LEN                                    RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_GxARBCFG_ARBRND (RW) */
#define RBA_REG_VADC_GxARBCFG_ARBRND_POS                                   RBA_REG_VADC_UL(4)
#define RBA_REG_VADC_GxARBCFG_ARBRND_LEN                                   RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_GxARBCFG_ARBM (RW) */
#define RBA_REG_VADC_GxARBCFG_ARBM_POS                                     RBA_REG_VADC_UL(7)
#define RBA_REG_VADC_GxARBCFG_ARBM_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxARBCFG_ANONS (RH) */
#define RBA_REG_VADC_GxARBCFG_ANONS_POS                                    RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_GxARBCFG_ANONS_LEN                                    RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_GxARBCFG_CSRC (RH) */
#define RBA_REG_VADC_GxARBCFG_CSRC_POS                                     RBA_REG_VADC_UL(18)
#define RBA_REG_VADC_GxARBCFG_CSRC_LEN                                     RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_GxARBCFG_CHNR (RH) */
#define RBA_REG_VADC_GxARBCFG_CHNR_POS                                     RBA_REG_VADC_UL(20)
#define RBA_REG_VADC_GxARBCFG_CHNR_LEN                                     RBA_REG_VADC_UL(5)

/* RBA_REG_VADC_GxARBCFG_SYNRUN (RH) */
#define RBA_REG_VADC_GxARBCFG_SYNRUN_POS                                   RBA_REG_VADC_UL(25)
#define RBA_REG_VADC_GxARBCFG_SYNRUN_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxARBCFG_CAL (RH) */
#define RBA_REG_VADC_GxARBCFG_CAL_POS                                      RBA_REG_VADC_UL(28)
#define RBA_REG_VADC_GxARBCFG_CAL_LEN                                      RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxARBCFG_CALS (RH) */
#define RBA_REG_VADC_GxARBCFG_CALS_POS                                     RBA_REG_VADC_UL(29)
#define RBA_REG_VADC_GxARBCFG_CALS_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxARBCFG_BUSY (RH) */
#define RBA_REG_VADC_GxARBCFG_BUSY_POS                                     RBA_REG_VADC_UL(30)
#define RBA_REG_VADC_GxARBCFG_BUSY_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxARBCFG_SAMPLE (RH) */
#define RBA_REG_VADC_GxARBCFG_SAMPLE_POS                                   RBA_REG_VADC_UL(31)
#define RBA_REG_VADC_GxARBCFG_SAMPLE_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxARBPR_PRIO0 (RW) */
#define RBA_REG_VADC_GxARBPR_PRIO0_POS                                     RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxARBPR_PRIO0_LEN                                     RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_GxARBPR_CSM0 (RW) */
#define RBA_REG_VADC_GxARBPR_CSM0_POS                                      RBA_REG_VADC_UL(3)
#define RBA_REG_VADC_GxARBPR_CSM0_LEN                                      RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxARBPR_PRIO1 (RW) */
#define RBA_REG_VADC_GxARBPR_PRIO1_POS                                     RBA_REG_VADC_UL(4)
#define RBA_REG_VADC_GxARBPR_PRIO1_LEN                                     RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_GxARBPR_CSM1 (RW) */
#define RBA_REG_VADC_GxARBPR_CSM1_POS                                      RBA_REG_VADC_UL(7)
#define RBA_REG_VADC_GxARBPR_CSM1_LEN                                      RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxARBPR_PRIO2 (RW) */
#define RBA_REG_VADC_GxARBPR_PRIO2_POS                                     RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_GxARBPR_PRIO2_LEN                                     RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_GxARBPR_CSM2 (RW) */
#define RBA_REG_VADC_GxARBPR_CSM2_POS                                      RBA_REG_VADC_UL(11)
#define RBA_REG_VADC_GxARBPR_CSM2_LEN                                      RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxARBPR_ASEN0 (RW) */
#define RBA_REG_VADC_GxARBPR_ASEN0_POS                                     RBA_REG_VADC_UL(24)
#define RBA_REG_VADC_GxARBPR_ASEN0_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxARBPR_ASEN1 (RW) */
#define RBA_REG_VADC_GxARBPR_ASEN1_POS                                     RBA_REG_VADC_UL(25)
#define RBA_REG_VADC_GxARBPR_ASEN1_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxARBPR_ASEN2 (RW) */
#define RBA_REG_VADC_GxARBPR_ASEN2_POS                                     RBA_REG_VADC_UL(26)
#define RBA_REG_VADC_GxARBPR_ASEN2_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH0 (RW) */
#define RBA_REG_VADC_GxCHASS_ASSCH0_POS                                    RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxCHASS_ASSCH0_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH1 (RW) */
#define RBA_REG_VADC_GxCHASS_ASSCH1_POS                                    RBA_REG_VADC_UL(1)
#define RBA_REG_VADC_GxCHASS_ASSCH1_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH2 (RW) */
#define RBA_REG_VADC_GxCHASS_ASSCH2_POS                                    RBA_REG_VADC_UL(2)
#define RBA_REG_VADC_GxCHASS_ASSCH2_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH3 (RW) */
#define RBA_REG_VADC_GxCHASS_ASSCH3_POS                                    RBA_REG_VADC_UL(3)
#define RBA_REG_VADC_GxCHASS_ASSCH3_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH4 (RW) */
#define RBA_REG_VADC_GxCHASS_ASSCH4_POS                                    RBA_REG_VADC_UL(4)
#define RBA_REG_VADC_GxCHASS_ASSCH4_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH5 (RW) */
#define RBA_REG_VADC_GxCHASS_ASSCH5_POS                                    RBA_REG_VADC_UL(5)
#define RBA_REG_VADC_GxCHASS_ASSCH5_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH6 (RW) */
#define RBA_REG_VADC_GxCHASS_ASSCH6_POS                                    RBA_REG_VADC_UL(6)
#define RBA_REG_VADC_GxCHASS_ASSCH6_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH7 (RW) */
#define RBA_REG_VADC_GxCHASS_ASSCH7_POS                                    RBA_REG_VADC_UL(7)
#define RBA_REG_VADC_GxCHASS_ASSCH7_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH8 (RW) */
#define RBA_REG_VADC_GxCHASS_ASSCH8_POS                                    RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_GxCHASS_ASSCH8_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH9 (RW) */
#define RBA_REG_VADC_GxCHASS_ASSCH9_POS                                    RBA_REG_VADC_UL(9)
#define RBA_REG_VADC_GxCHASS_ASSCH9_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH10 (RW) */
#define RBA_REG_VADC_GxCHASS_ASSCH10_POS                                   RBA_REG_VADC_UL(10)
#define RBA_REG_VADC_GxCHASS_ASSCH10_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH11 (RW) */
#define RBA_REG_VADC_GxCHASS_ASSCH11_POS                                   RBA_REG_VADC_UL(11)
#define RBA_REG_VADC_GxCHASS_ASSCH11_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH12 (RW) */
#define RBA_REG_VADC_GxCHASS_ASSCH12_POS                                   RBA_REG_VADC_UL(12)
#define RBA_REG_VADC_GxCHASS_ASSCH12_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH13 (RW) */
#define RBA_REG_VADC_GxCHASS_ASSCH13_POS                                   RBA_REG_VADC_UL(13)
#define RBA_REG_VADC_GxCHASS_ASSCH13_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH14 (RW) */
#define RBA_REG_VADC_GxCHASS_ASSCH14_POS                                   RBA_REG_VADC_UL(14)
#define RBA_REG_VADC_GxCHASS_ASSCH14_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH15 (RW) */
#define RBA_REG_VADC_GxCHASS_ASSCH15_POS                                   RBA_REG_VADC_UL(15)
#define RBA_REG_VADC_GxCHASS_ASSCH15_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH16 (RW) */
#define RBA_REG_VADC_GxCHASS_ASSCH16_POS                                   RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_GxCHASS_ASSCH16_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH17 (RW) */
#define RBA_REG_VADC_GxCHASS_ASSCH17_POS                                   RBA_REG_VADC_UL(17)
#define RBA_REG_VADC_GxCHASS_ASSCH17_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH18 (RW) */
#define RBA_REG_VADC_GxCHASS_ASSCH18_POS                                   RBA_REG_VADC_UL(18)
#define RBA_REG_VADC_GxCHASS_ASSCH18_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH19 (RW) */
#define RBA_REG_VADC_GxCHASS_ASSCH19_POS                                   RBA_REG_VADC_UL(19)
#define RBA_REG_VADC_GxCHASS_ASSCH19_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH20 (RW) */
#define RBA_REG_VADC_GxCHASS_ASSCH20_POS                                   RBA_REG_VADC_UL(20)
#define RBA_REG_VADC_GxCHASS_ASSCH20_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH21 (RW) */
#define RBA_REG_VADC_GxCHASS_ASSCH21_POS                                   RBA_REG_VADC_UL(21)
#define RBA_REG_VADC_GxCHASS_ASSCH21_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH22 (RW) */
#define RBA_REG_VADC_GxCHASS_ASSCH22_POS                                   RBA_REG_VADC_UL(22)
#define RBA_REG_VADC_GxCHASS_ASSCH22_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH23 (RW) */
#define RBA_REG_VADC_GxCHASS_ASSCH23_POS                                   RBA_REG_VADC_UL(23)
#define RBA_REG_VADC_GxCHASS_ASSCH23_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH24 (RW) */
#define RBA_REG_VADC_GxCHASS_ASSCH24_POS                                   RBA_REG_VADC_UL(24)
#define RBA_REG_VADC_GxCHASS_ASSCH24_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH25 (RW) */
#define RBA_REG_VADC_GxCHASS_ASSCH25_POS                                   RBA_REG_VADC_UL(25)
#define RBA_REG_VADC_GxCHASS_ASSCH25_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH26 (RW) */
#define RBA_REG_VADC_GxCHASS_ASSCH26_POS                                   RBA_REG_VADC_UL(26)
#define RBA_REG_VADC_GxCHASS_ASSCH26_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH27 (RW) */
#define RBA_REG_VADC_GxCHASS_ASSCH27_POS                                   RBA_REG_VADC_UL(27)
#define RBA_REG_VADC_GxCHASS_ASSCH27_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH28 (RW) */
#define RBA_REG_VADC_GxCHASS_ASSCH28_POS                                   RBA_REG_VADC_UL(28)
#define RBA_REG_VADC_GxCHASS_ASSCH28_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH29 (RW) */
#define RBA_REG_VADC_GxCHASS_ASSCH29_POS                                   RBA_REG_VADC_UL(29)
#define RBA_REG_VADC_GxCHASS_ASSCH29_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH30 (RW) */
#define RBA_REG_VADC_GxCHASS_ASSCH30_POS                                   RBA_REG_VADC_UL(30)
#define RBA_REG_VADC_GxCHASS_ASSCH30_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHASS_ASSCH31 (RW) */
#define RBA_REG_VADC_GxCHASS_ASSCH31_POS                                   RBA_REG_VADC_UL(31)
#define RBA_REG_VADC_GxCHASS_ASSCH31_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxRRASS_ASSRR0 (RW) */
#define RBA_REG_VADC_GxRRASS_ASSRR0_POS                                    RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxRRASS_ASSRR0_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxRRASS_ASSRR1 (RW) */
#define RBA_REG_VADC_GxRRASS_ASSRR1_POS                                    RBA_REG_VADC_UL(1)
#define RBA_REG_VADC_GxRRASS_ASSRR1_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxRRASS_ASSRR2 (RW) */
#define RBA_REG_VADC_GxRRASS_ASSRR2_POS                                    RBA_REG_VADC_UL(2)
#define RBA_REG_VADC_GxRRASS_ASSRR2_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxRRASS_ASSRR3 (RW) */
#define RBA_REG_VADC_GxRRASS_ASSRR3_POS                                    RBA_REG_VADC_UL(3)
#define RBA_REG_VADC_GxRRASS_ASSRR3_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxRRASS_ASSRR4 (RW) */
#define RBA_REG_VADC_GxRRASS_ASSRR4_POS                                    RBA_REG_VADC_UL(4)
#define RBA_REG_VADC_GxRRASS_ASSRR4_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxRRASS_ASSRR5 (RW) */
#define RBA_REG_VADC_GxRRASS_ASSRR5_POS                                    RBA_REG_VADC_UL(5)
#define RBA_REG_VADC_GxRRASS_ASSRR5_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxRRASS_ASSRR6 (RW) */
#define RBA_REG_VADC_GxRRASS_ASSRR6_POS                                    RBA_REG_VADC_UL(6)
#define RBA_REG_VADC_GxRRASS_ASSRR6_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxRRASS_ASSRR7 (RW) */
#define RBA_REG_VADC_GxRRASS_ASSRR7_POS                                    RBA_REG_VADC_UL(7)
#define RBA_REG_VADC_GxRRASS_ASSRR7_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxRRASS_ASSRR8 (RW) */
#define RBA_REG_VADC_GxRRASS_ASSRR8_POS                                    RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_GxRRASS_ASSRR8_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxRRASS_ASSRR9 (RW) */
#define RBA_REG_VADC_GxRRASS_ASSRR9_POS                                    RBA_REG_VADC_UL(9)
#define RBA_REG_VADC_GxRRASS_ASSRR9_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxRRASS_ASSRR10 (RW) */
#define RBA_REG_VADC_GxRRASS_ASSRR10_POS                                   RBA_REG_VADC_UL(10)
#define RBA_REG_VADC_GxRRASS_ASSRR10_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxRRASS_ASSRR11 (RW) */
#define RBA_REG_VADC_GxRRASS_ASSRR11_POS                                   RBA_REG_VADC_UL(11)
#define RBA_REG_VADC_GxRRASS_ASSRR11_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxRRASS_ASSRR12 (RW) */
#define RBA_REG_VADC_GxRRASS_ASSRR12_POS                                   RBA_REG_VADC_UL(12)
#define RBA_REG_VADC_GxRRASS_ASSRR12_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxRRASS_ASSRR13 (RW) */
#define RBA_REG_VADC_GxRRASS_ASSRR13_POS                                   RBA_REG_VADC_UL(13)
#define RBA_REG_VADC_GxRRASS_ASSRR13_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxRRASS_ASSRR14 (RW) */
#define RBA_REG_VADC_GxRRASS_ASSRR14_POS                                   RBA_REG_VADC_UL(14)
#define RBA_REG_VADC_GxRRASS_ASSRR14_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxRRASS_ASSRR15 (RW) */
#define RBA_REG_VADC_GxRRASS_ASSRR15_POS                                   RBA_REG_VADC_UL(15)
#define RBA_REG_VADC_GxRRASS_ASSRR15_LEN                                   RBA_REG_VADC_UL(1)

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

/* RBA_REG_VADC_GxALIAS_ALIAS0 (RW) */
#define RBA_REG_VADC_GxALIAS_ALIAS0_POS                                    RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxALIAS_ALIAS0_LEN                                    RBA_REG_VADC_UL(5)

/* RBA_REG_VADC_GxALIAS_ALIAS1 (RW) */
#define RBA_REG_VADC_GxALIAS_ALIAS1_POS                                    RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_GxALIAS_ALIAS1_LEN                                    RBA_REG_VADC_UL(5)

/* RBA_REG_VADC_GxBOUND_BOUNDARY0 (RW) */
#define RBA_REG_VADC_GxBOUND_BOUNDARY0_POS                                 RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxBOUND_BOUNDARY0_LEN                                 RBA_REG_VADC_UL(12)

/* RBA_REG_VADC_GxBOUND_BOUNDARY1 (RW) */
#define RBA_REG_VADC_GxBOUND_BOUNDARY1_POS                                 RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_GxBOUND_BOUNDARY1_LEN                                 RBA_REG_VADC_UL(12)

/* RBA_REG_VADC_GxSYNCTR_STSEL (RW) */
#define RBA_REG_VADC_GxSYNCTR_STSEL_POS                                    RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxSYNCTR_STSEL_LEN                                    RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_GxSYNCTR_EVALR1 (RW) */
#define RBA_REG_VADC_GxSYNCTR_EVALR1_POS                                   RBA_REG_VADC_UL(4)
#define RBA_REG_VADC_GxSYNCTR_EVALR1_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxSYNCTR_EVALR2 (RW) */
#define RBA_REG_VADC_GxSYNCTR_EVALR2_POS                                   RBA_REG_VADC_UL(5)
#define RBA_REG_VADC_GxSYNCTR_EVALR2_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxSYNCTR_EVALR3 (RW) */
#define RBA_REG_VADC_GxSYNCTR_EVALR3_POS                                   RBA_REG_VADC_UL(6)
#define RBA_REG_VADC_GxSYNCTR_EVALR3_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxBFL_BFL0 (RH) */
#define RBA_REG_VADC_GxBFL_BFL0_POS                                        RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxBFL_BFL0_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxBFL_BFL1 (RH) */
#define RBA_REG_VADC_GxBFL_BFL1_POS                                        RBA_REG_VADC_UL(1)
#define RBA_REG_VADC_GxBFL_BFL1_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxBFL_BFL2 (RH) */
#define RBA_REG_VADC_GxBFL_BFL2_POS                                        RBA_REG_VADC_UL(2)
#define RBA_REG_VADC_GxBFL_BFL2_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxBFL_BFL3 (RH) */
#define RBA_REG_VADC_GxBFL_BFL3_POS                                        RBA_REG_VADC_UL(3)
#define RBA_REG_VADC_GxBFL_BFL3_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxBFL_BFA0 (RW) */
#define RBA_REG_VADC_GxBFL_BFA0_POS                                        RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_GxBFL_BFA0_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxBFL_BFA1 (RW) */
#define RBA_REG_VADC_GxBFL_BFA1_POS                                        RBA_REG_VADC_UL(9)
#define RBA_REG_VADC_GxBFL_BFA1_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxBFL_BFA2 (RW) */
#define RBA_REG_VADC_GxBFL_BFA2_POS                                        RBA_REG_VADC_UL(10)
#define RBA_REG_VADC_GxBFL_BFA2_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxBFL_BFA3 (RW) */
#define RBA_REG_VADC_GxBFL_BFA3_POS                                        RBA_REG_VADC_UL(11)
#define RBA_REG_VADC_GxBFL_BFA3_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxBFL_BFI0 (RW) */
#define RBA_REG_VADC_GxBFL_BFI0_POS                                        RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_GxBFL_BFI0_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxBFL_BFI1 (RW) */
#define RBA_REG_VADC_GxBFL_BFI1_POS                                        RBA_REG_VADC_UL(17)
#define RBA_REG_VADC_GxBFL_BFI1_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxBFL_BFI2 (RW) */
#define RBA_REG_VADC_GxBFL_BFI2_POS                                        RBA_REG_VADC_UL(18)
#define RBA_REG_VADC_GxBFL_BFI2_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxBFL_BFI3 (RW) */
#define RBA_REG_VADC_GxBFL_BFI3_POS                                        RBA_REG_VADC_UL(19)
#define RBA_REG_VADC_GxBFL_BFI3_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxBFLS_BFC0 (W) */
#define RBA_REG_VADC_GxBFLS_BFC0_POS                                       RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxBFLS_BFC0_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxBFLS_BFC1 (W) */
#define RBA_REG_VADC_GxBFLS_BFC1_POS                                       RBA_REG_VADC_UL(1)
#define RBA_REG_VADC_GxBFLS_BFC1_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxBFLS_BFC2 (W) */
#define RBA_REG_VADC_GxBFLS_BFC2_POS                                       RBA_REG_VADC_UL(2)
#define RBA_REG_VADC_GxBFLS_BFC2_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxBFLS_BFC3 (W) */
#define RBA_REG_VADC_GxBFLS_BFC3_POS                                       RBA_REG_VADC_UL(3)
#define RBA_REG_VADC_GxBFLS_BFC3_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxBFLS_BFS0 (W) */
#define RBA_REG_VADC_GxBFLS_BFS0_POS                                       RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_GxBFLS_BFS0_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxBFLS_BFS1 (W) */
#define RBA_REG_VADC_GxBFLS_BFS1_POS                                       RBA_REG_VADC_UL(17)
#define RBA_REG_VADC_GxBFLS_BFS1_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxBFLS_BFS2 (W) */
#define RBA_REG_VADC_GxBFLS_BFS2_POS                                       RBA_REG_VADC_UL(18)
#define RBA_REG_VADC_GxBFLS_BFS2_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxBFLS_BFS3 (W) */
#define RBA_REG_VADC_GxBFLS_BFS3_POS                                       RBA_REG_VADC_UL(19)
#define RBA_REG_VADC_GxBFLS_BFS3_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxBFLC_BFM0 (RW) */
#define RBA_REG_VADC_GxBFLC_BFM0_POS                                       RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxBFLC_BFM0_LEN                                       RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxBFLC_BFM1 (RW) */
#define RBA_REG_VADC_GxBFLC_BFM1_POS                                       RBA_REG_VADC_UL(4)
#define RBA_REG_VADC_GxBFLC_BFM1_LEN                                       RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxBFLC_BFM2 (RW) */
#define RBA_REG_VADC_GxBFLC_BFM2_POS                                       RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_GxBFLC_BFM2_LEN                                       RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxBFLC_BFM3 (RW) */
#define RBA_REG_VADC_GxBFLC_BFM3_POS                                       RBA_REG_VADC_UL(12)
#define RBA_REG_VADC_GxBFLC_BFM3_LEN                                       RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxBFLNP_BFL0NP (RW) */
#define RBA_REG_VADC_GxBFLNP_BFL0NP_POS                                    RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxBFLNP_BFL0NP_LEN                                    RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxBFLNP_BFL1NP (RW) */
#define RBA_REG_VADC_GxBFLNP_BFL1NP_POS                                    RBA_REG_VADC_UL(4)
#define RBA_REG_VADC_GxBFLNP_BFL1NP_LEN                                    RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxBFLNP_BFL2NP (RW) */
#define RBA_REG_VADC_GxBFLNP_BFL2NP_POS                                    RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_GxBFLNP_BFL2NP_LEN                                    RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxBFLNP_BFL3NP (RW) */
#define RBA_REG_VADC_GxBFLNP_BFL3NP_POS                                    RBA_REG_VADC_UL(12)
#define RBA_REG_VADC_GxBFLNP_BFL3NP_LEN                                    RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxQCTRL0_SRCRESREG (RW) */
#define RBA_REG_VADC_GxQCTRL0_SRCRESREG_POS                                RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxQCTRL0_SRCRESREG_LEN                                RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxQCTRL0_XTSEL (RW) */
#define RBA_REG_VADC_GxQCTRL0_XTSEL_POS                                    RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_GxQCTRL0_XTSEL_LEN                                    RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxQCTRL0_XTLVL (RH) */
#define RBA_REG_VADC_GxQCTRL0_XTLVL_POS                                    RBA_REG_VADC_UL(12)
#define RBA_REG_VADC_GxQCTRL0_XTLVL_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxQCTRL0_XTMODE (RW) */
#define RBA_REG_VADC_GxQCTRL0_XTMODE_POS                                   RBA_REG_VADC_UL(13)
#define RBA_REG_VADC_GxQCTRL0_XTMODE_LEN                                   RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_GxQCTRL0_XTWC (W) */
#define RBA_REG_VADC_GxQCTRL0_XTWC_POS                                     RBA_REG_VADC_UL(15)
#define RBA_REG_VADC_GxQCTRL0_XTWC_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxQCTRL0_GTSEL (RW) */
#define RBA_REG_VADC_GxQCTRL0_GTSEL_POS                                    RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_GxQCTRL0_GTSEL_LEN                                    RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxQCTRL0_GTLVL (RH) */
#define RBA_REG_VADC_GxQCTRL0_GTLVL_POS                                    RBA_REG_VADC_UL(20)
#define RBA_REG_VADC_GxQCTRL0_GTLVL_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxQCTRL0_GTWC (W) */
#define RBA_REG_VADC_GxQCTRL0_GTWC_POS                                     RBA_REG_VADC_UL(23)
#define RBA_REG_VADC_GxQCTRL0_GTWC_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxQCTRL0_TMEN (RW) */
#define RBA_REG_VADC_GxQCTRL0_TMEN_POS                                     RBA_REG_VADC_UL(28)
#define RBA_REG_VADC_GxQCTRL0_TMEN_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxQCTRL0_TMWC (W) */
#define RBA_REG_VADC_GxQCTRL0_TMWC_POS                                     RBA_REG_VADC_UL(31)
#define RBA_REG_VADC_GxQCTRL0_TMWC_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxQMR0_ENGT (RW) */
#define RBA_REG_VADC_GxQMR0_ENGT_POS                                       RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxQMR0_ENGT_LEN                                       RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_GxQMR0_ENTR (RW) */
#define RBA_REG_VADC_GxQMR0_ENTR_POS                                       RBA_REG_VADC_UL(2)
#define RBA_REG_VADC_GxQMR0_ENTR_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxQMR0_CLRV (W) */
#define RBA_REG_VADC_GxQMR0_CLRV_POS                                       RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_GxQMR0_CLRV_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxQMR0_TREV (W) */
#define RBA_REG_VADC_GxQMR0_TREV_POS                                       RBA_REG_VADC_UL(9)
#define RBA_REG_VADC_GxQMR0_TREV_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxQMR0_FLUSH (W) */
#define RBA_REG_VADC_GxQMR0_FLUSH_POS                                      RBA_REG_VADC_UL(10)
#define RBA_REG_VADC_GxQMR0_FLUSH_LEN                                      RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxQMR0_CEV (W) */
#define RBA_REG_VADC_GxQMR0_CEV_POS                                        RBA_REG_VADC_UL(11)
#define RBA_REG_VADC_GxQMR0_CEV_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxQMR0_RPTDIS (RW) */
#define RBA_REG_VADC_GxQMR0_RPTDIS_POS                                     RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_GxQMR0_RPTDIS_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxQSR0_FILL (RH) */
#define RBA_REG_VADC_GxQSR0_FILL_POS                                       RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxQSR0_FILL_LEN                                       RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxQSR0_EMPTY (RH) */
#define RBA_REG_VADC_GxQSR0_EMPTY_POS                                      RBA_REG_VADC_UL(5)
#define RBA_REG_VADC_GxQSR0_EMPTY_LEN                                      RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxQSR0_REQGT (RH) */
#define RBA_REG_VADC_GxQSR0_REQGT_POS                                      RBA_REG_VADC_UL(7)
#define RBA_REG_VADC_GxQSR0_REQGT_LEN                                      RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxQSR0_EV (RH) */
#define RBA_REG_VADC_GxQSR0_EV_POS                                         RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_GxQSR0_EV_LEN                                         RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxQ0R0_REQCHNR (RH) */
#define RBA_REG_VADC_GxQ0R0_REQCHNR_POS                                    RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxQ0R0_REQCHNR_LEN                                    RBA_REG_VADC_UL(5)

/* RBA_REG_VADC_GxQ0R0_RF (RH) */
#define RBA_REG_VADC_GxQ0R0_RF_POS                                         RBA_REG_VADC_UL(5)
#define RBA_REG_VADC_GxQ0R0_RF_LEN                                         RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxQ0R0_ENSI (RH) */
#define RBA_REG_VADC_GxQ0R0_ENSI_POS                                       RBA_REG_VADC_UL(6)
#define RBA_REG_VADC_GxQ0R0_ENSI_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxQ0R0_EXTR (RH) */
#define RBA_REG_VADC_GxQ0R0_EXTR_POS                                       RBA_REG_VADC_UL(7)
#define RBA_REG_VADC_GxQ0R0_EXTR_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxQ0R0_V (RH) */
#define RBA_REG_VADC_GxQ0R0_V_POS                                          RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_GxQ0R0_V_LEN                                          RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxQBUR0_REQCHNR (RH) */
#define RBA_REG_VADC_GxQBUR0_REQCHNR_POS                                   RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxQBUR0_REQCHNR_LEN                                   RBA_REG_VADC_UL(5)

/* RBA_REG_VADC_GxQBUR0_RF (RH) */
#define RBA_REG_VADC_GxQBUR0_RF_POS                                        RBA_REG_VADC_UL(5)
#define RBA_REG_VADC_GxQBUR0_RF_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxQBUR0_ENSI (RH) */
#define RBA_REG_VADC_GxQBUR0_ENSI_POS                                      RBA_REG_VADC_UL(6)
#define RBA_REG_VADC_GxQBUR0_ENSI_LEN                                      RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxQBUR0_EXTR (RH) */
#define RBA_REG_VADC_GxQBUR0_EXTR_POS                                      RBA_REG_VADC_UL(7)
#define RBA_REG_VADC_GxQBUR0_EXTR_LEN                                      RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxQBUR0_V (RH) */
#define RBA_REG_VADC_GxQBUR0_V_POS                                         RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_GxQBUR0_V_LEN                                         RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxASCTRL_SRCRESREG (RW) */
#define RBA_REG_VADC_GxASCTRL_SRCRESREG_POS                                RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxASCTRL_SRCRESREG_LEN                                RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxASCTRL_XTSEL (RW) */
#define RBA_REG_VADC_GxASCTRL_XTSEL_POS                                    RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_GxASCTRL_XTSEL_LEN                                    RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxASCTRL_XTLVL (RH) */
#define RBA_REG_VADC_GxASCTRL_XTLVL_POS                                    RBA_REG_VADC_UL(12)
#define RBA_REG_VADC_GxASCTRL_XTLVL_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxASCTRL_XTMODE (RW) */
#define RBA_REG_VADC_GxASCTRL_XTMODE_POS                                   RBA_REG_VADC_UL(13)
#define RBA_REG_VADC_GxASCTRL_XTMODE_LEN                                   RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_GxASCTRL_XTWC (W) */
#define RBA_REG_VADC_GxASCTRL_XTWC_POS                                     RBA_REG_VADC_UL(15)
#define RBA_REG_VADC_GxASCTRL_XTWC_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxASCTRL_GTSEL (RW) */
#define RBA_REG_VADC_GxASCTRL_GTSEL_POS                                    RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_GxASCTRL_GTSEL_LEN                                    RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxASCTRL_GTLVL (RH) */
#define RBA_REG_VADC_GxASCTRL_GTLVL_POS                                    RBA_REG_VADC_UL(20)
#define RBA_REG_VADC_GxASCTRL_GTLVL_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxASCTRL_GTWC (W) */
#define RBA_REG_VADC_GxASCTRL_GTWC_POS                                     RBA_REG_VADC_UL(23)
#define RBA_REG_VADC_GxASCTRL_GTWC_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxASCTRL_TMEN (RW) */
#define RBA_REG_VADC_GxASCTRL_TMEN_POS                                     RBA_REG_VADC_UL(28)
#define RBA_REG_VADC_GxASCTRL_TMEN_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxASCTRL_TMWC (W) */
#define RBA_REG_VADC_GxASCTRL_TMWC_POS                                     RBA_REG_VADC_UL(31)
#define RBA_REG_VADC_GxASCTRL_TMWC_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxASMR_ENGT (RW) */
#define RBA_REG_VADC_GxASMR_ENGT_POS                                       RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxASMR_ENGT_LEN                                       RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_GxASMR_ENTR (RW) */
#define RBA_REG_VADC_GxASMR_ENTR_POS                                       RBA_REG_VADC_UL(2)
#define RBA_REG_VADC_GxASMR_ENTR_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxASMR_ENSI (RW) */
#define RBA_REG_VADC_GxASMR_ENSI_POS                                       RBA_REG_VADC_UL(3)
#define RBA_REG_VADC_GxASMR_ENSI_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxASMR_SCAN (RW) */
#define RBA_REG_VADC_GxASMR_SCAN_POS                                       RBA_REG_VADC_UL(4)
#define RBA_REG_VADC_GxASMR_SCAN_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxASMR_LDM (RW) */
#define RBA_REG_VADC_GxASMR_LDM_POS                                        RBA_REG_VADC_UL(5)
#define RBA_REG_VADC_GxASMR_LDM_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxASMR_REQGT (RH) */
#define RBA_REG_VADC_GxASMR_REQGT_POS                                      RBA_REG_VADC_UL(7)
#define RBA_REG_VADC_GxASMR_REQGT_LEN                                      RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxASMR_CLRPND (W) */
#define RBA_REG_VADC_GxASMR_CLRPND_POS                                     RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_GxASMR_CLRPND_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxASMR_LDEV (W) */
#define RBA_REG_VADC_GxASMR_LDEV_POS                                       RBA_REG_VADC_UL(9)
#define RBA_REG_VADC_GxASMR_LDEV_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxASMR_RPTDIS (RW) */
#define RBA_REG_VADC_GxASMR_RPTDIS_POS                                     RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_GxASMR_RPTDIS_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxASSEL_CHSEL (RW) */
#define RBA_REG_VADC_GxASSEL_CHSEL_POS                                     RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxASSEL_CHSEL_LEN                                     RBA_REG_VADC_UL(32)

/* RBA_REG_VADC_GxASPND_CHPND (RW) */
#define RBA_REG_VADC_GxASPND_CHPND_POS                                     RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxASPND_CHPND_LEN                                     RBA_REG_VADC_UL(32)

/* RBA_REG_VADC_GxCEFLAG_CEV0 (RWH) */
#define RBA_REG_VADC_GxCEFLAG_CEV0_POS                                     RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxCEFLAG_CEV0_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCEFLAG_CEV1 (RWH) */
#define RBA_REG_VADC_GxCEFLAG_CEV1_POS                                     RBA_REG_VADC_UL(1)
#define RBA_REG_VADC_GxCEFLAG_CEV1_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCEFLAG_CEV2 (RWH) */
#define RBA_REG_VADC_GxCEFLAG_CEV2_POS                                     RBA_REG_VADC_UL(2)
#define RBA_REG_VADC_GxCEFLAG_CEV2_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCEFLAG_CEV3 (RWH) */
#define RBA_REG_VADC_GxCEFLAG_CEV3_POS                                     RBA_REG_VADC_UL(3)
#define RBA_REG_VADC_GxCEFLAG_CEV3_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCEFLAG_CEV4 (RWH) */
#define RBA_REG_VADC_GxCEFLAG_CEV4_POS                                     RBA_REG_VADC_UL(4)
#define RBA_REG_VADC_GxCEFLAG_CEV4_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCEFLAG_CEV5 (RWH) */
#define RBA_REG_VADC_GxCEFLAG_CEV5_POS                                     RBA_REG_VADC_UL(5)
#define RBA_REG_VADC_GxCEFLAG_CEV5_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCEFLAG_CEV6 (RWH) */
#define RBA_REG_VADC_GxCEFLAG_CEV6_POS                                     RBA_REG_VADC_UL(6)
#define RBA_REG_VADC_GxCEFLAG_CEV6_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCEFLAG_CEV7 (RWH) */
#define RBA_REG_VADC_GxCEFLAG_CEV7_POS                                     RBA_REG_VADC_UL(7)
#define RBA_REG_VADC_GxCEFLAG_CEV7_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFLAG_REV0 (RWH) */
#define RBA_REG_VADC_GxREFLAG_REV0_POS                                     RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxREFLAG_REV0_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFLAG_REV1 (RWH) */
#define RBA_REG_VADC_GxREFLAG_REV1_POS                                     RBA_REG_VADC_UL(1)
#define RBA_REG_VADC_GxREFLAG_REV1_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFLAG_REV2 (RWH) */
#define RBA_REG_VADC_GxREFLAG_REV2_POS                                     RBA_REG_VADC_UL(2)
#define RBA_REG_VADC_GxREFLAG_REV2_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFLAG_REV3 (RWH) */
#define RBA_REG_VADC_GxREFLAG_REV3_POS                                     RBA_REG_VADC_UL(3)
#define RBA_REG_VADC_GxREFLAG_REV3_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFLAG_REV4 (RWH) */
#define RBA_REG_VADC_GxREFLAG_REV4_POS                                     RBA_REG_VADC_UL(4)
#define RBA_REG_VADC_GxREFLAG_REV4_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFLAG_REV5 (RWH) */
#define RBA_REG_VADC_GxREFLAG_REV5_POS                                     RBA_REG_VADC_UL(5)
#define RBA_REG_VADC_GxREFLAG_REV5_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFLAG_REV6 (RWH) */
#define RBA_REG_VADC_GxREFLAG_REV6_POS                                     RBA_REG_VADC_UL(6)
#define RBA_REG_VADC_GxREFLAG_REV6_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFLAG_REV7 (RWH) */
#define RBA_REG_VADC_GxREFLAG_REV7_POS                                     RBA_REG_VADC_UL(7)
#define RBA_REG_VADC_GxREFLAG_REV7_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFLAG_REV8 (RWH) */
#define RBA_REG_VADC_GxREFLAG_REV8_POS                                     RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_GxREFLAG_REV8_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFLAG_REV9 (RWH) */
#define RBA_REG_VADC_GxREFLAG_REV9_POS                                     RBA_REG_VADC_UL(9)
#define RBA_REG_VADC_GxREFLAG_REV9_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFLAG_REV10 (RWH) */
#define RBA_REG_VADC_GxREFLAG_REV10_POS                                    RBA_REG_VADC_UL(10)
#define RBA_REG_VADC_GxREFLAG_REV10_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFLAG_REV11 (RWH) */
#define RBA_REG_VADC_GxREFLAG_REV11_POS                                    RBA_REG_VADC_UL(11)
#define RBA_REG_VADC_GxREFLAG_REV11_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFLAG_REV12 (RWH) */
#define RBA_REG_VADC_GxREFLAG_REV12_POS                                    RBA_REG_VADC_UL(12)
#define RBA_REG_VADC_GxREFLAG_REV12_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFLAG_REV13 (RWH) */
#define RBA_REG_VADC_GxREFLAG_REV13_POS                                    RBA_REG_VADC_UL(13)
#define RBA_REG_VADC_GxREFLAG_REV13_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFLAG_REV14 (RWH) */
#define RBA_REG_VADC_GxREFLAG_REV14_POS                                    RBA_REG_VADC_UL(14)
#define RBA_REG_VADC_GxREFLAG_REV14_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFLAG_REV15 (RWH) */
#define RBA_REG_VADC_GxREFLAG_REV15_POS                                    RBA_REG_VADC_UL(15)
#define RBA_REG_VADC_GxREFLAG_REV15_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxSEFLAG_SEV0 (RWH) */
#define RBA_REG_VADC_GxSEFLAG_SEV0_POS                                     RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxSEFLAG_SEV0_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxSEFLAG_SEV1 (RWH) */
#define RBA_REG_VADC_GxSEFLAG_SEV1_POS                                     RBA_REG_VADC_UL(1)
#define RBA_REG_VADC_GxSEFLAG_SEV1_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCEFCLR_CEV0 (W) */
#define RBA_REG_VADC_GxCEFCLR_CEV0_POS                                     RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxCEFCLR_CEV0_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCEFCLR_CEV1 (W) */
#define RBA_REG_VADC_GxCEFCLR_CEV1_POS                                     RBA_REG_VADC_UL(1)
#define RBA_REG_VADC_GxCEFCLR_CEV1_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCEFCLR_CEV2 (W) */
#define RBA_REG_VADC_GxCEFCLR_CEV2_POS                                     RBA_REG_VADC_UL(2)
#define RBA_REG_VADC_GxCEFCLR_CEV2_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCEFCLR_CEV3 (W) */
#define RBA_REG_VADC_GxCEFCLR_CEV3_POS                                     RBA_REG_VADC_UL(3)
#define RBA_REG_VADC_GxCEFCLR_CEV3_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCEFCLR_CEV4 (W) */
#define RBA_REG_VADC_GxCEFCLR_CEV4_POS                                     RBA_REG_VADC_UL(4)
#define RBA_REG_VADC_GxCEFCLR_CEV4_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCEFCLR_CEV5 (W) */
#define RBA_REG_VADC_GxCEFCLR_CEV5_POS                                     RBA_REG_VADC_UL(5)
#define RBA_REG_VADC_GxCEFCLR_CEV5_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCEFCLR_CEV6 (W) */
#define RBA_REG_VADC_GxCEFCLR_CEV6_POS                                     RBA_REG_VADC_UL(6)
#define RBA_REG_VADC_GxCEFCLR_CEV6_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCEFCLR_CEV7 (W) */
#define RBA_REG_VADC_GxCEFCLR_CEV7_POS                                     RBA_REG_VADC_UL(7)
#define RBA_REG_VADC_GxCEFCLR_CEV7_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFCLR_REV0 (W) */
#define RBA_REG_VADC_GxREFCLR_REV0_POS                                     RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxREFCLR_REV0_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFCLR_REV1 (W) */
#define RBA_REG_VADC_GxREFCLR_REV1_POS                                     RBA_REG_VADC_UL(1)
#define RBA_REG_VADC_GxREFCLR_REV1_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFCLR_REV2 (W) */
#define RBA_REG_VADC_GxREFCLR_REV2_POS                                     RBA_REG_VADC_UL(2)
#define RBA_REG_VADC_GxREFCLR_REV2_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFCLR_REV3 (W) */
#define RBA_REG_VADC_GxREFCLR_REV3_POS                                     RBA_REG_VADC_UL(3)
#define RBA_REG_VADC_GxREFCLR_REV3_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFCLR_REV4 (W) */
#define RBA_REG_VADC_GxREFCLR_REV4_POS                                     RBA_REG_VADC_UL(4)
#define RBA_REG_VADC_GxREFCLR_REV4_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFCLR_REV5 (W) */
#define RBA_REG_VADC_GxREFCLR_REV5_POS                                     RBA_REG_VADC_UL(5)
#define RBA_REG_VADC_GxREFCLR_REV5_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFCLR_REV6 (W) */
#define RBA_REG_VADC_GxREFCLR_REV6_POS                                     RBA_REG_VADC_UL(6)
#define RBA_REG_VADC_GxREFCLR_REV6_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFCLR_REV7 (W) */
#define RBA_REG_VADC_GxREFCLR_REV7_POS                                     RBA_REG_VADC_UL(7)
#define RBA_REG_VADC_GxREFCLR_REV7_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFCLR_REV8 (W) */
#define RBA_REG_VADC_GxREFCLR_REV8_POS                                     RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_GxREFCLR_REV8_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFCLR_REV9 (W) */
#define RBA_REG_VADC_GxREFCLR_REV9_POS                                     RBA_REG_VADC_UL(9)
#define RBA_REG_VADC_GxREFCLR_REV9_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFCLR_REV10 (W) */
#define RBA_REG_VADC_GxREFCLR_REV10_POS                                    RBA_REG_VADC_UL(10)
#define RBA_REG_VADC_GxREFCLR_REV10_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFCLR_REV11 (W) */
#define RBA_REG_VADC_GxREFCLR_REV11_POS                                    RBA_REG_VADC_UL(11)
#define RBA_REG_VADC_GxREFCLR_REV11_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFCLR_REV12 (W) */
#define RBA_REG_VADC_GxREFCLR_REV12_POS                                    RBA_REG_VADC_UL(12)
#define RBA_REG_VADC_GxREFCLR_REV12_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFCLR_REV13 (W) */
#define RBA_REG_VADC_GxREFCLR_REV13_POS                                    RBA_REG_VADC_UL(13)
#define RBA_REG_VADC_GxREFCLR_REV13_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFCLR_REV14 (W) */
#define RBA_REG_VADC_GxREFCLR_REV14_POS                                    RBA_REG_VADC_UL(14)
#define RBA_REG_VADC_GxREFCLR_REV14_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxREFCLR_REV15 (W) */
#define RBA_REG_VADC_GxREFCLR_REV15_POS                                    RBA_REG_VADC_UL(15)
#define RBA_REG_VADC_GxREFCLR_REV15_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxSEFCLR_SEV0 (W) */
#define RBA_REG_VADC_GxSEFCLR_SEV0_POS                                     RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxSEFCLR_SEV0_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxSEFCLR_SEV1 (W) */
#define RBA_REG_VADC_GxSEFCLR_SEV1_POS                                     RBA_REG_VADC_UL(1)
#define RBA_REG_VADC_GxSEFCLR_SEV1_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCEVNP0_CEV0NP (RW) */
#define RBA_REG_VADC_GxCEVNP0_CEV0NP_POS                                   RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxCEVNP0_CEV0NP_LEN                                   RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxCEVNP0_CEV1NP (RW) */
#define RBA_REG_VADC_GxCEVNP0_CEV1NP_POS                                   RBA_REG_VADC_UL(4)
#define RBA_REG_VADC_GxCEVNP0_CEV1NP_LEN                                   RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxCEVNP0_CEV2NP (RW) */
#define RBA_REG_VADC_GxCEVNP0_CEV2NP_POS                                   RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_GxCEVNP0_CEV2NP_LEN                                   RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxCEVNP0_CEV3NP (RW) */
#define RBA_REG_VADC_GxCEVNP0_CEV3NP_POS                                   RBA_REG_VADC_UL(12)
#define RBA_REG_VADC_GxCEVNP0_CEV3NP_LEN                                   RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxCEVNP0_CEV4NP (RW) */
#define RBA_REG_VADC_GxCEVNP0_CEV4NP_POS                                   RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_GxCEVNP0_CEV4NP_LEN                                   RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxCEVNP0_CEV5NP (RW) */
#define RBA_REG_VADC_GxCEVNP0_CEV5NP_POS                                   RBA_REG_VADC_UL(20)
#define RBA_REG_VADC_GxCEVNP0_CEV5NP_LEN                                   RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxCEVNP0_CEV6NP (RW) */
#define RBA_REG_VADC_GxCEVNP0_CEV6NP_POS                                   RBA_REG_VADC_UL(24)
#define RBA_REG_VADC_GxCEVNP0_CEV6NP_LEN                                   RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxCEVNP0_CEV7NP (RW) */
#define RBA_REG_VADC_GxCEVNP0_CEV7NP_POS                                   RBA_REG_VADC_UL(28)
#define RBA_REG_VADC_GxCEVNP0_CEV7NP_LEN                                   RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxREVNP0_REV0NP (RW) */
#define RBA_REG_VADC_GxREVNP0_REV0NP_POS                                   RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxREVNP0_REV0NP_LEN                                   RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxREVNP0_REV1NP (RW) */
#define RBA_REG_VADC_GxREVNP0_REV1NP_POS                                   RBA_REG_VADC_UL(4)
#define RBA_REG_VADC_GxREVNP0_REV1NP_LEN                                   RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxREVNP0_REV2NP (RW) */
#define RBA_REG_VADC_GxREVNP0_REV2NP_POS                                   RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_GxREVNP0_REV2NP_LEN                                   RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxREVNP0_REV3NP (RW) */
#define RBA_REG_VADC_GxREVNP0_REV3NP_POS                                   RBA_REG_VADC_UL(12)
#define RBA_REG_VADC_GxREVNP0_REV3NP_LEN                                   RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxREVNP0_REV4NP (RW) */
#define RBA_REG_VADC_GxREVNP0_REV4NP_POS                                   RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_GxREVNP0_REV4NP_LEN                                   RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxREVNP0_REV5NP (RW) */
#define RBA_REG_VADC_GxREVNP0_REV5NP_POS                                   RBA_REG_VADC_UL(20)
#define RBA_REG_VADC_GxREVNP0_REV5NP_LEN                                   RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxREVNP0_REV6NP (RW) */
#define RBA_REG_VADC_GxREVNP0_REV6NP_POS                                   RBA_REG_VADC_UL(24)
#define RBA_REG_VADC_GxREVNP0_REV6NP_LEN                                   RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxREVNP0_REV7NP (RW) */
#define RBA_REG_VADC_GxREVNP0_REV7NP_POS                                   RBA_REG_VADC_UL(28)
#define RBA_REG_VADC_GxREVNP0_REV7NP_LEN                                   RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxREVNP1_REV8NP (RW) */
#define RBA_REG_VADC_GxREVNP1_REV8NP_POS                                   RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxREVNP1_REV8NP_LEN                                   RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxREVNP1_REV9NP (RW) */
#define RBA_REG_VADC_GxREVNP1_REV9NP_POS                                   RBA_REG_VADC_UL(4)
#define RBA_REG_VADC_GxREVNP1_REV9NP_LEN                                   RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxREVNP1_REV10NP (RW) */
#define RBA_REG_VADC_GxREVNP1_REV10NP_POS                                  RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_GxREVNP1_REV10NP_LEN                                  RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxREVNP1_REV11NP (RW) */
#define RBA_REG_VADC_GxREVNP1_REV11NP_POS                                  RBA_REG_VADC_UL(12)
#define RBA_REG_VADC_GxREVNP1_REV11NP_LEN                                  RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxREVNP1_REV12NP (RW) */
#define RBA_REG_VADC_GxREVNP1_REV12NP_POS                                  RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_GxREVNP1_REV12NP_LEN                                  RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxREVNP1_REV13NP (RW) */
#define RBA_REG_VADC_GxREVNP1_REV13NP_POS                                  RBA_REG_VADC_UL(20)
#define RBA_REG_VADC_GxREVNP1_REV13NP_LEN                                  RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxREVNP1_REV14NP (RW) */
#define RBA_REG_VADC_GxREVNP1_REV14NP_POS                                  RBA_REG_VADC_UL(24)
#define RBA_REG_VADC_GxREVNP1_REV14NP_LEN                                  RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxREVNP1_REV15NP (RW) */
#define RBA_REG_VADC_GxREVNP1_REV15NP_POS                                  RBA_REG_VADC_UL(28)
#define RBA_REG_VADC_GxREVNP1_REV15NP_LEN                                  RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxSEVNP_SEV0NP (RW) */
#define RBA_REG_VADC_GxSEVNP_SEV0NP_POS                                    RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxSEVNP_SEV0NP_LEN                                    RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxSEVNP_SEV1NP (RW) */
#define RBA_REG_VADC_GxSEVNP_SEV1NP_POS                                    RBA_REG_VADC_UL(4)
#define RBA_REG_VADC_GxSEVNP_SEV1NP_LEN                                    RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxSRACT_AGSR0 (W) */
#define RBA_REG_VADC_GxSRACT_AGSR0_POS                                     RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxSRACT_AGSR0_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxSRACT_AGSR1 (W) */
#define RBA_REG_VADC_GxSRACT_AGSR1_POS                                     RBA_REG_VADC_UL(1)
#define RBA_REG_VADC_GxSRACT_AGSR1_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxSRACT_AGSR2 (W) */
#define RBA_REG_VADC_GxSRACT_AGSR2_POS                                     RBA_REG_VADC_UL(2)
#define RBA_REG_VADC_GxSRACT_AGSR2_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxSRACT_AGSR3 (W) */
#define RBA_REG_VADC_GxSRACT_AGSR3_POS                                     RBA_REG_VADC_UL(3)
#define RBA_REG_VADC_GxSRACT_AGSR3_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxSRACT_ASSR0 (W) */
#define RBA_REG_VADC_GxSRACT_ASSR0_POS                                     RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_GxSRACT_ASSR0_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxSRACT_ASSR1 (W) */
#define RBA_REG_VADC_GxSRACT_ASSR1_POS                                     RBA_REG_VADC_UL(9)
#define RBA_REG_VADC_GxSRACT_ASSR1_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxSRACT_ASSR2 (W) */
#define RBA_REG_VADC_GxSRACT_ASSR2_POS                                     RBA_REG_VADC_UL(10)
#define RBA_REG_VADC_GxSRACT_ASSR2_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxSRACT_ASSR3 (W) */
#define RBA_REG_VADC_GxSRACT_ASSR3_POS                                     RBA_REG_VADC_UL(11)
#define RBA_REG_VADC_GxSRACT_ASSR3_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxEMUXCTR_EMUXSET (RW) */
#define RBA_REG_VADC_GxEMUXCTR_EMUXSET_POS                                 RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxEMUXCTR_EMUXSET_LEN                                 RBA_REG_VADC_UL(3)

/* RBA_REG_VADC_GxEMUXCTR_EMUXACT (RH) */
#define RBA_REG_VADC_GxEMUXCTR_EMUXACT_POS                                 RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_GxEMUXCTR_EMUXACT_LEN                                 RBA_REG_VADC_UL(3)

/* RBA_REG_VADC_GxEMUXCTR_EMUXCH (RW) */
#define RBA_REG_VADC_GxEMUXCTR_EMUXCH_POS                                  RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_GxEMUXCTR_EMUXCH_LEN                                  RBA_REG_VADC_UL(10)

/* RBA_REG_VADC_GxEMUXCTR_EMUXMODE (RW) */
#define RBA_REG_VADC_GxEMUXCTR_EMUXMODE_POS                                RBA_REG_VADC_UL(26)
#define RBA_REG_VADC_GxEMUXCTR_EMUXMODE_LEN                                RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_GxEMUXCTR_EMXCOD (RW) */
#define RBA_REG_VADC_GxEMUXCTR_EMXCOD_POS                                  RBA_REG_VADC_UL(28)
#define RBA_REG_VADC_GxEMUXCTR_EMXCOD_LEN                                  RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxEMUXCTR_EMXST (RW) */
#define RBA_REG_VADC_GxEMUXCTR_EMXST_POS                                   RBA_REG_VADC_UL(29)
#define RBA_REG_VADC_GxEMUXCTR_EMXST_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxEMUXCTR_EMXCSS (R) */
#define RBA_REG_VADC_GxEMUXCTR_EMXCSS_POS                                  RBA_REG_VADC_UL(30)
#define RBA_REG_VADC_GxEMUXCTR_EMXCSS_LEN                                  RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxEMUXCTR_EMXWC (W) */
#define RBA_REG_VADC_GxEMUXCTR_EMXWC_POS                                   RBA_REG_VADC_UL(31)
#define RBA_REG_VADC_GxEMUXCTR_EMXWC_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxVFR_VF0 (RWH) */
#define RBA_REG_VADC_GxVFR_VF0_POS                                         RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxVFR_VF0_LEN                                         RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxVFR_VF1 (RWH) */
#define RBA_REG_VADC_GxVFR_VF1_POS                                         RBA_REG_VADC_UL(1)
#define RBA_REG_VADC_GxVFR_VF1_LEN                                         RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxVFR_VF2 (RWH) */
#define RBA_REG_VADC_GxVFR_VF2_POS                                         RBA_REG_VADC_UL(2)
#define RBA_REG_VADC_GxVFR_VF2_LEN                                         RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxVFR_VF3 (RWH) */
#define RBA_REG_VADC_GxVFR_VF3_POS                                         RBA_REG_VADC_UL(3)
#define RBA_REG_VADC_GxVFR_VF3_LEN                                         RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxVFR_VF4 (RWH) */
#define RBA_REG_VADC_GxVFR_VF4_POS                                         RBA_REG_VADC_UL(4)
#define RBA_REG_VADC_GxVFR_VF4_LEN                                         RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxVFR_VF5 (RWH) */
#define RBA_REG_VADC_GxVFR_VF5_POS                                         RBA_REG_VADC_UL(5)
#define RBA_REG_VADC_GxVFR_VF5_LEN                                         RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxVFR_VF6 (RWH) */
#define RBA_REG_VADC_GxVFR_VF6_POS                                         RBA_REG_VADC_UL(6)
#define RBA_REG_VADC_GxVFR_VF6_LEN                                         RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxVFR_VF7 (RWH) */
#define RBA_REG_VADC_GxVFR_VF7_POS                                         RBA_REG_VADC_UL(7)
#define RBA_REG_VADC_GxVFR_VF7_LEN                                         RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxVFR_VF8 (RWH) */
#define RBA_REG_VADC_GxVFR_VF8_POS                                         RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_GxVFR_VF8_LEN                                         RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxVFR_VF9 (RWH) */
#define RBA_REG_VADC_GxVFR_VF9_POS                                         RBA_REG_VADC_UL(9)
#define RBA_REG_VADC_GxVFR_VF9_LEN                                         RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxVFR_VF10 (RWH) */
#define RBA_REG_VADC_GxVFR_VF10_POS                                        RBA_REG_VADC_UL(10)
#define RBA_REG_VADC_GxVFR_VF10_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxVFR_VF11 (RWH) */
#define RBA_REG_VADC_GxVFR_VF11_POS                                        RBA_REG_VADC_UL(11)
#define RBA_REG_VADC_GxVFR_VF11_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxVFR_VF12 (RWH) */
#define RBA_REG_VADC_GxVFR_VF12_POS                                        RBA_REG_VADC_UL(12)
#define RBA_REG_VADC_GxVFR_VF12_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxVFR_VF13 (RWH) */
#define RBA_REG_VADC_GxVFR_VF13_POS                                        RBA_REG_VADC_UL(13)
#define RBA_REG_VADC_GxVFR_VF13_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxVFR_VF14 (RWH) */
#define RBA_REG_VADC_GxVFR_VF14_POS                                        RBA_REG_VADC_UL(14)
#define RBA_REG_VADC_GxVFR_VF14_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxVFR_VF15 (RWH) */
#define RBA_REG_VADC_GxVFR_VF15_POS                                        RBA_REG_VADC_UL(15)
#define RBA_REG_VADC_GxVFR_VF15_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHCTRy_ICLSEL (RW) */
#define RBA_REG_VADC_GxCHCTRy_ICLSEL_POS                                   RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxCHCTRy_ICLSEL_LEN                                   RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_GxCHCTRy_BNDSELL (RW) */
#define RBA_REG_VADC_GxCHCTRy_BNDSELL_POS                                  RBA_REG_VADC_UL(4)
#define RBA_REG_VADC_GxCHCTRy_BNDSELL_LEN                                  RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_GxCHCTRy_BNDSELU (RW) */
#define RBA_REG_VADC_GxCHCTRy_BNDSELU_POS                                  RBA_REG_VADC_UL(6)
#define RBA_REG_VADC_GxCHCTRy_BNDSELU_LEN                                  RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_GxCHCTRy_CHEVMODE (RW) */
#define RBA_REG_VADC_GxCHCTRy_CHEVMODE_POS                                 RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_GxCHCTRy_CHEVMODE_LEN                                 RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_GxCHCTRy_SYNC (RW) */
#define RBA_REG_VADC_GxCHCTRy_SYNC_POS                                     RBA_REG_VADC_UL(10)
#define RBA_REG_VADC_GxCHCTRy_SYNC_LEN                                     RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHCTRy_REFSEL (RW) */
#define RBA_REG_VADC_GxCHCTRy_REFSEL_POS                                   RBA_REG_VADC_UL(11)
#define RBA_REG_VADC_GxCHCTRy_REFSEL_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHCTRy_BNDSELX (RW) */
#define RBA_REG_VADC_GxCHCTRy_BNDSELX_POS                                  RBA_REG_VADC_UL(12)
#define RBA_REG_VADC_GxCHCTRy_BNDSELX_LEN                                  RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxCHCTRy_RESREG (RW) */
#define RBA_REG_VADC_GxCHCTRy_RESREG_POS                                   RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_GxCHCTRy_RESREG_LEN                                   RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxCHCTRy_RESTBS (RW) */
#define RBA_REG_VADC_GxCHCTRy_RESTBS_POS                                   RBA_REG_VADC_UL(20)
#define RBA_REG_VADC_GxCHCTRy_RESTBS_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHCTRy_RESPOS (RW) */
#define RBA_REG_VADC_GxCHCTRy_RESPOS_POS                                   RBA_REG_VADC_UL(21)
#define RBA_REG_VADC_GxCHCTRy_RESPOS_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxCHCTRy_BWDCH (RW) */
#define RBA_REG_VADC_GxCHCTRy_BWDCH_POS                                    RBA_REG_VADC_UL(28)
#define RBA_REG_VADC_GxCHCTRy_BWDCH_LEN                                    RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_GxCHCTRy_BWDEN (RW) */
#define RBA_REG_VADC_GxCHCTRy_BWDEN_POS                                    RBA_REG_VADC_UL(30)
#define RBA_REG_VADC_GxCHCTRy_BWDEN_LEN                                    RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxRCRy_DRCTR (RW) */
#define RBA_REG_VADC_GxRCRy_DRCTR_POS                                      RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_GxRCRy_DRCTR_LEN                                      RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxRCRy_DMM (RW) */
#define RBA_REG_VADC_GxRCRy_DMM_POS                                        RBA_REG_VADC_UL(20)
#define RBA_REG_VADC_GxRCRy_DMM_LEN                                        RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_GxRCRy_WFR (RW) */
#define RBA_REG_VADC_GxRCRy_WFR_POS                                        RBA_REG_VADC_UL(24)
#define RBA_REG_VADC_GxRCRy_WFR_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxRCRy_FEN (RW) */
#define RBA_REG_VADC_GxRCRy_FEN_POS                                        RBA_REG_VADC_UL(25)
#define RBA_REG_VADC_GxRCRy_FEN_LEN                                        RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_GxRCRy_SRGEN (RW) */
#define RBA_REG_VADC_GxRCRy_SRGEN_POS                                      RBA_REG_VADC_UL(31)
#define RBA_REG_VADC_GxRCRy_SRGEN_LEN                                      RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxRESy_RESULT (RWH) */
#define RBA_REG_VADC_GxRESy_RESULT_POS                                     RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxRESy_RESULT_LEN                                     RBA_REG_VADC_UL(16)

/* RBA_REG_VADC_GxRESy_DRC (RH) */
#define RBA_REG_VADC_GxRESy_DRC_POS                                        RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_GxRESy_DRC_LEN                                        RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxRESy_CHNR (RH) */
#define RBA_REG_VADC_GxRESy_CHNR_POS                                       RBA_REG_VADC_UL(20)
#define RBA_REG_VADC_GxRESy_CHNR_LEN                                       RBA_REG_VADC_UL(5)

/* RBA_REG_VADC_GxRESy_EMUX (RH) */
#define RBA_REG_VADC_GxRESy_EMUX_POS                                       RBA_REG_VADC_UL(25)
#define RBA_REG_VADC_GxRESy_EMUX_LEN                                       RBA_REG_VADC_UL(3)

/* RBA_REG_VADC_GxRESy_CRS (RH) */
#define RBA_REG_VADC_GxRESy_CRS_POS                                        RBA_REG_VADC_UL(28)
#define RBA_REG_VADC_GxRESy_CRS_LEN                                        RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_GxRESy_FCR (RH) */
#define RBA_REG_VADC_GxRESy_FCR_POS                                        RBA_REG_VADC_UL(30)
#define RBA_REG_VADC_GxRESy_FCR_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxRESy_VF (RH) */
#define RBA_REG_VADC_GxRESy_VF_POS                                         RBA_REG_VADC_UL(31)
#define RBA_REG_VADC_GxRESy_VF_LEN                                         RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxRESDy_RESULT (RH) */
#define RBA_REG_VADC_GxRESDy_RESULT_POS                                    RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_GxRESDy_RESULT_LEN                                    RBA_REG_VADC_UL(16)

/* RBA_REG_VADC_GxRESDy_DRC (RH) */
#define RBA_REG_VADC_GxRESDy_DRC_POS                                       RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_GxRESDy_DRC_LEN                                       RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_GxRESDy_CHNR (RH) */
#define RBA_REG_VADC_GxRESDy_CHNR_POS                                      RBA_REG_VADC_UL(20)
#define RBA_REG_VADC_GxRESDy_CHNR_LEN                                      RBA_REG_VADC_UL(5)

/* RBA_REG_VADC_GxRESDy_EMUX (RH) */
#define RBA_REG_VADC_GxRESDy_EMUX_POS                                      RBA_REG_VADC_UL(25)
#define RBA_REG_VADC_GxRESDy_EMUX_LEN                                      RBA_REG_VADC_UL(3)

/* RBA_REG_VADC_GxRESDy_CRS (RH) */
#define RBA_REG_VADC_GxRESDy_CRS_POS                                       RBA_REG_VADC_UL(28)
#define RBA_REG_VADC_GxRESDy_CRS_LEN                                       RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_GxRESDy_FCR (RH) */
#define RBA_REG_VADC_GxRESDy_FCR_POS                                       RBA_REG_VADC_UL(30)
#define RBA_REG_VADC_GxRESDy_FCR_LEN                                       RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_GxRESDy_VF (RH) */
#define RBA_REG_VADC_GxRESDy_VF_POS                                        RBA_REG_VADC_UL(31)
#define RBA_REG_VADC_GxRESDy_VF_LEN                                        RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_SHSx_ID_MOD_REV (R) */
#define RBA_REG_VADC_SHSx_ID_MOD_REV_POS                                   RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_SHSx_ID_MOD_REV_LEN                                   RBA_REG_VADC_UL(8)

/* RBA_REG_VADC_SHSx_ID_MOD_TYPE (R) */
#define RBA_REG_VADC_SHSx_ID_MOD_TYPE_POS                                  RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_SHSx_ID_MOD_TYPE_LEN                                  RBA_REG_VADC_UL(8)

/* RBA_REG_VADC_SHSx_ID_MOD_NUMBER (R) */
#define RBA_REG_VADC_SHSx_ID_MOD_NUMBER_POS                                RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_SHSx_ID_MOD_NUMBER_LEN                                RBA_REG_VADC_UL(16)

/* RBA_REG_VADC_SHSx_SHSCFG_DIVS (RW) */
#define RBA_REG_VADC_SHSx_SHSCFG_DIVS_POS                                  RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_SHSx_SHSCFG_DIVS_LEN                                  RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_SHSx_SHSCFG_SYNSH23 (RW) */
#define RBA_REG_VADC_SHSx_SHSCFG_SYNSH23_POS                               RBA_REG_VADC_UL(5)
#define RBA_REG_VADC_SHSx_SHSCFG_SYNSH23_LEN                               RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_SHSx_SHSCFG_SYNSH01 (RW) */
#define RBA_REG_VADC_SHSx_SHSCFG_SYNSH01_POS                               RBA_REG_VADC_UL(7)
#define RBA_REG_VADC_SHSx_SHSCFG_SYNSH01_LEN                               RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_SHSx_SHSCFG_AREF (RW) */
#define RBA_REG_VADC_SHSx_SHSCFG_AREF_POS                                  RBA_REG_VADC_UL(10)
#define RBA_REG_VADC_SHSx_SHSCFG_AREF_LEN                                  RBA_REG_VADC_UL(2)

/* RBA_REG_VADC_SHSx_SHSCFG_ANOFF (RW) */
#define RBA_REG_VADC_SHSx_SHSCFG_ANOFF_POS                                 RBA_REG_VADC_UL(12)
#define RBA_REG_VADC_SHSx_SHSCFG_ANOFF_LEN                                 RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_SHSx_SHSCFG_ANRDY (RH) */
#define RBA_REG_VADC_SHSx_SHSCFG_ANRDY_POS                                 RBA_REG_VADC_UL(14)
#define RBA_REG_VADC_SHSx_SHSCFG_ANRDY_LEN                                 RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_SHSx_SHSCFG_SCWC (W) */
#define RBA_REG_VADC_SHSx_SHSCFG_SCWC_POS                                  RBA_REG_VADC_UL(15)
#define RBA_REG_VADC_SHSx_SHSCFG_SCWC_LEN                                  RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_SHSx_SHSCFG_SP0 (RH) */
#define RBA_REG_VADC_SHSx_SHSCFG_SP0_POS                                   RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_SHSx_SHSCFG_SP0_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_SHSx_SHSCFG_SP1 (RH) */
#define RBA_REG_VADC_SHSx_SHSCFG_SP1_POS                                   RBA_REG_VADC_UL(17)
#define RBA_REG_VADC_SHSx_SHSCFG_SP1_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_SHSx_SHSCFG_SP2 (RH) */
#define RBA_REG_VADC_SHSx_SHSCFG_SP2_POS                                   RBA_REG_VADC_UL(18)
#define RBA_REG_VADC_SHSx_SHSCFG_SP2_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_SHSx_SHSCFG_SP3 (RH) */
#define RBA_REG_VADC_SHSx_SHSCFG_SP3_POS                                   RBA_REG_VADC_UL(19)
#define RBA_REG_VADC_SHSx_SHSCFG_SP3_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_SHSx_SHSCFG_TC (RW) */
#define RBA_REG_VADC_SHSx_SHSCFG_TC_POS                                    RBA_REG_VADC_UL(24)
#define RBA_REG_VADC_SHSx_SHSCFG_TC_LEN                                    RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_SHSx_SHSCFG_STATE (RH) */
#define RBA_REG_VADC_SHSx_SHSCFG_STATE_POS                                 RBA_REG_VADC_UL(28)
#define RBA_REG_VADC_SHSx_SHSCFG_STATE_LEN                                 RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_SHSx_STEPCFG_KSEL0 (RW) */
#define RBA_REG_VADC_SHSx_STEPCFG_KSEL0_POS                                RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_SHSx_STEPCFG_KSEL0_LEN                                RBA_REG_VADC_UL(3)

/* RBA_REG_VADC_SHSx_STEPCFG_SEN0 (RW) */
#define RBA_REG_VADC_SHSx_STEPCFG_SEN0_POS                                 RBA_REG_VADC_UL(3)
#define RBA_REG_VADC_SHSx_STEPCFG_SEN0_LEN                                 RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_SHSx_STEPCFG_KSEL1 (RW) */
#define RBA_REG_VADC_SHSx_STEPCFG_KSEL1_POS                                RBA_REG_VADC_UL(4)
#define RBA_REG_VADC_SHSx_STEPCFG_KSEL1_LEN                                RBA_REG_VADC_UL(3)

/* RBA_REG_VADC_SHSx_STEPCFG_SEN1 (RW) */
#define RBA_REG_VADC_SHSx_STEPCFG_SEN1_POS                                 RBA_REG_VADC_UL(7)
#define RBA_REG_VADC_SHSx_STEPCFG_SEN1_LEN                                 RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_SHSx_STEPCFG_KSEL2 (RW) */
#define RBA_REG_VADC_SHSx_STEPCFG_KSEL2_POS                                RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_SHSx_STEPCFG_KSEL2_LEN                                RBA_REG_VADC_UL(3)

/* RBA_REG_VADC_SHSx_STEPCFG_SEN2 (RW) */
#define RBA_REG_VADC_SHSx_STEPCFG_SEN2_POS                                 RBA_REG_VADC_UL(11)
#define RBA_REG_VADC_SHSx_STEPCFG_SEN2_LEN                                 RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_SHSx_STEPCFG_KSEL3 (RW) */
#define RBA_REG_VADC_SHSx_STEPCFG_KSEL3_POS                                RBA_REG_VADC_UL(12)
#define RBA_REG_VADC_SHSx_STEPCFG_KSEL3_LEN                                RBA_REG_VADC_UL(3)

/* RBA_REG_VADC_SHSx_STEPCFG_SEN3 (RW) */
#define RBA_REG_VADC_SHSx_STEPCFG_SEN3_POS                                 RBA_REG_VADC_UL(15)
#define RBA_REG_VADC_SHSx_STEPCFG_SEN3_LEN                                 RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_SHSx_STEPCFG_KSEL4 (RW) */
#define RBA_REG_VADC_SHSx_STEPCFG_KSEL4_POS                                RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_SHSx_STEPCFG_KSEL4_LEN                                RBA_REG_VADC_UL(3)

/* RBA_REG_VADC_SHSx_STEPCFG_SEN4 (RW) */
#define RBA_REG_VADC_SHSx_STEPCFG_SEN4_POS                                 RBA_REG_VADC_UL(19)
#define RBA_REG_VADC_SHSx_STEPCFG_SEN4_LEN                                 RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_SHSx_STEPCFG_KSEL5 (RW) */
#define RBA_REG_VADC_SHSx_STEPCFG_KSEL5_POS                                RBA_REG_VADC_UL(20)
#define RBA_REG_VADC_SHSx_STEPCFG_KSEL5_LEN                                RBA_REG_VADC_UL(3)

/* RBA_REG_VADC_SHSx_STEPCFG_SEN5 (RW) */
#define RBA_REG_VADC_SHSx_STEPCFG_SEN5_POS                                 RBA_REG_VADC_UL(23)
#define RBA_REG_VADC_SHSx_STEPCFG_SEN5_LEN                                 RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_SHSx_STEPCFG_KSEL6 (RW) */
#define RBA_REG_VADC_SHSx_STEPCFG_KSEL6_POS                                RBA_REG_VADC_UL(24)
#define RBA_REG_VADC_SHSx_STEPCFG_KSEL6_LEN                                RBA_REG_VADC_UL(3)

/* RBA_REG_VADC_SHSx_STEPCFG_SEN6 (RW) */
#define RBA_REG_VADC_SHSx_STEPCFG_SEN6_POS                                 RBA_REG_VADC_UL(27)
#define RBA_REG_VADC_SHSx_STEPCFG_SEN6_LEN                                 RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_SHSx_STEPCFG_KSEL7 (RW) */
#define RBA_REG_VADC_SHSx_STEPCFG_KSEL7_POS                                RBA_REG_VADC_UL(28)
#define RBA_REG_VADC_SHSx_STEPCFG_KSEL7_LEN                                RBA_REG_VADC_UL(3)

/* RBA_REG_VADC_SHSx_STEPCFG_SEN7 (RW) */
#define RBA_REG_VADC_SHSx_STEPCFG_SEN7_POS                                 RBA_REG_VADC_UL(31)
#define RBA_REG_VADC_SHSx_STEPCFG_SEN7_LEN                                 RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_SHSx_TIMCFGy_AT (RW) */
#define RBA_REG_VADC_SHSx_TIMCFGy_AT_POS                                   RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_SHSx_TIMCFGy_AT_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_SHSx_TIMCFGy_FCRT (RW) */
#define RBA_REG_VADC_SHSx_TIMCFGy_FCRT_POS                                 RBA_REG_VADC_UL(4)
#define RBA_REG_VADC_SHSx_TIMCFGy_FCRT_LEN                                 RBA_REG_VADC_UL(4)

/* RBA_REG_VADC_SHSx_TIMCFGy_SST (RW) */
#define RBA_REG_VADC_SHSx_TIMCFGy_SST_POS                                  RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_SHSx_TIMCFGy_SST_LEN                                  RBA_REG_VADC_UL(6)

/* RBA_REG_VADC_SHSx_TIMCFGy_TGEN (RH) */
#define RBA_REG_VADC_SHSx_TIMCFGy_TGEN_POS                                 RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_SHSx_TIMCFGy_TGEN_LEN                                 RBA_REG_VADC_UL(14)

/* RBA_REG_VADC_SHSx_CALCTR_CALORD (RW) */
#define RBA_REG_VADC_SHSx_CALCTR_CALORD_POS                                RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_SHSx_CALCTR_CALORD_LEN                                RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_SHSx_CALCTR_ARCDIS (RW) */
#define RBA_REG_VADC_SHSx_CALCTR_ARCDIS_POS                                RBA_REG_VADC_UL(2)
#define RBA_REG_VADC_SHSx_CALCTR_ARCDIS_LEN                                RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_SHSx_CALCTR_ARCH (RW) */
#define RBA_REG_VADC_SHSx_CALCTR_ARCH_POS                                  RBA_REG_VADC_UL(3)
#define RBA_REG_VADC_SHSx_CALCTR_ARCH_LEN                                  RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_SHSx_CALCTR_AREFDEF (RW) */
#define RBA_REG_VADC_SHSx_CALCTR_AREFDEF_POS                               RBA_REG_VADC_UL(4)
#define RBA_REG_VADC_SHSx_CALCTR_AREFDEF_LEN                               RBA_REG_VADC_UL(3)

/* RBA_REG_VADC_SHSx_CALCTR_ARM (RW) */
#define RBA_REG_VADC_SHSx_CALCTR_ARM_POS                                   RBA_REG_VADC_UL(7)
#define RBA_REG_VADC_SHSx_CALCTR_ARM_LEN                                   RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_SHSx_CALCTR_CALGNSTC (RW) */
#define RBA_REG_VADC_SHSx_CALCTR_CALGNSTC_POS                              RBA_REG_VADC_UL(8)
#define RBA_REG_VADC_SHSx_CALCTR_CALGNSTC_LEN                              RBA_REG_VADC_UL(6)

/* RBA_REG_VADC_SHSx_CALCTR_SUCALVAL (RW) */
#define RBA_REG_VADC_SHSx_CALCTR_SUCALVAL_POS                              RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_SHSx_CALCTR_SUCALVAL_LEN                              RBA_REG_VADC_UL(7)

/* RBA_REG_VADC_SHSx_CALCTR_CALMAX (RW) */
#define RBA_REG_VADC_SHSx_CALCTR_CALMAX_POS                                RBA_REG_VADC_UL(24)
#define RBA_REG_VADC_SHSx_CALCTR_CALMAX_LEN                                RBA_REG_VADC_UL(6)

/* RBA_REG_VADC_SHSx_CALCTR_SUCAL (W) */
#define RBA_REG_VADC_SHSx_CALCTR_SUCAL_POS                                 RBA_REG_VADC_UL(31)
#define RBA_REG_VADC_SHSx_CALCTR_SUCAL_LEN                                 RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_SHSx_CALGCy_CALGNVALS (RWH) */
#define RBA_REG_VADC_SHSx_CALGCy_CALGNVALS_POS                             RBA_REG_VADC_UL(0)
#define RBA_REG_VADC_SHSx_CALGCy_CALGNVALS_LEN                             RBA_REG_VADC_UL(14)

/* RBA_REG_VADC_SHSx_CALGCy_GNSWC (W) */
#define RBA_REG_VADC_SHSx_CALGCy_GNSWC_POS                                 RBA_REG_VADC_UL(15)
#define RBA_REG_VADC_SHSx_CALGCy_GNSWC_LEN                                 RBA_REG_VADC_UL(1)

/* RBA_REG_VADC_SHSx_CALGCy_CALGNVALA (RWH) */
#define RBA_REG_VADC_SHSx_CALGCy_CALGNVALA_POS                             RBA_REG_VADC_UL(16)
#define RBA_REG_VADC_SHSx_CALGCy_CALGNVALA_LEN                             RBA_REG_VADC_UL(14)

/* RBA_REG_VADC_SHSx_CALGCy_GNAWC (W) */
#define RBA_REG_VADC_SHSx_CALGCy_GNAWC_POS                                 RBA_REG_VADC_UL(31)
#define RBA_REG_VADC_SHSx_CALGCy_GNAWC_LEN                                 RBA_REG_VADC_UL(1)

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
