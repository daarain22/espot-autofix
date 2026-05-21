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

#ifndef RBA_XBIC_ST_DEV3PLUS_C1_H
#define RBA_XBIC_ST_DEV3PLUS_C1_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_XBIC_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module XBIC on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 MCR;                                             //[0xF40B0000] : XBIC Module Control Register
    volatile uint32 EIR;                                             //[0xF40B0004] : XBIC Error Injection Register
    volatile uint32 ESR;                                             //[0xF40B0008] : XBIC Error Status Register
    volatile uint32 EAR;                                             //[0xF40B000C] : XBIC Error Address Register
} rba_Reg_XBIC_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_XBIC_tst XBIC0           RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_XBIC_tst XBIC1           RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_XBIC_tst XBIC2           RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_XBIC_tst XBIC[3]         RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_XBIC_MCR_ME7 (RW) */
#define RBA_REG_XBIC_MCR_ME7_POS                                           RBA_REG_XBIC_UL(16)
#define RBA_REG_XBIC_MCR_ME7_LEN                                           RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_MCR_ME6 (RW) */
#define RBA_REG_XBIC_MCR_ME6_POS                                           RBA_REG_XBIC_UL(17)
#define RBA_REG_XBIC_MCR_ME6_LEN                                           RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_MCR_ME5 (RW) */
#define RBA_REG_XBIC_MCR_ME5_POS                                           RBA_REG_XBIC_UL(18)
#define RBA_REG_XBIC_MCR_ME5_LEN                                           RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_MCR_ME4 (RW) */
#define RBA_REG_XBIC_MCR_ME4_POS                                           RBA_REG_XBIC_UL(19)
#define RBA_REG_XBIC_MCR_ME4_LEN                                           RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_MCR_ME3 (RW) */
#define RBA_REG_XBIC_MCR_ME3_POS                                           RBA_REG_XBIC_UL(20)
#define RBA_REG_XBIC_MCR_ME3_LEN                                           RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_MCR_ME2 (RW) */
#define RBA_REG_XBIC_MCR_ME2_POS                                           RBA_REG_XBIC_UL(21)
#define RBA_REG_XBIC_MCR_ME2_LEN                                           RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_MCR_ME1 (RW) */
#define RBA_REG_XBIC_MCR_ME1_POS                                           RBA_REG_XBIC_UL(22)
#define RBA_REG_XBIC_MCR_ME1_LEN                                           RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_MCR_ME0 (RW) */
#define RBA_REG_XBIC_MCR_ME0_POS                                           RBA_REG_XBIC_UL(23)
#define RBA_REG_XBIC_MCR_ME0_LEN                                           RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_MCR_SE7 (RW) */
#define RBA_REG_XBIC_MCR_SE7_POS                                           RBA_REG_XBIC_UL(24)
#define RBA_REG_XBIC_MCR_SE7_LEN                                           RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_MCR_SE6 (RW) */
#define RBA_REG_XBIC_MCR_SE6_POS                                           RBA_REG_XBIC_UL(25)
#define RBA_REG_XBIC_MCR_SE6_LEN                                           RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_MCR_SE5 (RW) */
#define RBA_REG_XBIC_MCR_SE5_POS                                           RBA_REG_XBIC_UL(26)
#define RBA_REG_XBIC_MCR_SE5_LEN                                           RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_MCR_SE4 (RW) */
#define RBA_REG_XBIC_MCR_SE4_POS                                           RBA_REG_XBIC_UL(27)
#define RBA_REG_XBIC_MCR_SE4_LEN                                           RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_MCR_SE3 (RW) */
#define RBA_REG_XBIC_MCR_SE3_POS                                           RBA_REG_XBIC_UL(28)
#define RBA_REG_XBIC_MCR_SE3_LEN                                           RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_MCR_SE2 (RW) */
#define RBA_REG_XBIC_MCR_SE2_POS                                           RBA_REG_XBIC_UL(29)
#define RBA_REG_XBIC_MCR_SE2_LEN                                           RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_MCR_SE1 (RW) */
#define RBA_REG_XBIC_MCR_SE1_POS                                           RBA_REG_XBIC_UL(30)
#define RBA_REG_XBIC_MCR_SE1_LEN                                           RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_MCR_SE0 (RW) */
#define RBA_REG_XBIC_MCR_SE0_POS                                           RBA_REG_XBIC_UL(31)
#define RBA_REG_XBIC_MCR_SE0_LEN                                           RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_EIR_SYN (RW) */
#define RBA_REG_XBIC_EIR_SYN_POS                                           RBA_REG_XBIC_UL(0)
#define RBA_REG_XBIC_EIR_SYN_LEN                                           RBA_REG_XBIC_UL(8)

