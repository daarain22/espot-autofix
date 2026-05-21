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

 #ifndef RBA_PASS_JDP_DEV3_C2_H
 #define RBA_PASS_JDP_DEV3_C2_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_PASS_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module PASS on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 LCSTAT;                                          //[0xFFFF4000] : Life Cycle Status Register
    volatile uint32 RESERVED0[1];                                    //[0xFFFF4004...0xFFFF4007] : reserved space
    volatile uint32 CHSEL;                                           //[0xFFFF4008] : Challenge Selector Register
    volatile uint32 RESERVED1[1];                                    //[0xFFFF400C...0xFFFF400F] : reserved space
    volatile uint32 CSTAT;                                           //[0xFFFF4010] : Challenge Status Register
    volatile uint32 RESERVED2[3];                                    //[0xFFFF4014...0xFFFF401F] : reserved space
    volatile uint32 CIN[8];                                          //[0xFFFF4020...0xFFFF403C] : Challenge Input Register
    volatile uint32 RESERVED3[36];                                   //[0xFFFF4040...0xFFFF40CF] : reserved space
    volatile uint32 CJE;                                             //[0xFFFF40D0] : Clock Jitter Enable
    volatile uint32 RESERVED4[11];                                   //[0xFFFF40D4...0xFFFF40FF] : reserved space
    volatile uint32 LOCK0_PG0;                                       //[0xFFFF4100] : Challenge Input Register
    volatile uint32 LOCK1_PG0;                                       //[0xFFFF4104] : Challenge Input Register
    volatile uint32 LOCK2_PG0;                                       //[0xFFFF4108] : Challenge Input Register
    volatile uint32 LOCK3_PG0;                                       //[0xFFFF410C] : Challenge Input Register
    volatile uint32 LOCK0_PG1;                                       //[0xFFFF4110] : Flash memory correctable error reporting table status register
    volatile uint32 LOCK1_PG1;                                       //[0xFFFF4114] : Challenge Selector Register
    volatile uint32 LOCK2_PG1;                                       //[0xFFFF4118] : Challenge Input Register
    volatile uint32 LOCK3_PG1;                                       //[0xFFFF411C] : Challenge Input Register
    volatile uint32 LOCK0_PG2;                                       //[0xFFFF4120] : Challenge Input Register
    volatile uint32 LOCK1_PG2;                                       //[0xFFFF4124] : Challenge Status Register
    volatile uint32 LOCK2_PG2;                                       //[0xFFFF4128] : Challenge Input Register
    volatile uint32 LOCK3_PG2;                                       //[0xFFFF412C] : Challenge Input Register
    volatile uint32 LOCK0_PG3;                                       //[0xFFFF4130] : Challenge Input Register
    volatile uint32 LOCK1_PG3;                                       //[0xFFFF4134] : Challenge Input Register
    volatile uint32 LOCK2_PG3;                                       //[0xFFFF4138] : Challenge Status Register
    volatile uint32 LOCK3_PG3;                                       //[0xFFFF413C] : Challenge Status Register
} rba_Reg_PASS_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_PASS_tst PASS            RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_PASS_LCSTAT_LIFE (RW) */
#define RBA_REG_PASS_LCSTAT_LIFE_POS                                       RBA_REG_PASS_UL(0)
#define RBA_REG_PASS_LCSTAT_LIFE_LEN                                       RBA_REG_PASS_UL(3)

/* RBA_REG_PASS_LCSTAT_JUN (RO) */
#define RBA_REG_PASS_LCSTAT_JUN_POS                                        RBA_REG_PASS_UL(30)
#define RBA_REG_PASS_LCSTAT_JUN_LEN                                        RBA_REG_PASS_UL(1)

/* RBA_REG_PASS_LCSTAT_CNS (RO) */
#define RBA_REG_PASS_LCSTAT_CNS_POS                                        RBA_REG_PASS_UL(31)
#define RBA_REG_PASS_LCSTAT_CNS_LEN                                        RBA_REG_PASS_UL(1)

/* RBA_REG_PASS_CHSEL_GRP (RW) */
#define RBA_REG_PASS_CHSEL_GRP_POS                                         RBA_REG_PASS_UL(0)
#define RBA_REG_PASS_CHSEL_GRP_LEN                                         RBA_REG_PASS_UL(2)

