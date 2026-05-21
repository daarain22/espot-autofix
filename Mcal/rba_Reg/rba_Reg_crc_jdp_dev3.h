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

#ifndef RBA_CRC_JDP_DEV3_H
#define RBA_CRC_JDP_DEV3_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_CRC_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module CRC on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 CFG1;                                            //[0xFBF64000] : CRC Configuration Register Context
    volatile uint32 INP1;                                            //[0xFBF64004] : CRC Input Register Context
    volatile uint32 CSTAT1;                                          //[0xFBF64008] : CRC Current Status Register Context
    volatile uint32 OUTP1;                                           //[0xFBF6400C] : CRC Output Register Context
    volatile uint32 CFG2;                                            //[0xFBF64010] : CRC Configuration Register Context
    volatile uint32 INP2;                                            //[0xFBF64014] : CRC Input Register Context
    volatile uint32 CSTAT2;                                          //[0xFBF64018] : CRC Current Status Register Context
    volatile uint32 OUTP2;                                           //[0xFBF6401C] : CRC Output Register Context
    volatile uint32 CFG3;                                            //[0xFBF64020] : CRC Configuration Register Context
    volatile uint32 INP3;                                            //[0xFBF64024] : CRC Input Register Context
    volatile uint32 CSTAT3;                                          //[0xFBF64028] : CRC Current Status Register Context
    volatile uint32 OUTP3;                                           //[0xFBF6402C] : CRC Output Register Context
    volatile uint32 RESERVED0[52];                                   //[0xFBF64030...0xFBF640FF] : Reserved space
    volatile uint32 OUTP_CHK1;                                       //[0xFBF64100] : CRC Output Check Register
    volatile uint32 RESERVED1[3];                                    //[0xFBF64104...0xFBF6410F] : Reserved space
    volatile uint32 OUTP_CHK2;                                       //[0xFBF64110] : CRC Output Check Register
    volatile uint32 RESERVED2[3];                                    //[0xFBF64114...0xFBF6411F] : Reserved space
    volatile uint32 OUTP_CHK3;                                       //[0xFBF64120] : CRC Output Check Register
} rba_Reg_CRC_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_CRC_tst CRC_0            RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_CRC_tst CRC_1            RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_CRC_CFG1_INV (RW) */
#define RBA_REG_CRC_CFG1_INV_POS                                           RBA_REG_CRC_UL(0)
#define RBA_REG_CRC_CFG1_INV_LEN                                           RBA_REG_CRC_UL(1)

/* RBA_REG_CRC_CFG1_SWAP (RW) */
#define RBA_REG_CRC_CFG1_SWAP_POS                                          RBA_REG_CRC_UL(1)
#define RBA_REG_CRC_CFG1_SWAP_LEN                                          RBA_REG_CRC_UL(1)

/* RBA_REG_CRC_CFG1_POLYG (RW) */
#define RBA_REG_CRC_CFG1_POLYG_POS                                         RBA_REG_CRC_UL(2)
#define RBA_REG_CRC_CFG1_POLYG_LEN                                         RBA_REG_CRC_UL(2)

/* RBA_REG_CRC_INP1_INP (RW) */
#define RBA_REG_CRC_INP1_INP_POS                                           RBA_REG_CRC_UL(0)
#define RBA_REG_CRC_INP1_INP_LEN                                           RBA_REG_CRC_UL(32)

/* RBA_REG_CRC_CSTAT1_CSTAT (RW) */
#define RBA_REG_CRC_CSTAT1_CSTAT_POS                                       RBA_REG_CRC_UL(0)
#define RBA_REG_CRC_CSTAT1_CSTAT_LEN                                       RBA_REG_CRC_UL(32)

/* RBA_REG_CRC_OUTP1_OUTP (RO) */
#define RBA_REG_CRC_OUTP1_OUTP_POS                                         RBA_REG_CRC_UL(0)
#define RBA_REG_CRC_OUTP1_OUTP_LEN                                         RBA_REG_CRC_UL(32)

/* RBA_REG_CRC_CFG2_INV (RW) */
#define RBA_REG_CRC_CFG2_INV_POS                                           RBA_REG_CRC_UL(0)
#define RBA_REG_CRC_CFG2_INV_LEN                                           RBA_REG_CRC_UL(1)

/* RBA_REG_CRC_CFG2_SWAP (RW) */
#define RBA_REG_CRC_CFG2_SWAP_POS                                          RBA_REG_CRC_UL(1)
#define RBA_REG_CRC_CFG2_SWAP_LEN                                          RBA_REG_CRC_UL(1)

