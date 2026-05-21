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

#ifndef RBA_IMA_JDP_DEV3_H
#define RBA_IMA_JDP_DEV3_H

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
    volatile uint32 CTRL;                                            //[0xFFF54000] : IMA Control Register
    volatile uint32 ENABLE;                                          //[0xFFF54004] : IMA Enable Access
    volatile uint32 STATUS;                                          //[0xFFF54008] : IMA Status Register
    volatile uint32 SLCT;                                            //[0xFFF5400C] : IMA RAM Select Register
    volatile uint32 WRITE_UNLOCK;                                    //[0xFFF54010] : IMA Write Unlock
    volatile uint32 READ_UNLOCK;                                     //[0xFFF54014] : IMA Read Unlock Register
    volatile uint32 RESERVED0[5];                                    //[0xFFF54018...0xFFF5402B] : reserved space
    volatile uint32 WRITE_DATA_4;                                    //[0xFFF5402C] : IMA RAM Write Data Register n
    volatile uint32 WRITE_DATA_3;                                    //[0xFFF54030] : IMA RAM Write Data Register n
    volatile uint32 WRITE_DATA_2;                                    //[0xFFF54034] : IMA RAM Write Data Register n
    volatile uint32 WRITE_DATA_1;                                    //[0xFFF54038] : IMA RAM Write Data Register n
    volatile uint32 WRITE_DATA_0;                                    //[0xFFF5403C] : IMA RAM Write Data Register n
    volatile uint32 RESERVED1[3];                                    //[0xFFF54040...0xFFF5404B] : reserved space
    volatile uint32 READ_DATA_4;                                     //[0xFFF5404C] : IMA RAM Read Data Register n
    volatile uint32 READ_DATA_3;                                     //[0xFFF54050] : IMA RAM Read Data Register n
    volatile uint32 READ_DATA_2;                                     //[0xFFF54054] : IMA RAM Read Data Register n
    volatile uint32 READ_DATA_1;                                     //[0xFFF54058] : IMA RAM Read Data Register n
    volatile uint32 READ_DATA_0;                                     //[0xFFF5405C] : IMA RAM Read Data Register n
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

/* RBA_REG_IMA_CTRL_INC (RW) */
#define RBA_REG_IMA_CTRL_INC_POS                                           RBA_REG_IMA_UL(31)
#define RBA_REG_IMA_CTRL_INC_LEN                                           RBA_REG_IMA_UL(1)

/* RBA_REG_IMA_ENABLE_EN (RW) */
#define RBA_REG_IMA_ENABLE_EN_POS                                          RBA_REG_IMA_UL(0)
#define RBA_REG_IMA_ENABLE_EN_LEN                                          RBA_REG_IMA_UL(1)

/* RBA_REG_IMA_STATUS_READ_LOCK (RO) */
#define RBA_REG_IMA_STATUS_READ_LOCK_POS                                   RBA_REG_IMA_UL(0)
#define RBA_REG_IMA_STATUS_READ_LOCK_LEN                                   RBA_REG_IMA_UL(1)

/* RBA_REG_IMA_STATUS_WRITE_LOCK (RO) */
#define RBA_REG_IMA_STATUS_WRITE_LOCK_POS                                  RBA_REG_IMA_UL(8)
#define RBA_REG_IMA_STATUS_WRITE_LOCK_LEN                                  RBA_REG_IMA_UL(1)

/* RBA_REG_IMA_STATUS_LOCK_TIMER (RO) */
#define RBA_REG_IMA_STATUS_LOCK_TIMER_POS                                  RBA_REG_IMA_UL(16)
#define RBA_REG_IMA_STATUS_LOCK_TIMER_LEN                                  RBA_REG_IMA_UL(14)

/* RBA_REG_IMA_SLCT_ADDR (RW) */
#define RBA_REG_IMA_SLCT_ADDR_POS                                          RBA_REG_IMA_UL(0)
#define RBA_REG_IMA_SLCT_ADDR_LEN                                          RBA_REG_IMA_UL(32)

/* RBA_REG_IMA_WRITE_UNLOCK_WRITE_KEY (RO) */
#define RBA_REG_IMA_WRITE_UNLOCK_WRITE_KEY_POS                             RBA_REG_IMA_UL(0)
#define RBA_REG_IMA_WRITE_UNLOCK_WRITE_KEY_LEN                             RBA_REG_IMA_UL(32)

/* RBA_REG_IMA_READ_UNLOCK_READ_KEY (RO) */
#define RBA_REG_IMA_READ_UNLOCK_READ_KEY_POS                               RBA_REG_IMA_UL(0)
#define RBA_REG_IMA_READ_UNLOCK_READ_KEY_LEN                               RBA_REG_IMA_UL(32)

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
