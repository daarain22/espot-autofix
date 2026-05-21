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

 #ifndef RBA_DMAMUX_JDP_DEV4_C2_H
 #define RBA_DMAMUX_JDP_DEV4_C2_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_DMAMUX_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module DMAMUX on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint8 CHCONFIG[16];                                     //[0xFFF6CC00...0xFFF6CC0E] : Channel Configuration register
    volatile uint32 RESERVED0[124];
} rba_Reg_DMAMUX_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */

extern rba_Reg_DMAMUX_tst DMAMUX_3      RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_DMAMUX_tst DMAMUX_0      RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_DMAMUX_tst DMAMUX_7      RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_DMAMUX_tst DMAMUX_5      RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_DMAMUX_tst DMAMUX_2      RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_DMAMUX_tst DMAMUX_4      RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_DMAMUX_tst DMAMUX_8      RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_DMAMUX_tst DMAMUX_9      RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_DMAMUX_tst DMAMUX_6      RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_DMAMUX_tst DMAMUX_1      RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_DMAMUX_tst DMAMUX[10]    RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_DMAMUX_CHCONFIGx_SOURCE (RW) */
#define RBA_REG_DMAMUX_CHCONFIGx_SOURCE_POS                                RBA_REG_DMAMUX_UL(0)
#define RBA_REG_DMAMUX_CHCONFIGx_SOURCE_LEN                                RBA_REG_DMAMUX_UL(6)

/* RBA_REG_DMAMUX_CHCONFIGx_TRIG (RW) */
#define RBA_REG_DMAMUX_CHCONFIGx_TRIG_POS                                  RBA_REG_DMAMUX_UL(6)
#define RBA_REG_DMAMUX_CHCONFIGx_TRIG_LEN                                  RBA_REG_DMAMUX_UL(1)

/* RBA_REG_DMAMUX_CHCONFIGx_ENBL (RW) */
#define RBA_REG_DMAMUX_CHCONFIGx_ENBL_POS                                  RBA_REG_DMAMUX_UL(7)
#define RBA_REG_DMAMUX_CHCONFIGx_ENBL_LEN                                  RBA_REG_DMAMUX_UL(1)

/* RBA_REG_DMAMUX_3_CHCONFIGx_SOURCE (RW) */
#define RBA_REG_DMAMUX_3_CHCONFIGx_SOURCE_POS                              RBA_REG_DMAMUX_UL(0)
#define RBA_REG_DMAMUX_3_CHCONFIGx_SOURCE_LEN                              RBA_REG_DMAMUX_UL(6)

/* RBA_REG_DMAMUX_3_CHCONFIGx_TRIG (RW) */
#define RBA_REG_DMAMUX_3_CHCONFIGx_TRIG_POS                                RBA_REG_DMAMUX_UL(6)
#define RBA_REG_DMAMUX_3_CHCONFIGx_TRIG_LEN                                RBA_REG_DMAMUX_UL(1)

/* RBA_REG_DMAMUX_3_CHCONFIGx_ENBL (RW) */
#define RBA_REG_DMAMUX_3_CHCONFIGx_ENBL_POS                                RBA_REG_DMAMUX_UL(7)
#define RBA_REG_DMAMUX_3_CHCONFIGx_ENBL_LEN                                RBA_REG_DMAMUX_UL(1)

/* RBA_REG_DMAMUX_0_CHCONFIGx_SOURCE (RW) */
#define RBA_REG_DMAMUX_0_CHCONFIGx_SOURCE_POS                              RBA_REG_DMAMUX_UL(0)
#define RBA_REG_DMAMUX_0_CHCONFIGx_SOURCE_LEN                              RBA_REG_DMAMUX_UL(6)

/* RBA_REG_DMAMUX_0_CHCONFIGx_TRIG (RW) */
#define RBA_REG_DMAMUX_0_CHCONFIGx_TRIG_POS                                RBA_REG_DMAMUX_UL(6)
#define RBA_REG_DMAMUX_0_CHCONFIGx_TRIG_LEN                                RBA_REG_DMAMUX_UL(1)

/* RBA_REG_DMAMUX_0_CHCONFIGx_ENBL (RW) */
#define RBA_REG_DMAMUX_0_CHCONFIGx_ENBL_POS                                RBA_REG_DMAMUX_UL(7)
#define RBA_REG_DMAMUX_0_CHCONFIGx_ENBL_LEN                                RBA_REG_DMAMUX_UL(1)

