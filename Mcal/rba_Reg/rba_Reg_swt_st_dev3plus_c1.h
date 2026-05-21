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

#ifndef RBA_SWT_ST_DEV3PLUS_C1_H
#define RBA_SWT_ST_DEV3PLUS_C1_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_SWT_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module SWT on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 CR;                                              //[0xFC050000] : SWT Control Register
    volatile uint32 IR;                                              //[0xFC050004] : SWT Interrupt Register
    volatile uint32 TO;                                              //[0xFC050008] : SWT Time-out Register
    volatile uint32 WN;                                              //[0xFC05000C] : SWT Window Register
    volatile uint32 SR;                                              //[0xFC050010] : SWT Service Register
    volatile uint32 CO;                                              //[0xFC050014] : SWT Counter Output Register
    volatile uint32 SK;                                              //[0xFC050018] : SWT Service Key Register
} rba_Reg_SWT_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */

extern rba_Reg_SWT_tst SWT_2            RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_SWT_tst SWT_3            RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_SWT_tst SWT_0            RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_SWT_tst SWT_1            RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_SWT_tst SWT_4            RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_SWT_CR_WEN (RW) */
#define RBA_REG_SWT_CR_WEN_POS                                             RBA_REG_SWT_UL(0)
#define RBA_REG_SWT_CR_WEN_LEN                                             RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_CR_FRZ (RW) */
#define RBA_REG_SWT_CR_FRZ_POS                                             RBA_REG_SWT_UL(1)
#define RBA_REG_SWT_CR_FRZ_LEN                                             RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_CR_STP (RW) */
#define RBA_REG_SWT_CR_STP_POS                                             RBA_REG_SWT_UL(2)
#define RBA_REG_SWT_CR_STP_LEN                                             RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_CR_SLK (RW) */
#define RBA_REG_SWT_CR_SLK_POS                                             RBA_REG_SWT_UL(4)
#define RBA_REG_SWT_CR_SLK_LEN                                             RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_CR_HLK (RW) */
#define RBA_REG_SWT_CR_HLK_POS                                             RBA_REG_SWT_UL(5)
#define RBA_REG_SWT_CR_HLK_LEN                                             RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_CR_ITR (RW) */
#define RBA_REG_SWT_CR_ITR_POS                                             RBA_REG_SWT_UL(6)
#define RBA_REG_SWT_CR_ITR_LEN                                             RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_CR_WND (RW) */
#define RBA_REG_SWT_CR_WND_POS                                             RBA_REG_SWT_UL(7)
#define RBA_REG_SWT_CR_WND_LEN                                             RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_CR_RIA (RW) */
#define RBA_REG_SWT_CR_RIA_POS                                             RBA_REG_SWT_UL(8)
#define RBA_REG_SWT_CR_RIA_LEN                                             RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_CR_SMD (RW) */
#define RBA_REG_SWT_CR_SMD_POS                                             RBA_REG_SWT_UL(9)
#define RBA_REG_SWT_CR_SMD_LEN                                             RBA_REG_SWT_UL(2)

/* RBA_REG_SWT_CR_MAP7 (RW) */
#define RBA_REG_SWT_CR_MAP7_POS                                            RBA_REG_SWT_UL(24)
#define RBA_REG_SWT_CR_MAP7_LEN                                            RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_CR_MAP6 (RW) */
#define RBA_REG_SWT_CR_MAP6_POS                                            RBA_REG_SWT_UL(25)
#define RBA_REG_SWT_CR_MAP6_LEN                                            RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_CR_MAP5 (RW) */
#define RBA_REG_SWT_CR_MAP5_POS                                            RBA_REG_SWT_UL(26)
#define RBA_REG_SWT_CR_MAP5_LEN                                            RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_CR_MAP4 (RW) */
#define RBA_REG_SWT_CR_MAP4_POS                                            RBA_REG_SWT_UL(27)
#define RBA_REG_SWT_CR_MAP4_LEN                                            RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_CR_MAP3 (RW) */
#define RBA_REG_SWT_CR_MAP3_POS                                            RBA_REG_SWT_UL(28)
#define RBA_REG_SWT_CR_MAP3_LEN                                            RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_CR_MAP2 (RW) */
#define RBA_REG_SWT_CR_MAP2_POS                                            RBA_REG_SWT_UL(29)
#define RBA_REG_SWT_CR_MAP2_LEN                                            RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_CR_MAP1 (RW) */
#define RBA_REG_SWT_CR_MAP1_POS                                            RBA_REG_SWT_UL(30)
#define RBA_REG_SWT_CR_MAP1_LEN                                            RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_CR_MAP0 (RW) */
#define RBA_REG_SWT_CR_MAP0_POS                                            RBA_REG_SWT_UL(31)
#define RBA_REG_SWT_CR_MAP0_LEN                                            RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_IR_TIF (W1C) */
#define RBA_REG_SWT_IR_TIF_POS                                             RBA_REG_SWT_UL(0)
#define RBA_REG_SWT_IR_TIF_LEN                                             RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_TO_WTO (RW) */
#define RBA_REG_SWT_TO_WTO_POS                                             RBA_REG_SWT_UL(0)
#define RBA_REG_SWT_TO_WTO_LEN                                             RBA_REG_SWT_UL(32)