/* RBA_REG_PASS_CSTAT_CMST (RO) */
#define RBA_REG_PASS_CSTAT_CMST_POS                                        RBA_REG_PASS_UL(0)
#define RBA_REG_PASS_CSTAT_CMST_LEN                                        RBA_REG_PASS_UL(4)

/* RBA_REG_PASS_CINx_PW32 (WO) */
#define RBA_REG_PASS_CINx_PW32_POS                                         RBA_REG_PASS_UL(0)
#define RBA_REG_PASS_CINx_PW32_LEN                                         RBA_REG_PASS_UL(32)

/* RBA_REG_PASS_CJE_CJE (RW) */
#define RBA_REG_PASS_CJE_CJE_POS                                           RBA_REG_PASS_UL(0)
#define RBA_REG_PASS_CJE_CJE_LEN                                           RBA_REG_PASS_UL(1)

/* RBA_REG_PASS_LOCK0_PG0_MIDLOCK (RW) */
#define RBA_REG_PASS_LOCK0_PG0_MIDLOCK_POS                                 RBA_REG_PASS_UL(0)
#define RBA_REG_PASS_LOCK0_PG0_MIDLOCK_LEN                                 RBA_REG_PASS_UL(16)

/* RBA_REG_PASS_LOCK0_PG0_LOWLOCK (RW) */
#define RBA_REG_PASS_LOCK0_PG0_LOWLOCK_POS                                 RBA_REG_PASS_UL(16)
#define RBA_REG_PASS_LOCK0_PG0_LOWLOCK_LEN                                 RBA_REG_PASS_UL(14)

/* RBA_REG_PASS_LOCK0_PG0_ATSL (RW) */
#define RBA_REG_PASS_LOCK0_PG0_ATSL_POS                                    RBA_REG_PASS_UL(30)
#define RBA_REG_PASS_LOCK0_PG0_ATSL_LEN                                    RBA_REG_PASS_UL(1)

/* RBA_REG_PASS_LOCK0_PG0_TSLOCK (RW) */
#define RBA_REG_PASS_LOCK0_PG0_TSLOCK_POS                                  RBA_REG_PASS_UL(31)
#define RBA_REG_PASS_LOCK0_PG0_TSLOCK_LEN                                  RBA_REG_PASS_UL(1)

/* RBA_REG_PASS_LOCK1_PG0_HIGHLOCK (RW) */
#define RBA_REG_PASS_LOCK1_PG0_HIGHLOCK_POS                                RBA_REG_PASS_UL(0)
#define RBA_REG_PASS_LOCK1_PG0_HIGHLOCK_LEN                                RBA_REG_PASS_UL(16)

/* RBA_REG_PASS_LOCK2_PG0_L_256LCK (RW) */
#define RBA_REG_PASS_LOCK2_PG0_L_256LCK_POS                                RBA_REG_PASS_UL(0)
#define RBA_REG_PASS_LOCK2_PG0_L_256LCK_LEN                                RBA_REG_PASS_UL(32)

/* RBA_REG_PASS_LOCK3_PG0_U_256LCK (RW) */
#define RBA_REG_PASS_LOCK3_PG0_U_256LCK_POS                                RBA_REG_PASS_UL(0)
#define RBA_REG_PASS_LOCK3_PG0_U_256LCK_LEN                                RBA_REG_PASS_UL(16)

/* RBA_REG_PASS_LOCK3_PG0_RL0 (RW) */
#define RBA_REG_PASS_LOCK3_PG0_RL0_POS                                     RBA_REG_PASS_UL(16)
#define RBA_REG_PASS_LOCK3_PG0_RL0_LEN                                     RBA_REG_PASS_UL(1)

/* RBA_REG_PASS_LOCK3_PG0_RL1 (RW) */
#define RBA_REG_PASS_LOCK3_PG0_RL1_POS                                     RBA_REG_PASS_UL(17)
#define RBA_REG_PASS_LOCK3_PG0_RL1_LEN                                     RBA_REG_PASS_UL(1)

/* RBA_REG_PASS_LOCK3_PG0_RL2 (RW) */
#define RBA_REG_PASS_LOCK3_PG0_RL2_POS                                     RBA_REG_PASS_UL(18)
#define RBA_REG_PASS_LOCK3_PG0_RL2_LEN                                     RBA_REG_PASS_UL(1)

