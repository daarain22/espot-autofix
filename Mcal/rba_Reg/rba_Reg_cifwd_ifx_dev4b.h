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

 #ifndef RBA_CIFWD_IFX_DEV4B_H
 #define RBA_CIFWD_IFX_DEV4B_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_CIFWD_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module CIFWD on TC29x
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 CTRL;                                            //[0xF00E4400] : Watchdog Control Register
    volatile uint32 V_TIMEOUT;                                       //[0xF00E4404] : Watchdog Vertical Timeout Register
    volatile uint32 H_TIMEOUT;                                       //[0xF00E4408] : Watchdog Horizontal Timeout Register
    volatile uint32 IMSC;                                            //[0xF00E440C] : Watchdog Interrupt Mask Register
    volatile uint32 RIS;                                             //[0xF00E4410] : Watchdog Raw Interrupt Status Register
    volatile uint32 MIS;                                             //[0xF00E4414] : Watchdog Masked Interrupt Status Register
    volatile uint32 ICR;                                             //[0xF00E4418] : Watchdog Interrupt Clear Register
    volatile uint32 ISR;                                             //[0xF00E441C] : Watchdog Interrupt Set Register
} rba_Reg_CIFWD_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_CIFWD_tst CIFWD          RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_CIFWD_CTRL_WD_EN (RW) */
#define RBA_REG_CIFWD_CTRL_WD_EN_POS                                       RBA_REG_CIFWD_UL(0)
#define RBA_REG_CIFWD_CTRL_WD_EN_LEN                                       RBA_REG_CIFWD_UL(1)

/* RBA_REG_CIFWD_CTRL_RST_H_CNT (W) */
#define RBA_REG_CIFWD_CTRL_RST_H_CNT_POS                                   RBA_REG_CIFWD_UL(1)
#define RBA_REG_CIFWD_CTRL_RST_H_CNT_LEN                                   RBA_REG_CIFWD_UL(1)

/* RBA_REG_CIFWD_CTRL_RST_V_CNT (W) */
#define RBA_REG_CIFWD_CTRL_RST_V_CNT_POS                                   RBA_REG_CIFWD_UL(2)
#define RBA_REG_CIFWD_CTRL_RST_V_CNT_LEN                                   RBA_REG_CIFWD_UL(1)

/* RBA_REG_CIFWD_CTRL_RST_PD_CNT (W) */
#define RBA_REG_CIFWD_CTRL_RST_PD_CNT_POS                                  RBA_REG_CIFWD_UL(3)
#define RBA_REG_CIFWD_CTRL_RST_PD_CNT_LEN                                  RBA_REG_CIFWD_UL(1)

/* RBA_REG_CIFWD_CTRL_WD_PREDIV (RW) */
#define RBA_REG_CIFWD_CTRL_WD_PREDIV_POS                                   RBA_REG_CIFWD_UL(16)
#define RBA_REG_CIFWD_CTRL_WD_PREDIV_LEN                                   RBA_REG_CIFWD_UL(16)

/* RBA_REG_CIFWD_V_TIMEOUT_WD_VSE_TO (RW) */
#define RBA_REG_CIFWD_V_TIMEOUT_WD_VSE_TO_POS                              RBA_REG_CIFWD_UL(0)
#define RBA_REG_CIFWD_V_TIMEOUT_WD_VSE_TO_LEN                              RBA_REG_CIFWD_UL(16)

/* RBA_REG_CIFWD_V_TIMEOUT_WD_VES_TO (RW) */
#define RBA_REG_CIFWD_V_TIMEOUT_WD_VES_TO_POS                              RBA_REG_CIFWD_UL(16)
#define RBA_REG_CIFWD_V_TIMEOUT_WD_VES_TO_LEN                              RBA_REG_CIFWD_UL(16)

/* RBA_REG_CIFWD_H_TIMEOUT_WD_HSE_TO (RW) */
#define RBA_REG_CIFWD_H_TIMEOUT_WD_HSE_TO_POS                              RBA_REG_CIFWD_UL(0)
#define RBA_REG_CIFWD_H_TIMEOUT_WD_HSE_TO_LEN                              RBA_REG_CIFWD_UL(16)

