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

 #ifndef RBA_SMPU_JDP_DEV4_C2_H
 #define RBA_SMPU_JDP_DEV4_C2_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_SMPU_UL(x) x##UL

typedef struct
{
    volatile uint32 WORD[4];
} rba_Reg_SMPU_Words_tst;

typedef struct
{
    volatile uint32 EAR;
    volatile uint32 EDR;
} rba_Reg_SMPU_Chan_tst;

/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module SMPU on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 CESR[2];                                         //[0xFC014000...0xFC014004] : Control/Error Status Register 0
    volatile uint32 RESERVED0[62];                                   //[0xFC014008...0xFC0140FF] : reserved space
    rba_Reg_SMPU_Chan_tst          CHANNEL[16];
    volatile uint32 RESERVED1[160];                                  //[0xFC014180...0xFC0143FF] : reserved space
    rba_Reg_SMPU_Words_tst         RGD[12];
} rba_Reg_SMPU_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_SMPU_tst SMPU0           RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_SMPU_tst SMPU1           RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_SMPU_tst SMPU_HSM        RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_SMPU_CESR0_GVLD (RW) */
#define RBA_REG_SMPU_CESR0_GVLD_POS                                        RBA_REG_SMPU_UL(0)
#define RBA_REG_SMPU_CESR0_GVLD_LEN                                        RBA_REG_SMPU_UL(1)

/* RBA_REG_SMPU_CESR0_HRL (RO) */
#define RBA_REG_SMPU_CESR0_HRL_POS                                         RBA_REG_SMPU_UL(1)
#define RBA_REG_SMPU_CESR0_HRL_LEN                                         RBA_REG_SMPU_UL(3)

/* RBA_REG_SMPU_CESR0_MERR (W1C) */
#define RBA_REG_SMPU_CESR0_MERR_POS                                        RBA_REG_SMPU_UL(16)
#define RBA_REG_SMPU_CESR0_MERR_LEN                                        RBA_REG_SMPU_UL(16)

/* RBA_REG_SMPU_CESR1_NRGD (RO) */
#define RBA_REG_SMPU_CESR1_NRGD_POS                                        RBA_REG_SMPU_UL(0)
#define RBA_REG_SMPU_CESR1_NRGD_LEN                                        RBA_REG_SMPU_UL(4)

/* RBA_REG_SMPU_CESR1_MEOVR (RO) */
#define RBA_REG_SMPU_CESR1_MEOVR_POS                                       RBA_REG_SMPU_UL(16)
#define RBA_REG_SMPU_CESR1_MEOVR_LEN                                       RBA_REG_SMPU_UL(16)

/* RBA_REG_SMPU_EARx_EADDR (RO) */
#define RBA_REG_SMPU_EARx_EADDR_POS                                        RBA_REG_SMPU_UL(0)
#define RBA_REG_SMPU_EARx_EADDR_LEN                                        RBA_REG_SMPU_UL(32)

/* RBA_REG_SMPU_EDRx_EMN (RO) */
#define RBA_REG_SMPU_EDRx_EMN_POS                                          RBA_REG_SMPU_UL(0)
#define RBA_REG_SMPU_EDRx_EMN_LEN                                          RBA_REG_SMPU_UL(4)

/* RBA_REG_SMPU_EDRx_ERW (RO) */
#define RBA_REG_SMPU_EDRx_ERW_POS                                          RBA_REG_SMPU_UL(4)
#define RBA_REG_SMPU_EDRx_ERW_LEN                                          RBA_REG_SMPU_UL(1)

/* RBA_REG_SMPU_EDRx_EATTR (RO) */
#define RBA_REG_SMPU_EDRx_EATTR_POS                                        RBA_REG_SMPU_UL(5)
#define RBA_REG_SMPU_EDRx_EATTR_LEN                                        RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU_EDRx_EACD (RO) */
#define RBA_REG_SMPU_EDRx_EACD_POS                                         RBA_REG_SMPU_UL(8)
#define RBA_REG_SMPU_EDRx_EACD_LEN                                         RBA_REG_SMPU_UL(24)

/* RBA_REG_SMPU_RGDx_WORD0_SRTADDR (RW) */
#define RBA_REG_SMPU_RGDx_WORD0_SRTADDR_POS                                RBA_REG_SMPU_UL(0)
#define RBA_REG_SMPU_RGDx_WORD0_SRTADDR_LEN                                RBA_REG_SMPU_UL(32)

/* RBA_REG_SMPU_RGDx_WORD1_ENDADDR (RW) */
#define RBA_REG_SMPU_RGDx_WORD1_ENDADDR_POS                                RBA_REG_SMPU_UL(0)
#define RBA_REG_SMPU_RGDx_WORD1_ENDADDR_LEN                                RBA_REG_SMPU_UL(32)