/* RBA_REG_DMAMUX_7_CHCONFIGx_SOURCE (RW) */
#define RBA_REG_DMAMUX_7_CHCONFIGx_SOURCE_POS                              RBA_REG_DMAMUX_UL(0)
#define RBA_REG_DMAMUX_7_CHCONFIGx_SOURCE_LEN                              RBA_REG_DMAMUX_UL(6)

/* RBA_REG_DMAMUX_7_CHCONFIGx_TRIG (RW) */
#define RBA_REG_DMAMUX_7_CHCONFIGx_TRIG_POS                                RBA_REG_DMAMUX_UL(6)
#define RBA_REG_DMAMUX_7_CHCONFIGx_TRIG_LEN                                RBA_REG_DMAMUX_UL(1)

/* RBA_REG_DMAMUX_7_CHCONFIGx_ENBL (RW) */
#define RBA_REG_DMAMUX_7_CHCONFIGx_ENBL_POS                                RBA_REG_DMAMUX_UL(7)
#define RBA_REG_DMAMUX_7_CHCONFIGx_ENBL_LEN                                RBA_REG_DMAMUX_UL(1)

/* RBA_REG_DMAMUX_5_CHCONFIGx_SOURCE (RW) */
#define RBA_REG_DMAMUX_5_CHCONFIGx_SOURCE_POS                              RBA_REG_DMAMUX_UL(0)
#define RBA_REG_DMAMUX_5_CHCONFIGx_SOURCE_LEN                              RBA_REG_DMAMUX_UL(6)

/* RBA_REG_DMAMUX_5_CHCONFIGx_TRIG (RW) */
#define RBA_REG_DMAMUX_5_CHCONFIGx_TRIG_POS                                RBA_REG_DMAMUX_UL(6)
#define RBA_REG_DMAMUX_5_CHCONFIGx_TRIG_LEN                                RBA_REG_DMAMUX_UL(1)

/* RBA_REG_DMAMUX_5_CHCONFIGx_ENBL (RW) */
#define RBA_REG_DMAMUX_5_CHCONFIGx_ENBL_POS                                RBA_REG_DMAMUX_UL(7)
#define RBA_REG_DMAMUX_5_CHCONFIGx_ENBL_LEN                                RBA_REG_DMAMUX_UL(1)

/* RBA_REG_DMAMUX_2_CHCONFIGx_SOURCE (RW) */
#define RBA_REG_DMAMUX_2_CHCONFIGx_SOURCE_POS                              RBA_REG_DMAMUX_UL(0)
#define RBA_REG_DMAMUX_2_CHCONFIGx_SOURCE_LEN                              RBA_REG_DMAMUX_UL(6)

/* RBA_REG_DMAMUX_2_CHCONFIGx_TRIG (RW) */
#define RBA_REG_DMAMUX_2_CHCONFIGx_TRIG_POS                                RBA_REG_DMAMUX_UL(6)
#define RBA_REG_DMAMUX_2_CHCONFIGx_TRIG_LEN                                RBA_REG_DMAMUX_UL(1)

/* RBA_REG_DMAMUX_2_CHCONFIGx_ENBL (RW) */
#define RBA_REG_DMAMUX_2_CHCONFIGx_ENBL_POS                                RBA_REG_DMAMUX_UL(7)
#define RBA_REG_DMAMUX_2_CHCONFIGx_ENBL_LEN                                RBA_REG_DMAMUX_UL(1)

/* RBA_REG_DMAMUX_4_CHCONFIGx_SOURCE (RW) */
#define RBA_REG_DMAMUX_4_CHCONFIGx_SOURCE_POS                              RBA_REG_DMAMUX_UL(0)
#define RBA_REG_DMAMUX_4_CHCONFIGx_SOURCE_LEN                              RBA_REG_DMAMUX_UL(6)

/* RBA_REG_DMAMUX_4_CHCONFIGx_TRIG (RW) */
#define RBA_REG_DMAMUX_4_CHCONFIGx_TRIG_POS                                RBA_REG_DMAMUX_UL(6)
#define RBA_REG_DMAMUX_4_CHCONFIGx_TRIG_LEN                                RBA_REG_DMAMUX_UL(1)

/* RBA_REG_DMAMUX_4_CHCONFIGx_ENBL (RW) */
#define RBA_REG_DMAMUX_4_CHCONFIGx_ENBL_POS                                RBA_REG_DMAMUX_UL(7)
#define RBA_REG_DMAMUX_4_CHCONFIGx_ENBL_LEN                                RBA_REG_DMAMUX_UL(1)

