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

#ifndef RBA_LMU_IFX_DEV3_H
#define RBA_LMU_IFX_DEV3_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_LMU_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module LMU on TC27xA
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 CLC;                                             // [0xF8700800] : LMU Clock Control Register
    volatile uint32 RESERVED0[1];                                    // [0xF8700804...0xF8700807] : reserved space
    volatile uint32 MODID;                                           // [0xF8700808] : LMU Module ID Register
    volatile uint32 RESERVED1[1];                                    // [0xF870080C...0xF870080F] : reserved space
    volatile uint32 ACCEN0;                                          // [0xF8700810] : LMU Access Enable Register 0
    volatile uint32 ACCEN1;                                          // [0xF8700814] : LMU Access Enable Register 1
    volatile uint32 RESERVED2[2];                                    // [0xF8700818...0xF870081F] : reserved space
    volatile uint32 MEMCON;                                          // [0xF8700820] : LMU Memory Control Register
    volatile uint32 RESERVED3[3];                                    // [0xF8700824...0xF870082F] : reserved space
    volatile uint32 BUFCON[3];                                       // [0xF8700830...0xF8700838] : LMU Buffer Control Register
} rba_Reg_LMU_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_LMU_tst LMU              RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_LMU_CLC_DISR (rw) */
#define RBA_REG_LMU_CLC_DISR_POS                                           RBA_REG_LMU_UL(0)
#define RBA_REG_LMU_CLC_DISR_LEN                                           RBA_REG_LMU_UL(1)

/* RBA_REG_LMU_CLC_DISS (rh) */
#define RBA_REG_LMU_CLC_DISS_POS                                           RBA_REG_LMU_UL(1)
#define RBA_REG_LMU_CLC_DISS_LEN                                           RBA_REG_LMU_UL(1)

/* RBA_REG_LMU_MODID_ID_VALUE (r) */
#define RBA_REG_LMU_MODID_ID_VALUE_POS                                     RBA_REG_LMU_UL(0)
#define RBA_REG_LMU_MODID_ID_VALUE_LEN                                     RBA_REG_LMU_UL(32)

/* RBA_REG_LMU_ACCEN0_EN0 (rw) */
#define RBA_REG_LMU_ACCEN0_EN0_POS                                         RBA_REG_LMU_UL(0)
#define RBA_REG_LMU_ACCEN0_EN0_LEN                                         RBA_REG_LMU_UL(1)

/* RBA_REG_LMU_ACCEN0_EN1 (rw) */
#define RBA_REG_LMU_ACCEN0_EN1_POS                                         RBA_REG_LMU_UL(1)
#define RBA_REG_LMU_ACCEN0_EN1_LEN                                         RBA_REG_LMU_UL(1)

/* RBA_REG_LMU_ACCEN0_EN2 (rw) */
#define RBA_REG_LMU_ACCEN0_EN2_POS                                         RBA_REG_LMU_UL(2)
#define RBA_REG_LMU_ACCEN0_EN2_LEN                                         RBA_REG_LMU_UL(1)

/* RBA_REG_LMU_ACCEN0_EN3 (rw) */
#define RBA_REG_LMU_ACCEN0_EN3_POS                                         RBA_REG_LMU_UL(3)
#define RBA_REG_LMU_ACCEN0_EN3_LEN                                         RBA_REG_LMU_UL(1)

/* RBA_REG_LMU_ACCEN0_EN4 (rw) */
#define RBA_REG_LMU_ACCEN0_EN4_POS                                         RBA_REG_LMU_UL(4)
#define RBA_REG_LMU_ACCEN0_EN4_LEN                                         RBA_REG_LMU_UL(1)

/* RBA_REG_LMU_ACCEN0_EN5 (rw) */
#define RBA_REG_LMU_ACCEN0_EN5_POS                                         RBA_REG_LMU_UL(5)
#define RBA_REG_LMU_ACCEN0_EN5_LEN                                         RBA_REG_LMU_UL(1)

/* RBA_REG_LMU_ACCEN0_EN6 (rw) */
#define RBA_REG_LMU_ACCEN0_EN6_POS                                         RBA_REG_LMU_UL(6)
#define RBA_REG_LMU_ACCEN0_EN6_LEN                                         RBA_REG_LMU_UL(1)