/* RBA_REG_CRC_CFG2_POLYG (RW) */
#define RBA_REG_CRC_CFG2_POLYG_POS                                         RBA_REG_CRC_UL(2)
#define RBA_REG_CRC_CFG2_POLYG_LEN                                         RBA_REG_CRC_UL(2)

/* RBA_REG_CRC_INP2_INP (RW) */
#define RBA_REG_CRC_INP2_INP_POS                                           RBA_REG_CRC_UL(0)
#define RBA_REG_CRC_INP2_INP_LEN                                           RBA_REG_CRC_UL(32)

/* RBA_REG_CRC_CSTAT2_CSTAT (RW) */
#define RBA_REG_CRC_CSTAT2_CSTAT_POS                                       RBA_REG_CRC_UL(0)
#define RBA_REG_CRC_CSTAT2_CSTAT_LEN                                       RBA_REG_CRC_UL(32)

/* RBA_REG_CRC_OUTP2_OUTP (RO) */
#define RBA_REG_CRC_OUTP2_OUTP_POS                                         RBA_REG_CRC_UL(0)
#define RBA_REG_CRC_OUTP2_OUTP_LEN                                         RBA_REG_CRC_UL(32)

/* RBA_REG_CRC_CFG3_INV (RW) */
#define RBA_REG_CRC_CFG3_INV_POS                                           RBA_REG_CRC_UL(0)
#define RBA_REG_CRC_CFG3_INV_LEN                                           RBA_REG_CRC_UL(1)

/* RBA_REG_CRC_CFG3_SWAP (RW) */
#define RBA_REG_CRC_CFG3_SWAP_POS                                          RBA_REG_CRC_UL(1)
#define RBA_REG_CRC_CFG3_SWAP_LEN                                          RBA_REG_CRC_UL(1)

/* RBA_REG_CRC_CFG3_POLYG (RW) */
#define RBA_REG_CRC_CFG3_POLYG_POS                                         RBA_REG_CRC_UL(2)
#define RBA_REG_CRC_CFG3_POLYG_LEN                                         RBA_REG_CRC_UL(2)

/* RBA_REG_CRC_INP3_INP (RW) */
#define RBA_REG_CRC_INP3_INP_POS                                           RBA_REG_CRC_UL(0)
#define RBA_REG_CRC_INP3_INP_LEN                                           RBA_REG_CRC_UL(32)

/* RBA_REG_CRC_CSTAT3_CSTAT (RW) */
#define RBA_REG_CRC_CSTAT3_CSTAT_POS                                       RBA_REG_CRC_UL(0)
#define RBA_REG_CRC_CSTAT3_CSTAT_LEN                                       RBA_REG_CRC_UL(32)

/* RBA_REG_CRC_OUTP3_OUTP (RO) */
#define RBA_REG_CRC_OUTP3_OUTP_POS                                         RBA_REG_CRC_UL(0)
#define RBA_REG_CRC_OUTP3_OUTP_LEN                                         RBA_REG_CRC_UL(32)

/* RBA_REG_CRC_OUTP_CHK1_OUTP_CHK (RW) */
#define RBA_REG_CRC_OUTP_CHK1_OUTP_CHK_POS                                 RBA_REG_CRC_UL(0)
#define RBA_REG_CRC_OUTP_CHK1_OUTP_CHK_LEN                                 RBA_REG_CRC_UL(32)

/* RBA_REG_CRC_OUTP_CHK2_OUTP_CHK (RW) */
#define RBA_REG_CRC_OUTP_CHK2_OUTP_CHK_POS                                 RBA_REG_CRC_UL(0)
#define RBA_REG_CRC_OUTP_CHK2_OUTP_CHK_LEN                                 RBA_REG_CRC_UL(32)

/* RBA_REG_CRC_OUTP_CHK3_OUTP_CHK (RW) */
#define RBA_REG_CRC_OUTP_CHK3_OUTP_CHK_POS                                 RBA_REG_CRC_UL(0)
#define RBA_REG_CRC_OUTP_CHK3_OUTP_CHK_LEN                                 RBA_REG_CRC_UL(32)

/* RBA_REG_CRC_1_CFG1_INV (RW) */
#define RBA_REG_CRC_1_CFG1_INV_POS                                         RBA_REG_CRC_UL(0)
#define RBA_REG_CRC_1_CFG1_INV_LEN                                         RBA_REG_CRC_UL(1)