/* RBA_REG_SWT_WN_WST (RW) */
#define RBA_REG_SWT_WN_WST_POS                                             RBA_REG_SWT_UL(0)
#define RBA_REG_SWT_WN_WST_LEN                                             RBA_REG_SWT_UL(32)

/* RBA_REG_SWT_SR_WSC (WO) */
#define RBA_REG_SWT_SR_WSC_POS                                             RBA_REG_SWT_UL(0)
#define RBA_REG_SWT_SR_WSC_LEN                                             RBA_REG_SWT_UL(16)

/* RBA_REG_SWT_CO_CNT (RO) */
#define RBA_REG_SWT_CO_CNT_POS                                             RBA_REG_SWT_UL(0)
#define RBA_REG_SWT_CO_CNT_LEN                                             RBA_REG_SWT_UL(32)

/* RBA_REG_SWT_SK_SK (RW) */
#define RBA_REG_SWT_SK_SK_POS                                              RBA_REG_SWT_UL(0)
#define RBA_REG_SWT_SK_SK_LEN                                              RBA_REG_SWT_UL(16)

/* RBA_REG_SWT_2_CR_WEN (RW) */
#define RBA_REG_SWT_2_CR_WEN_POS                                           RBA_REG_SWT_UL(0)
#define RBA_REG_SWT_2_CR_WEN_LEN                                           RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_2_CR_FRZ (RW) */
#define RBA_REG_SWT_2_CR_FRZ_POS                                           RBA_REG_SWT_UL(1)
#define RBA_REG_SWT_2_CR_FRZ_LEN                                           RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_2_CR_STP (RW) */
#define RBA_REG_SWT_2_CR_STP_POS                                           RBA_REG_SWT_UL(2)
#define RBA_REG_SWT_2_CR_STP_LEN                                           RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_2_CR_SLK (RW) */
#define RBA_REG_SWT_2_CR_SLK_POS                                           RBA_REG_SWT_UL(4)
#define RBA_REG_SWT_2_CR_SLK_LEN                                           RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_2_CR_HLK (RW) */
#define RBA_REG_SWT_2_CR_HLK_POS                                           RBA_REG_SWT_UL(5)
#define RBA_REG_SWT_2_CR_HLK_LEN                                           RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_2_CR_ITR (RW) */
#define RBA_REG_SWT_2_CR_ITR_POS                                           RBA_REG_SWT_UL(6)
#define RBA_REG_SWT_2_CR_ITR_LEN                                           RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_2_CR_WND (RW) */
#define RBA_REG_SWT_2_CR_WND_POS                                           RBA_REG_SWT_UL(7)
#define RBA_REG_SWT_2_CR_WND_LEN                                           RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_2_CR_RIA (RW) */
#define RBA_REG_SWT_2_CR_RIA_POS                                           RBA_REG_SWT_UL(8)
#define RBA_REG_SWT_2_CR_RIA_LEN                                           RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_2_CR_SMD (RW) */
#define RBA_REG_SWT_2_CR_SMD_POS                                           RBA_REG_SWT_UL(9)
#define RBA_REG_SWT_2_CR_SMD_LEN                                           RBA_REG_SWT_UL(2)

