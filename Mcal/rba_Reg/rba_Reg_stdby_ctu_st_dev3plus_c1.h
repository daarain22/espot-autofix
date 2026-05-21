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

#ifndef RBA_STDBY_CTU_ST_DEV3PLUS_C1_H
#define RBA_STDBY_CTU_ST_DEV3PLUS_C1_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_STDBY_CTU_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module STDBY_CTU_0 on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 TGSISR;                                          //[0xF7C34000] : Trigger generator subunit input selection register
    volatile uint32 TGSCR;                                           //[0xF7C34004] : Trigger generator subunit control register
    volatile uint32 TCR[8];                                          //[0xF7C34008...0xF7C34024] : Trigger compare register 0-7
    volatile uint32 RESERVED0[8];                                    //[0xF7C34028...0xF7C34047] : reserved space
    volatile uint32 TGSCCR;                                          //[0xF7C34048] : TGS counter compare register
    volatile uint32 TGSCRR;                                          //[0xF7C3404C] : TGS counter reload register
    volatile uint32 RESERVED1[44];                                   //[0xF7C34050...0xF7C340FF] : reserved space
    volatile uint32 CLCR1;                                           //[0xF7C34100] : Commands list control register 1
    volatile uint32 CLCR2;                                           //[0xF7C34104] : Commands list control register 2
    volatile uint32 RESERVED2[2];                                    //[0xF7C34108...0xF7C3410F] : reserved space
    volatile uint32 THCR1;                                           //[0xF7C34110] : Trigger handler control register 1
    volatile uint32 THCR2;                                           //[0xF7C34114] : Trigger handler control register 2
    volatile uint32 RESERVED3[2];                                    //[0xF7C34118...0xF7C3411F] : reserved space
    volatile uint32 CLR[32];                                         //[0xF7C34120...0xF7C3419C] : Commands list register 1-32
    volatile uint32 RESERVED4[216];                                  //[0xF7C341A0...0xF7C344FF] : reserved space
    volatile uint32 CTUEFR;                                          //[0xF7C34500] : Cross triggering unit error flag register
    volatile uint32 CTUIFR;                                          //[0xF7C34504] : Cross triggering unit interrupt flag register
    volatile uint32 CTUIR;                                           //[0xF7C34508] : Cross triggering unit interrupt/DMA register
    volatile uint32 COTR;                                            //[0xF7C3450C] : Control on-time register
    volatile uint32 CTUCR;                                           //[0xF7C34510] : Cross triggering unit control register
    volatile uint32 RESERVED5[1];                                    //[0xF7C34514...0xF7C34517] : reserved space
    volatile uint32 CTU_CFGSR1;                                      //[0xF7C34518] : Cross triggering unit configuration status register 1
    volatile uint32 CTU_CFGSR2;                                      //[0xF7C3451C] : Cross triggering unit configuration status register 2
    volatile uint32 CTU_EXPECTED_1;                                  //[0xF7C34520] : Cross triggering unit expected value 1-4
    volatile uint32 CTU_EXPECTED_2;                                  //[0xF7C34524] : Cross triggering unit expected value 1-4
    volatile uint32 CTU_EXPECTED_3;                                  //[0xF7C34528] : Cross triggering unit expected value 1-4
    volatile uint32 CTU_EXPECTED_4;                                  //[0xF7C3452C] : Cross triggering unit expected value 1-4
    volatile uint32 CTU_CNT_RANGE_1;                                 //[0xF7C34530] : Cross triggering unit counter range
    volatile uint32 CTU_CNT_RANGE_2;                                 //[0xF7C34534] : Cross triggering unit counter range
    volatile uint32 CTU_CNT_RANGE_3;                                 //[0xF7C34538] : Cross triggering unit counter range
    volatile uint32 CTU_CNT_RANGE_4;                                 //[0xF7C3453C] : Cross triggering unit counter range
} rba_Reg_STDBY_CTU_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_STDBY_CTU_tst STDBY_CTU_0RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_STDBY_CTU_0_TGSISR_I0_RE (RW) */
#define RBA_REG_STDBY_CTU_0_TGSISR_I0_RE_POS                               RBA_REG_STDBY_CTU_UL(0)
#define RBA_REG_STDBY_CTU_0_TGSISR_I0_RE_LEN                               RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_TGSISR_I0_FE (RW) */
#define RBA_REG_STDBY_CTU_0_TGSISR_I0_FE_POS                               RBA_REG_STDBY_CTU_UL(1)
#define RBA_REG_STDBY_CTU_0_TGSISR_I0_FE_LEN                               RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_TGSISR_I1_RE (RW) */
#define RBA_REG_STDBY_CTU_0_TGSISR_I1_RE_POS                               RBA_REG_STDBY_CTU_UL(2)
#define RBA_REG_STDBY_CTU_0_TGSISR_I1_RE_LEN                               RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_TGSISR_I1_FE (RW) */
#define RBA_REG_STDBY_CTU_0_TGSISR_I1_FE_POS                               RBA_REG_STDBY_CTU_UL(3)
#define RBA_REG_STDBY_CTU_0_TGSISR_I1_FE_LEN                               RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_TGSISR_I2_RE (RW) */
#define RBA_REG_STDBY_CTU_0_TGSISR_I2_RE_POS                               RBA_REG_STDBY_CTU_UL(4)
#define RBA_REG_STDBY_CTU_0_TGSISR_I2_RE_LEN                               RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_TGSISR_I2_FE (RW) */
#define RBA_REG_STDBY_CTU_0_TGSISR_I2_FE_POS                               RBA_REG_STDBY_CTU_UL(5)
#define RBA_REG_STDBY_CTU_0_TGSISR_I2_FE_LEN                               RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_TGSISR_I3_RE (RW) */
#define RBA_REG_STDBY_CTU_0_TGSISR_I3_RE_POS                               RBA_REG_STDBY_CTU_UL(6)
#define RBA_REG_STDBY_CTU_0_TGSISR_I3_RE_LEN                               RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_TGSISR_I3_FE (RW) */
#define RBA_REG_STDBY_CTU_0_TGSISR_I3_FE_POS                               RBA_REG_STDBY_CTU_UL(7)
#define RBA_REG_STDBY_CTU_0_TGSISR_I3_FE_LEN                               RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_TGSISR_I4_RE (RW) */
#define RBA_REG_STDBY_CTU_0_TGSISR_I4_RE_POS                               RBA_REG_STDBY_CTU_UL(8)
#define RBA_REG_STDBY_CTU_0_TGSISR_I4_RE_LEN                               RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_TGSISR_I4_FE (RW) */
#define RBA_REG_STDBY_CTU_0_TGSISR_I4_FE_POS                               RBA_REG_STDBY_CTU_UL(9)
#define RBA_REG_STDBY_CTU_0_TGSISR_I4_FE_LEN                               RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_TGSISR_I5_RE (RW) */
#define RBA_REG_STDBY_CTU_0_TGSISR_I5_RE_POS                               RBA_REG_STDBY_CTU_UL(10)
#define RBA_REG_STDBY_CTU_0_TGSISR_I5_RE_LEN                               RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_TGSISR_I5_FE (RW) */
#define RBA_REG_STDBY_CTU_0_TGSISR_I5_FE_POS                               RBA_REG_STDBY_CTU_UL(11)
#define RBA_REG_STDBY_CTU_0_TGSISR_I5_FE_LEN                               RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_TGSISR_I6_RE (RW) */
#define RBA_REG_STDBY_CTU_0_TGSISR_I6_RE_POS                               RBA_REG_STDBY_CTU_UL(12)
#define RBA_REG_STDBY_CTU_0_TGSISR_I6_RE_LEN                               RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_TGSISR_I6_FE (RW) */
#define RBA_REG_STDBY_CTU_0_TGSISR_I6_FE_POS                               RBA_REG_STDBY_CTU_UL(13)
#define RBA_REG_STDBY_CTU_0_TGSISR_I6_FE_LEN                               RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_TGSISR_I7_RE (RW) */
#define RBA_REG_STDBY_CTU_0_TGSISR_I7_RE_POS                               RBA_REG_STDBY_CTU_UL(14)
#define RBA_REG_STDBY_CTU_0_TGSISR_I7_RE_LEN                               RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_TGSISR_I7_FE (RW) */
#define RBA_REG_STDBY_CTU_0_TGSISR_I7_FE_POS                               RBA_REG_STDBY_CTU_UL(15)
#define RBA_REG_STDBY_CTU_0_TGSISR_I7_FE_LEN                               RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_TGSCR_TGS_M (RW) */
#define RBA_REG_STDBY_CTU_0_TGSCR_TGS_M_POS                                RBA_REG_STDBY_CTU_UL(0)
#define RBA_REG_STDBY_CTU_0_TGSCR_TGS_M_LEN                                RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_TGSCR_MRS_SM (RW) */
#define RBA_REG_STDBY_CTU_0_TGSCR_MRS_SM_POS                               RBA_REG_STDBY_CTU_UL(1)
#define RBA_REG_STDBY_CTU_0_TGSCR_MRS_SM_LEN                               RBA_REG_STDBY_CTU_UL(5)

