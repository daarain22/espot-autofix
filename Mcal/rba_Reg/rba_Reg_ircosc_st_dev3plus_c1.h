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

#ifndef RBA_IRCOSC_ST_DEV3PLUS_C1_H
#define RBA_IRCOSC_ST_DEV3PLUS_C1_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_IRCOSC_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module IRCOSC on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 CTL;                                             //[0xF7FB0000] : IRCOSC Control Register
    volatile uint32 NT;                                              //[0xF7FB0004] : IRCOSC Native Trimming register
} rba_Reg_IRCOSC_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_IRCOSC_tst IRCOSC        RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_IRCOSC_CTL_USER_TRIM (RW) */
#define RBA_REG_IRCOSC_CTL_USER_TRIM_POS                                   RBA_REG_IRCOSC_UL(16)
#define RBA_REG_IRCOSC_CTL_USER_TRIM_LEN                                   RBA_REG_IRCOSC_UL(6)

/* RBA_REG_IRCOSC_NT_RCTRIM (RO) */
#define RBA_REG_IRCOSC_NT_RCTRIM_POS                                       RBA_REG_IRCOSC_UL(0)
#define RBA_REG_IRCOSC_NT_RCTRIM_LEN                                       RBA_REG_IRCOSC_UL(8)

/* RBA_REG_IRCOSC_NT_FT_CODE (RO) */
#define RBA_REG_IRCOSC_NT_FT_CODE_POS                                      RBA_REG_IRCOSC_UL(24)
#define RBA_REG_IRCOSC_NT_FT_CODE_LEN                                      RBA_REG_IRCOSC_UL(6)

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
