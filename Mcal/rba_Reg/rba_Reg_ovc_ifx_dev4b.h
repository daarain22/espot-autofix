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

 #ifndef RBA_OVC_IFX_DEV4B_H
 #define RBA_OVC_IFX_DEV4B_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_OVC_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module OVC on TC29x
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 RABR;                                            //[0xF880FB10] : Redirected Address Base Register 0
    volatile uint32 OTAR;                                            //[0xF880FB14] : Overlay Target Address Register 0
    volatile uint32 OMASK;                                           //[0xF880FB18] : Overlay Mask Register 0
} rba_Reg_OVC_Unit_tst;

typedef rba_Reg_OVC_Unit_tst OVC_OvrReg_t;

 typedef struct
{
    volatile uint32 OSEL;                                            //[0xF880FB00] : Overlay Range Select Register
    volatile uint32 RESERVED0[3];                                    //[0xF880FB04...0xF880FB0F] : reserved space
    rba_Reg_OVC_Unit_tst           OVR[32];
} rba_Reg_OVC_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_OVC_tst OVC0             RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_OVC_tst OVC1             RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_OVC_tst OVC2             RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_OVC_tst OVC[3]           RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_OVC_OSEL_SHOVEN0 (RW) */
#define RBA_REG_OVC_OSEL_SHOVEN0_POS                                       RBA_REG_OVC_UL(0)
#define RBA_REG_OVC_OSEL_SHOVEN0_LEN                                       RBA_REG_OVC_UL(1)

/* RBA_REG_OVC_OSEL_SHOVEN1 (RW) */
#define RBA_REG_OVC_OSEL_SHOVEN1_POS                                       RBA_REG_OVC_UL(1)
#define RBA_REG_OVC_OSEL_SHOVEN1_LEN                                       RBA_REG_OVC_UL(1)

/* RBA_REG_OVC_OSEL_SHOVEN2 (RW) */
#define RBA_REG_OVC_OSEL_SHOVEN2_POS                                       RBA_REG_OVC_UL(2)
#define RBA_REG_OVC_OSEL_SHOVEN2_LEN                                       RBA_REG_OVC_UL(1)

/* RBA_REG_OVC_OSEL_SHOVEN3 (RW) */
#define RBA_REG_OVC_OSEL_SHOVEN3_POS                                       RBA_REG_OVC_UL(3)
#define RBA_REG_OVC_OSEL_SHOVEN3_LEN                                       RBA_REG_OVC_UL(1)

/* RBA_REG_OVC_OSEL_SHOVEN4 (RW) */
#define RBA_REG_OVC_OSEL_SHOVEN4_POS                                       RBA_REG_OVC_UL(4)
#define RBA_REG_OVC_OSEL_SHOVEN4_LEN                                       RBA_REG_OVC_UL(1)

/* RBA_REG_OVC_OSEL_SHOVEN5 (RW) */
#define RBA_REG_OVC_OSEL_SHOVEN5_POS                                       RBA_REG_OVC_UL(5)
#define RBA_REG_OVC_OSEL_SHOVEN5_LEN                                       RBA_REG_OVC_UL(1)

/* RBA_REG_OVC_OSEL_SHOVEN6 (RW) */
#define RBA_REG_OVC_OSEL_SHOVEN6_POS                                       RBA_REG_OVC_UL(6)
#define RBA_REG_OVC_OSEL_SHOVEN6_LEN                                       RBA_REG_OVC_UL(1)

/* RBA_REG_OVC_OSEL_SHOVEN7 (RW) */
#define RBA_REG_OVC_OSEL_SHOVEN7_POS                                       RBA_REG_OVC_UL(7)
#define RBA_REG_OVC_OSEL_SHOVEN7_LEN                                       RBA_REG_OVC_UL(1)

/* RBA_REG_OVC_OSEL_SHOVEN8 (RW) */
#define RBA_REG_OVC_OSEL_SHOVEN8_POS                                       RBA_REG_OVC_UL(8)
#define RBA_REG_OVC_OSEL_SHOVEN8_LEN                                       RBA_REG_OVC_UL(1)

/* RBA_REG_OVC_OSEL_SHOVEN9 (RW) */
#define RBA_REG_OVC_OSEL_SHOVEN9_POS                                       RBA_REG_OVC_UL(9)
#define RBA_REG_OVC_OSEL_SHOVEN9_LEN                                       RBA_REG_OVC_UL(1)

/* RBA_REG_OVC_OSEL_SHOVEN10 (RW) */
#define RBA_REG_OVC_OSEL_SHOVEN10_POS                                      RBA_REG_OVC_UL(10)
#define RBA_REG_OVC_OSEL_SHOVEN10_LEN                                      RBA_REG_OVC_UL(1)

/* RBA_REG_OVC_OSEL_SHOVEN11 (RW) */
#define RBA_REG_OVC_OSEL_SHOVEN11_POS                                      RBA_REG_OVC_UL(11)
#define RBA_REG_OVC_OSEL_SHOVEN11_LEN                                      RBA_REG_OVC_UL(1)

/* RBA_REG_OVC_OSEL_SHOVEN12 (RW) */
#define RBA_REG_OVC_OSEL_SHOVEN12_POS                                      RBA_REG_OVC_UL(12)
#define RBA_REG_OVC_OSEL_SHOVEN12_LEN                                      RBA_REG_OVC_UL(1)

/* RBA_REG_OVC_OSEL_SHOVEN13 (RW) */
#define RBA_REG_OVC_OSEL_SHOVEN13_POS                                      RBA_REG_OVC_UL(13)
#define RBA_REG_OVC_OSEL_SHOVEN13_LEN                                      RBA_REG_OVC_UL(1)

