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

#ifndef RBA_PMCDIG_ST_DEV3PLUS_C1_H
#define RBA_PMCDIG_ST_DEV3PLUS_C1_H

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
    volatile uint32 EPR_LV0;                                         //[0xF7FA0400] : Event Pending Register
    volatile uint32 REE_LV0;                                         //[0xF7FA0404] : Reset Event Enable Register
    volatile uint32 RES_LV0;                                         //[0xF7FA0408] : Reset Event Select Register
    volatile uint32 IE_LV0;                                          //[0xF7FA040C] : Interrupt Enable
    volatile uint32 FEE_LV0;                                         //[0xF7FA0410] : FCCU Event Enable Register
    volatile uint32 RESERVED0[3];                                    //[0xF7FA0414...0xF7FA041F] : reserved space
    volatile uint32 EPR_LV1;                                         //[0xF7FA0420] : Event Pending Register
    volatile uint32 REE_LV1;                                         //[0xF7FA0424] : Reset Event Enable Register
    volatile uint32 RES_LV1;                                         //[0xF7FA0428] : Reset Event Select Register
    volatile uint32 IE_LV1;                                          //[0xF7FA042C] : Interrupt Enable
    volatile uint32 FEE_LV1;                                         //[0xF7FA0430] : FCCU Event Enable Register
    volatile uint32 RESERVED1[3];                                    //[0xF7FA0434...0xF7FA043F] : reserved space
    volatile uint32 EPR_HV0;                                         //[0xF7FA0440] : Event Pending Register
    volatile uint32 REE_HV0;                                         //[0xF7FA0444] : Reset Event Enable Register
    volatile uint32 RES_HV0;                                         //[0xF7FA0448] : Reset Event Select Register
    volatile uint32 IE_HV0;                                          //[0xF7FA044C] : Interrupt Enable
    volatile uint32 FEE_HV0;                                         //[0xF7FA0450] : FCCU Event Enable Register
    volatile uint32 RESERVED2[3];                                    //[0xF7FA0454...0xF7FA045F] : reserved space
    volatile uint32 EPR_HV1;                                         //[0xF7FA0460] : Event Pending Register
    volatile uint32 REE_HV1;                                         //[0xF7FA0464] : Reset Event Enable Register
    volatile uint32 RES_HV1;                                         //[0xF7FA0468] : Reset Event Select Register
    volatile uint32 IE_HV1;                                          //[0xF7FA046C] : Interrupt Enable Register
    volatile uint32 FEE_HV1;                                         //[0xF7FA0470] : FCCU Event Enable Register
    volatile uint32 RESERVED3[3];                                    //[0xF7FA0474...0xF7FA047F] : reserved space
    volatile uint32 GR_S;                                            //[0xF7FA0480] : Supply Gauge Status Register
    volatile uint32 GR_P;                                            //[0xF7FA0484] : Pending Gauge Status Register
    volatile uint32 IE_G;                                            //[0xF7FA0488] : Interrupt Enable Pending Register
    volatile uint32 RESERVED4[30];                                   //[0xF7FA048C...0xF7FA0503] : reserved space
    volatile uint32 VSIO;                                            //[0xF7FA0504] : Voltage selection of IO
    volatile uint32 RESERVED4a[78];                                  //[0xF7FA0508...0xF7FA063F] : reserved space
    volatile uint32 PNREG_S;                                         //[0xF7FA0640] : PMOS/NMOS Regulator Status Register
    volatile uint32 HPREG_SMPS_SEL_S;                                //[0xF7FA0644] : HPREG SMPS SELECT STATUS
    volatile uint32 MISC_CTRL_REG;                                   //[0xF7FA0648] : Miscellaneous CTRL REG
    volatile uint32 RESERVED5[45];                                   //[0xF7FA064C...0xF7FA06FF] : reserved space
    volatile uint32 EPR_TD;                                          //[0xF7FA0700] : Event Pending Register
    volatile uint32 REE_TD;                                          //[0xF7FA0704] : Reset Event Enable Register
    volatile uint32 RES_TD;                                          //[0xF7FA0708] : Reset Event Select Register
    volatile uint32 CTL_TD;                                          //[0xF7FA070C] : Temperature Sensor Configuration Register
    volatile uint32 RESERVED6[2];                                    //[0xF7FA0710...0xF7FA0717] : reserved space
    volatile uint32 FEE_TD;                                          //[0xF7FA0718] : Temperature Sensor FCCU Event Enable Register
    volatile uint32 RESERVED7[2];                                    //[0xF7FA071C...0xF7FA0723] : reserved space
    volatile uint32 ESR;                                             //[0xF7FA0724] : ESR Register
    volatile uint32 RESERVED8[42];                                   //[0xF7FA0728...0xF7FA07CF] : reserved space
    volatile uint32 BIST_FLAGS_PHASE2;                               //[0xF7FA07D0] : User BIST Flags Phase2 Register
    volatile uint32 BIST_CTRL;                                       //[0xF7FA07D4] : User BIST Control Register
    volatile uint32 BIST_TIME10;                                     //[0xF7FA07D8] : User BIST Time1 and Time0 Register
    volatile uint32 BIST_TIME32;                                     //[0xF7FA07DC] : User BIST Time3 and Time2 Register
    volatile uint32 BIST_TIME65;                                     //[0xF7FA07E0] : User BIST Time6 and Time5 Register
    volatile uint32 BIST_DEBUG;                                      //[0xF7FA07E4] : User BIST VD Under Test Monitor Register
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

