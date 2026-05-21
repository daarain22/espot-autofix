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

 #ifndef RBA_CIF_IFX_DEV4B_H
 #define RBA_CIF_IFX_DEV4B_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_CIF_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module CIF on tc29x
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

 typedef struct
{
    volatile uint32 CCL;                                             //[0xF00E2000] : Clock Control Register
    volatile uint32 RESERVED0[1];                                    //[0xF00E2004...0xF00E2007] : reserved space
    volatile uint32 ID;                                              //[0xF00E2008] : CIF Revision Identification Register
    volatile uint32 RESERVED1[1];                                    //[0xF00E200C...0xF00E200F] : reserved space
    volatile uint32 ICCL;                                            //[0xF00E2010] : CIF Internal Clock Control Register
    volatile uint32 IRCL;                                            //[0xF00E2014] : CIF Internal Reset Control Register
    volatile uint32 DPCL;                                            //[0xF00E2018] : CIF Data Path Control Register
} rba_Reg_CIF_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_CIF_tst CIF              RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_CIF_CCL_CIF_CCLDISS (R) */
#define RBA_REG_CIF_CCL_CIF_CCLDISS_POS                                    RBA_REG_CIF_UL(1)
#define RBA_REG_CIF_CCL_CIF_CCLDISS_LEN                                    RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_CCL_CIF_CCLFDIS (RW) */
#define RBA_REG_CIF_CCL_CIF_CCLFDIS_POS                                    RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_CCL_CIF_CCLFDIS_LEN                                    RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ID_MODREV (R) */
#define RBA_REG_CIF_ID_MODREV_POS                                          RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_ID_MODREV_LEN                                          RBA_REG_CIF_UL(8)

/* RBA_REG_CIF_ID_MODTYPE (R) */
#define RBA_REG_CIF_ID_MODTYPE_POS                                         RBA_REG_CIF_UL(8)
#define RBA_REG_CIF_ID_MODTYPE_LEN                                         RBA_REG_CIF_UL(8)

/* RBA_REG_CIF_ID_MODNUM (R) */
#define RBA_REG_CIF_ID_MODNUM_POS                                          RBA_REG_CIF_UL(16)
#define RBA_REG_CIF_ID_MODNUM_LEN                                          RBA_REG_CIF_UL(16)

