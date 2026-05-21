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

 #ifndef RBA_CPU_IFX_DEV3D_H
 #define RBA_CPU_IFX_DEV3D_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_CPU_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module CPU on TC27x-D-C
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* This defines can only be used with _mtcr() _mfcr(). They are NOT usable with __mtcr __mfcr */
#define RBA_REG_CPU_SMACON_MXCR_OFFSET        0x900C
#define RBA_REG_CPU_DIEAR_MXCR_OFFSET        0x9020
#define RBA_REG_CPU_DIETR_MXCR_OFFSET        0x9024
#define RBA_REG_CPU_PIEAR_MXCR_OFFSET        0x9210
#define RBA_REG_CPU_PIETR_MXCR_OFFSET        0x9214

#if 0
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 SMACON;                                          //[0xF881900C] : SIST Mode Access Control Register
    volatile uint32 RESERVED0[4];                                    //[0xF8819010...0xF881901F] : reserved space
    volatile uint32 DIEAR;                                           //[0xF8819020] : Data Integrity Error Address Register
    volatile uint32 DIETR;                                           //[0xF8819024] : Data Integrity Error Trap Register
    volatile uint32 RESERVED1[122];                                  //[0xF8819028...0xF881920F] : reserved space
    volatile uint32 PIEAR;                                           //[0xF8819210] : Program Integrity Error Address Register
    volatile uint32 PIETR;                                           //[0xF8819214] : Program Integrity Error Trap Register
} rba_Reg_CPU_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_CPU_tst CPU0             RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_CPU_tst CPU1             RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_CPU_tst CPU2             RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_CPU_SMACON_PC (RW) */
#define RBA_REG_CPU_SMACON_PC_POS                                          RBA_REG_CPU_UL(0)
#define RBA_REG_CPU_SMACON_PC_LEN                                          RBA_REG_CPU_UL(1)

/* RBA_REG_CPU_SMACON_PT (RW) */
#define RBA_REG_CPU_SMACON_PT_POS                                          RBA_REG_CPU_UL(2)
#define RBA_REG_CPU_SMACON_PT_LEN                                          RBA_REG_CPU_UL(1)

/* RBA_REG_CPU_SMACON_DC (RW) */
#define RBA_REG_CPU_SMACON_DC_POS                                          RBA_REG_CPU_UL(8)
#define RBA_REG_CPU_SMACON_DC_LEN                                          RBA_REG_CPU_UL(1)

/* RBA_REG_CPU_SMACON_DT (RW) */
#define RBA_REG_CPU_SMACON_DT_POS                                          RBA_REG_CPU_UL(10)
#define RBA_REG_CPU_SMACON_DT_LEN                                          RBA_REG_CPU_UL(1)

/* RBA_REG_CPU_SMACON_IODT (RW) */
#define RBA_REG_CPU_SMACON_IODT_POS                                        RBA_REG_CPU_UL(24)
#define RBA_REG_CPU_SMACON_IODT_LEN                                        RBA_REG_CPU_UL(1)

/* RBA_REG_CPU_DIEAR_TA (RH) */
#define RBA_REG_CPU_DIEAR_TA_POS                                           RBA_REG_CPU_UL(0)
#define RBA_REG_CPU_DIEAR_TA_LEN                                           RBA_REG_CPU_UL(32)

/* RBA_REG_CPU_DIETR_IED (RWH) */
#define RBA_REG_CPU_DIETR_IED_POS                                          RBA_REG_CPU_UL(0)
#define RBA_REG_CPU_DIETR_IED_LEN                                          RBA_REG_CPU_UL(1)

/* RBA_REG_CPU_DIETR_IE_T (RH) */
#define RBA_REG_CPU_DIETR_IE_T_POS                                         RBA_REG_CPU_UL(1)
#define RBA_REG_CPU_DIETR_IE_T_LEN                                         RBA_REG_CPU_UL(1)

/* RBA_REG_CPU_DIETR_IE_C (RH) */
#define RBA_REG_CPU_DIETR_IE_C_POS                                         RBA_REG_CPU_UL(2)
#define RBA_REG_CPU_DIETR_IE_C_LEN                                         RBA_REG_CPU_UL(1)

/* RBA_REG_CPU_DIETR_IE_S (RH) */
#define RBA_REG_CPU_DIETR_IE_S_POS                                         RBA_REG_CPU_UL(3)
#define RBA_REG_CPU_DIETR_IE_S_LEN                                         RBA_REG_CPU_UL(1)