/* RBA_REG_CRC_1_CFG1_SWAP (RW) */
#define RBA_REG_CRC_1_CFG1_SWAP_POS                                        RBA_REG_CRC_UL(1)
#define RBA_REG_CRC_1_CFG1_SWAP_LEN                                        RBA_REG_CRC_UL(1)

/* RBA_REG_CRC_1_CFG1_POLYG (RW) */
#define RBA_REG_CRC_1_CFG1_POLYG_POS                                       RBA_REG_CRC_UL(2)
#define RBA_REG_CRC_1_CFG1_POLYG_LEN                                       RBA_REG_CRC_UL(2)

/* RBA_REG_CRC_1_INP1_INP (RW) */
#define RBA_REG_CRC_1_INP1_INP_POS                                         RBA_REG_CRC_UL(0)
#define RBA_REG_CRC_1_INP1_INP_LEN                                         RBA_REG_CRC_UL(32)

/* RBA_REG_CRC_1_CSTAT1_CSTAT (RW) */
#define RBA_REG_CRC_1_CSTAT1_CSTAT_POS                                     RBA_REG_CRC_UL(0)
#define RBA_REG_CRC_1_CSTAT1_CSTAT_LEN                                     RBA_REG_CRC_UL(32)

/* RBA_REG_CRC_1_OUTP1_OUTP (RO) */
#define RBA_REG_CRC_1_OUTP1_OUTP_POS                                       RBA_REG_CRC_UL(0)
#define RBA_REG_CRC_1_OUTP1_OUTP_LEN                                       RBA_REG_CRC_UL(32)

/* RBA_REG_CRC_1_CFG2_INV (RW) */
#define RBA_REG_CRC_1_CFG2_INV_POS                                         RBA_REG_CRC_UL(0)
#define RBA_REG_CRC_1_CFG2_INV_LEN                                         RBA_REG_CRC_UL(1)

/* RBA_REG_CRC_1_CFG2_SWAP (RW) */
#define RBA_REG_CRC_1_CFG2_SWAP_POS                                        RBA_REG_CRC_UL(1)
#define RBA_REG_CRC_1_CFG2_SWAP_LEN                                        RBA_REG_CRC_UL(1)

/* RBA_REG_CRC_1_CFG2_POLYG (RW) */
#define RBA_REG_CRC_1_CFG2_POLYG_POS                                       RBA_REG_CRC_UL(2)
#define RBA_REG_CRC_1_CFG2_POLYG_LEN                                       RBA_REG_CRC_UL(2)

/* RBA_REG_CRC_1_INP2_INP (RW) */
#define RBA_REG_CRC_1_INP2_INP_POS                                         RBA_REG_CRC_UL(0)
#define RBA_REG_CRC_1_INP2_INP_LEN                                         RBA_REG_CRC_UL(32)

/* RBA_REG_CRC_1_CSTAT2_CSTAT (RW) */
#define RBA_REG_CRC_1_CSTAT2_CSTAT_POS                                     RBA_REG_CRC_UL(0)
#define RBA_REG_CRC_1_CSTAT2_CSTAT_LEN                                     RBA_REG_CRC_UL(32)

/* RBA_REG_CRC_1_OUTP2_OUTP (RO) */
#define RBA_REG_CRC_1_OUTP2_OUTP_POS                                       RBA_REG_CRC_UL(0)
#define RBA_REG_CRC_1_OUTP2_OUTP_LEN                                       RBA_REG_CRC_UL(32)

/* RBA_REG_CRC_1_CFG3_INV (RW) */
#define RBA_REG_CRC_1_CFG3_INV_POS                                         RBA_REG_CRC_UL(0)
#define RBA_REG_CRC_1_CFG3_INV_LEN                                         RBA_REG_CRC_UL(1)

/* RBA_REG_CRC_1_CFG3_SWAP (RW) */
#define RBA_REG_CRC_1_CFG3_SWAP_POS                                        RBA_REG_CRC_UL(1)
#define RBA_REG_CRC_1_CFG3_SWAP_LEN                                        RBA_REG_CRC_UL(1)

/* RBA_REG_CRC_1_CFG3_POLYG (RW) */
#define RBA_REG_CRC_1_CFG3_POLYG_POS                                       RBA_REG_CRC_UL(2)
#define RBA_REG_CRC_1_CFG3_POLYG_LEN                                       RBA_REG_CRC_UL(2)