/* RBA_REG_STDBY_CTU_0_TGSCR_PRES (RW) */
#define RBA_REG_STDBY_CTU_0_TGSCR_PRES_POS                                 RBA_REG_STDBY_CTU_UL(6)
#define RBA_REG_STDBY_CTU_0_TGSCR_PRES_LEN                                 RBA_REG_STDBY_CTU_UL(2)

/* RBA_REG_STDBY_CTU_0_TGSCR_ET_TM (RW) */
#define RBA_REG_STDBY_CTU_0_TGSCR_ET_TM_POS                                RBA_REG_STDBY_CTU_UL(8)
#define RBA_REG_STDBY_CTU_0_TGSCR_ET_TM_LEN                                RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_TCRx_TXCR_VALUE (RW) */
#define RBA_REG_STDBY_CTU_0_TCRx_TXCR_VALUE_POS                            RBA_REG_STDBY_CTU_UL(0)
#define RBA_REG_STDBY_CTU_0_TCRx_TXCR_VALUE_LEN                            RBA_REG_STDBY_CTU_UL(16)

/* RBA_REG_STDBY_CTU_0_TGSCCR_TGSCCR_VALUE (RW) */
#define RBA_REG_STDBY_CTU_0_TGSCCR_TGSCCR_VALUE_POS                        RBA_REG_STDBY_CTU_UL(0)
#define RBA_REG_STDBY_CTU_0_TGSCCR_TGSCCR_VALUE_LEN                        RBA_REG_STDBY_CTU_UL(16)

/* RBA_REG_STDBY_CTU_0_TGSCRR_TGSCRR_VALUE (RW) */
#define RBA_REG_STDBY_CTU_0_TGSCRR_TGSCRR_VALUE_POS                        RBA_REG_STDBY_CTU_UL(0)
#define RBA_REG_STDBY_CTU_0_TGSCRR_TGSCRR_VALUE_LEN                        RBA_REG_STDBY_CTU_UL(16)

/* RBA_REG_STDBY_CTU_0_CLCR1_T0_INDEX (RW) */
#define RBA_REG_STDBY_CTU_0_CLCR1_T0_INDEX_POS                             RBA_REG_STDBY_CTU_UL(0)
#define RBA_REG_STDBY_CTU_0_CLCR1_T0_INDEX_LEN                             RBA_REG_STDBY_CTU_UL(7)

/* RBA_REG_STDBY_CTU_0_CLCR1_T1_INDEX (RW) */
#define RBA_REG_STDBY_CTU_0_CLCR1_T1_INDEX_POS                             RBA_REG_STDBY_CTU_UL(8)
#define RBA_REG_STDBY_CTU_0_CLCR1_T1_INDEX_LEN                             RBA_REG_STDBY_CTU_UL(7)

/* RBA_REG_STDBY_CTU_0_CLCR1_T2_INDEX (RW) */
#define RBA_REG_STDBY_CTU_0_CLCR1_T2_INDEX_POS                             RBA_REG_STDBY_CTU_UL(16)
#define RBA_REG_STDBY_CTU_0_CLCR1_T2_INDEX_LEN                             RBA_REG_STDBY_CTU_UL(7)

/* RBA_REG_STDBY_CTU_0_CLCR1_T3_INDEX (RW) */
#define RBA_REG_STDBY_CTU_0_CLCR1_T3_INDEX_POS                             RBA_REG_STDBY_CTU_UL(24)
#define RBA_REG_STDBY_CTU_0_CLCR1_T3_INDEX_LEN                             RBA_REG_STDBY_CTU_UL(7)

/* RBA_REG_STDBY_CTU_0_CLCR2_T4_INDEX (RW) */
#define RBA_REG_STDBY_CTU_0_CLCR2_T4_INDEX_POS                             RBA_REG_STDBY_CTU_UL(0)
#define RBA_REG_STDBY_CTU_0_CLCR2_T4_INDEX_LEN                             RBA_REG_STDBY_CTU_UL(7)

