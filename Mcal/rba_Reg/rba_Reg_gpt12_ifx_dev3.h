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

#ifndef RBA_GPT12_IFX_DEV3_H
#define RBA_GPT12_IFX_DEV3_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_GPT12_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module GPT12 on TC27xA
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 CLC;                                             //[0xF0002F00] : Clock Control Register
    volatile uint32 PISEL;                                           //[0xF0002F04] : Port Input Select Register
    volatile uint32 ID;                                              //[0xF0002F08] : Identification Register
    volatile uint32 RESERVED0[1];                                    //[0xF0002F0C...0xF0002F0F] : reserved space
    volatile uint32 T2CON;                                           //[0xF0002F10] : Timer T2 Control Register
    volatile uint32 T3CON;                                           //[0xF0002F14] : Timer T3 Control Register
    volatile uint32 T4CON;                                           //[0xF0002F18] : Timer T4 Control Register
    volatile uint32 T5CON;                                           //[0xF0002F1C] : Timer T5 Control Register
    volatile uint32 T6CON;                                           //[0xF0002F20] : Timer T6 Control Register
    volatile uint32 RESERVED1[3];                                    //[0xF0002F24...0xF0002F2F] : reserved space
    volatile uint32 CAPREL;                                          //[0xF0002F30] : Capture and Reload Register
    volatile uint32 T2;                                              //[0xF0002F34] : Timer T2 Register
    volatile uint32 T3;                                              //[0xF0002F38] : Timer T3 Register
    volatile uint32 T4;                                              //[0xF0002F3C] : Timer T4 Register
    volatile uint32 T5;                                              //[0xF0002F40] : Timer T5 Register
    volatile uint32 T6;                                              //[0xF0002F44] : Timer T6 Register
    volatile uint32 RESERVED2[40];                                   //[0xF0002F48...0xF0002FE7] : reserved space
    volatile uint32 OCS;                                             //[0xF0002FE8] : OCDS Control and Status Register
    volatile uint32 KRSTCLR;                                         //[0xF0002FEC] : Kernel Reset Status Clear Register
    volatile uint32 KRST1;                                           //[0xF0002FF0] : Kernel Reset Register 1
    volatile uint32 KRST0;                                           //[0xF0002FF4] : Kernel Reset Register 0
    volatile uint32 ACCEN1;                                          //[0xF0002FF8] : Access Enable Register 1
    volatile uint32 ACCEN0;                                          //[0xF0002FFC] : Access Enable Register 0
} rba_Reg_GPT12_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_GPT12_tst GPT120         RBA_REG_ATTR_MEM_ZBSS_SECTION;
extern rba_Reg_GPT12_tst GPT121         RBA_REG_ATTR_MEM_ZBSS_SECTION;
extern rba_Reg_GPT12_tst GPT12[2]       RBA_REG_ATTR_MEM_ZBSS_SECTION;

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

/* RBA_REG_GPT12_CLC_DISR (rw) */
#define RBA_REG_GPT12_CLC_DISR_POS                                         RBA_REG_GPT12_UL(0)
#define RBA_REG_GPT12_CLC_DISR_LEN                                         RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_CLC_DISS (rh) */
#define RBA_REG_GPT12_CLC_DISS_POS                                         RBA_REG_GPT12_UL(1)
#define RBA_REG_GPT12_CLC_DISS_LEN                                         RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_CLC_EDIS (rw) */
#define RBA_REG_GPT12_CLC_EDIS_POS                                         RBA_REG_GPT12_UL(3)
#define RBA_REG_GPT12_CLC_EDIS_LEN                                         RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_PISEL_IST2IN (rw) */
#define RBA_REG_GPT12_PISEL_IST2IN_POS                                     RBA_REG_GPT12_UL(0)
#define RBA_REG_GPT12_PISEL_IST2IN_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_PISEL_IST2EUD (rw) */
#define RBA_REG_GPT12_PISEL_IST2EUD_POS                                    RBA_REG_GPT12_UL(1)
#define RBA_REG_GPT12_PISEL_IST2EUD_LEN                                    RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_PISEL_IST3IN (rw) */
#define RBA_REG_GPT12_PISEL_IST3IN_POS                                     RBA_REG_GPT12_UL(2)
#define RBA_REG_GPT12_PISEL_IST3IN_LEN                                     RBA_REG_GPT12_UL(2)

/* RBA_REG_GPT12_PISEL_IST3EUD (rw) */
#define RBA_REG_GPT12_PISEL_IST3EUD_POS                                    RBA_REG_GPT12_UL(4)
#define RBA_REG_GPT12_PISEL_IST3EUD_LEN                                    RBA_REG_GPT12_UL(2)

/* RBA_REG_GPT12_PISEL_IST4IN (rw) */
#define RBA_REG_GPT12_PISEL_IST4IN_POS                                     RBA_REG_GPT12_UL(6)
#define RBA_REG_GPT12_PISEL_IST4IN_LEN                                     RBA_REG_GPT12_UL(2)

/* RBA_REG_GPT12_PISEL_IST4EUD (rw) */
#define RBA_REG_GPT12_PISEL_IST4EUD_POS                                    RBA_REG_GPT12_UL(8)
#define RBA_REG_GPT12_PISEL_IST4EUD_LEN                                    RBA_REG_GPT12_UL(2)

/* RBA_REG_GPT12_PISEL_IST5IN (rw) */
#define RBA_REG_GPT12_PISEL_IST5IN_POS                                     RBA_REG_GPT12_UL(10)
#define RBA_REG_GPT12_PISEL_IST5IN_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_PISEL_IST5EUD (rw) */
#define RBA_REG_GPT12_PISEL_IST5EUD_POS                                    RBA_REG_GPT12_UL(11)
#define RBA_REG_GPT12_PISEL_IST5EUD_LEN                                    RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_PISEL_IST6IN (rw) */
#define RBA_REG_GPT12_PISEL_IST6IN_POS                                     RBA_REG_GPT12_UL(12)
#define RBA_REG_GPT12_PISEL_IST6IN_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_PISEL_IST6EUD (rw) */
#define RBA_REG_GPT12_PISEL_IST6EUD_POS                                    RBA_REG_GPT12_UL(13)
#define RBA_REG_GPT12_PISEL_IST6EUD_LEN                                    RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_PISEL_ISCAPIN (rw) */
#define RBA_REG_GPT12_PISEL_ISCAPIN_POS                                    RBA_REG_GPT12_UL(14)
#define RBA_REG_GPT12_PISEL_ISCAPIN_LEN                                    RBA_REG_GPT12_UL(2)

/* RBA_REG_GPT12_ID_MODREV (r) */
#define RBA_REG_GPT12_ID_MODREV_POS                                        RBA_REG_GPT12_UL(0)
#define RBA_REG_GPT12_ID_MODREV_LEN                                        RBA_REG_GPT12_UL(8)

/* RBA_REG_GPT12_ID_MODTYPE (r) */
#define RBA_REG_GPT12_ID_MODTYPE_POS                                       RBA_REG_GPT12_UL(8)
#define RBA_REG_GPT12_ID_MODTYPE_LEN                                       RBA_REG_GPT12_UL(8)

/* RBA_REG_GPT12_ID_MODNUMBER (r) */
#define RBA_REG_GPT12_ID_MODNUMBER_POS                                     RBA_REG_GPT12_UL(16)
#define RBA_REG_GPT12_ID_MODNUMBER_LEN                                     RBA_REG_GPT12_UL(16)

/* RBA_REG_GPT12_T2CON_T2I (rw) */
#define RBA_REG_GPT12_T2CON_T2I_POS                                        RBA_REG_GPT12_UL(0)
#define RBA_REG_GPT12_T2CON_T2I_LEN                                        RBA_REG_GPT12_UL(3)

/* RBA_REG_GPT12_T2CON_T2M (rw) */
#define RBA_REG_GPT12_T2CON_T2M_POS                                        RBA_REG_GPT12_UL(3)
#define RBA_REG_GPT12_T2CON_T2M_LEN                                        RBA_REG_GPT12_UL(3)

/* RBA_REG_GPT12_T2CON_T2R (rw) */
#define RBA_REG_GPT12_T2CON_T2R_POS                                        RBA_REG_GPT12_UL(6)
#define RBA_REG_GPT12_T2CON_T2R_LEN                                        RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_T2CON_T2UD (rw) */
#define RBA_REG_GPT12_T2CON_T2UD_POS                                       RBA_REG_GPT12_UL(7)
#define RBA_REG_GPT12_T2CON_T2UD_LEN                                       RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_T2CON_T2UDE (rw) */
#define RBA_REG_GPT12_T2CON_T2UDE_POS                                      RBA_REG_GPT12_UL(8)
#define RBA_REG_GPT12_T2CON_T2UDE_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_T2CON_T2RC (rw) */
#define RBA_REG_GPT12_T2CON_T2RC_POS                                       RBA_REG_GPT12_UL(9)
#define RBA_REG_GPT12_T2CON_T2RC_LEN                                       RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_T2CON_T2IRDIS (rw) */
#define RBA_REG_GPT12_T2CON_T2IRDIS_POS                                    RBA_REG_GPT12_UL(12)
#define RBA_REG_GPT12_T2CON_T2IRDIS_LEN                                    RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_T2CON_T2EDGE (rwh) */
#define RBA_REG_GPT12_T2CON_T2EDGE_POS                                     RBA_REG_GPT12_UL(13)
#define RBA_REG_GPT12_T2CON_T2EDGE_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_T2CON_T2CHDIR (rwh) */
#define RBA_REG_GPT12_T2CON_T2CHDIR_POS                                    RBA_REG_GPT12_UL(14)
#define RBA_REG_GPT12_T2CON_T2CHDIR_LEN                                    RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_T2CON_T2RDIR (rh) */
#define RBA_REG_GPT12_T2CON_T2RDIR_POS                                     RBA_REG_GPT12_UL(15)
#define RBA_REG_GPT12_T2CON_T2RDIR_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_T3CON_T3I (rw) */
#define RBA_REG_GPT12_T3CON_T3I_POS                                        RBA_REG_GPT12_UL(0)
#define RBA_REG_GPT12_T3CON_T3I_LEN                                        RBA_REG_GPT12_UL(3)

/* RBA_REG_GPT12_T3CON_T3M (rw) */
#define RBA_REG_GPT12_T3CON_T3M_POS                                        RBA_REG_GPT12_UL(3)
#define RBA_REG_GPT12_T3CON_T3M_LEN                                        RBA_REG_GPT12_UL(3)

/* RBA_REG_GPT12_T3CON_T3R (rw) */
#define RBA_REG_GPT12_T3CON_T3R_POS                                        RBA_REG_GPT12_UL(6)
#define RBA_REG_GPT12_T3CON_T3R_LEN                                        RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_T3CON_T3UD (rw) */
#define RBA_REG_GPT12_T3CON_T3UD_POS                                       RBA_REG_GPT12_UL(7)
#define RBA_REG_GPT12_T3CON_T3UD_LEN                                       RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_T3CON_T3UDE (rw) */
#define RBA_REG_GPT12_T3CON_T3UDE_POS                                      RBA_REG_GPT12_UL(8)
#define RBA_REG_GPT12_T3CON_T3UDE_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_T3CON_T3OE (rw) */
#define RBA_REG_GPT12_T3CON_T3OE_POS                                       RBA_REG_GPT12_UL(9)
#define RBA_REG_GPT12_T3CON_T3OE_LEN                                       RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_T3CON_T3OTL (rwh) */
#define RBA_REG_GPT12_T3CON_T3OTL_POS                                      RBA_REG_GPT12_UL(10)
#define RBA_REG_GPT12_T3CON_T3OTL_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_T3CON_BPS1 (rw) */
#define RBA_REG_GPT12_T3CON_BPS1_POS                                       RBA_REG_GPT12_UL(11)
#define RBA_REG_GPT12_T3CON_BPS1_LEN                                       RBA_REG_GPT12_UL(2)

