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

 #ifndef RBA_CIFLDS_IFX_DEV4B_H
 #define RBA_CIFLDS_IFX_DEV4B_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_CIFLDS_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module CIFLDS on TC29x
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 CTRL;                                            //[0xF00E4500] : Linear Downscaler Control Register
    volatile uint32 FAC;                                             //[0xF00E4504] : Linear Downscaler Factor Register
} rba_Reg_CIFLDS_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_CIFLDS_tst CIFLDS        RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_CIFLDS_CTRL_LDS_V_EN (RW) */
#define RBA_REG_CIFLDS_CTRL_LDS_V_EN_POS                                   RBA_REG_CIFLDS_UL(0)
#define RBA_REG_CIFLDS_CTRL_LDS_V_EN_LEN                                   RBA_REG_CIFLDS_UL(1)

/* RBA_REG_CIFLDS_CTRL_LDS_H_EN (RW) */
#define RBA_REG_CIFLDS_CTRL_LDS_H_EN_POS                                   RBA_REG_CIFLDS_UL(1)
#define RBA_REG_CIFLDS_CTRL_LDS_H_EN_LEN                                   RBA_REG_CIFLDS_UL(1)

/* RBA_REG_CIFLDS_CTRL_LDS_V_MODE (RW) */
#define RBA_REG_CIFLDS_CTRL_LDS_V_MODE_POS                                 RBA_REG_CIFLDS_UL(4)
#define RBA_REG_CIFLDS_CTRL_LDS_V_MODE_LEN                                 RBA_REG_CIFLDS_UL(2)

/* RBA_REG_CIFLDS_CTRL_LDS_H_MODE (RW) */
#define RBA_REG_CIFLDS_CTRL_LDS_H_MODE_POS                                 RBA_REG_CIFLDS_UL(8)
#define RBA_REG_CIFLDS_CTRL_LDS_H_MODE_LEN                                 RBA_REG_CIFLDS_UL(2)

/* RBA_REG_CIFLDS_FAC_LDS_V_FAC (RW) */
#define RBA_REG_CIFLDS_FAC_LDS_V_FAC_POS                                   RBA_REG_CIFLDS_UL(0)
#define RBA_REG_CIFLDS_FAC_LDS_V_FAC_LEN                                   RBA_REG_CIFLDS_UL(8)

/* RBA_REG_CIFLDS_FAC_LDS_H_FAC (RW) */
#define RBA_REG_CIFLDS_FAC_LDS_H_FAC_POS                                   RBA_REG_CIFLDS_UL(16)
#define RBA_REG_CIFLDS_FAC_LDS_H_FAC_LEN                                   RBA_REG_CIFLDS_UL(8)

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
