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

#ifndef RBA_PMU_IFX_DEV4B_H
#define RBA_PMU_IFX_DEV4B_H

#include "rba_Reg_attrb.h"

/*ul suffix in C context */
#define RBA_REG_PMU_UL(x) x##UL

/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module PMU on IFX_DEV4B
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 ID;                                              // [0xF8000508] : PMU0 Identification Register
} rba_Reg_PMU_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_PMU_tst PMU              RBA_REG_ATTR_MEM_BSS_SECTION;

/*
 ***************************************************************************************************
 * Definitions of bits and bitfields.
 * Each bit(field) is defined by its position and length.
 *
 * Example:
 *                       /- length -\
 *           0000 0000 00xx xxxx xxxx 0000 0000 0000
 *           |                      ^              |
 *      Bit 31                      |              Bit 0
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

/* RBA_REG_PMU_ID_MOD_NUMBER (r) */
#define RBA_REG_PMU_ID_MODNUMBER_POS                                       RBA_REG_PMU_UL(16)
#define RBA_REG_PMU_ID_MODNUMBER_LEN                                       RBA_REG_PMU_UL(16)

/* RBA_REG_PMU_ID_MOD_REV (r) */
#define RBA_REG_PMU_ID_MODREV_POS                                          RBA_REG_PMU_UL(0)
#define RBA_REG_PMU_ID_MODREV_LEN                                          RBA_REG_PMU_UL(8)

/* RBA_REG_PMU_ID_MOD_TYPE (r) */
#define RBA_REG_PMU_ID_MODTYPE_POS                                         RBA_REG_PMU_UL(8)
#define RBA_REG_PMU_ID_MODTYPE_LEN                                         RBA_REG_PMU_UL(8)

/* RBA_REG_PMU0_ID_MOD_NUMBER (r) */
#define RBA_REG_PMU0_ID_MODNUMBER_POS                                      RBA_REG_PMU_UL(16)
#define RBA_REG_PMU0_ID_MODNUMBER_LEN                                      RBA_REG_PMU_UL(16)

/* RBA_REG_PMU0_ID_MOD_REV (r) */
#define RBA_REG_PMU0_ID_MODREV_POS                                         RBA_REG_PMU_UL(0)
#define RBA_REG_PMU0_ID_MODREV_LEN                                         RBA_REG_PMU_UL(8)

/* RBA_REG_PMU0_ID_MOD_TYPE (r) */
#define RBA_REG_PMU0_ID_MODTYPE_POS                                        RBA_REG_PMU_UL(8)
#define RBA_REG_PMU0_ID_MODTYPE_LEN                                        RBA_REG_PMU_UL(8)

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
