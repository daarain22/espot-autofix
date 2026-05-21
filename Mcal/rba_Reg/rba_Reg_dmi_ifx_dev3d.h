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

 #ifndef RBA_DMI_IFX_DEV3D_H
 #define RBA_DMI_IFX_DEV3D_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_DMI_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module DMI on TC27x-D-C
 *
 * \scope           [API]
 ***************************************************************************************************
*/

/* This defines can only be used with _mtcr() _mfcr(). They are NOT usable with __mtcr __mfcr */

#define RBA_REG_DMI_CON2_MXCR_OFFSET        0x9000
#define RBA_REG_DMI_STR_MXCR_OFFSET            0x9010
#define RBA_REG_DMI_ATR_MXCR_OFFSET            0x9018
#define RBA_REG_DMI_EADD_MXCR_OFFSET        0x901C
#define RBA_REG_DMI_CON0_MXCR_OFFSET        0x9040
#define RBA_REG_DMI_SEGEN_MXCR_OFFSET        0x1030

#if 0
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 SEGEN;                                           //[0xF8811030] : SRI Error Generation Register
    volatile uint32 RESERVED0[8179];                                 //[0xF8811034...0xF8818FFF] : reserved space
    volatile uint32 DCON2;                                           //[0xF8819000] : Data Control Register 2
    volatile uint32 RESERVED1[3];                                    //[0xF8819004...0xF881900F] : reserved space
    volatile uint32 DSTR;                                            //[0xF8819010] : Data Synchronous Trap Register
    volatile uint32 RESERVED2[1];                                    //[0xF8819014...0xF8819017] : reserved space
    volatile uint32 DATR;                                            //[0xF8819018] : Data Asynchronous Trap Register
    volatile uint32 DEADD;                                           //[0xF881901C] : Data Error Address Register
    volatile uint32 RESERVED3[8];                                    //[0xF8819020...0xF881903F] : reserved space
    volatile uint32 DCON0;                                           //[0xF8819040] : Data Memory Control Register
} rba_Reg_DMI_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_DMI_tst DMI0             RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_DMI_tst DMI1             RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_DMI_tst DMI2             RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_DMI_SEGEN_ADFLIP (RW) */
#define RBA_REG_DMI_SEGEN_ADFLIP_POS                                       RBA_REG_DMI_UL(0)
#define RBA_REG_DMI_SEGEN_ADFLIP_LEN                                       RBA_REG_DMI_UL(8)

/* RBA_REG_DMI_SEGEN_ADTYPE (RW) */
#define RBA_REG_DMI_SEGEN_ADTYPE_POS                                       RBA_REG_DMI_UL(8)
#define RBA_REG_DMI_SEGEN_ADTYPE_LEN                                       RBA_REG_DMI_UL(2)

/* RBA_REG_DMI_SEGEN_AE (RWH) */
#define RBA_REG_DMI_SEGEN_AE_POS                                           RBA_REG_DMI_UL(31)
#define RBA_REG_DMI_SEGEN_AE_LEN                                           RBA_REG_DMI_UL(1)

/* RBA_REG_DMI_DCON2_DCACHE_SZE (R) */
#define RBA_REG_DMI_DCON2_DCACHE_SZE_POS                                   RBA_REG_DMI_UL(0)
#define RBA_REG_DMI_DCON2_DCACHE_SZE_LEN                                   RBA_REG_DMI_UL(16)

/* RBA_REG_DMI_DCON2_DSCRATCH_SZE (R) */
#define RBA_REG_DMI_DCON2_DSCRATCH_SZE_POS                                 RBA_REG_DMI_UL(16)
#define RBA_REG_DMI_DCON2_DSCRATCH_SZE_LEN                                 RBA_REG_DMI_UL(16)

/* RBA_REG_DMI_DSTR_SRE (RWH) */
#define RBA_REG_DMI_DSTR_SRE_POS                                           RBA_REG_DMI_UL(0)
#define RBA_REG_DMI_DSTR_SRE_LEN                                           RBA_REG_DMI_UL(1)

/* RBA_REG_DMI_DSTR_GAE (RWH) */
#define RBA_REG_DMI_DSTR_GAE_POS                                           RBA_REG_DMI_UL(1)
#define RBA_REG_DMI_DSTR_GAE_LEN                                           RBA_REG_DMI_UL(1)

/* RBA_REG_DMI_DSTR_LBE (RWH) */
#define RBA_REG_DMI_DSTR_LBE_POS                                           RBA_REG_DMI_UL(2)
#define RBA_REG_DMI_DSTR_LBE_LEN                                           RBA_REG_DMI_UL(1)

