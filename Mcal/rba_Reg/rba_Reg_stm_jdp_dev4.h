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

#ifndef RBA_STM_JDP_DEV4_H
#define RBA_STM_JDP_DEV4_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_STM_UL(x) x##UL

typedef struct
{
    volatile uint32 CCR;                                             //[0xFC06C010] : STM Channel Control Register
    volatile uint32 CIR;                                             //[0xFC06C014] : STM Channel Interrupt Register
    volatile uint32 CMP;                                             //[0xFC06C018] : STM Channel Compare Register
    volatile uint32 RESERVED0[1];
} rba_Reg_STM_Channel_tst;

/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module STM on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 CR;                                              //[0xFC06C000] : STM Control Register
    volatile uint32 CNT;                                             //[0xFC06C004] : STM Counter Value
    volatile uint32 RESERVED0[2];                                    //[0xFC06C008...0xFC06C00F] : reserved space
    rba_Reg_STM_Channel_tst        CHANNEL[4];
} rba_Reg_STM_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */

extern rba_Reg_STM_tst STM_0            RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_STM_tst STM_2            RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_STM_tst STM_1            RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_STM_CR_TEN (RW) */
#define RBA_REG_STM_CR_TEN_POS                                             RBA_REG_STM_UL(0)
#define RBA_REG_STM_CR_TEN_LEN                                             RBA_REG_STM_UL(1)

/* RBA_REG_STM_CR_FRZ (RW) */
#define RBA_REG_STM_CR_FRZ_POS                                             RBA_REG_STM_UL(1)
#define RBA_REG_STM_CR_FRZ_LEN                                             RBA_REG_STM_UL(1)

/* RBA_REG_STM_CR_CPS (RW) */
#define RBA_REG_STM_CR_CPS_POS                                             RBA_REG_STM_UL(8)
#define RBA_REG_STM_CR_CPS_LEN                                             RBA_REG_STM_UL(8)

/* RBA_REG_STM_CNT_CNT (RW) */
#define RBA_REG_STM_CNT_CNT_POS                                            RBA_REG_STM_UL(0)
#define RBA_REG_STM_CNT_CNT_LEN                                            RBA_REG_STM_UL(32)

/* RBA_REG_STM_CCRx_CEN (RW) */
#define RBA_REG_STM_CCRx_CEN_POS                                           RBA_REG_STM_UL(0)
#define RBA_REG_STM_CCRx_CEN_LEN                                           RBA_REG_STM_UL(1)

/* RBA_REG_STM_CIRx_CIF (RW) */
#define RBA_REG_STM_CIRx_CIF_POS                                           RBA_REG_STM_UL(0)
#define RBA_REG_STM_CIRx_CIF_LEN                                           RBA_REG_STM_UL(1)

/* RBA_REG_STM_CMPx_CMP (RW) */
#define RBA_REG_STM_CMPx_CMP_POS                                           RBA_REG_STM_UL(0)
#define RBA_REG_STM_CMPx_CMP_LEN                                           RBA_REG_STM_UL(32)

/* RBA_REG_STM_0_CR_TEN (RW) */
#define RBA_REG_STM_0_CR_TEN_POS                                           RBA_REG_STM_UL(0)
#define RBA_REG_STM_0_CR_TEN_LEN                                           RBA_REG_STM_UL(1)

/* RBA_REG_STM_0_CR_FRZ (RW) */
#define RBA_REG_STM_0_CR_FRZ_POS                                           RBA_REG_STM_UL(1)
#define RBA_REG_STM_0_CR_FRZ_LEN                                           RBA_REG_STM_UL(1)

/* RBA_REG_STM_0_CR_CPS (RW) */
#define RBA_REG_STM_0_CR_CPS_POS                                           RBA_REG_STM_UL(8)
#define RBA_REG_STM_0_CR_CPS_LEN                                           RBA_REG_STM_UL(8)

/* RBA_REG_STM_0_CNT_CNT (RW) */
#define RBA_REG_STM_0_CNT_CNT_POS                                          RBA_REG_STM_UL(0)
#define RBA_REG_STM_0_CNT_CNT_LEN                                          RBA_REG_STM_UL(32)

/* RBA_REG_STM_0_CCRx_CEN (RW) */
#define RBA_REG_STM_0_CCRx_CEN_POS                                         RBA_REG_STM_UL(0)
#define RBA_REG_STM_0_CCRx_CEN_LEN                                         RBA_REG_STM_UL(1)