/* RBA_REG_XBIC_EIR_MST (RW) */
#define RBA_REG_XBIC_EIR_MST_POS                                           RBA_REG_XBIC_UL(8)
#define RBA_REG_XBIC_EIR_MST_LEN                                           RBA_REG_XBIC_UL(4)

/* RBA_REG_XBIC_EIR_SLV (RW) */
#define RBA_REG_XBIC_EIR_SLV_POS                                           RBA_REG_XBIC_UL(12)
#define RBA_REG_XBIC_EIR_SLV_LEN                                           RBA_REG_XBIC_UL(3)

/* RBA_REG_XBIC_EIR_EIE (RW) */
#define RBA_REG_XBIC_EIR_EIE_POS                                           RBA_REG_XBIC_UL(31)
#define RBA_REG_XBIC_EIR_EIE_LEN                                           RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_ESR_SYN (RO) */
#define RBA_REG_XBIC_ESR_SYN_POS                                           RBA_REG_XBIC_UL(0)
#define RBA_REG_XBIC_ESR_SYN_LEN                                           RBA_REG_XBIC_UL(8)

/* RBA_REG_XBIC_ESR_MST (RO) */
#define RBA_REG_XBIC_ESR_MST_POS                                           RBA_REG_XBIC_UL(8)
#define RBA_REG_XBIC_ESR_MST_LEN                                           RBA_REG_XBIC_UL(4)

/* RBA_REG_XBIC_ESR_SLV (RO) */
#define RBA_REG_XBIC_ESR_SLV_POS                                           RBA_REG_XBIC_UL(12)
#define RBA_REG_XBIC_ESR_SLV_LEN                                           RBA_REG_XBIC_UL(3)