/* RBA_REG_CIFWD_H_TIMEOUT_WD_HES_TO (RW) */
#define RBA_REG_CIFWD_H_TIMEOUT_WD_HES_TO_POS                              RBA_REG_CIFWD_UL(16)
#define RBA_REG_CIFWD_H_TIMEOUT_WD_HES_TO_LEN                              RBA_REG_CIFWD_UL(16)

/* RBA_REG_CIFWD_IMSC_IMSC_WD_HSE_TO (RW) */
#define RBA_REG_CIFWD_IMSC_IMSC_WD_HSE_TO_POS                              RBA_REG_CIFWD_UL(0)
#define RBA_REG_CIFWD_IMSC_IMSC_WD_HSE_TO_LEN                              RBA_REG_CIFWD_UL(1)

/* RBA_REG_CIFWD_IMSC_IMSC_WD_HES_TO (RW) */
#define RBA_REG_CIFWD_IMSC_IMSC_WD_HES_TO_POS                              RBA_REG_CIFWD_UL(1)
#define RBA_REG_CIFWD_IMSC_IMSC_WD_HES_TO_LEN                              RBA_REG_CIFWD_UL(1)

/* RBA_REG_CIFWD_IMSC_IMSC_WD_VSE_TO (RW) */
#define RBA_REG_CIFWD_IMSC_IMSC_WD_VSE_TO_POS                              RBA_REG_CIFWD_UL(2)
#define RBA_REG_CIFWD_IMSC_IMSC_WD_VSE_TO_LEN                              RBA_REG_CIFWD_UL(1)

/* RBA_REG_CIFWD_IMSC_IMSC_WD_VES_TO (RW) */
#define RBA_REG_CIFWD_IMSC_IMSC_WD_VES_TO_POS                              RBA_REG_CIFWD_UL(3)
#define RBA_REG_CIFWD_IMSC_IMSC_WD_VES_TO_LEN                              RBA_REG_CIFWD_UL(1)

/* RBA_REG_CIFWD_RIS_RIS_WD_HSE_TO (R) */
#define RBA_REG_CIFWD_RIS_RIS_WD_HSE_TO_POS                                RBA_REG_CIFWD_UL(0)
#define RBA_REG_CIFWD_RIS_RIS_WD_HSE_TO_LEN                                RBA_REG_CIFWD_UL(1)

/* RBA_REG_CIFWD_RIS_RIS_WD_HES_TO (R) */
#define RBA_REG_CIFWD_RIS_RIS_WD_HES_TO_POS                                RBA_REG_CIFWD_UL(1)
#define RBA_REG_CIFWD_RIS_RIS_WD_HES_TO_LEN                                RBA_REG_CIFWD_UL(1)

/* RBA_REG_CIFWD_RIS_RIS_WD_VSE_TO (R) */
#define RBA_REG_CIFWD_RIS_RIS_WD_VSE_TO_POS                                RBA_REG_CIFWD_UL(2)
#define RBA_REG_CIFWD_RIS_RIS_WD_VSE_TO_LEN                                RBA_REG_CIFWD_UL(1)

/* RBA_REG_CIFWD_RIS_RIS_WD_VES_TO (R) */
#define RBA_REG_CIFWD_RIS_RIS_WD_VES_TO_POS                                RBA_REG_CIFWD_UL(3)
#define RBA_REG_CIFWD_RIS_RIS_WD_VES_TO_LEN                                RBA_REG_CIFWD_UL(1)

/* RBA_REG_CIFWD_MIS_MIS_WD_HSE_TO (R) */
#define RBA_REG_CIFWD_MIS_MIS_WD_HSE_TO_POS                                RBA_REG_CIFWD_UL(0)
#define RBA_REG_CIFWD_MIS_MIS_WD_HSE_TO_LEN                                RBA_REG_CIFWD_UL(1)

