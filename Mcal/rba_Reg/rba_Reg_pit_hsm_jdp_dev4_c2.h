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

 #ifndef RBA_PIT_HSM_JDP_DEV4_C2_H
 #define RBA_PIT_HSM_JDP_DEV4_C2_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_PIT_HSM_UL(x) x##UL

typedef struct
{
    volatile uint32 LDVAL;
    volatile uint32 CVAL;
    volatile uint32 TCTRL;
    volatile uint32 TFLG;
} rba_Reg_PIT_HSM_Timer_tst;

/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module PIT_HSM on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 MCR;                                             //[0xA3F18000] : PIT Module Control Register
    volatile uint32 RESERVED0[63];                                   //[0xA3F18004...0xA3F180FF] : reserved space
    rba_Reg_PIT_HSM_Timer_tst      TIMER[1];
} rba_Reg_PIT_HSM_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_PIT_HSM_tst PIT_HSM      RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_PIT_HSM_MCR_FRZ (RW) */
#define RBA_REG_PIT_HSM_MCR_FRZ_POS                                        RBA_REG_PIT_HSM_UL(0)
#define RBA_REG_PIT_HSM_MCR_FRZ_LEN                                        RBA_REG_PIT_HSM_UL(1)

/* RBA_REG_PIT_HSM_MCR_MDIS (RW) */
#define RBA_REG_PIT_HSM_MCR_MDIS_POS                                       RBA_REG_PIT_HSM_UL(1)
#define RBA_REG_PIT_HSM_MCR_MDIS_LEN                                       RBA_REG_PIT_HSM_UL(1)

/* RBA_REG_PIT0_LDVALx_TSV (RW) */
#define RBA_REG_PIT0_LDVALx_TSV_POS                                        RBA_REG_PIT0_UL(0)
#define RBA_REG_PIT0_LDVALx_TSV_LEN                                        RBA_REG_PIT0_UL(32)

/* RBA_REG_PIT0_CVALx_TVL (RO) */
#define RBA_REG_PIT0_CVALx_TVL_POS                                         RBA_REG_PIT0_UL(0)
#define RBA_REG_PIT0_CVALx_TVL_LEN                                         RBA_REG_PIT0_UL(32)

/* RBA_REG_PIT0_TCTRLx_TEN (RW) */
#define RBA_REG_PIT0_TCTRLx_TEN_POS                                        RBA_REG_PIT0_UL(0)
#define RBA_REG_PIT0_TCTRLx_TEN_LEN                                        RBA_REG_PIT0_UL(1)

/* RBA_REG_PIT0_TCTRLx_TIE (RW) */
#define RBA_REG_PIT0_TCTRLx_TIE_POS                                        RBA_REG_PIT0_UL(1)
#define RBA_REG_PIT0_TCTRLx_TIE_LEN                                        RBA_REG_PIT0_UL(1)

/* RBA_REG_PIT0_TCTRLx_CHN (RW) */
#define RBA_REG_PIT0_TCTRLx_CHN_POS                                        RBA_REG_PIT0_UL(2)
#define RBA_REG_PIT0_TCTRLx_CHN_LEN                                        RBA_REG_PIT0_UL(1)

/* RBA_REG_PIT0_TFLGx_TIF (RW) */
#define RBA_REG_PIT0_TFLGx_TIF_POS                                         RBA_REG_PIT0_UL(0)
#define RBA_REG_PIT0_TFLGx_TIF_LEN                                         RBA_REG_PIT0_UL(1)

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