/* RBA_REG_PMCDIG_EPR_LV0_MVD1_B (W1C) */
#define RBA_REG_PMCDIG_EPR_LV0_MVD1_B_POS                                  RBA_REG_PMCDIG_UL(8)
#define RBA_REG_PMCDIG_EPR_LV0_MVD1_B_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_EPR_LV0_LVD3_C (W1C) */
#define RBA_REG_PMCDIG_EPR_LV0_LVD3_C_POS                                  RBA_REG_PMCDIG_UL(24)
#define RBA_REG_PMCDIG_EPR_LV0_LVD3_C_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_EPR_LV0_LVD3_FL (W1C) */
#define RBA_REG_PMCDIG_EPR_LV0_LVD3_FL_POS                                 RBA_REG_PMCDIG_UL(26)
#define RBA_REG_PMCDIG_EPR_LV0_LVD3_FL_LEN                                 RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_EPR_LV0_LVD3_SB (W1C) */
#define RBA_REG_PMCDIG_EPR_LV0_LVD3_SB_POS                                 RBA_REG_PMCDIG_UL(28)
#define RBA_REG_PMCDIG_EPR_LV0_LVD3_SB_LEN                                 RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_REE_LV0_REE3_C (RW) */
#define RBA_REG_PMCDIG_REE_LV0_REE3_C_POS                                  RBA_REG_PMCDIG_UL(24)
#define RBA_REG_PMCDIG_REE_LV0_REE3_C_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_REE_LV0_REE3_FL (RW) */
#define RBA_REG_PMCDIG_REE_LV0_REE3_FL_POS                                 RBA_REG_PMCDIG_UL(26)
#define RBA_REG_PMCDIG_REE_LV0_REE3_FL_LEN                                 RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_REE_LV0_REE3_SB (RW) */
#define RBA_REG_PMCDIG_REE_LV0_REE3_SB_POS                                 RBA_REG_PMCDIG_UL(28)
#define RBA_REG_PMCDIG_REE_LV0_REE3_SB_LEN                                 RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_RES_LV0_RES3_C (RW) */
#define RBA_REG_PMCDIG_RES_LV0_RES3_C_POS                                  RBA_REG_PMCDIG_UL(24)
#define RBA_REG_PMCDIG_RES_LV0_RES3_C_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_RES_LV0_RES3_FL (RW) */
#define RBA_REG_PMCDIG_RES_LV0_RES3_FL_POS                                 RBA_REG_PMCDIG_UL(26)
#define RBA_REG_PMCDIG_RES_LV0_RES3_FL_LEN                                 RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_RES_LV0_RES3_SB (RW) */
#define RBA_REG_PMCDIG_RES_LV0_RES3_SB_POS                                 RBA_REG_PMCDIG_UL(28)
#define RBA_REG_PMCDIG_RES_LV0_RES3_SB_LEN                                 RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_LV0_VD3IE_C (RW) */
#define RBA_REG_PMCDIG_IE_LV0_VD3IE_C_POS                                  RBA_REG_PMCDIG_UL(24)
#define RBA_REG_PMCDIG_IE_LV0_VD3IE_C_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_LV0_VD3IE_FL (RW) */
#define RBA_REG_PMCDIG_IE_LV0_VD3IE_FL_POS                                 RBA_REG_PMCDIG_UL(26)
#define RBA_REG_PMCDIG_IE_LV0_VD3IE_FL_LEN                                 RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_LV0_VD3IE_SB (RW) */
#define RBA_REG_PMCDIG_IE_LV0_VD3IE_SB_POS                                 RBA_REG_PMCDIG_UL(28)
#define RBA_REG_PMCDIG_IE_LV0_VD3IE_SB_LEN                                 RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_FEE_LV0_FEE3_C (RW) */
#define RBA_REG_PMCDIG_FEE_LV0_FEE3_C_POS                                  RBA_REG_PMCDIG_UL(24)
#define RBA_REG_PMCDIG_FEE_LV0_FEE3_C_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_FEE_LV0_FEE3_FL (RW) */
#define RBA_REG_PMCDIG_FEE_LV0_FEE3_FL_POS                                 RBA_REG_PMCDIG_UL(26)
#define RBA_REG_PMCDIG_FEE_LV0_FEE3_FL_LEN                                 RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_FEE_LV0_FEE3_SB (RW) */
#define RBA_REG_PMCDIG_FEE_LV0_FEE3_SB_POS                                 RBA_REG_PMCDIG_UL(28)
#define RBA_REG_PMCDIG_FEE_LV0_FEE3_SB_LEN                                 RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_EPR_LV1_HVD6_C (RW) */
#define RBA_REG_PMCDIG_EPR_LV1_HVD6_C_POS                                  RBA_REG_PMCDIG_UL(16)
#define RBA_REG_PMCDIG_EPR_LV1_HVD6_C_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_REE_LV1_REE6_C (RW) */
#define RBA_REG_PMCDIG_REE_LV1_REE6_C_POS                                  RBA_REG_PMCDIG_UL(16)
#define RBA_REG_PMCDIG_REE_LV1_REE6_C_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_RES_LV1_RES6_C (RW) */
#define RBA_REG_PMCDIG_RES_LV1_RES6_C_POS                                  RBA_REG_PMCDIG_UL(16)
#define RBA_REG_PMCDIG_RES_LV1_RES6_C_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_LV1_HVD6IE_C (RW) */
#define RBA_REG_PMCDIG_IE_LV1_HVD6IE_C_POS                                 RBA_REG_PMCDIG_UL(16)
#define RBA_REG_PMCDIG_IE_LV1_HVD6IE_C_LEN                                 RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_FEE_LV1_FEE6_C (RW) */
#define RBA_REG_PMCDIG_FEE_LV1_FEE6_C_POS                                  RBA_REG_PMCDIG_UL(16)
#define RBA_REG_PMCDIG_FEE_LV1_FEE6_C_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_EPR_HV0_LVD11_C (W1C) */
#define RBA_REG_PMCDIG_EPR_HV0_LVD11_C_POS                                 RBA_REG_PMCDIG_UL(24)
#define RBA_REG_PMCDIG_EPR_HV0_LVD11_C_LEN                                 RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_EPR_HV0_LVD11_FL (W1C) */
#define RBA_REG_PMCDIG_EPR_HV0_LVD11_FL_POS                                RBA_REG_PMCDIG_UL(25)
#define RBA_REG_PMCDIG_EPR_HV0_LVD11_FL_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_EPR_HV0_LVD11_IJ (W1C) */
#define RBA_REG_PMCDIG_EPR_HV0_LVD11_IJ_POS                                RBA_REG_PMCDIG_UL(27)
#define RBA_REG_PMCDIG_EPR_HV0_LVD11_IJ_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_EPR_HV0_LVD11_IF (W1C) */
#define RBA_REG_PMCDIG_EPR_HV0_LVD11_IF_POS                                RBA_REG_PMCDIG_UL(28)
#define RBA_REG_PMCDIG_EPR_HV0_LVD11_IF_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_EPR_HV0_LVD11_AS (W1C) */
#define RBA_REG_PMCDIG_EPR_HV0_LVD11_AS_POS                                RBA_REG_PMCDIG_UL(29)
#define RBA_REG_PMCDIG_EPR_HV0_LVD11_AS_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_EPR_HV0_LVD11_AD (W1C) */
#define RBA_REG_PMCDIG_EPR_HV0_LVD11_AD_POS                                RBA_REG_PMCDIG_UL(30)
#define RBA_REG_PMCDIG_EPR_HV0_LVD11_AD_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_REE_HV0_REE11_C (W1C) */
#define RBA_REG_PMCDIG_REE_HV0_REE11_C_POS                                 RBA_REG_PMCDIG_UL(24)
#define RBA_REG_PMCDIG_REE_HV0_REE11_C_LEN                                 RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_REE_HV0_REE11_FL (W1C) */
#define RBA_REG_PMCDIG_REE_HV0_REE11_FL_POS                                RBA_REG_PMCDIG_UL(25)
#define RBA_REG_PMCDIG_REE_HV0_REE11_FL_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_REE_HV0_REE11_IJ (W1C) */
#define RBA_REG_PMCDIG_REE_HV0_REE11_IJ_POS                                RBA_REG_PMCDIG_UL(27)
#define RBA_REG_PMCDIG_REE_HV0_REE11_IJ_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_REE_HV0_REE11_IF (W1C) */
#define RBA_REG_PMCDIG_REE_HV0_REE11_IF_POS                                RBA_REG_PMCDIG_UL(28)
#define RBA_REG_PMCDIG_REE_HV0_REE11_IF_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_REE_HV0_REE11_AS (W1C) */
#define RBA_REG_PMCDIG_REE_HV0_REE11_AS_POS                                RBA_REG_PMCDIG_UL(29)
#define RBA_REG_PMCDIG_REE_HV0_REE11_AS_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_REE_HV0_REE11_AD (W1C) */
#define RBA_REG_PMCDIG_REE_HV0_REE11_AD_POS                                RBA_REG_PMCDIG_UL(30)
#define RBA_REG_PMCDIG_REE_HV0_REE11_AD_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_RES_HV0_RES11_C (W1C) */
#define RBA_REG_PMCDIG_RES_HV0_RES11_C_POS                                 RBA_REG_PMCDIG_UL(24)
#define RBA_REG_PMCDIG_RES_HV0_RES11_C_LEN                                 RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_RES_HV0_RES11_FL (W1C) */
#define RBA_REG_PMCDIG_RES_HV0_RES11_FL_POS                                RBA_REG_PMCDIG_UL(25)
#define RBA_REG_PMCDIG_RES_HV0_RES11_FL_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_RES_HV0_RES11_IJ (W1C) */
#define RBA_REG_PMCDIG_RES_HV0_RES11_IJ_POS                                RBA_REG_PMCDIG_UL(27)
#define RBA_REG_PMCDIG_RES_HV0_RES11_IJ_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_RES_HV0_RES11_IF (W1C) */
#define RBA_REG_PMCDIG_RES_HV0_RES11_IF_POS                                RBA_REG_PMCDIG_UL(28)
#define RBA_REG_PMCDIG_RES_HV0_RES11_IF_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_RES_HV0_RES11_AS (W1C) */
#define RBA_REG_PMCDIG_RES_HV0_RES11_AS_POS                                RBA_REG_PMCDIG_UL(29)
#define RBA_REG_PMCDIG_RES_HV0_RES11_AS_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_RES_HV0_RES11_AD (W1C) */
#define RBA_REG_PMCDIG_RES_HV0_RES11_AD_POS                                RBA_REG_PMCDIG_UL(30)
#define RBA_REG_PMCDIG_RES_HV0_RES11_AD_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_HV0_LVD11IE_C (W1C) */
#define RBA_REG_PMCDIG_IE_HV0_LVD11IE_C_POS                                RBA_REG_PMCDIG_UL(24)
#define RBA_REG_PMCDIG_IE_HV0_LVD11IE_C_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_HV0_LVD11IE_FL (W1C) */
#define RBA_REG_PMCDIG_IE_HV0_LVD11IE_FL_POS                               RBA_REG_PMCDIG_UL(25)
#define RBA_REG_PMCDIG_IE_HV0_LVD11IE_FL_LEN                               RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_HV0_LVD11IE_IJ (W1C) */
#define RBA_REG_PMCDIG_IE_HV0_LVD11IE_IJ_POS                               RBA_REG_PMCDIG_UL(27)
#define RBA_REG_PMCDIG_IE_HV0_LVD11IE_IJ_LEN                               RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_HV0_LVD11IE_IF (W1C) */
#define RBA_REG_PMCDIG_IE_HV0_LVD11IE_IF_POS                               RBA_REG_PMCDIG_UL(28)
#define RBA_REG_PMCDIG_IE_HV0_LVD11IE_IF_LEN                               RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_HV0_LVD11IE_AS (W1C) */
#define RBA_REG_PMCDIG_IE_HV0_LVD11IE_AS_POS                               RBA_REG_PMCDIG_UL(29)
#define RBA_REG_PMCDIG_IE_HV0_LVD11IE_AS_LEN                               RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_HV0_LVD11IE_AD (W1C) */
#define RBA_REG_PMCDIG_IE_HV0_LVD11IE_AD_POS                               RBA_REG_PMCDIG_UL(30)
#define RBA_REG_PMCDIG_IE_HV0_LVD11IE_AD_LEN                               RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_FEE_HV0_FEE11_C (W1C) */
#define RBA_REG_PMCDIG_FEE_HV0_FEE11_C_POS                                 RBA_REG_PMCDIG_UL(24)
#define RBA_REG_PMCDIG_FEE_HV0_FEE11_C_LEN                                 RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_FEE_HV0_FEE11_FL (W1C) */
#define RBA_REG_PMCDIG_FEE_HV0_FEE11_FL_POS                                RBA_REG_PMCDIG_UL(25)
#define RBA_REG_PMCDIG_FEE_HV0_FEE11_FL_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_FEE_HV0_FEE11_IJ (W1C) */
#define RBA_REG_PMCDIG_FEE_HV0_FEE11_IJ_POS                                RBA_REG_PMCDIG_UL(27)
#define RBA_REG_PMCDIG_FEE_HV0_FEE11_IJ_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_FEE_HV0_FEE11_IF (W1C) */
#define RBA_REG_PMCDIG_FEE_HV0_FEE11_IF_POS                                RBA_REG_PMCDIG_UL(28)
#define RBA_REG_PMCDIG_FEE_HV0_FEE11_IF_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_FEE_HV0_FEE11_AS (W1C) */
#define RBA_REG_PMCDIG_FEE_HV0_FEE11_AS_POS                                RBA_REG_PMCDIG_UL(29)
#define RBA_REG_PMCDIG_FEE_HV0_FEE11_AS_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_FEE_HV0_FEE11_AD (W1C) */
#define RBA_REG_PMCDIG_FEE_HV0_FEE11_AD_POS                                RBA_REG_PMCDIG_UL(30)
#define RBA_REG_PMCDIG_FEE_HV0_FEE11_AD_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_EPR_HV1_HVD13_C (W1C) */
#define RBA_REG_PMCDIG_EPR_HV1_HVD13_C_POS                                 RBA_REG_PMCDIG_UL(8)
#define RBA_REG_PMCDIG_EPR_HV1_HVD13_C_LEN                                 RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_EPR_HV1_HVD13_IJ (W1C) */
#define RBA_REG_PMCDIG_EPR_HV1_HVD13_IJ_POS                                RBA_REG_PMCDIG_UL(9)
#define RBA_REG_PMCDIG_EPR_HV1_HVD13_IJ_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_EPR_HV1_HVD13_IF (W1C) */
#define RBA_REG_PMCDIG_EPR_HV1_HVD13_IF_POS                                RBA_REG_PMCDIG_UL(10)
#define RBA_REG_PMCDIG_EPR_HV1_HVD13_IF_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_EPR_HV1_LVD14_IM (W1C) */
#define RBA_REG_PMCDIG_EPR_HV1_LVD14_IM_POS                                RBA_REG_PMCDIG_UL(17)
#define RBA_REG_PMCDIG_EPR_HV1_LVD14_IM_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_EPR_HV1_LVD14_IJ (W1C) */
#define RBA_REG_PMCDIG_EPR_HV1_LVD14_IJ_POS                                RBA_REG_PMCDIG_UL(18)
#define RBA_REG_PMCDIG_EPR_HV1_LVD14_IJ_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_EPR_HV1_LVD14_IF (W1C) */
#define RBA_REG_PMCDIG_EPR_HV1_LVD14_IF_POS                                RBA_REG_PMCDIG_UL(19)
#define RBA_REG_PMCDIG_EPR_HV1_LVD14_IF_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_EPR_HV1_LVD14_AS (W1C) */
#define RBA_REG_PMCDIG_EPR_HV1_LVD14_AS_POS                                RBA_REG_PMCDIG_UL(21)
#define RBA_REG_PMCDIG_EPR_HV1_LVD14_AS_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_EPR_HV1_LVD14_AD (W1C) */
#define RBA_REG_PMCDIG_EPR_HV1_LVD14_AD_POS                                RBA_REG_PMCDIG_UL(22)
#define RBA_REG_PMCDIG_EPR_HV1_LVD14_AD_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_REE_HV1_REE13_C (W1C) */
#define RBA_REG_PMCDIG_REE_HV1_REE13_C_POS                                 RBA_REG_PMCDIG_UL(8)
#define RBA_REG_PMCDIG_REE_HV1_REE13_C_LEN                                 RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_REE_HV1_REE13_IJ (W1C) */
#define RBA_REG_PMCDIG_REE_HV1_REE13_IJ_POS                                RBA_REG_PMCDIG_UL(9)
#define RBA_REG_PMCDIG_REE_HV1_REE13_IJ_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_REE_HV1_REE13_IF (W1C) */
#define RBA_REG_PMCDIG_REE_HV1_REE13_IF_POS                                RBA_REG_PMCDIG_UL(10)
#define RBA_REG_PMCDIG_REE_HV1_REE13_IF_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_REE_HV1_REE14_IM (W1C) */
#define RBA_REG_PMCDIG_REE_HV1_REE14_IM_POS                                RBA_REG_PMCDIG_UL(17)
#define RBA_REG_PMCDIG_REE_HV1_REE14_IM_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_REE_HV1_REE14_IJ (W1C) */
#define RBA_REG_PMCDIG_REE_HV1_REE14_IJ_POS                                RBA_REG_PMCDIG_UL(18)
#define RBA_REG_PMCDIG_REE_HV1_REE14_IJ_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_REE_HV1_REE14_IF (W1C) */
#define RBA_REG_PMCDIG_REE_HV1_REE14_IF_POS                                RBA_REG_PMCDIG_UL(19)
#define RBA_REG_PMCDIG_REE_HV1_REE14_IF_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_REE_HV1_REE14_AS (W1C) */
#define RBA_REG_PMCDIG_REE_HV1_REE14_AS_POS                                RBA_REG_PMCDIG_UL(21)
#define RBA_REG_PMCDIG_REE_HV1_REE14_AS_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_REE_HV1_REE14_AD (W1C) */
#define RBA_REG_PMCDIG_REE_HV1_REE14_AD_POS                                RBA_REG_PMCDIG_UL(22)
#define RBA_REG_PMCDIG_REE_HV1_REE14_AD_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_RES_HV1_RES13_C (W1C) */
#define RBA_REG_PMCDIG_RES_HV1_RES13_C_POS                                 RBA_REG_PMCDIG_UL(8)
#define RBA_REG_PMCDIG_RES_HV1_RES13_C_LEN                                 RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_RES_HV1_RES13_IJ (W1C) */
#define RBA_REG_PMCDIG_RES_HV1_RES13_IJ_POS                                RBA_REG_PMCDIG_UL(9)
#define RBA_REG_PMCDIG_RES_HV1_RES13_IJ_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_RES_HV1_RES13_IF (W1C) */
#define RBA_REG_PMCDIG_RES_HV1_RES13_IF_POS                                RBA_REG_PMCDIG_UL(10)
#define RBA_REG_PMCDIG_RES_HV1_RES13_IF_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_RES_HV1_RES14_IM (W1C) */
#define RBA_REG_PMCDIG_RES_HV1_RES14_IM_POS                                RBA_REG_PMCDIG_UL(17)
#define RBA_REG_PMCDIG_RES_HV1_RES14_IM_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_RES_HV1_RES14_IJ (W1C) */
#define RBA_REG_PMCDIG_RES_HV1_RES14_IJ_POS                                RBA_REG_PMCDIG_UL(18)
#define RBA_REG_PMCDIG_RES_HV1_RES14_IJ_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_RES_HV1_RES14_IF (W1C) */
#define RBA_REG_PMCDIG_RES_HV1_RES14_IF_POS                                RBA_REG_PMCDIG_UL(19)
#define RBA_REG_PMCDIG_RES_HV1_RES14_IF_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_RES_HV1_RES14_AS (W1C) */
#define RBA_REG_PMCDIG_RES_HV1_RES14_AS_POS                                RBA_REG_PMCDIG_UL(21)
#define RBA_REG_PMCDIG_RES_HV1_RES14_AS_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_RES_HV1_RES14_AD (W1C) */
#define RBA_REG_PMCDIG_RES_HV1_RES14_AD_POS                                RBA_REG_PMCDIG_UL(22)
#define RBA_REG_PMCDIG_RES_HV1_RES14_AD_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_HV1_HVDIE13_C (W1C) */
#define RBA_REG_PMCDIG_IE_HV1_HVDIE13_C_POS                                RBA_REG_PMCDIG_UL(8)
#define RBA_REG_PMCDIG_IE_HV1_HVDIE13_C_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_HV1_HVDIE13_IJ (W1C) */
#define RBA_REG_PMCDIG_IE_HV1_HVDIE13_IJ_POS                               RBA_REG_PMCDIG_UL(9)
#define RBA_REG_PMCDIG_IE_HV1_HVDIE13_IJ_LEN                               RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_HV1_HVDIE13_IF (W1C) */
#define RBA_REG_PMCDIG_IE_HV1_HVDIE13_IF_POS                               RBA_REG_PMCDIG_UL(10)
#define RBA_REG_PMCDIG_IE_HV1_HVDIE13_IF_LEN                               RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_HV1_LVDIE14_IM (W1C) */
#define RBA_REG_PMCDIG_IE_HV1_LVDIE14_IM_POS                               RBA_REG_PMCDIG_UL(17)
#define RBA_REG_PMCDIG_IE_HV1_LVDIE14_IM_LEN                               RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_HV1_LVDIE14_IJ (W1C) */
#define RBA_REG_PMCDIG_IE_HV1_LVDIE14_IJ_POS                               RBA_REG_PMCDIG_UL(18)
#define RBA_REG_PMCDIG_IE_HV1_LVDIE14_IJ_LEN                               RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_HV1_LVDIE14_IF (W1C) */
#define RBA_REG_PMCDIG_IE_HV1_LVDIE14_IF_POS                               RBA_REG_PMCDIG_UL(19)
#define RBA_REG_PMCDIG_IE_HV1_LVDIE14_IF_LEN                               RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_HV1_LVDIE14_AS (W1C) */
#define RBA_REG_PMCDIG_IE_HV1_LVDIE14_AS_POS                               RBA_REG_PMCDIG_UL(21)
#define RBA_REG_PMCDIG_IE_HV1_LVDIE14_AS_LEN                               RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_HV1_LVDIE14_AD (W1C) */
#define RBA_REG_PMCDIG_IE_HV1_LVDIE14_AD_POS                               RBA_REG_PMCDIG_UL(22)
#define RBA_REG_PMCDIG_IE_HV1_LVDIE14_AD_LEN                               RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_FEE_HV1_FEE13_C (W1C) */
#define RBA_REG_PMCDIG_FEE_HV1_FEE13_C_POS                                RBA_REG_PMCDIG_UL(8)
#define RBA_REG_PMCDIG_FEE_HV1_FEE13_C_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_FEE_HV1_FEE13_IJ (W1C) */
#define RBA_REG_PMCDIG_FEE_HV1_FEE13_IJ_POS                               RBA_REG_PMCDIG_UL(9)
#define RBA_REG_PMCDIG_FEE_HV1_FEE13_IJ_LEN  							  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_FEE_HV1_FEE13_IF (W1C) */
#define RBA_REG_PMCDIG_FEE_HV1_FEE13_IF_POS                                RBA_REG_PMCDIG_UL(10)
#define RBA_REG_PMCDIG_FEE_HV1_FEE13_IF_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_FEE_HV1_FEE14_IM (W1C) */
#define RBA_REG_PMCDIG_FEE_HV1_FEE14_IM_POS                                RBA_REG_PMCDIG_UL(17)
#define RBA_REG_PMCDIG_FEE_HV1_FEE14_IM_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_FEE_HV1_FEE14_IJ (W1C) */
#define RBA_REG_PMCDIG_FEE_HV1_FEE14_IJ_POS                                RBA_REG_PMCDIG_UL(18)
#define RBA_REG_PMCDIG_FEE_HV1_FEE14_IJ_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_FEE_HV1_FEE14_IF (W1C) */
#define RBA_REG_PMCDIG_FEE_HV1_FEE14_IF_POS                                RBA_REG_PMCDIG_UL(19)
#define RBA_REG_PMCDIG_FEE_HV1_FEE14_IF_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_FEE_HV1_FEE14_AS (W1C) */
#define RBA_REG_PMCDIG_FEE_HV1_FEE14_AS_POS                                RBA_REG_PMCDIG_UL(21)
#define RBA_REG_PMCDIG_FEE_HV1_FEE14_AS_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_FEE_HV1_FEE14_AD (W1C) */
#define RBA_REG_PMCDIG_FEE_HV1_FEE14_AD_POS                                RBA_REG_PMCDIG_UL(22)
#define RBA_REG_PMCDIG_FEE_HV1_FEE14_AD_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_S_VD3_C (RO) */
#define RBA_REG_PMCDIG_GR_S_VD3_C_POS                                      RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_GR_S_VD3_C_LEN                                      RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_S_VD3_FL (RO) */
#define RBA_REG_PMCDIG_GR_S_VD3_FL_POS                                     RBA_REG_PMCDIG_UL(1)
#define RBA_REG_PMCDIG_GR_S_VD3_FL_LEN                                     RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_S_VD3_SB (RO) */
#define RBA_REG_PMCDIG_GR_S_VD3_SB_POS                                     RBA_REG_PMCDIG_UL(2)
#define RBA_REG_PMCDIG_GR_S_VD3_SB_LEN                                     RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_S_VD6_C (RO) */
#define RBA_REG_PMCDIG_GR_S_VD6_C_POS                                      RBA_REG_PMCDIG_UL(4)
#define RBA_REG_PMCDIG_GR_S_VD6_C_LEN                                      RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_S_VD11_C (RO) */
#define RBA_REG_PMCDIG_GR_S_VD11_C_POS                                     RBA_REG_PMCDIG_UL(6)
#define RBA_REG_PMCDIG_GR_S_VD11_C_LEN                                     RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_S_VD11_FL (RO) */
#define RBA_REG_PMCDIG_GR_S_VD11_FL_POS                                    RBA_REG_PMCDIG_UL(7)
#define RBA_REG_PMCDIG_GR_S_VD11_FL_LEN                                    RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_S_VD11_IJ (RO) */
#define RBA_REG_PMCDIG_GR_S_VD11_IJ_POS                                    RBA_REG_PMCDIG_UL(8)
#define RBA_REG_PMCDIG_GR_S_VD11_IJ_LEN                                    RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_S_VD11_AS (RO) */
#define RBA_REG_PMCDIG_GR_S_VD11_AS_POS                                    RBA_REG_PMCDIG_UL(10)
#define RBA_REG_PMCDIG_GR_S_VD11_AS_LEN                                    RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_S_VD11_AD (RO) */
#define RBA_REG_PMCDIG_GR_S_VD11_AD_POS                                    RBA_REG_PMCDIG_UL(11)
#define RBA_REG_PMCDIG_GR_S_VD11_AD_LEN                                    RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_S_VD13_C (RO) */
#define RBA_REG_PMCDIG_GR_S_VD13_C_POS                                     RBA_REG_PMCDIG_UL(16)
#define RBA_REG_PMCDIG_GR_S_VD13_C_LEN                                     RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_S_VD13_IJ (RO) */
#define RBA_REG_PMCDIG_GR_S_VD13_IJ_POS                                    RBA_REG_PMCDIG_UL(17)
#define RBA_REG_PMCDIG_GR_S_VD13_IJ_LEN                                    RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_S_VD13_IF (RO) */
#define RBA_REG_PMCDIG_GR_S_VD13_IF_POS                                    RBA_REG_PMCDIG_UL(18)
#define RBA_REG_PMCDIG_GR_S_VD13_IF_LEN                                    RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_S_VD14_IM (RO) */
#define RBA_REG_PMCDIG_GR_S_VD14_IM_POS                                    RBA_REG_PMCDIG_UL(20)
#define RBA_REG_PMCDIG_GR_S_VD14_IM_LEN                                    RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_S_VD14_IJ (RO) */
#define RBA_REG_PMCDIG_GR_S_VD14_IJ_POS                                    RBA_REG_PMCDIG_UL(21)
#define RBA_REG_PMCDIG_GR_S_VD14_IJ_LEN                                    RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_S_VD14_IF (RO) */
#define RBA_REG_PMCDIG_GR_S_VD14_IF_POS                                    RBA_REG_PMCDIG_UL(22)
#define RBA_REG_PMCDIG_GR_S_VD14_IF_LEN                                    RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_S_VD14_AS (RO) */
#define RBA_REG_PMCDIG_GR_S_VD14_AS_POS                                    RBA_REG_PMCDIG_UL(23)
#define RBA_REG_PMCDIG_GR_S_VD14_AS_LEN                                    RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_S_VD14_AD (RO) */
#define RBA_REG_PMCDIG_GR_S_VD14_AD_POS                                    RBA_REG_PMCDIG_UL(24)
#define RBA_REG_PMCDIG_GR_S_VD14_AD_LEN                                    RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_S_TEMP_0 (RO) */
#define RBA_REG_PMCDIG_GR_S_TEMP_0_POS                                     RBA_REG_PMCDIG_UL(28)
#define RBA_REG_PMCDIG_GR_S_TEMP_0_LEN                                     RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_S_TEMP_1 (RO) */
#define RBA_REG_PMCDIG_GR_S_TEMP_1_POS                                     RBA_REG_PMCDIG_UL(29)
#define RBA_REG_PMCDIG_GR_S_TEMP_1_LEN                                     RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_S_TEMP_2 (RO) */
#define RBA_REG_PMCDIG_GR_S_TEMP_2_POS                                     RBA_REG_PMCDIG_UL(30)
#define RBA_REG_PMCDIG_GR_S_TEMP_2_LEN                                     RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_P_IRQ_ST (RO) */
#define RBA_REG_PMCDIG_GR_P_IRQ_ST_POS                                     RBA_REG_PMCDIG_UL(1)
#define RBA_REG_PMCDIG_GR_P_IRQ_ST_LEN                                     RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_P_VD3_C (RO) */
#define RBA_REG_PMCDIG_GR_P_VD3_C_POS                                      RBA_REG_PMCDIG_UL(3)
#define RBA_REG_PMCDIG_GR_P_VD3_C_LEN                                      RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_P_VD3_FL (RO) */
#define RBA_REG_PMCDIG_GR_P_VD3_FL_POS                                     RBA_REG_PMCDIG_UL(4)
#define RBA_REG_PMCDIG_GR_P_VD3_FL_LEN                                     RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_P_VD3_SB (RO) */
#define RBA_REG_PMCDIG_GR_P_VD3_SB_POS                                     RBA_REG_PMCDIG_UL(5)
#define RBA_REG_PMCDIG_GR_P_VD3_SB_LEN                                     RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_P_VD6_C (RO) */
#define RBA_REG_PMCDIG_GR_P_VD6_C_POS                                      RBA_REG_PMCDIG_UL(7)
#define RBA_REG_PMCDIG_GR_P_VD6_C_LEN                                      RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_P_VD11_C (RO) */
#define RBA_REG_PMCDIG_GR_P_VD11_C_POS                                     RBA_REG_PMCDIG_UL(9)
#define RBA_REG_PMCDIG_GR_P_VD11_C_LEN                                     RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_P_VD11_FL (RO) */
#define RBA_REG_PMCDIG_GR_P_VD11_FL_POS                                    RBA_REG_PMCDIG_UL(10)
#define RBA_REG_PMCDIG_GR_P_VD11_FL_LEN                                    RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_P_VD11_IJ (RO) */
#define RBA_REG_PMCDIG_GR_P_VD11_IJ_POS                                    RBA_REG_PMCDIG_UL(11)
#define RBA_REG_PMCDIG_GR_P_VD11_IJ_LEN                                    RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_P_VD11_IF (RO) */
#define RBA_REG_PMCDIG_GR_P_VD11_IF_POS                                    RBA_REG_PMCDIG_UL(12)
#define RBA_REG_PMCDIG_GR_P_VD11_IF_LEN                                    RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_P_VD11_AS (RO) */
#define RBA_REG_PMCDIG_GR_P_VD11_AS_POS                                    RBA_REG_PMCDIG_UL(13)
#define RBA_REG_PMCDIG_GR_P_VD11_AS_LEN                                    RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_P_VD11_AD (RO) */
#define RBA_REG_PMCDIG_GR_P_VD11_AD_POS                                    RBA_REG_PMCDIG_UL(14)
#define RBA_REG_PMCDIG_GR_P_VD11_AD_LEN                                    RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_P_VD13_C (RO) */
#define RBA_REG_PMCDIG_GR_P_VD13_C_POS                                     RBA_REG_PMCDIG_UL(16)
#define RBA_REG_PMCDIG_GR_P_VD13_C_LEN                                     RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_P_VD13_IJ (RO) */
#define RBA_REG_PMCDIG_GR_P_VD13_IJ_POS                                    RBA_REG_PMCDIG_UL(17)
#define RBA_REG_PMCDIG_GR_P_VD13_IJ_LEN                                    RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_P_VD13_IF (RO) */
#define RBA_REG_PMCDIG_GR_P_VD13_IF_POS                                    RBA_REG_PMCDIG_UL(18)
#define RBA_REG_PMCDIG_GR_P_VD13_IF_LEN                                    RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_P_VD14_IM (RO) */
#define RBA_REG_PMCDIG_GR_P_VD14_IM_POS                                    RBA_REG_PMCDIG_UL(20)
#define RBA_REG_PMCDIG_GR_P_VD14_IM_LEN                                    RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_P_VD14_IJ (RO) */
#define RBA_REG_PMCDIG_GR_P_VD14_IJ_POS                                    RBA_REG_PMCDIG_UL(21)
#define RBA_REG_PMCDIG_GR_P_VD14_IJ_LEN                                    RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_P_VD14_IF (RO) */
#define RBA_REG_PMCDIG_GR_P_VD14_IF_POS                                    RBA_REG_PMCDIG_UL(22)
#define RBA_REG_PMCDIG_GR_P_VD14_IF_LEN                                    RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_P_VD14_AS (RO) */
#define RBA_REG_PMCDIG_GR_P_VD14_AS_POS                                    RBA_REG_PMCDIG_UL(23)
#define RBA_REG_PMCDIG_GR_P_VD14_AS_LEN                                    RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_P_VD14_AD (RO) */
#define RBA_REG_PMCDIG_GR_P_VD14_AD_POS                                    RBA_REG_PMCDIG_UL(24)
#define RBA_REG_PMCDIG_GR_P_VD14_AD_LEN                                    RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_G_IRQ_EN (RO) */
#define RBA_REG_PMCDIG_IE_G_IRQ_EN_POS                                     RBA_REG_PMCDIG_UL(1)
#define RBA_REG_PMCDIG_IE_G_IRQ_EN_LEN                                     RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_G_VDIE3_C (RO) */
#define RBA_REG_PMCDIG_IE_G_VDIE3_C_POS                                    RBA_REG_PMCDIG_UL(3)
#define RBA_REG_PMCDIG_IE_G_VDIE3_C_LEN                                    RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_G_VDIE3_FL (RO) */
#define RBA_REG_PMCDIG_IE_G_VDIE3_FL_POS                                   RBA_REG_PMCDIG_UL(4)
#define RBA_REG_PMCDIG_IE_G_VDIE3_FL_LEN                                   RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_G_VDIE3_SB (RO) */
#define RBA_REG_PMCDIG_IE_G_VDIE3_SB_POS                                   RBA_REG_PMCDIG_UL(5)
#define RBA_REG_PMCDIG_IE_G_VDIE3_SB_LEN                                   RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_G_VDIE6_C (RO) */
#define RBA_REG_PMCDIG_IE_G_VDIE6_C_POS                                    RBA_REG_PMCDIG_UL(7)
#define RBA_REG_PMCDIG_IE_G_VDIE6_C_LEN                                    RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_G_VDIE11_C (RO) */
#define RBA_REG_PMCDIG_IE_G_VDIE11_C_POS                                   RBA_REG_PMCDIG_UL(9)
#define RBA_REG_PMCDIG_IE_G_VDIE11_C_LEN                                   RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_G_VDIE11_FL (RO) */
#define RBA_REG_PMCDIG_IE_G_VDIE11_FL_POS                                  RBA_REG_PMCDIG_UL(10)
#define RBA_REG_PMCDIG_IE_G_VDIE11_FL_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_G_VDIE11_IJ (RO) */
#define RBA_REG_PMCDIG_IE_G_VDIE11_IJ_POS                                  RBA_REG_PMCDIG_UL(11)
#define RBA_REG_PMCDIG_IE_G_VDIE11_IJ_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_G_VDIE11_IF (RO) */
#define RBA_REG_PMCDIG_IE_G_VDIE11_IF_POS                                  RBA_REG_PMCDIG_UL(12)
#define RBA_REG_PMCDIG_IE_G_VDIE11_IF_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_G_VDIE11_AS (RO) */
#define RBA_REG_PMCDIG_IE_G_VDIE11_AS_POS                                  RBA_REG_PMCDIG_UL(13)
#define RBA_REG_PMCDIG_IE_G_VDIE11_AS_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_G_VDIE11_AD (RO) */
#define RBA_REG_PMCDIG_IE_G_VDIE11_AD_POS                                  RBA_REG_PMCDIG_UL(14)
#define RBA_REG_PMCDIG_IE_G_VDIE11_AD_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_G_VDIE13_C (RO) */
#define RBA_REG_PMCDIG_IE_G_VDIE13_C_POS                                   RBA_REG_PMCDIG_UL(16)
#define RBA_REG_PMCDIG_IE_G_VDIE13_C_LEN                                   RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_G_VDIE13_IJ (RO) */
#define RBA_REG_PMCDIG_IE_G_VDIE13_IJ_POS                                  RBA_REG_PMCDIG_UL(17)
#define RBA_REG_PMCDIG_IE_G_VDIE13_IJ_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_G_VDIE13_IF (RO) */
#define RBA_REG_PMCDIG_IE_G_VDIE13_IF_POS                                  RBA_REG_PMCDIG_UL(18)
#define RBA_REG_PMCDIG_IE_G_VDIE13_IF_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_G_VDIE14_IM (RO) */
#define RBA_REG_PMCDIG_IE_G_VDIE14_IM_POS                                  RBA_REG_PMCDIG_UL(20)
#define RBA_REG_PMCDIG_IE_G_VDIE14_IM_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_G_VDIE14_IJ (RO) */
#define RBA_REG_PMCDIG_IE_G_VDIE14_IJ_POS                                  RBA_REG_PMCDIG_UL(21)
#define RBA_REG_PMCDIG_IE_G_VDIE14_IJ_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_G_VDIE14_IF (RO) */
#define RBA_REG_PMCDIG_IE_G_VDIE14_IF_POS                                  RBA_REG_PMCDIG_UL(22)
#define RBA_REG_PMCDIG_IE_G_VDIE14_IF_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_G_VDIE14_AS (RO) */
#define RBA_REG_PMCDIG_IE_G_VDIE14_AS_POS                                  RBA_REG_PMCDIG_UL(23)
#define RBA_REG_PMCDIG_IE_G_VDIE14_AS_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_G_VDIE14_AD (RO) */
#define RBA_REG_PMCDIG_IE_G_VDIE14_AD_POS                                  RBA_REG_PMCDIG_UL(24)
#define RBA_REG_PMCDIG_IE_G_VDIE14_AD_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_G_IE_EN (RW) */
#define RBA_REG_PMCDIG_IE_G_IE_EN_POS                                      RBA_REG_PMCDIG_UL(31)
#define RBA_REG_PMCDIG_IE_G_IE_EN_LEN                                      RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_VSIO_VSIO_IJ (RW) */
#define RBA_REG_PMCDIG_VSIO_VSIO_IJ_POS                                    RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_VSIO_VSIO_IJ_LEN                                    RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_VSIO_VSIO_IF (RW) */
#define RBA_REG_PMCDIG_VSIO_VSIO_IF_POS                                    RBA_REG_PMCDIG_UL(1)
#define RBA_REG_PMCDIG_VSIO_VSIO_IF_LEN                                    RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_VSIO_VSIO_IM0_IM1 (RW) */
#define RBA_REG_PMCDIG_VSIO_VSIO_IM0_IM1_POS                               RBA_REG_PMCDIG_UL(2)
#define RBA_REG_PMCDIG_VSIO_VSIO_IM0_IM1_LEN                               RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_PNREG_S_NREG_ENB (RW) */
#define RBA_REG_PMCDIG_PNREG_S_NREG_ENB_POS                                RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_PNREG_S_NREG_ENB_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_PNREG_S_PREG_ENB (RW) */
#define RBA_REG_PMCDIG_PNREG_S_PREG_ENB_POS                                RBA_REG_PMCDIG_UL(1)
#define RBA_REG_PMCDIG_PNREG_S_PREG_ENB_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_PNREG_S_FORCEON_PNMOS (RW) */
#define RBA_REG_PMCDIG_PNREG_S_FORCEON_PNMOS_POS                           RBA_REG_PMCDIG_UL(2)
#define RBA_REG_PMCDIG_PNREG_S_FORCEON_PNMOS_LEN                           RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_PNREG_S_REG_MODE (RW) */
#define RBA_REG_PMCDIG_PNREG_S_REG_MODE_POS                                RBA_REG_PMCDIG_UL(4)
#define RBA_REG_PMCDIG_PNREG_S_REG_MODE_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_HPREG_SMPS_SEL_S_SMPS_ENB (RW) */
#define RBA_REG_PMCDIG_HPREG_SMPS_SEL_S_SMPS_ENB_POS                       RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_HPREG_SMPS_SEL_S_SMPS_ENB_LEN                       RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_HPREG_SMPS_SEL_S_HPREG_ENB (RW) */
#define RBA_REG_PMCDIG_HPREG_SMPS_SEL_S_HPREG_ENB_POS                      RBA_REG_PMCDIG_UL(1)
#define RBA_REG_PMCDIG_HPREG_SMPS_SEL_S_HPREG_ENB_LEN                      RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_HPREG_SMPS_SEL_S_SMPS_HP_N_SEL (RW) */
#define RBA_REG_PMCDIG_HPREG_SMPS_SEL_S_SMPS_HP_N_SEL_POS                  RBA_REG_PMCDIG_UL(2)
#define RBA_REG_PMCDIG_HPREG_SMPS_SEL_S_SMPS_HP_N_SEL_LEN                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_MISC_CTRL_REG_RCOSC1M_ENB (RW) */
#define RBA_REG_PMCDIG_MISC_CTRL_REG_RCOSC1M_ENB_POS                       RBA_REG_PMCDIG_UL(2)
#define RBA_REG_PMCDIG_MISC_CTRL_REG_RCOSC1M_ENB_LEN                       RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_MISC_CTRL_REG_RCREG1M_ENB (RW) */
#define RBA_REG_PMCDIG_MISC_CTRL_REG_RCREG1M_ENB_POS                       RBA_REG_PMCDIG_UL(3)
#define RBA_REG_PMCDIG_MISC_CTRL_REG_RCREG1M_ENB_LEN                       RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_EPR_TD_TEMP_0 (W1C) */
#define RBA_REG_PMCDIG_EPR_TD_TEMP_0_POS                                   RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_EPR_TD_TEMP_0_LEN                                   RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_EPR_TD_TEMP_1 (W1C) */
#define RBA_REG_PMCDIG_EPR_TD_TEMP_1_POS                                   RBA_REG_PMCDIG_UL(1)
#define RBA_REG_PMCDIG_EPR_TD_TEMP_1_LEN                                   RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_EPR_TD_TEMP_2 (W1C) */
#define RBA_REG_PMCDIG_EPR_TD_TEMP_2_POS                                   RBA_REG_PMCDIG_UL(2)
#define RBA_REG_PMCDIG_EPR_TD_TEMP_2_LEN                                   RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_REE_TD_TEMP_0 (RW) */
#define RBA_REG_PMCDIG_REE_TD_TEMP_0_POS                                   RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_REE_TD_TEMP_0_LEN                                   RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_REE_TD_TEMP_1 (RW) */
#define RBA_REG_PMCDIG_REE_TD_TEMP_1_POS                                   RBA_REG_PMCDIG_UL(1)
#define RBA_REG_PMCDIG_REE_TD_TEMP_1_LEN                                   RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_REE_TD_TEMP_2 (RW) */
#define RBA_REG_PMCDIG_REE_TD_TEMP_2_POS                                   RBA_REG_PMCDIG_UL(2)
#define RBA_REG_PMCDIG_REE_TD_TEMP_2_LEN                                   RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_RES_TD_TEMP_0 (RW) */
#define RBA_REG_PMCDIG_RES_TD_TEMP_0_POS                                   RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_RES_TD_TEMP_0_LEN                                   RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_RES_TD_TEMP_1 (RW) */
#define RBA_REG_PMCDIG_RES_TD_TEMP_1_POS                                   RBA_REG_PMCDIG_UL(1)
#define RBA_REG_PMCDIG_RES_TD_TEMP_1_LEN                                   RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_RES_TD_TEMP_2 (RW) */
#define RBA_REG_PMCDIG_RES_TD_TEMP_2_POS                                   RBA_REG_PMCDIG_UL(2)
#define RBA_REG_PMCDIG_RES_TD_TEMP_2_LEN                                   RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_CTL_TD_AOUT_EN (RW) */
#define RBA_REG_PMCDIG_CTL_TD_AOUT_EN_POS                                  RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_CTL_TD_AOUT_EN_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_CTL_TD_AMUX_CTAT_TS_CTRL (RW) */
#define RBA_REG_PMCDIG_CTL_TD_AMUX_CTAT_TS_CTRL_POS                        RBA_REG_PMCDIG_UL(1)
#define RBA_REG_PMCDIG_CTL_TD_AMUX_CTAT_TS_CTRL_LEN                        RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_CTL_TD_TRIM_ADJ_UNDER (RW) */
#define RBA_REG_PMCDIG_CTL_TD_TRIM_ADJ_UNDER_POS                           RBA_REG_PMCDIG_UL(2)
#define RBA_REG_PMCDIG_CTL_TD_TRIM_ADJ_UNDER_LEN                           RBA_REG_PMCDIG_UL(4)

