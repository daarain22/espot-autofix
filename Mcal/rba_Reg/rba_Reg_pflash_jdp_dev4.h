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

#ifndef RBA_PFLASH_JDP_DEV4_H
#define RBA_PFLASH_JDP_DEV4_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_PFLASH_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module PFLASH on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 WORD0;                                           //[0xFC030100] : Platform Flash Calibration Region Descriptor WORD 0
    volatile uint32 WORD1;                                           //[0xFC030104] : Platform Flash Calibration Region Descriptor WORD 1
    volatile uint32 WORD2;                                           //[0xFC030108] : Platform Flash Calibration Region Descriptor WORD 2
    volatile uint32 RESERVED1[1];                                    //[0xFC03010C...0xFC03010F] : reserved space
} rba_Reg_PFLASH_Pfcrd_tst;

typedef struct
{
    volatile uint32 PFCR1;                                           //[0xFC030000] : Platform Flash Configuration Register 1
    volatile uint32 PFCR2;                                           //[0xFC030004] : Platform Flash Configuration Register 2
    volatile uint32 PFCR3;                                           //[0xFC030008] : Platform Flash Configuration Register 3
    volatile uint32 PFAPR;                                           //[0xFC03000C] : Platform Flash Access Protection Register
    volatile uint32 PFCRCR;                                          //[0xFC030010] : Platform Flash Remap Control Register
    volatile uint32 PFCRDE;                                          //[0xFC030014] : Platform Flash Remap Descriptor Enable Register
    volatile uint32 RESERVED0[58];                                   //[0xFC030018...0xFC0300FF] : reserved space
    rba_Reg_PFLASH_Pfcrd_tst       PFCRD[32];
} rba_Reg_PFLASH_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_PFLASH_tst PFLASH        RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_PFLASH_PFCR1_P0_BFEN (RW) */
#define RBA_REG_PFLASH_PFCR1_P0_BFEN_POS                                   RBA_REG_PFLASH_UL(0)
#define RBA_REG_PFLASH_PFCR1_P0_BFEN_LEN                                   RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCR1_P0_PFLIM (RW) */
#define RBA_REG_PFLASH_PFCR1_P0_PFLIM_POS                                  RBA_REG_PFLASH_UL(1)
#define RBA_REG_PFLASH_PFCR1_P0_PFLIM_LEN                                  RBA_REG_PFLASH_UL(2)

/* RBA_REG_PFLASH_PFCR1_P0_IPFEN (RW) */
#define RBA_REG_PFLASH_PFCR1_P0_IPFEN_POS                                  RBA_REG_PFLASH_UL(4)
#define RBA_REG_PFLASH_PFCR1_P0_IPFEN_LEN                                  RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCR1_P0_DPFEN (RW) */
#define RBA_REG_PFLASH_PFCR1_P0_DPFEN_POS                                  RBA_REG_PFLASH_UL(6)
#define RBA_REG_PFLASH_PFCR1_P0_DPFEN_LEN                                  RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCR1_RWSC (RW) */
#define RBA_REG_PFLASH_PFCR1_RWSC_POS                                      RBA_REG_PFLASH_UL(8)
#define RBA_REG_PFLASH_PFCR1_RWSC_LEN                                      RBA_REG_PFLASH_UL(5)

/* RBA_REG_PFLASH_PFCR1_APC (RW) */
#define RBA_REG_PFLASH_PFCR1_APC_POS                                       RBA_REG_PFLASH_UL(13)
#define RBA_REG_PFLASH_PFCR1_APC_LEN                                       RBA_REG_PFLASH_UL(3)

