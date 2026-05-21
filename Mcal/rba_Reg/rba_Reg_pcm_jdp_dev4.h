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

#ifndef RBA_PCM_JDP_DEV4_H
#define RBA_PCM_JDP_DEV4_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_PCM_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module PCM on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 IAHB_BE1;                                        //[0xFC028004] : Bus Bridge Configuration Register 1
    volatile uint32 IAHB_BE2;                                        //[0xFC028008] : Bus Bridge Configuration Register 2
    volatile uint32 IAHB_BE3;                                        //[0xFC02800C] : Bus Bridge Configuration Register 3
} rba_Reg_PCM_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_PCM_tst PCM              RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_PCM_IAHB_BE1_BWE (RW) */
#define RBA_REG_PCM_IAHB_BE1_BWE_POS                                       RBA_REG_PCM_UL(16)
#define RBA_REG_PCM_IAHB_BE1_BWE_LEN                                       RBA_REG_PCM_UL(1)

/* RBA_REG_PCM_IAHB_BE1_BRE (RW) */
#define RBA_REG_PCM_IAHB_BE1_BRE_POS                                       RBA_REG_PCM_UL(17)
#define RBA_REG_PCM_IAHB_BE1_BRE_LEN                                       RBA_REG_PCM_UL(1)

/* RBA_REG_PCM_IAHB_BE1_PRE (RW) */
#define RBA_REG_PCM_IAHB_BE1_PRE_POS                                       RBA_REG_PCM_UL(18)
#define RBA_REG_PCM_IAHB_BE1_PRE_LEN                                       RBA_REG_PCM_UL(1)

/* RBA_REG_PCM_IAHB_BE2_BWE (RW) */
#define RBA_REG_PCM_IAHB_BE2_BWE_POS                                       RBA_REG_PCM_UL(8)
#define RBA_REG_PCM_IAHB_BE2_BWE_LEN                                       RBA_REG_PCM_UL(1)

/* RBA_REG_PCM_IAHB_BE2_BRE (RW) */
#define RBA_REG_PCM_IAHB_BE2_BRE_POS                                       RBA_REG_PCM_UL(9)
#define RBA_REG_PCM_IAHB_BE2_BRE_LEN                                       RBA_REG_PCM_UL(1)

/* RBA_REG_PCM_IAHB_BE2_PRE (RW) */
#define RBA_REG_PCM_IAHB_BE2_PRE_POS                                       RBA_REG_PCM_UL(10)
#define RBA_REG_PCM_IAHB_BE2_PRE_LEN                                       RBA_REG_PCM_UL(1)

/* RBA_REG_PCM_IAHB_BE3_BWE_A (RW) */
#define RBA_REG_PCM_IAHB_BE3_BWE_A_POS                                     RBA_REG_PCM_UL(0)
#define RBA_REG_PCM_IAHB_BE3_BWE_A_LEN                                     RBA_REG_PCM_UL(1)

/* RBA_REG_PCM_IAHB_BE3_BRE_A (RW) */
#define RBA_REG_PCM_IAHB_BE3_BRE_A_POS                                     RBA_REG_PCM_UL(1)
#define RBA_REG_PCM_IAHB_BE3_BRE_A_LEN                                     RBA_REG_PCM_UL(1)

/* RBA_REG_PCM_IAHB_BE3_PRE_A (RW) */
#define RBA_REG_PCM_IAHB_BE3_PRE_A_POS                                     RBA_REG_PCM_UL(2)
#define RBA_REG_PCM_IAHB_BE3_PRE_A_LEN                                     RBA_REG_PCM_UL(1)

/* RBA_REG_PCM_IAHB_BE3_BWE_B (RW) */
#define RBA_REG_PCM_IAHB_BE3_BWE_B_POS                                     RBA_REG_PCM_UL(8)
#define RBA_REG_PCM_IAHB_BE3_BWE_B_LEN                                     RBA_REG_PCM_UL(1)

/* RBA_REG_PCM_IAHB_BE3_BRE_B (RW) */
#define RBA_REG_PCM_IAHB_BE3_BRE_B_POS                                     RBA_REG_PCM_UL(9)
#define RBA_REG_PCM_IAHB_BE3_BRE_B_LEN                                     RBA_REG_PCM_UL(1)

/* RBA_REG_PCM_IAHB_BE3_PRE_B (RW) */
#define RBA_REG_PCM_IAHB_BE3_PRE_B_POS                                     RBA_REG_PCM_UL(10)
#define RBA_REG_PCM_IAHB_BE3_PRE_B_LEN                                     RBA_REG_PCM_UL(1)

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