/* RBA_REG_GPT12_T3CON_T3EDGE (rwh) */
#define RBA_REG_GPT12_T3CON_T3EDGE_POS                                     RBA_REG_GPT12_UL(13)
#define RBA_REG_GPT12_T3CON_T3EDGE_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_T3CON_T3CHDIR (rwh) */
#define RBA_REG_GPT12_T3CON_T3CHDIR_POS                                    RBA_REG_GPT12_UL(14)
#define RBA_REG_GPT12_T3CON_T3CHDIR_LEN                                    RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_T3CON_T3RDIR (rh) */
#define RBA_REG_GPT12_T3CON_T3RDIR_POS                                     RBA_REG_GPT12_UL(15)
#define RBA_REG_GPT12_T3CON_T3RDIR_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_T4CON_T4I (rw) */
#define RBA_REG_GPT12_T4CON_T4I_POS                                        RBA_REG_GPT12_UL(0)
#define RBA_REG_GPT12_T4CON_T4I_LEN                                        RBA_REG_GPT12_UL(3)

/* RBA_REG_GPT12_T4CON_T4M (rw) */
#define RBA_REG_GPT12_T4CON_T4M_POS                                        RBA_REG_GPT12_UL(3)
#define RBA_REG_GPT12_T4CON_T4M_LEN                                        RBA_REG_GPT12_UL(3)

/* RBA_REG_GPT12_T4CON_T4R (rw) */
#define RBA_REG_GPT12_T4CON_T4R_POS                                        RBA_REG_GPT12_UL(6)
#define RBA_REG_GPT12_T4CON_T4R_LEN                                        RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_T4CON_T4UD (rw) */
#define RBA_REG_GPT12_T4CON_T4UD_POS                                       RBA_REG_GPT12_UL(7)
#define RBA_REG_GPT12_T4CON_T4UD_LEN                                       RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_T4CON_T4UDE (rw) */
#define RBA_REG_GPT12_T4CON_T4UDE_POS                                      RBA_REG_GPT12_UL(8)
#define RBA_REG_GPT12_T4CON_T4UDE_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_T4CON_T4RC (rw) */
#define RBA_REG_GPT12_T4CON_T4RC_POS                                       RBA_REG_GPT12_UL(9)
#define RBA_REG_GPT12_T4CON_T4RC_LEN                                       RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_T4CON_CLRT2EN (rw) */
#define RBA_REG_GPT12_T4CON_CLRT2EN_POS                                    RBA_REG_GPT12_UL(10)
#define RBA_REG_GPT12_T4CON_CLRT2EN_LEN                                    RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_T4CON_CLRT3EN (rw) */
#define RBA_REG_GPT12_T4CON_CLRT3EN_POS                                    RBA_REG_GPT12_UL(11)
#define RBA_REG_GPT12_T4CON_CLRT3EN_LEN                                    RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_T4CON_T4IRDIS (rw) */
#define RBA_REG_GPT12_T4CON_T4IRDIS_POS                                    RBA_REG_GPT12_UL(12)
#define RBA_REG_GPT12_T4CON_T4IRDIS_LEN                                    RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_T4CON_T4EDGE (rwh) */
#define RBA_REG_GPT12_T4CON_T4EDGE_POS                                     RBA_REG_GPT12_UL(13)
#define RBA_REG_GPT12_T4CON_T4EDGE_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_T4CON_T4CHDIR (rwh) */
#define RBA_REG_GPT12_T4CON_T4CHDIR_POS                                    RBA_REG_GPT12_UL(14)
#define RBA_REG_GPT12_T4CON_T4CHDIR_LEN                                    RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_T4CON_T4RDIR (rh) */
#define RBA_REG_GPT12_T4CON_T4RDIR_POS                                     RBA_REG_GPT12_UL(15)
#define RBA_REG_GPT12_T4CON_T4RDIR_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_T5CON_T5I (rw) */
#define RBA_REG_GPT12_T5CON_T5I_POS                                        RBA_REG_GPT12_UL(0)
#define RBA_REG_GPT12_T5CON_T5I_LEN                                        RBA_REG_GPT12_UL(3)

/* RBA_REG_GPT12_T5CON_T5M (rw) */
#define RBA_REG_GPT12_T5CON_T5M_POS                                        RBA_REG_GPT12_UL(3)
#define RBA_REG_GPT12_T5CON_T5M_LEN                                        RBA_REG_GPT12_UL(3)

/* RBA_REG_GPT12_T5CON_T5R (rw) */
#define RBA_REG_GPT12_T5CON_T5R_POS                                        RBA_REG_GPT12_UL(6)
#define RBA_REG_GPT12_T5CON_T5R_LEN                                        RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_T5CON_T5UD (rw) */
#define RBA_REG_GPT12_T5CON_T5UD_POS                                       RBA_REG_GPT12_UL(7)
#define RBA_REG_GPT12_T5CON_T5UD_LEN                                       RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_T5CON_T5UDE (rw) */
#define RBA_REG_GPT12_T5CON_T5UDE_POS                                      RBA_REG_GPT12_UL(8)
#define RBA_REG_GPT12_T5CON_T5UDE_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_T5CON_T5RC (rw) */
#define RBA_REG_GPT12_T5CON_T5RC_POS                                       RBA_REG_GPT12_UL(9)
#define RBA_REG_GPT12_T5CON_T5RC_LEN                                       RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_T5CON_CT3 (rw) */
#define RBA_REG_GPT12_T5CON_CT3_POS                                        RBA_REG_GPT12_UL(10)
#define RBA_REG_GPT12_T5CON_CT3_LEN                                        RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_T5CON_T5CC (rw) */
#define RBA_REG_GPT12_T5CON_T5CC_POS                                       RBA_REG_GPT12_UL(11)
#define RBA_REG_GPT12_T5CON_T5CC_LEN                                       RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_T5CON_CI (rw) */
#define RBA_REG_GPT12_T5CON_CI_POS                                         RBA_REG_GPT12_UL(12)
#define RBA_REG_GPT12_T5CON_CI_LEN                                         RBA_REG_GPT12_UL(2)

/* RBA_REG_GPT12_T5CON_T5CLR (rw) */
#define RBA_REG_GPT12_T5CON_T5CLR_POS                                      RBA_REG_GPT12_UL(14)
#define RBA_REG_GPT12_T5CON_T5CLR_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_T5CON_T5SC (rw) */
#define RBA_REG_GPT12_T5CON_T5SC_POS                                       RBA_REG_GPT12_UL(15)
#define RBA_REG_GPT12_T5CON_T5SC_LEN                                       RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_T6CON_T6I (rw) */
#define RBA_REG_GPT12_T6CON_T6I_POS                                        RBA_REG_GPT12_UL(0)
#define RBA_REG_GPT12_T6CON_T6I_LEN                                        RBA_REG_GPT12_UL(3)

/* RBA_REG_GPT12_T6CON_T6M (rw) */
#define RBA_REG_GPT12_T6CON_T6M_POS                                        RBA_REG_GPT12_UL(3)
#define RBA_REG_GPT12_T6CON_T6M_LEN                                        RBA_REG_GPT12_UL(3)

/* RBA_REG_GPT12_T6CON_T6R (rw) */
#define RBA_REG_GPT12_T6CON_T6R_POS                                        RBA_REG_GPT12_UL(6)
#define RBA_REG_GPT12_T6CON_T6R_LEN                                        RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_T6CON_T6UD (rw) */
#define RBA_REG_GPT12_T6CON_T6UD_POS                                       RBA_REG_GPT12_UL(7)
#define RBA_REG_GPT12_T6CON_T6UD_LEN                                       RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_T6CON_T6UDE (rw) */
#define RBA_REG_GPT12_T6CON_T6UDE_POS                                      RBA_REG_GPT12_UL(8)
#define RBA_REG_GPT12_T6CON_T6UDE_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_T6CON_T6OE (rw) */
#define RBA_REG_GPT12_T6CON_T6OE_POS                                       RBA_REG_GPT12_UL(9)
#define RBA_REG_GPT12_T6CON_T6OE_LEN                                       RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_T6CON_T6OTL (rwh) */
#define RBA_REG_GPT12_T6CON_T6OTL_POS                                      RBA_REG_GPT12_UL(10)
#define RBA_REG_GPT12_T6CON_T6OTL_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_T6CON_BPS2 (rw) */
#define RBA_REG_GPT12_T6CON_BPS2_POS                                       RBA_REG_GPT12_UL(11)
#define RBA_REG_GPT12_T6CON_BPS2_LEN                                       RBA_REG_GPT12_UL(2)

/* RBA_REG_GPT12_T6CON_T6CLR (rw) */
#define RBA_REG_GPT12_T6CON_T6CLR_POS                                      RBA_REG_GPT12_UL(14)
#define RBA_REG_GPT12_T6CON_T6CLR_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_T6CON_T6SR (rw) */
#define RBA_REG_GPT12_T6CON_T6SR_POS                                       RBA_REG_GPT12_UL(15)
#define RBA_REG_GPT12_T6CON_T6SR_LEN                                       RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_CAPREL_CAPREL (rwh) */
#define RBA_REG_GPT12_CAPREL_CAPREL_POS                                    RBA_REG_GPT12_UL(0)
#define RBA_REG_GPT12_CAPREL_CAPREL_LEN                                    RBA_REG_GPT12_UL(16)

/* RBA_REG_GPT12_T2_T2 (rwh) */
#define RBA_REG_GPT12_T2_T2_POS                                            RBA_REG_GPT12_UL(0)
#define RBA_REG_GPT12_T2_T2_LEN                                            RBA_REG_GPT12_UL(16)

/* RBA_REG_GPT12_T3_T3 (rwh) */
#define RBA_REG_GPT12_T3_T3_POS                                            RBA_REG_GPT12_UL(0)
#define RBA_REG_GPT12_T3_T3_LEN                                            RBA_REG_GPT12_UL(16)

/* RBA_REG_GPT12_T4_T4 (rwh) */
#define RBA_REG_GPT12_T4_T4_POS                                            RBA_REG_GPT12_UL(0)
#define RBA_REG_GPT12_T4_T4_LEN                                            RBA_REG_GPT12_UL(16)

/* RBA_REG_GPT12_T5_T5 (rwh) */
#define RBA_REG_GPT12_T5_T5_POS                                            RBA_REG_GPT12_UL(0)
#define RBA_REG_GPT12_T5_T5_LEN                                            RBA_REG_GPT12_UL(16)

/* RBA_REG_GPT12_T6_T6 (rwh) */
#define RBA_REG_GPT12_T6_T6_POS                                            RBA_REG_GPT12_UL(0)
#define RBA_REG_GPT12_T6_T6_LEN                                            RBA_REG_GPT12_UL(16)

/* RBA_REG_GPT12_OCS_TGS (rw) */
#define RBA_REG_GPT12_OCS_TGS_POS                                          RBA_REG_GPT12_UL(0)
#define RBA_REG_GPT12_OCS_TGS_LEN                                          RBA_REG_GPT12_UL(2)