/* RBA_REG_XBIC_ESR_DPME7 (RO) */
#define RBA_REG_XBIC_ESR_DPME7_POS                                         RBA_REG_XBIC_UL(15)
#define RBA_REG_XBIC_ESR_DPME7_LEN                                         RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_ESR_DPME6 (RO) */
#define RBA_REG_XBIC_ESR_DPME6_POS                                         RBA_REG_XBIC_UL(16)
#define RBA_REG_XBIC_ESR_DPME6_LEN                                         RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_ESR_DPME5 (RO) */
#define RBA_REG_XBIC_ESR_DPME5_POS                                         RBA_REG_XBIC_UL(17)
#define RBA_REG_XBIC_ESR_DPME5_LEN                                         RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_ESR_DPME4 (RO) */
#define RBA_REG_XBIC_ESR_DPME4_POS                                         RBA_REG_XBIC_UL(18)
#define RBA_REG_XBIC_ESR_DPME4_LEN                                         RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_ESR_DPME3 (RO) */
#define RBA_REG_XBIC_ESR_DPME3_POS                                         RBA_REG_XBIC_UL(19)
#define RBA_REG_XBIC_ESR_DPME3_LEN                                         RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_ESR_DPME2 (RO) */
#define RBA_REG_XBIC_ESR_DPME2_POS                                         RBA_REG_XBIC_UL(20)
#define RBA_REG_XBIC_ESR_DPME2_LEN                                         RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_ESR_DPME1 (RO) */
#define RBA_REG_XBIC_ESR_DPME1_POS                                         RBA_REG_XBIC_UL(21)
#define RBA_REG_XBIC_ESR_DPME1_LEN                                         RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_ESR_DPME0 (RO) */
#define RBA_REG_XBIC_ESR_DPME0_POS                                         RBA_REG_XBIC_UL(22)
#define RBA_REG_XBIC_ESR_DPME0_LEN                                         RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_ESR_DPSE7 (RO) */
#define RBA_REG_XBIC_ESR_DPSE7_POS                                         RBA_REG_XBIC_UL(23)
#define RBA_REG_XBIC_ESR_DPSE7_LEN                                         RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_ESR_DPSE6 (RO) */
#define RBA_REG_XBIC_ESR_DPSE6_POS                                         RBA_REG_XBIC_UL(24)
#define RBA_REG_XBIC_ESR_DPSE6_LEN                                         RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_ESR_DPSE5 (RO) */
#define RBA_REG_XBIC_ESR_DPSE5_POS                                         RBA_REG_XBIC_UL(25)
#define RBA_REG_XBIC_ESR_DPSE5_LEN                                         RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_ESR_DPSE4 (RO) */
#define RBA_REG_XBIC_ESR_DPSE4_POS                                         RBA_REG_XBIC_UL(26)
#define RBA_REG_XBIC_ESR_DPSE4_LEN                                         RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_ESR_DPSE3 (RO) */
#define RBA_REG_XBIC_ESR_DPSE3_POS                                         RBA_REG_XBIC_UL(27)
#define RBA_REG_XBIC_ESR_DPSE3_LEN                                         RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_ESR_DPSE2 (RO) */
#define RBA_REG_XBIC_ESR_DPSE2_POS                                         RBA_REG_XBIC_UL(28)
#define RBA_REG_XBIC_ESR_DPSE2_LEN                                         RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_ESR_DPSE1 (RO) */
#define RBA_REG_XBIC_ESR_DPSE1_POS                                         RBA_REG_XBIC_UL(29)
#define RBA_REG_XBIC_ESR_DPSE1_LEN                                         RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_ESR_DPSE0 (RO) */
#define RBA_REG_XBIC_ESR_DPSE0_POS                                         RBA_REG_XBIC_UL(30)
#define RBA_REG_XBIC_ESR_DPSE0_LEN                                         RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_ESR_VLD (RO) */
#define RBA_REG_XBIC_ESR_VLD_POS                                           RBA_REG_XBIC_UL(31)
#define RBA_REG_XBIC_ESR_VLD_LEN                                           RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_EAR_ADDR (RO) */
#define RBA_REG_XBIC_EAR_ADDR_POS                                          RBA_REG_XBIC_UL(0)
#define RBA_REG_XBIC_EAR_ADDR_LEN                                          RBA_REG_XBIC_UL(32)

