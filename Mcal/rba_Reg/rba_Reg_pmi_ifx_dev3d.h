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

 #ifndef RBA_PMI_IFX_DEV3D_H
 #define RBA_PMI_IFX_DEV3D_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_PMI_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module PMI on TC27x-D-C
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* This defines can only be used with _mtcr() _mfcr(). They are NOT usable with __mtcr __mfcr */
#define RBA_REG_PMI_STR_MXCR_OFFSET            0x9200
#define RBA_REG_PMI_CON1_MXCR_OFFSET        0x9204
#define RBA_REG_PMI_CON2_MXCR_OFFSET        0x9208
#define RBA_REG_PMI_CON0_MXCR_OFFSET        0x920C

#if 0
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 PSTR;                                            //[0xF8819200] : Program Synchronous Trap Register
    volatile uint32 PCON1;                                           //[0xF8819204] : Program Control 1
    volatile uint32 PCON2;                                           //[0xF8819208] : Program Control 2
    volatile uint32 PCON0;                                           //[0xF881920C] : Program Control 0
} rba_Reg_PMI_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_PMI_tst PMI0             RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_PMI_tst PMI1             RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_PMI_tst PMI2             RBA_REG_ATTR_MEM_BSS_SECTION;

#endif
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

/* RBA_REG_PMI_PSTR_FRE (rwh) */
#define RBA_REG_PMI_PSTR_FRE_POS                                           RBA_REG_PMI_UL(0)
#define RBA_REG_PMI_PSTR_FRE_LEN                                           RBA_REG_PMI_UL(1)

/* RBA_REG_PMI_PSTR_FGAE (rwh) */
#define RBA_REG_PMI_PSTR_FGAE_POS                                          RBA_REG_PMI_UL(1)
#define RBA_REG_PMI_PSTR_FGAE_LEN                                          RBA_REG_PMI_UL(1)

/* RBA_REG_PMI_PSTR_FBE (rwh) */
#define RBA_REG_PMI_PSTR_FBE_POS                                           RBA_REG_PMI_UL(2)
#define RBA_REG_PMI_PSTR_FBE_LEN                                           RBA_REG_PMI_UL(1)

/* RBA_REG_PMI_PSTR_FPE (rwh) */
#define RBA_REG_PMI_PSTR_FPE_POS                                           RBA_REG_PMI_UL(12)
#define RBA_REG_PMI_PSTR_FPE_LEN                                           RBA_REG_PMI_UL(1)

/* RBA_REG_PMI_PSTR_FME (rwh) */
#define RBA_REG_PMI_PSTR_FME_POS                                           RBA_REG_PMI_UL(14)
#define RBA_REG_PMI_PSTR_FME_LEN                                           RBA_REG_PMI_UL(1)

/* RBA_REG_PMI_PCON1_PCINV (rw) */
#define RBA_REG_PMI_PCON1_PCINV_POS                                        RBA_REG_PMI_UL(0)
#define RBA_REG_PMI_PCON1_PCINV_LEN                                        RBA_REG_PMI_UL(1)

/* RBA_REG_PMI_PCON1_PBINV (rw) */
#define RBA_REG_PMI_PCON1_PBINV_POS                                        RBA_REG_PMI_UL(1)
#define RBA_REG_PMI_PCON1_PBINV_LEN                                        RBA_REG_PMI_UL(1)

/* RBA_REG_PMI_PCON2_PCACHE_SZE (r) */
#define RBA_REG_PMI_PCON2_PCACHE_SZE_POS                                   RBA_REG_PMI_UL(0)
#define RBA_REG_PMI_PCON2_PCACHE_SZE_LEN                                   RBA_REG_PMI_UL(16)

/* RBA_REG_PMI_PCON2_PSCRATCH_SZE (r) */
#define RBA_REG_PMI_PCON2_PSCRATCH_SZE_POS                                 RBA_REG_PMI_UL(16)
#define RBA_REG_PMI_PCON2_PSCRATCH_SZE_LEN                                 RBA_REG_PMI_UL(16)

/* RBA_REG_PMI_PCON0_PCBYP (rw) */
#define RBA_REG_PMI_PCON0_PCBYP_POS                                        RBA_REG_PMI_UL(1)
#define RBA_REG_PMI_PCON0_PCBYP_LEN                                        RBA_REG_PMI_UL(1)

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