/* RBA_REG_SWT_2_CR_MAP7 (RW) */
#define RBA_REG_SWT_2_CR_MAP7_POS                                          RBA_REG_SWT_UL(24)
#define RBA_REG_SWT_2_CR_MAP7_LEN                                          RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_2_CR_MAP6 (RW) */
#define RBA_REG_SWT_2_CR_MAP6_POS                                          RBA_REG_SWT_UL(25)
#define RBA_REG_SWT_2_CR_MAP6_LEN                                          RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_2_CR_MAP5 (RW) */
#define RBA_REG_SWT_2_CR_MAP5_POS                                          RBA_REG_SWT_UL(26)
#define RBA_REG_SWT_2_CR_MAP5_LEN                                          RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_2_CR_MAP4 (RW) */
#define RBA_REG_SWT_2_CR_MAP4_POS                                          RBA_REG_SWT_UL(27)
#define RBA_REG_SWT_2_CR_MAP4_LEN                                          RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_2_CR_MAP3 (RW) */
#define RBA_REG_SWT_2_CR_MAP3_POS                                          RBA_REG_SWT_UL(28)
#define RBA_REG_SWT_2_CR_MAP3_LEN                                          RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_2_CR_MAP2 (RW) */
#define RBA_REG_SWT_2_CR_MAP2_POS                                          RBA_REG_SWT_UL(29)
#define RBA_REG_SWT_2_CR_MAP2_LEN                                          RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_2_CR_MAP1 (RW) */
#define RBA_REG_SWT_2_CR_MAP1_POS                                          RBA_REG_SWT_UL(30)
#define RBA_REG_SWT_2_CR_MAP1_LEN                                          RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_2_CR_MAP0 (RW) */
#define RBA_REG_SWT_2_CR_MAP0_POS                                          RBA_REG_SWT_UL(31)
#define RBA_REG_SWT_2_CR_MAP0_LEN                                          RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_2_IR_TIF (W1C) */
#define RBA_REG_SWT_2_IR_TIF_POS                                           RBA_REG_SWT_UL(0)
#define RBA_REG_SWT_2_IR_TIF_LEN                                           RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_2_TO_WTO (RW) */
#define RBA_REG_SWT_2_TO_WTO_POS                                           RBA_REG_SWT_UL(0)
#define RBA_REG_SWT_2_TO_WTO_LEN                                           RBA_REG_SWT_UL(32)

/* RBA_REG_SWT_2_WN_WST (RW) */
#define RBA_REG_SWT_2_WN_WST_POS                                           RBA_REG_SWT_UL(0)
#define RBA_REG_SWT_2_WN_WST_LEN                                           RBA_REG_SWT_UL(32)

/* RBA_REG_SWT_2_SR_WSC (WO) */
#define RBA_REG_SWT_2_SR_WSC_POS                                           RBA_REG_SWT_UL(0)
#define RBA_REG_SWT_2_SR_WSC_LEN                                           RBA_REG_SWT_UL(16)

/* RBA_REG_SWT_2_CO_CNT (RO) */
#define RBA_REG_SWT_2_CO_CNT_POS                                           RBA_REG_SWT_UL(0)
#define RBA_REG_SWT_2_CO_CNT_LEN                                           RBA_REG_SWT_UL(32)

/* RBA_REG_SWT_2_SK_SK (RW) */
#define RBA_REG_SWT_2_SK_SK_POS                                            RBA_REG_SWT_UL(0)
#define RBA_REG_SWT_2_SK_SK_LEN                                            RBA_REG_SWT_UL(16)