/* RBA_REG_XBIC_1_MCR_ME7 (RW) */
#define RBA_REG_XBIC_1_MCR_ME7_POS                                         RBA_REG_XBIC_UL(16)
#define RBA_REG_XBIC_1_MCR_ME7_LEN                                         RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_1_MCR_ME6 (RW) */
#define RBA_REG_XBIC_1_MCR_ME6_POS                                         RBA_REG_XBIC_UL(17)
#define RBA_REG_XBIC_1_MCR_ME6_LEN                                         RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_1_MCR_ME5 (RW) */
#define RBA_REG_XBIC_1_MCR_ME5_POS                                         RBA_REG_XBIC_UL(18)
#define RBA_REG_XBIC_1_MCR_ME5_LEN                                         RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_1_MCR_ME4 (RW) */
#define RBA_REG_XBIC_1_MCR_ME4_POS                                         RBA_REG_XBIC_UL(19)
#define RBA_REG_XBIC_1_MCR_ME4_LEN                                         RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_1_MCR_ME3 (RW) */
#define RBA_REG_XBIC_1_MCR_ME3_POS                                         RBA_REG_XBIC_UL(20)
#define RBA_REG_XBIC_1_MCR_ME3_LEN                                         RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_1_MCR_ME2 (RW) */
#define RBA_REG_XBIC_1_MCR_ME2_POS                                         RBA_REG_XBIC_UL(21)
#define RBA_REG_XBIC_1_MCR_ME2_LEN                                         RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_1_MCR_ME1 (RW) */
#define RBA_REG_XBIC_1_MCR_ME1_POS                                         RBA_REG_XBIC_UL(22)
#define RBA_REG_XBIC_1_MCR_ME1_LEN                                         RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_1_MCR_ME0 (RW) */
#define RBA_REG_XBIC_1_MCR_ME0_POS                                         RBA_REG_XBIC_UL(23)
#define RBA_REG_XBIC_1_MCR_ME0_LEN                                         RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_1_MCR_SE7 (RW) */
#define RBA_REG_XBIC_1_MCR_SE7_POS                                         RBA_REG_XBIC_UL(24)
#define RBA_REG_XBIC_1_MCR_SE7_LEN                                         RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_1_MCR_SE6 (RW) */
#define RBA_REG_XBIC_1_MCR_SE6_POS                                         RBA_REG_XBIC_UL(25)
#define RBA_REG_XBIC_1_MCR_SE6_LEN                                         RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_1_MCR_SE5 (RW) */
#define RBA_REG_XBIC_1_MCR_SE5_POS                                         RBA_REG_XBIC_UL(26)
#define RBA_REG_XBIC_1_MCR_SE5_LEN                                         RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_1_MCR_SE4 (RW) */
#define RBA_REG_XBIC_1_MCR_SE4_POS                                         RBA_REG_XBIC_UL(27)
#define RBA_REG_XBIC_1_MCR_SE4_LEN                                         RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_1_MCR_SE3 (RW) */
#define RBA_REG_XBIC_1_MCR_SE3_POS                                         RBA_REG_XBIC_UL(28)
#define RBA_REG_XBIC_1_MCR_SE3_LEN                                         RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_1_MCR_SE2 (RW) */
#define RBA_REG_XBIC_1_MCR_SE2_POS                                         RBA_REG_XBIC_UL(29)
#define RBA_REG_XBIC_1_MCR_SE2_LEN                                         RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_1_MCR_SE1 (RW) */
#define RBA_REG_XBIC_1_MCR_SE1_POS                                         RBA_REG_XBIC_UL(30)
#define RBA_REG_XBIC_1_MCR_SE1_LEN                                         RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_1_MCR_SE0 (RW) */
#define RBA_REG_XBIC_1_MCR_SE0_POS                                         RBA_REG_XBIC_UL(31)
#define RBA_REG_XBIC_1_MCR_SE0_LEN                                         RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_1_EIR_SYN (RW) */
#define RBA_REG_XBIC_1_EIR_SYN_POS                                         RBA_REG_XBIC_UL(0)
#define RBA_REG_XBIC_1_EIR_SYN_LEN                                         RBA_REG_XBIC_UL(8)

/* RBA_REG_XBIC_1_EIR_MST (RW) */
#define RBA_REG_XBIC_1_EIR_MST_POS                                         RBA_REG_XBIC_UL(8)
#define RBA_REG_XBIC_1_EIR_MST_LEN                                         RBA_REG_XBIC_UL(4)

/* RBA_REG_XBIC_1_EIR_SLV (RW) */
#define RBA_REG_XBIC_1_EIR_SLV_POS                                         RBA_REG_XBIC_UL(12)
#define RBA_REG_XBIC_1_EIR_SLV_LEN                                         RBA_REG_XBIC_UL(3)

/* RBA_REG_XBIC_1_EIR_EIE (RW) */
#define RBA_REG_XBIC_1_EIR_EIE_POS                                         RBA_REG_XBIC_UL(31)
#define RBA_REG_XBIC_1_EIR_EIE_LEN                                         RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_1_ESR_SYN (RO) */
#define RBA_REG_XBIC_1_ESR_SYN_POS                                         RBA_REG_XBIC_UL(0)
#define RBA_REG_XBIC_1_ESR_SYN_LEN                                         RBA_REG_XBIC_UL(8)

