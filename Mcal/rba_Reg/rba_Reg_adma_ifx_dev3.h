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

#ifndef RBA_ADMA_IFX_DEV3_H
#define RBA_ADMA_IFX_DEV3_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_ADMA_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module ADMA on TC27xA
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 CLC;                                             //[0xF8700900] : Clock Control Register
    volatile uint32 RESERVED0[1];                                    //[0xF8700904...0xF8700907] : reserved space
    volatile uint32 MODID;                                           //[0xF8700908] : Module Identification Register
    volatile uint32 ERRSR;                                           //[0xF870090C] : Error Status Register
    volatile uint32 SADR;                                            //[0xF8700910] : Source Address Register
    volatile uint32 DADR;                                            //[0xF8700914] : Destination Address Register
    volatile uint32 CNT;                                             //[0xF8700918] : Counter Register
    volatile uint32 CTRL;                                            //[0xF870091C] : Control Register
    volatile uint32 KRST[2];                                         //[0xF8700920...0xF8700924] : Kernel Reset Register 0
    volatile uint32 KRSTCLR;                                         //[0xF8700928] : Kernel Reset Status Clear Register
    volatile uint32 ODA;                                             //[0xF870092C] : OCDS Debug Access Register
    volatile uint32 OCS;                                             //[0xF8700930] : OCDS Control and Status
} rba_Reg_ADMA_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_ADMA_tst ADMA            RBA_REG_ATTR_MEM_BSS_SECTION;

/*
 ***************************************************************************************************
 * Definitions of bits and bitfields.
 * Each bit(field) is defined by its position and length.
 *
 * Example:
 *                       /- length -\
 *           0000 0000 00xx xxxx xxxx 0000 0000 0000
 *           |                      ^              |
 *      Bit 31                      |              Bit 0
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

/* RBA_REG_ADMA_CLC_DISR (rw) */
#define RBA_REG_ADMA_CLC_DISR_POS                                          RBA_REG_ADMA_UL(0)
#define RBA_REG_ADMA_CLC_DISR_LEN                                          RBA_REG_ADMA_UL(1)

/* RBA_REG_ADMA_CLC_DISS (rh) */
#define RBA_REG_ADMA_CLC_DISS_POS                                          RBA_REG_ADMA_UL(1)
#define RBA_REG_ADMA_CLC_DISS_LEN                                          RBA_REG_ADMA_UL(1)

/* RBA_REG_ADMA_MODID_MODREV (r) */
#define RBA_REG_ADMA_MODID_MODREV_POS                                      RBA_REG_ADMA_UL(0)
#define RBA_REG_ADMA_MODID_MODREV_LEN                                      RBA_REG_ADMA_UL(8)

/* RBA_REG_ADMA_MODID_MODTYPE (r) */
#define RBA_REG_ADMA_MODID_MODTYPE_POS                                     RBA_REG_ADMA_UL(8)
#define RBA_REG_ADMA_MODID_MODTYPE_LEN                                     RBA_REG_ADMA_UL(8)

/* RBA_REG_ADMA_MODID_MODNUMBER (r) */
#define RBA_REG_ADMA_MODID_MODNUMBER_POS                                   RBA_REG_ADMA_UL(16)
#define RBA_REG_ADMA_MODID_MODNUMBER_LEN                                   RBA_REG_ADMA_UL(16)

/* RBA_REG_ADMA_ERRSR_ME (rh) */
#define RBA_REG_ADMA_ERRSR_ME_POS                                          RBA_REG_ADMA_UL(0)
#define RBA_REG_ADMA_ERRSR_ME_LEN                                          RBA_REG_ADMA_UL(1)

/* RBA_REG_ADMA_ERRSR_SE (rh) */
#define RBA_REG_ADMA_ERRSR_SE_POS                                          RBA_REG_ADMA_UL(1)
#define RBA_REG_ADMA_ERRSR_SE_LEN                                          RBA_REG_ADMA_UL(1)

/* RBA_REG_ADMA_ERRSR_SRI_ECC (rh) */
#define RBA_REG_ADMA_ERRSR_SRI_ECC_POS                                     RBA_REG_ADMA_UL(2)
#define RBA_REG_ADMA_ERRSR_SRI_ECC_LEN                                     RBA_REG_ADMA_UL(1)

/* RBA_REG_ADMA_SADR_SADR (rwh) */
#define RBA_REG_ADMA_SADR_SADR_POS                                         RBA_REG_ADMA_UL(0)
#define RBA_REG_ADMA_SADR_SADR_LEN                                         RBA_REG_ADMA_UL(32)