/* RBA_REG_OVC_OSEL_SHOVEN14 (RW) */
#define RBA_REG_OVC_OSEL_SHOVEN14_POS                                      RBA_REG_OVC_UL(14)
#define RBA_REG_OVC_OSEL_SHOVEN14_LEN                                      RBA_REG_OVC_UL(1)

/* RBA_REG_OVC_OSEL_SHOVEN15 (RW) */
#define RBA_REG_OVC_OSEL_SHOVEN15_POS                                      RBA_REG_OVC_UL(15)
#define RBA_REG_OVC_OSEL_SHOVEN15_LEN                                      RBA_REG_OVC_UL(1)

/* RBA_REG_OVC_OSEL_SHOVEN16 (RW) */
#define RBA_REG_OVC_OSEL_SHOVEN16_POS                                      RBA_REG_OVC_UL(16)
#define RBA_REG_OVC_OSEL_SHOVEN16_LEN                                      RBA_REG_OVC_UL(1)

/* RBA_REG_OVC_OSEL_SHOVEN17 (RW) */
#define RBA_REG_OVC_OSEL_SHOVEN17_POS                                      RBA_REG_OVC_UL(17)
#define RBA_REG_OVC_OSEL_SHOVEN17_LEN                                      RBA_REG_OVC_UL(1)

/* RBA_REG_OVC_OSEL_SHOVEN18 (RW) */
#define RBA_REG_OVC_OSEL_SHOVEN18_POS                                      RBA_REG_OVC_UL(18)
#define RBA_REG_OVC_OSEL_SHOVEN18_LEN                                      RBA_REG_OVC_UL(1)

/* RBA_REG_OVC_OSEL_SHOVEN19 (RW) */
#define RBA_REG_OVC_OSEL_SHOVEN19_POS                                      RBA_REG_OVC_UL(19)
#define RBA_REG_OVC_OSEL_SHOVEN19_LEN                                      RBA_REG_OVC_UL(1)

/* RBA_REG_OVC_OSEL_SHOVEN20 (RW) */
#define RBA_REG_OVC_OSEL_SHOVEN20_POS                                      RBA_REG_OVC_UL(20)
#define RBA_REG_OVC_OSEL_SHOVEN20_LEN                                      RBA_REG_OVC_UL(1)

/* RBA_REG_OVC_OSEL_SHOVEN21 (RW) */
#define RBA_REG_OVC_OSEL_SHOVEN21_POS                                      RBA_REG_OVC_UL(21)
#define RBA_REG_OVC_OSEL_SHOVEN21_LEN                                      RBA_REG_OVC_UL(1)

/* RBA_REG_OVC_OSEL_SHOVEN22 (RW) */
#define RBA_REG_OVC_OSEL_SHOVEN22_POS                                      RBA_REG_OVC_UL(22)
#define RBA_REG_OVC_OSEL_SHOVEN22_LEN                                      RBA_REG_OVC_UL(1)

/* RBA_REG_OVC_OSEL_SHOVEN23 (RW) */
#define RBA_REG_OVC_OSEL_SHOVEN23_POS                                      RBA_REG_OVC_UL(23)
#define RBA_REG_OVC_OSEL_SHOVEN23_LEN                                      RBA_REG_OVC_UL(1)

/* RBA_REG_OVC_OSEL_SHOVEN24 (RW) */
#define RBA_REG_OVC_OSEL_SHOVEN24_POS                                      RBA_REG_OVC_UL(24)
#define RBA_REG_OVC_OSEL_SHOVEN24_LEN                                      RBA_REG_OVC_UL(1)

/* RBA_REG_OVC_OSEL_SHOVEN25 (RW) */
#define RBA_REG_OVC_OSEL_SHOVEN25_POS                                      RBA_REG_OVC_UL(25)
#define RBA_REG_OVC_OSEL_SHOVEN25_LEN                                      RBA_REG_OVC_UL(1)

/* RBA_REG_OVC_OSEL_SHOVEN26 (RW) */
#define RBA_REG_OVC_OSEL_SHOVEN26_POS                                      RBA_REG_OVC_UL(26)
#define RBA_REG_OVC_OSEL_SHOVEN26_LEN                                      RBA_REG_OVC_UL(1)

/* RBA_REG_OVC_OSEL_SHOVEN27 (RW) */
#define RBA_REG_OVC_OSEL_SHOVEN27_POS                                      RBA_REG_OVC_UL(27)
#define RBA_REG_OVC_OSEL_SHOVEN27_LEN                                      RBA_REG_OVC_UL(1)

/* RBA_REG_OVC_OSEL_SHOVEN28 (RW) */
#define RBA_REG_OVC_OSEL_SHOVEN28_POS                                      RBA_REG_OVC_UL(28)
#define RBA_REG_OVC_OSEL_SHOVEN28_LEN                                      RBA_REG_OVC_UL(1)

/* RBA_REG_OVC_OSEL_SHOVEN29 (RW) */
#define RBA_REG_OVC_OSEL_SHOVEN29_POS                                      RBA_REG_OVC_UL(29)
#define RBA_REG_OVC_OSEL_SHOVEN29_LEN                                      RBA_REG_OVC_UL(1)

/* RBA_REG_OVC_OSEL_SHOVEN30 (RW) */
#define RBA_REG_OVC_OSEL_SHOVEN30_POS                                      RBA_REG_OVC_UL(30)
#define RBA_REG_OVC_OSEL_SHOVEN30_LEN                                      RBA_REG_OVC_UL(1)

