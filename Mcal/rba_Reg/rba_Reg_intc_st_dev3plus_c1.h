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

#ifndef RBA_INTC_ST_DEV3PLUS_C1_H
#define RBA_INTC_ST_DEV3PLUS_C1_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_INTC_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module INTC on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 BCR;                                             //[0xFC040000] : INTC Block Configuration Register
    volatile uint32 MPROT;                                           //[0xFC040004] : INTC Master Protection Register
    volatile uint32 RESERVED0[2];                                    //[0xFC040008...0xFC04000F] : reserved space
    volatile uint32 CPR[4];                                          //[0xFC040010...0xFC04001C] : INTC Current Priority Register for Processor n
    volatile uint32 IACKR[4];                                        //[0xFC040020...0xFC04002C] : INTC Interrupt Acknowledge Register for Processor n
    volatile uint32 EOIR[4];                                         //[0xFC040030...0xFC04003C] : INTC End Of Interrupt Register for Processor n
    volatile uint8 SSCIR[32];                                        //[0xFC040040...0xFC04005F] : INTC Software Set/Clear Interrupt Register
    volatile uint16 PSR[1024];                                       //[0xFC040060...0xFC04085C] : INTC Priority Select Register
} rba_Reg_INTC_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_INTC_tst INTC_0          RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_INTC_tst INTC_1          RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_INTC_tst INTC            RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_INTC_BCR_HVEN0 (RW) */
#define RBA_REG_INTC_BCR_HVEN0_POS                                         RBA_REG_INTC_UL(0)
#define RBA_REG_INTC_BCR_HVEN0_LEN                                         RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_BCR_HVEN1 (RW) */
#define RBA_REG_INTC_BCR_HVEN1_POS                                         RBA_REG_INTC_UL(4)
#define RBA_REG_INTC_BCR_HVEN1_LEN                                         RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_BCR_HVEN2 (RW) */
#define RBA_REG_INTC_BCR_HVEN2_POS                                         RBA_REG_INTC_UL(8)
#define RBA_REG_INTC_BCR_HVEN2_LEN                                         RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_BCR_HVEN3 (RW) */
#define RBA_REG_INTC_BCR_HVEN3_POS                                         RBA_REG_INTC_UL(12)
#define RBA_REG_INTC_BCR_HVEN3_LEN                                         RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_MPROT_MPROT (RW) */
#define RBA_REG_INTC_MPROT_MPROT_POS                                       RBA_REG_INTC_UL(0)
#define RBA_REG_INTC_MPROT_MPROT_LEN                                       RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_MPROT_ID (RW) */
#define RBA_REG_INTC_MPROT_ID_POS                                          RBA_REG_INTC_UL(4)
#define RBA_REG_INTC_MPROT_ID_LEN                                          RBA_REG_INTC_UL(2)

/* RBA_REG_INTC_CPRx_PRI (RW) */
#define RBA_REG_INTC_CPRx_PRI_POS                                          RBA_REG_INTC_UL(0)
#define RBA_REG_INTC_CPRx_PRI_LEN                                          RBA_REG_INTC_UL(6)

/* RBA_REG_INTC_IACKRx_INTVEC (RO) */
#define RBA_REG_INTC_IACKRx_INTVEC_POS                                     RBA_REG_INTC_UL(2)
#define RBA_REG_INTC_IACKRx_INTVEC_LEN                                     RBA_REG_INTC_UL(10)

/* RBA_REG_INTC_IACKRx_VTBA (RW) */
#define RBA_REG_INTC_IACKRx_VTBA_POS                                       RBA_REG_INTC_UL(12)
#define RBA_REG_INTC_IACKRx_VTBA_LEN                                       RBA_REG_INTC_UL(20)

/* RBA_REG_INTC_EOIRx_EOI (WO) */
#define RBA_REG_INTC_EOIRx_EOI_POS                                         RBA_REG_INTC_UL(0)
#define RBA_REG_INTC_EOIRx_EOI_LEN                                         RBA_REG_INTC_UL(32)