/* RBA_REG_XBIC_1_ESR_MST (RO) */
#define RBA_REG_XBIC_1_ESR_MST_POS                                         RBA_REG_XBIC_UL(8)
#define RBA_REG_XBIC_1_ESR_MST_LEN                                         RBA_REG_XBIC_UL(4)

/* RBA_REG_XBIC_1_ESR_SLV (RO) */
#define RBA_REG_XBIC_1_ESR_SLV_POS                                         RBA_REG_XBIC_UL(12)
#define RBA_REG_XBIC_1_ESR_SLV_LEN                                         RBA_REG_XBIC_UL(3)

/* RBA_REG_XBIC_1_ESR_DPME7 (RO) */
#define RBA_REG_XBIC_1_ESR_DPME7_POS                                       RBA_REG_XBIC_UL(15)
#define RBA_REG_XBIC_1_ESR_DPME7_LEN                                       RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_1_ESR_DPME6 (RO) */
#define RBA_REG_XBIC_1_ESR_DPME6_POS                                       RBA_REG_XBIC_UL(16)
#define RBA_REG_XBIC_1_ESR_DPME6_LEN                                       RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_1_ESR_DPME5 (RO) */
#define RBA_REG_XBIC_1_ESR_DPME5_POS                                       RBA_REG_XBIC_UL(17)
#define RBA_REG_XBIC_1_ESR_DPME5_LEN                                       RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_1_ESR_DPME4 (RO) */
#define RBA_REG_XBIC_1_ESR_DPME4_POS                                       RBA_REG_XBIC_UL(18)
#define RBA_REG_XBIC_1_ESR_DPME4_LEN                                       RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_1_ESR_DPME3 (RO) */
#define RBA_REG_XBIC_1_ESR_DPME3_POS                                       RBA_REG_XBIC_UL(19)
#define RBA_REG_XBIC_1_ESR_DPME3_LEN                                       RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_1_ESR_DPME2 (RO) */
#define RBA_REG_XBIC_1_ESR_DPME2_POS                                       RBA_REG_XBIC_UL(20)
#define RBA_REG_XBIC_1_ESR_DPME2_LEN                                       RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_1_ESR_DPME1 (RO) */
#define RBA_REG_XBIC_1_ESR_DPME1_POS                                       RBA_REG_XBIC_UL(21)
#define RBA_REG_XBIC_1_ESR_DPME1_LEN                                       RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_1_ESR_DPME0 (RO) */
#define RBA_REG_XBIC_1_ESR_DPME0_POS                                       RBA_REG_XBIC_UL(22)
#define RBA_REG_XBIC_1_ESR_DPME0_LEN                                       RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_1_ESR_DPSE7 (RO) */
#define RBA_REG_XBIC_1_ESR_DPSE7_POS                                       RBA_REG_XBIC_UL(23)
#define RBA_REG_XBIC_1_ESR_DPSE7_LEN                                       RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_1_ESR_DPSE6 (RO) */
#define RBA_REG_XBIC_1_ESR_DPSE6_POS                                       RBA_REG_XBIC_UL(24)
#define RBA_REG_XBIC_1_ESR_DPSE6_LEN                                       RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_1_ESR_DPSE5 (RO) */
#define RBA_REG_XBIC_1_ESR_DPSE5_POS                                       RBA_REG_XBIC_UL(25)
#define RBA_REG_XBIC_1_ESR_DPSE5_LEN                                       RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_1_ESR_DPSE4 (RO) */
#define RBA_REG_XBIC_1_ESR_DPSE4_POS                                       RBA_REG_XBIC_UL(26)
#define RBA_REG_XBIC_1_ESR_DPSE4_LEN                                       RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_1_ESR_DPSE3 (RO) */
#define RBA_REG_XBIC_1_ESR_DPSE3_POS                                       RBA_REG_XBIC_UL(27)
#define RBA_REG_XBIC_1_ESR_DPSE3_LEN                                       RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_1_ESR_DPSE2 (RO) */
#define RBA_REG_XBIC_1_ESR_DPSE2_POS                                       RBA_REG_XBIC_UL(28)
#define RBA_REG_XBIC_1_ESR_DPSE2_LEN                                       RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_1_ESR_DPSE1 (RO) */
#define RBA_REG_XBIC_1_ESR_DPSE1_POS                                       RBA_REG_XBIC_UL(29)
#define RBA_REG_XBIC_1_ESR_DPSE1_LEN                                       RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_1_ESR_DPSE0 (RO) */
#define RBA_REG_XBIC_1_ESR_DPSE0_POS                                       RBA_REG_XBIC_UL(30)
#define RBA_REG_XBIC_1_ESR_DPSE0_LEN                                       RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_1_ESR_VLD (RO) */
#define RBA_REG_XBIC_1_ESR_VLD_POS                                         RBA_REG_XBIC_UL(31)
#define RBA_REG_XBIC_1_ESR_VLD_LEN                                         RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_1_EAR_ADDR (RO) */
#define RBA_REG_XBIC_1_EAR_ADDR_POS                                        RBA_REG_XBIC_UL(0)
#define RBA_REG_XBIC_1_EAR_ADDR_LEN                                        RBA_REG_XBIC_UL(32)