/* RBA_REG_SMPU_RGDx_WORD2_M15P (RW) */
#define RBA_REG_SMPU_RGDx_WORD2_M15P_POS                                   RBA_REG_SMPU_UL(0)
#define RBA_REG_SMPU_RGDx_WORD2_M15P_LEN                                   RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU_RGDx_WORD2_M14P (RW) */
#define RBA_REG_SMPU_RGDx_WORD2_M14P_POS                                   RBA_REG_SMPU_UL(2)
#define RBA_REG_SMPU_RGDx_WORD2_M14P_LEN                                   RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU_RGDx_WORD2_M13P (RW) */
#define RBA_REG_SMPU_RGDx_WORD2_M13P_POS                                   RBA_REG_SMPU_UL(4)
#define RBA_REG_SMPU_RGDx_WORD2_M13P_LEN                                   RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU_RGDx_WORD2_M12P (RW) */
#define RBA_REG_SMPU_RGDx_WORD2_M12P_POS                                   RBA_REG_SMPU_UL(6)
#define RBA_REG_SMPU_RGDx_WORD2_M12P_LEN                                   RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU_RGDx_WORD2_M11P (RW) */
#define RBA_REG_SMPU_RGDx_WORD2_M11P_POS                                   RBA_REG_SMPU_UL(8)
#define RBA_REG_SMPU_RGDx_WORD2_M11P_LEN                                   RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU_RGDx_WORD2_M10P (RW) */
#define RBA_REG_SMPU_RGDx_WORD2_M10P_POS                                   RBA_REG_SMPU_UL(10)
#define RBA_REG_SMPU_RGDx_WORD2_M10P_LEN                                   RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU_RGDx_WORD2_M9P (RW) */
#define RBA_REG_SMPU_RGDx_WORD2_M9P_POS                                    RBA_REG_SMPU_UL(12)
#define RBA_REG_SMPU_RGDx_WORD2_M9P_LEN                                    RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU_RGDx_WORD2_M8P (RW) */
#define RBA_REG_SMPU_RGDx_WORD2_M8P_POS                                    RBA_REG_SMPU_UL(14)
#define RBA_REG_SMPU_RGDx_WORD2_M8P_LEN                                    RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU_RGDx_WORD2_M7P (RW) */
#define RBA_REG_SMPU_RGDx_WORD2_M7P_POS                                    RBA_REG_SMPU_UL(16)
#define RBA_REG_SMPU_RGDx_WORD2_M7P_LEN                                    RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU_RGDx_WORD2_M6P (RW) */
#define RBA_REG_SMPU_RGDx_WORD2_M6P_POS                                    RBA_REG_SMPU_UL(18)
#define RBA_REG_SMPU_RGDx_WORD2_M6P_LEN                                    RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU_RGDx_WORD2_M5P (RW) */
#define RBA_REG_SMPU_RGDx_WORD2_M5P_POS                                    RBA_REG_SMPU_UL(20)
#define RBA_REG_SMPU_RGDx_WORD2_M5P_LEN                                    RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU_RGDx_WORD2_M4P (RW) */
#define RBA_REG_SMPU_RGDx_WORD2_M4P_POS                                    RBA_REG_SMPU_UL(22)
#define RBA_REG_SMPU_RGDx_WORD2_M4P_LEN                                    RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU_RGDx_WORD2_M3P (RW) */
#define RBA_REG_SMPU_RGDx_WORD2_M3P_POS                                    RBA_REG_SMPU_UL(24)
#define RBA_REG_SMPU_RGDx_WORD2_M3P_LEN                                    RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU_RGDx_WORD2_M2P (RW) */
#define RBA_REG_SMPU_RGDx_WORD2_M2P_POS                                    RBA_REG_SMPU_UL(26)
#define RBA_REG_SMPU_RGDx_WORD2_M2P_LEN                                    RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU_RGDx_WORD2_M1P (RW) */
#define RBA_REG_SMPU_RGDx_WORD2_M1P_POS                                    RBA_REG_SMPU_UL(28)
#define RBA_REG_SMPU_RGDx_WORD2_M1P_LEN                                    RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU_RGDx_WORD2_M0P (RW) */
#define RBA_REG_SMPU_RGDx_WORD2_M0P_POS                                    RBA_REG_SMPU_UL(30)
#define RBA_REG_SMPU_RGDx_WORD2_M0P_LEN                                    RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU_RGDx_WORD3_VLD (RW) */
#define RBA_REG_SMPU_RGDx_WORD3_VLD_POS                                    RBA_REG_SMPU_UL(0)
#define RBA_REG_SMPU_RGDx_WORD3_VLD_LEN                                    RBA_REG_SMPU_UL(1)

/* RBA_REG_SMPU_RGDx_WORD3_CI (RW) */
#define RBA_REG_SMPU_RGDx_WORD3_CI_POS                                     RBA_REG_SMPU_UL(1)
#define RBA_REG_SMPU_RGDx_WORD3_CI_LEN                                     RBA_REG_SMPU_UL(1)

/* RBA_REG_SMPU_RGDx_WORD3_RO (RW) */
#define RBA_REG_SMPU_RGDx_WORD3_RO_POS                                     RBA_REG_SMPU_UL(3)
#define RBA_REG_SMPU_RGDx_WORD3_RO_LEN                                     RBA_REG_SMPU_UL(1)

/* RBA_REG_SMPU_RGDx_WORD3_FMT (RO) */
#define RBA_REG_SMPU_RGDx_WORD3_FMT_POS                                    RBA_REG_SMPU_UL(4)
#define RBA_REG_SMPU_RGDx_WORD3_FMT_LEN                                    RBA_REG_SMPU_UL(1)

