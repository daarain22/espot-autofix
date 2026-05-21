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

 #ifndef RBA_CIFDP_IFX_DEV4B_H
 #define RBA_CIFDP_IFX_DEV4B_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_CIFDP_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module CIFDP on TC29x
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 CTRL;                                            //[0xF00E4700] : Debug Path Control Register
    volatile uint32 PDIV_CTRL;                                       //[0xF00E4704] : Debug Path Predivider Control Register
    volatile uint32 FLC_STAT;                                        //[0xF00E4708] : Debug Path Frame/Line Counter Status Register
    volatile uint32 PDIV_STAT;                                       //[0xF00E470C] : Debug Path Predivider Counter Status Register
    volatile uint32 TSC_STAT;                                        //[0xF00E4710] : Debug Path Timestamp Counter Status Register
    volatile uint32 UDS_1;                                           //[0xF00E4714] : Debug Path User Defined Symbol 1 Register
    volatile uint32 UDS_2;                                           //[0xF00E4718] : Debug Path User Defined Symbol 2 Register
    volatile uint32 UDS_3;                                           //[0xF00E471C] : Debug Path User Defined Symbol 3 Register
    volatile uint32 UDS_4;                                           //[0xF00E4720] : Debug Path User Defined Symbol 4 Register
    volatile uint32 UDS_5;                                           //[0xF00E4724] : Debug Path User Defined Symbol 5 Register
    volatile uint32 UDS_6;                                           //[0xF00E4728] : Debug Path User Defined Symbol 6 Register
    volatile uint32 UDS_7;                                           //[0xF00E472C] : Debug Path User Defined Symbol 7 Register
    volatile uint32 UDS_8;                                           //[0xF00E4730] : Debug Path User Defined Symbol 8 Register
} rba_Reg_CIFDP_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_CIFDP_tst CIFDP          RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_CIFDP_CTRL_DP_EN (RW) */
#define RBA_REG_CIFDP_CTRL_DP_EN_POS                                       RBA_REG_CIFDP_UL(0)
#define RBA_REG_CIFDP_CTRL_DP_EN_LEN                                       RBA_REG_CIFDP_UL(1)

/* RBA_REG_CIFDP_CTRL_DP_SEL (RW) */
#define RBA_REG_CIFDP_CTRL_DP_SEL_POS                                      RBA_REG_CIFDP_UL(1)
#define RBA_REG_CIFDP_CTRL_DP_SEL_LEN                                      RBA_REG_CIFDP_UL(3)

/* RBA_REG_CIFDP_CTRL_RST_FNC (W) */
#define RBA_REG_CIFDP_CTRL_RST_FNC_POS                                     RBA_REG_CIFDP_UL(8)
#define RBA_REG_CIFDP_CTRL_RST_FNC_LEN                                     RBA_REG_CIFDP_UL(1)

/* RBA_REG_CIFDP_CTRL_RST_LNC (W) */
#define RBA_REG_CIFDP_CTRL_RST_LNC_POS                                     RBA_REG_CIFDP_UL(9)
#define RBA_REG_CIFDP_CTRL_RST_LNC_LEN                                     RBA_REG_CIFDP_UL(1)

/* RBA_REG_CIFDP_CTRL_RST_TSC (W) */
#define RBA_REG_CIFDP_CTRL_RST_TSC_POS                                     RBA_REG_CIFDP_UL(10)
#define RBA_REG_CIFDP_CTRL_RST_TSC_LEN                                     RBA_REG_CIFDP_UL(1)

/* RBA_REG_CIFDP_CTRL_RST_PD (W) */
#define RBA_REG_CIFDP_CTRL_RST_PD_POS                                      RBA_REG_CIFDP_UL(11)
#define RBA_REG_CIFDP_CTRL_RST_PD_LEN                                      RBA_REG_CIFDP_UL(1)