/* RBA_REG_SWT_3_CR_WEN (RW) */
#define RBA_REG_SWT_3_CR_WEN_POS                                           RBA_REG_SWT_UL(0)
#define RBA_REG_SWT_3_CR_WEN_LEN                                           RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_3_CR_FRZ (RW) */
#define RBA_REG_SWT_3_CR_FRZ_POS                                           RBA_REG_SWT_UL(1)
#define RBA_REG_SWT_3_CR_FRZ_LEN                                           RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_3_CR_STP (RW) */
#define RBA_REG_SWT_3_CR_STP_POS                                           RBA_REG_SWT_UL(2)
#define RBA_REG_SWT_3_CR_STP_LEN                                           RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_3_CR_SLK (RW) */
#define RBA_REG_SWT_3_CR_SLK_POS                                           RBA_REG_SWT_UL(4)
#define RBA_REG_SWT_3_CR_SLK_LEN                                           RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_3_CR_HLK (RW) */
#define RBA_REG_SWT_3_CR_HLK_POS                                           RBA_REG_SWT_UL(5)
#define RBA_REG_SWT_3_CR_HLK_LEN                                           RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_3_CR_ITR (RW) */
#define RBA_REG_SWT_3_CR_ITR_POS                                           RBA_REG_SWT_UL(6)
#define RBA_REG_SWT_3_CR_ITR_LEN                                           RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_3_CR_WND (RW) */
#define RBA_REG_SWT_3_CR_WND_POS                                           RBA_REG_SWT_UL(7)
#define RBA_REG_SWT_3_CR_WND_LEN                                           RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_3_CR_RIA (RW) */
#define RBA_REG_SWT_3_CR_RIA_POS                                           RBA_REG_SWT_UL(8)
#define RBA_REG_SWT_3_CR_RIA_LEN                                           RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_3_CR_SMD (RW) */
#define RBA_REG_SWT_3_CR_SMD_POS                                           RBA_REG_SWT_UL(9)
#define RBA_REG_SWT_3_CR_SMD_LEN                                           RBA_REG_SWT_UL(2)

/* RBA_REG_SWT_3_CR_MAP7 (RW) */
#define RBA_REG_SWT_3_CR_MAP7_POS                                          RBA_REG_SWT_UL(24)
#define RBA_REG_SWT_3_CR_MAP7_LEN                                          RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_3_CR_MAP6 (RW) */
#define RBA_REG_SWT_3_CR_MAP6_POS                                          RBA_REG_SWT_UL(25)
#define RBA_REG_SWT_3_CR_MAP6_LEN                                          RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_3_CR_MAP5 (RW) */
#define RBA_REG_SWT_3_CR_MAP5_POS                                          RBA_REG_SWT_UL(26)
#define RBA_REG_SWT_3_CR_MAP5_LEN                                          RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_3_CR_MAP4 (RW) */
#define RBA_REG_SWT_3_CR_MAP4_POS                                          RBA_REG_SWT_UL(27)
#define RBA_REG_SWT_3_CR_MAP4_LEN                                          RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_3_CR_MAP3 (RW) */
#define RBA_REG_SWT_3_CR_MAP3_POS                                          RBA_REG_SWT_UL(28)
#define RBA_REG_SWT_3_CR_MAP3_LEN                                          RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_3_CR_MAP2 (RW) */
#define RBA_REG_SWT_3_CR_MAP2_POS                                          RBA_REG_SWT_UL(29)
#define RBA_REG_SWT_3_CR_MAP2_LEN                                          RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_3_CR_MAP1 (RW) */
#define RBA_REG_SWT_3_CR_MAP1_POS                                          RBA_REG_SWT_UL(30)
#define RBA_REG_SWT_3_CR_MAP1_LEN                                          RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_3_CR_MAP0 (RW) */
#define RBA_REG_SWT_3_CR_MAP0_POS                                          RBA_REG_SWT_UL(31)
#define RBA_REG_SWT_3_CR_MAP0_LEN                                          RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_3_IR_TIF (W1C) */
#define RBA_REG_SWT_3_IR_TIF_POS                                           RBA_REG_SWT_UL(0)
#define RBA_REG_SWT_3_IR_TIF_LEN                                           RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_3_TO_WTO (RW) */
#define RBA_REG_SWT_3_TO_WTO_POS                                           RBA_REG_SWT_UL(0)
#define RBA_REG_SWT_3_TO_WTO_LEN                                           RBA_REG_SWT_UL(32)

/* RBA_REG_SWT_3_WN_WST (RW) */
#define RBA_REG_SWT_3_WN_WST_POS                                           RBA_REG_SWT_UL(0)
#define RBA_REG_SWT_3_WN_WST_LEN                                           RBA_REG_SWT_UL(32)

/* RBA_REG_SWT_3_SR_WSC (WO) */
#define RBA_REG_SWT_3_SR_WSC_POS                                           RBA_REG_SWT_UL(0)
#define RBA_REG_SWT_3_SR_WSC_LEN                                           RBA_REG_SWT_UL(16)

/* RBA_REG_SWT_3_CO_CNT (RO) */
#define RBA_REG_SWT_3_CO_CNT_POS                                           RBA_REG_SWT_UL(0)
#define RBA_REG_SWT_3_CO_CNT_LEN                                           RBA_REG_SWT_UL(32)

