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

#ifndef RBA_HSBI_JDP_DEV3_H
#define RBA_HSBI_JDP_DEV3_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_HSBI_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module HSBI on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 BCR;                                             //[0xA3F14000] : HSM SBI Buffer Control Register
    volatile uint32 CCR;                                             //[0xA3F14004] : HSM SBI Cache Control Register
} rba_Reg_HSBI_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_HSBI_tst HSBI            RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_HSBI_BCR_RBE (RW) */
#define RBA_REG_HSBI_BCR_RBE_POS                                           RBA_REG_HSBI_UL(0)
#define RBA_REG_HSBI_BCR_RBE_LEN                                           RBA_REG_HSBI_UL(1)

/* RBA_REG_HSBI_BCR_WBE (RW) */
#define RBA_REG_HSBI_BCR_WBE_POS                                           RBA_REG_HSBI_UL(1)
#define RBA_REG_HSBI_BCR_WBE_LEN                                           RBA_REG_HSBI_UL(1)

/* RBA_REG_HSBI_CCR_CE (RW) */
#define RBA_REG_HSBI_CCR_CE_POS                                            RBA_REG_HSBI_UL(0)
#define RBA_REG_HSBI_CCR_CE_LEN                                            RBA_REG_HSBI_UL(1)

/* RBA_REG_HSBI_CCR_INV (RW) */
#define RBA_REG_HSBI_CCR_INV_POS                                           RBA_REG_HSBI_UL(1)
#define RBA_REG_HSBI_CCR_INV_LEN                                           RBA_REG_HSBI_UL(1)

/* RBA_REG_HSBI_CCR_LOE (RW) */
#define RBA_REG_HSBI_CCR_LOE_POS                                           RBA_REG_HSBI_UL(2)
#define RBA_REG_HSBI_CCR_LOE_LEN                                           RBA_REG_HSBI_UL(1)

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