/* RBA_REG_CIFDP_CTRL_FNC_EN (RW) */
#define RBA_REG_CIFDP_CTRL_FNC_EN_POS                                      RBA_REG_CIFDP_UL(13)
#define RBA_REG_CIFDP_CTRL_FNC_EN_LEN                                      RBA_REG_CIFDP_UL(1)

/* RBA_REG_CIFDP_CTRL_LNC_EN (RW) */
#define RBA_REG_CIFDP_CTRL_LNC_EN_POS                                      RBA_REG_CIFDP_UL(14)
#define RBA_REG_CIFDP_CTRL_LNC_EN_LEN                                      RBA_REG_CIFDP_UL(1)

/* RBA_REG_CIFDP_CTRL_TSC_EN (RW) */
#define RBA_REG_CIFDP_CTRL_TSC_EN_POS                                      RBA_REG_CIFDP_UL(15)
#define RBA_REG_CIFDP_CTRL_TSC_EN_LEN                                      RBA_REG_CIFDP_UL(1)

/* RBA_REG_CIFDP_CTRL_UDS1 (RW) */
#define RBA_REG_CIFDP_CTRL_UDS1_POS                                        RBA_REG_CIFDP_UL(16)
#define RBA_REG_CIFDP_CTRL_UDS1_LEN                                        RBA_REG_CIFDP_UL(1)

/* RBA_REG_CIFDP_CTRL_UDS2 (RW) */
#define RBA_REG_CIFDP_CTRL_UDS2_POS                                        RBA_REG_CIFDP_UL(17)
#define RBA_REG_CIFDP_CTRL_UDS2_LEN                                        RBA_REG_CIFDP_UL(1)

/* RBA_REG_CIFDP_CTRL_UDS3 (RW) */
#define RBA_REG_CIFDP_CTRL_UDS3_POS                                        RBA_REG_CIFDP_UL(18)
#define RBA_REG_CIFDP_CTRL_UDS3_LEN                                        RBA_REG_CIFDP_UL(1)

/* RBA_REG_CIFDP_CTRL_UDS4 (RW) */
#define RBA_REG_CIFDP_CTRL_UDS4_POS                                        RBA_REG_CIFDP_UL(19)
#define RBA_REG_CIFDP_CTRL_UDS4_LEN                                        RBA_REG_CIFDP_UL(1)

/* RBA_REG_CIFDP_CTRL_UDS5 (RW) */
#define RBA_REG_CIFDP_CTRL_UDS5_POS                                        RBA_REG_CIFDP_UL(20)
#define RBA_REG_CIFDP_CTRL_UDS5_LEN                                        RBA_REG_CIFDP_UL(1)

/* RBA_REG_CIFDP_CTRL_UDS6 (RW) */
#define RBA_REG_CIFDP_CTRL_UDS6_POS                                        RBA_REG_CIFDP_UL(21)
#define RBA_REG_CIFDP_CTRL_UDS6_LEN                                        RBA_REG_CIFDP_UL(1)

/* RBA_REG_CIFDP_CTRL_UDS7 (RW) */
#define RBA_REG_CIFDP_CTRL_UDS7_POS                                        RBA_REG_CIFDP_UL(22)
#define RBA_REG_CIFDP_CTRL_UDS7_LEN                                        RBA_REG_CIFDP_UL(1)

/* RBA_REG_CIFDP_CTRL_UDS8 (RW) */
#define RBA_REG_CIFDP_CTRL_UDS8_POS                                        RBA_REG_CIFDP_UL(23)
#define RBA_REG_CIFDP_CTRL_UDS8_LEN                                        RBA_REG_CIFDP_UL(1)

/* RBA_REG_CIFDP_PDIV_CTRL_PDIV_VAL (RW) */
#define RBA_REG_CIFDP_PDIV_CTRL_PDIV_VAL_POS                               RBA_REG_CIFDP_UL(0)
#define RBA_REG_CIFDP_PDIV_CTRL_PDIV_VAL_LEN                               RBA_REG_CIFDP_UL(32)

