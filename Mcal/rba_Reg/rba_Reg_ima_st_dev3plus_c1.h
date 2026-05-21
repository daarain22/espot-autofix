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

#ifndef RBA_IMA_ST_DEV3PLUS_C1_H
#define RBA_IMA_ST_DEV3PLUS_C1_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_IMA_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module IMA on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 CTRL;                                            //[0xF7F54000] : Control Register
    volatile uint32 ENABLE;                                          //[0xF7F54004] : Enable Access Register
    volatile uint32 STATUS;                                          //[0xF7F54008] : Status Register
    volatile uint32 SLCT;                                            //[0xF7F5400C] : RAM Select Register
    volatile uint32 WRITE_UNLOCK;                                    //[0xF7F54010] : Write Unlock Register
    volatile uint32 READ_UNLOCK;                                     //[0xF7F54014] : Read Unlock Register
    volatile uint32 RESERVED0[5];                                    //[0xF7F54018...0xF7F5402B] : reserved space
    volatile uint32 WRITE_DATA_4;                                    //[0xF7F5402C] : RAM Write Data Register 4
    volatile uint32 WRITE_DATA_3;                                    //[0xF7F54030] : RAM Write Data Register 3
    volatile uint32 WRITE_DATA_2;                                    //[0xF7F54034] : RAM Write Data Register 2
    volatile uint32 WRITE_DATA_1;                                    //[0xF7F54038] : RAM Write Data Register 1
    volatile uint32 WRITE_DATA_0;                                    //[0xF7F5403C] : RAM Write Data Register 0
    volatile uint32 RESERVED1[3];                                    //[0xF7F54040...0xF7F5404B] : reserved space
    volatile uint32 READ_DATA_4;                                     //[0xF7F5404C] : RAM Read Data Register 4
    volatile uint32 READ_DATA_3;                                     //[0xF7F54050] : RAM Read Data Register 3
    volatile uint32 READ_DATA_2;                                     //[0xF7F54054] : RAM Read Data Register 2
    volatile uint32 READ_DATA_1;                                     //[0xF7F54058] : RAM Read Data Register 1
    volatile uint32 READ_DATA_0;                                     //[0xF7F5405C] : RAM Read Data Register 0
} rba_Reg_IMA_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_IMA_tst IMA              RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_IMA_CTRL_READ (RW) */
#define RBA_REG_IMA_CTRL_READ_POS                                          RBA_REG_IMA_UL(0)
#define RBA_REG_IMA_CTRL_READ_LEN                                          RBA_REG_IMA_UL(1)

/* RBA_REG_IMA_ENABLE_EN (WORZ) */
#define RBA_REG_IMA_ENABLE_EN_POS                                          RBA_REG_IMA_UL(0)
#define RBA_REG_IMA_ENABLE_EN_LEN                                          RBA_REG_IMA_UL(1)

/* RBA_REG_IMA_STATUS_READ_LOCK (RO) */
#define RBA_REG_IMA_STATUS_READ_LOCK_POS                                   RBA_REG_IMA_UL(0)
#define RBA_REG_IMA_STATUS_READ_LOCK_LEN                                   RBA_REG_IMA_UL(1)

/* RBA_REG_IMA_STATUS_WRITE_LOCK (RO) */
#define RBA_REG_IMA_STATUS_WRITE_LOCK_POS                                  RBA_REG_IMA_UL(8)
#define RBA_REG_IMA_STATUS_WRITE_LOCK_LEN                                  RBA_REG_IMA_UL(1)

/* RBA_REG_IMA_SLCT_ARRAY_SLCT (RW) */
#define RBA_REG_IMA_SLCT_ARRAY_SLCT_POS                                    RBA_REG_IMA_UL(0)
#define RBA_REG_IMA_SLCT_ARRAY_SLCT_LEN                                    RBA_REG_IMA_UL(6)