/* RBA_REG_SMPU0_CESR0_GVLD (RW) */
#define RBA_REG_SMPU0_CESR0_GVLD_POS                                       RBA_REG_SMPU_UL(0)
#define RBA_REG_SMPU0_CESR0_GVLD_LEN                                       RBA_REG_SMPU_UL(1)

/* RBA_REG_SMPU0_CESR0_HRL (RO) */
#define RBA_REG_SMPU0_CESR0_HRL_POS                                        RBA_REG_SMPU_UL(1)
#define RBA_REG_SMPU0_CESR0_HRL_LEN                                        RBA_REG_SMPU_UL(3)

/* RBA_REG_SMPU0_CESR0_MERR (W1C) */
#define RBA_REG_SMPU0_CESR0_MERR_POS                                       RBA_REG_SMPU_UL(16)
#define RBA_REG_SMPU0_CESR0_MERR_LEN                                       RBA_REG_SMPU_UL(16)

/* RBA_REG_SMPU0_CESR1_NRGD (RO) */
#define RBA_REG_SMPU0_CESR1_NRGD_POS                                       RBA_REG_SMPU_UL(0)
#define RBA_REG_SMPU0_CESR1_NRGD_LEN                                       RBA_REG_SMPU_UL(4)

/* RBA_REG_SMPU0_CESR1_MEOVR (RO) */
#define RBA_REG_SMPU0_CESR1_MEOVR_POS                                      RBA_REG_SMPU_UL(16)
#define RBA_REG_SMPU0_CESR1_MEOVR_LEN                                      RBA_REG_SMPU_UL(16)

/* RBA_REG_SMPU0_EARx_EADDR (RO) */
#define RBA_REG_SMPU0_EARx_EADDR_POS                                       RBA_REG_SMPU_UL(0)
#define RBA_REG_SMPU0_EARx_EADDR_LEN                                       RBA_REG_SMPU_UL(32)

/* RBA_REG_SMPU0_EDRx_EMN (RO) */
#define RBA_REG_SMPU0_EDRx_EMN_POS                                         RBA_REG_SMPU_UL(0)
#define RBA_REG_SMPU0_EDRx_EMN_LEN                                         RBA_REG_SMPU_UL(4)

/* RBA_REG_SMPU0_EDRx_ERW (RO) */
#define RBA_REG_SMPU0_EDRx_ERW_POS                                         RBA_REG_SMPU_UL(4)
#define RBA_REG_SMPU0_EDRx_ERW_LEN                                         RBA_REG_SMPU_UL(1)

/* RBA_REG_SMPU0_EDRx_EATTR (RO) */
#define RBA_REG_SMPU0_EDRx_EATTR_POS                                       RBA_REG_SMPU_UL(5)
#define RBA_REG_SMPU0_EDRx_EATTR_LEN                                       RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU0_EDRx_EACD (RO) */
#define RBA_REG_SMPU0_EDRx_EACD_POS                                        RBA_REG_SMPU_UL(8)
#define RBA_REG_SMPU0_EDRx_EACD_LEN                                        RBA_REG_SMPU_UL(24)

/* RBA_REG_SMPU0_RGDx_WORD0_SRTADDR (RW) */
#define RBA_REG_SMPU0_RGDx_WORD0_SRTADDR_POS                               RBA_REG_SMPU_UL(0)
#define RBA_REG_SMPU0_RGDx_WORD0_SRTADDR_LEN                               RBA_REG_SMPU_UL(32)

/* RBA_REG_SMPU0_RGDx_WORD1_ENDADDR (RW) */
#define RBA_REG_SMPU0_RGDx_WORD1_ENDADDR_POS                               RBA_REG_SMPU_UL(0)
#define RBA_REG_SMPU0_RGDx_WORD1_ENDADDR_LEN                               RBA_REG_SMPU_UL(32)