/* RBA_REG_XBIC_0_MCR_ME7 (RW) */
#define RBA_REG_XBIC_0_MCR_ME7_POS                                         RBA_REG_XBIC_UL(16)
#define RBA_REG_XBIC_0_MCR_ME7_LEN                                         RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_0_MCR_ME6 (RW) */
#define RBA_REG_XBIC_0_MCR_ME6_POS                                         RBA_REG_XBIC_UL(17)
#define RBA_REG_XBIC_0_MCR_ME6_LEN                                         RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_0_MCR_ME5 (RW) */
#define RBA_REG_XBIC_0_MCR_ME5_POS                                         RBA_REG_XBIC_UL(18)
#define RBA_REG_XBIC_0_MCR_ME5_LEN                                         RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_0_MCR_ME4 (RW) */
#define RBA_REG_XBIC_0_MCR_ME4_POS                                         RBA_REG_XBIC_UL(19)
#define RBA_REG_XBIC_0_MCR_ME4_LEN                                         RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_0_MCR_ME3 (RW) */
#define RBA_REG_XBIC_0_MCR_ME3_POS                                         RBA_REG_XBIC_UL(20)
#define RBA_REG_XBIC_0_MCR_ME3_LEN                                         RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_0_MCR_ME2 (RW) */
#define RBA_REG_XBIC_0_MCR_ME2_POS                                         RBA_REG_XBIC_UL(21)
#define RBA_REG_XBIC_0_MCR_ME2_LEN                                         RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_0_MCR_ME1 (RW) */
#define RBA_REG_XBIC_0_MCR_ME1_POS                                         RBA_REG_XBIC_UL(22)
#define RBA_REG_XBIC_0_MCR_ME1_LEN                                         RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_0_MCR_ME0 (RW) */
#define RBA_REG_XBIC_0_MCR_ME0_POS                                         RBA_REG_XBIC_UL(23)
#define RBA_REG_XBIC_0_MCR_ME0_LEN                                         RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_0_MCR_SE7 (RW) */
#define RBA_REG_XBIC_0_MCR_SE7_POS                                         RBA_REG_XBIC_UL(24)
#define RBA_REG_XBIC_0_MCR_SE7_LEN                                         RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_0_MCR_SE6 (RW) */
#define RBA_REG_XBIC_0_MCR_SE6_POS                                         RBA_REG_XBIC_UL(25)
#define RBA_REG_XBIC_0_MCR_SE6_LEN                                         RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_0_MCR_SE5 (RW) */
#define RBA_REG_XBIC_0_MCR_SE5_POS                                         RBA_REG_XBIC_UL(26)
#define RBA_REG_XBIC_0_MCR_SE5_LEN                                         RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_0_MCR_SE4 (RW) */
#define RBA_REG_XBIC_0_MCR_SE4_POS                                         RBA_REG_XBIC_UL(27)
#define RBA_REG_XBIC_0_MCR_SE4_LEN                                         RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_0_MCR_SE3 (RW) */
#define RBA_REG_XBIC_0_MCR_SE3_POS                                         RBA_REG_XBIC_UL(28)
#define RBA_REG_XBIC_0_MCR_SE3_LEN                                         RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_0_MCR_SE2 (RW) */
#define RBA_REG_XBIC_0_MCR_SE2_POS                                         RBA_REG_XBIC_UL(29)
#define RBA_REG_XBIC_0_MCR_SE2_LEN                                         RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_0_MCR_SE1 (RW) */
#define RBA_REG_XBIC_0_MCR_SE1_POS                                         RBA_REG_XBIC_UL(30)
#define RBA_REG_XBIC_0_MCR_SE1_LEN                                         RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_0_MCR_SE0 (RW) */
#define RBA_REG_XBIC_0_MCR_SE0_POS                                         RBA_REG_XBIC_UL(31)
#define RBA_REG_XBIC_0_MCR_SE0_LEN                                         RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_0_EIR_SYN (RW) */
#define RBA_REG_XBIC_0_EIR_SYN_POS                                         RBA_REG_XBIC_UL(0)
#define RBA_REG_XBIC_0_EIR_SYN_LEN                                         RBA_REG_XBIC_UL(8)

