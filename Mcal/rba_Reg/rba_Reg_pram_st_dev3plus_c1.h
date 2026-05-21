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

#ifndef RBA_PRAM_ST_DEV3PLUS_C1_H
#define RBA_PRAM_ST_DEV3PLUS_C1_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_PRAM_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module PRAM on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 PRCR1;                                           //[0xFC020000] : Platform RAM Configuration Register 1
} rba_Reg_PRAM_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_PRAM_tst PRAM            RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_PRAM_tst PRAM0           RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_PRAM_tst PRAM1           RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_PRAM_tst PRAM2           RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_PRAM_tst PRAM3           RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_PRAM_PRCR1_FT_DIS (RW) */
#define RBA_REG_PRAM_PRCR1_FT_DIS_POS                                      RBA_REG_PRAM_UL(0)
#define RBA_REG_PRAM_PRCR1_FT_DIS_LEN                                      RBA_REG_PRAM_UL(1)

/* RBA_REG_PRAM_PRCR1_P0_RB_DIS (RW) */
#define RBA_REG_PRAM_PRCR1_P0_RB_DIS_POS                                   RBA_REG_PRAM_UL(4)
#define RBA_REG_PRAM_PRCR1_P0_RB_DIS_LEN                                   RBA_REG_PRAM_UL(1)

/* RBA_REG_PRAM_PRCR1_P1_RB_DIS (RW) */
#define RBA_REG_PRAM_PRCR1_P1_RB_DIS_POS                                   RBA_REG_PRAM_UL(5)
#define RBA_REG_PRAM_PRCR1_P1_RB_DIS_LEN                                   RBA_REG_PRAM_UL(1)

/* RBA_REG_PRAM_PRCR1_P0_BO_DIS (RW) */
#define RBA_REG_PRAM_PRCR1_P0_BO_DIS_POS                                   RBA_REG_PRAM_UL(6)
#define RBA_REG_PRAM_PRCR1_P0_BO_DIS_LEN                                   RBA_REG_PRAM_UL(1)

/* RBA_REG_PRAM_PRCR1_P1_BO_DIS (RW) */
#define RBA_REG_PRAM_PRCR1_P1_BO_DIS_POS                                   RBA_REG_PRAM_UL(7)
#define RBA_REG_PRAM_PRCR1_P1_BO_DIS_LEN                                   RBA_REG_PRAM_UL(1)

/* RBA_REG_PRAM_PRCR1_PRI (RW) */
#define RBA_REG_PRAM_PRCR1_PRI_POS                                         RBA_REG_PRAM_UL(8)
#define RBA_REG_PRAM_PRCR1_PRI_LEN                                         RBA_REG_PRAM_UL(2)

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