/* RBA_REG_STDBY_CTU_0_CLCR2_T5_INDEX (RW) */
#define RBA_REG_STDBY_CTU_0_CLCR2_T5_INDEX_POS                             RBA_REG_STDBY_CTU_UL(8)
#define RBA_REG_STDBY_CTU_0_CLCR2_T5_INDEX_LEN                             RBA_REG_STDBY_CTU_UL(7)

/* RBA_REG_STDBY_CTU_0_CLCR2_T6_INDEX (RW) */
#define RBA_REG_STDBY_CTU_0_CLCR2_T6_INDEX_POS                             RBA_REG_STDBY_CTU_UL(16)
#define RBA_REG_STDBY_CTU_0_CLCR2_T6_INDEX_LEN                             RBA_REG_STDBY_CTU_UL(7)

/* RBA_REG_STDBY_CTU_0_CLCR2_T7_INDEX (RW) */
#define RBA_REG_STDBY_CTU_0_CLCR2_T7_INDEX_POS                             RBA_REG_STDBY_CTU_UL(24)
#define RBA_REG_STDBY_CTU_0_CLCR2_T7_INDEX_LEN                             RBA_REG_STDBY_CTU_UL(7)

/* RBA_REG_STDBY_CTU_0_THCR1_T0_CMDE (RW) */
#define RBA_REG_STDBY_CTU_0_THCR1_T0_CMDE_POS                              RBA_REG_STDBY_CTU_UL(0)
#define RBA_REG_STDBY_CTU_0_THCR1_T0_CMDE_LEN                              RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_THCR1_T0_T1E (RW) */
#define RBA_REG_STDBY_CTU_0_THCR1_T0_T1E_POS                               RBA_REG_STDBY_CTU_UL(1)
#define RBA_REG_STDBY_CTU_0_THCR1_T0_T1E_LEN                               RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_THCR1_T0_T2E (RW) */
#define RBA_REG_STDBY_CTU_0_THCR1_T0_T2E_POS                               RBA_REG_STDBY_CTU_UL(2)
#define RBA_REG_STDBY_CTU_0_THCR1_T0_T2E_LEN                               RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_THCR1_T0_ETE (RW) */
#define RBA_REG_STDBY_CTU_0_THCR1_T0_ETE_POS                               RBA_REG_STDBY_CTU_UL(3)
#define RBA_REG_STDBY_CTU_0_THCR1_T0_ETE_LEN                               RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_THCR1_T0_E (RW) */
#define RBA_REG_STDBY_CTU_0_THCR1_T0_E_POS                                 RBA_REG_STDBY_CTU_UL(4)
#define RBA_REG_STDBY_CTU_0_THCR1_T0_E_LEN                                 RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_THCR1_T1_CMDE (RW) */
#define RBA_REG_STDBY_CTU_0_THCR1_T1_CMDE_POS                              RBA_REG_STDBY_CTU_UL(8)
#define RBA_REG_STDBY_CTU_0_THCR1_T1_CMDE_LEN                              RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_THCR1_T1_T1E (RW) */
#define RBA_REG_STDBY_CTU_0_THCR1_T1_T1E_POS                               RBA_REG_STDBY_CTU_UL(9)
#define RBA_REG_STDBY_CTU_0_THCR1_T1_T1E_LEN                               RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_THCR1_T1_T2E (RW) */
#define RBA_REG_STDBY_CTU_0_THCR1_T1_T2E_POS                               RBA_REG_STDBY_CTU_UL(10)
#define RBA_REG_STDBY_CTU_0_THCR1_T1_T2E_LEN                               RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_THCR1_T1_ETE (RW) */
#define RBA_REG_STDBY_CTU_0_THCR1_T1_ETE_POS                               RBA_REG_STDBY_CTU_UL(11)
#define RBA_REG_STDBY_CTU_0_THCR1_T1_ETE_LEN                               RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_THCR1_T1_E (RW) */
#define RBA_REG_STDBY_CTU_0_THCR1_T1_E_POS                                 RBA_REG_STDBY_CTU_UL(12)
#define RBA_REG_STDBY_CTU_0_THCR1_T1_E_LEN                                 RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_THCR1_T2_CMDE (RW) */
#define RBA_REG_STDBY_CTU_0_THCR1_T2_CMDE_POS                              RBA_REG_STDBY_CTU_UL(16)
#define RBA_REG_STDBY_CTU_0_THCR1_T2_CMDE_LEN                              RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_THCR1_T2_T1E (RW) */
#define RBA_REG_STDBY_CTU_0_THCR1_T2_T1E_POS                               RBA_REG_STDBY_CTU_UL(17)
#define RBA_REG_STDBY_CTU_0_THCR1_T2_T1E_LEN                               RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_THCR1_T2_T2E (RW) */
#define RBA_REG_STDBY_CTU_0_THCR1_T2_T2E_POS                               RBA_REG_STDBY_CTU_UL(18)
#define RBA_REG_STDBY_CTU_0_THCR1_T2_T2E_LEN                               RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_THCR1_T2_ETE (RW) */
#define RBA_REG_STDBY_CTU_0_THCR1_T2_ETE_POS                               RBA_REG_STDBY_CTU_UL(19)
#define RBA_REG_STDBY_CTU_0_THCR1_T2_ETE_LEN                               RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_THCR1_T2_E (RW) */
#define RBA_REG_STDBY_CTU_0_THCR1_T2_E_POS                                 RBA_REG_STDBY_CTU_UL(20)
#define RBA_REG_STDBY_CTU_0_THCR1_T2_E_LEN                                 RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_THCR1_T3_CMDE (RW) */
#define RBA_REG_STDBY_CTU_0_THCR1_T3_CMDE_POS                              RBA_REG_STDBY_CTU_UL(24)
#define RBA_REG_STDBY_CTU_0_THCR1_T3_CMDE_LEN                              RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_THCR1_T3_T1E (RW) */
#define RBA_REG_STDBY_CTU_0_THCR1_T3_T1E_POS                               RBA_REG_STDBY_CTU_UL(25)
#define RBA_REG_STDBY_CTU_0_THCR1_T3_T1E_LEN                               RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_THCR1_T3_T2E (RW) */
#define RBA_REG_STDBY_CTU_0_THCR1_T3_T2E_POS                               RBA_REG_STDBY_CTU_UL(26)
#define RBA_REG_STDBY_CTU_0_THCR1_T3_T2E_LEN                               RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_THCR1_T3_ETE (RW) */
#define RBA_REG_STDBY_CTU_0_THCR1_T3_ETE_POS                               RBA_REG_STDBY_CTU_UL(27)
#define RBA_REG_STDBY_CTU_0_THCR1_T3_ETE_LEN                               RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_THCR1_T3_E (RW) */
#define RBA_REG_STDBY_CTU_0_THCR1_T3_E_POS                                 RBA_REG_STDBY_CTU_UL(28)
#define RBA_REG_STDBY_CTU_0_THCR1_T3_E_LEN                                 RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_THCR2_T4_CMDE (RW) */
#define RBA_REG_STDBY_CTU_0_THCR2_T4_CMDE_POS                              RBA_REG_STDBY_CTU_UL(0)
#define RBA_REG_STDBY_CTU_0_THCR2_T4_CMDE_LEN                              RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_THCR2_T4_T1E (RW) */
#define RBA_REG_STDBY_CTU_0_THCR2_T4_T1E_POS                               RBA_REG_STDBY_CTU_UL(1)
#define RBA_REG_STDBY_CTU_0_THCR2_T4_T1E_LEN                               RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_THCR2_T4_T2E (RW) */
#define RBA_REG_STDBY_CTU_0_THCR2_T4_T2E_POS                               RBA_REG_STDBY_CTU_UL(2)
#define RBA_REG_STDBY_CTU_0_THCR2_T4_T2E_LEN                               RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_THCR2_T4_ETE (RW) */
#define RBA_REG_STDBY_CTU_0_THCR2_T4_ETE_POS                               RBA_REG_STDBY_CTU_UL(3)
#define RBA_REG_STDBY_CTU_0_THCR2_T4_ETE_LEN                               RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_THCR2_T4_E (RW) */
#define RBA_REG_STDBY_CTU_0_THCR2_T4_E_POS                                 RBA_REG_STDBY_CTU_UL(4)
#define RBA_REG_STDBY_CTU_0_THCR2_T4_E_LEN                                 RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_THCR2_T5_CMDE (RW) */
#define RBA_REG_STDBY_CTU_0_THCR2_T5_CMDE_POS                              RBA_REG_STDBY_CTU_UL(8)
#define RBA_REG_STDBY_CTU_0_THCR2_T5_CMDE_LEN                              RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_THCR2_T5_T1E (RW) */
#define RBA_REG_STDBY_CTU_0_THCR2_T5_T1E_POS                               RBA_REG_STDBY_CTU_UL(9)
#define RBA_REG_STDBY_CTU_0_THCR2_T5_T1E_LEN                               RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_THCR2_T5_T2E (RW) */
#define RBA_REG_STDBY_CTU_0_THCR2_T5_T2E_POS                               RBA_REG_STDBY_CTU_UL(10)
#define RBA_REG_STDBY_CTU_0_THCR2_T5_T2E_LEN                               RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_THCR2_T5_ETE (RW) */
#define RBA_REG_STDBY_CTU_0_THCR2_T5_ETE_POS                               RBA_REG_STDBY_CTU_UL(11)
#define RBA_REG_STDBY_CTU_0_THCR2_T5_ETE_LEN                               RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_THCR2_T5_E (RW) */
#define RBA_REG_STDBY_CTU_0_THCR2_T5_E_POS                                 RBA_REG_STDBY_CTU_UL(12)
#define RBA_REG_STDBY_CTU_0_THCR2_T5_E_LEN                                 RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_THCR2_T6_CMDE (RW) */
#define RBA_REG_STDBY_CTU_0_THCR2_T6_CMDE_POS                              RBA_REG_STDBY_CTU_UL(16)
#define RBA_REG_STDBY_CTU_0_THCR2_T6_CMDE_LEN                              RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_THCR2_T6_T1E (RW) */
#define RBA_REG_STDBY_CTU_0_THCR2_T6_T1E_POS                               RBA_REG_STDBY_CTU_UL(17)
#define RBA_REG_STDBY_CTU_0_THCR2_T6_T1E_LEN                               RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_THCR2_T6_T2E (RW) */
#define RBA_REG_STDBY_CTU_0_THCR2_T6_T2E_POS                               RBA_REG_STDBY_CTU_UL(18)
#define RBA_REG_STDBY_CTU_0_THCR2_T6_T2E_LEN                               RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_THCR2_T6_ETE (RW) */
#define RBA_REG_STDBY_CTU_0_THCR2_T6_ETE_POS                               RBA_REG_STDBY_CTU_UL(19)
#define RBA_REG_STDBY_CTU_0_THCR2_T6_ETE_LEN                               RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_THCR2_T6_E (RW) */
#define RBA_REG_STDBY_CTU_0_THCR2_T6_E_POS                                 RBA_REG_STDBY_CTU_UL(20)
#define RBA_REG_STDBY_CTU_0_THCR2_T6_E_LEN                                 RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_THCR2_T7_CMDE (RW) */
#define RBA_REG_STDBY_CTU_0_THCR2_T7_CMDE_POS                              RBA_REG_STDBY_CTU_UL(24)
#define RBA_REG_STDBY_CTU_0_THCR2_T7_CMDE_LEN                              RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_THCR2_T7_T1E (RW) */
#define RBA_REG_STDBY_CTU_0_THCR2_T7_T1E_POS                               RBA_REG_STDBY_CTU_UL(25)
#define RBA_REG_STDBY_CTU_0_THCR2_T7_T1E_LEN                               RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_THCR2_T7_T2E (RW) */
#define RBA_REG_STDBY_CTU_0_THCR2_T7_T2E_POS                               RBA_REG_STDBY_CTU_UL(26)
#define RBA_REG_STDBY_CTU_0_THCR2_T7_T2E_LEN                               RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_THCR2_T7_ETE (RW) */
#define RBA_REG_STDBY_CTU_0_THCR2_T7_ETE_POS                               RBA_REG_STDBY_CTU_UL(27)
#define RBA_REG_STDBY_CTU_0_THCR2_T7_ETE_LEN                               RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_THCR2_T7_E (RW) */
#define RBA_REG_STDBY_CTU_0_THCR2_T7_E_POS                                 RBA_REG_STDBY_CTU_UL(28)
#define RBA_REG_STDBY_CTU_0_THCR2_T7_E_LEN                                 RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_CLRx_CLIENT (RW) */
#define RBA_REG_STDBY_CTU_0_CLRx_CLIENT_POS                                RBA_REG_STDBY_CTU_UL(0)
#define RBA_REG_STDBY_CTU_0_CLRx_CLIENT_LEN                                RBA_REG_STDBY_CTU_UL(2)

