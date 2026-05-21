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

#ifndef RBA_SEMA42_ST_DEV3PLUS_C1_H
#define RBA_SEMA42_ST_DEV3PLUS_C1_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_SEMA42_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module SEMA42 on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint8 GATE[16];                                         //[0xFC03C000...0xFC03C00F] : Gate Register
    volatile uint8 RESERVED0[48];                                    //[0xFC03C010...0xFC03C03F] : reserved space
    volatile uint16 RSTGT_W;                                         //[0xFC03C040] : Reset Gate Write
    volatile uint16 RSTGT_R;                                         //[0xFC03C042] : Reset Gate Read
} rba_Reg_SEMA42_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_SEMA42_tst SEMA42        RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_SEMA42_GATEx_GTFSM (RW) */
#define RBA_REG_SEMA42_GATEx_GTFSM_POS                                     RBA_REG_SEMA42_UL(0)
#define RBA_REG_SEMA42_GATEx_GTFSM_LEN                                     RBA_REG_SEMA42_UL(4)

/* RBA_REG_SEMA42_RSTGT_W_RSTGTN (RW) */
#define RBA_REG_SEMA42_RSTGT_W_RSTGTN_POS                                  RBA_REG_SEMA42_UL(0)
#define RBA_REG_SEMA42_RSTGT_W_RSTGTN_LEN                                  RBA_REG_SEMA42_UL(8)

/* RBA_REG_SEMA42_RSTGT_W_RSTGDP (WORZ) */
#define RBA_REG_SEMA42_RSTGT_W_RSTGDP_POS                                  RBA_REG_SEMA42_UL(8)
#define RBA_REG_SEMA42_RSTGT_W_RSTGDP_LEN                                  RBA_REG_SEMA42_UL(8)

/* RBA_REG_SEMA42_RSTGT_R_RSTGTN (RW) */
#define RBA_REG_SEMA42_RSTGT_R_RSTGTN_POS                                  RBA_REG_SEMA42_UL(0)
#define RBA_REG_SEMA42_RSTGT_R_RSTGTN_LEN                                  RBA_REG_SEMA42_UL(8)

/* RBA_REG_SEMA42_RSTGT_R_RSTGMS (RO) */
#define RBA_REG_SEMA42_RSTGT_R_RSTGMS_POS                                  RBA_REG_SEMA42_UL(8)
#define RBA_REG_SEMA42_RSTGT_R_RSTGMS_LEN                                  RBA_REG_SEMA42_UL(4)

/* RBA_REG_SEMA42_RSTGT_R_RSTGSM (RO) */
#define RBA_REG_SEMA42_RSTGT_R_RSTGSM_POS                                  RBA_REG_SEMA42_UL(12)
#define RBA_REG_SEMA42_RSTGT_R_RSTGSM_LEN                                  RBA_REG_SEMA42_UL(2)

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
