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

#ifndef RBA_HSM2HOST_JDP_DEV3_H
#define RBA_HSM2HOST_JDP_DEV3_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_HSM2HOST_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module HSM2HOST on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 HSM2HTF;                                         //[0xA3F88000] : HSM to Host Flags
    volatile uint32 HSM2HTIE;                                        //[0xA3F88004] : HSM to Host Interrupt Enable
    volatile uint32 HT2HSMF;                                         //[0xA3F88008] : Host to HSM Flags
    volatile uint32 HT2HSMIE;                                        //[0xA3F8800C] : Host to HSM Interrupt Enable
    volatile uint32 HSM2HTS;                                         //[0xA3F88010] : HSM to Host Status
    volatile uint32 HT2HSMS;                                         //[0xA3F88014] : Host to HSM Status
} rba_Reg_HSM2HOST_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_HSM2HOST_tst HSM2HOST    RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_HSM2HOST_HSM2HTF_FLAG (RW) */
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG_POS                                  RBA_REG_HSM2HOST_UL(0)
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG_LEN                                  RBA_REG_HSM2HOST_UL(32)

/* RBA_REG_HSM2HOST_HSM2HTIE_IE (RW) */
#define RBA_REG_HSM2HOST_HSM2HTIE_IE_POS                                   RBA_REG_HSM2HOST_UL(0)
#define RBA_REG_HSM2HOST_HSM2HTIE_IE_LEN                                   RBA_REG_HSM2HOST_UL(32)

/* RBA_REG_HSM2HOST_HT2HSMF_FLAG (RW) */
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG_POS                                  RBA_REG_HSM2HOST_UL(0)
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG_LEN                                  RBA_REG_HSM2HOST_UL(32)

/* RBA_REG_HSM2HOST_HT2HSMIE_IE (RW) */
#define RBA_REG_HSM2HOST_HT2HSMIE_IE_POS                                   RBA_REG_HSM2HOST_UL(0)
#define RBA_REG_HSM2HOST_HT2HSMIE_IE_LEN                                   RBA_REG_HSM2HOST_UL(32)

/* RBA_REG_HSM2HOST_HSM2HTS_STATUS (RW) */
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS_POS                                RBA_REG_HSM2HOST_UL(0)
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS_LEN                                RBA_REG_HSM2HOST_UL(32)

/* RBA_REG_HSM2HOST_HT2HSMS_STATUS (RW) */
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS_POS                                RBA_REG_HSM2HOST_UL(0)
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS_LEN                                RBA_REG_HSM2HOST_UL(32)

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