/* RBA_REG_CRC_1_INP3_INP (RW) */
#define RBA_REG_CRC_1_INP3_INP_POS                                         RBA_REG_CRC_UL(0)
#define RBA_REG_CRC_1_INP3_INP_LEN                                         RBA_REG_CRC_UL(32)

/* RBA_REG_CRC_1_CSTAT3_CSTAT (RW) */
#define RBA_REG_CRC_1_CSTAT3_CSTAT_POS                                     RBA_REG_CRC_UL(0)
#define RBA_REG_CRC_1_CSTAT3_CSTAT_LEN                                     RBA_REG_CRC_UL(32)

/* RBA_REG_CRC_1_OUTP3_OUTP (RO) */
#define RBA_REG_CRC_1_OUTP3_OUTP_POS                                       RBA_REG_CRC_UL(0)
#define RBA_REG_CRC_1_OUTP3_OUTP_LEN                                       RBA_REG_CRC_UL(32)

/* RBA_REG_CRC_1_OUTP_CHK1_OUTP_CHK (RW) */
#define RBA_REG_CRC_1_OUTP_CHK1_OUTP_CHK_POS                               RBA_REG_CRC_UL(0)
#define RBA_REG_CRC_1_OUTP_CHK1_OUTP_CHK_LEN                               RBA_REG_CRC_UL(32)

/* RBA_REG_CRC_1_OUTP_CHK2_OUTP_CHK (RW) */
#define RBA_REG_CRC_1_OUTP_CHK2_OUTP_CHK_POS                               RBA_REG_CRC_UL(0)
#define RBA_REG_CRC_1_OUTP_CHK2_OUTP_CHK_LEN                               RBA_REG_CRC_UL(32)

/* RBA_REG_CRC_1_OUTP_CHK3_OUTP_CHK (RW) */
#define RBA_REG_CRC_1_OUTP_CHK3_OUTP_CHK_POS                               RBA_REG_CRC_UL(0)
#define RBA_REG_CRC_1_OUTP_CHK3_OUTP_CHK_LEN                               RBA_REG_CRC_UL(32)

/* RBA_REG_CRC_0_CFG1_INV (RW) */
#define RBA_REG_CRC_0_CFG1_INV_POS                                         RBA_REG_CRC_UL(0)
#define RBA_REG_CRC_0_CFG1_INV_LEN                                         RBA_REG_CRC_UL(1)

/* RBA_REG_CRC_0_CFG1_SWAP (RW) */
#define RBA_REG_CRC_0_CFG1_SWAP_POS                                        RBA_REG_CRC_UL(1)
#define RBA_REG_CRC_0_CFG1_SWAP_LEN                                        RBA_REG_CRC_UL(1)

/* RBA_REG_CRC_0_CFG1_POLYG (RW) */
#define RBA_REG_CRC_0_CFG1_POLYG_POS                                       RBA_REG_CRC_UL(2)
#define RBA_REG_CRC_0_CFG1_POLYG_LEN                                       RBA_REG_CRC_UL(2)

/* RBA_REG_CRC_0_INP1_INP (RW) */
#define RBA_REG_CRC_0_INP1_INP_POS                                         RBA_REG_CRC_UL(0)
#define RBA_REG_CRC_0_INP1_INP_LEN                                         RBA_REG_CRC_UL(32)

/* RBA_REG_CRC_0_CSTAT1_CSTAT (RW) */
#define RBA_REG_CRC_0_CSTAT1_CSTAT_POS                                     RBA_REG_CRC_UL(0)
#define RBA_REG_CRC_0_CSTAT1_CSTAT_LEN                                     RBA_REG_CRC_UL(32)

/* RBA_REG_CRC_0_OUTP1_OUTP (RO) */
#define RBA_REG_CRC_0_OUTP1_OUTP_POS                                       RBA_REG_CRC_UL(0)
#define RBA_REG_CRC_0_OUTP1_OUTP_LEN                                       RBA_REG_CRC_UL(32)

/* RBA_REG_CRC_0_CFG2_INV (RW) */
#define RBA_REG_CRC_0_CFG2_INV_POS                                         RBA_REG_CRC_UL(0)
#define RBA_REG_CRC_0_CFG2_INV_LEN                                         RBA_REG_CRC_UL(1)