/* RBA_REG_PFLASH_PFCR1_P0_M0PFE (RW) */
#define RBA_REG_PFLASH_PFCR1_P0_M0PFE_POS                                  RBA_REG_PFLASH_UL(16)
#define RBA_REG_PFLASH_PFCR1_P0_M0PFE_LEN                                  RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCR1_P0_M1PFE (RW) */
#define RBA_REG_PFLASH_PFCR1_P0_M1PFE_POS                                  RBA_REG_PFLASH_UL(17)
#define RBA_REG_PFLASH_PFCR1_P0_M1PFE_LEN                                  RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCR1_P0_M2PFE (RW) */
#define RBA_REG_PFLASH_PFCR1_P0_M2PFE_POS                                  RBA_REG_PFLASH_UL(18)
#define RBA_REG_PFLASH_PFCR1_P0_M2PFE_LEN                                  RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCR1_P0_M3PFE (RW) */
#define RBA_REG_PFLASH_PFCR1_P0_M3PFE_POS                                  RBA_REG_PFLASH_UL(19)
#define RBA_REG_PFLASH_PFCR1_P0_M3PFE_LEN                                  RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCR1_P0_M4PFE (RW) */
#define RBA_REG_PFLASH_PFCR1_P0_M4PFE_POS                                  RBA_REG_PFLASH_UL(20)
#define RBA_REG_PFLASH_PFCR1_P0_M4PFE_LEN                                  RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCR1_P0_M5PFE (RW) */
#define RBA_REG_PFLASH_PFCR1_P0_M5PFE_POS                                  RBA_REG_PFLASH_UL(21)
#define RBA_REG_PFLASH_PFCR1_P0_M5PFE_LEN                                  RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCR1_P0_M6PFE (RW) */
#define RBA_REG_PFLASH_PFCR1_P0_M6PFE_POS                                  RBA_REG_PFLASH_UL(22)
#define RBA_REG_PFLASH_PFCR1_P0_M6PFE_LEN                                  RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCR1_P0_M7PFE (RW) */
#define RBA_REG_PFLASH_PFCR1_P0_M7PFE_POS                                  RBA_REG_PFLASH_UL(23)
#define RBA_REG_PFLASH_PFCR1_P0_M7PFE_LEN                                  RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCR1_P0_M8PFE (RW) */
#define RBA_REG_PFLASH_PFCR1_P0_M8PFE_POS                                  RBA_REG_PFLASH_UL(24)
#define RBA_REG_PFLASH_PFCR1_P0_M8PFE_LEN                                  RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCR1_P0_M9PFE (RW) */
#define RBA_REG_PFLASH_PFCR1_P0_M9PFE_POS                                  RBA_REG_PFLASH_UL(25)
#define RBA_REG_PFLASH_PFCR1_P0_M9PFE_LEN                                  RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCR1_P0_M10PFE (RW) */
#define RBA_REG_PFLASH_PFCR1_P0_M10PFE_POS                                 RBA_REG_PFLASH_UL(26)
#define RBA_REG_PFLASH_PFCR1_P0_M10PFE_LEN                                 RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCR1_P0_M11PFE (RW) */
#define RBA_REG_PFLASH_PFCR1_P0_M11PFE_POS                                 RBA_REG_PFLASH_UL(27)
#define RBA_REG_PFLASH_PFCR1_P0_M11PFE_LEN                                 RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCR1_P0_M12PFE (RW) */
#define RBA_REG_PFLASH_PFCR1_P0_M12PFE_POS                                 RBA_REG_PFLASH_UL(28)
#define RBA_REG_PFLASH_PFCR1_P0_M12PFE_LEN                                 RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCR1_P0_M13PFE (RW) */
#define RBA_REG_PFLASH_PFCR1_P0_M13PFE_POS                                 RBA_REG_PFLASH_UL(29)
#define RBA_REG_PFLASH_PFCR1_P0_M13PFE_LEN                                 RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCR1_P0_M14PFE (RW) */
#define RBA_REG_PFLASH_PFCR1_P0_M14PFE_POS                                 RBA_REG_PFLASH_UL(30)
#define RBA_REG_PFLASH_PFCR1_P0_M14PFE_LEN                                 RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCR1_P0_M15PFE (RW) */
#define RBA_REG_PFLASH_PFCR1_P0_M15PFE_POS                                 RBA_REG_PFLASH_UL(31)
#define RBA_REG_PFLASH_PFCR1_P0_M15PFE_LEN                                 RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCR2_P1_BFEN (RW) */
#define RBA_REG_PFLASH_PFCR2_P1_BFEN_POS                                   RBA_REG_PFLASH_UL(0)
#define RBA_REG_PFLASH_PFCR2_P1_BFEN_LEN                                   RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCR2_P1_PFLIM (RW) */
#define RBA_REG_PFLASH_PFCR2_P1_PFLIM_POS                                  RBA_REG_PFLASH_UL(1)
#define RBA_REG_PFLASH_PFCR2_P1_PFLIM_LEN                                  RBA_REG_PFLASH_UL(2)