/* RBA_REG_GPT12_OCS_TGB (rw) */
#define RBA_REG_GPT12_OCS_TGB_POS                                          RBA_REG_GPT12_UL(2)
#define RBA_REG_GPT12_OCS_TGB_LEN                                          RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_OCS_TG_P (w) */
#define RBA_REG_GPT12_OCS_TG_P_POS                                         RBA_REG_GPT12_UL(3)
#define RBA_REG_GPT12_OCS_TG_P_LEN                                         RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_OCS_SUS (rw) */
#define RBA_REG_GPT12_OCS_SUS_POS                                          RBA_REG_GPT12_UL(24)
#define RBA_REG_GPT12_OCS_SUS_LEN                                          RBA_REG_GPT12_UL(4)

/* RBA_REG_GPT12_OCS_SUS_P (w) */
#define RBA_REG_GPT12_OCS_SUS_P_POS                                        RBA_REG_GPT12_UL(28)
#define RBA_REG_GPT12_OCS_SUS_P_LEN                                        RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_OCS_SUSSTA (rh) */
#define RBA_REG_GPT12_OCS_SUSSTA_POS                                       RBA_REG_GPT12_UL(29)
#define RBA_REG_GPT12_OCS_SUSSTA_LEN                                       RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_KRSTCLR_CLR (w) */
#define RBA_REG_GPT12_KRSTCLR_CLR_POS                                      RBA_REG_GPT12_UL(0)
#define RBA_REG_GPT12_KRSTCLR_CLR_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_KRST1_RST (rwh) */
#define RBA_REG_GPT12_KRST1_RST_POS                                        RBA_REG_GPT12_UL(0)
#define RBA_REG_GPT12_KRST1_RST_LEN                                        RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_KRST0_RST (rwh) */
#define RBA_REG_GPT12_KRST0_RST_POS                                        RBA_REG_GPT12_UL(0)
#define RBA_REG_GPT12_KRST0_RST_LEN                                        RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_KRST0_RSTSTAT (rw) */
#define RBA_REG_GPT12_KRST0_RSTSTAT_POS                                    RBA_REG_GPT12_UL(1)
#define RBA_REG_GPT12_KRST0_RSTSTAT_LEN                                    RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_ACCEN0_EN0 (rw) */
#define RBA_REG_GPT12_ACCEN0_EN0_POS                                       RBA_REG_GPT12_UL(0)
#define RBA_REG_GPT12_ACCEN0_EN0_LEN                                       RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_ACCEN0_EN1 (rw) */
#define RBA_REG_GPT12_ACCEN0_EN1_POS                                       RBA_REG_GPT12_UL(1)
#define RBA_REG_GPT12_ACCEN0_EN1_LEN                                       RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_ACCEN0_EN2 (rw) */
#define RBA_REG_GPT12_ACCEN0_EN2_POS                                       RBA_REG_GPT12_UL(2)
#define RBA_REG_GPT12_ACCEN0_EN2_LEN                                       RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_ACCEN0_EN3 (rw) */
#define RBA_REG_GPT12_ACCEN0_EN3_POS                                       RBA_REG_GPT12_UL(3)
#define RBA_REG_GPT12_ACCEN0_EN3_LEN                                       RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_ACCEN0_EN4 (rw) */
#define RBA_REG_GPT12_ACCEN0_EN4_POS                                       RBA_REG_GPT12_UL(4)
#define RBA_REG_GPT12_ACCEN0_EN4_LEN                                       RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_ACCEN0_EN5 (rw) */
#define RBA_REG_GPT12_ACCEN0_EN5_POS                                       RBA_REG_GPT12_UL(5)
#define RBA_REG_GPT12_ACCEN0_EN5_LEN                                       RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_ACCEN0_EN6 (rw) */
#define RBA_REG_GPT12_ACCEN0_EN6_POS                                       RBA_REG_GPT12_UL(6)
#define RBA_REG_GPT12_ACCEN0_EN6_LEN                                       RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_ACCEN0_EN7 (rw) */
#define RBA_REG_GPT12_ACCEN0_EN7_POS                                       RBA_REG_GPT12_UL(7)
#define RBA_REG_GPT12_ACCEN0_EN7_LEN                                       RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_ACCEN0_EN8 (rw) */
#define RBA_REG_GPT12_ACCEN0_EN8_POS                                       RBA_REG_GPT12_UL(8)
#define RBA_REG_GPT12_ACCEN0_EN8_LEN                                       RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_ACCEN0_EN9 (rw) */
#define RBA_REG_GPT12_ACCEN0_EN9_POS                                       RBA_REG_GPT12_UL(9)
#define RBA_REG_GPT12_ACCEN0_EN9_LEN                                       RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_ACCEN0_EN10 (rw) */
#define RBA_REG_GPT12_ACCEN0_EN10_POS                                      RBA_REG_GPT12_UL(10)
#define RBA_REG_GPT12_ACCEN0_EN10_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_ACCEN0_EN11 (rw) */
#define RBA_REG_GPT12_ACCEN0_EN11_POS                                      RBA_REG_GPT12_UL(11)
#define RBA_REG_GPT12_ACCEN0_EN11_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_ACCEN0_EN12 (rw) */
#define RBA_REG_GPT12_ACCEN0_EN12_POS                                      RBA_REG_GPT12_UL(12)
#define RBA_REG_GPT12_ACCEN0_EN12_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_ACCEN0_EN13 (rw) */
#define RBA_REG_GPT12_ACCEN0_EN13_POS                                      RBA_REG_GPT12_UL(13)
#define RBA_REG_GPT12_ACCEN0_EN13_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_ACCEN0_EN14 (rw) */
#define RBA_REG_GPT12_ACCEN0_EN14_POS                                      RBA_REG_GPT12_UL(14)
#define RBA_REG_GPT12_ACCEN0_EN14_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_ACCEN0_EN15 (rw) */
#define RBA_REG_GPT12_ACCEN0_EN15_POS                                      RBA_REG_GPT12_UL(15)
#define RBA_REG_GPT12_ACCEN0_EN15_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_ACCEN0_EN16 (rw) */
#define RBA_REG_GPT12_ACCEN0_EN16_POS                                      RBA_REG_GPT12_UL(16)
#define RBA_REG_GPT12_ACCEN0_EN16_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_ACCEN0_EN17 (rw) */
#define RBA_REG_GPT12_ACCEN0_EN17_POS                                      RBA_REG_GPT12_UL(17)
#define RBA_REG_GPT12_ACCEN0_EN17_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_ACCEN0_EN18 (rw) */
#define RBA_REG_GPT12_ACCEN0_EN18_POS                                      RBA_REG_GPT12_UL(18)
#define RBA_REG_GPT12_ACCEN0_EN18_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_ACCEN0_EN19 (rw) */
#define RBA_REG_GPT12_ACCEN0_EN19_POS                                      RBA_REG_GPT12_UL(19)
#define RBA_REG_GPT12_ACCEN0_EN19_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_ACCEN0_EN20 (rw) */
#define RBA_REG_GPT12_ACCEN0_EN20_POS                                      RBA_REG_GPT12_UL(20)
#define RBA_REG_GPT12_ACCEN0_EN20_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_ACCEN0_EN21 (rw) */
#define RBA_REG_GPT12_ACCEN0_EN21_POS                                      RBA_REG_GPT12_UL(21)
#define RBA_REG_GPT12_ACCEN0_EN21_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_ACCEN0_EN22 (rw) */
#define RBA_REG_GPT12_ACCEN0_EN22_POS                                      RBA_REG_GPT12_UL(22)
#define RBA_REG_GPT12_ACCEN0_EN22_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_ACCEN0_EN23 (rw) */
#define RBA_REG_GPT12_ACCEN0_EN23_POS                                      RBA_REG_GPT12_UL(23)
#define RBA_REG_GPT12_ACCEN0_EN23_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_ACCEN0_EN24 (rw) */
#define RBA_REG_GPT12_ACCEN0_EN24_POS                                      RBA_REG_GPT12_UL(24)
#define RBA_REG_GPT12_ACCEN0_EN24_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_ACCEN0_EN25 (rw) */
#define RBA_REG_GPT12_ACCEN0_EN25_POS                                      RBA_REG_GPT12_UL(25)
#define RBA_REG_GPT12_ACCEN0_EN25_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_ACCEN0_EN26 (rw) */
#define RBA_REG_GPT12_ACCEN0_EN26_POS                                      RBA_REG_GPT12_UL(26)
#define RBA_REG_GPT12_ACCEN0_EN26_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_ACCEN0_EN27 (rw) */
#define RBA_REG_GPT12_ACCEN0_EN27_POS                                      RBA_REG_GPT12_UL(27)
#define RBA_REG_GPT12_ACCEN0_EN27_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_ACCEN0_EN28 (rw) */
#define RBA_REG_GPT12_ACCEN0_EN28_POS                                      RBA_REG_GPT12_UL(28)
#define RBA_REG_GPT12_ACCEN0_EN28_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_ACCEN0_EN29 (rw) */
#define RBA_REG_GPT12_ACCEN0_EN29_POS                                      RBA_REG_GPT12_UL(29)
#define RBA_REG_GPT12_ACCEN0_EN29_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_ACCEN0_EN30 (rw) */
#define RBA_REG_GPT12_ACCEN0_EN30_POS                                      RBA_REG_GPT12_UL(30)
#define RBA_REG_GPT12_ACCEN0_EN30_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT12_ACCEN0_EN31 (rw) */
#define RBA_REG_GPT12_ACCEN0_EN31_POS                                      RBA_REG_GPT12_UL(31)
#define RBA_REG_GPT12_ACCEN0_EN31_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_CLC_DISR (rw) */
#define RBA_REG_GPT120_CLC_DISR_POS                                        RBA_REG_GPT12_UL(0)
#define RBA_REG_GPT120_CLC_DISR_LEN                                        RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_CLC_DISS (rh) */
#define RBA_REG_GPT120_CLC_DISS_POS                                        RBA_REG_GPT12_UL(1)
#define RBA_REG_GPT120_CLC_DISS_LEN                                        RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_CLC_EDIS (rw) */
#define RBA_REG_GPT120_CLC_EDIS_POS                                        RBA_REG_GPT12_UL(3)
#define RBA_REG_GPT120_CLC_EDIS_LEN                                        RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_PISEL_IST2IN (rw) */
#define RBA_REG_GPT120_PISEL_IST2IN_POS                                    RBA_REG_GPT12_UL(0)
#define RBA_REG_GPT120_PISEL_IST2IN_LEN                                    RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_PISEL_IST2EUD (rw) */
#define RBA_REG_GPT120_PISEL_IST2EUD_POS                                   RBA_REG_GPT12_UL(1)
#define RBA_REG_GPT120_PISEL_IST2EUD_LEN                                   RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_PISEL_IST3IN (rw) */
#define RBA_REG_GPT120_PISEL_IST3IN_POS                                    RBA_REG_GPT12_UL(2)
#define RBA_REG_GPT120_PISEL_IST3IN_LEN                                    RBA_REG_GPT12_UL(2)

/* RBA_REG_GPT120_PISEL_IST3EUD (rw) */
#define RBA_REG_GPT120_PISEL_IST3EUD_POS                                   RBA_REG_GPT12_UL(4)
#define RBA_REG_GPT120_PISEL_IST3EUD_LEN                                   RBA_REG_GPT12_UL(2)