/* RBA_REG_SWT_3_SK_SK (RW) */
#define RBA_REG_SWT_3_SK_SK_POS                                            RBA_REG_SWT_UL(0)
#define RBA_REG_SWT_3_SK_SK_LEN                                            RBA_REG_SWT_UL(16)

/* RBA_REG_SWT_0_CR_WEN (RW) */
#define RBA_REG_SWT_0_CR_WEN_POS                                           RBA_REG_SWT_UL(0)
#define RBA_REG_SWT_0_CR_WEN_LEN                                           RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_0_CR_FRZ (RW) */
#define RBA_REG_SWT_0_CR_FRZ_POS                                           RBA_REG_SWT_UL(1)
#define RBA_REG_SWT_0_CR_FRZ_LEN                                           RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_0_CR_STP (RW) */
#define RBA_REG_SWT_0_CR_STP_POS                                           RBA_REG_SWT_UL(2)
#define RBA_REG_SWT_0_CR_STP_LEN                                           RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_0_CR_SLK (RW) */
#define RBA_REG_SWT_0_CR_SLK_POS                                           RBA_REG_SWT_UL(4)
#define RBA_REG_SWT_0_CR_SLK_LEN                                           RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_0_CR_HLK (RW) */
#define RBA_REG_SWT_0_CR_HLK_POS                                           RBA_REG_SWT_UL(5)
#define RBA_REG_SWT_0_CR_HLK_LEN                                           RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_0_CR_ITR (RW) */
#define RBA_REG_SWT_0_CR_ITR_POS                                           RBA_REG_SWT_UL(6)
#define RBA_REG_SWT_0_CR_ITR_LEN                                           RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_0_CR_WND (RW) */
#define RBA_REG_SWT_0_CR_WND_POS                                           RBA_REG_SWT_UL(7)
#define RBA_REG_SWT_0_CR_WND_LEN                                           RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_0_CR_RIA (RW) */
#define RBA_REG_SWT_0_CR_RIA_POS                                           RBA_REG_SWT_UL(8)
#define RBA_REG_SWT_0_CR_RIA_LEN                                           RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_0_CR_SMD (RW) */
#define RBA_REG_SWT_0_CR_SMD_POS                                           RBA_REG_SWT_UL(9)
#define RBA_REG_SWT_0_CR_SMD_LEN                                           RBA_REG_SWT_UL(2)

/* RBA_REG_SWT_0_CR_MAP7 (RW) */
#define RBA_REG_SWT_0_CR_MAP7_POS                                          RBA_REG_SWT_UL(24)
#define RBA_REG_SWT_0_CR_MAP7_LEN                                          RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_0_CR_MAP6 (RW) */
#define RBA_REG_SWT_0_CR_MAP6_POS                                          RBA_REG_SWT_UL(25)
#define RBA_REG_SWT_0_CR_MAP6_LEN                                          RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_0_CR_MAP5 (RW) */
#define RBA_REG_SWT_0_CR_MAP5_POS                                          RBA_REG_SWT_UL(26)
#define RBA_REG_SWT_0_CR_MAP5_LEN                                          RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_0_CR_MAP4 (RW) */
#define RBA_REG_SWT_0_CR_MAP4_POS                                          RBA_REG_SWT_UL(27)
#define RBA_REG_SWT_0_CR_MAP4_LEN                                          RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_0_CR_MAP3 (RW) */
#define RBA_REG_SWT_0_CR_MAP3_POS                                          RBA_REG_SWT_UL(28)
#define RBA_REG_SWT_0_CR_MAP3_LEN                                          RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_0_CR_MAP2 (RW) */
#define RBA_REG_SWT_0_CR_MAP2_POS                                          RBA_REG_SWT_UL(29)
#define RBA_REG_SWT_0_CR_MAP2_LEN                                          RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_0_CR_MAP1 (RW) */
#define RBA_REG_SWT_0_CR_MAP1_POS                                          RBA_REG_SWT_UL(30)
#define RBA_REG_SWT_0_CR_MAP1_LEN                                          RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_0_CR_MAP0 (RW) */
#define RBA_REG_SWT_0_CR_MAP0_POS                                          RBA_REG_SWT_UL(31)
#define RBA_REG_SWT_0_CR_MAP0_LEN                                          RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_0_IR_TIF (W1C) */
#define RBA_REG_SWT_0_IR_TIF_POS                                           RBA_REG_SWT_UL(0)
#define RBA_REG_SWT_0_IR_TIF_LEN                                           RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_0_TO_WTO (RW) */
#define RBA_REG_SWT_0_TO_WTO_POS                                           RBA_REG_SWT_UL(0)
#define RBA_REG_SWT_0_TO_WTO_LEN                                           RBA_REG_SWT_UL(32)