/* RBA_REG_CIFDP_FLC_STAT_FNC_VAL (R) */
#define RBA_REG_CIFDP_FLC_STAT_FNC_VAL_POS                                 RBA_REG_CIFDP_UL(0)
#define RBA_REG_CIFDP_FLC_STAT_FNC_VAL_LEN                                 RBA_REG_CIFDP_UL(15)

/* RBA_REG_CIFDP_FLC_STAT_LNC_VAL (R) */
#define RBA_REG_CIFDP_FLC_STAT_LNC_VAL_POS                                 RBA_REG_CIFDP_UL(16)
#define RBA_REG_CIFDP_FLC_STAT_LNC_VAL_LEN                                 RBA_REG_CIFDP_UL(15)

/* RBA_REG_CIFDP_PDIV_STAT_PDIV_VAL (R) */
#define RBA_REG_CIFDP_PDIV_STAT_PDIV_VAL_POS                               RBA_REG_CIFDP_UL(0)
#define RBA_REG_CIFDP_PDIV_STAT_PDIV_VAL_LEN                               RBA_REG_CIFDP_UL(32)

/* RBA_REG_CIFDP_TSC_STAT_TSC_VAL (R) */
#define RBA_REG_CIFDP_TSC_STAT_TSC_VAL_POS                                 RBA_REG_CIFDP_UL(0)
#define RBA_REG_CIFDP_TSC_STAT_TSC_VAL_LEN                                 RBA_REG_CIFDP_UL(30)

/* RBA_REG_CIFDP_UDS_1_UDS (RW) */
#define RBA_REG_CIFDP_UDS_1_UDS_POS                                        RBA_REG_CIFDP_UL(0)
#define RBA_REG_CIFDP_UDS_1_UDS_LEN                                        RBA_REG_CIFDP_UL(15)

/* RBA_REG_CIFDP_UDS_2_UDS (RW) */
#define RBA_REG_CIFDP_UDS_2_UDS_POS                                        RBA_REG_CIFDP_UL(0)
#define RBA_REG_CIFDP_UDS_2_UDS_LEN                                        RBA_REG_CIFDP_UL(15)

/* RBA_REG_CIFDP_UDS_3_UDS (RW) */
#define RBA_REG_CIFDP_UDS_3_UDS_POS                                        RBA_REG_CIFDP_UL(0)
#define RBA_REG_CIFDP_UDS_3_UDS_LEN                                        RBA_REG_CIFDP_UL(15)

/* RBA_REG_CIFDP_UDS_4_UDS (RW) */
#define RBA_REG_CIFDP_UDS_4_UDS_POS                                        RBA_REG_CIFDP_UL(0)
#define RBA_REG_CIFDP_UDS_4_UDS_LEN                                        RBA_REG_CIFDP_UL(15)

/* RBA_REG_CIFDP_UDS_5_UDS (RW) */
#define RBA_REG_CIFDP_UDS_5_UDS_POS                                        RBA_REG_CIFDP_UL(0)
#define RBA_REG_CIFDP_UDS_5_UDS_LEN                                        RBA_REG_CIFDP_UL(15)

/* RBA_REG_CIFDP_UDS_6_UDS (RW) */
#define RBA_REG_CIFDP_UDS_6_UDS_POS                                        RBA_REG_CIFDP_UL(0)
#define RBA_REG_CIFDP_UDS_6_UDS_LEN                                        RBA_REG_CIFDP_UL(15)

/* RBA_REG_CIFDP_UDS_7_UDS (RW) */
#define RBA_REG_CIFDP_UDS_7_UDS_POS                                        RBA_REG_CIFDP_UL(0)
#define RBA_REG_CIFDP_UDS_7_UDS_LEN                                        RBA_REG_CIFDP_UL(15)

/* RBA_REG_CIFDP_UDS_8_UDS (RW) */
#define RBA_REG_CIFDP_UDS_8_UDS_POS                                        RBA_REG_CIFDP_UL(0)
#define RBA_REG_CIFDP_UDS_8_UDS_LEN                                        RBA_REG_CIFDP_UL(15)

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