/* RBA_REG_LMU_ACCEN0_EN7 (rw) */
#define RBA_REG_LMU_ACCEN0_EN7_POS                                         RBA_REG_LMU_UL(7)
#define RBA_REG_LMU_ACCEN0_EN7_LEN                                         RBA_REG_LMU_UL(1)

/* RBA_REG_LMU_ACCEN0_EN8 (rw) */
#define RBA_REG_LMU_ACCEN0_EN8_POS                                         RBA_REG_LMU_UL(8)
#define RBA_REG_LMU_ACCEN0_EN8_LEN                                         RBA_REG_LMU_UL(1)

/* RBA_REG_LMU_ACCEN0_EN9 (rw) */
#define RBA_REG_LMU_ACCEN0_EN9_POS                                         RBA_REG_LMU_UL(9)
#define RBA_REG_LMU_ACCEN0_EN9_LEN                                         RBA_REG_LMU_UL(1)

/* RBA_REG_LMU_ACCEN0_EN10 (rw) */
#define RBA_REG_LMU_ACCEN0_EN10_POS                                        RBA_REG_LMU_UL(10)
#define RBA_REG_LMU_ACCEN0_EN10_LEN                                        RBA_REG_LMU_UL(1)

/* RBA_REG_LMU_ACCEN0_EN11 (rw) */
#define RBA_REG_LMU_ACCEN0_EN11_POS                                        RBA_REG_LMU_UL(11)
#define RBA_REG_LMU_ACCEN0_EN11_LEN                                        RBA_REG_LMU_UL(1)

/* RBA_REG_LMU_ACCEN0_EN12 (rw) */
#define RBA_REG_LMU_ACCEN0_EN12_POS                                        RBA_REG_LMU_UL(12)
#define RBA_REG_LMU_ACCEN0_EN12_LEN                                        RBA_REG_LMU_UL(1)

/* RBA_REG_LMU_ACCEN0_EN13 (rw) */
#define RBA_REG_LMU_ACCEN0_EN13_POS                                        RBA_REG_LMU_UL(13)
#define RBA_REG_LMU_ACCEN0_EN13_LEN                                        RBA_REG_LMU_UL(1)

/* RBA_REG_LMU_ACCEN0_EN14 (rw) */
#define RBA_REG_LMU_ACCEN0_EN14_POS                                        RBA_REG_LMU_UL(14)
#define RBA_REG_LMU_ACCEN0_EN14_LEN                                        RBA_REG_LMU_UL(1)

/* RBA_REG_LMU_ACCEN0_EN15 (rw) */
#define RBA_REG_LMU_ACCEN0_EN15_POS                                        RBA_REG_LMU_UL(15)
#define RBA_REG_LMU_ACCEN0_EN15_LEN                                        RBA_REG_LMU_UL(1)

/* RBA_REG_LMU_ACCEN0_EN16 (rw) */
#define RBA_REG_LMU_ACCEN0_EN16_POS                                        RBA_REG_LMU_UL(16)
#define RBA_REG_LMU_ACCEN0_EN16_LEN                                        RBA_REG_LMU_UL(1)

/* RBA_REG_LMU_ACCEN0_EN17 (rw) */
#define RBA_REG_LMU_ACCEN0_EN17_POS                                        RBA_REG_LMU_UL(17)
#define RBA_REG_LMU_ACCEN0_EN17_LEN                                        RBA_REG_LMU_UL(1)

/* RBA_REG_LMU_ACCEN0_EN18 (rw) */
#define RBA_REG_LMU_ACCEN0_EN18_POS                                        RBA_REG_LMU_UL(18)
#define RBA_REG_LMU_ACCEN0_EN18_LEN                                        RBA_REG_LMU_UL(1)

/* RBA_REG_LMU_ACCEN0_EN19 (rw) */
#define RBA_REG_LMU_ACCEN0_EN19_POS                                        RBA_REG_LMU_UL(19)
#define RBA_REG_LMU_ACCEN0_EN19_LEN                                        RBA_REG_LMU_UL(1)

/* RBA_REG_LMU_ACCEN0_EN20 (rw) */
#define RBA_REG_LMU_ACCEN0_EN20_POS                                        RBA_REG_LMU_UL(20)
#define RBA_REG_LMU_ACCEN0_EN20_LEN                                        RBA_REG_LMU_UL(1)

/* RBA_REG_LMU_ACCEN0_EN21 (rw) */
#define RBA_REG_LMU_ACCEN0_EN21_POS                                        RBA_REG_LMU_UL(21)
#define RBA_REG_LMU_ACCEN0_EN21_LEN                                        RBA_REG_LMU_UL(1)

