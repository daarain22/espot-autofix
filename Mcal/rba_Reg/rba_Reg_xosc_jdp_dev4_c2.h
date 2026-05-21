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

 #ifndef RBA_XOSC_JDP_DEV4_C2_H
 #define RBA_XOSC_JDP_DEV4_C2_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_XOSC_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module XOSC on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 CTL;                                             //[0xFFFB0080] : XOSC Control                        Register
} rba_Reg_XOSC_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_XOSC_tst XOSC            RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_XOSC_CTL_I_OSC (RW) */
#define RBA_REG_XOSC_CTL_I_OSC_POS                                         RBA_REG_XOSC_UL(7)
#define RBA_REG_XOSC_CTL_I_OSC_LEN                                         RBA_REG_XOSC_UL(1)

/* RBA_REG_XOSC_CTL_M_OSC (RW) */
#define RBA_REG_XOSC_CTL_M_OSC_POS                                         RBA_REG_XOSC_UL(15)
#define RBA_REG_XOSC_CTL_M_OSC_LEN                                         RBA_REG_XOSC_UL(1)

/* RBA_REG_XOSC_CTL_EOCV (RW) */
#define RBA_REG_XOSC_CTL_EOCV_POS                                          RBA_REG_XOSC_UL(16)
#define RBA_REG_XOSC_CTL_EOCV_LEN                                          RBA_REG_XOSC_UL(8)

/* RBA_REG_XOSC_CTL_OSCBYP (RW) */
#define RBA_REG_XOSC_CTL_OSCBYP_POS                                        RBA_REG_XOSC_UL(31)
#define RBA_REG_XOSC_CTL_OSCBYP_LEN                                        RBA_REG_XOSC_UL(1)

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