/* RBA_REG_SWT_0_WN_WST (RW) */
#define RBA_REG_SWT_0_WN_WST_POS                                           RBA_REG_SWT_UL(0)
#define RBA_REG_SWT_0_WN_WST_LEN                                           RBA_REG_SWT_UL(32)

/* RBA_REG_SWT_0_SR_WSC (WO) */
#define RBA_REG_SWT_0_SR_WSC_POS                                           RBA_REG_SWT_UL(0)
#define RBA_REG_SWT_0_SR_WSC_LEN                                           RBA_REG_SWT_UL(16)

/* RBA_REG_SWT_0_CO_CNT (RO) */
#define RBA_REG_SWT_0_CO_CNT_POS                                           RBA_REG_SWT_UL(0)
#define RBA_REG_SWT_0_CO_CNT_LEN                                           RBA_REG_SWT_UL(32)

/* RBA_REG_SWT_0_SK_SK (RW) */
#define RBA_REG_SWT_0_SK_SK_POS                                            RBA_REG_SWT_UL(0)
#define RBA_REG_SWT_0_SK_SK_LEN                                            RBA_REG_SWT_UL(16)

/* RBA_REG_SWT_1_CR_WEN (RW) */
#define RBA_REG_SWT_1_CR_WEN_POS                                           RBA_REG_SWT_UL(0)
#define RBA_REG_SWT_1_CR_WEN_LEN                                           RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_1_CR_FRZ (RW) */
#define RBA_REG_SWT_1_CR_FRZ_POS                                           RBA_REG_SWT_UL(1)
#define RBA_REG_SWT_1_CR_FRZ_LEN                                           RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_1_CR_STP (RW) */
#define RBA_REG_SWT_1_CR_STP_POS                                           RBA_REG_SWT_UL(2)
#define RBA_REG_SWT_1_CR_STP_LEN                                           RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_1_CR_SLK (RW) */
#define RBA_REG_SWT_1_CR_SLK_POS                                           RBA_REG_SWT_UL(4)
#define RBA_REG_SWT_1_CR_SLK_LEN                                           RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_1_CR_HLK (RW) */
#define RBA_REG_SWT_1_CR_HLK_POS                                           RBA_REG_SWT_UL(5)
#define RBA_REG_SWT_1_CR_HLK_LEN                                           RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_1_CR_ITR (RW) */
#define RBA_REG_SWT_1_CR_ITR_POS                                           RBA_REG_SWT_UL(6)
#define RBA_REG_SWT_1_CR_ITR_LEN                                           RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_1_CR_WND (RW) */
#define RBA_REG_SWT_1_CR_WND_POS                                           RBA_REG_SWT_UL(7)
#define RBA_REG_SWT_1_CR_WND_LEN                                           RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_1_CR_RIA (RW) */
#define RBA_REG_SWT_1_CR_RIA_POS                                           RBA_REG_SWT_UL(8)
#define RBA_REG_SWT_1_CR_RIA_LEN                                           RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_1_CR_SMD (RW) */
#define RBA_REG_SWT_1_CR_SMD_POS                                           RBA_REG_SWT_UL(9)
#define RBA_REG_SWT_1_CR_SMD_LEN                                           RBA_REG_SWT_UL(2)

