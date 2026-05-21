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

 #ifndef RBA_MMU_IFX_DEV3D_H
 #define RBA_MMU_IFX_DEV3D_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_MMU_UL(x) x##UL

/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module MMU on TC27x-D-C
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* This defines can only be used with _mtcr() _mfcr(). They are NOT usable with __mtcr __mfcr */
#define RBA_REG_MMU_TASK_ASI_MXCR_OFFSET        0x8004

#if 0
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 TASK_ASI;                                        // [0xF8818004] : Task Address Space Identifier Register
} rba_Reg_MMU_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_MMU_tst MMU0             RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_MMU_tst MMU1             RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_MMU_tst MMU2             RBA_REG_ATTR_MEM_BSS_SECTION;

#endif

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

/* RBA_REG_MMU_ID_MOD_NUMBER (r) */
#define RBA_REG_MMU_ID_MODNUMBER_POS                                       RBA_REG_MMU_UL(16)
#define RBA_REG_MMU_ID_MODNUMBER_LEN                                       RBA_REG_MMU_UL(16)

/* RBA_REG_MMU_ID_MOD_REV (r) */
#define RBA_REG_MMU_ID_MODREV_POS                                          RBA_REG_MMU_UL(0)
#define RBA_REG_MMU_ID_MODREV_LEN                                          RBA_REG_MMU_UL(8)

/* RBA_REG_MMU_ID_MOD_TYPE (r) */
#define RBA_REG_MMU_ID_MODTYPE_POS                                         RBA_REG_MMU_UL(8)
#define RBA_REG_MMU_ID_MODTYPE_LEN                                         RBA_REG_MMU_UL(8)

/* RBA_REG_MMU_TASK_ASI_ASI (rw) */
#define RBA_REG_MMU_TASK_ASI_ASI_POS                                       RBA_REG_MMU_UL(0)
#define RBA_REG_MMU_TASK_ASI_ASI_LEN                                       RBA_REG_MMU_UL(5)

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
