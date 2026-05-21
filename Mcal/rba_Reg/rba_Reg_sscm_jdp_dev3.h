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

#ifndef RBA_SSCM_JDP_DEV3_H
#define RBA_SSCM_JDP_DEV3_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_SSCM_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module SSCM on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint16 STATUS;                                          //[0xFFFF8000] : SSCM System Status
    volatile uint16 MEMCONFIG;                                       //[0xFFFF8002] : SSCM System Memory and ID Register
    volatile uint16 RESERVED0[1];                                    //[0xFFFF8004...0xFFFF8005] : reserved space
    volatile uint16 ERROR;                                           //[0xFFFF8006] : SSCM Error Configuration Register
    volatile uint16 DEBUGPORT;                                       //[0xFFFF8008] : SSCM Debug Status Port Register
    volatile uint16 RESERVED1[11];                                   //[0xFFFF800A...0xFFFF801F] : reserved space
    volatile uint32 UOPS;                                            //[0xFFFF8020] : SSCM HSM and User Option Status Register
    volatile uint32 RESERVED2[1];                                    //[0xFFFF8024...0xFFFF8027] : reserved space
    volatile uint32 PSA;                                             //[0xFFFF8028] : Processor Start Address Register
    volatile uint32 RESERVED3[1];                                    //[0xFFFF802C...0xFFFF802F] : reserved space
    volatile uint32 HSA;                                             //[0xFFFF8030] : SSCM HSM Start Address Register
} rba_Reg_SSCM_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_SSCM_tst SSCM            RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_SSCM_STATUS_VLE (RW) */
#define RBA_REG_SSCM_STATUS_VLE_POS                                        RBA_REG_SSCM_UL(4)
#define RBA_REG_SSCM_STATUS_VLE_LEN                                        RBA_REG_SSCM_UL(1)

/* RBA_REG_SSCM_STATUS_BMODE (RW) */
#define RBA_REG_SSCM_STATUS_BMODE_POS                                      RBA_REG_SSCM_UL(5)
#define RBA_REG_SSCM_STATUS_BMODE_LEN                                      RBA_REG_SSCM_UL(3)

/* RBA_REG_SSCM_STATUS_NXEN (RW) */
#define RBA_REG_SSCM_STATUS_NXEN_POS                                       RBA_REG_SSCM_UL(11)
#define RBA_REG_SSCM_STATUS_NXEN_LEN                                       RBA_REG_SSCM_UL(1)

/* RBA_REG_SSCM_STATUS_NXEN1 (RW) */
#define RBA_REG_SSCM_STATUS_NXEN1_POS                                      RBA_REG_SSCM_UL(12)
#define RBA_REG_SSCM_STATUS_NXEN1_LEN                                      RBA_REG_SSCM_UL(1)

/* RBA_REG_SSCM_STATUS_CER (RW) */
#define RBA_REG_SSCM_STATUS_CER_POS                                        RBA_REG_SSCM_UL(14)
#define RBA_REG_SSCM_STATUS_CER_LEN                                        RBA_REG_SSCM_UL(1)

/* RBA_REG_SSCM_MEMCONFIG_MREV (RO) */
#define RBA_REG_SSCM_MEMCONFIG_MREV_POS                                    RBA_REG_SSCM_UL(1)
#define RBA_REG_SSCM_MEMCONFIG_MREV_LEN                                    RBA_REG_SSCM_UL(4)

/* RBA_REG_SSCM_MEMCONFIG_JPIN (RO) */
#define RBA_REG_SSCM_MEMCONFIG_JPIN_POS                                    RBA_REG_SSCM_UL(6)
#define RBA_REG_SSCM_MEMCONFIG_JPIN_LEN                                    RBA_REG_SSCM_UL(10)

/* RBA_REG_SSCM_ERROR_RAE (RW) */
#define RBA_REG_SSCM_ERROR_RAE_POS                                         RBA_REG_SSCM_UL(0)
#define RBA_REG_SSCM_ERROR_RAE_LEN                                         RBA_REG_SSCM_UL(1)

/* RBA_REG_SSCM_ERROR_PAE (RW) */
#define RBA_REG_SSCM_ERROR_PAE_POS                                         RBA_REG_SSCM_UL(1)
#define RBA_REG_SSCM_ERROR_PAE_LEN                                         RBA_REG_SSCM_UL(1)

/* RBA_REG_SSCM_DEBUGPORT_DEBUG_MODE (RW) */
#define RBA_REG_SSCM_DEBUGPORT_DEBUG_MODE_POS                              RBA_REG_SSCM_UL(0)
#define RBA_REG_SSCM_DEBUGPORT_DEBUG_MODE_LEN                              RBA_REG_SSCM_UL(3)

/* RBA_REG_SSCM_UOPS_HSE (RO) */
#define RBA_REG_SSCM_UOPS_HSE_POS                                          RBA_REG_SSCM_UL(0)
#define RBA_REG_SSCM_UOPS_HSE_LEN                                          RBA_REG_SSCM_UL(1)

/* RBA_REG_SSCM_UOPS_HSB (RO) */
#define RBA_REG_SSCM_UOPS_HSB_POS                                          RBA_REG_SSCM_UL(1)
#define RBA_REG_SSCM_UOPS_HSB_LEN                                          RBA_REG_SSCM_UL(3)

/* RBA_REG_SSCM_PSA_SADR (RO) */
#define RBA_REG_SSCM_PSA_SADR_POS                                          RBA_REG_SSCM_UL(0)
#define RBA_REG_SSCM_PSA_SADR_LEN                                          RBA_REG_SSCM_UL(32)

/* RBA_REG_SSCM_HSA_HADR (RO) */
#define RBA_REG_SSCM_HSA_HADR_POS                                          RBA_REG_SSCM_UL(0)
#define RBA_REG_SSCM_HSA_HADR_LEN                                          RBA_REG_SSCM_UL(32)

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