/* RBA_REG_PMCDIG_CTL_TD_TRIM_ADJ_OVER (RW) */
#define RBA_REG_PMCDIG_CTL_TD_TRIM_ADJ_OVER_POS                            RBA_REG_PMCDIG_UL(8)
#define RBA_REG_PMCDIG_CTL_TD_TRIM_ADJ_OVER_LEN                            RBA_REG_PMCDIG_UL(4)

/* RBA_REG_PMCDIG_CTL_TD_TS0IE (RW) */
#define RBA_REG_PMCDIG_CTL_TD_TS0IE_POS                                    RBA_REG_PMCDIG_UL(13)
#define RBA_REG_PMCDIG_CTL_TD_TS0IE_LEN                                    RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_CTL_TD_TS1IE (RW) */
#define RBA_REG_PMCDIG_CTL_TD_TS1IE_POS                                    RBA_REG_PMCDIG_UL(14)
#define RBA_REG_PMCDIG_CTL_TD_TS1IE_LEN                                    RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_CTL_TD_TS2IE (RW) */
#define RBA_REG_PMCDIG_CTL_TD_TS2IE_POS                                    RBA_REG_PMCDIG_UL(15)
#define RBA_REG_PMCDIG_CTL_TD_TS2IE_LEN                                    RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_FEE_TD_FEE_TS0 (RW) */
#define RBA_REG_PMCDIG_FEE_TD_FEE_TS0_POS                                  RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_FEE_TD_FEE_TS0_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_FEE_TD_FEE_TS1 (RW) */
#define RBA_REG_PMCDIG_FEE_TD_FEE_TS1_POS                                  RBA_REG_PMCDIG_UL(1)
#define RBA_REG_PMCDIG_FEE_TD_FEE_TS1_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_FEE_TD_FEE_TS2 (RW) */
#define RBA_REG_PMCDIG_FEE_TD_FEE_TS2_POS                                  RBA_REG_PMCDIG_UL(2)
#define RBA_REG_PMCDIG_FEE_TD_FEE_TS2_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_ESR_ESR (RW) */
#define RBA_REG_PMCDIG_ESR_ESR_POS                                         RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_ESR_ESR_LEN                                         RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_BIST_FLAGS_PHASE1_FLAGS_P1 (RO) */
#define RBA_REG_PMCDIG_BIST_FLAGS_PHASE1_FLAGS_P1_POS                      RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_BIST_FLAGS_PHASE1_FLAGS_P1_LEN                      RBA_REG_PMCDIG_UL(30)

