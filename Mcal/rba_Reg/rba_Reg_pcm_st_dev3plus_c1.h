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

#ifndef RBA_PCM_ST_DEV3PLUS_C1_H
#define RBA_PCM_ST_DEV3PLUS_C1_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_PCM_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module PCM on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 FBOMCR;                                          //[0xFC028000] : FEC Burst Optimization Master Control Register
    volatile uint32 IAHB_BE1;                                        //[0xFC028004] : IAHB Burst Enable 1 Register
    volatile uint32 IAHB_BE2;                                        //[0xFC028008] : IAHB Burst Enable 2 Register
} rba_Reg_PCM_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_PCM_tst PCM              RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_PCM_FBOMCR_FXSBE (RW) */
#define RBA_REG_PCM_FBOMCR_FXSBE_POS                                       RBA_REG_PCM_UL(0)
#define RBA_REG_PCM_FBOMCR_FXSBE_LEN                                       RBA_REG_PCM_UL(8)

/* RBA_REG_PCM_FBOMCR_RBEN (RW) */
#define RBA_REG_PCM_FBOMCR_RBEN_POS                                        RBA_REG_PCM_UL(8)
#define RBA_REG_PCM_FBOMCR_RBEN_LEN                                        RBA_REG_PCM_UL(1)

/* RBA_REG_PCM_FBOMCR_WBEN (RW) */
#define RBA_REG_PCM_FBOMCR_WBEN_POS                                        RBA_REG_PCM_UL(9)
#define RBA_REG_PCM_FBOMCR_WBEN_LEN                                        RBA_REG_PCM_UL(1)

/* RBA_REG_PCM_FBOMCR_ACCERR (RW) */
#define RBA_REG_PCM_FBOMCR_ACCERR_POS                                      RBA_REG_PCM_UL(10)
#define RBA_REG_PCM_FBOMCR_ACCERR_LEN                                      RBA_REG_PCM_UL(1)

/* RBA_REG_PCM_IAHB_BE1_BWE_M3 (RW) */
#define RBA_REG_PCM_IAHB_BE1_BWE_M3_POS                                    RBA_REG_PCM_UL(0)
#define RBA_REG_PCM_IAHB_BE1_BWE_M3_LEN                                    RBA_REG_PCM_UL(1)

/* RBA_REG_PCM_IAHB_BE1_BRE_M3 (RW) */
#define RBA_REG_PCM_IAHB_BE1_BRE_M3_POS                                    RBA_REG_PCM_UL(1)
#define RBA_REG_PCM_IAHB_BE1_BRE_M3_LEN                                    RBA_REG_PCM_UL(1)

/* RBA_REG_PCM_IAHB_BE1_PRE_M3 (RW) */
#define RBA_REG_PCM_IAHB_BE1_PRE_M3_POS                                    RBA_REG_PCM_UL(2)
#define RBA_REG_PCM_IAHB_BE1_PRE_M3_LEN                                    RBA_REG_PCM_UL(1)

/* RBA_REG_PCM_IAHB_BE1_BWE_S0 (RW) */
#define RBA_REG_PCM_IAHB_BE1_BWE_S0_POS                                    RBA_REG_PCM_UL(8)
#define RBA_REG_PCM_IAHB_BE1_BWE_S0_LEN                                    RBA_REG_PCM_UL(1)

/* RBA_REG_PCM_IAHB_BE1_BRE_S0 (RW) */
#define RBA_REG_PCM_IAHB_BE1_BRE_S0_POS                                    RBA_REG_PCM_UL(9)
#define RBA_REG_PCM_IAHB_BE1_BRE_S0_LEN                                    RBA_REG_PCM_UL(1)

/* RBA_REG_PCM_IAHB_BE1_PRE_S0 (RW) */
#define RBA_REG_PCM_IAHB_BE1_PRE_S0_POS                                    RBA_REG_PCM_UL(10)
#define RBA_REG_PCM_IAHB_BE1_PRE_S0_LEN                                    RBA_REG_PCM_UL(1)

/* RBA_REG_PCM_IAHB_BE1_BWE_DMA (RW) */
#define RBA_REG_PCM_IAHB_BE1_BWE_DMA_POS                                   RBA_REG_PCM_UL(16)
#define RBA_REG_PCM_IAHB_BE1_BWE_DMA_LEN                                   RBA_REG_PCM_UL(1)