/* RBA_REG_STM_0_CIRx_CIF (RW) */
#define RBA_REG_STM_0_CIRx_CIF_POS                                         RBA_REG_STM_UL(0)
#define RBA_REG_STM_0_CIRx_CIF_LEN                                         RBA_REG_STM_UL(1)

/* RBA_REG_STM_0_CMPx_CMP (RW) */
#define RBA_REG_STM_0_CMPx_CMP_POS                                         RBA_REG_STM_UL(0)
#define RBA_REG_STM_0_CMPx_CMP_LEN                                         RBA_REG_STM_UL(32)

/* RBA_REG_STM_2_CR_TEN (RW) */
#define RBA_REG_STM_2_CR_TEN_POS                                           RBA_REG_STM_UL(0)
#define RBA_REG_STM_2_CR_TEN_LEN                                           RBA_REG_STM_UL(1)

/* RBA_REG_STM_2_CR_FRZ (RW) */
#define RBA_REG_STM_2_CR_FRZ_POS                                           RBA_REG_STM_UL(1)
#define RBA_REG_STM_2_CR_FRZ_LEN                                           RBA_REG_STM_UL(1)

/* RBA_REG_STM_2_CR_CPS (RW) */
#define RBA_REG_STM_2_CR_CPS_POS                                           RBA_REG_STM_UL(8)
#define RBA_REG_STM_2_CR_CPS_LEN                                           RBA_REG_STM_UL(8)

/* RBA_REG_STM_2_CNT_CNT (RW) */
#define RBA_REG_STM_2_CNT_CNT_POS                                          RBA_REG_STM_UL(0)
#define RBA_REG_STM_2_CNT_CNT_LEN                                          RBA_REG_STM_UL(32)

/* RBA_REG_STM_2_CCRx_CEN (RW) */
#define RBA_REG_STM_2_CCRx_CEN_POS                                         RBA_REG_STM_UL(0)
#define RBA_REG_STM_2_CCRx_CEN_LEN                                         RBA_REG_STM_UL(1)

/* RBA_REG_STM_2_CIRx_CIF (RW) */
#define RBA_REG_STM_2_CIRx_CIF_POS                                         RBA_REG_STM_UL(0)
#define RBA_REG_STM_2_CIRx_CIF_LEN                                         RBA_REG_STM_UL(1)

/* RBA_REG_STM_2_CMPx_CMP (RW) */
#define RBA_REG_STM_2_CMPx_CMP_POS                                         RBA_REG_STM_UL(0)
#define RBA_REG_STM_2_CMPx_CMP_LEN                                         RBA_REG_STM_UL(32)

/* RBA_REG_STM_1_CR_TEN (RW) */
#define RBA_REG_STM_1_CR_TEN_POS                                           RBA_REG_STM_UL(0)
#define RBA_REG_STM_1_CR_TEN_LEN                                           RBA_REG_STM_UL(1)

/* RBA_REG_STM_1_CR_FRZ (RW) */
#define RBA_REG_STM_1_CR_FRZ_POS                                           RBA_REG_STM_UL(1)
#define RBA_REG_STM_1_CR_FRZ_LEN                                           RBA_REG_STM_UL(1)

/* RBA_REG_STM_1_CR_CPS (RW) */
#define RBA_REG_STM_1_CR_CPS_POS                                           RBA_REG_STM_UL(8)
#define RBA_REG_STM_1_CR_CPS_LEN                                           RBA_REG_STM_UL(8)

/* RBA_REG_STM_1_CNT_CNT (RW) */
#define RBA_REG_STM_1_CNT_CNT_POS                                          RBA_REG_STM_UL(0)
#define RBA_REG_STM_1_CNT_CNT_LEN                                          RBA_REG_STM_UL(32)

/* RBA_REG_STM_1_CCRx_CEN (RW) */
#define RBA_REG_STM_1_CCRx_CEN_POS                                         RBA_REG_STM_UL(0)
#define RBA_REG_STM_1_CCRx_CEN_LEN                                         RBA_REG_STM_UL(1)

/* RBA_REG_STM_1_CIRx_CIF (RW) */
#define RBA_REG_STM_1_CIRx_CIF_POS                                         RBA_REG_STM_UL(0)
#define RBA_REG_STM_1_CIRx_CIF_LEN                                         RBA_REG_STM_UL(1)

/* RBA_REG_STM_1_CMPx_CMP (RW) */
#define RBA_REG_STM_1_CMPx_CMP_POS                                         RBA_REG_STM_UL(0)
#define RBA_REG_STM_1_CMPx_CMP_LEN                                         RBA_REG_STM_UL(32)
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
