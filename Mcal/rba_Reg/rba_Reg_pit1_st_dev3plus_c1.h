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

#ifndef RBA_PIT1_ST_DEV3PLUS_C1_H
#define RBA_PIT1_ST_DEV3PLUS_C1_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_PIT1_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module PIT1 on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 LDVAL;
    volatile uint32 CVAL;
    volatile uint32 TCTRL;
    volatile uint32 TFLG;
} rba_Reg_PIT1_Timer_tst;

typedef struct
{
    volatile uint32 MCR;                                             //[0xFBF84000] : PIT Module Control Register
    volatile uint32 RESERVED0[55];                                   //[0xFBF84004...0xFBF840DF] : reserved space
    volatile uint32 LTMR64H;                                         //[0xFBF840E0] : PIT Upper Lifetime Timer Register
    volatile uint32 LTMR64L;                                         //[0xFBF840E4] : PIT Lower Lifetime Timer Register
    volatile uint32 RESERVED1[2];                                    //[0xFBF840E8...0xFBF840EF] : reserved space
    volatile uint32 RTI_LDVAL;                                       //[0xFBF840F0] : PIT RTI Timer Load Value Register
    volatile uint32 RTI_CVAL;                                        //[0xFBF840F4] : PIT RTI Current Timer Value Register
    volatile uint32 RTI_TCTRL;                                       //[0xFBF840F8] : PIT RTI Timer Control Register
    volatile uint32 RTI_TFLG;                                        //[0xFBF840FC] : PIT RTI Timer Flag Register
    rba_Reg_PIT1_Timer_tst         TIMER[8];
} rba_Reg_PIT1_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_PIT1_tst PIT1            RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_PIT1_MCR_FRZ (RW) */
#define RBA_REG_PIT1_MCR_FRZ_POS                                           RBA_REG_PIT1_UL(0)
#define RBA_REG_PIT1_MCR_FRZ_LEN                                           RBA_REG_PIT1_UL(1)

/* RBA_REG_PIT1_MCR_MDIS (RW) */
#define RBA_REG_PIT1_MCR_MDIS_POS                                          RBA_REG_PIT1_UL(1)
#define RBA_REG_PIT1_MCR_MDIS_LEN                                          RBA_REG_PIT1_UL(1)

/* RBA_REG_PIT1_MCR_MDIS_RTI (RW) */
#define RBA_REG_PIT1_MCR_MDIS_RTI_POS                                      RBA_REG_PIT1_UL(2)
#define RBA_REG_PIT1_MCR_MDIS_RTI_LEN                                      RBA_REG_PIT1_UL(1)

/* RBA_REG_PIT1_LTMR64H_LTH (RO) */
#define RBA_REG_PIT1_LTMR64H_LTH_POS                                       RBA_REG_PIT1_UL(0)
#define RBA_REG_PIT1_LTMR64H_LTH_LEN                                       RBA_REG_PIT1_UL(32)

/* RBA_REG_PIT1_LTMR64L_LTL (RO) */
#define RBA_REG_PIT1_LTMR64L_LTL_POS                                       RBA_REG_PIT1_UL(0)
#define RBA_REG_PIT1_LTMR64L_LTL_LEN                                       RBA_REG_PIT1_UL(32)

/* RBA_REG_PIT1_RTI_LDVAL_TSV (RW) */
#define RBA_REG_PIT1_RTI_LDVAL_TSV_POS                                     RBA_REG_PIT1_UL(0)
#define RBA_REG_PIT1_RTI_LDVAL_TSV_LEN                                     RBA_REG_PIT1_UL(32)

/* RBA_REG_PIT1_RTI_CVAL_TVL (RO) */
#define RBA_REG_PIT1_RTI_CVAL_TVL_POS                                      RBA_REG_PIT1_UL(0)
#define RBA_REG_PIT1_RTI_CVAL_TVL_LEN                                      RBA_REG_PIT1_UL(32)

/* RBA_REG_PIT1_RTI_TCTRL_TEN (RW) */
#define RBA_REG_PIT1_RTI_TCTRL_TEN_POS                                     RBA_REG_PIT1_UL(0)
#define RBA_REG_PIT1_RTI_TCTRL_TEN_LEN                                     RBA_REG_PIT1_UL(1)

/* RBA_REG_PIT1_RTI_TCTRL_TIE (RW) */
#define RBA_REG_PIT1_RTI_TCTRL_TIE_POS                                     RBA_REG_PIT1_UL(1)
#define RBA_REG_PIT1_RTI_TCTRL_TIE_LEN                                     RBA_REG_PIT1_UL(1)

/* RBA_REG_PIT1_RTI_TCTRL_CHN (RW) */
#define RBA_REG_PIT1_RTI_TCTRL_CHN_POS                                     RBA_REG_PIT1_UL(2)
#define RBA_REG_PIT1_RTI_TCTRL_CHN_LEN                                     RBA_REG_PIT1_UL(1)

/* RBA_REG_PIT1_RTI_TFLG_TIF (W1C) */
#define RBA_REG_PIT1_RTI_TFLG_TIF_POS                                      RBA_REG_PIT1_UL(0)
#define RBA_REG_PIT1_RTI_TFLG_TIF_LEN                                      RBA_REG_PIT1_UL(1)

/* RBA_REG_PIT1_LDVALx_TSV (RW) */
#define RBA_REG_PIT1_LDVALx_TSV_POS                                        RBA_REG_PIT1_UL(0)
#define RBA_REG_PIT1_LDVALx_TSV_LEN                                        RBA_REG_PIT1_UL(32)

/* RBA_REG_PIT1_CVALx_TVL (RO) */
#define RBA_REG_PIT1_CVALx_TVL_POS                                         RBA_REG_PIT1_UL(0)
#define RBA_REG_PIT1_CVALx_TVL_LEN                                         RBA_REG_PIT1_UL(32)

/* RBA_REG_PIT1_TCTRLx_TEN (RW) */
#define RBA_REG_PIT1_TCTRLx_TEN_POS                                        RBA_REG_PIT1_UL(0)
#define RBA_REG_PIT1_TCTRLx_TEN_LEN                                        RBA_REG_PIT1_UL(1)

/* RBA_REG_PIT1_TCTRLx_TIE (RW) */
#define RBA_REG_PIT1_TCTRLx_TIE_POS                                        RBA_REG_PIT1_UL(1)
#define RBA_REG_PIT1_TCTRLx_TIE_LEN                                        RBA_REG_PIT1_UL(1)

/* RBA_REG_PIT1_TCTRLx_CHN (RW) */
#define RBA_REG_PIT1_TCTRLx_CHN_POS                                        RBA_REG_PIT1_UL(2)
#define RBA_REG_PIT1_TCTRLx_CHN_LEN                                        RBA_REG_PIT1_UL(1)

/* RBA_REG_PIT1_TFLGx_TIF (W1C) */
#define RBA_REG_PIT1_TFLGx_TIF_POS                                         RBA_REG_PIT1_UL(0)
#define RBA_REG_PIT1_TFLGx_TIF_LEN                                         RBA_REG_PIT1_UL(1)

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