/* RBA_REG_INTC_SSCIRx_CLR (W1C) */
#define RBA_REG_INTC_SSCIRx_CLR_POS                                        RBA_REG_INTC_UL(0)
#define RBA_REG_INTC_SSCIRx_CLR_LEN                                        RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIRx_SET (WORZ) */
#define RBA_REG_INTC_SSCIRx_SET_POS                                        RBA_REG_INTC_UL(1)
#define RBA_REG_INTC_SSCIRx_SET_LEN                                        RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_PSRx_PRIN (RW) */
#define RBA_REG_INTC_PSRx_PRIN_POS                                         RBA_REG_INTC_UL(0)
#define RBA_REG_INTC_PSRx_PRIN_LEN                                         RBA_REG_INTC_UL(6)

/* RBA_REG_INTC_PSRx_SWTN (RW) */
#define RBA_REG_INTC_PSRx_SWTN_POS                                         RBA_REG_INTC_UL(8)
#define RBA_REG_INTC_PSRx_SWTN_LEN                                         RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_PSRx_PRC_SELN (RW) */
#define RBA_REG_INTC_PSRx_PRC_SELN_POS                                     RBA_REG_INTC_UL(12)
#define RBA_REG_INTC_PSRx_PRC_SELN_LEN                                     RBA_REG_INTC_UL(4)

/* Compatibility Macros */

/* RBA_REG_INTC_PSRx_PRIB (RW) */
#define RBA_REG_INTC_PSRx_PRIB_POS                                         RBA_REG_INTC_UL(0)
#define RBA_REG_INTC_PSRx_PRIB_LEN                                         RBA_REG_INTC_UL(6)

/* RBA_REG_INTC_PSRx_SWTB (RW) */
#define RBA_REG_INTC_PSRx_SWTB_POS                                         RBA_REG_INTC_UL(8)
#define RBA_REG_INTC_PSRx_SWTB_LEN                                         RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_PSRx_PRC_SELB (RW) */
#define RBA_REG_INTC_PSRx_PRC_SELB_POS                                     RBA_REG_INTC_UL(12)
#define RBA_REG_INTC_PSRx_PRC_SELB_LEN                                     RBA_REG_INTC_UL(4)

/* RBA_REG_INTC_PSRx_PRIA (RW) */
#define RBA_REG_INTC_PSRx_PRIA_POS                                         RBA_REG_INTC_UL(16)
#define RBA_REG_INTC_PSRx_PRIA_LEN                                         RBA_REG_INTC_UL(6)

/* RBA_REG_INTC_PSRx_SWTA (RW) */
#define RBA_REG_INTC_PSRx_SWTA_POS                                         RBA_REG_INTC_UL(24)
#define RBA_REG_INTC_PSRx_SWTA_LEN                                         RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_PSRx_PRC_SELA (RW) */
#define RBA_REG_INTC_PSRx_PRC_SELA_POS                                     RBA_REG_INTC_UL(28)
#define RBA_REG_INTC_PSRx_PRC_SELA_LEN                                     RBA_REG_INTC_UL(4)

/* RBA_REG_INTC_1_PSRx_PRIB (RW) */
#define RBA_REG_INTC_1_PSRx_PRIB_POS                                         RBA_REG_INTC_UL(0)
#define RBA_REG_INTC_1_PSRx_PRIB_LEN                                         RBA_REG_INTC_UL(6)

/* RBA_REG_INTC_1_PSRx_PRC_SELB (RW) */
#define RBA_REG_INTC_1_PSRx_PRC_SELB_POS                                     RBA_REG_INTC_UL(12)
#define RBA_REG_INTC_1_PSRx_PRC_SELB_LEN                                     RBA_REG_INTC_UL(4)

