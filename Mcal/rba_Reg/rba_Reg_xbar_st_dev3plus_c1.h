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

#ifndef RBA_XBAR_ST_DEV3PLUS_C1_H
#define RBA_XBAR_ST_DEV3PLUS_C1_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_XBAR_UL(x) x##UL

typedef struct
{
    volatile uint32 PRS;
    volatile uint32 RESERVED0[3];
    volatile uint32 CRS;
    volatile uint32 RESERVED1[59];
} rba_Reg_Xbar_Channel_Reg_t;

/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module XBAR on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    rba_Reg_Xbar_Channel_Reg_t     CHANNEL[8];
} rba_Reg_XBAR_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */

extern rba_Reg_XBAR_tst XBAR_1          RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_XBAR_tst XBAR_0          RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_XBAR_PRSx_M0 (RO) */
#define RBA_REG_XBAR_PRSx_M0_POS                                           RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_PRSx_M0_LEN                                           RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRSx_M1 (RO) */
#define RBA_REG_XBAR_PRSx_M1_POS                                           RBA_REG_XBAR_UL(4)
#define RBA_REG_XBAR_PRSx_M1_LEN                                           RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRSx_M2 (RO) */
#define RBA_REG_XBAR_PRSx_M2_POS                                           RBA_REG_XBAR_UL(8)
#define RBA_REG_XBAR_PRSx_M2_LEN                                           RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRSx_M3 (RO) */
#define RBA_REG_XBAR_PRSx_M3_POS                                           RBA_REG_XBAR_UL(12)
#define RBA_REG_XBAR_PRSx_M3_LEN                                           RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRSx_M4 (RO) */
#define RBA_REG_XBAR_PRSx_M4_POS                                           RBA_REG_XBAR_UL(16)
#define RBA_REG_XBAR_PRSx_M4_LEN                                           RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRSx_M5 (RO) */
#define RBA_REG_XBAR_PRSx_M5_POS                                           RBA_REG_XBAR_UL(20)
#define RBA_REG_XBAR_PRSx_M5_LEN                                           RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRSx_M6 (RO) */
#define RBA_REG_XBAR_PRSx_M6_POS                                           RBA_REG_XBAR_UL(24)
#define RBA_REG_XBAR_PRSx_M6_LEN                                           RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRSx_M7 (RO) */
#define RBA_REG_XBAR_PRSx_M7_POS                                           RBA_REG_XBAR_UL(28)
#define RBA_REG_XBAR_PRSx_M7_LEN                                           RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_CRSx_PARK (RW) */
#define RBA_REG_XBAR_CRSx_PARK_POS                                         RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_CRSx_PARK_LEN                                         RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_CRSx_PCTL (RW) */
#define RBA_REG_XBAR_CRSx_PCTL_POS                                         RBA_REG_XBAR_UL(4)
#define RBA_REG_XBAR_CRSx_PCTL_LEN                                         RBA_REG_XBAR_UL(2)

/* RBA_REG_XBAR_CRSx_ARB (RW) */
#define RBA_REG_XBAR_CRSx_ARB_POS                                          RBA_REG_XBAR_UL(8)
#define RBA_REG_XBAR_CRSx_ARB_LEN                                          RBA_REG_XBAR_UL(2)

/* RBA_REG_XBAR_CRSx_HPEX (RW) */
#define RBA_REG_XBAR_CRSx_HPEX_POS                                         RBA_REG_XBAR_UL(16)
#define RBA_REG_XBAR_CRSx_HPEX_LEN                                         RBA_REG_XBAR_UL(8)

/* Compatibility macros */

