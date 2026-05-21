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

#ifndef RBA_DTS_ST_DEV3PLUS_C1_H
#define RBA_DTS_ST_DEV3PLUS_C1_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_DTS_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module DTS on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 ENABLE;                                          //[0xF7F38000] : Output Enable Register
    volatile uint32 STARTUP;                                         //[0xF7F38004] : Startup Register
    volatile uint32 SEMAPHORE;                                       //[0xF7F38008] : Semaphore Register
    volatile uint32 SEMAPHORE_B;                                     //[0xF7F3800C] : Semaphore Extension
} rba_Reg_DTS_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_DTS_tst DTS              RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_DTS_ENABLE_DTS_EN (RW) */
#define RBA_REG_DTS_ENABLE_DTS_EN_POS                                      RBA_REG_DTS_UL(0)
#define RBA_REG_DTS_ENABLE_DTS_EN_LEN                                      RBA_REG_DTS_UL(1)

/* RBA_REG_DTS_ENABLE_DTS_EN_B (RW) */
#define RBA_REG_DTS_ENABLE_DTS_EN_B_POS                                    RBA_REG_DTS_UL(1)
#define RBA_REG_DTS_ENABLE_DTS_EN_B_LEN                                    RBA_REG_DTS_UL(1)

/* RBA_REG_DTS_STARTUP_AD (RW) */
#define RBA_REG_DTS_STARTUP_AD_POS                                         RBA_REG_DTS_UL(0)
#define RBA_REG_DTS_STARTUP_AD_LEN                                         RBA_REG_DTS_UL(32)

/* RBA_REG_DTS_SEMAPHORE_ST (RW) */
#define RBA_REG_DTS_SEMAPHORE_ST_POS                                       RBA_REG_DTS_UL(0)
#define RBA_REG_DTS_SEMAPHORE_ST_LEN                                       RBA_REG_DTS_UL(32)

/* RBA_REG_DTS_SEMAPHORE_B_ST_B (RW) */
#define RBA_REG_DTS_SEMAPHORE_B_ST_B_POS                                   RBA_REG_DTS_UL(0)
#define RBA_REG_DTS_SEMAPHORE_B_ST_B_LEN                                   RBA_REG_DTS_UL(32)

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
