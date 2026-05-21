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

#ifndef RBA_MCHK_IFX_DEV3_H
#define RBA_MCHK_IFX_DEV3_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_MCHK_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module MCHK on TC27xA
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 ID;                                              //[0xF0004008] : Module Identification Register
    volatile uint32 RESERVED0[1];                                    //[0xF000400C...0xF000400F] : reserved space
    volatile uint32 IR0;                                             //[0xF0004010] : Memory Checker Input Register
    volatile uint32 RR0;                                             //[0xF0004014] : Memory Checker Result Register
    volatile uint32 IR1;                                             //[0xF0004018] : Memory Checker Input Register
    volatile uint32 RR1;                                             //[0xF000401C] : Memory Checker Result Register
    volatile uint32 WR;                                              //[0xF0004020] : Memory Checker Write Register
    volatile uint32 CRC[2];                                          //[0xF0004024...0xF0004028] : Memory Checker CRC Register
} rba_Reg_MCHK_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_MCHK_tst MCHK            RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_MCHK_ID_MODREV (r) */
#define RBA_REG_MCHK_ID_MODREV_POS                                         RBA_REG_MCHK_UL(0)
#define RBA_REG_MCHK_ID_MODREV_LEN                                         RBA_REG_MCHK_UL(8)

/* RBA_REG_MCHK_ID_MODTYPE (r) */
#define RBA_REG_MCHK_ID_MODTYPE_POS                                        RBA_REG_MCHK_UL(8)
#define RBA_REG_MCHK_ID_MODTYPE_LEN                                        RBA_REG_MCHK_UL(8)

/* RBA_REG_MCHK_ID_MODNUMBER (r) */
#define RBA_REG_MCHK_ID_MODNUMBER_POS                                      RBA_REG_MCHK_UL(16)
#define RBA_REG_MCHK_ID_MODNUMBER_LEN                                      RBA_REG_MCHK_UL(16)

/* RBA_REG_MCHK_IR0_MCHKIN (w) */
#define RBA_REG_MCHK_IR0_MCHKIN_POS                                        RBA_REG_MCHK_UL(0)
#define RBA_REG_MCHK_IR0_MCHKIN_LEN                                        RBA_REG_MCHK_UL(32)

/* RBA_REG_MCHK_IR1_MCHKIN (w) */
#define RBA_REG_MCHK_IR1_MCHKIN_POS                                        RBA_REG_MCHK_UL(0)
#define RBA_REG_MCHK_IR1_MCHKIN_LEN                                        RBA_REG_MCHK_UL(32)

/* RBA_REG_MCHK_RR0_MCHKR (rwh) */
#define RBA_REG_MCHK_RR0_MCHKR_POS                                         RBA_REG_MCHK_UL(0)
#define RBA_REG_MCHK_RR0_MCHKR_LEN                                         RBA_REG_MCHK_UL(32)

/* RBA_REG_MCHK_RR1_MCHKR (rwh) */
#define RBA_REG_MCHK_RR1_MCHKR_POS                                         RBA_REG_MCHK_UL(0)
#define RBA_REG_MCHK_RR1_MCHKR_LEN                                         RBA_REG_MCHK_UL(32)

/* RBA_REG_MCHK_WR_WO (w) */
#define RBA_REG_MCHK_WR_WO_POS                                             RBA_REG_MCHK_UL(0)
#define RBA_REG_MCHK_WR_WO_LEN                                             RBA_REG_MCHK_UL(32)

/* RBA_REG_MCHK_CRCx_MCHKCRC (rwh) */
#define RBA_REG_MCHK_CRCx_MCHKCRC_POS                                      RBA_REG_MCHK_UL(0)
#define RBA_REG_MCHK_CRCx_MCHKCRC_LEN                                      RBA_REG_MCHK_UL(32)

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