/* RBA_REG_PMCDIG_BIST_FLAGS_PHASE2_FLAGS_P2 (RO) */
#define RBA_REG_PMCDIG_BIST_FLAGS_PHASE2_FLAGS_P2_POS                      RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_BIST_FLAGS_PHASE2_FLAGS_P2_LEN                      RBA_REG_PMCDIG_UL(30)

/* RBA_REG_PMCDIG_BIST_CTRL_START (RW) */
#define RBA_REG_PMCDIG_BIST_CTRL_START_POS                                 RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_BIST_CTRL_START_LEN                                 RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_BIST_CTRL_STATUS (RO) */
#define RBA_REG_PMCDIG_BIST_CTRL_STATUS_POS                                RBA_REG_PMCDIG_UL(4)
#define RBA_REG_PMCDIG_BIST_CTRL_STATUS_LEN                                RBA_REG_PMCDIG_UL(3)

/* RBA_REG_PMCDIG_BIST_CTRL_NCFEN (RW) */
#define RBA_REG_PMCDIG_BIST_CTRL_NCFEN_POS                                 RBA_REG_PMCDIG_UL(8)
#define RBA_REG_PMCDIG_BIST_CTRL_NCFEN_LEN                                 RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_BIST_CTRL_NCFST (RW) */
#define RBA_REG_PMCDIG_BIST_CTRL_NCFST_POS                                 RBA_REG_PMCDIG_UL(12)
#define RBA_REG_PMCDIG_BIST_CTRL_NCFST_LEN                                 RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_BIST_CTRL_IRQEN (RW) */
#define RBA_REG_PMCDIG_BIST_CTRL_IRQEN_POS                                 RBA_REG_PMCDIG_UL(16)
#define RBA_REG_PMCDIG_BIST_CTRL_IRQEN_LEN                                 RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_BIST_CTRL_IRQST (RW) */
#define RBA_REG_PMCDIG_BIST_CTRL_IRQST_POS                                 RBA_REG_PMCDIG_UL(20)
#define RBA_REG_PMCDIG_BIST_CTRL_IRQST_LEN                                 RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_BIST_TIME10_TIME_0 (RW) */
#define RBA_REG_PMCDIG_BIST_TIME10_TIME_0_POS                              RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_BIST_TIME10_TIME_0_LEN                              RBA_REG_PMCDIG_UL(13)