/* RBA_REG_STDBY_CTU_0_CLRx_PARAMS (RW) */
#define RBA_REG_STDBY_CTU_0_CLRx_PARAMS_POS                                RBA_REG_STDBY_CTU_UL(8)
#define RBA_REG_STDBY_CTU_0_CLRx_PARAMS_LEN                                RBA_REG_STDBY_CTU_UL(7)

/* RBA_REG_STDBY_CTU_0_CLRx_LC (RW) */
#define RBA_REG_STDBY_CTU_0_CLRx_LC_POS                                    RBA_REG_STDBY_CTU_UL(30)
#define RBA_REG_STDBY_CTU_0_CLRx_LC_LEN                                    RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_CTUEFR_MRS_RE (W1C) */
#define RBA_REG_STDBY_CTU_0_CTUEFR_MRS_RE_POS                              RBA_REG_STDBY_CTU_UL(0)
#define RBA_REG_STDBY_CTU_0_CTUEFR_MRS_RE_LEN                              RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_CTUEFR_SM_TO (W1C) */
#define RBA_REG_STDBY_CTU_0_CTUEFR_SM_TO_POS                               RBA_REG_STDBY_CTU_UL(1)
#define RBA_REG_STDBY_CTU_0_CTUEFR_SM_TO_LEN                               RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_CTUEFR_ICE (W1C) */
#define RBA_REG_STDBY_CTU_0_CTUEFR_ICE_POS                                 RBA_REG_STDBY_CTU_UL(2)
#define RBA_REG_STDBY_CTU_0_CTUEFR_ICE_LEN                                 RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_CTUEFR_MRS_O (W1C) */
#define RBA_REG_STDBY_CTU_0_CTUEFR_MRS_O_POS                               RBA_REG_STDBY_CTU_UL(3)
#define RBA_REG_STDBY_CTU_0_CTUEFR_MRS_O_LEN                               RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_CTUEFR_TGS_OSM (W1C) */
#define RBA_REG_STDBY_CTU_0_CTUEFR_TGS_OSM_POS                             RBA_REG_STDBY_CTU_UL(4)
#define RBA_REG_STDBY_CTU_0_CTUEFR_TGS_OSM_LEN                             RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_CTUEFR_CMD_OE (W1C) */
#define RBA_REG_STDBY_CTU_0_CTUEFR_CMD_OE_POS                              RBA_REG_STDBY_CTU_UL(5)
#define RBA_REG_STDBY_CTU_0_CTUEFR_CMD_OE_LEN                              RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_CTUEFR_T1_OE (W1C) */
#define RBA_REG_STDBY_CTU_0_CTUEFR_T1_OE_POS                               RBA_REG_STDBY_CTU_UL(6)
#define RBA_REG_STDBY_CTU_0_CTUEFR_T1_OE_LEN                               RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_CTUEFR_T2_OE (W1C) */
#define RBA_REG_STDBY_CTU_0_CTUEFR_T2_OE_POS                               RBA_REG_STDBY_CTU_UL(7)
#define RBA_REG_STDBY_CTU_0_CTUEFR_T2_OE_LEN                               RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_CTUEFR_ERROR_COMPARE (W1C) */
#define RBA_REG_STDBY_CTU_0_CTUEFR_ERROR_COMPARE_POS                       RBA_REG_STDBY_CTU_UL(8)
#define RBA_REG_STDBY_CTU_0_CTUEFR_ERROR_COMPARE_LEN                       RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_CTUEFR_ET_OE (W1C) */
#define RBA_REG_STDBY_CTU_0_CTUEFR_ET_OE_POS                               RBA_REG_STDBY_CTU_UL(9)
#define RBA_REG_STDBY_CTU_0_CTUEFR_ET_OE_LEN                               RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_CTUEFR_MAX_CON (W1C) */
#define RBA_REG_STDBY_CTU_0_CTUEFR_MAX_CON_POS                             RBA_REG_STDBY_CTU_UL(10)
#define RBA_REG_STDBY_CTU_0_CTUEFR_MAX_CON_LEN                             RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_CTUEFR_SAF_ERR_1 (W1C) */
#define RBA_REG_STDBY_CTU_0_CTUEFR_SAF_ERR_1_POS                           RBA_REG_STDBY_CTU_UL(12)
#define RBA_REG_STDBY_CTU_0_CTUEFR_SAF_ERR_1_LEN                           RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_CTUEFR_SAF_ERR_2 (W1C) */
#define RBA_REG_STDBY_CTU_0_CTUEFR_SAF_ERR_2_POS                           RBA_REG_STDBY_CTU_UL(13)
#define RBA_REG_STDBY_CTU_0_CTUEFR_SAF_ERR_2_LEN                           RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_CTUEFR_SAF_ERR_3 (W1C) */
#define RBA_REG_STDBY_CTU_0_CTUEFR_SAF_ERR_3_POS                           RBA_REG_STDBY_CTU_UL(14)
#define RBA_REG_STDBY_CTU_0_CTUEFR_SAF_ERR_3_LEN                           RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_CTUEFR_SAF_ERR_4 (W1C) */
#define RBA_REG_STDBY_CTU_0_CTUEFR_SAF_ERR_4_POS                           RBA_REG_STDBY_CTU_UL(15)
#define RBA_REG_STDBY_CTU_0_CTUEFR_SAF_ERR_4_LEN                           RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_CTUIFR_MRS_I (W1C) */
#define RBA_REG_STDBY_CTU_0_CTUIFR_MRS_I_POS                               RBA_REG_STDBY_CTU_UL(1)
#define RBA_REG_STDBY_CTU_0_CTUIFR_MRS_I_LEN                               RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_CTUIFR_ADC_I (W1C) */
#define RBA_REG_STDBY_CTU_0_CTUIFR_ADC_I_POS                               RBA_REG_STDBY_CTU_UL(7)
#define RBA_REG_STDBY_CTU_0_CTUIFR_ADC_I_LEN                               RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_CTUIFR_T0_I (W1C) */
#define RBA_REG_STDBY_CTU_0_CTUIFR_T0_I_POS                                RBA_REG_STDBY_CTU_UL(16)
#define RBA_REG_STDBY_CTU_0_CTUIFR_T0_I_LEN                                RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_CTUIFR_T1_I (W1C) */
#define RBA_REG_STDBY_CTU_0_CTUIFR_T1_I_POS                                RBA_REG_STDBY_CTU_UL(17)
#define RBA_REG_STDBY_CTU_0_CTUIFR_T1_I_LEN                                RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_CTUIFR_T2_I (W1C) */
#define RBA_REG_STDBY_CTU_0_CTUIFR_T2_I_POS                                RBA_REG_STDBY_CTU_UL(18)
#define RBA_REG_STDBY_CTU_0_CTUIFR_T2_I_LEN                                RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_CTUIFR_T3_I (W1C) */
#define RBA_REG_STDBY_CTU_0_CTUIFR_T3_I_POS                                RBA_REG_STDBY_CTU_UL(19)
#define RBA_REG_STDBY_CTU_0_CTUIFR_T3_I_LEN                                RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_CTUIFR_T4_I (W1C) */
#define RBA_REG_STDBY_CTU_0_CTUIFR_T4_I_POS                                RBA_REG_STDBY_CTU_UL(20)
#define RBA_REG_STDBY_CTU_0_CTUIFR_T4_I_LEN                                RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_CTUIFR_T5_I (W1C) */
#define RBA_REG_STDBY_CTU_0_CTUIFR_T5_I_POS                                RBA_REG_STDBY_CTU_UL(21)
#define RBA_REG_STDBY_CTU_0_CTUIFR_T5_I_LEN                                RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_CTUIFR_T6_I (W1C) */
#define RBA_REG_STDBY_CTU_0_CTUIFR_T6_I_POS                                RBA_REG_STDBY_CTU_UL(22)
#define RBA_REG_STDBY_CTU_0_CTUIFR_T6_I_LEN                                RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_CTUIFR_T7_I (W1C) */
#define RBA_REG_STDBY_CTU_0_CTUIFR_T7_I_POS                                RBA_REG_STDBY_CTU_UL(23)
#define RBA_REG_STDBY_CTU_0_CTUIFR_T7_I_LEN                                RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_CTUIR_IEE (RW) */
#define RBA_REG_STDBY_CTU_0_CTUIR_IEE_POS                                  RBA_REG_STDBY_CTU_UL(0)
#define RBA_REG_STDBY_CTU_0_CTUIR_IEE_LEN                                  RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_CTUIR_MRS_IE (RW) */
#define RBA_REG_STDBY_CTU_0_CTUIR_MRS_IE_POS                               RBA_REG_STDBY_CTU_UL(1)
#define RBA_REG_STDBY_CTU_0_CTUIR_MRS_IE_LEN                               RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_CTUIR_MRS_DMAE (RW) */
#define RBA_REG_STDBY_CTU_0_CTUIR_MRS_DMAE_POS                             RBA_REG_STDBY_CTU_UL(2)
#define RBA_REG_STDBY_CTU_0_CTUIR_MRS_DMAE_LEN                             RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_CTUIR_DMA_DE (RW) */
#define RBA_REG_STDBY_CTU_0_CTUIR_DMA_DE_POS                               RBA_REG_STDBY_CTU_UL(3)
#define RBA_REG_STDBY_CTU_0_CTUIR_DMA_DE_LEN                               RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_CTUIR_SAF_ERR_EN_1 (RW) */
#define RBA_REG_STDBY_CTU_0_CTUIR_SAF_ERR_EN_1_POS                         RBA_REG_STDBY_CTU_UL(12)
#define RBA_REG_STDBY_CTU_0_CTUIR_SAF_ERR_EN_1_LEN                         RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_CTUIR_SAF_ERR_EN_2 (RW) */
#define RBA_REG_STDBY_CTU_0_CTUIR_SAF_ERR_EN_2_POS                         RBA_REG_STDBY_CTU_UL(13)
#define RBA_REG_STDBY_CTU_0_CTUIR_SAF_ERR_EN_2_LEN                         RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_CTUIR_SAF_ERR_EN_3 (RW) */
#define RBA_REG_STDBY_CTU_0_CTUIR_SAF_ERR_EN_3_POS                         RBA_REG_STDBY_CTU_UL(14)
#define RBA_REG_STDBY_CTU_0_CTUIR_SAF_ERR_EN_3_LEN                         RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_CTUIR_SAF_ERR_EN_4 (RW) */
#define RBA_REG_STDBY_CTU_0_CTUIR_SAF_ERR_EN_4_POS                         RBA_REG_STDBY_CTU_UL(15)
#define RBA_REG_STDBY_CTU_0_CTUIR_SAF_ERR_EN_4_LEN                         RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_CTUIR_T0_IE (RW) */
#define RBA_REG_STDBY_CTU_0_CTUIR_T0_IE_POS                                RBA_REG_STDBY_CTU_UL(16)
#define RBA_REG_STDBY_CTU_0_CTUIR_T0_IE_LEN                                RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_CTUIR_T1_IE (RW) */
#define RBA_REG_STDBY_CTU_0_CTUIR_T1_IE_POS                                RBA_REG_STDBY_CTU_UL(17)
#define RBA_REG_STDBY_CTU_0_CTUIR_T1_IE_LEN                                RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_CTUIR_T2_IE (RW) */
#define RBA_REG_STDBY_CTU_0_CTUIR_T2_IE_POS                                RBA_REG_STDBY_CTU_UL(18)
#define RBA_REG_STDBY_CTU_0_CTUIR_T2_IE_LEN                                RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_CTUIR_T3_IE (RW) */
#define RBA_REG_STDBY_CTU_0_CTUIR_T3_IE_POS                                RBA_REG_STDBY_CTU_UL(19)
#define RBA_REG_STDBY_CTU_0_CTUIR_T3_IE_LEN                                RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_CTUIR_T4_IE (RW) */
#define RBA_REG_STDBY_CTU_0_CTUIR_T4_IE_POS                                RBA_REG_STDBY_CTU_UL(20)
#define RBA_REG_STDBY_CTU_0_CTUIR_T4_IE_LEN                                RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_CTUIR_T5_IE (RW) */
#define RBA_REG_STDBY_CTU_0_CTUIR_T5_IE_POS                                RBA_REG_STDBY_CTU_UL(21)
#define RBA_REG_STDBY_CTU_0_CTUIR_T5_IE_LEN                                RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_CTUIR_T6_IE (RW) */
#define RBA_REG_STDBY_CTU_0_CTUIR_T6_IE_POS                                RBA_REG_STDBY_CTU_UL(22)
#define RBA_REG_STDBY_CTU_0_CTUIR_T6_IE_LEN                                RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_CTUIR_T7_IE (RW) */
#define RBA_REG_STDBY_CTU_0_CTUIR_T7_IE_POS                                RBA_REG_STDBY_CTU_UL(23)
#define RBA_REG_STDBY_CTU_0_CTUIR_T7_IE_LEN                                RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_COTR_COTR (RW) */
#define RBA_REG_STDBY_CTU_0_COTR_COTR_POS                                  RBA_REG_STDBY_CTU_UL(0)
#define RBA_REG_STDBY_CTU_0_COTR_COTR_LEN                                  RBA_REG_STDBY_CTU_UL(8)