/* RBA_REG_LMU_ACCEN0_EN22 (rw) */
#define RBA_REG_LMU_ACCEN0_EN22_POS                                        RBA_REG_LMU_UL(22)
#define RBA_REG_LMU_ACCEN0_EN22_LEN                                        RBA_REG_LMU_UL(1)

/* RBA_REG_LMU_ACCEN0_EN23 (rw) */
#define RBA_REG_LMU_ACCEN0_EN23_POS                                        RBA_REG_LMU_UL(23)
#define RBA_REG_LMU_ACCEN0_EN23_LEN                                        RBA_REG_LMU_UL(1)

/* RBA_REG_LMU_ACCEN0_EN24 (rw) */
#define RBA_REG_LMU_ACCEN0_EN24_POS                                        RBA_REG_LMU_UL(24)
#define RBA_REG_LMU_ACCEN0_EN24_LEN                                        RBA_REG_LMU_UL(1)

/* RBA_REG_LMU_ACCEN0_EN25 (rw) */
#define RBA_REG_LMU_ACCEN0_EN25_POS                                        RBA_REG_LMU_UL(25)
#define RBA_REG_LMU_ACCEN0_EN25_LEN                                        RBA_REG_LMU_UL(1)

/* RBA_REG_LMU_ACCEN0_EN26 (rw) */
#define RBA_REG_LMU_ACCEN0_EN26_POS                                        RBA_REG_LMU_UL(26)
#define RBA_REG_LMU_ACCEN0_EN26_LEN                                        RBA_REG_LMU_UL(1)

/* RBA_REG_LMU_ACCEN0_EN27 (rw) */
#define RBA_REG_LMU_ACCEN0_EN27_POS                                        RBA_REG_LMU_UL(27)
#define RBA_REG_LMU_ACCEN0_EN27_LEN                                        RBA_REG_LMU_UL(1)

/* RBA_REG_LMU_ACCEN0_EN28 (rw) */
#define RBA_REG_LMU_ACCEN0_EN28_POS                                        RBA_REG_LMU_UL(28)
#define RBA_REG_LMU_ACCEN0_EN28_LEN                                        RBA_REG_LMU_UL(1)

/* RBA_REG_LMU_ACCEN0_EN29 (rw) */
#define RBA_REG_LMU_ACCEN0_EN29_POS                                        RBA_REG_LMU_UL(29)
#define RBA_REG_LMU_ACCEN0_EN29_LEN                                        RBA_REG_LMU_UL(1)

/* RBA_REG_LMU_ACCEN0_EN30 (rw) */
#define RBA_REG_LMU_ACCEN0_EN30_POS                                        RBA_REG_LMU_UL(30)
#define RBA_REG_LMU_ACCEN0_EN30_LEN                                        RBA_REG_LMU_UL(1)

/* RBA_REG_LMU_ACCEN0_EN31 (rw) */
#define RBA_REG_LMU_ACCEN0_EN31_POS                                        RBA_REG_LMU_UL(31)
#define RBA_REG_LMU_ACCEN0_EN31_LEN                                        RBA_REG_LMU_UL(1)

/* RBA_REG_LMU_ACCEN1_RES (r) */
#define RBA_REG_LMU_ACCEN1_RES_POS                                         RBA_REG_LMU_UL(0)
#define RBA_REG_LMU_ACCEN1_RES_LEN                                         RBA_REG_LMU_UL(32)

/* RBA_REG_LMU_MEMCON_OLDAEN (rw) */
#define RBA_REG_LMU_MEMCON_OLDAEN_POS                                      RBA_REG_LMU_UL(0)
#define RBA_REG_LMU_MEMCON_OLDAEN_LEN                                      RBA_REG_LMU_UL(1)

/* RBA_REG_LMU_MEMCON_POLDAEN (w) */
#define RBA_REG_LMU_MEMCON_POLDAEN_POS                                     RBA_REG_LMU_UL(1)
#define RBA_REG_LMU_MEMCON_POLDAEN_LEN                                     RBA_REG_LMU_UL(1)

/* RBA_REG_LMU_MEMCON_INTERR (rwh) */
#define RBA_REG_LMU_MEMCON_INTERR_POS                                      RBA_REG_LMU_UL(2)
#define RBA_REG_LMU_MEMCON_INTERR_LEN                                      RBA_REG_LMU_UL(1)