/* RBA_REG_INTC_1_BCR_HVEN0 (RW) */
#define RBA_REG_INTC_1_BCR_HVEN0_POS                                        RBA_REG_INTC_UL(0)
#define RBA_REG_INTC_1_BCR_HVEN0_LEN                                        RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_1_BCR_HVEN1 (RW) */
#define RBA_REG_INTC_1_BCR_HVEN1_POS                                        RBA_REG_INTC_UL(4)
#define RBA_REG_INTC_1_BCR_HVEN1_LEN                                        RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_1_BCR_HVEN2 (RW) */
#define RBA_REG_INTC_1_BCR_HVEN2_POS                                        RBA_REG_INTC_UL(8)
#define RBA_REG_INTC_1_BCR_HVEN2_LEN                                        RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_1_BCR_HVEN3 (RW) */
#define RBA_REG_INTC_1_BCR_HVEN3_POS                                        RBA_REG_INTC_UL(12)
#define RBA_REG_INTC_1_BCR_HVEN3_LEN                                        RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_1_MPROT_MPROT (RW) */
#define RBA_REG_INTC_1_MPROT_MPROT_POS                                      RBA_REG_INTC_UL(0)
#define RBA_REG_INTC_1_MPROT_MPROT_LEN                                      RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_1_MPROT_ID (RW) */
#define RBA_REG_INTC_1_MPROT_ID_POS                                         RBA_REG_INTC_UL(4)
#define RBA_REG_INTC_1_MPROT_ID_LEN                                         RBA_REG_INTC_UL(2)

/* RBA_REG_INTC_1_CPRx_PRI (RW) */
#define RBA_REG_INTC_1_CPRx_PRI_POS                                         RBA_REG_INTC_UL(0)
#define RBA_REG_INTC_1_CPRx_PRI_LEN                                         RBA_REG_INTC_UL(6)

/* RBA_REG_INTC_1_IACKRx_INTVEC (RO) */
#define RBA_REG_INTC_1_IACKRx_INTVEC_POS                                    RBA_REG_INTC_UL(2)
#define RBA_REG_INTC_1_IACKRx_INTVEC_LEN                                    RBA_REG_INTC_UL(10)

/* RBA_REG_INTC_1_IACKRx_VTBA (RW) */
#define RBA_REG_INTC_1_IACKRx_VTBA_POS                                      RBA_REG_INTC_UL(12)
#define RBA_REG_INTC_1_IACKRx_VTBA_LEN                                      RBA_REG_INTC_UL(20)

/* RBA_REG_INTC_1_EOIRx_EOI (WO) */
#define RBA_REG_INTC_1_EOIRx_EOI_POS                                        RBA_REG_INTC_UL(0)
#define RBA_REG_INTC_1_EOIRx_EOI_LEN                                        RBA_REG_INTC_UL(32)

/* RBA_REG_INTC_1_SSCIRx_CLR (W1C) */
#define RBA_REG_INTC_1_SSCIRx_CLR_POS                                       RBA_REG_INTC_UL(0)
#define RBA_REG_INTC_1_SSCIRx_CLR_LEN                                       RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_1_SSCIRx_SET (WORZ) */
#define RBA_REG_INTC_1_SSCIRx_SET_POS                                       RBA_REG_INTC_UL(1)
#define RBA_REG_INTC_1_SSCIRx_SET_LEN                                       RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_1_PSRx_PRIN (RW) */
#define RBA_REG_INTC_1_PSRx_PRIN_POS                                        RBA_REG_INTC_UL(0)
#define RBA_REG_INTC_1_PSRx_PRIN_LEN                                        RBA_REG_INTC_UL(6)

/* RBA_REG_INTC_1_PSRx_SWTN (RW) */
#define RBA_REG_INTC_1_PSRx_SWTN_POS                                        RBA_REG_INTC_UL(8)
#define RBA_REG_INTC_1_PSRx_SWTN_LEN                                        RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_1_PSRx_PRC_SELN (RW) */
#define RBA_REG_INTC_1_PSRx_PRC_SELN_POS                                    RBA_REG_INTC_UL(12)
#define RBA_REG_INTC_1_PSRx_PRC_SELN_LEN                                    RBA_REG_INTC_UL(4)