/* RBA_REG_GPT120_PISEL_IST4IN (rw) */
#define RBA_REG_GPT120_PISEL_IST4IN_POS                                    RBA_REG_GPT12_UL(6)
#define RBA_REG_GPT120_PISEL_IST4IN_LEN                                    RBA_REG_GPT12_UL(2)

/* RBA_REG_GPT120_PISEL_IST4EUD (rw) */
#define RBA_REG_GPT120_PISEL_IST4EUD_POS                                   RBA_REG_GPT12_UL(8)
#define RBA_REG_GPT120_PISEL_IST4EUD_LEN                                   RBA_REG_GPT12_UL(2)

/* RBA_REG_GPT120_PISEL_IST5IN (rw) */
#define RBA_REG_GPT120_PISEL_IST5IN_POS                                    RBA_REG_GPT12_UL(10)
#define RBA_REG_GPT120_PISEL_IST5IN_LEN                                    RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_PISEL_IST5EUD (rw) */
#define RBA_REG_GPT120_PISEL_IST5EUD_POS                                   RBA_REG_GPT12_UL(11)
#define RBA_REG_GPT120_PISEL_IST5EUD_LEN                                   RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_PISEL_IST6IN (rw) */
#define RBA_REG_GPT120_PISEL_IST6IN_POS                                    RBA_REG_GPT12_UL(12)
#define RBA_REG_GPT120_PISEL_IST6IN_LEN                                    RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_PISEL_IST6EUD (rw) */
#define RBA_REG_GPT120_PISEL_IST6EUD_POS                                   RBA_REG_GPT12_UL(13)
#define RBA_REG_GPT120_PISEL_IST6EUD_LEN                                   RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_PISEL_ISCAPIN (rw) */
#define RBA_REG_GPT120_PISEL_ISCAPIN_POS                                   RBA_REG_GPT12_UL(14)
#define RBA_REG_GPT120_PISEL_ISCAPIN_LEN                                   RBA_REG_GPT12_UL(2)

/* RBA_REG_GPT120_ID_MODREV (r) */
#define RBA_REG_GPT120_ID_MODREV_POS                                       RBA_REG_GPT12_UL(0)
#define RBA_REG_GPT120_ID_MODREV_LEN                                       RBA_REG_GPT12_UL(8)

/* RBA_REG_GPT120_ID_MODTYPE (r) */
#define RBA_REG_GPT120_ID_MODTYPE_POS                                      RBA_REG_GPT12_UL(8)
#define RBA_REG_GPT120_ID_MODTYPE_LEN                                      RBA_REG_GPT12_UL(8)

/* RBA_REG_GPT120_ID_MODNUMBER (r) */
#define RBA_REG_GPT120_ID_MODNUMBER_POS                                    RBA_REG_GPT12_UL(16)
#define RBA_REG_GPT120_ID_MODNUMBER_LEN                                    RBA_REG_GPT12_UL(16)

/* RBA_REG_GPT120_T2CON_T2I (rw) */
#define RBA_REG_GPT120_T2CON_T2I_POS                                       RBA_REG_GPT12_UL(0)
#define RBA_REG_GPT120_T2CON_T2I_LEN                                       RBA_REG_GPT12_UL(3)

/* RBA_REG_GPT120_T2CON_T2M (rw) */
#define RBA_REG_GPT120_T2CON_T2M_POS                                       RBA_REG_GPT12_UL(3)
#define RBA_REG_GPT120_T2CON_T2M_LEN                                       RBA_REG_GPT12_UL(3)

/* RBA_REG_GPT120_T2CON_T2R (rw) */
#define RBA_REG_GPT120_T2CON_T2R_POS                                       RBA_REG_GPT12_UL(6)
#define RBA_REG_GPT120_T2CON_T2R_LEN                                       RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_T2CON_T2UD (rw) */
#define RBA_REG_GPT120_T2CON_T2UD_POS                                      RBA_REG_GPT12_UL(7)
#define RBA_REG_GPT120_T2CON_T2UD_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_T2CON_T2UDE (rw) */
#define RBA_REG_GPT120_T2CON_T2UDE_POS                                     RBA_REG_GPT12_UL(8)
#define RBA_REG_GPT120_T2CON_T2UDE_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_T2CON_T2RC (rw) */
#define RBA_REG_GPT120_T2CON_T2RC_POS                                      RBA_REG_GPT12_UL(9)
#define RBA_REG_GPT120_T2CON_T2RC_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_T2CON_T2IRDIS (rw) */
#define RBA_REG_GPT120_T2CON_T2IRDIS_POS                                   RBA_REG_GPT12_UL(12)
#define RBA_REG_GPT120_T2CON_T2IRDIS_LEN                                   RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_T2CON_T2EDGE (rwh) */
#define RBA_REG_GPT120_T2CON_T2EDGE_POS                                    RBA_REG_GPT12_UL(13)
#define RBA_REG_GPT120_T2CON_T2EDGE_LEN                                    RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_T2CON_T2CHDIR (rwh) */
#define RBA_REG_GPT120_T2CON_T2CHDIR_POS                                   RBA_REG_GPT12_UL(14)
#define RBA_REG_GPT120_T2CON_T2CHDIR_LEN                                   RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_T2CON_T2RDIR (rh) */
#define RBA_REG_GPT120_T2CON_T2RDIR_POS                                    RBA_REG_GPT12_UL(15)
#define RBA_REG_GPT120_T2CON_T2RDIR_LEN                                    RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_T3CON_T3I (rw) */
#define RBA_REG_GPT120_T3CON_T3I_POS                                       RBA_REG_GPT12_UL(0)
#define RBA_REG_GPT120_T3CON_T3I_LEN                                       RBA_REG_GPT12_UL(3)

/* RBA_REG_GPT120_T3CON_T3M (rw) */
#define RBA_REG_GPT120_T3CON_T3M_POS                                       RBA_REG_GPT12_UL(3)
#define RBA_REG_GPT120_T3CON_T3M_LEN                                       RBA_REG_GPT12_UL(3)

/* RBA_REG_GPT120_T3CON_T3R (rw) */
#define RBA_REG_GPT120_T3CON_T3R_POS                                       RBA_REG_GPT12_UL(6)
#define RBA_REG_GPT120_T3CON_T3R_LEN                                       RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_T3CON_T3UD (rw) */
#define RBA_REG_GPT120_T3CON_T3UD_POS                                      RBA_REG_GPT12_UL(7)
#define RBA_REG_GPT120_T3CON_T3UD_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_T3CON_T3UDE (rw) */
#define RBA_REG_GPT120_T3CON_T3UDE_POS                                     RBA_REG_GPT12_UL(8)
#define RBA_REG_GPT120_T3CON_T3UDE_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_T3CON_T3OE (rw) */
#define RBA_REG_GPT120_T3CON_T3OE_POS                                      RBA_REG_GPT12_UL(9)
#define RBA_REG_GPT120_T3CON_T3OE_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_T3CON_T3OTL (rwh) */
#define RBA_REG_GPT120_T3CON_T3OTL_POS                                     RBA_REG_GPT12_UL(10)
#define RBA_REG_GPT120_T3CON_T3OTL_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_T3CON_BPS1 (rw) */
#define RBA_REG_GPT120_T3CON_BPS1_POS                                      RBA_REG_GPT12_UL(11)
#define RBA_REG_GPT120_T3CON_BPS1_LEN                                      RBA_REG_GPT12_UL(2)

/* RBA_REG_GPT120_T3CON_T3EDGE (rwh) */
#define RBA_REG_GPT120_T3CON_T3EDGE_POS                                    RBA_REG_GPT12_UL(13)
#define RBA_REG_GPT120_T3CON_T3EDGE_LEN                                    RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_T3CON_T3CHDIR (rwh) */
#define RBA_REG_GPT120_T3CON_T3CHDIR_POS                                   RBA_REG_GPT12_UL(14)
#define RBA_REG_GPT120_T3CON_T3CHDIR_LEN                                   RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_T3CON_T3RDIR (rh) */
#define RBA_REG_GPT120_T3CON_T3RDIR_POS                                    RBA_REG_GPT12_UL(15)
#define RBA_REG_GPT120_T3CON_T3RDIR_LEN                                    RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_T4CON_T4I (rw) */
#define RBA_REG_GPT120_T4CON_T4I_POS                                       RBA_REG_GPT12_UL(0)
#define RBA_REG_GPT120_T4CON_T4I_LEN                                       RBA_REG_GPT12_UL(3)

/* RBA_REG_GPT120_T4CON_T4M (rw) */
#define RBA_REG_GPT120_T4CON_T4M_POS                                       RBA_REG_GPT12_UL(3)
#define RBA_REG_GPT120_T4CON_T4M_LEN                                       RBA_REG_GPT12_UL(3)

/* RBA_REG_GPT120_T4CON_T4R (rw) */
#define RBA_REG_GPT120_T4CON_T4R_POS                                       RBA_REG_GPT12_UL(6)
#define RBA_REG_GPT120_T4CON_T4R_LEN                                       RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_T4CON_T4UD (rw) */
#define RBA_REG_GPT120_T4CON_T4UD_POS                                      RBA_REG_GPT12_UL(7)
#define RBA_REG_GPT120_T4CON_T4UD_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_T4CON_T4UDE (rw) */
#define RBA_REG_GPT120_T4CON_T4UDE_POS                                     RBA_REG_GPT12_UL(8)
#define RBA_REG_GPT120_T4CON_T4UDE_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_T4CON_T4RC (rw) */
#define RBA_REG_GPT120_T4CON_T4RC_POS                                      RBA_REG_GPT12_UL(9)
#define RBA_REG_GPT120_T4CON_T4RC_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_T4CON_CLRT2EN (rw) */
#define RBA_REG_GPT120_T4CON_CLRT2EN_POS                                   RBA_REG_GPT12_UL(10)
#define RBA_REG_GPT120_T4CON_CLRT2EN_LEN                                   RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_T4CON_CLRT3EN (rw) */
#define RBA_REG_GPT120_T4CON_CLRT3EN_POS                                   RBA_REG_GPT12_UL(11)
#define RBA_REG_GPT120_T4CON_CLRT3EN_LEN                                   RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_T4CON_T4IRDIS (rw) */
#define RBA_REG_GPT120_T4CON_T4IRDIS_POS                                   RBA_REG_GPT12_UL(12)
#define RBA_REG_GPT120_T4CON_T4IRDIS_LEN                                   RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_T4CON_T4EDGE (rwh) */
#define RBA_REG_GPT120_T4CON_T4EDGE_POS                                    RBA_REG_GPT12_UL(13)
#define RBA_REG_GPT120_T4CON_T4EDGE_LEN                                    RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_T4CON_T4CHDIR (rwh) */
#define RBA_REG_GPT120_T4CON_T4CHDIR_POS                                   RBA_REG_GPT12_UL(14)
#define RBA_REG_GPT120_T4CON_T4CHDIR_LEN                                   RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_T4CON_T4RDIR (rh) */
#define RBA_REG_GPT120_T4CON_T4RDIR_POS                                    RBA_REG_GPT12_UL(15)
#define RBA_REG_GPT120_T4CON_T4RDIR_LEN                                    RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_T5CON_T5I (rw) */
#define RBA_REG_GPT120_T5CON_T5I_POS                                       RBA_REG_GPT12_UL(0)
#define RBA_REG_GPT120_T5CON_T5I_LEN                                       RBA_REG_GPT12_UL(3)