/* RBA_REG_LMU_MEMCON_ERERR (rwh) */
#define RBA_REG_LMU_MEMCON_ERERR_POS                                       RBA_REG_LMU_UL(3)
#define RBA_REG_LMU_MEMCON_ERERR_LEN                                       RBA_REG_LMU_UL(1)

/* RBA_REG_LMU_MEMCON_RMWERR (rwh) */
#define RBA_REG_LMU_MEMCON_RMWERR_POS                                      RBA_REG_LMU_UL(4)
#define RBA_REG_LMU_MEMCON_RMWERR_LEN                                      RBA_REG_LMU_UL(1)

/* RBA_REG_LMU_MEMCON_EWERR (rwh) */
#define RBA_REG_LMU_MEMCON_EWERR_POS                                       RBA_REG_LMU_UL(5)
#define RBA_REG_LMU_MEMCON_EWERR_LEN                                       RBA_REG_LMU_UL(1)

/* RBA_REG_LMU_MEMCON_DATAERR (rwh) */
#define RBA_REG_LMU_MEMCON_DATAERR_POS                                     RBA_REG_LMU_UL(6)
#define RBA_REG_LMU_MEMCON_DATAERR_LEN                                     RBA_REG_LMU_UL(1)

/* RBA_REG_LMU_MEMCON_ADDERR (rwh) */
#define RBA_REG_LMU_MEMCON_ADDERR_POS                                      RBA_REG_LMU_UL(7)
#define RBA_REG_LMU_MEMCON_ADDERR_LEN                                      RBA_REG_LMU_UL(1)

/* RBA_REG_LMU_MEMCON_PMIC (w) */
#define RBA_REG_LMU_MEMCON_PMIC_POS                                        RBA_REG_LMU_UL(8)
#define RBA_REG_LMU_MEMCON_PMIC_LEN                                        RBA_REG_LMU_UL(1)

/* RBA_REG_LMU_MEMCON_ERRDIS (rw) */
#define RBA_REG_LMU_MEMCON_ERRDIS_POS                                      RBA_REG_LMU_UL(9)
#define RBA_REG_LMU_MEMCON_ERRDIS_LEN                                      RBA_REG_LMU_UL(1)

/* RBA_REG_LMU_MEMCON_WSTATES (rw) */
#define RBA_REG_LMU_MEMCON_WSTATES_POS                                     RBA_REG_LMU_UL(12)
#define RBA_REG_LMU_MEMCON_WSTATES_LEN                                     RBA_REG_LMU_UL(4)

/* RBA_REG_LMU_BUFCONx_TAG1 (rw) */
#define RBA_REG_LMU_BUFCONx_TAG1_POS                                       RBA_REG_LMU_UL(0)
#define RBA_REG_LMU_BUFCONx_TAG1_LEN                                       RBA_REG_LMU_UL(6)

/* RBA_REG_LMU_BUFCONx_TAG2 (rw) */
#define RBA_REG_LMU_BUFCONx_TAG2_POS                                       RBA_REG_LMU_UL(8)
#define RBA_REG_LMU_BUFCONx_TAG2_LEN                                       RBA_REG_LMU_UL(6)

/* RBA_REG_LMU_BUFCONx_EREN (rw) */
#define RBA_REG_LMU_BUFCONx_EREN_POS                                       RBA_REG_LMU_UL(22)
#define RBA_REG_LMU_BUFCONx_EREN_LEN                                       RBA_REG_LMU_UL(1)

/* RBA_REG_LMU_BUFCONx_EPEN (rw) */
#define RBA_REG_LMU_BUFCONx_EPEN_POS                                       RBA_REG_LMU_UL(23)
#define RBA_REG_LMU_BUFCONx_EPEN_LEN                                       RBA_REG_LMU_UL(1)

/* RBA_REG_LMU_BUFCONx_EN1 (rw) */
#define RBA_REG_LMU_BUFCONx_EN1_POS                                        RBA_REG_LMU_UL(30)
#define RBA_REG_LMU_BUFCONx_EN1_LEN                                        RBA_REG_LMU_UL(1)

/* RBA_REG_LMU_BUFCONx_EN2 (rw) */
#define RBA_REG_LMU_BUFCONx_EN2_POS                                        RBA_REG_LMU_UL(31)
#define RBA_REG_LMU_BUFCONx_EN2_LEN                                        RBA_REG_LMU_UL(1)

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