/* RBA_REG_PASS_LOCK3_PG0_RL3 (RW) */
#define RBA_REG_PASS_LOCK3_PG0_RL3_POS                                     RBA_REG_PASS_UL(19)
#define RBA_REG_PASS_LOCK3_PG0_RL3_LEN                                     RBA_REG_PASS_UL(1)

/* RBA_REG_PASS_LOCK3_PG0_RL4 (RW) */
#define RBA_REG_PASS_LOCK3_PG0_RL4_POS                                     RBA_REG_PASS_UL(20)
#define RBA_REG_PASS_LOCK3_PG0_RL4_LEN                                     RBA_REG_PASS_UL(1)

/* RBA_REG_PASS_LOCK3_PG0_MSTR (RO) */
#define RBA_REG_PASS_LOCK3_PG0_MSTR_POS                                    RBA_REG_PASS_UL(24)
#define RBA_REG_PASS_LOCK3_PG0_MSTR_LEN                                    RBA_REG_PASS_UL(4)

/* RBA_REG_PASS_LOCK3_PG0_MO (RW) */
#define RBA_REG_PASS_LOCK3_PG0_MO_POS                                      RBA_REG_PASS_UL(29)
#define RBA_REG_PASS_LOCK3_PG0_MO_LEN                                      RBA_REG_PASS_UL(1)

/* RBA_REG_PASS_LOCK3_PG0_DBL (RW) */
#define RBA_REG_PASS_LOCK3_PG0_DBL_POS                                     RBA_REG_PASS_UL(30)
#define RBA_REG_PASS_LOCK3_PG0_DBL_LEN                                     RBA_REG_PASS_UL(1)

/* RBA_REG_PASS_LOCK3_PG0_PGL (RW) */
#define RBA_REG_PASS_LOCK3_PG0_PGL_POS                                     RBA_REG_PASS_UL(31)
#define RBA_REG_PASS_LOCK3_PG0_PGL_LEN                                     RBA_REG_PASS_UL(1)

/* RBA_REG_PASS_LOCK0_PG1_MIDLOCK (RW) */
#define RBA_REG_PASS_LOCK0_PG1_MIDLOCK_POS                                 RBA_REG_PASS_UL(0)
#define RBA_REG_PASS_LOCK0_PG1_MIDLOCK_LEN                                 RBA_REG_PASS_UL(16)

/* RBA_REG_PASS_LOCK0_PG1_LOWLOCK (RW) */
#define RBA_REG_PASS_LOCK0_PG1_LOWLOCK_POS                                 RBA_REG_PASS_UL(16)
#define RBA_REG_PASS_LOCK0_PG1_LOWLOCK_LEN                                 RBA_REG_PASS_UL(14)

/* RBA_REG_PASS_LOCK0_PG1_ATSL (RW) */
#define RBA_REG_PASS_LOCK0_PG1_ATSL_POS                                    RBA_REG_PASS_UL(30)
#define RBA_REG_PASS_LOCK0_PG1_ATSL_LEN                                    RBA_REG_PASS_UL(1)

/* RBA_REG_PASS_LOCK0_PG1_TSLOCK (RW) */
#define RBA_REG_PASS_LOCK0_PG1_TSLOCK_POS                                  RBA_REG_PASS_UL(31)
#define RBA_REG_PASS_LOCK0_PG1_TSLOCK_LEN                                  RBA_REG_PASS_UL(1)

/* RBA_REG_PASS_LOCK1_PG1_HIGHLOCK (RW) */
#define RBA_REG_PASS_LOCK1_PG1_HIGHLOCK_POS                                RBA_REG_PASS_UL(0)
#define RBA_REG_PASS_LOCK1_PG1_HIGHLOCK_LEN                                RBA_REG_PASS_UL(16)

/* RBA_REG_PASS_LOCK2_PG1_L_256LCK (RW) */
#define RBA_REG_PASS_LOCK2_PG1_L_256LCK_POS                                RBA_REG_PASS_UL(0)
#define RBA_REG_PASS_LOCK2_PG1_L_256LCK_LEN                                RBA_REG_PASS_UL(32)