/* RBA_REG_PFLASH_PFCR2_P1_IPFEN (RW) */
#define RBA_REG_PFLASH_PFCR2_P1_IPFEN_POS                                  RBA_REG_PFLASH_UL(4)
#define RBA_REG_PFLASH_PFCR2_P1_IPFEN_LEN                                  RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCR2_P1_DPFEN (RW) */
#define RBA_REG_PFLASH_PFCR2_P1_DPFEN_POS                                  RBA_REG_PFLASH_UL(6)
#define RBA_REG_PFLASH_PFCR2_P1_DPFEN_LEN                                  RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCR2_P1_M0PFE (RW) */
#define RBA_REG_PFLASH_PFCR2_P1_M0PFE_POS                                  RBA_REG_PFLASH_UL(16)
#define RBA_REG_PFLASH_PFCR2_P1_M0PFE_LEN                                  RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCR2_P1_M1PFE (RW) */
#define RBA_REG_PFLASH_PFCR2_P1_M1PFE_POS                                  RBA_REG_PFLASH_UL(17)
#define RBA_REG_PFLASH_PFCR2_P1_M1PFE_LEN                                  RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCR2_P1_M2PFE (RW) */
#define RBA_REG_PFLASH_PFCR2_P1_M2PFE_POS                                  RBA_REG_PFLASH_UL(18)
#define RBA_REG_PFLASH_PFCR2_P1_M2PFE_LEN                                  RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCR2_P1_M3PFE (RW) */
#define RBA_REG_PFLASH_PFCR2_P1_M3PFE_POS                                  RBA_REG_PFLASH_UL(19)
#define RBA_REG_PFLASH_PFCR2_P1_M3PFE_LEN                                  RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCR2_P1_M4PFE (RW) */
#define RBA_REG_PFLASH_PFCR2_P1_M4PFE_POS                                  RBA_REG_PFLASH_UL(20)
#define RBA_REG_PFLASH_PFCR2_P1_M4PFE_LEN                                  RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCR2_P1_M5PFE (RW) */
#define RBA_REG_PFLASH_PFCR2_P1_M5PFE_POS                                  RBA_REG_PFLASH_UL(21)
#define RBA_REG_PFLASH_PFCR2_P1_M5PFE_LEN                                  RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCR2_P1_M6PFE (RW) */
#define RBA_REG_PFLASH_PFCR2_P1_M6PFE_POS                                  RBA_REG_PFLASH_UL(22)
#define RBA_REG_PFLASH_PFCR2_P1_M6PFE_LEN                                  RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCR2_P1_M7PFE (RW) */
#define RBA_REG_PFLASH_PFCR2_P1_M7PFE_POS                                  RBA_REG_PFLASH_UL(23)
#define RBA_REG_PFLASH_PFCR2_P1_M7PFE_LEN                                  RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCR2_P1_M8PFE (RW) */
#define RBA_REG_PFLASH_PFCR2_P1_M8PFE_POS                                  RBA_REG_PFLASH_UL(24)
#define RBA_REG_PFLASH_PFCR2_P1_M8PFE_LEN                                  RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCR2_P1_M9PFE (RW) */
#define RBA_REG_PFLASH_PFCR2_P1_M9PFE_POS                                  RBA_REG_PFLASH_UL(25)
#define RBA_REG_PFLASH_PFCR2_P1_M9PFE_LEN                                  RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCR2_P1_M10PFE (RW) */
#define RBA_REG_PFLASH_PFCR2_P1_M10PFE_POS                                 RBA_REG_PFLASH_UL(26)
#define RBA_REG_PFLASH_PFCR2_P1_M10PFE_LEN                                 RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCR2_P1_M11PFE (RW) */
#define RBA_REG_PFLASH_PFCR2_P1_M11PFE_POS                                 RBA_REG_PFLASH_UL(27)
#define RBA_REG_PFLASH_PFCR2_P1_M11PFE_LEN                                 RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCR2_P1_M12PFE (RW) */
#define RBA_REG_PFLASH_PFCR2_P1_M12PFE_POS                                 RBA_REG_PFLASH_UL(28)
#define RBA_REG_PFLASH_PFCR2_P1_M12PFE_LEN                                 RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCR2_P1_M13PFE (RW) */
#define RBA_REG_PFLASH_PFCR2_P1_M13PFE_POS                                 RBA_REG_PFLASH_UL(29)
#define RBA_REG_PFLASH_PFCR2_P1_M13PFE_LEN                                 RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCR2_P1_M14PFE (RW) */
#define RBA_REG_PFLASH_PFCR2_P1_M14PFE_POS                                 RBA_REG_PFLASH_UL(30)
#define RBA_REG_PFLASH_PFCR2_P1_M14PFE_LEN                                 RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCR2_P1_M15PFE (RW) */
#define RBA_REG_PFLASH_PFCR2_P1_M15PFE_POS                                 RBA_REG_PFLASH_UL(31)
#define RBA_REG_PFLASH_PFCR2_P1_M15PFE_LEN                                 RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCR3_ARBM (RW) */
#define RBA_REG_PFLASH_PFCR3_ARBM_POS                                      RBA_REG_PFLASH_UL(14)
#define RBA_REG_PFLASH_PFCR3_ARBM_LEN                                      RBA_REG_PFLASH_UL(2)