/* RBA_REG_OVC_OSEL_SHOVEN31 (RW) */
#define RBA_REG_OVC_OSEL_SHOVEN31_POS                                      RBA_REG_OVC_UL(31)
#define RBA_REG_OVC_OSEL_SHOVEN31_LEN                                      RBA_REG_OVC_UL(1)

/* RBA_REG_OVC_RABRx_OBASE (RW) */
#define RBA_REG_OVC_RABRx_OBASE_POS                                        RBA_REG_OVC_UL(5)
#define RBA_REG_OVC_RABRx_OBASE_LEN                                        RBA_REG_OVC_UL(17)

/* RBA_REG_OVC_RABRx_OMEM (RW) */
#define RBA_REG_OVC_RABRx_OMEM_POS                                         RBA_REG_OVC_UL(24)
#define RBA_REG_OVC_RABRx_OMEM_LEN                                         RBA_REG_OVC_UL(3)

/* RBA_REG_OVC_RABRx_OVEN (RWH) */
#define RBA_REG_OVC_RABRx_OVEN_POS                                         RBA_REG_OVC_UL(31)
#define RBA_REG_OVC_RABRx_OVEN_LEN                                         RBA_REG_OVC_UL(1)

/* RBA_REG_OVC_OTARx_TBASE (RW) */
#define RBA_REG_OVC_OTARx_TBASE_POS                                        RBA_REG_OVC_UL(5)
#define RBA_REG_OVC_OTARx_TBASE_LEN                                        RBA_REG_OVC_UL(23)

/* RBA_REG_OVC_OMASKx_OMASK (RW) */
#define RBA_REG_OVC_OMASKx_OMASK_POS                                       RBA_REG_OVC_UL(5)
#define RBA_REG_OVC_OMASKx_OMASK_LEN                                       RBA_REG_OVC_UL(12)

/* RBA_REG_OVC_OMASKx_ONE (R) */
#define RBA_REG_OVC_OMASKx_ONE_POS                                         RBA_REG_OVC_UL(17)
#define RBA_REG_OVC_OMASKx_ONE_LEN                                         RBA_REG_OVC_UL(11)

/* RBA_REG_OVC0_OSEL_SHOVEN0 (RW) */
#define RBA_REG_OVC0_OSEL_SHOVEN0_POS                                      RBA_REG_OVC_UL(0)
#define RBA_REG_OVC0_OSEL_SHOVEN0_LEN                                      RBA_REG_OVC_UL(1)

/* RBA_REG_OVC0_OSEL_SHOVEN1 (RW) */
#define RBA_REG_OVC0_OSEL_SHOVEN1_POS                                      RBA_REG_OVC_UL(1)
#define RBA_REG_OVC0_OSEL_SHOVEN1_LEN                                      RBA_REG_OVC_UL(1)

/* RBA_REG_OVC0_OSEL_SHOVEN2 (RW) */
#define RBA_REG_OVC0_OSEL_SHOVEN2_POS                                      RBA_REG_OVC_UL(2)
#define RBA_REG_OVC0_OSEL_SHOVEN2_LEN                                      RBA_REG_OVC_UL(1)

/* RBA_REG_OVC0_OSEL_SHOVEN3 (RW) */
#define RBA_REG_OVC0_OSEL_SHOVEN3_POS                                      RBA_REG_OVC_UL(3)
#define RBA_REG_OVC0_OSEL_SHOVEN3_LEN                                      RBA_REG_OVC_UL(1)

/* RBA_REG_OVC0_OSEL_SHOVEN4 (RW) */
#define RBA_REG_OVC0_OSEL_SHOVEN4_POS                                      RBA_REG_OVC_UL(4)
#define RBA_REG_OVC0_OSEL_SHOVEN4_LEN                                      RBA_REG_OVC_UL(1)

/* RBA_REG_OVC0_OSEL_SHOVEN5 (RW) */
#define RBA_REG_OVC0_OSEL_SHOVEN5_POS                                      RBA_REG_OVC_UL(5)
#define RBA_REG_OVC0_OSEL_SHOVEN5_LEN                                      RBA_REG_OVC_UL(1)

/* RBA_REG_OVC0_OSEL_SHOVEN6 (RW) */
#define RBA_REG_OVC0_OSEL_SHOVEN6_POS                                      RBA_REG_OVC_UL(6)
#define RBA_REG_OVC0_OSEL_SHOVEN6_LEN                                      RBA_REG_OVC_UL(1)

/* RBA_REG_OVC0_OSEL_SHOVEN7 (RW) */
#define RBA_REG_OVC0_OSEL_SHOVEN7_POS                                      RBA_REG_OVC_UL(7)
#define RBA_REG_OVC0_OSEL_SHOVEN7_LEN                                      RBA_REG_OVC_UL(1)

/* RBA_REG_OVC0_OSEL_SHOVEN8 (RW) */
#define RBA_REG_OVC0_OSEL_SHOVEN8_POS                                      RBA_REG_OVC_UL(8)
#define RBA_REG_OVC0_OSEL_SHOVEN8_LEN                                      RBA_REG_OVC_UL(1)

/* RBA_REG_OVC0_OSEL_SHOVEN9 (RW) */
#define RBA_REG_OVC0_OSEL_SHOVEN9_POS                                      RBA_REG_OVC_UL(9)
#define RBA_REG_OVC0_OSEL_SHOVEN9_LEN                                      RBA_REG_OVC_UL(1)