/* RBA_REG_STDBY_CTU_0_CTUCR_TGSISR_RE (RW) */
#define RBA_REG_STDBY_CTU_0_CTUCR_TGSISR_RE_POS                            RBA_REG_STDBY_CTU_UL(0)
#define RBA_REG_STDBY_CTU_0_CTUCR_TGSISR_RE_LEN                            RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_CTUCR_GRE (RW) */
#define RBA_REG_STDBY_CTU_0_CTUCR_GRE_POS                                  RBA_REG_STDBY_CTU_UL(1)
#define RBA_REG_STDBY_CTU_0_CTUCR_GRE_LEN                                  RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_CTUCR_MRS_SG (RW) */
#define RBA_REG_STDBY_CTU_0_CTUCR_MRS_SG_POS                               RBA_REG_STDBY_CTU_UL(2)
#define RBA_REG_STDBY_CTU_0_CTUCR_MRS_SG_LEN                               RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_CTUCR_FGRE (RO) */
#define RBA_REG_STDBY_CTU_0_CTUCR_FGRE_POS                                 RBA_REG_STDBY_CTU_UL(3)
#define RBA_REG_STDBY_CTU_0_CTUCR_FGRE_LEN                                 RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_CTUCR_CGRE (RW) */
#define RBA_REG_STDBY_CTU_0_CTUCR_CGRE_POS                                 RBA_REG_STDBY_CTU_UL(4)
#define RBA_REG_STDBY_CTU_0_CTUCR_CGRE_LEN                                 RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_CTUCR_CTU_ODIS (RW) */
#define RBA_REG_STDBY_CTU_0_CTUCR_CTU_ODIS_POS                             RBA_REG_STDBY_CTU_UL(6)
#define RBA_REG_STDBY_CTU_0_CTUCR_CTU_ODIS_LEN                             RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_CTUCR_CTU_ADC_RESET (RW) */
#define RBA_REG_STDBY_CTU_0_CTUCR_CTU_ADC_RESET_POS                        RBA_REG_STDBY_CTU_UL(7)
#define RBA_REG_STDBY_CTU_0_CTUCR_CTU_ADC_RESET_LEN                        RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_CTUCR_T0_SG (RW) */
#define RBA_REG_STDBY_CTU_0_CTUCR_T0_SG_POS                                RBA_REG_STDBY_CTU_UL(16)
#define RBA_REG_STDBY_CTU_0_CTUCR_T0_SG_LEN                                RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_CTUCR_T1_SG (RW) */
#define RBA_REG_STDBY_CTU_0_CTUCR_T1_SG_POS                                RBA_REG_STDBY_CTU_UL(17)
#define RBA_REG_STDBY_CTU_0_CTUCR_T1_SG_LEN                                RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_CTUCR_T2_SG (RW) */
#define RBA_REG_STDBY_CTU_0_CTUCR_T2_SG_POS                                RBA_REG_STDBY_CTU_UL(18)
#define RBA_REG_STDBY_CTU_0_CTUCR_T2_SG_LEN                                RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_CTUCR_T3_SG (RW) */
#define RBA_REG_STDBY_CTU_0_CTUCR_T3_SG_POS                                RBA_REG_STDBY_CTU_UL(19)
#define RBA_REG_STDBY_CTU_0_CTUCR_T3_SG_LEN                                RBA_REG_STDBY_CTU_UL(1)