/* RBA_REG_IMA_SLCT_ROW_SLCT (RW) */
#define RBA_REG_IMA_SLCT_ROW_SLCT_POS                                      RBA_REG_IMA_UL(16)
#define RBA_REG_IMA_SLCT_ROW_SLCT_LEN                                      RBA_REG_IMA_UL(13)

/* RBA_REG_IMA_WRITE_UNLOCK_WRITE_KEY (RW) */
#define RBA_REG_IMA_WRITE_UNLOCK_WRITE_KEY_POS                             RBA_REG_IMA_UL(0)
#define RBA_REG_IMA_WRITE_UNLOCK_WRITE_KEY_LEN                             RBA_REG_IMA_UL(32)

/* RBA_REG_IMA_READ_UNLOCK_READ_KEY (RW) */
#define RBA_REG_IMA_READ_UNLOCK_READ_KEY_POS                               RBA_REG_IMA_UL(0)
#define RBA_REG_IMA_READ_UNLOCK_READ_KEY_LEN                               RBA_REG_IMA_UL(32)

/* RBA_REG_IMA_WRITE_DATA_4_WRITE_4 (RW) */
#define RBA_REG_IMA_WRITE_DATA_4_WRITE_4_POS                               RBA_REG_IMA_UL(0)
#define RBA_REG_IMA_WRITE_DATA_4_WRITE_4_LEN                               RBA_REG_IMA_UL(32)

/* RBA_REG_IMA_WRITE_DATA_3_WRITE_3 (RW) */
#define RBA_REG_IMA_WRITE_DATA_3_WRITE_3_POS                               RBA_REG_IMA_UL(0)
#define RBA_REG_IMA_WRITE_DATA_3_WRITE_3_LEN                               RBA_REG_IMA_UL(32)

/* RBA_REG_IMA_WRITE_DATA_2_WRITE_2 (RW) */
#define RBA_REG_IMA_WRITE_DATA_2_WRITE_2_POS                               RBA_REG_IMA_UL(0)
#define RBA_REG_IMA_WRITE_DATA_2_WRITE_2_LEN                               RBA_REG_IMA_UL(32)

/* RBA_REG_IMA_WRITE_DATA_1_WRITE_1 (RW) */
#define RBA_REG_IMA_WRITE_DATA_1_WRITE_1_POS                               RBA_REG_IMA_UL(0)
#define RBA_REG_IMA_WRITE_DATA_1_WRITE_1_LEN                               RBA_REG_IMA_UL(32)

/* RBA_REG_IMA_WRITE_DATA_0_WRITE_0 (RW) */
#define RBA_REG_IMA_WRITE_DATA_0_WRITE_0_POS                               RBA_REG_IMA_UL(0)
#define RBA_REG_IMA_WRITE_DATA_0_WRITE_0_LEN                               RBA_REG_IMA_UL(32)

/* RBA_REG_IMA_READ_DATA_4_READ_4 (RO) */
#define RBA_REG_IMA_READ_DATA_4_READ_4_POS                                 RBA_REG_IMA_UL(0)
#define RBA_REG_IMA_READ_DATA_4_READ_4_LEN                                 RBA_REG_IMA_UL(32)

/* RBA_REG_IMA_READ_DATA_3_READ_3 (RO) */
#define RBA_REG_IMA_READ_DATA_3_READ_3_POS                                 RBA_REG_IMA_UL(0)
#define RBA_REG_IMA_READ_DATA_3_READ_3_LEN                                 RBA_REG_IMA_UL(32)

/* RBA_REG_IMA_READ_DATA_2_READ_2 (RO) */
#define RBA_REG_IMA_READ_DATA_2_READ_2_POS                                 RBA_REG_IMA_UL(0)
#define RBA_REG_IMA_READ_DATA_2_READ_2_LEN                                 RBA_REG_IMA_UL(32)

/* RBA_REG_IMA_READ_DATA_1_READ_1 (RO) */
#define RBA_REG_IMA_READ_DATA_1_READ_1_POS                                 RBA_REG_IMA_UL(0)
#define RBA_REG_IMA_READ_DATA_1_READ_1_LEN                                 RBA_REG_IMA_UL(32)

