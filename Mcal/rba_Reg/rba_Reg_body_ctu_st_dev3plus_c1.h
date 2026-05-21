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

#ifndef RBA_BODY_CTU_ST_DEV3PLUS_C1_H
#define RBA_BODY_CTU_ST_DEV3PLUS_C1_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_BODY_CTU_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module BODY_CTU_0 on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 BCTU_CSR;                                        //[0xF7C30000] : Control Status Register
    volatile uint32 RESERVED0[11];                                   //[0xF7C30004...0xF7C3002F] : reserved space
    volatile uint32 BCTU_EVTCFGR[64];                                //[0xF7C30030...0xF7C30128] : Event Configuration Register n
} rba_Reg_BODY_CTU_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_BODY_CTU_tst BODY_CTU_0  RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_BODY_CTU_0_BCTU_CSR_TRGI (RW) */
#define RBA_REG_BODY_CTU_0_BCTU_CSR_TRGI_POS                               RBA_REG_BODY_CTU_UL(6)
#define RBA_REG_BODY_CTU_0_BCTU_CSR_TRGI_LEN                               RBA_REG_BODY_CTU_UL(1)

/* RBA_REG_BODY_CTU_0_BCTU_CSR_TRGIEN (RW) */
#define RBA_REG_BODY_CTU_0_BCTU_CSR_TRGIEN_POS                             RBA_REG_BODY_CTU_UL(7)
#define RBA_REG_BODY_CTU_0_BCTU_CSR_TRGIEN_LEN                             RBA_REG_BODY_CTU_UL(1)

/* RBA_REG_BODY_CTU_0_BCTU_EVTCFGRx_CHANNEL_VALUE (RW) */
#define RBA_REG_BODY_CTU_0_BCTU_EVTCFGRx_CHANNEL_VALUE_POS                 RBA_REG_BODY_CTU_UL(0)
#define RBA_REG_BODY_CTU_0_BCTU_EVTCFGRx_CHANNEL_VALUE_LEN                 RBA_REG_BODY_CTU_UL(7)

/* RBA_REG_BODY_CTU_0_BCTU_EVTCFGRx_ADC_SEL (RW) */
#define RBA_REG_BODY_CTU_0_BCTU_EVTCFGRx_ADC_SEL_POS                       RBA_REG_BODY_CTU_UL(8)
#define RBA_REG_BODY_CTU_0_BCTU_EVTCFGRx_ADC_SEL_LEN                       RBA_REG_BODY_CTU_UL(1)

/* RBA_REG_BODY_CTU_0_BCTU_EVTCFGRx_CLR_FLAG (RW) */
#define RBA_REG_BODY_CTU_0_BCTU_EVTCFGRx_CLR_FLAG_POS                      RBA_REG_BODY_CTU_UL(14)
#define RBA_REG_BODY_CTU_0_BCTU_EVTCFGRx_CLR_FLAG_LEN                      RBA_REG_BODY_CTU_UL(1)

/* RBA_REG_BODY_CTU_0_BCTU_EVTCFGRx_TM (RW) */
#define RBA_REG_BODY_CTU_0_BCTU_EVTCFGRx_TM_POS                            RBA_REG_BODY_CTU_UL(15)
#define RBA_REG_BODY_CTU_0_BCTU_EVTCFGRx_TM_LEN                            RBA_REG_BODY_CTU_UL(1)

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