/* RBA_REG_STDBY_CTU_0_CTU_CFGSR1_NUM_ADC (RO) */
#define RBA_REG_STDBY_CTU_0_CTU_CFGSR1_NUM_ADC_POS                         RBA_REG_STDBY_CTU_UL(0)
#define RBA_REG_STDBY_CTU_0_CTU_CFGSR1_NUM_ADC_LEN                         RBA_REG_STDBY_CTU_UL(5)

/* RBA_REG_STDBY_CTU_0_CTU_CFGSR1_ADC_DATA_W (RO) */
#define RBA_REG_STDBY_CTU_0_CTU_CFGSR1_ADC_DATA_W_POS                      RBA_REG_STDBY_CTU_UL(5)
#define RBA_REG_STDBY_CTU_0_CTU_CFGSR1_ADC_DATA_W_LEN                      RBA_REG_STDBY_CTU_UL(3)

/* RBA_REG_STDBY_CTU_0_CTU_CFGSR1_NUM_COMMANDS (RO) */
#define RBA_REG_STDBY_CTU_0_CTU_CFGSR1_NUM_COMMANDS_POS                    RBA_REG_STDBY_CTU_UL(8)
#define RBA_REG_STDBY_CTU_0_CTU_CFGSR1_NUM_COMMANDS_LEN                    RBA_REG_STDBY_CTU_UL(8)