/* RBA_REG_GPT120_T5CON_T5M (rw) */
#define RBA_REG_GPT120_T5CON_T5M_POS                                       RBA_REG_GPT12_UL(3)
#define RBA_REG_GPT120_T5CON_T5M_LEN                                       RBA_REG_GPT12_UL(3)

/* RBA_REG_GPT120_T5CON_T5R (rw) */
#define RBA_REG_GPT120_T5CON_T5R_POS                                       RBA_REG_GPT12_UL(6)
#define RBA_REG_GPT120_T5CON_T5R_LEN                                       RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_T5CON_T5UD (rw) */
#define RBA_REG_GPT120_T5CON_T5UD_POS                                      RBA_REG_GPT12_UL(7)
#define RBA_REG_GPT120_T5CON_T5UD_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_T5CON_T5UDE (rw) */
#define RBA_REG_GPT120_T5CON_T5UDE_POS                                     RBA_REG_GPT12_UL(8)
#define RBA_REG_GPT120_T5CON_T5UDE_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_T5CON_T5RC (rw) */
#define RBA_REG_GPT120_T5CON_T5RC_POS                                      RBA_REG_GPT12_UL(9)
#define RBA_REG_GPT120_T5CON_T5RC_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_T5CON_CT3 (rw) */
#define RBA_REG_GPT120_T5CON_CT3_POS                                       RBA_REG_GPT12_UL(10)
#define RBA_REG_GPT120_T5CON_CT3_LEN                                       RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_T5CON_T5CC (rw) */
#define RBA_REG_GPT120_T5CON_T5CC_POS                                      RBA_REG_GPT12_UL(11)
#define RBA_REG_GPT120_T5CON_T5CC_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_T5CON_CI (rw) */
#define RBA_REG_GPT120_T5CON_CI_POS                                        RBA_REG_GPT12_UL(12)
#define RBA_REG_GPT120_T5CON_CI_LEN                                        RBA_REG_GPT12_UL(2)

/* RBA_REG_GPT120_T5CON_T5CLR (rw) */
#define RBA_REG_GPT120_T5CON_T5CLR_POS                                     RBA_REG_GPT12_UL(14)
#define RBA_REG_GPT120_T5CON_T5CLR_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_T5CON_T5SC (rw) */
#define RBA_REG_GPT120_T5CON_T5SC_POS                                      RBA_REG_GPT12_UL(15)
#define RBA_REG_GPT120_T5CON_T5SC_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_T6CON_T6I (rw) */
#define RBA_REG_GPT120_T6CON_T6I_POS                                       RBA_REG_GPT12_UL(0)
#define RBA_REG_GPT120_T6CON_T6I_LEN                                       RBA_REG_GPT12_UL(3)

/* RBA_REG_GPT120_T6CON_T6M (rw) */
#define RBA_REG_GPT120_T6CON_T6M_POS                                       RBA_REG_GPT12_UL(3)
#define RBA_REG_GPT120_T6CON_T6M_LEN                                       RBA_REG_GPT12_UL(3)

/* RBA_REG_GPT120_T6CON_T6R (rw) */
#define RBA_REG_GPT120_T6CON_T6R_POS                                       RBA_REG_GPT12_UL(6)
#define RBA_REG_GPT120_T6CON_T6R_LEN                                       RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_T6CON_T6UD (rw) */
#define RBA_REG_GPT120_T6CON_T6UD_POS                                      RBA_REG_GPT12_UL(7)
#define RBA_REG_GPT120_T6CON_T6UD_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_T6CON_T6UDE (rw) */
#define RBA_REG_GPT120_T6CON_T6UDE_POS                                     RBA_REG_GPT12_UL(8)
#define RBA_REG_GPT120_T6CON_T6UDE_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_T6CON_T6OE (rw) */
#define RBA_REG_GPT120_T6CON_T6OE_POS                                      RBA_REG_GPT12_UL(9)
#define RBA_REG_GPT120_T6CON_T6OE_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_T6CON_T6OTL (rwh) */
#define RBA_REG_GPT120_T6CON_T6OTL_POS                                     RBA_REG_GPT12_UL(10)
#define RBA_REG_GPT120_T6CON_T6OTL_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_T6CON_BPS2 (rw) */
#define RBA_REG_GPT120_T6CON_BPS2_POS                                      RBA_REG_GPT12_UL(11)
#define RBA_REG_GPT120_T6CON_BPS2_LEN                                      RBA_REG_GPT12_UL(2)

/* RBA_REG_GPT120_T6CON_T6CLR (rw) */
#define RBA_REG_GPT120_T6CON_T6CLR_POS                                     RBA_REG_GPT12_UL(14)
#define RBA_REG_GPT120_T6CON_T6CLR_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_T6CON_T6SR (rw) */
#define RBA_REG_GPT120_T6CON_T6SR_POS                                      RBA_REG_GPT12_UL(15)
#define RBA_REG_GPT120_T6CON_T6SR_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_CAPREL_CAPREL (rwh) */
#define RBA_REG_GPT120_CAPREL_CAPREL_POS                                   RBA_REG_GPT12_UL(0)
#define RBA_REG_GPT120_CAPREL_CAPREL_LEN                                   RBA_REG_GPT12_UL(16)

/* RBA_REG_GPT120_T2_T2 (rwh) */
#define RBA_REG_GPT120_T2_T2_POS                                           RBA_REG_GPT12_UL(0)
#define RBA_REG_GPT120_T2_T2_LEN                                           RBA_REG_GPT12_UL(16)

/* RBA_REG_GPT120_T3_T3 (rwh) */
#define RBA_REG_GPT120_T3_T3_POS                                           RBA_REG_GPT12_UL(0)
#define RBA_REG_GPT120_T3_T3_LEN                                           RBA_REG_GPT12_UL(16)

/* RBA_REG_GPT120_T4_T4 (rwh) */
#define RBA_REG_GPT120_T4_T4_POS                                           RBA_REG_GPT12_UL(0)
#define RBA_REG_GPT120_T4_T4_LEN                                           RBA_REG_GPT12_UL(16)

/* RBA_REG_GPT120_T5_T5 (rwh) */
#define RBA_REG_GPT120_T5_T5_POS                                           RBA_REG_GPT12_UL(0)
#define RBA_REG_GPT120_T5_T5_LEN                                           RBA_REG_GPT12_UL(16)

/* RBA_REG_GPT120_T6_T6 (rwh) */
#define RBA_REG_GPT120_T6_T6_POS                                           RBA_REG_GPT12_UL(0)
#define RBA_REG_GPT120_T6_T6_LEN                                           RBA_REG_GPT12_UL(16)

/* RBA_REG_GPT120_OCS_TGS (rw) */
#define RBA_REG_GPT120_OCS_TGS_POS                                         RBA_REG_GPT12_UL(0)
#define RBA_REG_GPT120_OCS_TGS_LEN                                         RBA_REG_GPT12_UL(2)

/* RBA_REG_GPT120_OCS_TGB (rw) */
#define RBA_REG_GPT120_OCS_TGB_POS                                         RBA_REG_GPT12_UL(2)
#define RBA_REG_GPT120_OCS_TGB_LEN                                         RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_OCS_TG_P (w) */
#define RBA_REG_GPT120_OCS_TG_P_POS                                        RBA_REG_GPT12_UL(3)
#define RBA_REG_GPT120_OCS_TG_P_LEN                                        RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_OCS_SUS (rw) */
#define RBA_REG_GPT120_OCS_SUS_POS                                         RBA_REG_GPT12_UL(24)
#define RBA_REG_GPT120_OCS_SUS_LEN                                         RBA_REG_GPT12_UL(4)