/* RBA_REG_ADMA_DADR_DADR (rwh) */
#define RBA_REG_ADMA_DADR_DADR_POS                                         RBA_REG_ADMA_UL(0)
#define RBA_REG_ADMA_DADR_DADR_LEN                                         RBA_REG_ADMA_UL(32)

/* RBA_REG_ADMA_CNT_CNT (rwh) */
#define RBA_REG_ADMA_CNT_CNT_POS                                           RBA_REG_ADMA_UL(0)
#define RBA_REG_ADMA_CNT_CNT_LEN                                           RBA_REG_ADMA_UL(32)

/* RBA_REG_ADMA_CTRL_EN (rwh) */
#define RBA_REG_ADMA_CTRL_EN_POS                                           RBA_REG_ADMA_UL(0)
#define RBA_REG_ADMA_CTRL_EN_LEN                                           RBA_REG_ADMA_UL(1)

/* RBA_REG_ADMA_CTRL_ENCN (rw) */
#define RBA_REG_ADMA_CTRL_ENCN_POS                                         RBA_REG_ADMA_UL(1)
#define RBA_REG_ADMA_CTRL_ENCN_LEN                                         RBA_REG_ADMA_UL(1)

/* RBA_REG_ADMA_CTRL_READY (rh) */
#define RBA_REG_ADMA_CTRL_READY_POS                                        RBA_REG_ADMA_UL(2)
#define RBA_REG_ADMA_CTRL_READY_LEN                                        RBA_REG_ADMA_UL(1)

/* RBA_REG_ADMA_CTRL_ERR (rh) */
#define RBA_REG_ADMA_CTRL_ERR_POS                                          RBA_REG_ADMA_UL(3)
#define RBA_REG_ADMA_CTRL_ERR_LEN                                          RBA_REG_ADMA_UL(1)

/* RBA_REG_ADMA_CTRL_ECC_STOP (rw) */
#define RBA_REG_ADMA_CTRL_ECC_STOP_POS                                     RBA_REG_ADMA_UL(4)
#define RBA_REG_ADMA_CTRL_ECC_STOP_LEN                                     RBA_REG_ADMA_UL(1)

/* RBA_REG_ADMA_KRSTx_RST (rwh) */
#define RBA_REG_ADMA_KRSTx_RST_POS                                         RBA_REG_ADMA_UL(0)
#define RBA_REG_ADMA_KRSTx_RST_LEN                                         RBA_REG_ADMA_UL(1)

/* RBA_REG_ADMA_KRSTx_RSTSTAT (rh) */
#define RBA_REG_ADMA_KRSTx_RSTSTAT_POS                                     RBA_REG_ADMA_UL(1)
#define RBA_REG_ADMA_KRSTx_RSTSTAT_LEN                                     RBA_REG_ADMA_UL(1)

/* RBA_REG_ADMA_KRSTCLR_CLR (w) */
#define RBA_REG_ADMA_KRSTCLR_CLR_POS                                       RBA_REG_ADMA_UL(0)
#define RBA_REG_ADMA_KRSTCLR_CLR_LEN                                       RBA_REG_ADMA_UL(1)

/* RBA_REG_ADMA_ODA_DDREN (rw) */
#define RBA_REG_ADMA_ODA_DDREN_POS                                         RBA_REG_ADMA_UL(0)
#define RBA_REG_ADMA_ODA_DDREN_LEN                                         RBA_REG_ADMA_UL(1)

/* RBA_REG_ADMA_ODA_DREN (rw) */
#define RBA_REG_ADMA_ODA_DREN_POS                                          RBA_REG_ADMA_UL(1)
#define RBA_REG_ADMA_ODA_DREN_LEN                                          RBA_REG_ADMA_UL(1)

/* RBA_REG_ADMA_OCS_SUS (rw) */
#define RBA_REG_ADMA_OCS_SUS_POS                                           RBA_REG_ADMA_UL(24)
#define RBA_REG_ADMA_OCS_SUS_LEN                                           RBA_REG_ADMA_UL(4)

/* RBA_REG_ADMA_OCS_SUS_P (w) */
#define RBA_REG_ADMA_OCS_SUS_P_POS                                         RBA_REG_ADMA_UL(28)
#define RBA_REG_ADMA_OCS_SUS_P_LEN                                         RBA_REG_ADMA_UL(1)

/* RBA_REG_ADMA_OCS_SUSSTA (rh) */
#define RBA_REG_ADMA_OCS_SUSSTA_POS                                        RBA_REG_ADMA_UL(29)
#define RBA_REG_ADMA_OCS_SUSSTA_LEN                                        RBA_REG_ADMA_UL(1)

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