/* RBA_REG_SMPU0_RGDx_WORD2_M15P (RW) */
#define RBA_REG_SMPU0_RGDx_WORD2_M15P_POS                                  RBA_REG_SMPU_UL(0)
#define RBA_REG_SMPU0_RGDx_WORD2_M15P_LEN                                  RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU0_RGDx_WORD2_M14P (RW) */
#define RBA_REG_SMPU0_RGDx_WORD2_M14P_POS                                  RBA_REG_SMPU_UL(2)
#define RBA_REG_SMPU0_RGDx_WORD2_M14P_LEN                                  RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU0_RGDx_WORD2_M13P (RW) */
#define RBA_REG_SMPU0_RGDx_WORD2_M13P_POS                                  RBA_REG_SMPU_UL(4)
#define RBA_REG_SMPU0_RGDx_WORD2_M13P_LEN                                  RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU0_RGDx_WORD2_M12P (RW) */
#define RBA_REG_SMPU0_RGDx_WORD2_M12P_POS                                  RBA_REG_SMPU_UL(6)
#define RBA_REG_SMPU0_RGDx_WORD2_M12P_LEN                                  RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU0_RGDx_WORD2_M11P (RW) */
#define RBA_REG_SMPU0_RGDx_WORD2_M11P_POS                                  RBA_REG_SMPU_UL(8)
#define RBA_REG_SMPU0_RGDx_WORD2_M11P_LEN                                  RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU0_RGDx_WORD2_M10P (RW) */
#define RBA_REG_SMPU0_RGDx_WORD2_M10P_POS                                  RBA_REG_SMPU_UL(10)
#define RBA_REG_SMPU0_RGDx_WORD2_M10P_LEN                                  RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU0_RGDx_WORD2_M9P (RW) */
#define RBA_REG_SMPU0_RGDx_WORD2_M9P_POS                                   RBA_REG_SMPU_UL(12)
#define RBA_REG_SMPU0_RGDx_WORD2_M9P_LEN                                   RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU0_RGDx_WORD2_M8P (RW) */
#define RBA_REG_SMPU0_RGDx_WORD2_M8P_POS                                   RBA_REG_SMPU_UL(14)
#define RBA_REG_SMPU0_RGDx_WORD2_M8P_LEN                                   RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU0_RGDx_WORD2_M7P (RW) */
#define RBA_REG_SMPU0_RGDx_WORD2_M7P_POS                                   RBA_REG_SMPU_UL(16)
#define RBA_REG_SMPU0_RGDx_WORD2_M7P_LEN                                   RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU0_RGDx_WORD2_M6P (RW) */
#define RBA_REG_SMPU0_RGDx_WORD2_M6P_POS                                   RBA_REG_SMPU_UL(18)
#define RBA_REG_SMPU0_RGDx_WORD2_M6P_LEN                                   RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU0_RGDx_WORD2_M5P (RW) */
#define RBA_REG_SMPU0_RGDx_WORD2_M5P_POS                                   RBA_REG_SMPU_UL(20)
#define RBA_REG_SMPU0_RGDx_WORD2_M5P_LEN                                   RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU0_RGDx_WORD2_M4P (RW) */
#define RBA_REG_SMPU0_RGDx_WORD2_M4P_POS                                   RBA_REG_SMPU_UL(22)
#define RBA_REG_SMPU0_RGDx_WORD2_M4P_LEN                                   RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU0_RGDx_WORD2_M3P (RW) */
#define RBA_REG_SMPU0_RGDx_WORD2_M3P_POS                                   RBA_REG_SMPU_UL(24)
#define RBA_REG_SMPU0_RGDx_WORD2_M3P_LEN                                   RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU0_RGDx_WORD2_M2P (RW) */
#define RBA_REG_SMPU0_RGDx_WORD2_M2P_POS                                   RBA_REG_SMPU_UL(26)
#define RBA_REG_SMPU0_RGDx_WORD2_M2P_LEN                                   RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU0_RGDx_WORD2_M1P (RW) */
#define RBA_REG_SMPU0_RGDx_WORD2_M1P_POS                                   RBA_REG_SMPU_UL(28)
#define RBA_REG_SMPU0_RGDx_WORD2_M1P_LEN                                   RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU0_RGDx_WORD2_M0P (RW) */
#define RBA_REG_SMPU0_RGDx_WORD2_M0P_POS                                   RBA_REG_SMPU_UL(30)
#define RBA_REG_SMPU0_RGDx_WORD2_M0P_LEN                                   RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU0_RGDx_WORD3_VLD (RW) */
#define RBA_REG_SMPU0_RGDx_WORD3_VLD_POS                                   RBA_REG_SMPU_UL(0)
#define RBA_REG_SMPU0_RGDx_WORD3_VLD_LEN                                   RBA_REG_SMPU_UL(1)

/* RBA_REG_SMPU0_RGDx_WORD3_CI (RW) */
#define RBA_REG_SMPU0_RGDx_WORD3_CI_POS                                    RBA_REG_SMPU_UL(1)
#define RBA_REG_SMPU0_RGDx_WORD3_CI_LEN                                    RBA_REG_SMPU_UL(1)

/* RBA_REG_SMPU0_RGDx_WORD3_RO (RW) */
#define RBA_REG_SMPU0_RGDx_WORD3_RO_POS                                    RBA_REG_SMPU_UL(3)
#define RBA_REG_SMPU0_RGDx_WORD3_RO_LEN                                    RBA_REG_SMPU_UL(1)

/* RBA_REG_SMPU0_RGDx_WORD3_FMT (RO) */
#define RBA_REG_SMPU0_RGDx_WORD3_FMT_POS                                   RBA_REG_SMPU_UL(4)
#define RBA_REG_SMPU0_RGDx_WORD3_FMT_LEN                                   RBA_REG_SMPU_UL(1)

/* RBA_REG_SMPU1_CESR0_GVLD (RW) */
#define RBA_REG_SMPU1_CESR0_GVLD_POS                                       RBA_REG_SMPU_UL(0)
#define RBA_REG_SMPU1_CESR0_GVLD_LEN                                       RBA_REG_SMPU_UL(1)

/* RBA_REG_SMPU1_CESR0_HRL (RO) */
#define RBA_REG_SMPU1_CESR0_HRL_POS                                        RBA_REG_SMPU_UL(1)
#define RBA_REG_SMPU1_CESR0_HRL_LEN                                        RBA_REG_SMPU_UL(3)

