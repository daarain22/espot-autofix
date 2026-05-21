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

#ifndef RBA_SCR_IFX_DEV2B_H
#define RBA_SCR_IFX_DEV2B_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_SCR_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module SCR on TC26x
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint8 DATA0_CTRL;                                       //[0xB0] : Data0 Control Register
    volatile uint8 DATA1_CTRL;                                       //[0xB1] : Data1 Control Register
    volatile uint8 DATA2_CTRL;                                       //[0xB2] : Data2 Control Register
    volatile uint8 DATA3_CTRL;                                       //[0xB3] : Data3 Control Register
    volatile uint8 DATA4_CTRL;                                       //[0xB4] : Data4 Control Register
    volatile uint8 DATA5_CTRL;                                       //[0xB5] : Data5 Control Register
    volatile uint8 DATA6_CTRL;                                       //[0xB6] : Data6 Control Register
    volatile uint8 DATA7_CTRL;                                       //[0xB7] : Data7 Control Register
    volatile uint8 RESERVED0[17];                                    //[0xB8...0xC8] : reserved space
    volatile uint8 WCAN_PAGE;                                        //[0xC9] : Page Register for WCAN
} rba_Reg_SCR_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_SCR_tst SCR              RBA_REG_ATTR_MEM_ZBSS_SECTION;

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

/* RBA_REG_SCR_DATA0_CTRL_DATA (RW) */
#define RBA_REG_SCR_DATA0_CTRL_DATA_POS                                    RBA_REG_SCR_UL(0)
#define RBA_REG_SCR_DATA0_CTRL_DATA_LEN                                    RBA_REG_SCR_UL(8)

/* RBA_REG_SCR_DATA1_CTRL_DATA (RW) */
#define RBA_REG_SCR_DATA1_CTRL_DATA_POS                                    RBA_REG_SCR_UL(0)
#define RBA_REG_SCR_DATA1_CTRL_DATA_LEN                                    RBA_REG_SCR_UL(8)

/* RBA_REG_SCR_DATA2_CTRL_DATA (RW) */
#define RBA_REG_SCR_DATA2_CTRL_DATA_POS                                    RBA_REG_SCR_UL(0)
#define RBA_REG_SCR_DATA2_CTRL_DATA_LEN                                    RBA_REG_SCR_UL(8)

/* RBA_REG_SCR_DATA3_CTRL_DATA (RW) */
#define RBA_REG_SCR_DATA3_CTRL_DATA_POS                                    RBA_REG_SCR_UL(0)
#define RBA_REG_SCR_DATA3_CTRL_DATA_LEN                                    RBA_REG_SCR_UL(8)

/* RBA_REG_SCR_DATA4_CTRL_DATA (RW) */
#define RBA_REG_SCR_DATA4_CTRL_DATA_POS                                    RBA_REG_SCR_UL(0)
#define RBA_REG_SCR_DATA4_CTRL_DATA_LEN                                    RBA_REG_SCR_UL(8)

/* RBA_REG_SCR_DATA5_CTRL_DATA (RW) */
#define RBA_REG_SCR_DATA5_CTRL_DATA_POS                                    RBA_REG_SCR_UL(0)
#define RBA_REG_SCR_DATA5_CTRL_DATA_LEN                                    RBA_REG_SCR_UL(8)

/* RBA_REG_SCR_DATA6_CTRL_DATA (RW) */
#define RBA_REG_SCR_DATA6_CTRL_DATA_POS                                    RBA_REG_SCR_UL(0)
#define RBA_REG_SCR_DATA6_CTRL_DATA_LEN                                    RBA_REG_SCR_UL(8)

/* RBA_REG_SCR_DATA7_CTRL_DATA (RW) */
#define RBA_REG_SCR_DATA7_CTRL_DATA_POS                                    RBA_REG_SCR_UL(0)
#define RBA_REG_SCR_DATA7_CTRL_DATA_LEN                                    RBA_REG_SCR_UL(8)

/* RBA_REG_SCR_WCAN_PAGE_PAGE (RW) */
#define RBA_REG_SCR_WCAN_PAGE_PAGE_POS                                     RBA_REG_SCR_UL(0)
#define RBA_REG_SCR_WCAN_PAGE_PAGE_LEN                                     RBA_REG_SCR_UL(3)

/* RBA_REG_SCR_WCAN_PAGE_STNR (W) */
#define RBA_REG_SCR_WCAN_PAGE_STNR_POS                                     RBA_REG_SCR_UL(4)
#define RBA_REG_SCR_WCAN_PAGE_STNR_LEN                                     RBA_REG_SCR_UL(2)

/* RBA_REG_SCR_WCAN_PAGE_OP (W) */
#define RBA_REG_SCR_WCAN_PAGE_OP_POS                                       RBA_REG_SCR_UL(6)
#define RBA_REG_SCR_WCAN_PAGE_OP_LEN                                       RBA_REG_SCR_UL(2)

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
