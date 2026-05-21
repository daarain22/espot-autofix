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

#ifndef RBA_JDC_ST_DEV3PLUS_C1_H
#define RBA_JDC_ST_DEV3PLUS_C1_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_JDC_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module JDC on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 MCR;                                             //[0xF7F3C000] : Module Configuration Register
    volatile uint32 MSR;                                             //[0xF7F3C004] : Module Status Register
    volatile uint32 JOUT_IPS;                                        //[0xF7F3C008] : JTAG Output Data Register
    volatile uint32 JIN_IPS;                                         //[0xF7F3C00C] : JTAG Input Data Register
} rba_Reg_JDC_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_JDC_tst JDC              RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_JDC_MCR_JOUT_IEN (RW) */
#define RBA_REG_JDC_MCR_JOUT_IEN_POS                                       RBA_REG_JDC_UL(0)
#define RBA_REG_JDC_MCR_JOUT_IEN_LEN                                       RBA_REG_JDC_UL(1)

/* RBA_REG_JDC_MCR_JIN_IEN (RW) */
#define RBA_REG_JDC_MCR_JIN_IEN_POS                                        RBA_REG_JDC_UL(16)
#define RBA_REG_JDC_MCR_JIN_IEN_LEN                                        RBA_REG_JDC_UL(1)

/* RBA_REG_JDC_MSR_JOUT_INT (W1C) */
#define RBA_REG_JDC_MSR_JOUT_INT_POS                                       RBA_REG_JDC_UL(0)
#define RBA_REG_JDC_MSR_JOUT_INT_LEN                                       RBA_REG_JDC_UL(1)

/* RBA_REG_JDC_MSR_JOUT_RDY (RO) */
#define RBA_REG_JDC_MSR_JOUT_RDY_POS                                       RBA_REG_JDC_UL(2)
#define RBA_REG_JDC_MSR_JOUT_RDY_LEN                                       RBA_REG_JDC_UL(1)

/* RBA_REG_JDC_MSR_JIN_INT (W1C) */
#define RBA_REG_JDC_MSR_JIN_INT_POS                                        RBA_REG_JDC_UL(16)
#define RBA_REG_JDC_MSR_JIN_INT_LEN                                        RBA_REG_JDC_UL(1)

/* RBA_REG_JDC_MSR_JIN_RDY (RO) */
#define RBA_REG_JDC_MSR_JIN_RDY_POS                                        RBA_REG_JDC_UL(18)
#define RBA_REG_JDC_MSR_JIN_RDY_LEN                                        RBA_REG_JDC_UL(1)

/* RBA_REG_JDC_JOUT_IPS_DATA (RW) */
#define RBA_REG_JDC_JOUT_IPS_DATA_POS                                      RBA_REG_JDC_UL(0)
#define RBA_REG_JDC_JOUT_IPS_DATA_LEN                                      RBA_REG_JDC_UL(32)

/* RBA_REG_JDC_JIN_IPS_DATA (RO) */
#define RBA_REG_JDC_JIN_IPS_DATA_POS                                       RBA_REG_JDC_UL(0)
#define RBA_REG_JDC_JIN_IPS_DATA_LEN                                       RBA_REG_JDC_UL(32)

/*Compatibility Macros */

/* RBA_REG_JDC_JOUT_IPS_JOUT_IPSDATA (RW) */
#define RBA_REG_JDC_JOUT_IPS_JOUT_IPSDATA_POS                              RBA_REG_JDC_UL(0)
#define RBA_REG_JDC_JOUT_IPS_JOUT_IPSDATA_LEN                              RBA_REG_JDC_UL(32)

/* RBA_REG_JDC_JIN_IPS_JIN_IPSDATA (RO) */
#define RBA_REG_JDC_JIN_IPS_JIN_IPSDATA_POS                                RBA_REG_JDC_UL(0)
#define RBA_REG_JDC_JIN_IPS_JIN_IPSDATA_LEN                                RBA_REG_JDC_UL(32)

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