/* RBA_REG_OVC0_OSEL_SHOVEN10 (RW) */
#define RBA_REG_OVC0_OSEL_SHOVEN10_POS                                     RBA_REG_OVC_UL(10)
#define RBA_REG_OVC0_OSEL_SHOVEN10_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC0_OSEL_SHOVEN11 (RW) */
#define RBA_REG_OVC0_OSEL_SHOVEN11_POS                                     RBA_REG_OVC_UL(11)
#define RBA_REG_OVC0_OSEL_SHOVEN11_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC0_OSEL_SHOVEN12 (RW) */
#define RBA_REG_OVC0_OSEL_SHOVEN12_POS                                     RBA_REG_OVC_UL(12)
#define RBA_REG_OVC0_OSEL_SHOVEN12_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC0_OSEL_SHOVEN13 (RW) */
#define RBA_REG_OVC0_OSEL_SHOVEN13_POS                                     RBA_REG_OVC_UL(13)
#define RBA_REG_OVC0_OSEL_SHOVEN13_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC0_OSEL_SHOVEN14 (RW) */
#define RBA_REG_OVC0_OSEL_SHOVEN14_POS                                     RBA_REG_OVC_UL(14)
#define RBA_REG_OVC0_OSEL_SHOVEN14_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC0_OSEL_SHOVEN15 (RW) */
#define RBA_REG_OVC0_OSEL_SHOVEN15_POS                                     RBA_REG_OVC_UL(15)
#define RBA_REG_OVC0_OSEL_SHOVEN15_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC0_OSEL_SHOVEN16 (RW) */
#define RBA_REG_OVC0_OSEL_SHOVEN16_POS                                     RBA_REG_OVC_UL(16)
#define RBA_REG_OVC0_OSEL_SHOVEN16_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC0_OSEL_SHOVEN17 (RW) */
#define RBA_REG_OVC0_OSEL_SHOVEN17_POS                                     RBA_REG_OVC_UL(17)
#define RBA_REG_OVC0_OSEL_SHOVEN17_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC0_OSEL_SHOVEN18 (RW) */
#define RBA_REG_OVC0_OSEL_SHOVEN18_POS                                     RBA_REG_OVC_UL(18)
#define RBA_REG_OVC0_OSEL_SHOVEN18_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC0_OSEL_SHOVEN19 (RW) */
#define RBA_REG_OVC0_OSEL_SHOVEN19_POS                                     RBA_REG_OVC_UL(19)
#define RBA_REG_OVC0_OSEL_SHOVEN19_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC0_OSEL_SHOVEN20 (RW) */
#define RBA_REG_OVC0_OSEL_SHOVEN20_POS                                     RBA_REG_OVC_UL(20)
#define RBA_REG_OVC0_OSEL_SHOVEN20_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC0_OSEL_SHOVEN21 (RW) */
#define RBA_REG_OVC0_OSEL_SHOVEN21_POS                                     RBA_REG_OVC_UL(21)
#define RBA_REG_OVC0_OSEL_SHOVEN21_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC0_OSEL_SHOVEN22 (RW) */
#define RBA_REG_OVC0_OSEL_SHOVEN22_POS                                     RBA_REG_OVC_UL(22)
#define RBA_REG_OVC0_OSEL_SHOVEN22_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC0_OSEL_SHOVEN23 (RW) */
#define RBA_REG_OVC0_OSEL_SHOVEN23_POS                                     RBA_REG_OVC_UL(23)
#define RBA_REG_OVC0_OSEL_SHOVEN23_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC0_OSEL_SHOVEN24 (RW) */
#define RBA_REG_OVC0_OSEL_SHOVEN24_POS                                     RBA_REG_OVC_UL(24)
#define RBA_REG_OVC0_OSEL_SHOVEN24_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC0_OSEL_SHOVEN25 (RW) */
#define RBA_REG_OVC0_OSEL_SHOVEN25_POS                                     RBA_REG_OVC_UL(25)
#define RBA_REG_OVC0_OSEL_SHOVEN25_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC0_OSEL_SHOVEN26 (RW) */
#define RBA_REG_OVC0_OSEL_SHOVEN26_POS                                     RBA_REG_OVC_UL(26)
#define RBA_REG_OVC0_OSEL_SHOVEN26_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC0_OSEL_SHOVEN27 (RW) */
#define RBA_REG_OVC0_OSEL_SHOVEN27_POS                                     RBA_REG_OVC_UL(27)
#define RBA_REG_OVC0_OSEL_SHOVEN27_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC0_OSEL_SHOVEN28 (RW) */
#define RBA_REG_OVC0_OSEL_SHOVEN28_POS                                     RBA_REG_OVC_UL(28)
#define RBA_REG_OVC0_OSEL_SHOVEN28_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC0_OSEL_SHOVEN29 (RW) */
#define RBA_REG_OVC0_OSEL_SHOVEN29_POS                                     RBA_REG_OVC_UL(29)
#define RBA_REG_OVC0_OSEL_SHOVEN29_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC0_OSEL_SHOVEN30 (RW) */
#define RBA_REG_OVC0_OSEL_SHOVEN30_POS                                     RBA_REG_OVC_UL(30)
#define RBA_REG_OVC0_OSEL_SHOVEN30_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC0_OSEL_SHOVEN31 (RW) */
#define RBA_REG_OVC0_OSEL_SHOVEN31_POS                                     RBA_REG_OVC_UL(31)
#define RBA_REG_OVC0_OSEL_SHOVEN31_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC0_RABRx_OBASE (RW) */
#define RBA_REG_OVC0_RABRx_OBASE_POS                                       RBA_REG_OVC_UL(5)
#define RBA_REG_OVC0_RABRx_OBASE_LEN                                       RBA_REG_OVC_UL(17)

/* RBA_REG_OVC0_RABRx_OMEM (RW) */
#define RBA_REG_OVC0_RABRx_OMEM_POS                                        RBA_REG_OVC_UL(24)
#define RBA_REG_OVC0_RABRx_OMEM_LEN                                        RBA_REG_OVC_UL(3)

