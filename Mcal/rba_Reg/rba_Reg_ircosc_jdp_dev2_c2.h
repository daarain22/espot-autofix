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

 #ifndef RBA_IRCOSC_JDP_DEV2_C2_H
 #define RBA_IRCOSC_JDP_DEV2_C2_H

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
    volatile uint32 CTL;                                             //[0xFFFB0000] : IRCOSC Control Register
    volatile uint32 NT;                                              //[0xFFFB0004] : IRCOSC Native Trimming Register
    volatile uint32 TT;                                              //[0xFFFB0008] : IRCOSC Temperature Trimming Register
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
#define RBA_REG_IRCOSC_CTL_USER_TRIM_LEN                                   RBA_REG_IRCOSC_UL(5)

/* RBA_REG_IRCOSC_NT_RCTRIM (RO) */
#define RBA_REG_IRCOSC_NT_RCTRIM_POS                                       RBA_REG_IRCOSC_UL(0)
#define RBA_REG_IRCOSC_NT_RCTRIM_LEN                                       RBA_REG_IRCOSC_UL(8)

/* RBA_REG_IRCOSC_NT_TSENS_EN (RO) */
#define RBA_REG_IRCOSC_NT_TSENS_EN_POS                                     RBA_REG_IRCOSC_UL(10)
#define RBA_REG_IRCOSC_NT_TSENS_EN_LEN                                     RBA_REG_IRCOSC_UL(1)

/* RBA_REG_IRCOSC_NT_REG_EN (RO) */
#define RBA_REG_IRCOSC_NT_REG_EN_POS                                       RBA_REG_IRCOSC_UL(11)
#define RBA_REG_IRCOSC_NT_REG_EN_LEN                                       RBA_REG_IRCOSC_UL(1)

/* RBA_REG_IRCOSC_NT_TX_CODE (RO) */
#define RBA_REG_IRCOSC_NT_TX_CODE_POS                                      RBA_REG_IRCOSC_UL(16)
#define RBA_REG_IRCOSC_NT_TX_CODE_LEN                                      RBA_REG_IRCOSC_UL(6)

/* RBA_REG_IRCOSC_NT_FT_CODE (RO) */
#define RBA_REG_IRCOSC_NT_FT_CODE_POS                                      RBA_REG_IRCOSC_UL(24)
#define RBA_REG_IRCOSC_NT_FT_CODE_LEN                                      RBA_REG_IRCOSC_UL(6)

/* RBA_REG_IRCOSC_TT_TSENS_TRIM (RO) */
#define RBA_REG_IRCOSC_TT_TSENS_TRIM_POS                                   RBA_REG_IRCOSC_UL(0)
#define RBA_REG_IRCOSC_TT_TSENS_TRIM_LEN                                   RBA_REG_IRCOSC_UL(6)

/* RBA_REG_IRCOSC_TT_HOT_TRIM (RO) */
#define RBA_REG_IRCOSC_TT_HOT_TRIM_POS                                     RBA_REG_IRCOSC_UL(8)
#define RBA_REG_IRCOSC_TT_HOT_TRIM_LEN                                     RBA_REG_IRCOSC_UL(10)

/* RBA_REG_IRCOSC_TT_COLD_TRIM (RO) */
#define RBA_REG_IRCOSC_TT_COLD_TRIM_POS                                    RBA_REG_IRCOSC_UL(20)
#define RBA_REG_IRCOSC_TT_COLD_TRIM_LEN                                    RBA_REG_IRCOSC_UL(10)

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
