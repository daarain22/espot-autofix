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

 #ifndef RBA_DWPU_JDP_DEV4_C2_H
 #define RBA_DWPU_JDP_DEV4_C2_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_DWPU_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module DWPU on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 TRC_CTRL;                                        //[0xC80C000] : Tag RAM Control
    volatile uint32 TRC_ADR;                                         //[0xC80C004] : Tag RAM Configuration Address
    volatile uint32 TRC_DATA;                                        //[0xC80C008] : Tag RAM Configuration Data
} rba_Reg_DWPU_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_DWPU_tst DWPU            RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_DWPU_TRC_CTRL_CMD (RW) */
#define RBA_REG_DWPU_TRC_CTRL_CMD_POS                                      RBA_REG_DWPU_UL(0)
#define RBA_REG_DWPU_TRC_CTRL_CMD_LEN                                      RBA_REG_DWPU_UL(2)

/* RBA_REG_DWPU_TRC_CTRL_BAE (RW) */
#define RBA_REG_DWPU_TRC_CTRL_BAE_POS                                      RBA_REG_DWPU_UL(2)
#define RBA_REG_DWPU_TRC_CTRL_BAE_LEN                                      RBA_REG_DWPU_UL(1)

/* RBA_REG_DWPU_TRC_CTRL_DSM (RW) */
#define RBA_REG_DWPU_TRC_CTRL_DSM_POS                                      RBA_REG_DWPU_UL(4)
#define RBA_REG_DWPU_TRC_CTRL_DSM_LEN                                      RBA_REG_DWPU_UL(3)

/* RBA_REG_DWPU_TRC_CTRL_INV (W1C) */
#define RBA_REG_DWPU_TRC_CTRL_INV_POS                                      RBA_REG_DWPU_UL(8)
#define RBA_REG_DWPU_TRC_CTRL_INV_LEN                                      RBA_REG_DWPU_UL(1)

/* RBA_REG_DWPU_TRC_CTRL_PROG (RO) */
#define RBA_REG_DWPU_TRC_CTRL_PROG_POS                                     RBA_REG_DWPU_UL(9)
#define RBA_REG_DWPU_TRC_CTRL_PROG_LEN                                     RBA_REG_DWPU_UL(1)

/* RBA_REG_DWPU_TRC_CTRL_EXC (W1C) */
#define RBA_REG_DWPU_TRC_CTRL_EXC_POS                                      RBA_REG_DWPU_UL(10)
#define RBA_REG_DWPU_TRC_CTRL_EXC_LEN                                      RBA_REG_DWPU_UL(1)

/* RBA_REG_DWPU_TRC_CTRL_BAL (RW) */
#define RBA_REG_DWPU_TRC_CTRL_BAL_POS                                      RBA_REG_DWPU_UL(16)
#define RBA_REG_DWPU_TRC_CTRL_BAL_LEN                                      RBA_REG_DWPU_UL(12)

/* RBA_REG_DWPU_TRC_ADR_ADDR (RW) */
#define RBA_REG_DWPU_TRC_ADR_ADDR_POS                                      RBA_REG_DWPU_UL(3)
#define RBA_REG_DWPU_TRC_ADR_ADDR_LEN                                      RBA_REG_DWPU_UL(29)

/* RBA_REG_DWPU_TRC_DATA_DATA (RW) */
#define RBA_REG_DWPU_TRC_DATA_DATA_POS                                     RBA_REG_DWPU_UL(0)
#define RBA_REG_DWPU_TRC_DATA_DATA_LEN                                     RBA_REG_DWPU_UL(32)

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