/* RBA_REG_PFLASH_PFCR3_BAF_DIS (RW) */
#define RBA_REG_PFLASH_PFCR3_BAF_DIS_POS                                   RBA_REG_PFLASH_UL(16)
#define RBA_REG_PFLASH_PFCR3_BAF_DIS_LEN                                   RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCR3_BDRM (RW) */
#define RBA_REG_PFLASH_PFCR3_BDRM_POS                                      RBA_REG_PFLASH_UL(20)
#define RBA_REG_PFLASH_PFCR3_BDRM_LEN                                      RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCR3_P1_WCFG (RW) */
#define RBA_REG_PFLASH_PFCR3_P1_WCFG_POS                                   RBA_REG_PFLASH_UL(28)
#define RBA_REG_PFLASH_PFCR3_P1_WCFG_LEN                                   RBA_REG_PFLASH_UL(2)

/* RBA_REG_PFLASH_PFCR3_P0_WCFG (RW) */
#define RBA_REG_PFLASH_PFCR3_P0_WCFG_POS                                   RBA_REG_PFLASH_UL(30)
#define RBA_REG_PFLASH_PFCR3_P0_WCFG_LEN                                   RBA_REG_PFLASH_UL(2)

/* RBA_REG_PFLASH_PFAPR_M15AP (RW) */
#define RBA_REG_PFLASH_PFAPR_M15AP_POS                                     RBA_REG_PFLASH_UL(0)
#define RBA_REG_PFLASH_PFAPR_M15AP_LEN                                     RBA_REG_PFLASH_UL(2)

/* RBA_REG_PFLASH_PFAPR_M14AP (RW) */
#define RBA_REG_PFLASH_PFAPR_M14AP_POS                                     RBA_REG_PFLASH_UL(2)
#define RBA_REG_PFLASH_PFAPR_M14AP_LEN                                     RBA_REG_PFLASH_UL(2)

/* RBA_REG_PFLASH_PFAPR_M13AP (RW) */
#define RBA_REG_PFLASH_PFAPR_M13AP_POS                                     RBA_REG_PFLASH_UL(4)
#define RBA_REG_PFLASH_PFAPR_M13AP_LEN                                     RBA_REG_PFLASH_UL(2)

/* RBA_REG_PFLASH_PFAPR_M12AP (RW) */
#define RBA_REG_PFLASH_PFAPR_M12AP_POS                                     RBA_REG_PFLASH_UL(6)
#define RBA_REG_PFLASH_PFAPR_M12AP_LEN                                     RBA_REG_PFLASH_UL(2)

/* RBA_REG_PFLASH_PFAPR_M11AP (RW) */
#define RBA_REG_PFLASH_PFAPR_M11AP_POS                                     RBA_REG_PFLASH_UL(8)
#define RBA_REG_PFLASH_PFAPR_M11AP_LEN                                     RBA_REG_PFLASH_UL(2)

/* RBA_REG_PFLASH_PFAPR_M10AP (RW) */
#define RBA_REG_PFLASH_PFAPR_M10AP_POS                                     RBA_REG_PFLASH_UL(10)
#define RBA_REG_PFLASH_PFAPR_M10AP_LEN                                     RBA_REG_PFLASH_UL(2)

/* RBA_REG_PFLASH_PFAPR_M9AP (RW) */
#define RBA_REG_PFLASH_PFAPR_M9AP_POS                                      RBA_REG_PFLASH_UL(12)
#define RBA_REG_PFLASH_PFAPR_M9AP_LEN                                      RBA_REG_PFLASH_UL(2)

/* RBA_REG_PFLASH_PFAPR_M8AP (RW) */
#define RBA_REG_PFLASH_PFAPR_M8AP_POS                                      RBA_REG_PFLASH_UL(14)
#define RBA_REG_PFLASH_PFAPR_M8AP_LEN                                      RBA_REG_PFLASH_UL(2)