/* RBA_REG_CPU_DIETR_IE_BI (RH) */
#define RBA_REG_CPU_DIETR_IE_BI_POS                                        RBA_REG_CPU_UL(4)
#define RBA_REG_CPU_DIETR_IE_BI_LEN                                        RBA_REG_CPU_UL(1)

/* RBA_REG_CPU_DIETR_E_INFO (RH) */
#define RBA_REG_CPU_DIETR_E_INFO_POS                                       RBA_REG_CPU_UL(5)
#define RBA_REG_CPU_DIETR_E_INFO_LEN                                       RBA_REG_CPU_UL(6)

/* RBA_REG_CPU_DIETR_IE_DUAL (RH) */
#define RBA_REG_CPU_DIETR_IE_DUAL_POS                                      RBA_REG_CPU_UL(11)
#define RBA_REG_CPU_DIETR_IE_DUAL_LEN                                      RBA_REG_CPU_UL(1)

/* RBA_REG_CPU_DIETR_IE_SP (RH) */
#define RBA_REG_CPU_DIETR_IE_SP_POS                                        RBA_REG_CPU_UL(12)
#define RBA_REG_CPU_DIETR_IE_SP_LEN                                        RBA_REG_CPU_UL(1)

/* RBA_REG_CPU_DIETR_IE_BS (RH) */
#define RBA_REG_CPU_DIETR_IE_BS_POS                                        RBA_REG_CPU_UL(13)
#define RBA_REG_CPU_DIETR_IE_BS_LEN                                        RBA_REG_CPU_UL(1)

/* RBA_REG_CPU_PIEAR_TA (RH) */
#define RBA_REG_CPU_PIEAR_TA_POS                                           RBA_REG_CPU_UL(0)
#define RBA_REG_CPU_PIEAR_TA_LEN                                           RBA_REG_CPU_UL(32)

/* RBA_REG_CPU_PIETR_IED (RWH) */
#define RBA_REG_CPU_PIETR_IED_POS                                          RBA_REG_CPU_UL(0)
#define RBA_REG_CPU_PIETR_IED_LEN                                          RBA_REG_CPU_UL(1)

/* RBA_REG_CPU_PIETR_IE_T (RH) */
#define RBA_REG_CPU_PIETR_IE_T_POS                                         RBA_REG_CPU_UL(1)
#define RBA_REG_CPU_PIETR_IE_T_LEN                                         RBA_REG_CPU_UL(1)

/* RBA_REG_CPU_PIETR_IE_C (RH) */
#define RBA_REG_CPU_PIETR_IE_C_POS                                         RBA_REG_CPU_UL(2)
#define RBA_REG_CPU_PIETR_IE_C_LEN                                         RBA_REG_CPU_UL(1)

/* RBA_REG_CPU_PIETR_IE_S (RH) */
#define RBA_REG_CPU_PIETR_IE_S_POS                                         RBA_REG_CPU_UL(3)
#define RBA_REG_CPU_PIETR_IE_S_LEN                                         RBA_REG_CPU_UL(1)

/* RBA_REG_CPU_PIETR_IE_BI (RH) */
#define RBA_REG_CPU_PIETR_IE_BI_POS                                        RBA_REG_CPU_UL(4)
#define RBA_REG_CPU_PIETR_IE_BI_LEN                                        RBA_REG_CPU_UL(1)

/* RBA_REG_CPU_PIETR_E_INFO (RH) */
#define RBA_REG_CPU_PIETR_E_INFO_POS                                       RBA_REG_CPU_UL(5)
#define RBA_REG_CPU_PIETR_E_INFO_LEN                                       RBA_REG_CPU_UL(6)

/* RBA_REG_CPU_PIETR_IE_DUAL (R) */
#define RBA_REG_CPU_PIETR_IE_DUAL_POS                                      RBA_REG_CPU_UL(11)
#define RBA_REG_CPU_PIETR_IE_DUAL_LEN                                      RBA_REG_CPU_UL(1)

/* RBA_REG_CPU_PIETR_IE_SP (RH) */
#define RBA_REG_CPU_PIETR_IE_SP_POS                                        RBA_REG_CPU_UL(12)
#define RBA_REG_CPU_PIETR_IE_SP_LEN                                        RBA_REG_CPU_UL(1)

/* RBA_REG_CPU_PIETR_IE_BS (RH) */
#define RBA_REG_CPU_PIETR_IE_BS_POS                                        RBA_REG_CPU_UL(13)
#define RBA_REG_CPU_PIETR_IE_BS_LEN                                        RBA_REG_CPU_UL(1)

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