/* RBA_REG_SMPU1_CESR0_MERR (W1C) */
#define RBA_REG_SMPU1_CESR0_MERR_POS                                       RBA_REG_SMPU_UL(16)
#define RBA_REG_SMPU1_CESR0_MERR_LEN                                       RBA_REG_SMPU_UL(16)

/* RBA_REG_SMPU1_CESR1_NRGD (RO) */
#define RBA_REG_SMPU1_CESR1_NRGD_POS                                       RBA_REG_SMPU_UL(0)
#define RBA_REG_SMPU1_CESR1_NRGD_LEN                                       RBA_REG_SMPU_UL(4)

/* RBA_REG_SMPU1_CESR1_MEOVR (RO) */
#define RBA_REG_SMPU1_CESR1_MEOVR_POS                                      RBA_REG_SMPU_UL(16)
#define RBA_REG_SMPU1_CESR1_MEOVR_LEN                                      RBA_REG_SMPU_UL(16)

/* RBA_REG_SMPU1_EARx_EADDR (RO) */
#define RBA_REG_SMPU1_EARx_EADDR_POS                                       RBA_REG_SMPU_UL(0)
#define RBA_REG_SMPU1_EARx_EADDR_LEN                                       RBA_REG_SMPU_UL(32)

/* RBA_REG_SMPU1_EDRx_EMN (RO) */
#define RBA_REG_SMPU1_EDRx_EMN_POS                                         RBA_REG_SMPU_UL(0)
#define RBA_REG_SMPU1_EDRx_EMN_LEN                                         RBA_REG_SMPU_UL(4)

/* RBA_REG_SMPU1_EDRx_ERW (RO) */
#define RBA_REG_SMPU1_EDRx_ERW_POS                                         RBA_REG_SMPU_UL(4)
#define RBA_REG_SMPU1_EDRx_ERW_LEN                                         RBA_REG_SMPU_UL(1)

/* RBA_REG_SMPU1_EDRx_EATTR (RO) */
#define RBA_REG_SMPU1_EDRx_EATTR_POS                                       RBA_REG_SMPU_UL(5)
#define RBA_REG_SMPU1_EDRx_EATTR_LEN                                       RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU1_EDRx_EACD (RO) */
#define RBA_REG_SMPU1_EDRx_EACD_POS                                        RBA_REG_SMPU_UL(8)
#define RBA_REG_SMPU1_EDRx_EACD_LEN                                        RBA_REG_SMPU_UL(24)

/* RBA_REG_SMPU1_RGDx_WORD0_SRTADDR (RW) */
#define RBA_REG_SMPU1_RGDx_WORD0_SRTADDR_POS                               RBA_REG_SMPU_UL(0)
#define RBA_REG_SMPU1_RGDx_WORD0_SRTADDR_LEN                               RBA_REG_SMPU_UL(32)

/* RBA_REG_SMPU1_RGDx_WORD1_ENDADDR (RW) */
#define RBA_REG_SMPU1_RGDx_WORD1_ENDADDR_POS                               RBA_REG_SMPU_UL(0)
#define RBA_REG_SMPU1_RGDx_WORD1_ENDADDR_LEN                               RBA_REG_SMPU_UL(32)

