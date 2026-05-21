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

 #ifndef RBA_CPU0_SPROT_IFX_DEV4B_H
 #define RBA_CPU0_SPROT_IFX_DEV4B_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_SPROT_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module CPU0_SPROT on TC29x
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 RGNLA;                                           //[0xF880E000] : CPU0 Safety Protection Region Lower Address Register
    volatile uint32 RGNUA;                                           //[0xF880E004] : CPU0 Safety protection Region Upper Address Register
    volatile uint32 RGNACCENA;                                       //[0xF880E008] : CPU0 Safety Protection Region Access Enable Register A
    volatile uint32 RGNACCENB;                                       //[0xF880E00C] : CPU0 Safety Protection Region Access Enable Register B
} rba_Reg_SPROT_Unit_tst;

typedef struct
{
    rba_Reg_SPROT_Unit_tst         SPR[8];
    volatile uint32 RESERVED0[32];                                   //[0xF880E080...0xF880E0FF] : reserved space
    volatile uint32 ACCENA;                                          //[0xF880E100] : CPU0 Safety Protection Register Access Enable Register A
    volatile uint32 ACCENB;                                          //[0xF880E104] : CPU0 Safety Protection Region Access Enable Register B
} rba_Reg_SPROT_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_SPROT_tst SPROT0         RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_SPROT_tst SPROT1         RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_SPROT_tst SPROT2         RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_SPROT_RGNLAx_ADDR (RW) */
#define RBA_REG_SPROT_RGNLAx_ADDR_POS                                      RBA_REG_SPROT_UL(5)
#define RBA_REG_SPROT_RGNLAx_ADDR_LEN                                      RBA_REG_SPROT_UL(27)

/* RBA_REG_SPROT_RGNUAx_ADDR (RW) */
#define RBA_REG_SPROT_RGNUAx_ADDR_POS                                      RBA_REG_SPROT_UL(5)
#define RBA_REG_SPROT_RGNUAx_ADDR_LEN                                      RBA_REG_SPROT_UL(27)

/* RBA_REG_SPROT_RGNACCENAx_EN (RW) */
#define RBA_REG_SPROT_RGNACCENAx_EN_POS                                    RBA_REG_SPROT_UL(0)
#define RBA_REG_SPROT_RGNACCENAx_EN_LEN                                    RBA_REG_SPROT_UL(32)

/* RBA_REG_SPROT_ACCENA_EN (RW) */
#define RBA_REG_SPROT_ACCENA_EN_POS                                        RBA_REG_SPROT_UL(0)
#define RBA_REG_SPROT_ACCENA_EN_LEN                                        RBA_REG_SPROT_UL(32)

/* RBA_REG_SPROT0_RGNLAx_ADDR (rw) */
#define RBA_REG_SPROT0_RGNLAx_ADDR_POS                                     RBA_REG_SPROT_UL(5)
#define RBA_REG_SPROT0_RGNLAx_ADDR_LEN                                     RBA_REG_SPROT_UL(27)

/* RBA_REG_SPROT0_RGNUAx_ADDR (rw) */
#define RBA_REG_SPROT0_RGNUAx_ADDR_POS                                     RBA_REG_SPROT_UL(5)
#define RBA_REG_SPROT0_RGNUAx_ADDR_LEN                                     RBA_REG_SPROT_UL(27)

/* RBA_REG_SPROT0_RGNACCENAx_EN (rw) */
#define RBA_REG_SPROT0_RGNACCENAx_EN_POS                                   RBA_REG_SPROT_UL(0)
#define RBA_REG_SPROT0_RGNACCENAx_EN_LEN                                   RBA_REG_SPROT_UL(32)

/* RBA_REG_SPROT0_ACCENA_EN (rw) */
#define RBA_REG_SPROT0_ACCENA_EN_POS                                       RBA_REG_SPROT_UL(0)
#define RBA_REG_SPROT0_ACCENA_EN_LEN                                       RBA_REG_SPROT_UL(32)

/* RBA_REG_SPROT1_RGNLAx_ADDR (rw) */
#define RBA_REG_SPROT1_RGNLAx_ADDR_POS                                     RBA_REG_SPROT_UL(5)
#define RBA_REG_SPROT1_RGNLAx_ADDR_LEN                                     RBA_REG_SPROT_UL(27)

/* RBA_REG_SPROT1_RGNUAx_ADDR (rw) */
#define RBA_REG_SPROT1_RGNUAx_ADDR_POS                                     RBA_REG_SPROT_UL(5)
#define RBA_REG_SPROT1_RGNUAx_ADDR_LEN                                     RBA_REG_SPROT_UL(27)

/* RBA_REG_SPROT1_RGNACCENAx_EN (rw) */
#define RBA_REG_SPROT1_RGNACCENAx_EN_POS                                   RBA_REG_SPROT_UL(0)
#define RBA_REG_SPROT1_RGNACCENAx_EN_LEN                                   RBA_REG_SPROT_UL(32)

/* RBA_REG_SPROT1_ACCENA_EN (rw) */
#define RBA_REG_SPROT1_ACCENA_EN_POS                                       RBA_REG_SPROT_UL(0)
#define RBA_REG_SPROT1_ACCENA_EN_LEN                                       RBA_REG_SPROT_UL(32)

/* RBA_REG_SPROT2_RGNLAx_ADDR (rw) */
#define RBA_REG_SPROT2_RGNLAx_ADDR_POS                                     RBA_REG_SPROT_UL(5)
#define RBA_REG_SPROT2_RGNLAx_ADDR_LEN                                     RBA_REG_SPROT_UL(27)

/* RBA_REG_SPROT2_RGNUAx_ADDR (rw) */
#define RBA_REG_SPROT2_RGNUAx_ADDR_POS                                     RBA_REG_SPROT_UL(5)
#define RBA_REG_SPROT2_RGNUAx_ADDR_LEN                                     RBA_REG_SPROT_UL(27)

/* RBA_REG_SPROT2_RGNACCENAx_EN (rw) */
#define RBA_REG_SPROT2_RGNACCENAx_EN_POS                                   RBA_REG_SPROT_UL(0)
#define RBA_REG_SPROT2_RGNACCENAx_EN_LEN                                   RBA_REG_SPROT_UL(32)

/* RBA_REG_SPROT2_ACCENA_EN (rw) */
#define RBA_REG_SPROT2_ACCENA_EN_POS                                       RBA_REG_SPROT_UL(0)
#define RBA_REG_SPROT2_ACCENA_EN_LEN                                       RBA_REG_SPROT_UL(32)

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