/* RBA_REG_CIF_ICCL_CIF_ISP_CLK_ENABLE (RW) */
#define RBA_REG_CIF_ICCL_CIF_ISP_CLK_ENABLE_POS                            RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_ICCL_CIF_ISP_CLK_ENABLE_LEN                            RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ICCL_CIF_JPEG_CLK_ENABLE (RW) */
#define RBA_REG_CIF_ICCL_CIF_JPEG_CLK_ENABLE_POS                           RBA_REG_CIF_UL(5)
#define RBA_REG_CIF_ICCL_CIF_JPEG_CLK_ENABLE_LEN                           RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ICCL_CIF_MI_CLK_ENABLE (RW) */
#define RBA_REG_CIF_ICCL_CIF_MI_CLK_ENABLE_POS                             RBA_REG_CIF_UL(6)
#define RBA_REG_CIF_ICCL_CIF_MI_CLK_ENABLE_LEN                             RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ICCL_CIF_WATCHDOG_CLK_ENABLE (RW) */
#define RBA_REG_CIF_ICCL_CIF_WATCHDOG_CLK_ENABLE_POS                       RBA_REG_CIF_UL(16)
#define RBA_REG_CIF_ICCL_CIF_WATCHDOG_CLK_ENABLE_LEN                       RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ICCL_CIF_LIN_DSCALER_CLK_ENABLE (RW) */
#define RBA_REG_CIF_ICCL_CIF_LIN_DSCALER_CLK_ENABLE_POS                    RBA_REG_CIF_UL(17)
#define RBA_REG_CIF_ICCL_CIF_LIN_DSCALER_CLK_ENABLE_LEN                    RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ICCL_CIF_EXTRA_PATHS_CLK_ENABLE (RW) */
#define RBA_REG_CIF_ICCL_CIF_EXTRA_PATHS_CLK_ENABLE_POS                    RBA_REG_CIF_UL(18)
#define RBA_REG_CIF_ICCL_CIF_EXTRA_PATHS_CLK_ENABLE_LEN                    RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_ICCL_CIF_DEBUG_PATH_CLK_EN (RW) */
#define RBA_REG_CIF_ICCL_CIF_DEBUG_PATH_CLK_EN_POS                         RBA_REG_CIF_UL(19)
#define RBA_REG_CIF_ICCL_CIF_DEBUG_PATH_CLK_EN_LEN                         RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_IRCL_CIF_ISP_SOFT_RST (RW) */
#define RBA_REG_CIF_IRCL_CIF_ISP_SOFT_RST_POS                              RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_IRCL_CIF_ISP_SOFT_RST_LEN                              RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_IRCL_CIF_YCS_SOFT_RST (RW) */
#define RBA_REG_CIF_IRCL_CIF_YCS_SOFT_RST_POS                              RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_IRCL_CIF_YCS_SOFT_RST_LEN                              RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_IRCL_CIF_JPEG_SOFT_RST (RW) */
#define RBA_REG_CIF_IRCL_CIF_JPEG_SOFT_RST_POS                             RBA_REG_CIF_UL(5)
#define RBA_REG_CIF_IRCL_CIF_JPEG_SOFT_RST_LEN                             RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_IRCL_CIF_MI_SOFT_RST (RW) */
#define RBA_REG_CIF_IRCL_CIF_MI_SOFT_RST_POS                               RBA_REG_CIF_UL(6)
#define RBA_REG_CIF_IRCL_CIF_MI_SOFT_RST_LEN                               RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_IRCL_CIF_GLOBAL_RST (RW) */
#define RBA_REG_CIF_IRCL_CIF_GLOBAL_RST_POS                                RBA_REG_CIF_UL(7)
#define RBA_REG_CIF_IRCL_CIF_GLOBAL_RST_LEN                                RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_IRCL_CIF_WATCHDOG_RST (RW) */
#define RBA_REG_CIF_IRCL_CIF_WATCHDOG_RST_POS                              RBA_REG_CIF_UL(16)
#define RBA_REG_CIF_IRCL_CIF_WATCHDOG_RST_LEN                              RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_IRCL_CIF_LIN_DSCALER_RST (RW) */
#define RBA_REG_CIF_IRCL_CIF_LIN_DSCALER_RST_POS                           RBA_REG_CIF_UL(17)
#define RBA_REG_CIF_IRCL_CIF_LIN_DSCALER_RST_LEN                           RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_IRCL_CIF_EXTRA_PATHS_RST (RW) */
#define RBA_REG_CIF_IRCL_CIF_EXTRA_PATHS_RST_POS                           RBA_REG_CIF_UL(18)
#define RBA_REG_CIF_IRCL_CIF_EXTRA_PATHS_RST_LEN                           RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_IRCL_CIF_DEBUG_PATH_RST (RW) */
#define RBA_REG_CIF_IRCL_CIF_DEBUG_PATH_RST_POS                            RBA_REG_CIF_UL(19)
#define RBA_REG_CIF_IRCL_CIF_DEBUG_PATH_RST_LEN                            RBA_REG_CIF_UL(1)

/* RBA_REG_CIF_DPCL_CIF_MP_MUX (RW) */
#define RBA_REG_CIF_DPCL_CIF_MP_MUX_POS                                    RBA_REG_CIF_UL(0)
#define RBA_REG_CIF_DPCL_CIF_MP_MUX_LEN                                    RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_DPCL_CIF_CHAN_MODE (RW) */
#define RBA_REG_CIF_DPCL_CIF_CHAN_MODE_POS                                 RBA_REG_CIF_UL(2)
#define RBA_REG_CIF_DPCL_CIF_CHAN_MODE_LEN                                 RBA_REG_CIF_UL(2)

/* RBA_REG_CIF_DPCL_IF_SELECT (RW) */
#define RBA_REG_CIF_DPCL_IF_SELECT_POS                                     RBA_REG_CIF_UL(8)
#define RBA_REG_CIF_DPCL_IF_SELECT_LEN                                     RBA_REG_CIF_UL(2)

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