/* RBA_REG_XBAR_CRSx_HPE0 (RW) */
#define RBA_REG_XBAR_CRSx_HPE0_POS                                         RBA_REG_XBAR_UL(16)
#define RBA_REG_XBAR_CRSx_HPE0_LEN                                         RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_CRSx_HPE1 (RW) */
#define RBA_REG_XBAR_CRSx_HPE1_POS                                         RBA_REG_XBAR_UL(17)
#define RBA_REG_XBAR_CRSx_HPE1_LEN                                         RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_CRSx_HPE2 (RW) */
#define RBA_REG_XBAR_CRSx_HPE2_POS                                         RBA_REG_XBAR_UL(18)
#define RBA_REG_XBAR_CRSx_HPE2_LEN                                         RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_CRSx_HPE3 (RW) */
#define RBA_REG_XBAR_CRSx_HPE3_POS                                         RBA_REG_XBAR_UL(19)
#define RBA_REG_XBAR_CRSx_HPE3_LEN                                         RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_CRSx_HPE4 (RW) */
#define RBA_REG_XBAR_CRSx_HPE4_POS                                         RBA_REG_XBAR_UL(20)
#define RBA_REG_XBAR_CRSx_HPE4_LEN                                         RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_CRSx_HPE5 (RW) */
#define RBA_REG_XBAR_CRSx_HPE5_POS                                         RBA_REG_XBAR_UL(21)
#define RBA_REG_XBAR_CRSx_HPE5_LEN                                         RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_CRSx_HPE6 (RW) */
#define RBA_REG_XBAR_CRSx_HPE6_POS                                         RBA_REG_XBAR_UL(22)
#define RBA_REG_XBAR_CRSx_HPE6_LEN                                         RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_CRSx_HPE7 (RW) */
#define RBA_REG_XBAR_CRSx_HPE7_POS                                         RBA_REG_XBAR_UL(23)
#define RBA_REG_XBAR_CRSx_HPE7_LEN                                         RBA_REG_XBAR_UL(1)

/* End of compatibility */

/* RBA_REG_XBAR_CRSx_HRP (RW) */
#define RBA_REG_XBAR_CRSx_HRP_POS                                          RBA_REG_XBAR_UL(30)
#define RBA_REG_XBAR_CRSx_HRP_LEN                                          RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_CRSx_RO (RW) */
#define RBA_REG_XBAR_CRSx_RO_POS                                           RBA_REG_XBAR_UL(31)
#define RBA_REG_XBAR_CRSx_RO_LEN                                           RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_1_PRSx_M0 (RO) */
#define RBA_REG_XBAR_1_PRSx_M0_POS                                         RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_1_PRSx_M0_LEN                                         RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_1_PRSx_M1 (RO) */
#define RBA_REG_XBAR_1_PRSx_M1_POS                                         RBA_REG_XBAR_UL(4)
#define RBA_REG_XBAR_1_PRSx_M1_LEN                                         RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_1_PRSx_M2 (RO) */
#define RBA_REG_XBAR_1_PRSx_M2_POS                                         RBA_REG_XBAR_UL(8)
#define RBA_REG_XBAR_1_PRSx_M2_LEN                                         RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_1_PRSx_M3 (RO) */
#define RBA_REG_XBAR_1_PRSx_M3_POS                                         RBA_REG_XBAR_UL(12)
#define RBA_REG_XBAR_1_PRSx_M3_LEN                                         RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_1_PRSx_M4 (RO) */
#define RBA_REG_XBAR_1_PRSx_M4_POS                                         RBA_REG_XBAR_UL(16)
#define RBA_REG_XBAR_1_PRSx_M4_LEN                                         RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_1_PRSx_M5 (RO) */
#define RBA_REG_XBAR_1_PRSx_M5_POS                                         RBA_REG_XBAR_UL(20)
#define RBA_REG_XBAR_1_PRSx_M5_LEN                                         RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_1_PRSx_M6 (RO) */
#define RBA_REG_XBAR_1_PRSx_M6_POS                                         RBA_REG_XBAR_UL(24)
#define RBA_REG_XBAR_1_PRSx_M6_LEN                                         RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_1_PRSx_M7 (RO) */
#define RBA_REG_XBAR_1_PRSx_M7_POS                                         RBA_REG_XBAR_UL(28)
#define RBA_REG_XBAR_1_PRSx_M7_LEN                                         RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_1_CRSx_PARK (RW) */
#define RBA_REG_XBAR_1_CRSx_PARK_POS                                       RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_1_CRSx_PARK_LEN                                       RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_1_CRSx_PCTL (RW) */
#define RBA_REG_XBAR_1_CRSx_PCTL_POS                                       RBA_REG_XBAR_UL(4)
#define RBA_REG_XBAR_1_CRSx_PCTL_LEN                                       RBA_REG_XBAR_UL(2)

/* RBA_REG_XBAR_1_CRSx_ARB (RW) */
#define RBA_REG_XBAR_1_CRSx_ARB_POS                                        RBA_REG_XBAR_UL(8)
#define RBA_REG_XBAR_1_CRSx_ARB_LEN                                        RBA_REG_XBAR_UL(2)