/* RBA_REG_CRC_0_CFG2_SWAP (RW) */
#define RBA_REG_CRC_0_CFG2_SWAP_POS                                        RBA_REG_CRC_UL(1)
#define RBA_REG_CRC_0_CFG2_SWAP_LEN                                        RBA_REG_CRC_UL(1)

/* RBA_REG_CRC_0_CFG2_POLYG (RW) */
#define RBA_REG_CRC_0_CFG2_POLYG_POS                                       RBA_REG_CRC_UL(2)
#define RBA_REG_CRC_0_CFG2_POLYG_LEN                                       RBA_REG_CRC_UL(2)

/* RBA_REG_CRC_0_INP2_INP (RW) */
#define RBA_REG_CRC_0_INP2_INP_POS                                         RBA_REG_CRC_UL(0)
#define RBA_REG_CRC_0_INP2_INP_LEN                                         RBA_REG_CRC_UL(32)

/* RBA_REG_CRC_0_CSTAT2_CSTAT (RW) */
#define RBA_REG_CRC_0_CSTAT2_CSTAT_POS                                     RBA_REG_CRC_UL(0)
#define RBA_REG_CRC_0_CSTAT2_CSTAT_LEN                                     RBA_REG_CRC_UL(32)

/* RBA_REG_CRC_0_OUTP2_OUTP (RO) */
#define RBA_REG_CRC_0_OUTP2_OUTP_POS                                       RBA_REG_CRC_UL(0)
#define RBA_REG_CRC_0_OUTP2_OUTP_LEN                                       RBA_REG_CRC_UL(32)

/* RBA_REG_CRC_0_CFG3_INV (RW) */
#define RBA_REG_CRC_0_CFG3_INV_POS                                         RBA_REG_CRC_UL(0)
#define RBA_REG_CRC_0_CFG3_INV_LEN                                         RBA_REG_CRC_UL(1)

/* RBA_REG_CRC_0_CFG3_SWAP (RW) */
#define RBA_REG_CRC_0_CFG3_SWAP_POS                                        RBA_REG_CRC_UL(1)
#define RBA_REG_CRC_0_CFG3_SWAP_LEN                                        RBA_REG_CRC_UL(1)

/* RBA_REG_CRC_0_CFG3_POLYG (RW) */
#define RBA_REG_CRC_0_CFG3_POLYG_POS                                       RBA_REG_CRC_UL(2)
#define RBA_REG_CRC_0_CFG3_POLYG_LEN                                       RBA_REG_CRC_UL(2)

/* RBA_REG_CRC_0_INP3_INP (RW) */
#define RBA_REG_CRC_0_INP3_INP_POS                                         RBA_REG_CRC_UL(0)
#define RBA_REG_CRC_0_INP3_INP_LEN                                         RBA_REG_CRC_UL(32)

/* RBA_REG_CRC_0_CSTAT3_CSTAT (RW) */
#define RBA_REG_CRC_0_CSTAT3_CSTAT_POS                                     RBA_REG_CRC_UL(0)
#define RBA_REG_CRC_0_CSTAT3_CSTAT_LEN                                     RBA_REG_CRC_UL(32)

/* RBA_REG_CRC_0_OUTP3_OUTP (RO) */
#define RBA_REG_CRC_0_OUTP3_OUTP_POS                                       RBA_REG_CRC_UL(0)
#define RBA_REG_CRC_0_OUTP3_OUTP_LEN                                       RBA_REG_CRC_UL(32)

/* RBA_REG_CRC_0_OUTP_CHK1_OUTP_CHK (RW) */
#define RBA_REG_CRC_0_OUTP_CHK1_OUTP_CHK_POS                               RBA_REG_CRC_UL(0)
#define RBA_REG_CRC_0_OUTP_CHK1_OUTP_CHK_LEN                               RBA_REG_CRC_UL(32)

/* RBA_REG_CRC_0_OUTP_CHK2_OUTP_CHK (RW) */
#define RBA_REG_CRC_0_OUTP_CHK2_OUTP_CHK_POS                               RBA_REG_CRC_UL(0)
#define RBA_REG_CRC_0_OUTP_CHK2_OUTP_CHK_LEN                               RBA_REG_CRC_UL(32)

/* RBA_REG_CRC_0_OUTP_CHK3_OUTP_CHK (RW) */
#define RBA_REG_CRC_0_OUTP_CHK3_OUTP_CHK_POS                               RBA_REG_CRC_UL(0)
#define RBA_REG_CRC_0_OUTP_CHK3_OUTP_CHK_LEN                               RBA_REG_CRC_UL(32)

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