/* RBA_REG_OVC0_RABRx_OVEN (RWH) */
#define RBA_REG_OVC0_RABRx_OVEN_POS                                        RBA_REG_OVC_UL(31)
#define RBA_REG_OVC0_RABRx_OVEN_LEN                                        RBA_REG_OVC_UL(1)

/* RBA_REG_OVC0_OTARx_TBASE (RW) */
#define RBA_REG_OVC0_OTARx_TBASE_POS                                       RBA_REG_OVC_UL(5)
#define RBA_REG_OVC0_OTARx_TBASE_LEN                                       RBA_REG_OVC_UL(23)

/* RBA_REG_OVC0_OMASKx_OMASK (RW) */
#define RBA_REG_OVC0_OMASKx_OMASK_POS                                      RBA_REG_OVC_UL(5)
#define RBA_REG_OVC0_OMASKx_OMASK_LEN                                      RBA_REG_OVC_UL(12)

/* RBA_REG_OVC0_OMASKx_ONE (R) */
#define RBA_REG_OVC0_OMASKx_ONE_POS                                        RBA_REG_OVC_UL(17)
#define RBA_REG_OVC0_OMASKx_ONE_LEN                                        RBA_REG_OVC_UL(11)

/* RBA_REG_OVC1_OSEL_SHOVEN0 (RW) */
#define RBA_REG_OVC1_OSEL_SHOVEN0_POS                                      RBA_REG_OVC_UL(0)
#define RBA_REG_OVC1_OSEL_SHOVEN0_LEN                                      RBA_REG_OVC_UL(1)

/* RBA_REG_OVC1_OSEL_SHOVEN1 (RW) */
#define RBA_REG_OVC1_OSEL_SHOVEN1_POS                                      RBA_REG_OVC_UL(1)
#define RBA_REG_OVC1_OSEL_SHOVEN1_LEN                                      RBA_REG_OVC_UL(1)

/* RBA_REG_OVC1_OSEL_SHOVEN2 (RW) */
#define RBA_REG_OVC1_OSEL_SHOVEN2_POS                                      RBA_REG_OVC_UL(2)
#define RBA_REG_OVC1_OSEL_SHOVEN2_LEN                                      RBA_REG_OVC_UL(1)

/* RBA_REG_OVC1_OSEL_SHOVEN3 (RW) */
#define RBA_REG_OVC1_OSEL_SHOVEN3_POS                                      RBA_REG_OVC_UL(3)
#define RBA_REG_OVC1_OSEL_SHOVEN3_LEN                                      RBA_REG_OVC_UL(1)

/* RBA_REG_OVC1_OSEL_SHOVEN4 (RW) */
#define RBA_REG_OVC1_OSEL_SHOVEN4_POS                                      RBA_REG_OVC_UL(4)
#define RBA_REG_OVC1_OSEL_SHOVEN4_LEN                                      RBA_REG_OVC_UL(1)

/* RBA_REG_OVC1_OSEL_SHOVEN5 (RW) */
#define RBA_REG_OVC1_OSEL_SHOVEN5_POS                                      RBA_REG_OVC_UL(5)
#define RBA_REG_OVC1_OSEL_SHOVEN5_LEN                                      RBA_REG_OVC_UL(1)

/* RBA_REG_OVC1_OSEL_SHOVEN6 (RW) */
#define RBA_REG_OVC1_OSEL_SHOVEN6_POS                                      RBA_REG_OVC_UL(6)
#define RBA_REG_OVC1_OSEL_SHOVEN6_LEN                                      RBA_REG_OVC_UL(1)

/* RBA_REG_OVC1_OSEL_SHOVEN7 (RW) */
#define RBA_REG_OVC1_OSEL_SHOVEN7_POS                                      RBA_REG_OVC_UL(7)
#define RBA_REG_OVC1_OSEL_SHOVEN7_LEN                                      RBA_REG_OVC_UL(1)

/* RBA_REG_OVC1_OSEL_SHOVEN8 (RW) */
#define RBA_REG_OVC1_OSEL_SHOVEN8_POS                                      RBA_REG_OVC_UL(8)
#define RBA_REG_OVC1_OSEL_SHOVEN8_LEN                                      RBA_REG_OVC_UL(1)

/* RBA_REG_OVC1_OSEL_SHOVEN9 (RW) */
#define RBA_REG_OVC1_OSEL_SHOVEN9_POS                                      RBA_REG_OVC_UL(9)
#define RBA_REG_OVC1_OSEL_SHOVEN9_LEN                                      RBA_REG_OVC_UL(1)