/* RBA_REG_INTC_0_BCR_HVEN0 (RW) */
#define RBA_REG_INTC_0_BCR_HVEN0_POS                                        RBA_REG_INTC_UL(0)
#define RBA_REG_INTC_0_BCR_HVEN0_LEN                                        RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_0_BCR_HVEN1 (RW) */
#define RBA_REG_INTC_0_BCR_HVEN1_POS                                        RBA_REG_INTC_UL(4)
#define RBA_REG_INTC_0_BCR_HVEN1_LEN                                        RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_0_BCR_HVEN2 (RW) */
#define RBA_REG_INTC_0_BCR_HVEN2_POS                                        RBA_REG_INTC_UL(8)
#define RBA_REG_INTC_0_BCR_HVEN2_LEN                                        RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_0_BCR_HVEN3 (RW) */
#define RBA_REG_INTC_0_BCR_HVEN3_POS                                        RBA_REG_INTC_UL(12)
#define RBA_REG_INTC_0_BCR_HVEN3_LEN                                        RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_0_MPROT_MPROT (RW) */
#define RBA_REG_INTC_0_MPROT_MPROT_POS                                      RBA_REG_INTC_UL(0)
#define RBA_REG_INTC_0_MPROT_MPROT_LEN                                      RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_0_MPROT_ID (RW) */
#define RBA_REG_INTC_0_MPROT_ID_POS                                         RBA_REG_INTC_UL(4)
#define RBA_REG_INTC_0_MPROT_ID_LEN                                         RBA_REG_INTC_UL(2)

/* RBA_REG_INTC_0_CPRx_PRI (RW) */
#define RBA_REG_INTC_0_CPRx_PRI_POS                                         RBA_REG_INTC_UL(0)
#define RBA_REG_INTC_0_CPRx_PRI_LEN                                         RBA_REG_INTC_UL(6)

/* RBA_REG_INTC_0_IACKRx_INTVEC (RO) */
#define RBA_REG_INTC_0_IACKRx_INTVEC_POS                                    RBA_REG_INTC_UL(2)
#define RBA_REG_INTC_0_IACKRx_INTVEC_LEN                                    RBA_REG_INTC_UL(10)

/* RBA_REG_INTC_0_IACKRx_VTBA (RW) */
#define RBA_REG_INTC_0_IACKRx_VTBA_POS                                      RBA_REG_INTC_UL(12)
#define RBA_REG_INTC_0_IACKRx_VTBA_LEN                                      RBA_REG_INTC_UL(20)

/* RBA_REG_INTC_0_EOIRx_EOI (WO) */
#define RBA_REG_INTC_0_EOIRx_EOI_POS                                        RBA_REG_INTC_UL(0)
#define RBA_REG_INTC_0_EOIRx_EOI_LEN                                        RBA_REG_INTC_UL(32)

/* RBA_REG_INTC_0_SSCIRx_CLR (W1C) */
#define RBA_REG_INTC_0_SSCIRx_CLR_POS                                       RBA_REG_INTC_UL(0)
#define RBA_REG_INTC_0_SSCIRx_CLR_LEN                                       RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_0_SSCIRx_SET (WORZ) */
#define RBA_REG_INTC_0_SSCIRx_SET_POS                                       RBA_REG_INTC_UL(1)
#define RBA_REG_INTC_0_SSCIRx_SET_LEN                                       RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_0_PSRx_PRIN (RW) */
#define RBA_REG_INTC_0_PSRx_PRIN_POS                                        RBA_REG_INTC_UL(0)
#define RBA_REG_INTC_0_PSRx_PRIN_LEN                                        RBA_REG_INTC_UL(6)

/* RBA_REG_INTC_0_PSRx_SWTN (RW) */
#define RBA_REG_INTC_0_PSRx_SWTN_POS                                        RBA_REG_INTC_UL(8)
#define RBA_REG_INTC_0_PSRx_SWTN_LEN                                        RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_0_PSRx_PRC_SELN (RW) */
#define RBA_REG_INTC_0_PSRx_PRC_SELN_POS                                    RBA_REG_INTC_UL(12)
#define RBA_REG_INTC_0_PSRx_PRC_SELN_LEN                                    RBA_REG_INTC_UL(4)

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