/* RBA_REG_PFLASH_PFAPR_M7AP (RW) */
#define RBA_REG_PFLASH_PFAPR_M7AP_POS                                      RBA_REG_PFLASH_UL(16)
#define RBA_REG_PFLASH_PFAPR_M7AP_LEN                                      RBA_REG_PFLASH_UL(2)

/* RBA_REG_PFLASH_PFAPR_M6AP (RW) */
#define RBA_REG_PFLASH_PFAPR_M6AP_POS                                      RBA_REG_PFLASH_UL(18)
#define RBA_REG_PFLASH_PFAPR_M6AP_LEN                                      RBA_REG_PFLASH_UL(2)

/* RBA_REG_PFLASH_PFAPR_M5AP (RW) */
#define RBA_REG_PFLASH_PFAPR_M5AP_POS                                      RBA_REG_PFLASH_UL(20)
#define RBA_REG_PFLASH_PFAPR_M5AP_LEN                                      RBA_REG_PFLASH_UL(2)

/* RBA_REG_PFLASH_PFAPR_M4AP (RW) */
#define RBA_REG_PFLASH_PFAPR_M4AP_POS                                      RBA_REG_PFLASH_UL(22)
#define RBA_REG_PFLASH_PFAPR_M4AP_LEN                                      RBA_REG_PFLASH_UL(2)

/* RBA_REG_PFLASH_PFAPR_M3AP (RW) */
#define RBA_REG_PFLASH_PFAPR_M3AP_POS                                      RBA_REG_PFLASH_UL(24)
#define RBA_REG_PFLASH_PFAPR_M3AP_LEN                                      RBA_REG_PFLASH_UL(2)

/* RBA_REG_PFLASH_PFAPR_M2AP (RW) */
#define RBA_REG_PFLASH_PFAPR_M2AP_POS                                      RBA_REG_PFLASH_UL(26)
#define RBA_REG_PFLASH_PFAPR_M2AP_LEN                                      RBA_REG_PFLASH_UL(2)

/* RBA_REG_PFLASH_PFAPR_M1AP (RW) */
#define RBA_REG_PFLASH_PFAPR_M1AP_POS                                      RBA_REG_PFLASH_UL(28)
#define RBA_REG_PFLASH_PFAPR_M1AP_LEN                                      RBA_REG_PFLASH_UL(2)

/* RBA_REG_PFLASH_PFAPR_M0AP (RW) */
#define RBA_REG_PFLASH_PFAPR_M0AP_POS                                      RBA_REG_PFLASH_UL(30)
#define RBA_REG_PFLASH_PFAPR_M0AP_LEN                                      RBA_REG_PFLASH_UL(2)