/* RBA_REG_PASS_LOCK3_PG1_U_256LCK (RW) */
#define RBA_REG_PASS_LOCK3_PG1_U_256LCK_POS                                RBA_REG_PASS_UL(0)
#define RBA_REG_PASS_LOCK3_PG1_U_256LCK_LEN                                RBA_REG_PASS_UL(16)

/* RBA_REG_PASS_LOCK3_PG1_RL0 (RW) */
#define RBA_REG_PASS_LOCK3_PG1_RL0_POS                                     RBA_REG_PASS_UL(16)
#define RBA_REG_PASS_LOCK3_PG1_RL0_LEN                                     RBA_REG_PASS_UL(1)

/* RBA_REG_PASS_LOCK3_PG1_RL1 (RW) */
#define RBA_REG_PASS_LOCK3_PG1_RL1_POS                                     RBA_REG_PASS_UL(17)
#define RBA_REG_PASS_LOCK3_PG1_RL1_LEN                                     RBA_REG_PASS_UL(1)

/* RBA_REG_PASS_LOCK3_PG1_RL2 (RW) */
#define RBA_REG_PASS_LOCK3_PG1_RL2_POS                                     RBA_REG_PASS_UL(18)
#define RBA_REG_PASS_LOCK3_PG1_RL2_LEN                                     RBA_REG_PASS_UL(1)

/* RBA_REG_PASS_LOCK3_PG1_RL3 (RW) */
#define RBA_REG_PASS_LOCK3_PG1_RL3_POS                                     RBA_REG_PASS_UL(19)
#define RBA_REG_PASS_LOCK3_PG1_RL3_LEN                                     RBA_REG_PASS_UL(1)

/* RBA_REG_PASS_LOCK3_PG1_RL4 (RW) */
#define RBA_REG_PASS_LOCK3_PG1_RL4_POS                                     RBA_REG_PASS_UL(20)
#define RBA_REG_PASS_LOCK3_PG1_RL4_LEN                                     RBA_REG_PASS_UL(1)

/* RBA_REG_PASS_LOCK3_PG1_MSTR (RO) */
#define RBA_REG_PASS_LOCK3_PG1_MSTR_POS                                    RBA_REG_PASS_UL(24)
#define RBA_REG_PASS_LOCK3_PG1_MSTR_LEN                                    RBA_REG_PASS_UL(4)

/* RBA_REG_PASS_LOCK3_PG1_MO (RW) */
#define RBA_REG_PASS_LOCK3_PG1_MO_POS                                      RBA_REG_PASS_UL(29)
#define RBA_REG_PASS_LOCK3_PG1_MO_LEN                                      RBA_REG_PASS_UL(1)

/* RBA_REG_PASS_LOCK3_PG1_DBL (RW) */
#define RBA_REG_PASS_LOCK3_PG1_DBL_POS                                     RBA_REG_PASS_UL(30)
#define RBA_REG_PASS_LOCK3_PG1_DBL_LEN                                     RBA_REG_PASS_UL(1)

/* RBA_REG_PASS_LOCK3_PG1_PGL (RW) */
#define RBA_REG_PASS_LOCK3_PG1_PGL_POS                                     RBA_REG_PASS_UL(31)
#define RBA_REG_PASS_LOCK3_PG1_PGL_LEN                                     RBA_REG_PASS_UL(1)

/* RBA_REG_PASS_LOCK0_PG2_MIDLOCK (RW) */
#define RBA_REG_PASS_LOCK0_PG2_MIDLOCK_POS                                 RBA_REG_PASS_UL(0)
#define RBA_REG_PASS_LOCK0_PG2_MIDLOCK_LEN                                 RBA_REG_PASS_UL(16)

/* RBA_REG_PASS_LOCK0_PG2_LOWLOCK (RW) */
#define RBA_REG_PASS_LOCK0_PG2_LOWLOCK_POS                                 RBA_REG_PASS_UL(16)
#define RBA_REG_PASS_LOCK0_PG2_LOWLOCK_LEN                                 RBA_REG_PASS_UL(14)

/* RBA_REG_PASS_LOCK0_PG2_ATSL (RW) */
#define RBA_REG_PASS_LOCK0_PG2_ATSL_POS                                    RBA_REG_PASS_UL(30)
#define RBA_REG_PASS_LOCK0_PG2_ATSL_LEN                                    RBA_REG_PASS_UL(1)