/* RBA_REG_XBAR_1_CRSx_HPEX (RW) */
#define RBA_REG_XBAR_1_CRSx_HPEX_POS                                       RBA_REG_XBAR_UL(16)
#define RBA_REG_XBAR_1_CRSx_HPEX_LEN                                       RBA_REG_XBAR_UL(8)

/* Compatibility macros */

/* RBA_REG_XBAR_1_CRSx_HPE0 (RW) */
#define RBA_REG_XBAR_1_CRSx_HPE0_POS                                       RBA_REG_XBAR_UL(16)
#define RBA_REG_XBAR_1_CRSx_HPE0_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_1_CRSx_HPE1 (RW) */
#define RBA_REG_XBAR_1_CRSx_HPE1_POS                                       RBA_REG_XBAR_UL(17)
#define RBA_REG_XBAR_1_CRSx_HPE1_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_1_CRSx_HPE2 (RW) */
#define RBA_REG_XBAR_1_CRSx_HPE2_POS                                       RBA_REG_XBAR_UL(18)
#define RBA_REG_XBAR_1_CRSx_HPE2_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_1_CRSx_HPE3 (RW) */
#define RBA_REG_XBAR_1_CRSx_HPE3_POS                                       RBA_REG_XBAR_UL(19)
#define RBA_REG_XBAR_1_CRSx_HPE3_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_1_CRSx_HPE4 (RW) */
#define RBA_REG_XBAR_1_CRSx_HPE4_POS                                       RBA_REG_XBAR_UL(20)
#define RBA_REG_XBAR_1_CRSx_HPE4_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_1_CRSx_HPE5 (RW) */
#define RBA_REG_XBAR_1_CRSx_HPE5_POS                                       RBA_REG_XBAR_UL(21)
#define RBA_REG_XBAR_1_CRSx_HPE5_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_1_CRSx_HPE6 (RW) */
#define RBA_REG_XBAR_1_CRSx_HPE6_POS                                       RBA_REG_XBAR_UL(22)
#define RBA_REG_XBAR_1_CRSx_HPE6_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_1_CRSx_HPE7 (RW) */
#define RBA_REG_XBAR_1_CRSx_HPE7_POS                                       RBA_REG_XBAR_UL(23)
#define RBA_REG_XBAR_1_CRSx_HPE7_LEN                                       RBA_REG_XBAR_UL(1)

/* End of compatibility */

/* RBA_REG_XBAR_1_CRSx_HRP (RW) */
#define RBA_REG_XBAR_1_CRSx_HRP_POS                                        RBA_REG_XBAR_UL(30)
#define RBA_REG_XBAR_1_CRSx_HRP_LEN                                        RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_1_CRSx_RO (RW) */
#define RBA_REG_XBAR_1_CRSx_RO_POS                                         RBA_REG_XBAR_UL(31)
#define RBA_REG_XBAR_1_CRSx_RO_LEN                                         RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_0_PRSx_M0 (RO) */
#define RBA_REG_XBAR_0_PRSx_M0_POS                                         RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_0_PRSx_M0_LEN                                         RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_0_PRSx_M1 (RO) */
#define RBA_REG_XBAR_0_PRSx_M1_POS                                         RBA_REG_XBAR_UL(4)
#define RBA_REG_XBAR_0_PRSx_M1_LEN                                         RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_0_PRSx_M2 (RO) */
#define RBA_REG_XBAR_0_PRSx_M2_POS                                         RBA_REG_XBAR_UL(8)
#define RBA_REG_XBAR_0_PRSx_M2_LEN                                         RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_0_PRSx_M3 (RO) */
#define RBA_REG_XBAR_0_PRSx_M3_POS                                         RBA_REG_XBAR_UL(12)
#define RBA_REG_XBAR_0_PRSx_M3_LEN                                         RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_0_PRSx_M4 (RO) */
#define RBA_REG_XBAR_0_PRSx_M4_POS                                         RBA_REG_XBAR_UL(16)
#define RBA_REG_XBAR_0_PRSx_M4_LEN                                         RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_0_PRSx_M5 (RO) */
#define RBA_REG_XBAR_0_PRSx_M5_POS                                         RBA_REG_XBAR_UL(20)
#define RBA_REG_XBAR_0_PRSx_M5_LEN                                         RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_0_PRSx_M6 (RO) */
#define RBA_REG_XBAR_0_PRSx_M6_POS                                         RBA_REG_XBAR_UL(24)
#define RBA_REG_XBAR_0_PRSx_M6_LEN                                         RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_0_PRSx_M7 (RO) */
#define RBA_REG_XBAR_0_PRSx_M7_POS                                         RBA_REG_XBAR_UL(28)
#define RBA_REG_XBAR_0_PRSx_M7_LEN                                         RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_0_CRSx_PARK (RW) */
#define RBA_REG_XBAR_0_CRSx_PARK_POS                                       RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_0_CRSx_PARK_LEN                                       RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_0_CRSx_PCTL (RW) */
#define RBA_REG_XBAR_0_CRSx_PCTL_POS                                       RBA_REG_XBAR_UL(4)
#define RBA_REG_XBAR_0_CRSx_PCTL_LEN                                       RBA_REG_XBAR_UL(2)