/* RBA_REG_PFLASH_PFCRCR_GRMEN (RW) */
#define RBA_REG_PFLASH_PFCRCR_GRMEN_POS                                    RBA_REG_PFLASH_UL(0)
#define RBA_REG_PFLASH_PFCRCR_GRMEN_LEN                                    RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCRCR_IRMEN (RW) */
#define RBA_REG_PFLASH_PFCRCR_IRMEN_POS                                    RBA_REG_PFLASH_UL(4)
#define RBA_REG_PFLASH_PFCRCR_IRMEN_LEN                                    RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCRCR_SAFE_CAL (RW) */
#define RBA_REG_PFLASH_PFCRCR_SAFE_CAL_POS                                 RBA_REG_PFLASH_UL(8)
#define RBA_REG_PFLASH_PFCRCR_SAFE_CAL_LEN                                 RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCRDE_CRD31EN (RW) */
#define RBA_REG_PFLASH_PFCRDE_CRD31EN_POS                                  RBA_REG_PFLASH_UL(0)
#define RBA_REG_PFLASH_PFCRDE_CRD31EN_LEN                                  RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCRDE_CRD30EN (RW) */
#define RBA_REG_PFLASH_PFCRDE_CRD30EN_POS                                  RBA_REG_PFLASH_UL(1)
#define RBA_REG_PFLASH_PFCRDE_CRD30EN_LEN                                  RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCRDE_CRD29EN (RW) */
#define RBA_REG_PFLASH_PFCRDE_CRD29EN_POS                                  RBA_REG_PFLASH_UL(2)
#define RBA_REG_PFLASH_PFCRDE_CRD29EN_LEN                                  RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCRDE_CRD28EN (RW) */
#define RBA_REG_PFLASH_PFCRDE_CRD28EN_POS                                  RBA_REG_PFLASH_UL(3)
#define RBA_REG_PFLASH_PFCRDE_CRD28EN_LEN                                  RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCRDE_CRD27EN (RW) */
#define RBA_REG_PFLASH_PFCRDE_CRD27EN_POS                                  RBA_REG_PFLASH_UL(4)
#define RBA_REG_PFLASH_PFCRDE_CRD27EN_LEN                                  RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCRDE_CRD26EN (RW) */
#define RBA_REG_PFLASH_PFCRDE_CRD26EN_POS                                  RBA_REG_PFLASH_UL(5)
#define RBA_REG_PFLASH_PFCRDE_CRD26EN_LEN                                  RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCRDE_CRD25EN (RW) */
#define RBA_REG_PFLASH_PFCRDE_CRD25EN_POS                                  RBA_REG_PFLASH_UL(6)
#define RBA_REG_PFLASH_PFCRDE_CRD25EN_LEN                                  RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCRDE_CRD24EN (RW) */
#define RBA_REG_PFLASH_PFCRDE_CRD24EN_POS                                  RBA_REG_PFLASH_UL(7)
#define RBA_REG_PFLASH_PFCRDE_CRD24EN_LEN                                  RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCRDE_CRD23EN (RW) */
#define RBA_REG_PFLASH_PFCRDE_CRD23EN_POS                                  RBA_REG_PFLASH_UL(8)
#define RBA_REG_PFLASH_PFCRDE_CRD23EN_LEN                                  RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCRDE_CRD22EN (RW) */
#define RBA_REG_PFLASH_PFCRDE_CRD22EN_POS                                  RBA_REG_PFLASH_UL(9)
#define RBA_REG_PFLASH_PFCRDE_CRD22EN_LEN                                  RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCRDE_CRD21EN (RW) */
#define RBA_REG_PFLASH_PFCRDE_CRD21EN_POS                                  RBA_REG_PFLASH_UL(10)
#define RBA_REG_PFLASH_PFCRDE_CRD21EN_LEN                                  RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCRDE_CRD20EN (RW) */
#define RBA_REG_PFLASH_PFCRDE_CRD20EN_POS                                  RBA_REG_PFLASH_UL(11)
#define RBA_REG_PFLASH_PFCRDE_CRD20EN_LEN                                  RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCRDE_CRD19EN (RW) */
#define RBA_REG_PFLASH_PFCRDE_CRD19EN_POS                                  RBA_REG_PFLASH_UL(12)
#define RBA_REG_PFLASH_PFCRDE_CRD19EN_LEN                                  RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCRDE_CRD18EN (RW) */
#define RBA_REG_PFLASH_PFCRDE_CRD18EN_POS                                  RBA_REG_PFLASH_UL(13)
#define RBA_REG_PFLASH_PFCRDE_CRD18EN_LEN                                  RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCRDE_CRD17EN (RW) */
#define RBA_REG_PFLASH_PFCRDE_CRD17EN_POS                                  RBA_REG_PFLASH_UL(14)
#define RBA_REG_PFLASH_PFCRDE_CRD17EN_LEN                                  RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCRDE_CRD16EN (RW) */
#define RBA_REG_PFLASH_PFCRDE_CRD16EN_POS                                  RBA_REG_PFLASH_UL(15)
#define RBA_REG_PFLASH_PFCRDE_CRD16EN_LEN                                  RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCRDE_CRD15EN (RW) */
#define RBA_REG_PFLASH_PFCRDE_CRD15EN_POS                                  RBA_REG_PFLASH_UL(16)
#define RBA_REG_PFLASH_PFCRDE_CRD15EN_LEN                                  RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCRDE_CRD14EN (RW) */
#define RBA_REG_PFLASH_PFCRDE_CRD14EN_POS                                  RBA_REG_PFLASH_UL(17)
#define RBA_REG_PFLASH_PFCRDE_CRD14EN_LEN                                  RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCRDE_CRD13EN (RW) */
#define RBA_REG_PFLASH_PFCRDE_CRD13EN_POS                                  RBA_REG_PFLASH_UL(18)
#define RBA_REG_PFLASH_PFCRDE_CRD13EN_LEN                                  RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCRDE_CRD12EN (RW) */
#define RBA_REG_PFLASH_PFCRDE_CRD12EN_POS                                  RBA_REG_PFLASH_UL(19)
#define RBA_REG_PFLASH_PFCRDE_CRD12EN_LEN                                  RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCRDE_CRD11EN (RW) */
#define RBA_REG_PFLASH_PFCRDE_CRD11EN_POS                                  RBA_REG_PFLASH_UL(20)
#define RBA_REG_PFLASH_PFCRDE_CRD11EN_LEN                                  RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCRDE_CRD10EN (RW) */
#define RBA_REG_PFLASH_PFCRDE_CRD10EN_POS                                  RBA_REG_PFLASH_UL(21)
#define RBA_REG_PFLASH_PFCRDE_CRD10EN_LEN                                  RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCRDE_CRD9EN (RW) */
#define RBA_REG_PFLASH_PFCRDE_CRD9EN_POS                                   RBA_REG_PFLASH_UL(22)
#define RBA_REG_PFLASH_PFCRDE_CRD9EN_LEN                                   RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCRDE_CRD8EN (RW) */
#define RBA_REG_PFLASH_PFCRDE_CRD8EN_POS                                   RBA_REG_PFLASH_UL(23)
#define RBA_REG_PFLASH_PFCRDE_CRD8EN_LEN                                   RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCRDE_CRD7EN (RW) */
#define RBA_REG_PFLASH_PFCRDE_CRD7EN_POS                                   RBA_REG_PFLASH_UL(24)
#define RBA_REG_PFLASH_PFCRDE_CRD7EN_LEN                                   RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCRDE_CRD6EN (RW) */
#define RBA_REG_PFLASH_PFCRDE_CRD6EN_POS                                   RBA_REG_PFLASH_UL(25)
#define RBA_REG_PFLASH_PFCRDE_CRD6EN_LEN                                   RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCRDE_CRD5EN (RW) */
#define RBA_REG_PFLASH_PFCRDE_CRD5EN_POS                                   RBA_REG_PFLASH_UL(26)
#define RBA_REG_PFLASH_PFCRDE_CRD5EN_LEN                                   RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCRDE_CRD4EN (RW) */
#define RBA_REG_PFLASH_PFCRDE_CRD4EN_POS                                   RBA_REG_PFLASH_UL(27)
#define RBA_REG_PFLASH_PFCRDE_CRD4EN_LEN                                   RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCRDE_CRD3EN (RW) */
#define RBA_REG_PFLASH_PFCRDE_CRD3EN_POS                                   RBA_REG_PFLASH_UL(28)
#define RBA_REG_PFLASH_PFCRDE_CRD3EN_LEN                                   RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCRDE_CRD2EN (RW) */
#define RBA_REG_PFLASH_PFCRDE_CRD2EN_POS                                   RBA_REG_PFLASH_UL(29)
#define RBA_REG_PFLASH_PFCRDE_CRD2EN_LEN                                   RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCRDE_CRD1EN (RW) */
#define RBA_REG_PFLASH_PFCRDE_CRD1EN_POS                                   RBA_REG_PFLASH_UL(30)
#define RBA_REG_PFLASH_PFCRDE_CRD1EN_LEN                                   RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCRDE_CRD0EN (RW) */
#define RBA_REG_PFLASH_PFCRDE_CRD0EN_POS                                   RBA_REG_PFLASH_UL(31)
#define RBA_REG_PFLASH_PFCRDE_CRD0EN_LEN                                   RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCRDx_WORD_LSTARTADDR (RW) */
#define RBA_REG_PFLASH_PFCRDx_WORD0_LSTARTADDR_POS                         RBA_REG_PFLASH_UL(4)
#define RBA_REG_PFLASH_PFCRDx_WORD0_LSTARTADDR_LEN                         RBA_REG_PFLASH_UL(28)

