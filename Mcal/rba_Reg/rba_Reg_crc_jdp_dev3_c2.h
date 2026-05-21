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

 #ifndef RBA_CRC_JDP_DEV3_C2_H
 #define RBA_CRC_JDP_DEV3_C2_H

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
    volatile uint32 CFG1;                                            //[0xFBF64000] : Configuration Register
    volatile uint32 INP1;                                            //[0xFBF64004] : Input Register
    volatile uint32 CSTAT1;                                          //[0xFBF64008] : Current Status Register
    volatile uint32 OUTP1;                                           //[0xFBF6400C] : Output Register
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

/* RBA_REG_CRC_CFG1_SWAP_BITWISE (RW) */
#define RBA_REG_CRC_CFG1_SWAP_BITWISE_POS                                  RBA_REG_CRC_UL(4)
#define RBA_REG_CRC_CFG1_SWAP_BITWISE_LEN                                  RBA_REG_CRC_UL(1)

/* RBA_REG_CRC_CFG1_SWAP_BYTEWISE (RW) */
#define RBA_REG_CRC_CFG1_SWAP_BYTEWISE_POS                                 RBA_REG_CRC_UL(5)
#define RBA_REG_CRC_CFG1_SWAP_BYTEWISE_LEN                                 RBA_REG_CRC_UL(1)

/* RBA_REG_CRC_INP1_INP (RW) */
#define RBA_REG_CRC_INP1_INP_POS                                           RBA_REG_CRC_UL(0)
#define RBA_REG_CRC_INP1_INP_LEN                                           RBA_REG_CRC_UL(32)

/* RBA_REG_CRC_CSTAT1_CSTAT (RW) */
#define RBA_REG_CRC_CSTAT1_CSTAT_POS                                       RBA_REG_CRC_UL(0)
#define RBA_REG_CRC_CSTAT1_CSTAT_LEN                                       RBA_REG_CRC_UL(32)

/* RBA_REG_CRC_OUTP1_OUTP (RO) */
#define RBA_REG_CRC_OUTP1_OUTP_POS                                         RBA_REG_CRC_UL(0)
#define RBA_REG_CRC_OUTP1_OUTP_LEN                                         RBA_REG_CRC_UL(32)

/* RBA_REG_CRC_1_CFG1_INV (RW) */
#define RBA_REG_CRC_1_CFG1_INV_POS                                         RBA_REG_CRC_UL(0)
#define RBA_REG_CRC_1_CFG1_INV_LEN                                         RBA_REG_CRC_UL(1)

/* RBA_REG_CRC_1_CFG1_SWAP (RW) */
#define RBA_REG_CRC_1_CFG1_SWAP_POS                                        RBA_REG_CRC_UL(1)
#define RBA_REG_CRC_1_CFG1_SWAP_LEN                                        RBA_REG_CRC_UL(1)

/* RBA_REG_CRC_1_CFG1_POLYG (RW) */
#define RBA_REG_CRC_1_CFG1_POLYG_POS                                       RBA_REG_CRC_UL(2)
#define RBA_REG_CRC_1_CFG1_POLYG_LEN                                       RBA_REG_CRC_UL(2)

/* RBA_REG_CRC_1_CFG1_SWAP_BITWISE (RW) */
#define RBA_REG_CRC_1_CFG1_SWAP_BITWISE_POS                                RBA_REG_CRC_UL(4)
#define RBA_REG_CRC_1_CFG1_SWAP_BITWISE_LEN                                RBA_REG_CRC_UL(1)

/* RBA_REG_CRC_1_CFG1_SWAP_BYTEWISE (RW) */
#define RBA_REG_CRC_1_CFG1_SWAP_BYTEWISE_POS                               RBA_REG_CRC_UL(5)
#define RBA_REG_CRC_1_CFG1_SWAP_BYTEWISE_LEN                               RBA_REG_CRC_UL(1)

/* RBA_REG_CRC_1_INP1_INP (RW) */
#define RBA_REG_CRC_1_INP1_INP_POS                                         RBA_REG_CRC_UL(0)
#define RBA_REG_CRC_1_INP1_INP_LEN                                         RBA_REG_CRC_UL(32)

/* RBA_REG_CRC_1_CSTAT1_CSTAT (RW) */
#define RBA_REG_CRC_1_CSTAT1_CSTAT_POS                                     RBA_REG_CRC_UL(0)
#define RBA_REG_CRC_1_CSTAT1_CSTAT_LEN                                     RBA_REG_CRC_UL(32)

/* RBA_REG_CRC_1_OUTP1_OUTP (RO) */
#define RBA_REG_CRC_1_OUTP1_OUTP_POS                                       RBA_REG_CRC_UL(0)
#define RBA_REG_CRC_1_OUTP1_OUTP_LEN                                       RBA_REG_CRC_UL(32)

/* RBA_REG_CRC_0_CFG1_INV (RW) */
#define RBA_REG_CRC_0_CFG1_INV_POS                                         RBA_REG_CRC_UL(0)
#define RBA_REG_CRC_0_CFG1_INV_LEN                                         RBA_REG_CRC_UL(1)

/* RBA_REG_CRC_0_CFG1_SWAP (RW) */
#define RBA_REG_CRC_0_CFG1_SWAP_POS                                        RBA_REG_CRC_UL(1)
#define RBA_REG_CRC_0_CFG1_SWAP_LEN                                        RBA_REG_CRC_UL(1)

/* RBA_REG_CRC_0_CFG1_POLYG (RW) */
#define RBA_REG_CRC_0_CFG1_POLYG_POS                                       RBA_REG_CRC_UL(2)
#define RBA_REG_CRC_0_CFG1_POLYG_LEN                                       RBA_REG_CRC_UL(2)

/* RBA_REG_CRC_0_CFG1_SWAP_BITWISE (RW) */
#define RBA_REG_CRC_0_CFG1_SWAP_BITWISE_POS                                RBA_REG_CRC_UL(4)
#define RBA_REG_CRC_0_CFG1_SWAP_BITWISE_LEN                                RBA_REG_CRC_UL(1)

/* RBA_REG_CRC_0_CFG1_SWAP_BYTEWISE (RW) */
#define RBA_REG_CRC_0_CFG1_SWAP_BYTEWISE_POS                               RBA_REG_CRC_UL(5)
#define RBA_REG_CRC_0_CFG1_SWAP_BYTEWISE_LEN                               RBA_REG_CRC_UL(1)

/* RBA_REG_CRC_0_INP1_INP (RW) */
#define RBA_REG_CRC_0_INP1_INP_POS                                         RBA_REG_CRC_UL(0)
#define RBA_REG_CRC_0_INP1_INP_LEN                                         RBA_REG_CRC_UL(32)

/* RBA_REG_CRC_0_CSTAT1_CSTAT (RW) */
#define RBA_REG_CRC_0_CSTAT1_CSTAT_POS                                     RBA_REG_CRC_UL(0)
#define RBA_REG_CRC_0_CSTAT1_CSTAT_LEN                                     RBA_REG_CRC_UL(32)

/* RBA_REG_CRC_0_OUTP1_OUTP (RO) */
#define RBA_REG_CRC_0_OUTP1_OUTP_POS                                       RBA_REG_CRC_UL(0)
#define RBA_REG_CRC_0_OUTP1_OUTP_LEN                                       RBA_REG_CRC_UL(32)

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