/* RBA_REG_XBIC_0_EIR_MST (RW) */
#define RBA_REG_XBIC_0_EIR_MST_POS                                         RBA_REG_XBIC_UL(8)
#define RBA_REG_XBIC_0_EIR_MST_LEN                                         RBA_REG_XBIC_UL(4)

/* RBA_REG_XBIC_0_EIR_SLV (RW) */
#define RBA_REG_XBIC_0_EIR_SLV_POS                                         RBA_REG_XBIC_UL(12)
#define RBA_REG_XBIC_0_EIR_SLV_LEN                                         RBA_REG_XBIC_UL(3)

/* RBA_REG_XBIC_0_EIR_EIE (RW) */
#define RBA_REG_XBIC_0_EIR_EIE_POS                                         RBA_REG_XBIC_UL(31)
#define RBA_REG_XBIC_0_EIR_EIE_LEN                                         RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_0_ESR_SYN (RO) */
#define RBA_REG_XBIC_0_ESR_SYN_POS                                         RBA_REG_XBIC_UL(0)
#define RBA_REG_XBIC_0_ESR_SYN_LEN                                         RBA_REG_XBIC_UL(8)

/* RBA_REG_XBIC_0_ESR_MST (RO) */
#define RBA_REG_XBIC_0_ESR_MST_POS                                         RBA_REG_XBIC_UL(8)
#define RBA_REG_XBIC_0_ESR_MST_LEN                                         RBA_REG_XBIC_UL(4)

/* RBA_REG_XBIC_0_ESR_SLV (RO) */
#define RBA_REG_XBIC_0_ESR_SLV_POS                                         RBA_REG_XBIC_UL(12)
#define RBA_REG_XBIC_0_ESR_SLV_LEN                                         RBA_REG_XBIC_UL(3)