/* RBA_REG_SMPU1_RGDx_WORD2_M15P (RW) */
#define RBA_REG_SMPU1_RGDx_WORD2_M15P_POS                                  RBA_REG_SMPU_UL(0)
#define RBA_REG_SMPU1_RGDx_WORD2_M15P_LEN                                  RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU1_RGDx_WORD2_M14P (RW) */
#define RBA_REG_SMPU1_RGDx_WORD2_M14P_POS                                  RBA_REG_SMPU_UL(2)
#define RBA_REG_SMPU1_RGDx_WORD2_M14P_LEN                                  RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU1_RGDx_WORD2_M13P (RW) */
#define RBA_REG_SMPU1_RGDx_WORD2_M13P_POS                                  RBA_REG_SMPU_UL(4)
#define RBA_REG_SMPU1_RGDx_WORD2_M13P_LEN                                  RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU1_RGDx_WORD2_M12P (RW) */
#define RBA_REG_SMPU1_RGDx_WORD2_M12P_POS                                  RBA_REG_SMPU_UL(6)
#define RBA_REG_SMPU1_RGDx_WORD2_M12P_LEN                                  RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU1_RGDx_WORD2_M11P (RW) */
#define RBA_REG_SMPU1_RGDx_WORD2_M11P_POS                                  RBA_REG_SMPU_UL(8)
#define RBA_REG_SMPU1_RGDx_WORD2_M11P_LEN                                  RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU1_RGDx_WORD2_M10P (RW) */
#define RBA_REG_SMPU1_RGDx_WORD2_M10P_POS                                  RBA_REG_SMPU_UL(10)
#define RBA_REG_SMPU1_RGDx_WORD2_M10P_LEN                                  RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU1_RGDx_WORD2_M9P (RW) */
#define RBA_REG_SMPU1_RGDx_WORD2_M9P_POS                                   RBA_REG_SMPU_UL(12)
#define RBA_REG_SMPU1_RGDx_WORD2_M9P_LEN                                   RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU1_RGDx_WORD2_M8P (RW) */
#define RBA_REG_SMPU1_RGDx_WORD2_M8P_POS                                   RBA_REG_SMPU_UL(14)
#define RBA_REG_SMPU1_RGDx_WORD2_M8P_LEN                                   RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU1_RGDx_WORD2_M7P (RW) */
#define RBA_REG_SMPU1_RGDx_WORD2_M7P_POS                                   RBA_REG_SMPU_UL(16)
#define RBA_REG_SMPU1_RGDx_WORD2_M7P_LEN                                   RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU1_RGDx_WORD2_M6P (RW) */
#define RBA_REG_SMPU1_RGDx_WORD2_M6P_POS                                   RBA_REG_SMPU_UL(18)
#define RBA_REG_SMPU1_RGDx_WORD2_M6P_LEN                                   RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU1_RGDx_WORD2_M5P (RW) */
#define RBA_REG_SMPU1_RGDx_WORD2_M5P_POS                                   RBA_REG_SMPU_UL(20)
#define RBA_REG_SMPU1_RGDx_WORD2_M5P_LEN                                   RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU1_RGDx_WORD2_M4P (RW) */
#define RBA_REG_SMPU1_RGDx_WORD2_M4P_POS                                   RBA_REG_SMPU_UL(22)
#define RBA_REG_SMPU1_RGDx_WORD2_M4P_LEN                                   RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU1_RGDx_WORD2_M3P (RW) */
#define RBA_REG_SMPU1_RGDx_WORD2_M3P_POS                                   RBA_REG_SMPU_UL(24)
#define RBA_REG_SMPU1_RGDx_WORD2_M3P_LEN                                   RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU1_RGDx_WORD2_M2P (RW) */
#define RBA_REG_SMPU1_RGDx_WORD2_M2P_POS                                   RBA_REG_SMPU_UL(26)
#define RBA_REG_SMPU1_RGDx_WORD2_M2P_LEN                                   RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU1_RGDx_WORD2_M1P (RW) */
#define RBA_REG_SMPU1_RGDx_WORD2_M1P_POS                                   RBA_REG_SMPU_UL(28)
#define RBA_REG_SMPU1_RGDx_WORD2_M1P_LEN                                   RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU1_RGDx_WORD2_M0P (RW) */
#define RBA_REG_SMPU1_RGDx_WORD2_M0P_POS                                   RBA_REG_SMPU_UL(30)
#define RBA_REG_SMPU1_RGDx_WORD2_M0P_LEN                                   RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU1_RGDx_WORD3_VLD (RW) */
#define RBA_REG_SMPU1_RGDx_WORD3_VLD_POS                                   RBA_REG_SMPU_UL(0)
#define RBA_REG_SMPU1_RGDx_WORD3_VLD_LEN                                   RBA_REG_SMPU_UL(1)

/* RBA_REG_SMPU1_RGDx_WORD3_CI (RW) */
#define RBA_REG_SMPU1_RGDx_WORD3_CI_POS                                    RBA_REG_SMPU_UL(1)
#define RBA_REG_SMPU1_RGDx_WORD3_CI_LEN                                    RBA_REG_SMPU_UL(1)

/* RBA_REG_SMPU1_RGDx_WORD3_RO (RW) */
#define RBA_REG_SMPU1_RGDx_WORD3_RO_POS                                    RBA_REG_SMPU_UL(3)
#define RBA_REG_SMPU1_RGDx_WORD3_RO_LEN                                    RBA_REG_SMPU_UL(1)

/* RBA_REG_SMPU1_RGDx_WORD3_FMT (RO) */
#define RBA_REG_SMPU1_RGDx_WORD3_FMT_POS                                   RBA_REG_SMPU_UL(4)
#define RBA_REG_SMPU1_RGDx_WORD3_FMT_LEN                                   RBA_REG_SMPU_UL(1)

/* RBA_REG_SMPU_HSM_CESR0_GVLD (RW) */
#define RBA_REG_SMPU_HSM_CESR0_GVLD_POS                                    RBA_REG_SMPU_UL(0)
#define RBA_REG_SMPU_HSM_CESR0_GVLD_LEN                                    RBA_REG_SMPU_UL(1)

/* RBA_REG_SMPU_HSM_CESR0_HRL (RO) */
#define RBA_REG_SMPU_HSM_CESR0_HRL_POS                                     RBA_REG_SMPU_UL(1)
#define RBA_REG_SMPU_HSM_CESR0_HRL_LEN                                     RBA_REG_SMPU_UL(3)

/* RBA_REG_SMPU_HSM_CESR0_MERR (W1C) */
#define RBA_REG_SMPU_HSM_CESR0_MERR_POS                                    RBA_REG_SMPU_UL(16)
#define RBA_REG_SMPU_HSM_CESR0_MERR_LEN                                    RBA_REG_SMPU_UL(16)

/* RBA_REG_SMPU_HSM_CESR1_NRGD (RO) */
#define RBA_REG_SMPU_HSM_CESR1_NRGD_POS                                    RBA_REG_SMPU_UL(0)
#define RBA_REG_SMPU_HSM_CESR1_NRGD_LEN                                    RBA_REG_SMPU_UL(4)