/* RBA_REG_GPT120_OCS_SUS_P (w) */
#define RBA_REG_GPT120_OCS_SUS_P_POS                                       RBA_REG_GPT12_UL(28)
#define RBA_REG_GPT120_OCS_SUS_P_LEN                                       RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_OCS_SUSSTA (rh) */
#define RBA_REG_GPT120_OCS_SUSSTA_POS                                      RBA_REG_GPT12_UL(29)
#define RBA_REG_GPT120_OCS_SUSSTA_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_KRSTCLR_CLR (w) */
#define RBA_REG_GPT120_KRSTCLR_CLR_POS                                     RBA_REG_GPT12_UL(0)
#define RBA_REG_GPT120_KRSTCLR_CLR_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_KRST1_RST (rwh) */
#define RBA_REG_GPT120_KRST1_RST_POS                                       RBA_REG_GPT12_UL(0)
#define RBA_REG_GPT120_KRST1_RST_LEN                                       RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_KRST0_RST (rwh) */
#define RBA_REG_GPT120_KRST0_RST_POS                                       RBA_REG_GPT12_UL(0)
#define RBA_REG_GPT120_KRST0_RST_LEN                                       RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_KRST0_RSTSTAT (rw) */
#define RBA_REG_GPT120_KRST0_RSTSTAT_POS                                   RBA_REG_GPT12_UL(1)
#define RBA_REG_GPT120_KRST0_RSTSTAT_LEN                                   RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_ACCEN0_EN0 (rw) */
#define RBA_REG_GPT120_ACCEN0_EN0_POS                                      RBA_REG_GPT12_UL(0)
#define RBA_REG_GPT120_ACCEN0_EN0_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_ACCEN0_EN1 (rw) */
#define RBA_REG_GPT120_ACCEN0_EN1_POS                                      RBA_REG_GPT12_UL(1)
#define RBA_REG_GPT120_ACCEN0_EN1_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_ACCEN0_EN2 (rw) */
#define RBA_REG_GPT120_ACCEN0_EN2_POS                                      RBA_REG_GPT12_UL(2)
#define RBA_REG_GPT120_ACCEN0_EN2_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_ACCEN0_EN3 (rw) */
#define RBA_REG_GPT120_ACCEN0_EN3_POS                                      RBA_REG_GPT12_UL(3)
#define RBA_REG_GPT120_ACCEN0_EN3_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_ACCEN0_EN4 (rw) */
#define RBA_REG_GPT120_ACCEN0_EN4_POS                                      RBA_REG_GPT12_UL(4)
#define RBA_REG_GPT120_ACCEN0_EN4_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_ACCEN0_EN5 (rw) */
#define RBA_REG_GPT120_ACCEN0_EN5_POS                                      RBA_REG_GPT12_UL(5)
#define RBA_REG_GPT120_ACCEN0_EN5_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_ACCEN0_EN6 (rw) */
#define RBA_REG_GPT120_ACCEN0_EN6_POS                                      RBA_REG_GPT12_UL(6)
#define RBA_REG_GPT120_ACCEN0_EN6_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_ACCEN0_EN7 (rw) */
#define RBA_REG_GPT120_ACCEN0_EN7_POS                                      RBA_REG_GPT12_UL(7)
#define RBA_REG_GPT120_ACCEN0_EN7_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_ACCEN0_EN8 (rw) */
#define RBA_REG_GPT120_ACCEN0_EN8_POS                                      RBA_REG_GPT12_UL(8)
#define RBA_REG_GPT120_ACCEN0_EN8_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_ACCEN0_EN9 (rw) */
#define RBA_REG_GPT120_ACCEN0_EN9_POS                                      RBA_REG_GPT12_UL(9)
#define RBA_REG_GPT120_ACCEN0_EN9_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_ACCEN0_EN10 (rw) */
#define RBA_REG_GPT120_ACCEN0_EN10_POS                                     RBA_REG_GPT12_UL(10)
#define RBA_REG_GPT120_ACCEN0_EN10_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_ACCEN0_EN11 (rw) */
#define RBA_REG_GPT120_ACCEN0_EN11_POS                                     RBA_REG_GPT12_UL(11)
#define RBA_REG_GPT120_ACCEN0_EN11_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_ACCEN0_EN12 (rw) */
#define RBA_REG_GPT120_ACCEN0_EN12_POS                                     RBA_REG_GPT12_UL(12)
#define RBA_REG_GPT120_ACCEN0_EN12_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_ACCEN0_EN13 (rw) */
#define RBA_REG_GPT120_ACCEN0_EN13_POS                                     RBA_REG_GPT12_UL(13)
#define RBA_REG_GPT120_ACCEN0_EN13_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_ACCEN0_EN14 (rw) */
#define RBA_REG_GPT120_ACCEN0_EN14_POS                                     RBA_REG_GPT12_UL(14)
#define RBA_REG_GPT120_ACCEN0_EN14_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_ACCEN0_EN15 (rw) */
#define RBA_REG_GPT120_ACCEN0_EN15_POS                                     RBA_REG_GPT12_UL(15)
#define RBA_REG_GPT120_ACCEN0_EN15_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_ACCEN0_EN16 (rw) */
#define RBA_REG_GPT120_ACCEN0_EN16_POS                                     RBA_REG_GPT12_UL(16)
#define RBA_REG_GPT120_ACCEN0_EN16_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_ACCEN0_EN17 (rw) */
#define RBA_REG_GPT120_ACCEN0_EN17_POS                                     RBA_REG_GPT12_UL(17)
#define RBA_REG_GPT120_ACCEN0_EN17_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_ACCEN0_EN18 (rw) */
#define RBA_REG_GPT120_ACCEN0_EN18_POS                                     RBA_REG_GPT12_UL(18)
#define RBA_REG_GPT120_ACCEN0_EN18_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_ACCEN0_EN19 (rw) */
#define RBA_REG_GPT120_ACCEN0_EN19_POS                                     RBA_REG_GPT12_UL(19)
#define RBA_REG_GPT120_ACCEN0_EN19_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_ACCEN0_EN20 (rw) */
#define RBA_REG_GPT120_ACCEN0_EN20_POS                                     RBA_REG_GPT12_UL(20)
#define RBA_REG_GPT120_ACCEN0_EN20_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_ACCEN0_EN21 (rw) */
#define RBA_REG_GPT120_ACCEN0_EN21_POS                                     RBA_REG_GPT12_UL(21)
#define RBA_REG_GPT120_ACCEN0_EN21_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_ACCEN0_EN22 (rw) */
#define RBA_REG_GPT120_ACCEN0_EN22_POS                                     RBA_REG_GPT12_UL(22)
#define RBA_REG_GPT120_ACCEN0_EN22_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_ACCEN0_EN23 (rw) */
#define RBA_REG_GPT120_ACCEN0_EN23_POS                                     RBA_REG_GPT12_UL(23)
#define RBA_REG_GPT120_ACCEN0_EN23_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_ACCEN0_EN24 (rw) */
#define RBA_REG_GPT120_ACCEN0_EN24_POS                                     RBA_REG_GPT12_UL(24)
#define RBA_REG_GPT120_ACCEN0_EN24_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_ACCEN0_EN25 (rw) */
#define RBA_REG_GPT120_ACCEN0_EN25_POS                                     RBA_REG_GPT12_UL(25)
#define RBA_REG_GPT120_ACCEN0_EN25_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_ACCEN0_EN26 (rw) */
#define RBA_REG_GPT120_ACCEN0_EN26_POS                                     RBA_REG_GPT12_UL(26)
#define RBA_REG_GPT120_ACCEN0_EN26_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_ACCEN0_EN27 (rw) */
#define RBA_REG_GPT120_ACCEN0_EN27_POS                                     RBA_REG_GPT12_UL(27)
#define RBA_REG_GPT120_ACCEN0_EN27_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_ACCEN0_EN28 (rw) */
#define RBA_REG_GPT120_ACCEN0_EN28_POS                                     RBA_REG_GPT12_UL(28)
#define RBA_REG_GPT120_ACCEN0_EN28_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_ACCEN0_EN29 (rw) */
#define RBA_REG_GPT120_ACCEN0_EN29_POS                                     RBA_REG_GPT12_UL(29)
#define RBA_REG_GPT120_ACCEN0_EN29_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_ACCEN0_EN30 (rw) */
#define RBA_REG_GPT120_ACCEN0_EN30_POS                                     RBA_REG_GPT12_UL(30)
#define RBA_REG_GPT120_ACCEN0_EN30_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT120_ACCEN0_EN31 (rw) */
#define RBA_REG_GPT120_ACCEN0_EN31_POS                                     RBA_REG_GPT12_UL(31)
#define RBA_REG_GPT120_ACCEN0_EN31_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_CLC_DISR (rw) */
#define RBA_REG_GPT121_CLC_DISR_POS                                        RBA_REG_GPT12_UL(0)
#define RBA_REG_GPT121_CLC_DISR_LEN                                        RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_CLC_DISS (rh) */
#define RBA_REG_GPT121_CLC_DISS_POS                                        RBA_REG_GPT12_UL(1)
#define RBA_REG_GPT121_CLC_DISS_LEN                                        RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_CLC_EDIS (rw) */
#define RBA_REG_GPT121_CLC_EDIS_POS                                        RBA_REG_GPT12_UL(3)
#define RBA_REG_GPT121_CLC_EDIS_LEN                                        RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_PISEL_IST2IN (rw) */
#define RBA_REG_GPT121_PISEL_IST2IN_POS                                    RBA_REG_GPT12_UL(0)
#define RBA_REG_GPT121_PISEL_IST2IN_LEN                                    RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_PISEL_IST2EUD (rw) */
#define RBA_REG_GPT121_PISEL_IST2EUD_POS                                   RBA_REG_GPT12_UL(1)
#define RBA_REG_GPT121_PISEL_IST2EUD_LEN                                   RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_PISEL_IST3IN (rw) */
#define RBA_REG_GPT121_PISEL_IST3IN_POS                                    RBA_REG_GPT12_UL(2)
#define RBA_REG_GPT121_PISEL_IST3IN_LEN                                    RBA_REG_GPT12_UL(2)

/* RBA_REG_GPT121_PISEL_IST3EUD (rw) */
#define RBA_REG_GPT121_PISEL_IST3EUD_POS                                   RBA_REG_GPT12_UL(4)
#define RBA_REG_GPT121_PISEL_IST3EUD_LEN                                   RBA_REG_GPT12_UL(2)

/* RBA_REG_GPT121_PISEL_IST4IN (rw) */
#define RBA_REG_GPT121_PISEL_IST4IN_POS                                    RBA_REG_GPT12_UL(6)
#define RBA_REG_GPT121_PISEL_IST4IN_LEN                                    RBA_REG_GPT12_UL(2)

/* RBA_REG_GPT121_PISEL_IST4EUD (rw) */
#define RBA_REG_GPT121_PISEL_IST4EUD_POS                                   RBA_REG_GPT12_UL(8)
#define RBA_REG_GPT121_PISEL_IST4EUD_LEN                                   RBA_REG_GPT12_UL(2)

/* RBA_REG_GPT121_PISEL_IST5IN (rw) */
#define RBA_REG_GPT121_PISEL_IST5IN_POS                                    RBA_REG_GPT12_UL(10)
#define RBA_REG_GPT121_PISEL_IST5IN_LEN                                    RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_PISEL_IST5EUD (rw) */
#define RBA_REG_GPT121_PISEL_IST5EUD_POS                                   RBA_REG_GPT12_UL(11)
#define RBA_REG_GPT121_PISEL_IST5EUD_LEN                                   RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_PISEL_IST6IN (rw) */
#define RBA_REG_GPT121_PISEL_IST6IN_POS                                    RBA_REG_GPT12_UL(12)
#define RBA_REG_GPT121_PISEL_IST6IN_LEN                                    RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_PISEL_IST6EUD (rw) */
#define RBA_REG_GPT121_PISEL_IST6EUD_POS                                   RBA_REG_GPT12_UL(13)
#define RBA_REG_GPT121_PISEL_IST6EUD_LEN                                   RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_PISEL_ISCAPIN (rw) */
#define RBA_REG_GPT121_PISEL_ISCAPIN_POS                                   RBA_REG_GPT12_UL(14)
#define RBA_REG_GPT121_PISEL_ISCAPIN_LEN                                   RBA_REG_GPT12_UL(2)

/* RBA_REG_GPT121_ID_MODREV (r) */
#define RBA_REG_GPT121_ID_MODREV_POS                                       RBA_REG_GPT12_UL(0)
#define RBA_REG_GPT121_ID_MODREV_LEN                                       RBA_REG_GPT12_UL(8)

/* RBA_REG_GPT121_ID_MODTYPE (r) */
#define RBA_REG_GPT121_ID_MODTYPE_POS                                      RBA_REG_GPT12_UL(8)
#define RBA_REG_GPT121_ID_MODTYPE_LEN                                      RBA_REG_GPT12_UL(8)

/* RBA_REG_GPT121_ID_MODNUMBER (r) */
#define RBA_REG_GPT121_ID_MODNUMBER_POS                                    RBA_REG_GPT12_UL(16)
#define RBA_REG_GPT121_ID_MODNUMBER_LEN                                    RBA_REG_GPT12_UL(16)

/* RBA_REG_GPT121_T2CON_T2I (rw) */
#define RBA_REG_GPT121_T2CON_T2I_POS                                       RBA_REG_GPT12_UL(0)
#define RBA_REG_GPT121_T2CON_T2I_LEN                                       RBA_REG_GPT12_UL(3)

/* RBA_REG_GPT121_T2CON_T2M (rw) */
#define RBA_REG_GPT121_T2CON_T2M_POS                                       RBA_REG_GPT12_UL(3)
#define RBA_REG_GPT121_T2CON_T2M_LEN                                       RBA_REG_GPT12_UL(3)

/* RBA_REG_GPT121_T2CON_T2R (rw) */
#define RBA_REG_GPT121_T2CON_T2R_POS                                       RBA_REG_GPT12_UL(6)
#define RBA_REG_GPT121_T2CON_T2R_LEN                                       RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_T2CON_T2UD (rw) */
#define RBA_REG_GPT121_T2CON_T2UD_POS                                      RBA_REG_GPT12_UL(7)
#define RBA_REG_GPT121_T2CON_T2UD_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_T2CON_T2UDE (rw) */
#define RBA_REG_GPT121_T2CON_T2UDE_POS                                     RBA_REG_GPT12_UL(8)
#define RBA_REG_GPT121_T2CON_T2UDE_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_T2CON_T2RC (rw) */
#define RBA_REG_GPT121_T2CON_T2RC_POS                                      RBA_REG_GPT12_UL(9)
#define RBA_REG_GPT121_T2CON_T2RC_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_T2CON_T2IRDIS (rw) */
#define RBA_REG_GPT121_T2CON_T2IRDIS_POS                                   RBA_REG_GPT12_UL(12)
#define RBA_REG_GPT121_T2CON_T2IRDIS_LEN                                   RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_T2CON_T2EDGE (rwh) */
#define RBA_REG_GPT121_T2CON_T2EDGE_POS                                    RBA_REG_GPT12_UL(13)
#define RBA_REG_GPT121_T2CON_T2EDGE_LEN                                    RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_T2CON_T2CHDIR (rwh) */
#define RBA_REG_GPT121_T2CON_T2CHDIR_POS                                   RBA_REG_GPT12_UL(14)
#define RBA_REG_GPT121_T2CON_T2CHDIR_LEN                                   RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_T2CON_T2RDIR (rh) */
#define RBA_REG_GPT121_T2CON_T2RDIR_POS                                    RBA_REG_GPT12_UL(15)
#define RBA_REG_GPT121_T2CON_T2RDIR_LEN                                    RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_T3CON_T3I (rw) */
#define RBA_REG_GPT121_T3CON_T3I_POS                                       RBA_REG_GPT12_UL(0)
#define RBA_REG_GPT121_T3CON_T3I_LEN                                       RBA_REG_GPT12_UL(3)