/* RBA_REG_CIFWD_MIS_MIS_WD_HES_TO (R) */
#define RBA_REG_CIFWD_MIS_MIS_WD_HES_TO_POS                                RBA_REG_CIFWD_UL(1)
#define RBA_REG_CIFWD_MIS_MIS_WD_HES_TO_LEN                                RBA_REG_CIFWD_UL(1)

/* RBA_REG_CIFWD_MIS_MIS_WD_VSE_TO (R) */
#define RBA_REG_CIFWD_MIS_MIS_WD_VSE_TO_POS                                RBA_REG_CIFWD_UL(2)
#define RBA_REG_CIFWD_MIS_MIS_WD_VSE_TO_LEN                                RBA_REG_CIFWD_UL(1)

/* RBA_REG_CIFWD_MIS_MIS_WD_VES_TO (R) */
#define RBA_REG_CIFWD_MIS_MIS_WD_VES_TO_POS                                RBA_REG_CIFWD_UL(3)
#define RBA_REG_CIFWD_MIS_MIS_WD_VES_TO_LEN                                RBA_REG_CIFWD_UL(1)

/* RBA_REG_CIFWD_ICR_ICR_WD_HSE_TO (W) */
#define RBA_REG_CIFWD_ICR_ICR_WD_HSE_TO_POS                                RBA_REG_CIFWD_UL(0)
#define RBA_REG_CIFWD_ICR_ICR_WD_HSE_TO_LEN                                RBA_REG_CIFWD_UL(1)

/* RBA_REG_CIFWD_ICR_ICR_WD_HES_TO (W) */
#define RBA_REG_CIFWD_ICR_ICR_WD_HES_TO_POS                                RBA_REG_CIFWD_UL(1)
#define RBA_REG_CIFWD_ICR_ICR_WD_HES_TO_LEN                                RBA_REG_CIFWD_UL(1)

/* RBA_REG_CIFWD_ICR_ICR_WD_VSE_TO (W) */
#define RBA_REG_CIFWD_ICR_ICR_WD_VSE_TO_POS                                RBA_REG_CIFWD_UL(2)
#define RBA_REG_CIFWD_ICR_ICR_WD_VSE_TO_LEN                                RBA_REG_CIFWD_UL(1)

/* RBA_REG_CIFWD_ICR_ICR_WD_VES_TO (W) */
#define RBA_REG_CIFWD_ICR_ICR_WD_VES_TO_POS                                RBA_REG_CIFWD_UL(3)
#define RBA_REG_CIFWD_ICR_ICR_WD_VES_TO_LEN                                RBA_REG_CIFWD_UL(1)

/* RBA_REG_CIFWD_ISR_ISR_WD_HSE_TO (W) */
#define RBA_REG_CIFWD_ISR_ISR_WD_HSE_TO_POS                                RBA_REG_CIFWD_UL(0)
#define RBA_REG_CIFWD_ISR_ISR_WD_HSE_TO_LEN                                RBA_REG_CIFWD_UL(1)

/* RBA_REG_CIFWD_ISR_ISR_WD_HES_TO (W) */
#define RBA_REG_CIFWD_ISR_ISR_WD_HES_TO_POS                                RBA_REG_CIFWD_UL(1)
#define RBA_REG_CIFWD_ISR_ISR_WD_HES_TO_LEN                                RBA_REG_CIFWD_UL(1)

/* RBA_REG_CIFWD_ISR_ISR_WD_VSE_TO (W) */
#define RBA_REG_CIFWD_ISR_ISR_WD_VSE_TO_POS                                RBA_REG_CIFWD_UL(2)
#define RBA_REG_CIFWD_ISR_ISR_WD_VSE_TO_LEN                                RBA_REG_CIFWD_UL(1)

/* RBA_REG_CIFWD_ISR_ISR_WD_VES_TO (W) */
#define RBA_REG_CIFWD_ISR_ISR_WD_VES_TO_POS                                RBA_REG_CIFWD_UL(3)
#define RBA_REG_CIFWD_ISR_ISR_WD_VES_TO_LEN                                RBA_REG_CIFWD_UL(1)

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