/* RBA_REG_SMPU_HSM_CESR1_MEOVR (RO) */
#define RBA_REG_SMPU_HSM_CESR1_MEOVR_POS                                   RBA_REG_SMPU_UL(16)
#define RBA_REG_SMPU_HSM_CESR1_MEOVR_LEN                                   RBA_REG_SMPU_UL(16)

/* RBA_REG_SMPU_HSM_EARx_EADDR (RO) */
#define RBA_REG_SMPU_HSM_EARx_EADDR_POS                                    RBA_REG_SMPU_UL(0)
#define RBA_REG_SMPU_HSM_EARx_EADDR_LEN                                    RBA_REG_SMPU_UL(32)

/* RBA_REG_SMPU_HSM_EDRx_EMN (RO) */
#define RBA_REG_SMPU_HSM_EDRx_EMN_POS                                      RBA_REG_SMPU_UL(0)
#define RBA_REG_SMPU_HSM_EDRx_EMN_LEN                                      RBA_REG_SMPU_UL(4)

/* RBA_REG_SMPU_HSM_EDRx_ERW (RO) */
#define RBA_REG_SMPU_HSM_EDRx_ERW_POS                                      RBA_REG_SMPU_UL(4)
#define RBA_REG_SMPU_HSM_EDRx_ERW_LEN                                      RBA_REG_SMPU_UL(1)

/* RBA_REG_SMPU_HSM_EDRx_EATTR (RO) */
#define RBA_REG_SMPU_HSM_EDRx_EATTR_POS                                    RBA_REG_SMPU_UL(5)
#define RBA_REG_SMPU_HSM_EDRx_EATTR_LEN                                    RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU_HSM_EDRx_EACD (RO) */
#define RBA_REG_SMPU_HSM_EDRx_EACD_POS                                     RBA_REG_SMPU_UL(8)
#define RBA_REG_SMPU_HSM_EDRx_EACD_LEN                                     RBA_REG_SMPU_UL(24)

/* RBA_REG_SMPU_HSM_RGDx_WORD0_SRTADDR (RW) */
#define RBA_REG_SMPU_HSM_RGDx_WORD0_SRTADDR_POS                            RBA_REG_SMPU_UL(0)
#define RBA_REG_SMPU_HSM_RGDx_WORD0_SRTADDR_LEN                            RBA_REG_SMPU_UL(32)

/* RBA_REG_SMPU_HSM_RGDx_WORD1_ENDADDR (RW) */
#define RBA_REG_SMPU_HSM_RGDx_WORD1_ENDADDR_POS                            RBA_REG_SMPU_UL(0)
#define RBA_REG_SMPU_HSM_RGDx_WORD1_ENDADDR_LEN                            RBA_REG_SMPU_UL(32)