/* RBA_REG_PASS_LOCK0_PG2_TSLOCK (RW) */
#define RBA_REG_PASS_LOCK0_PG2_TSLOCK_POS                                  RBA_REG_PASS_UL(31)
#define RBA_REG_PASS_LOCK0_PG2_TSLOCK_LEN                                  RBA_REG_PASS_UL(1)

/* RBA_REG_PASS_LOCK1_PG2_HIGHLOCK (RW) */
#define RBA_REG_PASS_LOCK1_PG2_HIGHLOCK_POS                                RBA_REG_PASS_UL(0)
#define RBA_REG_PASS_LOCK1_PG2_HIGHLOCK_LEN                                RBA_REG_PASS_UL(16)

/* RBA_REG_PASS_LOCK2_PG2_L_256LCK (RW) */
#define RBA_REG_PASS_LOCK2_PG2_L_256LCK_POS                                RBA_REG_PASS_UL(0)
#define RBA_REG_PASS_LOCK2_PG2_L_256LCK_LEN                                RBA_REG_PASS_UL(32)

/* RBA_REG_PASS_LOCK3_PG2_U_256LCK (RW) */
#define RBA_REG_PASS_LOCK3_PG2_U_256LCK_POS                                RBA_REG_PASS_UL(0)
#define RBA_REG_PASS_LOCK3_PG2_U_256LCK_LEN                                RBA_REG_PASS_UL(16)

/* RBA_REG_PASS_LOCK3_PG2_RL0 (RW) */
#define RBA_REG_PASS_LOCK3_PG2_RL0_POS                                     RBA_REG_PASS_UL(16)
#define RBA_REG_PASS_LOCK3_PG2_RL0_LEN                                     RBA_REG_PASS_UL(1)

/* RBA_REG_PASS_LOCK3_PG2_RL1 (RW) */
#define RBA_REG_PASS_LOCK3_PG2_RL1_POS                                     RBA_REG_PASS_UL(17)
#define RBA_REG_PASS_LOCK3_PG2_RL1_LEN                                     RBA_REG_PASS_UL(1)

/* RBA_REG_PASS_LOCK3_PG2_RL2 (RW) */
#define RBA_REG_PASS_LOCK3_PG2_RL2_POS                                     RBA_REG_PASS_UL(18)
#define RBA_REG_PASS_LOCK3_PG2_RL2_LEN                                     RBA_REG_PASS_UL(1)

/* RBA_REG_PASS_LOCK3_PG2_RL3 (RW) */
#define RBA_REG_PASS_LOCK3_PG2_RL3_POS                                     RBA_REG_PASS_UL(19)
#define RBA_REG_PASS_LOCK3_PG2_RL3_LEN                                     RBA_REG_PASS_UL(1)

/* RBA_REG_PASS_LOCK3_PG2_RL4 (RW) */
#define RBA_REG_PASS_LOCK3_PG2_RL4_POS                                     RBA_REG_PASS_UL(20)
#define RBA_REG_PASS_LOCK3_PG2_RL4_LEN                                     RBA_REG_PASS_UL(1)

/* RBA_REG_PASS_LOCK3_PG2_MSTR (RO) */
#define RBA_REG_PASS_LOCK3_PG2_MSTR_POS                                    RBA_REG_PASS_UL(24)
#define RBA_REG_PASS_LOCK3_PG2_MSTR_LEN                                    RBA_REG_PASS_UL(4)

/* RBA_REG_PASS_LOCK3_PG2_MO (RW) */
#define RBA_REG_PASS_LOCK3_PG2_MO_POS                                      RBA_REG_PASS_UL(29)
#define RBA_REG_PASS_LOCK3_PG2_MO_LEN                                      RBA_REG_PASS_UL(1)

/* RBA_REG_PASS_LOCK3_PG2_DBL (RW) */
#define RBA_REG_PASS_LOCK3_PG2_DBL_POS                                     RBA_REG_PASS_UL(30)
#define RBA_REG_PASS_LOCK3_PG2_DBL_LEN                                     RBA_REG_PASS_UL(1)