/* RBA_REG_SWT_1_CR_MAP7 (RW) */
#define RBA_REG_SWT_1_CR_MAP7_POS                                          RBA_REG_SWT_UL(24)
#define RBA_REG_SWT_1_CR_MAP7_LEN                                          RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_1_CR_MAP6 (RW) */
#define RBA_REG_SWT_1_CR_MAP6_POS                                          RBA_REG_SWT_UL(25)
#define RBA_REG_SWT_1_CR_MAP6_LEN                                          RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_1_CR_MAP5 (RW) */
#define RBA_REG_SWT_1_CR_MAP5_POS                                          RBA_REG_SWT_UL(26)
#define RBA_REG_SWT_1_CR_MAP5_LEN                                          RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_1_CR_MAP4 (RW) */
#define RBA_REG_SWT_1_CR_MAP4_POS                                          RBA_REG_SWT_UL(27)
#define RBA_REG_SWT_1_CR_MAP4_LEN                                          RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_1_CR_MAP3 (RW) */
#define RBA_REG_SWT_1_CR_MAP3_POS                                          RBA_REG_SWT_UL(28)
#define RBA_REG_SWT_1_CR_MAP3_LEN                                          RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_1_CR_MAP2 (RW) */
#define RBA_REG_SWT_1_CR_MAP2_POS                                          RBA_REG_SWT_UL(29)
#define RBA_REG_SWT_1_CR_MAP2_LEN                                          RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_1_CR_MAP1 (RW) */
#define RBA_REG_SWT_1_CR_MAP1_POS                                          RBA_REG_SWT_UL(30)
#define RBA_REG_SWT_1_CR_MAP1_LEN                                          RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_1_CR_MAP0 (RW) */
#define RBA_REG_SWT_1_CR_MAP0_POS                                          RBA_REG_SWT_UL(31)
#define RBA_REG_SWT_1_CR_MAP0_LEN                                          RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_1_IR_TIF (W1C) */
#define RBA_REG_SWT_1_IR_TIF_POS                                           RBA_REG_SWT_UL(0)
#define RBA_REG_SWT_1_IR_TIF_LEN                                           RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_1_TO_WTO (RW) */
#define RBA_REG_SWT_1_TO_WTO_POS                                           RBA_REG_SWT_UL(0)
#define RBA_REG_SWT_1_TO_WTO_LEN                                           RBA_REG_SWT_UL(32)

/* RBA_REG_SWT_1_WN_WST (RW) */
#define RBA_REG_SWT_1_WN_WST_POS                                           RBA_REG_SWT_UL(0)
#define RBA_REG_SWT_1_WN_WST_LEN                                           RBA_REG_SWT_UL(32)

/* RBA_REG_SWT_1_SR_WSC (WO) */
#define RBA_REG_SWT_1_SR_WSC_POS                                           RBA_REG_SWT_UL(0)
#define RBA_REG_SWT_1_SR_WSC_LEN                                           RBA_REG_SWT_UL(16)

/* RBA_REG_SWT_1_CO_CNT (RO) */
#define RBA_REG_SWT_1_CO_CNT_POS                                           RBA_REG_SWT_UL(0)
#define RBA_REG_SWT_1_CO_CNT_LEN                                           RBA_REG_SWT_UL(32)

/* RBA_REG_SWT_1_SK_SK (RW) */
#define RBA_REG_SWT_1_SK_SK_POS                                            RBA_REG_SWT_UL(0)
#define RBA_REG_SWT_1_SK_SK_LEN                                            RBA_REG_SWT_UL(16)

/* RBA_REG_SWT_4_CR_WEN (RW) */
#define RBA_REG_SWT_4_CR_WEN_POS                                           RBA_REG_SWT_UL(0)
#define RBA_REG_SWT_4_CR_WEN_LEN                                           RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_4_CR_FRZ (RW) */
#define RBA_REG_SWT_4_CR_FRZ_POS                                           RBA_REG_SWT_UL(1)
#define RBA_REG_SWT_4_CR_FRZ_LEN                                           RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_4_CR_STP (RW) */
#define RBA_REG_SWT_4_CR_STP_POS                                           RBA_REG_SWT_UL(2)
#define RBA_REG_SWT_4_CR_STP_LEN                                           RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_4_CR_SLK (RW) */
#define RBA_REG_SWT_4_CR_SLK_POS                                           RBA_REG_SWT_UL(4)
#define RBA_REG_SWT_4_CR_SLK_LEN                                           RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_4_CR_HLK (RW) */
#define RBA_REG_SWT_4_CR_HLK_POS                                           RBA_REG_SWT_UL(5)
#define RBA_REG_SWT_4_CR_HLK_LEN                                           RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_4_CR_ITR (RW) */
#define RBA_REG_SWT_4_CR_ITR_POS                                           RBA_REG_SWT_UL(6)
#define RBA_REG_SWT_4_CR_ITR_LEN                                           RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_4_CR_WND (RW) */
#define RBA_REG_SWT_4_CR_WND_POS                                           RBA_REG_SWT_UL(7)
#define RBA_REG_SWT_4_CR_WND_LEN                                           RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_4_CR_RIA (RW) */
#define RBA_REG_SWT_4_CR_RIA_POS                                           RBA_REG_SWT_UL(8)
#define RBA_REG_SWT_4_CR_RIA_LEN                                           RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_4_CR_SMD (RW) */
#define RBA_REG_SWT_4_CR_SMD_POS                                           RBA_REG_SWT_UL(9)
#define RBA_REG_SWT_4_CR_SMD_LEN                                           RBA_REG_SWT_UL(2)