/* RBA_REG_SMPU_HSM_RGDx_WORD2_M15P (RW) */
#define RBA_REG_SMPU_HSM_RGDx_WORD2_M15P_POS                               RBA_REG_SMPU_UL(0)
#define RBA_REG_SMPU_HSM_RGDx_WORD2_M15P_LEN                               RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU_HSM_RGDx_WORD2_M14P (RW) */
#define RBA_REG_SMPU_HSM_RGDx_WORD2_M14P_POS                               RBA_REG_SMPU_UL(2)
#define RBA_REG_SMPU_HSM_RGDx_WORD2_M14P_LEN                               RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU_HSM_RGDx_WORD2_M13P (RW) */
#define RBA_REG_SMPU_HSM_RGDx_WORD2_M13P_POS                               RBA_REG_SMPU_UL(4)
#define RBA_REG_SMPU_HSM_RGDx_WORD2_M13P_LEN                               RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU_HSM_RGDx_WORD2_M12P (RW) */
#define RBA_REG_SMPU_HSM_RGDx_WORD2_M12P_POS                               RBA_REG_SMPU_UL(6)
#define RBA_REG_SMPU_HSM_RGDx_WORD2_M12P_LEN                               RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU_HSM_RGDx_WORD2_M11P (RW) */
#define RBA_REG_SMPU_HSM_RGDx_WORD2_M11P_POS                               RBA_REG_SMPU_UL(8)
#define RBA_REG_SMPU_HSM_RGDx_WORD2_M11P_LEN                               RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU_HSM_RGDx_WORD2_M10P (RW) */
#define RBA_REG_SMPU_HSM_RGDx_WORD2_M10P_POS                               RBA_REG_SMPU_UL(10)
#define RBA_REG_SMPU_HSM_RGDx_WORD2_M10P_LEN                               RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU_HSM_RGDx_WORD2_M9P (RW) */
#define RBA_REG_SMPU_HSM_RGDx_WORD2_M9P_POS                                RBA_REG_SMPU_UL(12)
#define RBA_REG_SMPU_HSM_RGDx_WORD2_M9P_LEN                                RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU_HSM_RGDx_WORD2_M8P (RW) */
#define RBA_REG_SMPU_HSM_RGDx_WORD2_M8P_POS                                RBA_REG_SMPU_UL(14)
#define RBA_REG_SMPU_HSM_RGDx_WORD2_M8P_LEN                                RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU_HSM_RGDx_WORD2_M7P (RW) */
#define RBA_REG_SMPU_HSM_RGDx_WORD2_M7P_POS                                RBA_REG_SMPU_UL(16)
#define RBA_REG_SMPU_HSM_RGDx_WORD2_M7P_LEN                                RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU_HSM_RGDx_WORD2_M6P (RW) */
#define RBA_REG_SMPU_HSM_RGDx_WORD2_M6P_POS                                RBA_REG_SMPU_UL(18)
#define RBA_REG_SMPU_HSM_RGDx_WORD2_M6P_LEN                                RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU_HSM_RGDx_WORD2_M5P (RW) */
#define RBA_REG_SMPU_HSM_RGDx_WORD2_M5P_POS                                RBA_REG_SMPU_UL(20)
#define RBA_REG_SMPU_HSM_RGDx_WORD2_M5P_LEN                                RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU_HSM_RGDx_WORD2_M4P (RW) */
#define RBA_REG_SMPU_HSM_RGDx_WORD2_M4P_POS                                RBA_REG_SMPU_UL(22)
#define RBA_REG_SMPU_HSM_RGDx_WORD2_M4P_LEN                                RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU_HSM_RGDx_WORD2_M3P (RW) */
#define RBA_REG_SMPU_HSM_RGDx_WORD2_M3P_POS                                RBA_REG_SMPU_UL(24)
#define RBA_REG_SMPU_HSM_RGDx_WORD2_M3P_LEN                                RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU_HSM_RGDx_WORD2_M2P (RW) */
#define RBA_REG_SMPU_HSM_RGDx_WORD2_M2P_POS                                RBA_REG_SMPU_UL(26)
#define RBA_REG_SMPU_HSM_RGDx_WORD2_M2P_LEN                                RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU_HSM_RGDx_WORD2_M1P (RW) */
#define RBA_REG_SMPU_HSM_RGDx_WORD2_M1P_POS                                RBA_REG_SMPU_UL(28)
#define RBA_REG_SMPU_HSM_RGDx_WORD2_M1P_LEN                                RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU_HSM_RGDx_WORD2_M0P (RW) */
#define RBA_REG_SMPU_HSM_RGDx_WORD2_M0P_POS                                RBA_REG_SMPU_UL(30)
#define RBA_REG_SMPU_HSM_RGDx_WORD2_M0P_LEN                                RBA_REG_SMPU_UL(2)

/* RBA_REG_SMPU_HSM_RGDx_WORD3_VLD (RW) */
#define RBA_REG_SMPU_HSM_RGDx_WORD3_VLD_POS                                RBA_REG_SMPU_UL(0)
#define RBA_REG_SMPU_HSM_RGDx_WORD3_VLD_LEN                                RBA_REG_SMPU_UL(1)

/* RBA_REG_SMPU_HSM_RGDx_WORD3_CI (RW) */
#define RBA_REG_SMPU_HSM_RGDx_WORD3_CI_POS                                 RBA_REG_SMPU_UL(1)
#define RBA_REG_SMPU_HSM_RGDx_WORD3_CI_LEN                                 RBA_REG_SMPU_UL(1)

/* RBA_REG_SMPU_HSM_RGDx_WORD3_RO (RW) */
#define RBA_REG_SMPU_HSM_RGDx_WORD3_RO_POS                                 RBA_REG_SMPU_UL(3)
#define RBA_REG_SMPU_HSM_RGDx_WORD3_RO_LEN                                 RBA_REG_SMPU_UL(1)

/* RBA_REG_SMPU_HSM_RGDx_WORD3_FMT (RW) */
#define RBA_REG_SMPU_HSM_RGDx_WORD3_FMT_POS                                RBA_REG_SMPU_UL(4)
#define RBA_REG_SMPU_HSM_RGDx_WORD3_FMT_LEN                                RBA_REG_SMPU_UL(1)

/* RBA_REG_SMPU_HSM_RGDx_WORD3_ACCSET3 (RW) */
#define RBA_REG_SMPU_HSM_RGDx_WORD3_ACCSET3_POS                            RBA_REG_SMPU_UL(14)
#define RBA_REG_SMPU_HSM_RGDx_WORD3_ACCSET3_LEN                            RBA_REG_SMPU_UL(6)

/* RBA_REG_SMPU_HSM_RGDx_WORD3_ACCSET2 (RW) */
#define RBA_REG_SMPU_HSM_RGDx_WORD3_ACCSET2_POS                            RBA_REG_SMPU_UL(20)
#define RBA_REG_SMPU_HSM_RGDx_WORD3_ACCSET2_LEN                            RBA_REG_SMPU_UL(6)

/* RBA_REG_SMPU_HSM_RGDx_WORD3_ACCSET1 (RW) */
#define RBA_REG_SMPU_HSM_RGDx_WORD3_ACCSET1_POS                            RBA_REG_SMPU_UL(26)
#define RBA_REG_SMPU_HSM_RGDx_WORD3_ACCSET1_LEN                            RBA_REG_SMPU_UL(6)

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