/* RBA_REG_XBAR_0_CRSx_ARB (RW) */
#define RBA_REG_XBAR_0_CRSx_ARB_POS                                        RBA_REG_XBAR_UL(8)
#define RBA_REG_XBAR_0_CRSx_ARB_LEN                                        RBA_REG_XBAR_UL(2)

/* RBA_REG_XBAR_0_CRSx_HPEX (RW) */
#define RBA_REG_XBAR_0_CRSx_HPEX_POS                                       RBA_REG_XBAR_UL(16)
#define RBA_REG_XBAR_0_CRSx_HPEX_LEN                                       RBA_REG_XBAR_UL(8)

/* Compatibility macros */

/* RBA_REG_XBAR_0_CRSx_HPE0 (RW) */
#define RBA_REG_XBAR_0_CRSx_HPE0_POS                                       RBA_REG_XBAR_UL(16)
#define RBA_REG_XBAR_0_CRSx_HPE0_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_0_CRSx_HPE1 (RW) */
#define RBA_REG_XBAR_0_CRSx_HPE1_POS                                       RBA_REG_XBAR_UL(17)
#define RBA_REG_XBAR_0_CRSx_HPE1_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_0_CRSx_HPE2 (RW) */
#define RBA_REG_XBAR_0_CRSx_HPE2_POS                                       RBA_REG_XBAR_UL(18)
#define RBA_REG_XBAR_0_CRSx_HPE2_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_0_CRSx_HPE3 (RW) */
#define RBA_REG_XBAR_0_CRSx_HPE3_POS                                       RBA_REG_XBAR_UL(19)
#define RBA_REG_XBAR_0_CRSx_HPE3_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_0_CRSx_HPE4 (RW) */
#define RBA_REG_XBAR_0_CRSx_HPE4_POS                                       RBA_REG_XBAR_UL(20)
#define RBA_REG_XBAR_0_CRSx_HPE4_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_0_CRSx_HPE5 (RW) */
#define RBA_REG_XBAR_0_CRSx_HPE5_POS                                       RBA_REG_XBAR_UL(21)
#define RBA_REG_XBAR_0_CRSx_HPE5_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_0_CRSx_HPE6 (RW) */
#define RBA_REG_XBAR_0_CRSx_HPE6_POS                                       RBA_REG_XBAR_UL(22)
#define RBA_REG_XBAR_0_CRSx_HPE6_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_0_CRSx_HPE7 (RW) */
#define RBA_REG_XBAR_0_CRSx_HPE7_POS                                       RBA_REG_XBAR_UL(23)
#define RBA_REG_XBAR_0_CRSx_HPE7_LEN                                       RBA_REG_XBAR_UL(1)

/* End of compatibility */

/* RBA_REG_XBAR_0_CRSx_HRP (RW) */
#define RBA_REG_XBAR_0_CRSx_HRP_POS                                        RBA_REG_XBAR_UL(30)
#define RBA_REG_XBAR_0_CRSx_HRP_LEN                                        RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_0_CRSx_RO (RW) */
#define RBA_REG_XBAR_0_CRSx_RO_POS                                         RBA_REG_XBAR_UL(31)
#define RBA_REG_XBAR_0_CRSx_RO_LEN                                         RBA_REG_XBAR_UL(1)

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