/* RBA_REG_XBIC_0_ESR_DPME7 (RO) */
#define RBA_REG_XBIC_0_ESR_DPME7_POS                                       RBA_REG_XBIC_UL(15)
#define RBA_REG_XBIC_0_ESR_DPME7_LEN                                       RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_0_ESR_DPME6 (RO) */
#define RBA_REG_XBIC_0_ESR_DPME6_POS                                       RBA_REG_XBIC_UL(16)
#define RBA_REG_XBIC_0_ESR_DPME6_LEN                                       RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_0_ESR_DPME5 (RO) */
#define RBA_REG_XBIC_0_ESR_DPME5_POS                                       RBA_REG_XBIC_UL(17)
#define RBA_REG_XBIC_0_ESR_DPME5_LEN                                       RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_0_ESR_DPME4 (RO) */
#define RBA_REG_XBIC_0_ESR_DPME4_POS                                       RBA_REG_XBIC_UL(18)
#define RBA_REG_XBIC_0_ESR_DPME4_LEN                                       RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_0_ESR_DPME3 (RO) */
#define RBA_REG_XBIC_0_ESR_DPME3_POS                                       RBA_REG_XBIC_UL(19)
#define RBA_REG_XBIC_0_ESR_DPME3_LEN                                       RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_0_ESR_DPME2 (RO) */
#define RBA_REG_XBIC_0_ESR_DPME2_POS                                       RBA_REG_XBIC_UL(20)
#define RBA_REG_XBIC_0_ESR_DPME2_LEN                                       RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_0_ESR_DPME1 (RO) */
#define RBA_REG_XBIC_0_ESR_DPME1_POS                                       RBA_REG_XBIC_UL(21)
#define RBA_REG_XBIC_0_ESR_DPME1_LEN                                       RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_0_ESR_DPME0 (RO) */
#define RBA_REG_XBIC_0_ESR_DPME0_POS                                       RBA_REG_XBIC_UL(22)
#define RBA_REG_XBIC_0_ESR_DPME0_LEN                                       RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_0_ESR_DPSE7 (RO) */
#define RBA_REG_XBIC_0_ESR_DPSE7_POS                                       RBA_REG_XBIC_UL(23)
#define RBA_REG_XBIC_0_ESR_DPSE7_LEN                                       RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_0_ESR_DPSE6 (RO) */
#define RBA_REG_XBIC_0_ESR_DPSE6_POS                                       RBA_REG_XBIC_UL(24)
#define RBA_REG_XBIC_0_ESR_DPSE6_LEN                                       RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_0_ESR_DPSE5 (RO) */
#define RBA_REG_XBIC_0_ESR_DPSE5_POS                                       RBA_REG_XBIC_UL(25)
#define RBA_REG_XBIC_0_ESR_DPSE5_LEN                                       RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_0_ESR_DPSE4 (RO) */
#define RBA_REG_XBIC_0_ESR_DPSE4_POS                                       RBA_REG_XBIC_UL(26)
#define RBA_REG_XBIC_0_ESR_DPSE4_LEN                                       RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_0_ESR_DPSE3 (RO) */
#define RBA_REG_XBIC_0_ESR_DPSE3_POS                                       RBA_REG_XBIC_UL(27)
#define RBA_REG_XBIC_0_ESR_DPSE3_LEN                                       RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_0_ESR_DPSE2 (RO) */
#define RBA_REG_XBIC_0_ESR_DPSE2_POS                                       RBA_REG_XBIC_UL(28)
#define RBA_REG_XBIC_0_ESR_DPSE2_LEN                                       RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_0_ESR_DPSE1 (RO) */
#define RBA_REG_XBIC_0_ESR_DPSE1_POS                                       RBA_REG_XBIC_UL(29)
#define RBA_REG_XBIC_0_ESR_DPSE1_LEN                                       RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_0_ESR_DPSE0 (RO) */
#define RBA_REG_XBIC_0_ESR_DPSE0_POS                                       RBA_REG_XBIC_UL(30)
#define RBA_REG_XBIC_0_ESR_DPSE0_LEN                                       RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_0_ESR_VLD (RO) */
#define RBA_REG_XBIC_0_ESR_VLD_POS                                         RBA_REG_XBIC_UL(31)
#define RBA_REG_XBIC_0_ESR_VLD_LEN                                         RBA_REG_XBIC_UL(1)

/* RBA_REG_XBIC_0_EAR_ADDR (RO) */
#define RBA_REG_XBIC_0_EAR_ADDR_POS                                        RBA_REG_XBIC_UL(0)
#define RBA_REG_XBIC_0_EAR_ADDR_LEN                                        RBA_REG_XBIC_UL(32)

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
