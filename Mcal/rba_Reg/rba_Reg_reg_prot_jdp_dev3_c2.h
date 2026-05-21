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

 #ifndef RBA_REG_PROT_JDP_DEV3_C2_H
 #define RBA_REG_PROT_JDP_DEV3_C2_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_REG_PROT_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module REG_PROT on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint8 SLBRN;                                            //[0x3800] : PSI5-S Error Select IRQ[iq_n]
    volatile uint8 RESERVED0[2043];                                  //[0x3801...0x3FFB] : reserved space
    volatile uint32 GCR;                                             //[0x3FFC] : Global Configuration Register
} rba_Reg_REG_PROT_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_REG_PROT_tst REG_PROT    RBA_REG_ATTR_MEM_ZBSS_SECTION;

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

/* RBA_REG_REG_PROT_SLBRN_SLB3 (RW) */
#define RBA_REG_REG_PROT_SLBRN_SLB3_POS                                    RBA_REG_REG_PROT_UL(0)
#define RBA_REG_REG_PROT_SLBRN_SLB3_LEN                                    RBA_REG_REG_PROT_UL(1)

/* RBA_REG_REG_PROT_SLBRN_SLB2 (RW) */
#define RBA_REG_REG_PROT_SLBRN_SLB2_POS                                    RBA_REG_REG_PROT_UL(1)
#define RBA_REG_REG_PROT_SLBRN_SLB2_LEN                                    RBA_REG_REG_PROT_UL(1)

/* RBA_REG_REG_PROT_SLBRN_SLB1 (RW) */
#define RBA_REG_REG_PROT_SLBRN_SLB1_POS                                    RBA_REG_REG_PROT_UL(2)
#define RBA_REG_REG_PROT_SLBRN_SLB1_LEN                                    RBA_REG_REG_PROT_UL(1)

/* RBA_REG_REG_PROT_SLBRN_SLB0 (RW) */
#define RBA_REG_REG_PROT_SLBRN_SLB0_POS                                    RBA_REG_REG_PROT_UL(3)
#define RBA_REG_REG_PROT_SLBRN_SLB0_LEN                                    RBA_REG_REG_PROT_UL(1)

/* RBA_REG_REG_PROT_SLBRN_WE3 (WORZ) */
#define RBA_REG_REG_PROT_SLBRN_WE3_POS                                     RBA_REG_REG_PROT_UL(4)
#define RBA_REG_REG_PROT_SLBRN_WE3_LEN                                     RBA_REG_REG_PROT_UL(1)

/* RBA_REG_REG_PROT_SLBRN_WE2 (WORZ) */
#define RBA_REG_REG_PROT_SLBRN_WE2_POS                                     RBA_REG_REG_PROT_UL(5)
#define RBA_REG_REG_PROT_SLBRN_WE2_LEN                                     RBA_REG_REG_PROT_UL(1)

/* RBA_REG_REG_PROT_SLBRN_WE1 (WORZ) */
#define RBA_REG_REG_PROT_SLBRN_WE1_POS                                     RBA_REG_REG_PROT_UL(6)
#define RBA_REG_REG_PROT_SLBRN_WE1_LEN                                     RBA_REG_REG_PROT_UL(1)

/* RBA_REG_REG_PROT_SLBRN_WE0 (WORZ) */
#define RBA_REG_REG_PROT_SLBRN_WE0_POS                                     RBA_REG_REG_PROT_UL(7)
#define RBA_REG_REG_PROT_SLBRN_WE0_LEN                                     RBA_REG_REG_PROT_UL(1)

/* RBA_REG_REG_PROT_GCR_UAA (RW) */
#define RBA_REG_REG_PROT_GCR_UAA_POS                                       RBA_REG_REG_PROT_UL(23)
#define RBA_REG_REG_PROT_GCR_UAA_LEN                                       RBA_REG_REG_PROT_UL(1)

/* RBA_REG_REG_PROT_GCR_HLB (RW) */
#define RBA_REG_REG_PROT_GCR_HLB_POS                                       RBA_REG_REG_PROT_UL(31)
#define RBA_REG_REG_PROT_GCR_HLB_LEN                                       RBA_REG_REG_PROT_UL(1)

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