/* RBA_REG_OVC1_OSEL_SHOVEN10 (RW) */
#define RBA_REG_OVC1_OSEL_SHOVEN10_POS                                     RBA_REG_OVC_UL(10)
#define RBA_REG_OVC1_OSEL_SHOVEN10_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC1_OSEL_SHOVEN11 (RW) */
#define RBA_REG_OVC1_OSEL_SHOVEN11_POS                                     RBA_REG_OVC_UL(11)
#define RBA_REG_OVC1_OSEL_SHOVEN11_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC1_OSEL_SHOVEN12 (RW) */
#define RBA_REG_OVC1_OSEL_SHOVEN12_POS                                     RBA_REG_OVC_UL(12)
#define RBA_REG_OVC1_OSEL_SHOVEN12_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC1_OSEL_SHOVEN13 (RW) */
#define RBA_REG_OVC1_OSEL_SHOVEN13_POS                                     RBA_REG_OVC_UL(13)
#define RBA_REG_OVC1_OSEL_SHOVEN13_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC1_OSEL_SHOVEN14 (RW) */
#define RBA_REG_OVC1_OSEL_SHOVEN14_POS                                     RBA_REG_OVC_UL(14)
#define RBA_REG_OVC1_OSEL_SHOVEN14_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC1_OSEL_SHOVEN15 (RW) */
#define RBA_REG_OVC1_OSEL_SHOVEN15_POS                                     RBA_REG_OVC_UL(15)
#define RBA_REG_OVC1_OSEL_SHOVEN15_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC1_OSEL_SHOVEN16 (RW) */
#define RBA_REG_OVC1_OSEL_SHOVEN16_POS                                     RBA_REG_OVC_UL(16)
#define RBA_REG_OVC1_OSEL_SHOVEN16_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC1_OSEL_SHOVEN17 (RW) */
#define RBA_REG_OVC1_OSEL_SHOVEN17_POS                                     RBA_REG_OVC_UL(17)
#define RBA_REG_OVC1_OSEL_SHOVEN17_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC1_OSEL_SHOVEN18 (RW) */
#define RBA_REG_OVC1_OSEL_SHOVEN18_POS                                     RBA_REG_OVC_UL(18)
#define RBA_REG_OVC1_OSEL_SHOVEN18_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC1_OSEL_SHOVEN19 (RW) */
#define RBA_REG_OVC1_OSEL_SHOVEN19_POS                                     RBA_REG_OVC_UL(19)
#define RBA_REG_OVC1_OSEL_SHOVEN19_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC1_OSEL_SHOVEN20 (RW) */
#define RBA_REG_OVC1_OSEL_SHOVEN20_POS                                     RBA_REG_OVC_UL(20)
#define RBA_REG_OVC1_OSEL_SHOVEN20_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC1_OSEL_SHOVEN21 (RW) */
#define RBA_REG_OVC1_OSEL_SHOVEN21_POS                                     RBA_REG_OVC_UL(21)
#define RBA_REG_OVC1_OSEL_SHOVEN21_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC1_OSEL_SHOVEN22 (RW) */
#define RBA_REG_OVC1_OSEL_SHOVEN22_POS                                     RBA_REG_OVC_UL(22)
#define RBA_REG_OVC1_OSEL_SHOVEN22_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC1_OSEL_SHOVEN23 (RW) */
#define RBA_REG_OVC1_OSEL_SHOVEN23_POS                                     RBA_REG_OVC_UL(23)
#define RBA_REG_OVC1_OSEL_SHOVEN23_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC1_OSEL_SHOVEN24 (RW) */
#define RBA_REG_OVC1_OSEL_SHOVEN24_POS                                     RBA_REG_OVC_UL(24)
#define RBA_REG_OVC1_OSEL_SHOVEN24_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC1_OSEL_SHOVEN25 (RW) */
#define RBA_REG_OVC1_OSEL_SHOVEN25_POS                                     RBA_REG_OVC_UL(25)
#define RBA_REG_OVC1_OSEL_SHOVEN25_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC1_OSEL_SHOVEN26 (RW) */
#define RBA_REG_OVC1_OSEL_SHOVEN26_POS                                     RBA_REG_OVC_UL(26)
#define RBA_REG_OVC1_OSEL_SHOVEN26_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC1_OSEL_SHOVEN27 (RW) */
#define RBA_REG_OVC1_OSEL_SHOVEN27_POS                                     RBA_REG_OVC_UL(27)
#define RBA_REG_OVC1_OSEL_SHOVEN27_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC1_OSEL_SHOVEN28 (RW) */
#define RBA_REG_OVC1_OSEL_SHOVEN28_POS                                     RBA_REG_OVC_UL(28)
#define RBA_REG_OVC1_OSEL_SHOVEN28_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC1_OSEL_SHOVEN29 (RW) */
#define RBA_REG_OVC1_OSEL_SHOVEN29_POS                                     RBA_REG_OVC_UL(29)
#define RBA_REG_OVC1_OSEL_SHOVEN29_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC1_OSEL_SHOVEN30 (RW) */
#define RBA_REG_OVC1_OSEL_SHOVEN30_POS                                     RBA_REG_OVC_UL(30)
#define RBA_REG_OVC1_OSEL_SHOVEN30_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC1_OSEL_SHOVEN31 (RW) */
#define RBA_REG_OVC1_OSEL_SHOVEN31_POS                                     RBA_REG_OVC_UL(31)
#define RBA_REG_OVC1_OSEL_SHOVEN31_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC1_RABRx_OBASE (RW) */
#define RBA_REG_OVC1_RABRx_OBASE_POS                                       RBA_REG_OVC_UL(5)
#define RBA_REG_OVC1_RABRx_OBASE_LEN                                       RBA_REG_OVC_UL(17)

/* RBA_REG_OVC1_RABRx_OMEM (RW) */
#define RBA_REG_OVC1_RABRx_OMEM_POS                                        RBA_REG_OVC_UL(24)
#define RBA_REG_OVC1_RABRx_OMEM_LEN                                        RBA_REG_OVC_UL(3)

/* RBA_REG_OVC1_RABRx_OVEN (RWH) */
#define RBA_REG_OVC1_RABRx_OVEN_POS                                        RBA_REG_OVC_UL(31)
#define RBA_REG_OVC1_RABRx_OVEN_LEN                                        RBA_REG_OVC_UL(1)

/* RBA_REG_OVC1_OTARx_TBASE (RW) */
#define RBA_REG_OVC1_OTARx_TBASE_POS                                       RBA_REG_OVC_UL(5)
#define RBA_REG_OVC1_OTARx_TBASE_LEN                                       RBA_REG_OVC_UL(23)