/* RBA_REG_DMAMUX_8_CHCONFIGx_SOURCE (RW) */
#define RBA_REG_DMAMUX_8_CHCONFIGx_SOURCE_POS                              RBA_REG_DMAMUX_UL(0)
#define RBA_REG_DMAMUX_8_CHCONFIGx_SOURCE_LEN                              RBA_REG_DMAMUX_UL(6)

/* RBA_REG_DMAMUX_8_CHCONFIGx_TRIG (RW) */
#define RBA_REG_DMAMUX_8_CHCONFIGx_TRIG_POS                                RBA_REG_DMAMUX_UL(6)
#define RBA_REG_DMAMUX_8_CHCONFIGx_TRIG_LEN                                RBA_REG_DMAMUX_UL(1)

/* RBA_REG_DMAMUX_8_CHCONFIGx_ENBL (RW) */
#define RBA_REG_DMAMUX_8_CHCONFIGx_ENBL_POS                                RBA_REG_DMAMUX_UL(7)
#define RBA_REG_DMAMUX_8_CHCONFIGx_ENBL_LEN                                RBA_REG_DMAMUX_UL(1)

/* RBA_REG_DMAMUX_9_CHCONFIGx_SOURCE (RW) */
#define RBA_REG_DMAMUX_9_CHCONFIGx_SOURCE_POS                              RBA_REG_DMAMUX_UL(0)
#define RBA_REG_DMAMUX_9_CHCONFIGx_SOURCE_LEN                              RBA_REG_DMAMUX_UL(6)

/* RBA_REG_DMAMUX_9_CHCONFIGx_TRIG (RW) */
#define RBA_REG_DMAMUX_9_CHCONFIGx_TRIG_POS                                RBA_REG_DMAMUX_UL(6)
#define RBA_REG_DMAMUX_9_CHCONFIGx_TRIG_LEN                                RBA_REG_DMAMUX_UL(1)

/* RBA_REG_DMAMUX_9_CHCONFIGx_ENBL (RW) */
#define RBA_REG_DMAMUX_9_CHCONFIGx_ENBL_POS                                RBA_REG_DMAMUX_UL(7)
#define RBA_REG_DMAMUX_9_CHCONFIGx_ENBL_LEN                                RBA_REG_DMAMUX_UL(1)

/* RBA_REG_DMAMUX_6_CHCONFIGx_SOURCE (RW) */
#define RBA_REG_DMAMUX_6_CHCONFIGx_SOURCE_POS                              RBA_REG_DMAMUX_UL(0)
#define RBA_REG_DMAMUX_6_CHCONFIGx_SOURCE_LEN                              RBA_REG_DMAMUX_UL(6)

/* RBA_REG_DMAMUX_6_CHCONFIGx_TRIG (RW) */
#define RBA_REG_DMAMUX_6_CHCONFIGx_TRIG_POS                                RBA_REG_DMAMUX_UL(6)
#define RBA_REG_DMAMUX_6_CHCONFIGx_TRIG_LEN                                RBA_REG_DMAMUX_UL(1)

/* RBA_REG_DMAMUX_6_CHCONFIGx_ENBL (RW) */
#define RBA_REG_DMAMUX_6_CHCONFIGx_ENBL_POS                                RBA_REG_DMAMUX_UL(7)
#define RBA_REG_DMAMUX_6_CHCONFIGx_ENBL_LEN                                RBA_REG_DMAMUX_UL(1)

/* RBA_REG_DMAMUX_1_CHCONFIGx_SOURCE (RW) */
#define RBA_REG_DMAMUX_1_CHCONFIGx_SOURCE_POS                              RBA_REG_DMAMUX_UL(0)
#define RBA_REG_DMAMUX_1_CHCONFIGx_SOURCE_LEN                              RBA_REG_DMAMUX_UL(6)

/* RBA_REG_DMAMUX_1_CHCONFIGx_TRIG (RW) */
#define RBA_REG_DMAMUX_1_CHCONFIGx_TRIG_POS                                RBA_REG_DMAMUX_UL(6)
#define RBA_REG_DMAMUX_1_CHCONFIGx_TRIG_LEN                                RBA_REG_DMAMUX_UL(1)

/* RBA_REG_DMAMUX_1_CHCONFIGx_ENBL (RW) */
#define RBA_REG_DMAMUX_1_CHCONFIGx_ENBL_POS                                RBA_REG_DMAMUX_UL(7)
#define RBA_REG_DMAMUX_1_CHCONFIGx_ENBL_LEN                                RBA_REG_DMAMUX_UL(1)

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