/* RBA_REG_GPT121_T3CON_T3M (rw) */
#define RBA_REG_GPT121_T3CON_T3M_POS                                       RBA_REG_GPT12_UL(3)
#define RBA_REG_GPT121_T3CON_T3M_LEN                                       RBA_REG_GPT12_UL(3)

/* RBA_REG_GPT121_T3CON_T3R (rw) */
#define RBA_REG_GPT121_T3CON_T3R_POS                                       RBA_REG_GPT12_UL(6)
#define RBA_REG_GPT121_T3CON_T3R_LEN                                       RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_T3CON_T3UD (rw) */
#define RBA_REG_GPT121_T3CON_T3UD_POS                                      RBA_REG_GPT12_UL(7)
#define RBA_REG_GPT121_T3CON_T3UD_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_T3CON_T3UDE (rw) */
#define RBA_REG_GPT121_T3CON_T3UDE_POS                                     RBA_REG_GPT12_UL(8)
#define RBA_REG_GPT121_T3CON_T3UDE_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_T3CON_T3OE (rw) */
#define RBA_REG_GPT121_T3CON_T3OE_POS                                      RBA_REG_GPT12_UL(9)
#define RBA_REG_GPT121_T3CON_T3OE_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_T3CON_T3OTL (rwh) */
#define RBA_REG_GPT121_T3CON_T3OTL_POS                                     RBA_REG_GPT12_UL(10)
#define RBA_REG_GPT121_T3CON_T3OTL_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_T3CON_BPS1 (rw) */
#define RBA_REG_GPT121_T3CON_BPS1_POS                                      RBA_REG_GPT12_UL(11)
#define RBA_REG_GPT121_T3CON_BPS1_LEN                                      RBA_REG_GPT12_UL(2)

/* RBA_REG_GPT121_T3CON_T3EDGE (rwh) */
#define RBA_REG_GPT121_T3CON_T3EDGE_POS                                    RBA_REG_GPT12_UL(13)
#define RBA_REG_GPT121_T3CON_T3EDGE_LEN                                    RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_T3CON_T3CHDIR (rwh) */
#define RBA_REG_GPT121_T3CON_T3CHDIR_POS                                   RBA_REG_GPT12_UL(14)
#define RBA_REG_GPT121_T3CON_T3CHDIR_LEN                                   RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_T3CON_T3RDIR (rh) */
#define RBA_REG_GPT121_T3CON_T3RDIR_POS                                    RBA_REG_GPT12_UL(15)
#define RBA_REG_GPT121_T3CON_T3RDIR_LEN                                    RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_T4CON_T4I (rw) */
#define RBA_REG_GPT121_T4CON_T4I_POS                                       RBA_REG_GPT12_UL(0)
#define RBA_REG_GPT121_T4CON_T4I_LEN                                       RBA_REG_GPT12_UL(3)

/* RBA_REG_GPT121_T4CON_T4M (rw) */
#define RBA_REG_GPT121_T4CON_T4M_POS                                       RBA_REG_GPT12_UL(3)
#define RBA_REG_GPT121_T4CON_T4M_LEN                                       RBA_REG_GPT12_UL(3)

/* RBA_REG_GPT121_T4CON_T4R (rw) */
#define RBA_REG_GPT121_T4CON_T4R_POS                                       RBA_REG_GPT12_UL(6)
#define RBA_REG_GPT121_T4CON_T4R_LEN                                       RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_T4CON_T4UD (rw) */
#define RBA_REG_GPT121_T4CON_T4UD_POS                                      RBA_REG_GPT12_UL(7)
#define RBA_REG_GPT121_T4CON_T4UD_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_T4CON_T4UDE (rw) */
#define RBA_REG_GPT121_T4CON_T4UDE_POS                                     RBA_REG_GPT12_UL(8)
#define RBA_REG_GPT121_T4CON_T4UDE_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_T4CON_T4RC (rw) */
#define RBA_REG_GPT121_T4CON_T4RC_POS                                      RBA_REG_GPT12_UL(9)
#define RBA_REG_GPT121_T4CON_T4RC_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_T4CON_CLRT2EN (rw) */
#define RBA_REG_GPT121_T4CON_CLRT2EN_POS                                   RBA_REG_GPT12_UL(10)
#define RBA_REG_GPT121_T4CON_CLRT2EN_LEN                                   RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_T4CON_CLRT3EN (rw) */
#define RBA_REG_GPT121_T4CON_CLRT3EN_POS                                   RBA_REG_GPT12_UL(11)
#define RBA_REG_GPT121_T4CON_CLRT3EN_LEN                                   RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_T4CON_T4IRDIS (rw) */
#define RBA_REG_GPT121_T4CON_T4IRDIS_POS                                   RBA_REG_GPT12_UL(12)
#define RBA_REG_GPT121_T4CON_T4IRDIS_LEN                                   RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_T4CON_T4EDGE (rwh) */
#define RBA_REG_GPT121_T4CON_T4EDGE_POS                                    RBA_REG_GPT12_UL(13)
#define RBA_REG_GPT121_T4CON_T4EDGE_LEN                                    RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_T4CON_T4CHDIR (rwh) */
#define RBA_REG_GPT121_T4CON_T4CHDIR_POS                                   RBA_REG_GPT12_UL(14)
#define RBA_REG_GPT121_T4CON_T4CHDIR_LEN                                   RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_T4CON_T4RDIR (rh) */
#define RBA_REG_GPT121_T4CON_T4RDIR_POS                                    RBA_REG_GPT12_UL(15)
#define RBA_REG_GPT121_T4CON_T4RDIR_LEN                                    RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_T5CON_T5I (rw) */
#define RBA_REG_GPT121_T5CON_T5I_POS                                       RBA_REG_GPT12_UL(0)
#define RBA_REG_GPT121_T5CON_T5I_LEN                                       RBA_REG_GPT12_UL(3)

/* RBA_REG_GPT121_T5CON_T5M (rw) */
#define RBA_REG_GPT121_T5CON_T5M_POS                                       RBA_REG_GPT12_UL(3)
#define RBA_REG_GPT121_T5CON_T5M_LEN                                       RBA_REG_GPT12_UL(3)

/* RBA_REG_GPT121_T5CON_T5R (rw) */
#define RBA_REG_GPT121_T5CON_T5R_POS                                       RBA_REG_GPT12_UL(6)
#define RBA_REG_GPT121_T5CON_T5R_LEN                                       RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_T5CON_T5UD (rw) */
#define RBA_REG_GPT121_T5CON_T5UD_POS                                      RBA_REG_GPT12_UL(7)
#define RBA_REG_GPT121_T5CON_T5UD_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_T5CON_T5UDE (rw) */
#define RBA_REG_GPT121_T5CON_T5UDE_POS                                     RBA_REG_GPT12_UL(8)
#define RBA_REG_GPT121_T5CON_T5UDE_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_T5CON_T5RC (rw) */
#define RBA_REG_GPT121_T5CON_T5RC_POS                                      RBA_REG_GPT12_UL(9)
#define RBA_REG_GPT121_T5CON_T5RC_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_T5CON_CT3 (rw) */
#define RBA_REG_GPT121_T5CON_CT3_POS                                       RBA_REG_GPT12_UL(10)
#define RBA_REG_GPT121_T5CON_CT3_LEN                                       RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_T5CON_T5CC (rw) */
#define RBA_REG_GPT121_T5CON_T5CC_POS                                      RBA_REG_GPT12_UL(11)
#define RBA_REG_GPT121_T5CON_T5CC_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_T5CON_CI (rw) */
#define RBA_REG_GPT121_T5CON_CI_POS                                        RBA_REG_GPT12_UL(12)
#define RBA_REG_GPT121_T5CON_CI_LEN                                        RBA_REG_GPT12_UL(2)

/* RBA_REG_GPT121_T5CON_T5CLR (rw) */
#define RBA_REG_GPT121_T5CON_T5CLR_POS                                     RBA_REG_GPT12_UL(14)
#define RBA_REG_GPT121_T5CON_T5CLR_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_T5CON_T5SC (rw) */
#define RBA_REG_GPT121_T5CON_T5SC_POS                                      RBA_REG_GPT12_UL(15)
#define RBA_REG_GPT121_T5CON_T5SC_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_T6CON_T6I (rw) */
#define RBA_REG_GPT121_T6CON_T6I_POS                                       RBA_REG_GPT12_UL(0)
#define RBA_REG_GPT121_T6CON_T6I_LEN                                       RBA_REG_GPT12_UL(3)

/* RBA_REG_GPT121_T6CON_T6M (rw) */
#define RBA_REG_GPT121_T6CON_T6M_POS                                       RBA_REG_GPT12_UL(3)
#define RBA_REG_GPT121_T6CON_T6M_LEN                                       RBA_REG_GPT12_UL(3)

/* RBA_REG_GPT121_T6CON_T6R (rw) */
#define RBA_REG_GPT121_T6CON_T6R_POS                                       RBA_REG_GPT12_UL(6)
#define RBA_REG_GPT121_T6CON_T6R_LEN                                       RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_T6CON_T6UD (rw) */
#define RBA_REG_GPT121_T6CON_T6UD_POS                                      RBA_REG_GPT12_UL(7)
#define RBA_REG_GPT121_T6CON_T6UD_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_T6CON_T6UDE (rw) */
#define RBA_REG_GPT121_T6CON_T6UDE_POS                                     RBA_REG_GPT12_UL(8)
#define RBA_REG_GPT121_T6CON_T6UDE_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_T6CON_T6OE (rw) */
#define RBA_REG_GPT121_T6CON_T6OE_POS                                      RBA_REG_GPT12_UL(9)
#define RBA_REG_GPT121_T6CON_T6OE_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_T6CON_T6OTL (rwh) */
#define RBA_REG_GPT121_T6CON_T6OTL_POS                                     RBA_REG_GPT12_UL(10)
#define RBA_REG_GPT121_T6CON_T6OTL_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_T6CON_BPS2 (rw) */
#define RBA_REG_GPT121_T6CON_BPS2_POS                                      RBA_REG_GPT12_UL(11)
#define RBA_REG_GPT121_T6CON_BPS2_LEN                                      RBA_REG_GPT12_UL(2)

/* RBA_REG_GPT121_T6CON_T6CLR (rw) */
#define RBA_REG_GPT121_T6CON_T6CLR_POS                                     RBA_REG_GPT12_UL(14)
#define RBA_REG_GPT121_T6CON_T6CLR_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_T6CON_T6SR (rw) */
#define RBA_REG_GPT121_T6CON_T6SR_POS                                      RBA_REG_GPT12_UL(15)
#define RBA_REG_GPT121_T6CON_T6SR_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_CAPREL_CAPREL (rwh) */
#define RBA_REG_GPT121_CAPREL_CAPREL_POS                                   RBA_REG_GPT12_UL(0)
#define RBA_REG_GPT121_CAPREL_CAPREL_LEN                                   RBA_REG_GPT12_UL(16)