/* RBA_REG_OVC1_OMASKx_OMASK (RW) */
#define RBA_REG_OVC1_OMASKx_OMASK_POS                                      RBA_REG_OVC_UL(5)
#define RBA_REG_OVC1_OMASKx_OMASK_LEN                                      RBA_REG_OVC_UL(12)

/* RBA_REG_OVC1_OMASKx_ONE (R) */
#define RBA_REG_OVC1_OMASKx_ONE_POS                                        RBA_REG_OVC_UL(17)
#define RBA_REG_OVC1_OMASKx_ONE_LEN                                        RBA_REG_OVC_UL(11)

/* RBA_REG_OVC2_OSEL_SHOVEN0 (RW) */
#define RBA_REG_OVC2_OSEL_SHOVEN0_POS                                      RBA_REG_OVC_UL(0)
#define RBA_REG_OVC2_OSEL_SHOVEN0_LEN                                      RBA_REG_OVC_UL(1)

/* RBA_REG_OVC2_OSEL_SHOVEN1 (RW) */
#define RBA_REG_OVC2_OSEL_SHOVEN1_POS                                      RBA_REG_OVC_UL(1)
#define RBA_REG_OVC2_OSEL_SHOVEN1_LEN                                      RBA_REG_OVC_UL(1)

/* RBA_REG_OVC2_OSEL_SHOVEN2 (RW) */
#define RBA_REG_OVC2_OSEL_SHOVEN2_POS                                      RBA_REG_OVC_UL(2)
#define RBA_REG_OVC2_OSEL_SHOVEN2_LEN                                      RBA_REG_OVC_UL(1)

/* RBA_REG_OVC2_OSEL_SHOVEN3 (RW) */
#define RBA_REG_OVC2_OSEL_SHOVEN3_POS                                      RBA_REG_OVC_UL(3)
#define RBA_REG_OVC2_OSEL_SHOVEN3_LEN                                      RBA_REG_OVC_UL(1)

/* RBA_REG_OVC2_OSEL_SHOVEN4 (RW) */
#define RBA_REG_OVC2_OSEL_SHOVEN4_POS                                      RBA_REG_OVC_UL(4)
#define RBA_REG_OVC2_OSEL_SHOVEN4_LEN                                      RBA_REG_OVC_UL(1)

/* RBA_REG_OVC2_OSEL_SHOVEN5 (RW) */
#define RBA_REG_OVC2_OSEL_SHOVEN5_POS                                      RBA_REG_OVC_UL(5)
#define RBA_REG_OVC2_OSEL_SHOVEN5_LEN                                      RBA_REG_OVC_UL(1)

/* RBA_REG_OVC2_OSEL_SHOVEN6 (RW) */
#define RBA_REG_OVC2_OSEL_SHOVEN6_POS                                      RBA_REG_OVC_UL(6)
#define RBA_REG_OVC2_OSEL_SHOVEN6_LEN                                      RBA_REG_OVC_UL(1)

/* RBA_REG_OVC2_OSEL_SHOVEN7 (RW) */
#define RBA_REG_OVC2_OSEL_SHOVEN7_POS                                      RBA_REG_OVC_UL(7)
#define RBA_REG_OVC2_OSEL_SHOVEN7_LEN                                      RBA_REG_OVC_UL(1)

/* RBA_REG_OVC2_OSEL_SHOVEN8 (RW) */
#define RBA_REG_OVC2_OSEL_SHOVEN8_POS                                      RBA_REG_OVC_UL(8)
#define RBA_REG_OVC2_OSEL_SHOVEN8_LEN                                      RBA_REG_OVC_UL(1)

/* RBA_REG_OVC2_OSEL_SHOVEN9 (RW) */
#define RBA_REG_OVC2_OSEL_SHOVEN9_POS                                      RBA_REG_OVC_UL(9)
#define RBA_REG_OVC2_OSEL_SHOVEN9_LEN                                      RBA_REG_OVC_UL(1)