/* RBA_REG_IMA_READ_DATA_0_READ_0 (RO) */
#define RBA_REG_IMA_READ_DATA_0_READ_0_POS                                 RBA_REG_IMA_UL(0)
#define RBA_REG_IMA_READ_DATA_0_READ_0_LEN                                 RBA_REG_IMA_UL(32)

/* Compatibility Macros */

/* RBA_REG_IMA_WRITE_DATA_4_WRITE_N (RW) */
#define RBA_REG_IMA_WRITE_DATA_4_WRITE_N_POS                               RBA_REG_IMA_UL(0)
#define RBA_REG_IMA_WRITE_DATA_4_WRITE_N_LEN                               RBA_REG_IMA_UL(32)

/* RBA_REG_IMA_WRITE_DATA_3_WRITE_N (RW) */
#define RBA_REG_IMA_WRITE_DATA_3_WRITE_N_POS                               RBA_REG_IMA_UL(0)
#define RBA_REG_IMA_WRITE_DATA_3_WRITE_N_LEN                               RBA_REG_IMA_UL(32)

/* RBA_REG_IMA_WRITE_DATA_2_WRITE_N (RW) */
#define RBA_REG_IMA_WRITE_DATA_2_WRITE_N_POS                               RBA_REG_IMA_UL(0)
#define RBA_REG_IMA_WRITE_DATA_2_WRITE_N_LEN                               RBA_REG_IMA_UL(32)

/* RBA_REG_IMA_WRITE_DATA_1_WRITE_N (RW) */
#define RBA_REG_IMA_WRITE_DATA_1_WRITE_N_POS                               RBA_REG_IMA_UL(0)
#define RBA_REG_IMA_WRITE_DATA_1_WRITE_N_LEN                               RBA_REG_IMA_UL(32)

/* RBA_REG_IMA_WRITE_DATA_0_WRITE_N (RW) */
#define RBA_REG_IMA_WRITE_DATA_0_WRITE_N_POS                               RBA_REG_IMA_UL(0)
#define RBA_REG_IMA_WRITE_DATA_0_WRITE_N_LEN                               RBA_REG_IMA_UL(32)

/* RBA_REG_IMA_READ_DATA_4_READ_N (RO) */
#define RBA_REG_IMA_READ_DATA_4_READ_N_POS                                 RBA_REG_IMA_UL(0)
#define RBA_REG_IMA_READ_DATA_4_READ_N_LEN                                 RBA_REG_IMA_UL(32)

/* RBA_REG_IMA_READ_DATA_3_READ_N (RO) */
#define RBA_REG_IMA_READ_DATA_3_READ_N_POS                                 RBA_REG_IMA_UL(0)
#define RBA_REG_IMA_READ_DATA_3_READ_N_LEN                                 RBA_REG_IMA_UL(32)

/* RBA_REG_IMA_READ_DATA_2_READ_N (RO) */
#define RBA_REG_IMA_READ_DATA_2_READ_N_POS                                 RBA_REG_IMA_UL(0)
#define RBA_REG_IMA_READ_DATA_2_READ_N_LEN                                 RBA_REG_IMA_UL(32)

/* RBA_REG_IMA_READ_DATA_1_READ_N (RO) */
#define RBA_REG_IMA_READ_DATA_1_READ_N_POS                                 RBA_REG_IMA_UL(0)
#define RBA_REG_IMA_READ_DATA_1_READ_N_LEN                                 RBA_REG_IMA_UL(32)

/* RBA_REG_IMA_READ_DATA_0_READ_N (RO) */
#define RBA_REG_IMA_READ_DATA_0_READ_N_POS                                 RBA_REG_IMA_UL(0)
#define RBA_REG_IMA_READ_DATA_0_READ_N_LEN                                 RBA_REG_IMA_UL(32)

/*Compatibility Macros */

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