/* RBA_REG_GPT121_T2_T2 (rwh) */
#define RBA_REG_GPT121_T2_T2_POS                                           RBA_REG_GPT12_UL(0)
#define RBA_REG_GPT121_T2_T2_LEN                                           RBA_REG_GPT12_UL(16)

/* RBA_REG_GPT121_T3_T3 (rwh) */
#define RBA_REG_GPT121_T3_T3_POS                                           RBA_REG_GPT12_UL(0)
#define RBA_REG_GPT121_T3_T3_LEN                                           RBA_REG_GPT12_UL(16)

/* RBA_REG_GPT121_T4_T4 (rwh) */
#define RBA_REG_GPT121_T4_T4_POS                                           RBA_REG_GPT12_UL(0)
#define RBA_REG_GPT121_T4_T4_LEN                                           RBA_REG_GPT12_UL(16)

/* RBA_REG_GPT121_T5_T5 (rwh) */
#define RBA_REG_GPT121_T5_T5_POS                                           RBA_REG_GPT12_UL(0)
#define RBA_REG_GPT121_T5_T5_LEN                                           RBA_REG_GPT12_UL(16)

/* RBA_REG_GPT121_T6_T6 (rwh) */
#define RBA_REG_GPT121_T6_T6_POS                                           RBA_REG_GPT12_UL(0)
#define RBA_REG_GPT121_T6_T6_LEN                                           RBA_REG_GPT12_UL(16)

/* RBA_REG_GPT121_OCS_TGS (rw) */
#define RBA_REG_GPT121_OCS_TGS_POS                                         RBA_REG_GPT12_UL(0)
#define RBA_REG_GPT121_OCS_TGS_LEN                                         RBA_REG_GPT12_UL(2)

/* RBA_REG_GPT121_OCS_TGB (rw) */
#define RBA_REG_GPT121_OCS_TGB_POS                                         RBA_REG_GPT12_UL(2)
#define RBA_REG_GPT121_OCS_TGB_LEN                                         RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_OCS_TG_P (w) */
#define RBA_REG_GPT121_OCS_TG_P_POS                                        RBA_REG_GPT12_UL(3)
#define RBA_REG_GPT121_OCS_TG_P_LEN                                        RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_OCS_SUS (rw) */
#define RBA_REG_GPT121_OCS_SUS_POS                                         RBA_REG_GPT12_UL(24)
#define RBA_REG_GPT121_OCS_SUS_LEN                                         RBA_REG_GPT12_UL(4)

/* RBA_REG_GPT121_OCS_SUS_P (w) */
#define RBA_REG_GPT121_OCS_SUS_P_POS                                       RBA_REG_GPT12_UL(28)
#define RBA_REG_GPT121_OCS_SUS_P_LEN                                       RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_OCS_SUSSTA (rh) */
#define RBA_REG_GPT121_OCS_SUSSTA_POS                                      RBA_REG_GPT12_UL(29)
#define RBA_REG_GPT121_OCS_SUSSTA_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_KRSTCLR_CLR (w) */
#define RBA_REG_GPT121_KRSTCLR_CLR_POS                                     RBA_REG_GPT12_UL(0)
#define RBA_REG_GPT121_KRSTCLR_CLR_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_KRST1_RST (rwh) */
#define RBA_REG_GPT121_KRST1_RST_POS                                       RBA_REG_GPT12_UL(0)
#define RBA_REG_GPT121_KRST1_RST_LEN                                       RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_KRST0_RST (rwh) */
#define RBA_REG_GPT121_KRST0_RST_POS                                       RBA_REG_GPT12_UL(0)
#define RBA_REG_GPT121_KRST0_RST_LEN                                       RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_KRST0_RSTSTAT (rw) */
#define RBA_REG_GPT121_KRST0_RSTSTAT_POS                                   RBA_REG_GPT12_UL(1)
#define RBA_REG_GPT121_KRST0_RSTSTAT_LEN                                   RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_ACCEN0_EN0 (rw) */
#define RBA_REG_GPT121_ACCEN0_EN0_POS                                      RBA_REG_GPT12_UL(0)
#define RBA_REG_GPT121_ACCEN0_EN0_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_ACCEN0_EN1 (rw) */
#define RBA_REG_GPT121_ACCEN0_EN1_POS                                      RBA_REG_GPT12_UL(1)
#define RBA_REG_GPT121_ACCEN0_EN1_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_ACCEN0_EN2 (rw) */
#define RBA_REG_GPT121_ACCEN0_EN2_POS                                      RBA_REG_GPT12_UL(2)
#define RBA_REG_GPT121_ACCEN0_EN2_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_ACCEN0_EN3 (rw) */
#define RBA_REG_GPT121_ACCEN0_EN3_POS                                      RBA_REG_GPT12_UL(3)
#define RBA_REG_GPT121_ACCEN0_EN3_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_ACCEN0_EN4 (rw) */
#define RBA_REG_GPT121_ACCEN0_EN4_POS                                      RBA_REG_GPT12_UL(4)
#define RBA_REG_GPT121_ACCEN0_EN4_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_ACCEN0_EN5 (rw) */
#define RBA_REG_GPT121_ACCEN0_EN5_POS                                      RBA_REG_GPT12_UL(5)
#define RBA_REG_GPT121_ACCEN0_EN5_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_ACCEN0_EN6 (rw) */
#define RBA_REG_GPT121_ACCEN0_EN6_POS                                      RBA_REG_GPT12_UL(6)
#define RBA_REG_GPT121_ACCEN0_EN6_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_ACCEN0_EN7 (rw) */
#define RBA_REG_GPT121_ACCEN0_EN7_POS                                      RBA_REG_GPT12_UL(7)
#define RBA_REG_GPT121_ACCEN0_EN7_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_ACCEN0_EN8 (rw) */
#define RBA_REG_GPT121_ACCEN0_EN8_POS                                      RBA_REG_GPT12_UL(8)
#define RBA_REG_GPT121_ACCEN0_EN8_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_ACCEN0_EN9 (rw) */
#define RBA_REG_GPT121_ACCEN0_EN9_POS                                      RBA_REG_GPT12_UL(9)
#define RBA_REG_GPT121_ACCEN0_EN9_LEN                                      RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_ACCEN0_EN10 (rw) */
#define RBA_REG_GPT121_ACCEN0_EN10_POS                                     RBA_REG_GPT12_UL(10)
#define RBA_REG_GPT121_ACCEN0_EN10_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_ACCEN0_EN11 (rw) */
#define RBA_REG_GPT121_ACCEN0_EN11_POS                                     RBA_REG_GPT12_UL(11)
#define RBA_REG_GPT121_ACCEN0_EN11_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_ACCEN0_EN12 (rw) */
#define RBA_REG_GPT121_ACCEN0_EN12_POS                                     RBA_REG_GPT12_UL(12)
#define RBA_REG_GPT121_ACCEN0_EN12_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_ACCEN0_EN13 (rw) */
#define RBA_REG_GPT121_ACCEN0_EN13_POS                                     RBA_REG_GPT12_UL(13)
#define RBA_REG_GPT121_ACCEN0_EN13_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_ACCEN0_EN14 (rw) */
#define RBA_REG_GPT121_ACCEN0_EN14_POS                                     RBA_REG_GPT12_UL(14)
#define RBA_REG_GPT121_ACCEN0_EN14_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_ACCEN0_EN15 (rw) */
#define RBA_REG_GPT121_ACCEN0_EN15_POS                                     RBA_REG_GPT12_UL(15)
#define RBA_REG_GPT121_ACCEN0_EN15_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_ACCEN0_EN16 (rw) */
#define RBA_REG_GPT121_ACCEN0_EN16_POS                                     RBA_REG_GPT12_UL(16)
#define RBA_REG_GPT121_ACCEN0_EN16_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_ACCEN0_EN17 (rw) */
#define RBA_REG_GPT121_ACCEN0_EN17_POS                                     RBA_REG_GPT12_UL(17)
#define RBA_REG_GPT121_ACCEN0_EN17_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_ACCEN0_EN18 (rw) */
#define RBA_REG_GPT121_ACCEN0_EN18_POS                                     RBA_REG_GPT12_UL(18)
#define RBA_REG_GPT121_ACCEN0_EN18_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_ACCEN0_EN19 (rw) */
#define RBA_REG_GPT121_ACCEN0_EN19_POS                                     RBA_REG_GPT12_UL(19)
#define RBA_REG_GPT121_ACCEN0_EN19_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_ACCEN0_EN20 (rw) */
#define RBA_REG_GPT121_ACCEN0_EN20_POS                                     RBA_REG_GPT12_UL(20)
#define RBA_REG_GPT121_ACCEN0_EN20_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_ACCEN0_EN21 (rw) */
#define RBA_REG_GPT121_ACCEN0_EN21_POS                                     RBA_REG_GPT12_UL(21)
#define RBA_REG_GPT121_ACCEN0_EN21_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_ACCEN0_EN22 (rw) */
#define RBA_REG_GPT121_ACCEN0_EN22_POS                                     RBA_REG_GPT12_UL(22)
#define RBA_REG_GPT121_ACCEN0_EN22_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_ACCEN0_EN23 (rw) */
#define RBA_REG_GPT121_ACCEN0_EN23_POS                                     RBA_REG_GPT12_UL(23)
#define RBA_REG_GPT121_ACCEN0_EN23_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_ACCEN0_EN24 (rw) */
#define RBA_REG_GPT121_ACCEN0_EN24_POS                                     RBA_REG_GPT12_UL(24)
#define RBA_REG_GPT121_ACCEN0_EN24_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_ACCEN0_EN25 (rw) */
#define RBA_REG_GPT121_ACCEN0_EN25_POS                                     RBA_REG_GPT12_UL(25)
#define RBA_REG_GPT121_ACCEN0_EN25_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_ACCEN0_EN26 (rw) */
#define RBA_REG_GPT121_ACCEN0_EN26_POS                                     RBA_REG_GPT12_UL(26)
#define RBA_REG_GPT121_ACCEN0_EN26_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_ACCEN0_EN27 (rw) */
#define RBA_REG_GPT121_ACCEN0_EN27_POS                                     RBA_REG_GPT12_UL(27)
#define RBA_REG_GPT121_ACCEN0_EN27_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_ACCEN0_EN28 (rw) */
#define RBA_REG_GPT121_ACCEN0_EN28_POS                                     RBA_REG_GPT12_UL(28)
#define RBA_REG_GPT121_ACCEN0_EN28_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_ACCEN0_EN29 (rw) */
#define RBA_REG_GPT121_ACCEN0_EN29_POS                                     RBA_REG_GPT12_UL(29)
#define RBA_REG_GPT121_ACCEN0_EN29_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_ACCEN0_EN30 (rw) */
#define RBA_REG_GPT121_ACCEN0_EN30_POS                                     RBA_REG_GPT12_UL(30)
#define RBA_REG_GPT121_ACCEN0_EN30_LEN                                     RBA_REG_GPT12_UL(1)

/* RBA_REG_GPT121_ACCEN0_EN31 (rw) */
#define RBA_REG_GPT121_ACCEN0_EN31_POS                                     RBA_REG_GPT12_UL(31)
#define RBA_REG_GPT121_ACCEN0_EN31_LEN                                     RBA_REG_GPT12_UL(1)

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