/* RBA_REG_OVC2_OSEL_SHOVEN10 (RW) */
#define RBA_REG_OVC2_OSEL_SHOVEN10_POS                                     RBA_REG_OVC_UL(10)
#define RBA_REG_OVC2_OSEL_SHOVEN10_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC2_OSEL_SHOVEN11 (RW) */
#define RBA_REG_OVC2_OSEL_SHOVEN11_POS                                     RBA_REG_OVC_UL(11)
#define RBA_REG_OVC2_OSEL_SHOVEN11_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC2_OSEL_SHOVEN12 (RW) */
#define RBA_REG_OVC2_OSEL_SHOVEN12_POS                                     RBA_REG_OVC_UL(12)
#define RBA_REG_OVC2_OSEL_SHOVEN12_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC2_OSEL_SHOVEN13 (RW) */
#define RBA_REG_OVC2_OSEL_SHOVEN13_POS                                     RBA_REG_OVC_UL(13)
#define RBA_REG_OVC2_OSEL_SHOVEN13_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC2_OSEL_SHOVEN14 (RW) */
#define RBA_REG_OVC2_OSEL_SHOVEN14_POS                                     RBA_REG_OVC_UL(14)
#define RBA_REG_OVC2_OSEL_SHOVEN14_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC2_OSEL_SHOVEN15 (RW) */
#define RBA_REG_OVC2_OSEL_SHOVEN15_POS                                     RBA_REG_OVC_UL(15)
#define RBA_REG_OVC2_OSEL_SHOVEN15_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC2_OSEL_SHOVEN16 (RW) */
#define RBA_REG_OVC2_OSEL_SHOVEN16_POS                                     RBA_REG_OVC_UL(16)
#define RBA_REG_OVC2_OSEL_SHOVEN16_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC2_OSEL_SHOVEN17 (RW) */
#define RBA_REG_OVC2_OSEL_SHOVEN17_POS                                     RBA_REG_OVC_UL(17)
#define RBA_REG_OVC2_OSEL_SHOVEN17_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC2_OSEL_SHOVEN18 (RW) */
#define RBA_REG_OVC2_OSEL_SHOVEN18_POS                                     RBA_REG_OVC_UL(18)
#define RBA_REG_OVC2_OSEL_SHOVEN18_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC2_OSEL_SHOVEN19 (RW) */
#define RBA_REG_OVC2_OSEL_SHOVEN19_POS                                     RBA_REG_OVC_UL(19)
#define RBA_REG_OVC2_OSEL_SHOVEN19_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC2_OSEL_SHOVEN20 (RW) */
#define RBA_REG_OVC2_OSEL_SHOVEN20_POS                                     RBA_REG_OVC_UL(20)
#define RBA_REG_OVC2_OSEL_SHOVEN20_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC2_OSEL_SHOVEN21 (RW) */
#define RBA_REG_OVC2_OSEL_SHOVEN21_POS                                     RBA_REG_OVC_UL(21)
#define RBA_REG_OVC2_OSEL_SHOVEN21_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC2_OSEL_SHOVEN22 (RW) */
#define RBA_REG_OVC2_OSEL_SHOVEN22_POS                                     RBA_REG_OVC_UL(22)
#define RBA_REG_OVC2_OSEL_SHOVEN22_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC2_OSEL_SHOVEN23 (RW) */
#define RBA_REG_OVC2_OSEL_SHOVEN23_POS                                     RBA_REG_OVC_UL(23)
#define RBA_REG_OVC2_OSEL_SHOVEN23_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC2_OSEL_SHOVEN24 (RW) */
#define RBA_REG_OVC2_OSEL_SHOVEN24_POS                                     RBA_REG_OVC_UL(24)
#define RBA_REG_OVC2_OSEL_SHOVEN24_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC2_OSEL_SHOVEN25 (RW) */
#define RBA_REG_OVC2_OSEL_SHOVEN25_POS                                     RBA_REG_OVC_UL(25)
#define RBA_REG_OVC2_OSEL_SHOVEN25_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC2_OSEL_SHOVEN26 (RW) */
#define RBA_REG_OVC2_OSEL_SHOVEN26_POS                                     RBA_REG_OVC_UL(26)
#define RBA_REG_OVC2_OSEL_SHOVEN26_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC2_OSEL_SHOVEN27 (RW) */
#define RBA_REG_OVC2_OSEL_SHOVEN27_POS                                     RBA_REG_OVC_UL(27)
#define RBA_REG_OVC2_OSEL_SHOVEN27_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC2_OSEL_SHOVEN28 (RW) */
#define RBA_REG_OVC2_OSEL_SHOVEN28_POS                                     RBA_REG_OVC_UL(28)
#define RBA_REG_OVC2_OSEL_SHOVEN28_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC2_OSEL_SHOVEN29 (RW) */
#define RBA_REG_OVC2_OSEL_SHOVEN29_POS                                     RBA_REG_OVC_UL(29)
#define RBA_REG_OVC2_OSEL_SHOVEN29_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC2_OSEL_SHOVEN30 (RW) */
#define RBA_REG_OVC2_OSEL_SHOVEN30_POS                                     RBA_REG_OVC_UL(30)
#define RBA_REG_OVC2_OSEL_SHOVEN30_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC2_OSEL_SHOVEN31 (RW) */
#define RBA_REG_OVC2_OSEL_SHOVEN31_POS                                     RBA_REG_OVC_UL(31)
#define RBA_REG_OVC2_OSEL_SHOVEN31_LEN                                     RBA_REG_OVC_UL(1)

/* RBA_REG_OVC2_RABRx_OBASE (RW) */
#define RBA_REG_OVC2_RABRx_OBASE_POS                                       RBA_REG_OVC_UL(5)
#define RBA_REG_OVC2_RABRx_OBASE_LEN                                       RBA_REG_OVC_UL(17)

/* RBA_REG_OVC2_RABRx_OMEM (RW) */
#define RBA_REG_OVC2_RABRx_OMEM_POS                                        RBA_REG_OVC_UL(24)
#define RBA_REG_OVC2_RABRx_OMEM_LEN                                        RBA_REG_OVC_UL(3)

/* RBA_REG_OVC2_RABRx_OVEN (RWH) */
#define RBA_REG_OVC2_RABRx_OVEN_POS                                        RBA_REG_OVC_UL(31)
#define RBA_REG_OVC2_RABRx_OVEN_LEN                                        RBA_REG_OVC_UL(1)

/* RBA_REG_OVC2_OTARx_TBASE (RW) */
#define RBA_REG_OVC2_OTARx_TBASE_POS                                       RBA_REG_OVC_UL(5)
#define RBA_REG_OVC2_OTARx_TBASE_LEN                                       RBA_REG_OVC_UL(23)

/* RBA_REG_OVC2_OMASKx_OMASK (RW) */
#define RBA_REG_OVC2_OMASKx_OMASK_POS                                      RBA_REG_OVC_UL(5)
#define RBA_REG_OVC2_OMASKx_OMASK_LEN                                      RBA_REG_OVC_UL(12)

/* RBA_REG_OVC2_OMASKx_ONE (R) */
#define RBA_REG_OVC2_OMASKx_ONE_POS                                        RBA_REG_OVC_UL(17)
#define RBA_REG_OVC2_OMASKx_ONE_LEN                                        RBA_REG_OVC_UL(11)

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