/* RBA_REG_PFLASH_PFCRDx_WORD1_PSTARTADDR (RW) */
#define RBA_REG_PFLASH_PFCRDx_WORD1_PSTARTADDR_POS                         RBA_REG_PFLASH_UL(4)
#define RBA_REG_PFLASH_PFCRDx_WORD1_PSTARTADDR_LEN                         RBA_REG_PFLASH_UL(28)

/* RBA_REG_PFLASH_PFCRDx_WORD2_CRDSIZE (RW) */
#define RBA_REG_PFLASH_PFCRDx_WORD2_CRDSIZE_POS                            RBA_REG_PFLASH_UL(0)
#define RBA_REG_PFLASH_PFCRDx_WORD2_CRDSIZE_LEN                            RBA_REG_PFLASH_UL(5)

/* RBA_REG_PFLASH_PFCRDx_WORD2_M15EN (RW) */
#define RBA_REG_PFLASH_PFCRDx_WORD2_M15EN_POS                              RBA_REG_PFLASH_UL(16)
#define RBA_REG_PFLASH_PFCRDx_WORD2_M15EN_LEN                              RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCRDx_WORD2_M14EN (RW) */
#define RBA_REG_PFLASH_PFCRDx_WORD2_M14EN_POS                              RBA_REG_PFLASH_UL(17)
#define RBA_REG_PFLASH_PFCRDx_WORD2_M14EN_LEN                              RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCRDx_WORD2_M13EN (RW) */
#define RBA_REG_PFLASH_PFCRDx_WORD2_M13EN_POS                              RBA_REG_PFLASH_UL(18)
#define RBA_REG_PFLASH_PFCRDx_WORD2_M13EN_LEN                              RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCRDx_WORD2_M12EN (RW) */
#define RBA_REG_PFLASH_PFCRDx_WORD2_M12EN_POS                              RBA_REG_PFLASH_UL(19)
#define RBA_REG_PFLASH_PFCRDx_WORD2_M12EN_LEN                              RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCRDx_WORD2_M11EN (RW) */
#define RBA_REG_PFLASH_PFCRDx_WORD2_M11EN_POS                              RBA_REG_PFLASH_UL(20)
#define RBA_REG_PFLASH_PFCRDx_WORD2_M11EN_LEN                              RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCRDx_WORD2_M10EN (RW) */
#define RBA_REG_PFLASH_PFCRDx_WORD2_M10EN_POS                              RBA_REG_PFLASH_UL(21)
#define RBA_REG_PFLASH_PFCRDx_WORD2_M10EN_LEN                              RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCRDx_WORD2_M9EN (RW) */
#define RBA_REG_PFLASH_PFCRDx_WORD2_M9EN_POS                               RBA_REG_PFLASH_UL(22)
#define RBA_REG_PFLASH_PFCRDx_WORD2_M9EN_LEN                               RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCRDx_WORD2_M8EN (RW) */
#define RBA_REG_PFLASH_PFCRDx_WORD2_M8EN_POS                               RBA_REG_PFLASH_UL(23)
#define RBA_REG_PFLASH_PFCRDx_WORD2_M8EN_LEN                               RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCRDx_WORD2_M7EN (RW) */
#define RBA_REG_PFLASH_PFCRDx_WORD2_M7EN_POS                               RBA_REG_PFLASH_UL(24)
#define RBA_REG_PFLASH_PFCRDx_WORD2_M7EN_LEN                               RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCRDx_WORD2_M6EN (RW) */
#define RBA_REG_PFLASH_PFCRDx_WORD2_M6EN_POS                               RBA_REG_PFLASH_UL(25)
#define RBA_REG_PFLASH_PFCRDx_WORD2_M6EN_LEN                               RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCRDx_WORD2_M5EN (RW) */
#define RBA_REG_PFLASH_PFCRDx_WORD2_M5EN_POS                               RBA_REG_PFLASH_UL(26)
#define RBA_REG_PFLASH_PFCRDx_WORD2_M5EN_LEN                               RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCRDx_WORD2_M4EN (RW) */
#define RBA_REG_PFLASH_PFCRDx_WORD2_M4EN_POS                               RBA_REG_PFLASH_UL(27)
#define RBA_REG_PFLASH_PFCRDx_WORD2_M4EN_LEN                               RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCRDx_WORD2_M3EN (RW) */
#define RBA_REG_PFLASH_PFCRDx_WORD2_M3EN_POS                               RBA_REG_PFLASH_UL(28)
#define RBA_REG_PFLASH_PFCRDx_WORD2_M3EN_LEN                               RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCRDx_WORD2_M2EN (RW) */
#define RBA_REG_PFLASH_PFCRDx_WORD2_M2EN_POS                               RBA_REG_PFLASH_UL(29)
#define RBA_REG_PFLASH_PFCRDx_WORD2_M2EN_LEN                               RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCRDx_WORD2_M1EN (RW) */
#define RBA_REG_PFLASH_PFCRDx_WORD2_M1EN_POS                               RBA_REG_PFLASH_UL(30)
#define RBA_REG_PFLASH_PFCRDx_WORD2_M1EN_LEN                               RBA_REG_PFLASH_UL(1)

/* RBA_REG_PFLASH_PFCRDx_WORD2_M0EN (RW) */
#define RBA_REG_PFLASH_PFCRDx_WORD2_M0EN_POS                               RBA_REG_PFLASH_UL(31)
#define RBA_REG_PFLASH_PFCRDx_WORD2_M0EN_LEN                               RBA_REG_PFLASH_UL(1)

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