/* RBA_REG_SWT_4_CR_MAP7 (RW) */
#define RBA_REG_SWT_4_CR_MAP7_POS                                          RBA_REG_SWT_UL(24)
#define RBA_REG_SWT_4_CR_MAP7_LEN                                          RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_4_CR_MAP6 (RW) */
#define RBA_REG_SWT_4_CR_MAP6_POS                                          RBA_REG_SWT_UL(25)
#define RBA_REG_SWT_4_CR_MAP6_LEN                                          RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_4_CR_MAP5 (RW) */
#define RBA_REG_SWT_4_CR_MAP5_POS                                          RBA_REG_SWT_UL(26)
#define RBA_REG_SWT_4_CR_MAP5_LEN                                          RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_4_CR_MAP4 (RW) */
#define RBA_REG_SWT_4_CR_MAP4_POS                                          RBA_REG_SWT_UL(27)
#define RBA_REG_SWT_4_CR_MAP4_LEN                                          RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_4_CR_MAP3 (RW) */
#define RBA_REG_SWT_4_CR_MAP3_POS                                          RBA_REG_SWT_UL(28)
#define RBA_REG_SWT_4_CR_MAP3_LEN                                          RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_4_CR_MAP2 (RW) */
#define RBA_REG_SWT_4_CR_MAP2_POS                                          RBA_REG_SWT_UL(29)
#define RBA_REG_SWT_4_CR_MAP2_LEN                                          RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_4_CR_MAP1 (RW) */
#define RBA_REG_SWT_4_CR_MAP1_POS                                          RBA_REG_SWT_UL(30)
#define RBA_REG_SWT_4_CR_MAP1_LEN                                          RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_4_CR_MAP0 (RW) */
#define RBA_REG_SWT_4_CR_MAP0_POS                                          RBA_REG_SWT_UL(31)
#define RBA_REG_SWT_4_CR_MAP0_LEN                                          RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_4_IR_TIF (W1C) */
#define RBA_REG_SWT_4_IR_TIF_POS                                           RBA_REG_SWT_UL(0)
#define RBA_REG_SWT_4_IR_TIF_LEN                                           RBA_REG_SWT_UL(1)

/* RBA_REG_SWT_4_TO_WTO (RW) */
#define RBA_REG_SWT_4_TO_WTO_POS                                           RBA_REG_SWT_UL(0)
#define RBA_REG_SWT_4_TO_WTO_LEN                                           RBA_REG_SWT_UL(32)

/* RBA_REG_SWT_4_WN_WST (RW) */
#define RBA_REG_SWT_4_WN_WST_POS                                           RBA_REG_SWT_UL(0)
#define RBA_REG_SWT_4_WN_WST_LEN                                           RBA_REG_SWT_UL(32)

/* RBA_REG_SWT_4_SR_WSC (WO) */
#define RBA_REG_SWT_4_SR_WSC_POS                                           RBA_REG_SWT_UL(0)
#define RBA_REG_SWT_4_SR_WSC_LEN                                           RBA_REG_SWT_UL(16)

/* RBA_REG_SWT_4_CO_CNT (RO) */
#define RBA_REG_SWT_4_CO_CNT_POS                                           RBA_REG_SWT_UL(0)
#define RBA_REG_SWT_4_CO_CNT_LEN                                           RBA_REG_SWT_UL(32)

/* RBA_REG_SWT_4_SK_SK (RW) */
#define RBA_REG_SWT_4_SK_SK_POS                                            RBA_REG_SWT_UL(0)
#define RBA_REG_SWT_4_SK_SK_LEN                                            RBA_REG_SWT_UL(16)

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