/* RBA_REG_PASS_LOCK3_PG2_PGL (RW) */
#define RBA_REG_PASS_LOCK3_PG2_PGL_POS                                     RBA_REG_PASS_UL(31)
#define RBA_REG_PASS_LOCK3_PG2_PGL_LEN                                     RBA_REG_PASS_UL(1)

/* RBA_REG_PASS_LOCK0_PG3_MIDLOCK (RW) */
#define RBA_REG_PASS_LOCK0_PG3_MIDLOCK_POS                                 RBA_REG_PASS_UL(0)
#define RBA_REG_PASS_LOCK0_PG3_MIDLOCK_LEN                                 RBA_REG_PASS_UL(16)

/* RBA_REG_PASS_LOCK0_PG3_LOWLOCK (RW) */
#define RBA_REG_PASS_LOCK0_PG3_LOWLOCK_POS                                 RBA_REG_PASS_UL(16)
#define RBA_REG_PASS_LOCK0_PG3_LOWLOCK_LEN                                 RBA_REG_PASS_UL(14)

/* RBA_REG_PASS_LOCK0_PG3_ATSL (RW) */
#define RBA_REG_PASS_LOCK0_PG3_ATSL_POS                                    RBA_REG_PASS_UL(30)
#define RBA_REG_PASS_LOCK0_PG3_ATSL_LEN                                    RBA_REG_PASS_UL(1)

/* RBA_REG_PASS_LOCK0_PG3_TSLOCK (RW) */
#define RBA_REG_PASS_LOCK0_PG3_TSLOCK_POS                                  RBA_REG_PASS_UL(31)
#define RBA_REG_PASS_LOCK0_PG3_TSLOCK_LEN                                  RBA_REG_PASS_UL(1)

/* RBA_REG_PASS_LOCK1_PG3_HIGHLOCK (RW) */
#define RBA_REG_PASS_LOCK1_PG3_HIGHLOCK_POS                                RBA_REG_PASS_UL(0)
#define RBA_REG_PASS_LOCK1_PG3_HIGHLOCK_LEN                                RBA_REG_PASS_UL(16)

/* RBA_REG_PASS_LOCK2_PG3_L_256LCK (RW) */
#define RBA_REG_PASS_LOCK2_PG3_L_256LCK_POS                                RBA_REG_PASS_UL(0)
#define RBA_REG_PASS_LOCK2_PG3_L_256LCK_LEN                                RBA_REG_PASS_UL(32)

/* RBA_REG_PASS_LOCK3_PG3_U_256LCK (RW) */
#define RBA_REG_PASS_LOCK3_PG3_U_256LCK_POS                                RBA_REG_PASS_UL(0)
#define RBA_REG_PASS_LOCK3_PG3_U_256LCK_LEN                                RBA_REG_PASS_UL(16)

/* RBA_REG_PASS_LOCK3_PG3_RL0 (RW) */
#define RBA_REG_PASS_LOCK3_PG3_RL0_POS                                     RBA_REG_PASS_UL(16)
#define RBA_REG_PASS_LOCK3_PG3_RL0_LEN                                     RBA_REG_PASS_UL(1)

/* RBA_REG_PASS_LOCK3_PG3_RL1 (RW) */
#define RBA_REG_PASS_LOCK3_PG3_RL1_POS                                     RBA_REG_PASS_UL(17)
#define RBA_REG_PASS_LOCK3_PG3_RL1_LEN                                     RBA_REG_PASS_UL(1)

/* RBA_REG_PASS_LOCK3_PG3_RL2 (RW) */
#define RBA_REG_PASS_LOCK3_PG3_RL2_POS                                     RBA_REG_PASS_UL(18)
#define RBA_REG_PASS_LOCK3_PG3_RL2_LEN                                     RBA_REG_PASS_UL(1)

/* RBA_REG_PASS_LOCK3_PG3_RL3 (RW) */
#define RBA_REG_PASS_LOCK3_PG3_RL3_POS                                     RBA_REG_PASS_UL(19)
#define RBA_REG_PASS_LOCK3_PG3_RL3_LEN                                     RBA_REG_PASS_UL(1)

/* RBA_REG_PASS_LOCK3_PG3_RL4 (RW) */
#define RBA_REG_PASS_LOCK3_PG3_RL4_POS                                     RBA_REG_PASS_UL(20)
#define RBA_REG_PASS_LOCK3_PG3_RL4_LEN                                     RBA_REG_PASS_UL(1)