/* RBA_REG_STDBY_CTU_0_CTU_CFGSR1_MAX_CONCURRENT (RO) */
#define RBA_REG_STDBY_CTU_0_CTU_CFGSR1_MAX_CONCURRENT_POS                  RBA_REG_STDBY_CTU_UL(16)
#define RBA_REG_STDBY_CTU_0_CTU_CFGSR1_MAX_CONCURRENT_LEN                  RBA_REG_STDBY_CTU_UL(5)

/* RBA_REG_STDBY_CTU_0_CTU_CFGSR1_NUM_FIFO (RO) */
#define RBA_REG_STDBY_CTU_0_CTU_CFGSR1_NUM_FIFO_POS                        RBA_REG_STDBY_CTU_UL(21)
#define RBA_REG_STDBY_CTU_0_CTU_CFGSR1_NUM_FIFO_LEN                        RBA_REG_STDBY_CTU_UL(2)

/* RBA_REG_STDBY_CTU_0_CTU_CFGSR1_NUM_TRIG (RO) */
#define RBA_REG_STDBY_CTU_0_CTU_CFGSR1_NUM_TRIG_POS                        RBA_REG_STDBY_CTU_UL(23)
#define RBA_REG_STDBY_CTU_0_CTU_CFGSR1_NUM_TRIG_LEN                        RBA_REG_STDBY_CTU_UL(2)