/* RBA_REG_PCM_IAHB_BE1_BRE_DMA (RW) */
#define RBA_REG_PCM_IAHB_BE1_BRE_DMA_POS                                   RBA_REG_PCM_UL(17)
#define RBA_REG_PCM_IAHB_BE1_BRE_DMA_LEN                                   RBA_REG_PCM_UL(1)

/* RBA_REG_PCM_IAHB_BE1_PRE_DMA (RW) */
#define RBA_REG_PCM_IAHB_BE1_PRE_DMA_POS                                   RBA_REG_PCM_UL(18)
#define RBA_REG_PCM_IAHB_BE1_PRE_DMA_LEN                                   RBA_REG_PCM_UL(1)

/* RBA_REG_PCM_IAHB_BE1_RSV (RW) */
#define RBA_REG_PCM_IAHB_BE1_RSV_POS                                       RBA_REG_PCM_UL(24)
#define RBA_REG_PCM_IAHB_BE1_RSV_LEN                                       RBA_REG_PCM_UL(3)

/* RBA_REG_PCM_IAHB_BE2_BWE_FEC (RW) */
#define RBA_REG_PCM_IAHB_BE2_BWE_FEC_POS                                   RBA_REG_PCM_UL(0)
#define RBA_REG_PCM_IAHB_BE2_BWE_FEC_LEN                                   RBA_REG_PCM_UL(1)

/* RBA_REG_PCM_IAHB_BE2_BRE_FEC (RW) */
#define RBA_REG_PCM_IAHB_BE2_BRE_FEC_POS                                   RBA_REG_PCM_UL(1)
#define RBA_REG_PCM_IAHB_BE2_BRE_FEC_LEN                                   RBA_REG_PCM_UL(1)

/* RBA_REG_PCM_IAHB_BE2_PRE_FEC (RW) */
#define RBA_REG_PCM_IAHB_BE2_PRE_FEC_POS                                   RBA_REG_PCM_UL(2)
#define RBA_REG_PCM_IAHB_BE2_PRE_FEC_LEN                                   RBA_REG_PCM_UL(1)

/* RBA_REG_PCM_IAHB_BE2_BWE_FLEXRAY (RW) */
#define RBA_REG_PCM_IAHB_BE2_BWE_FLEXRAY_POS                               RBA_REG_PCM_UL(8)
#define RBA_REG_PCM_IAHB_BE2_BWE_FLEXRAY_LEN                               RBA_REG_PCM_UL(1)

/* RBA_REG_PCM_IAHB_BE2_BRE_FLEXRAY (RW) */
#define RBA_REG_PCM_IAHB_BE2_BRE_FLEXRAY_POS                               RBA_REG_PCM_UL(9)
#define RBA_REG_PCM_IAHB_BE2_BRE_FLEXRAY_LEN                               RBA_REG_PCM_UL(1)

/* RBA_REG_PCM_IAHB_BE2_PRE_FLEXRAY (RW) */
#define RBA_REG_PCM_IAHB_BE2_PRE_FLEXRAY_POS                               RBA_REG_PCM_UL(10)
#define RBA_REG_PCM_IAHB_BE2_PRE_FLEXRAY_LEN                               RBA_REG_PCM_UL(1)

/* RBA_REG_PCM_IAHB_BE2_BWE_SIPI (RW) */
#define RBA_REG_PCM_IAHB_BE2_BWE_SIPI_POS                                  RBA_REG_PCM_UL(16)
#define RBA_REG_PCM_IAHB_BE2_BWE_SIPI_LEN                                  RBA_REG_PCM_UL(1)

/* RBA_REG_PCM_IAHB_BE2_BRE_SIPI (RW) */
#define RBA_REG_PCM_IAHB_BE2_BRE_SIPI_POS                                  RBA_REG_PCM_UL(17)
#define RBA_REG_PCM_IAHB_BE2_BRE_SIPI_LEN                                  RBA_REG_PCM_UL(1)

/* RBA_REG_PCM_IAHB_BE2_PRE_SIPI (RW) */
#define RBA_REG_PCM_IAHB_BE2_PRE_SIPI_POS                                  RBA_REG_PCM_UL(18)
#define RBA_REG_PCM_IAHB_BE2_PRE_SIPI_LEN                                  RBA_REG_PCM_UL(1)

/* RBA_REG_PCM_IAHB_BE2_RSV (RW) */
#define RBA_REG_PCM_IAHB_BE2_RSV_POS                                       RBA_REG_PCM_UL(24)
#define RBA_REG_PCM_IAHB_BE2_RSV_LEN                                       RBA_REG_PCM_UL(3)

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