/* RBA_REG_DMI_DSTR_CRE (RWH) */
#define RBA_REG_DMI_DSTR_CRE_POS                                           RBA_REG_DMI_UL(6)
#define RBA_REG_DMI_DSTR_CRE_LEN                                           RBA_REG_DMI_UL(1)

/* RBA_REG_DMI_DSTR_DTME (RWH) */
#define RBA_REG_DMI_DSTR_DTME_POS                                          RBA_REG_DMI_UL(14)
#define RBA_REG_DMI_DSTR_DTME_LEN                                          RBA_REG_DMI_UL(1)

/* RBA_REG_DMI_DSTR_LOE (RWH) */
#define RBA_REG_DMI_DSTR_LOE_POS                                           RBA_REG_DMI_UL(15)
#define RBA_REG_DMI_DSTR_LOE_LEN                                           RBA_REG_DMI_UL(1)

/* RBA_REG_DMI_DSTR_SDE (RWH) */
#define RBA_REG_DMI_DSTR_SDE_POS                                           RBA_REG_DMI_UL(16)
#define RBA_REG_DMI_DSTR_SDE_LEN                                           RBA_REG_DMI_UL(1)

/* RBA_REG_DMI_DSTR_SCE (RWH) */
#define RBA_REG_DMI_DSTR_SCE_POS                                           RBA_REG_DMI_UL(17)
#define RBA_REG_DMI_DSTR_SCE_LEN                                           RBA_REG_DMI_UL(1)

/* RBA_REG_DMI_DSTR_CAC (RWH) */
#define RBA_REG_DMI_DSTR_CAC_POS                                           RBA_REG_DMI_UL(18)
#define RBA_REG_DMI_DSTR_CAC_LEN                                           RBA_REG_DMI_UL(1)

/* RBA_REG_DMI_DSTR_MPE (RWH) */
#define RBA_REG_DMI_DSTR_MPE_POS                                           RBA_REG_DMI_UL(19)
#define RBA_REG_DMI_DSTR_MPE_LEN                                           RBA_REG_DMI_UL(1)

/* RBA_REG_DMI_DSTR_CLE (RWH) */
#define RBA_REG_DMI_DSTR_CLE_POS                                           RBA_REG_DMI_UL(20)
#define RBA_REG_DMI_DSTR_CLE_LEN                                           RBA_REG_DMI_UL(1)

/* RBA_REG_DMI_DSTR_ALN (RWH) */
#define RBA_REG_DMI_DSTR_ALN_POS                                           RBA_REG_DMI_UL(24)
#define RBA_REG_DMI_DSTR_ALN_LEN                                           RBA_REG_DMI_UL(1)

/* RBA_REG_DMI_DATR_SBE (RWH) */
#define RBA_REG_DMI_DATR_SBE_POS                                           RBA_REG_DMI_UL(3)
#define RBA_REG_DMI_DATR_SBE_LEN                                           RBA_REG_DMI_UL(1)

/* RBA_REG_DMI_DATR_CWE (RWH) */
#define RBA_REG_DMI_DATR_CWE_POS                                           RBA_REG_DMI_UL(9)
#define RBA_REG_DMI_DATR_CWE_LEN                                           RBA_REG_DMI_UL(1)

/* RBA_REG_DMI_DATR_CFE (RWH) */
#define RBA_REG_DMI_DATR_CFE_POS                                           RBA_REG_DMI_UL(10)
#define RBA_REG_DMI_DATR_CFE_LEN                                           RBA_REG_DMI_UL(1)

/* RBA_REG_DMI_DATR_SOE (RWH) */
#define RBA_REG_DMI_DATR_SOE_POS                                           RBA_REG_DMI_UL(14)
#define RBA_REG_DMI_DATR_SOE_LEN                                           RBA_REG_DMI_UL(1)

/* RBA_REG_DMI_DATR_SME (RWH) */
#define RBA_REG_DMI_DATR_SME_POS                                           RBA_REG_DMI_UL(15)
#define RBA_REG_DMI_DATR_SME_LEN                                           RBA_REG_DMI_UL(1)

/* RBA_REG_DMI_DEADD_ERROR_ADDRESS (RH) */
#define RBA_REG_DMI_DEADD_ERROR_ADDRESS_POS                                RBA_REG_DMI_UL(0)
#define RBA_REG_DMI_DEADD_ERROR_ADDRESS_LEN                                RBA_REG_DMI_UL(32)

/* RBA_REG_DMI_DCON0_DCBYP (RW) */
#define RBA_REG_DMI_DCON0_DCBYP_POS                                        RBA_REG_DMI_UL(1)
#define RBA_REG_DMI_DCON0_DCBYP_LEN                                        RBA_REG_DMI_UL(1)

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