/* RBA_REG_STDBY_CTU_0_CTU_CFGSR1_ADC_CH_WIDTH (RO) */
#define RBA_REG_STDBY_CTU_0_CTU_CFGSR1_ADC_CH_WIDTH_POS                    RBA_REG_STDBY_CTU_UL(25)
#define RBA_REG_STDBY_CTU_0_CTU_CFGSR1_ADC_CH_WIDTH_LEN                    RBA_REG_STDBY_CTU_UL(2)

/* RBA_REG_STDBY_CTU_0_CTU_CFGSR2_FIFO0_DEPTH (RO) */
#define RBA_REG_STDBY_CTU_0_CTU_CFGSR2_FIFO0_DEPTH_POS                     RBA_REG_STDBY_CTU_UL(0)
#define RBA_REG_STDBY_CTU_0_CTU_CFGSR2_FIFO0_DEPTH_LEN                     RBA_REG_STDBY_CTU_UL(2)

/* RBA_REG_STDBY_CTU_0_CTU_CFGSR2_FIFO1_DEPTH (RO) */
#define RBA_REG_STDBY_CTU_0_CTU_CFGSR2_FIFO1_DEPTH_POS                     RBA_REG_STDBY_CTU_UL(2)
#define RBA_REG_STDBY_CTU_0_CTU_CFGSR2_FIFO1_DEPTH_LEN                     RBA_REG_STDBY_CTU_UL(2)

/* RBA_REG_STDBY_CTU_0_CTU_CFGSR2_FIFO2_DEPTH (RO) */
#define RBA_REG_STDBY_CTU_0_CTU_CFGSR2_FIFO2_DEPTH_POS                     RBA_REG_STDBY_CTU_UL(4)
#define RBA_REG_STDBY_CTU_0_CTU_CFGSR2_FIFO2_DEPTH_LEN                     RBA_REG_STDBY_CTU_UL(2)

/* RBA_REG_STDBY_CTU_0_CTU_CFGSR2_FIFO3_DEPTH (RO) */
#define RBA_REG_STDBY_CTU_0_CTU_CFGSR2_FIFO3_DEPTH_POS                     RBA_REG_STDBY_CTU_UL(6)
#define RBA_REG_STDBY_CTU_0_CTU_CFGSR2_FIFO3_DEPTH_LEN                     RBA_REG_STDBY_CTU_UL(2)

/* RBA_REG_STDBY_CTU_0_CTU_EXPECTED_1_CTU_EXPECTED_X (RW) */
#define RBA_REG_STDBY_CTU_0_CTU_EXPECTED_1_CTU_EXPECTED_X_POS              RBA_REG_STDBY_CTU_UL(0)
#define RBA_REG_STDBY_CTU_0_CTU_EXPECTED_1_CTU_EXPECTED_X_LEN              RBA_REG_STDBY_CTU_UL(16)

/* RBA_REG_STDBY_CTU_0_CTU_EXPECTED_2_CTU_EXPECTED_X (RW) */
#define RBA_REG_STDBY_CTU_0_CTU_EXPECTED_2_CTU_EXPECTED_X_POS              RBA_REG_STDBY_CTU_UL(0)
#define RBA_REG_STDBY_CTU_0_CTU_EXPECTED_2_CTU_EXPECTED_X_LEN              RBA_REG_STDBY_CTU_UL(16)

/* RBA_REG_STDBY_CTU_0_CTU_EXPECTED_3_CTU_EXPECTED_X (RW) */
#define RBA_REG_STDBY_CTU_0_CTU_EXPECTED_3_CTU_EXPECTED_X_POS              RBA_REG_STDBY_CTU_UL(0)
#define RBA_REG_STDBY_CTU_0_CTU_EXPECTED_3_CTU_EXPECTED_X_LEN              RBA_REG_STDBY_CTU_UL(16)

/* RBA_REG_STDBY_CTU_0_CTU_EXPECTED_4_CTU_EXPECTED_X (RW) */
#define RBA_REG_STDBY_CTU_0_CTU_EXPECTED_4_CTU_EXPECTED_X_POS              RBA_REG_STDBY_CTU_UL(0)
#define RBA_REG_STDBY_CTU_0_CTU_EXPECTED_4_CTU_EXPECTED_X_LEN              RBA_REG_STDBY_CTU_UL(16)

/* RBA_REG_STDBY_CTU_0_CTU_CNT_RANGE_1_CTU_CNT_RANGE_X (RW) */
#define RBA_REG_STDBY_CTU_0_CTU_CNT_RANGE_1_CTU_CNT_RANGE_X_POS            RBA_REG_STDBY_CTU_UL(0)
#define RBA_REG_STDBY_CTU_0_CTU_CNT_RANGE_1_CTU_CNT_RANGE_X_LEN            RBA_REG_STDBY_CTU_UL(8)

/* RBA_REG_STDBY_CTU_0_CTU_CNT_RANGE_2_CTU_CNT_RANGE_X (RW) */
#define RBA_REG_STDBY_CTU_0_CTU_CNT_RANGE_2_CTU_CNT_RANGE_X_POS            RBA_REG_STDBY_CTU_UL(0)
#define RBA_REG_STDBY_CTU_0_CTU_CNT_RANGE_2_CTU_CNT_RANGE_X_LEN            RBA_REG_STDBY_CTU_UL(8)

/* RBA_REG_STDBY_CTU_0_CTU_CNT_RANGE_3_CTU_CNT_RANGE_X (RW) */
#define RBA_REG_STDBY_CTU_0_CTU_CNT_RANGE_3_CTU_CNT_RANGE_X_POS            RBA_REG_STDBY_CTU_UL(0)
#define RBA_REG_STDBY_CTU_0_CTU_CNT_RANGE_3_CTU_CNT_RANGE_X_LEN            RBA_REG_STDBY_CTU_UL(8)

/* RBA_REG_STDBY_CTU_0_CTU_CNT_RANGE_4_CTU_CNT_RANGE_X (RW) */
#define RBA_REG_STDBY_CTU_0_CTU_CNT_RANGE_4_CTU_CNT_RANGE_X_POS            RBA_REG_STDBY_CTU_UL(0)
#define RBA_REG_STDBY_CTU_0_CTU_CNT_RANGE_4_CTU_CNT_RANGE_X_LEN            RBA_REG_STDBY_CTU_UL(8)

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