/* RBA_REG_PASS_LOCK3_PG3_MSTR (RO) */
#define RBA_REG_PASS_LOCK3_PG3_MSTR_POS                                    RBA_REG_PASS_UL(24)
#define RBA_REG_PASS_LOCK3_PG3_MSTR_LEN                                    RBA_REG_PASS_UL(4)

/* RBA_REG_PASS_LOCK3_PG3_MO (RW) */
#define RBA_REG_PASS_LOCK3_PG3_MO_POS                                      RBA_REG_PASS_UL(29)
#define RBA_REG_PASS_LOCK3_PG3_MO_LEN                                      RBA_REG_PASS_UL(1)

/* RBA_REG_PASS_LOCK3_PG3_DBL (RW) */
#define RBA_REG_PASS_LOCK3_PG3_DBL_POS                                     RBA_REG_PASS_UL(30)
#define RBA_REG_PASS_LOCK3_PG3_DBL_LEN                                     RBA_REG_PASS_UL(1)

/* RBA_REG_PASS_LOCK3_PG3_PGL (RW) */
#define RBA_REG_PASS_LOCK3_PG3_PGL_POS                                     RBA_REG_PASS_UL(31)
#define RBA_REG_PASS_LOCK3_PG3_PGL_LEN                                     RBA_REG_PASS_UL(1)

/* Compatibility macros */
/* RBA_REG_PASS_LOCK2_PG0_256LCK_L (RW) */
#define RBA_REG_PASS_LOCK2_PG0_256LCK_L_POS                                RBA_REG_PASS_UL(0)
#define RBA_REG_PASS_LOCK2_PG0_256LCK_L_LEN                                RBA_REG_PASS_UL(32)

/* RBA_REG_PASS_LOCK3_PG0_256LCK_U (RW) */
#define RBA_REG_PASS_LOCK3_PG0_256LCK_U_POS                                RBA_REG_PASS_UL(0)
#define RBA_REG_PASS_LOCK3_PG0_256LCK_U_LEN                                RBA_REG_PASS_UL(16)

/* RBA_REG_PASS_LOCK2_PG1_256LCK_L (RW) */
#define RBA_REG_PASS_LOCK2_PG1_256LCK_L_POS                                RBA_REG_PASS_UL(0)
#define RBA_REG_PASS_LOCK2_PG1_256LCK_L_LEN                                RBA_REG_PASS_UL(32)

/* RBA_REG_PASS_LOCK3_PG1_256LCK_U (RW) */
#define RBA_REG_PASS_LOCK3_PG1_256LCK_U_POS                                RBA_REG_PASS_UL(0)
#define RBA_REG_PASS_LOCK3_PG1_256LCK_U_LEN                                RBA_REG_PASS_UL(16)

/* RBA_REG_PASS_LOCK2_PG2_256LCK_L (RW) */
#define RBA_REG_PASS_LOCK2_PG2_256LCK_L_POS                                RBA_REG_PASS_UL(0)
#define RBA_REG_PASS_LOCK2_PG2_256LCK_L_LEN                                RBA_REG_PASS_UL(32)

/* RBA_REG_PASS_LOCK3_PG2_256LCK_U (RW) */
#define RBA_REG_PASS_LOCK3_PG2_256LCK_U_POS                                RBA_REG_PASS_UL(0)
#define RBA_REG_PASS_LOCK3_PG2_256LCK_U_LEN                                RBA_REG_PASS_UL(16)

/* RBA_REG_PASS_LOCK2_PG3_256LCK_L (RW) */
#define RBA_REG_PASS_LOCK2_PG3_256LCK_L_POS                                RBA_REG_PASS_UL(0)
#define RBA_REG_PASS_LOCK2_PG3_256LCK_L_LEN                                RBA_REG_PASS_UL(32)

/* RBA_REG_PASS_LOCK3_PG3_256LCK_U (RW) */
#define RBA_REG_PASS_LOCK3_PG3_256LCK_U_POS                                RBA_REG_PASS_UL(0)
#define RBA_REG_PASS_LOCK3_PG3_256LCK_U_LEN                                RBA_REG_PASS_UL(16)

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