/* RBA_REG_PMCDIG_BIST_TIME10_TIME_1 (RW) */
#define RBA_REG_PMCDIG_BIST_TIME10_TIME_1_POS                              RBA_REG_PMCDIG_UL(16)
#define RBA_REG_PMCDIG_BIST_TIME10_TIME_1_LEN                              RBA_REG_PMCDIG_UL(13)

/* RBA_REG_PMCDIG_BIST_TIME32_TIME_2 (RW) */
#define RBA_REG_PMCDIG_BIST_TIME32_TIME_2_POS                              RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_BIST_TIME32_TIME_2_LEN                              RBA_REG_PMCDIG_UL(13)

/* RBA_REG_PMCDIG_BIST_TIME32_TIME_3 (RW) */
#define RBA_REG_PMCDIG_BIST_TIME32_TIME_3_POS                              RBA_REG_PMCDIG_UL(16)
#define RBA_REG_PMCDIG_BIST_TIME32_TIME_3_LEN                              RBA_REG_PMCDIG_UL(13)

/* RBA_REG_PMCDIG_BIST_TIME65_TIME_5 (RW) */
#define RBA_REG_PMCDIG_BIST_TIME65_TIME_5_POS                              RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_BIST_TIME65_TIME_5_LEN                              RBA_REG_PMCDIG_UL(13)

/* RBA_REG_PMCDIG_BIST_TIME65_TIME_6 (RW) */
#define RBA_REG_PMCDIG_BIST_TIME65_TIME_6_POS                              RBA_REG_PMCDIG_UL(16)
#define RBA_REG_PMCDIG_BIST_TIME65_TIME_6_LEN                              RBA_REG_PMCDIG_UL(13)

/* RBA_REG_PMCDIG_BIST_DEBUG_VD_MON (RO) */
#define RBA_REG_PMCDIG_BIST_DEBUG_VD_MON_POS                               RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_BIST_DEBUG_VD_MON_LEN                               RBA_REG_PMCDIG_UL(6)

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
