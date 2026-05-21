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

#ifndef RBA_LPRCOSC_ST_DEV3PLUS_C1_H
#define RBA_LPRCOSC_ST_DEV3PLUS_C1_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_LPRCOSC_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module LPRCOSC on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 LPRC_CTL;                                        //[0xF7FB0040] : Low Power RC Control register
} rba_Reg_LPRCOSC_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_LPRCOSC_tst LPRCOSC      RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_LPRCOSC_LPRC_CTL_LPRCON_STDBY (RW) */
#define RBA_REG_LPRCOSC_LPRC_CTL_LPRCON_STDBY_POS                          RBA_REG_LPRCOSC_UL(0)
#define RBA_REG_LPRCOSC_LPRC_CTL_LPRCON_STDBY_LEN                          RBA_REG_LPRCOSC_UL(1)

/* RBA_REG_LPRCOSC_LPRC_CTL_S_LPRC (RO) */
#define RBA_REG_LPRCOSC_LPRC_CTL_S_LPRC_POS                                RBA_REG_LPRCOSC_UL(4)
#define RBA_REG_LPRCOSC_LPRC_CTL_S_LPRC_LEN                                RBA_REG_LPRCOSC_UL(1)

/* RBA_REG_LPRCOSC_LPRC_CTL_LPRCDIV (RW) */
#define RBA_REG_LPRCOSC_LPRC_CTL_LPRCDIV_POS                               RBA_REG_LPRCOSC_UL(8)
#define RBA_REG_LPRCOSC_LPRC_CTL_LPRCDIV_LEN                               RBA_REG_LPRCOSC_UL(5)

/* RBA_REG_LPRCOSC_LPRC_CTL_LPRCTRIM (RW) */
#define RBA_REG_LPRCOSC_LPRC_CTL_LPRCTRIM_POS                              RBA_REG_LPRCOSC_UL(16)
#define RBA_REG_LPRCOSC_LPRC_CTL_LPRCTRIM_LEN                              RBA_REG_LPRCOSC_UL(5)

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
