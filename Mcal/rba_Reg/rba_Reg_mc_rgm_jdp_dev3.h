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

#ifndef RBA_MC_RGM_JDP_DEV3_H
#define RBA_MC_RGM_JDP_DEV3_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_MC_RGM_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module MC_RGM on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 DES;                                             //[0xFFFA8000] : Destructive Event Status
    volatile uint32 RESERVED0[3];                                    //[0xFFFA8004...0xFFFA800F] : reserved space
    volatile uint32 DERD;                                            //[0xFFFA8010] : Destructive Event Reset Disable
    volatile uint32 RESERVED1[3];                                    //[0xFFFA8014...0xFFFA801F] : reserved space
    volatile uint32 DEAR;                                            //[0xFFFA8020] : Destructive Event Alternate Request
    volatile uint32 RESERVED2[3];                                    //[0xFFFA8024...0xFFFA802F] : reserved space
    volatile uint32 DBRE;                                            //[0xFFFA8030] : Destructive Bidirectional Reset Enable
    volatile uint32 RESERVED3[179];                                  //[0xFFFA8034...0xFFFA82FF] : reserved space
    volatile uint32 FES;                                             //[0xFFFA8300] : Functional Event Status
    volatile uint32 RESERVED4[3];                                    //[0xFFFA8304...0xFFFA830F] : reserved space
    volatile uint32 FERD;                                            //[0xFFFA8310] : 'Functional Event Reset Disable
    volatile uint32 RESERVED5[3];                                    //[0xFFFA8314...0xFFFA831F] : reserved space
    volatile uint32 FEAR;                                            //[0xFFFA8320] : Functional Event Alternate Request
    volatile uint32 RESERVED6[3];                                    //[0xFFFA8324...0xFFFA832F] : reserved space
    volatile uint32 FBRE;                                            //[0xFFFA8330] : Functional Bidirectional Reset Enable
    volatile uint32 RESERVED7[3];                                    //[0xFFFA8334...0xFFFA833F] : reserved space
    volatile uint32 FESS;                                            //[0xFFFA8340] : Functional Event Short Sequence
    volatile uint32 RESERVED8[176];                                  //[0xFFFA8344...0xFFFA8603] : reserved space
    volatile uint8 FRET;                                             //[0xFFFA8604] : Functional Reset Threshold
    volatile uint8 RESERVED9[3];                                     //[0xFFFA8605...0xFFFA8607] : reserved space
    volatile uint8 DRET;                                             //[0xFFFA8608] : Destructive Reset Escalation Threshold
    volatile uint8 RESERVED10[3];                                    //[0xFFFA8609...0xFFFA860B] : reserved space
    volatile uint8 EROEC;                                            //[0xFFFA860C] : External Reset Output Extension Control
    volatile uint8 RESERVED11[3];                                    //[0xFFFA860D...0xFFFA860F] : reserved space
    volatile uint32 PRST[8];                                         //[0xFFFA8610...0xFFFA862F] : Peripheral Reset 0
} rba_Reg_MC_RGM_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_MC_RGM_tst MC_RGM        RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_MC_RGM_DES_F_POR (RW) */
#define RBA_REG_MC_RGM_DES_F_POR_POS                                       RBA_REG_MC_RGM_UL(0)
#define RBA_REG_MC_RGM_DES_F_POR_LEN                                       RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DES_F_PORST (RW) */
#define RBA_REG_MC_RGM_DES_F_PORST_POS                                     RBA_REG_MC_RGM_UL(1)
#define RBA_REG_MC_RGM_DES_F_PORST_LEN                                     RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DES_F_SOFT_DEST (RW) */
#define RBA_REG_MC_RGM_DES_F_SOFT_DEST_POS                                 RBA_REG_MC_RGM_UL(3)
#define RBA_REG_MC_RGM_DES_F_SOFT_DEST_LEN                                 RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DES_F_FFRR (RW) */
#define RBA_REG_MC_RGM_DES_F_FFRR_POS                                      RBA_REG_MC_RGM_UL(4)
#define RBA_REG_MC_RGM_DES_F_FFRR_LEN                                      RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DES_F_SUF (W1C) */
#define RBA_REG_MC_RGM_DES_F_SUF_POS                                       RBA_REG_MC_RGM_UL(5)
#define RBA_REG_MC_RGM_DES_F_SUF_LEN                                       RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DES_F_EDR (W1C) */
#define RBA_REG_MC_RGM_DES_F_EDR_POS                                       RBA_REG_MC_RGM_UL(8)
#define RBA_REG_MC_RGM_DES_F_EDR_LEN                                       RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DES_F_FIF (W1C) */
#define RBA_REG_MC_RGM_DES_F_FIF_POS                                       RBA_REG_MC_RGM_UL(9)
#define RBA_REG_MC_RGM_DES_F_FIF_LEN                                       RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DES_F_JTAG_DEST (W1C) */
#define RBA_REG_MC_RGM_DES_F_JTAG_DEST_POS                                 RBA_REG_MC_RGM_UL(10)
#define RBA_REG_MC_RGM_DES_F_JTAG_DEST_LEN                                 RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DES_F_HSM_DEST (RW) */
#define RBA_REG_MC_RGM_DES_F_HSM_DEST_POS                                  RBA_REG_MC_RGM_UL(15)
#define RBA_REG_MC_RGM_DES_F_HSM_DEST_LEN                                  RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DES_F_TSR_DEST (RW) */
#define RBA_REG_MC_RGM_DES_F_TSR_DEST_POS                                  RBA_REG_MC_RGM_UL(23)
#define RBA_REG_MC_RGM_DES_F_TSR_DEST_LEN                                  RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DES_F_VOR_DEST (RW) */
#define RBA_REG_MC_RGM_DES_F_VOR_DEST_POS                                  RBA_REG_MC_RGM_UL(24)
#define RBA_REG_MC_RGM_DES_F_VOR_DEST_LEN                                  RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DERD_D_POR (RW) */
#define RBA_REG_MC_RGM_DERD_D_POR_POS                                      RBA_REG_MC_RGM_UL(0)
#define RBA_REG_MC_RGM_DERD_D_POR_LEN                                      RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DERD_D_PORST (RW) */
#define RBA_REG_MC_RGM_DERD_D_PORST_POS                                    RBA_REG_MC_RGM_UL(1)
#define RBA_REG_MC_RGM_DERD_D_PORST_LEN                                    RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DERD_D_SOFT_DEST (RW) */
#define RBA_REG_MC_RGM_DERD_D_SOFT_DEST_POS                                RBA_REG_MC_RGM_UL(3)
#define RBA_REG_MC_RGM_DERD_D_SOFT_DEST_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DERD_D_FFRR (RW) */
#define RBA_REG_MC_RGM_DERD_D_FFRR_POS                                     RBA_REG_MC_RGM_UL(4)
#define RBA_REG_MC_RGM_DERD_D_FFRR_LEN                                     RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DERD_D_SUF (RO) */
#define RBA_REG_MC_RGM_DERD_D_SUF_POS                                      RBA_REG_MC_RGM_UL(5)
#define RBA_REG_MC_RGM_DERD_D_SUF_LEN                                      RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DERD_D_EDR (RO) */
#define RBA_REG_MC_RGM_DERD_D_EDR_POS                                      RBA_REG_MC_RGM_UL(8)
#define RBA_REG_MC_RGM_DERD_D_EDR_LEN                                      RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DERD_D_FIF (RO) */
#define RBA_REG_MC_RGM_DERD_D_FIF_POS                                      RBA_REG_MC_RGM_UL(9)
#define RBA_REG_MC_RGM_DERD_D_FIF_LEN                                      RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DERD_D_JTAG_DEST (RO) */
#define RBA_REG_MC_RGM_DERD_D_JTAG_DEST_POS                                RBA_REG_MC_RGM_UL(10)
#define RBA_REG_MC_RGM_DERD_D_JTAG_DEST_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DERD_D_HSM_DEST (RW) */
#define RBA_REG_MC_RGM_DERD_D_HSM_DEST_POS                                 RBA_REG_MC_RGM_UL(15)
#define RBA_REG_MC_RGM_DERD_D_HSM_DEST_LEN                                 RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DERD_D_TSR_DEST (RW) */
#define RBA_REG_MC_RGM_DERD_D_TSR_DEST_POS                                 RBA_REG_MC_RGM_UL(23)
#define RBA_REG_MC_RGM_DERD_D_TSR_DEST_LEN                                 RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DERD_D_VOR_DEST (RW) */
#define RBA_REG_MC_RGM_DERD_D_VOR_DEST_POS                                 RBA_REG_MC_RGM_UL(24)
#define RBA_REG_MC_RGM_DERD_D_VOR_DEST_LEN                                 RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DEAR_AR_PORST (RW) */
#define RBA_REG_MC_RGM_DEAR_AR_PORST_POS                                   RBA_REG_MC_RGM_UL(1)
#define RBA_REG_MC_RGM_DEAR_AR_PORST_LEN                                   RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DEAR_AR_TSR_DEST (RW) */
#define RBA_REG_MC_RGM_DEAR_AR_TSR_DEST_POS                                RBA_REG_MC_RGM_UL(23)
#define RBA_REG_MC_RGM_DEAR_AR_TSR_DEST_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DBRE_BE_POR (RW) */
#define RBA_REG_MC_RGM_DBRE_BE_POR_POS                                     RBA_REG_MC_RGM_UL(0)
#define RBA_REG_MC_RGM_DBRE_BE_POR_LEN                                     RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DBRE_BE_PORST (RW) */
#define RBA_REG_MC_RGM_DBRE_BE_PORST_POS                                   RBA_REG_MC_RGM_UL(1)
#define RBA_REG_MC_RGM_DBRE_BE_PORST_LEN                                   RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DBRE_BE_SOF_DEST (RW) */
#define RBA_REG_MC_RGM_DBRE_BE_SOF_DEST_POS                                RBA_REG_MC_RGM_UL(3)
#define RBA_REG_MC_RGM_DBRE_BE_SOF_DEST_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DBRE_BE_FFRR (RW) */
#define RBA_REG_MC_RGM_DBRE_BE_FFRR_POS                                    RBA_REG_MC_RGM_UL(4)
#define RBA_REG_MC_RGM_DBRE_BE_FFRR_LEN                                    RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DBRE_BE_SUF (RO) */
#define RBA_REG_MC_RGM_DBRE_BE_SUF_POS                                     RBA_REG_MC_RGM_UL(5)
#define RBA_REG_MC_RGM_DBRE_BE_SUF_LEN                                     RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DBRE_BE_EDR (RO) */
#define RBA_REG_MC_RGM_DBRE_BE_EDR_POS                                     RBA_REG_MC_RGM_UL(8)
#define RBA_REG_MC_RGM_DBRE_BE_EDR_LEN                                     RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DBRE_BE_FIF (RO) */
#define RBA_REG_MC_RGM_DBRE_BE_FIF_POS                                     RBA_REG_MC_RGM_UL(9)
#define RBA_REG_MC_RGM_DBRE_BE_FIF_LEN                                     RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DBRE_BE_JTAG_DEST (RW) */
#define RBA_REG_MC_RGM_DBRE_BE_JTAG_DEST_POS                               RBA_REG_MC_RGM_UL(10)
#define RBA_REG_MC_RGM_DBRE_BE_JTAG_DEST_LEN                               RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DBRE_BE_HSM_DEST (RW) */
#define RBA_REG_MC_RGM_DBRE_BE_HSM_DEST_POS                                RBA_REG_MC_RGM_UL(15)
#define RBA_REG_MC_RGM_DBRE_BE_HSM_DEST_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DBRE_BE_TSR_DEST (RW) */
#define RBA_REG_MC_RGM_DBRE_BE_TSR_DEST_POS                                RBA_REG_MC_RGM_UL(23)
#define RBA_REG_MC_RGM_DBRE_BE_TSR_DEST_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DBRE_BE_VOR_DEST (RW) */
#define RBA_REG_MC_RGM_DBRE_BE_VOR_DEST_POS                                RBA_REG_MC_RGM_UL(24)
#define RBA_REG_MC_RGM_DBRE_BE_VOR_DEST_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FES_F_ESR0 (RW) */
#define RBA_REG_MC_RGM_FES_F_ESR0_POS                                      RBA_REG_MC_RGM_UL(0)
#define RBA_REG_MC_RGM_FES_F_ESR0_LEN                                      RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FES_F_ESR1 (RW) */
#define RBA_REG_MC_RGM_FES_F_ESR1_POS                                      RBA_REG_MC_RGM_UL(1)
#define RBA_REG_MC_RGM_FES_F_ESR1_LEN                                      RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FES_F_ST_DONE (RW) */
#define RBA_REG_MC_RGM_FES_F_ST_DONE_POS                                   RBA_REG_MC_RGM_UL(2)
#define RBA_REG_MC_RGM_FES_F_ST_DONE_LEN                                   RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FES_F_SOFT_FUNC (RW) */
#define RBA_REG_MC_RGM_FES_F_SOFT_FUNC_POS                                 RBA_REG_MC_RGM_UL(3)
#define RBA_REG_MC_RGM_FES_F_SOFT_FUNC_LEN                                 RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FES_F_FCCU_HARD (RW) */
#define RBA_REG_MC_RGM_FES_F_FCCU_HARD_POS                                 RBA_REG_MC_RGM_UL(5)
#define RBA_REG_MC_RGM_FES_F_FCCU_HARD_LEN                                 RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FES_F_FCCU_SOFT (RW) */
#define RBA_REG_MC_RGM_FES_F_FCCU_SOFT_POS                                 RBA_REG_MC_RGM_UL(6)
#define RBA_REG_MC_RGM_FES_F_FCCU_SOFT_LEN                                 RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FES_F_JTAG_FUNC (RW) */
#define RBA_REG_MC_RGM_FES_F_JTAG_FUNC_POS                                 RBA_REG_MC_RGM_UL(10)
#define RBA_REG_MC_RGM_FES_F_JTAG_FUNC_LEN                                 RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FES_F_HSM_FUNC (RW) */
#define RBA_REG_MC_RGM_FES_F_HSM_FUNC_POS                                  RBA_REG_MC_RGM_UL(15)
#define RBA_REG_MC_RGM_FES_F_HSM_FUNC_LEN                                  RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FES_F_TSR_FUNC (RW) */
#define RBA_REG_MC_RGM_FES_F_TSR_FUNC_POS                                  RBA_REG_MC_RGM_UL(23)
#define RBA_REG_MC_RGM_FES_F_TSR_FUNC_LEN                                  RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FES_F_VOR_FUNC (RW) */
#define RBA_REG_MC_RGM_FES_F_VOR_FUNC_POS                                  RBA_REG_MC_RGM_UL(24)
#define RBA_REG_MC_RGM_FES_F_VOR_FUNC_LEN                                  RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FERD_D_ESR0 (RW) */
#define RBA_REG_MC_RGM_FERD_D_ESR0_POS                                     RBA_REG_MC_RGM_UL(0)
#define RBA_REG_MC_RGM_FERD_D_ESR0_LEN                                     RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FERD_D_ESR1 (RW) */
#define RBA_REG_MC_RGM_FERD_D_ESR1_POS                                     RBA_REG_MC_RGM_UL(1)
#define RBA_REG_MC_RGM_FERD_D_ESR1_LEN                                     RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FERD_D_ST_DONE (RW) */
#define RBA_REG_MC_RGM_FERD_D_ST_DONE_POS                                  RBA_REG_MC_RGM_UL(2)
#define RBA_REG_MC_RGM_FERD_D_ST_DONE_LEN                                  RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FERD_D_SOFT_FUNC (RW) */
#define RBA_REG_MC_RGM_FERD_D_SOFT_FUNC_POS                                RBA_REG_MC_RGM_UL(3)
#define RBA_REG_MC_RGM_FERD_D_SOFT_FUNC_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FERD_D_FCCU_HARD (RW) */
#define RBA_REG_MC_RGM_FERD_D_FCCU_HARD_POS                                RBA_REG_MC_RGM_UL(5)
#define RBA_REG_MC_RGM_FERD_D_FCCU_HARD_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FERD_D_FCCU_SOFT (RW) */
#define RBA_REG_MC_RGM_FERD_D_FCCU_SOFT_POS                                RBA_REG_MC_RGM_UL(6)
#define RBA_REG_MC_RGM_FERD_D_FCCU_SOFT_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FERD_D_JTAG_FUNC (RW) */
#define RBA_REG_MC_RGM_FERD_D_JTAG_FUNC_POS                                RBA_REG_MC_RGM_UL(10)
#define RBA_REG_MC_RGM_FERD_D_JTAG_FUNC_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FERD_D_HSM_FUNC (RW) */
#define RBA_REG_MC_RGM_FERD_D_HSM_FUNC_POS                                 RBA_REG_MC_RGM_UL(15)
#define RBA_REG_MC_RGM_FERD_D_HSM_FUNC_LEN                                 RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FERD_D_TSR_FUNC (RW) */
#define RBA_REG_MC_RGM_FERD_D_TSR_FUNC_POS                                 RBA_REG_MC_RGM_UL(23)
#define RBA_REG_MC_RGM_FERD_D_TSR_FUNC_LEN                                 RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FERD_D_VOR_FUNC (RW) */
#define RBA_REG_MC_RGM_FERD_D_VOR_FUNC_POS                                 RBA_REG_MC_RGM_UL(24)
#define RBA_REG_MC_RGM_FERD_D_VOR_FUNC_LEN                                 RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FEAR_AR_ESR0 (RW) */
#define RBA_REG_MC_RGM_FEAR_AR_ESR0_POS                                    RBA_REG_MC_RGM_UL(0)
#define RBA_REG_MC_RGM_FEAR_AR_ESR0_LEN                                    RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FEAR_AR_ESR1 (RW) */
#define RBA_REG_MC_RGM_FEAR_AR_ESR1_POS                                    RBA_REG_MC_RGM_UL(1)
#define RBA_REG_MC_RGM_FEAR_AR_ESR1_LEN                                    RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FEAR_AR_SOFT_FUNC (RW) */
#define RBA_REG_MC_RGM_FEAR_AR_SOFT_FUNC_POS                               RBA_REG_MC_RGM_UL(3)
#define RBA_REG_MC_RGM_FEAR_AR_SOFT_FUNC_LEN                               RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FEAR_AR_JTAG_FUNC (RW) */
#define RBA_REG_MC_RGM_FEAR_AR_JTAG_FUNC_POS                               RBA_REG_MC_RGM_UL(10)
#define RBA_REG_MC_RGM_FEAR_AR_JTAG_FUNC_LEN                               RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FEAR_AR_TSR_FUNC (RW) */
#define RBA_REG_MC_RGM_FEAR_AR_TSR_FUNC_POS                                RBA_REG_MC_RGM_UL(23)
#define RBA_REG_MC_RGM_FEAR_AR_TSR_FUNC_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FEAR_AR_VOR_FUNC (RW) */
#define RBA_REG_MC_RGM_FEAR_AR_VOR_FUNC_POS                                RBA_REG_MC_RGM_UL(24)
#define RBA_REG_MC_RGM_FEAR_AR_VOR_FUNC_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FBRE_BE_ESR0 (RW) */
#define RBA_REG_MC_RGM_FBRE_BE_ESR0_POS                                    RBA_REG_MC_RGM_UL(0)
#define RBA_REG_MC_RGM_FBRE_BE_ESR0_LEN                                    RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FBRE_BE_ESR1 (RW) */
#define RBA_REG_MC_RGM_FBRE_BE_ESR1_POS                                    RBA_REG_MC_RGM_UL(1)
#define RBA_REG_MC_RGM_FBRE_BE_ESR1_LEN                                    RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FBRE_BE_ST_DONE (RW) */
#define RBA_REG_MC_RGM_FBRE_BE_ST_DONE_POS                                 RBA_REG_MC_RGM_UL(2)
#define RBA_REG_MC_RGM_FBRE_BE_ST_DONE_LEN                                 RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FBRE_BE_SOFT_FUNC (RW) */
#define RBA_REG_MC_RGM_FBRE_BE_SOFT_FUNC_POS                               RBA_REG_MC_RGM_UL(3)
#define RBA_REG_MC_RGM_FBRE_BE_SOFT_FUNC_LEN                               RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FBRE_BE_FCCU_HARD (RW) */
#define RBA_REG_MC_RGM_FBRE_BE_FCCU_HARD_POS                               RBA_REG_MC_RGM_UL(5)
#define RBA_REG_MC_RGM_FBRE_BE_FCCU_HARD_LEN                               RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FBRE_BE_FCCU_SOFT (RW) */
#define RBA_REG_MC_RGM_FBRE_BE_FCCU_SOFT_POS                               RBA_REG_MC_RGM_UL(6)
#define RBA_REG_MC_RGM_FBRE_BE_FCCU_SOFT_LEN                               RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FBRE_BE_JTAG_FUNC (RW) */
#define RBA_REG_MC_RGM_FBRE_BE_JTAG_FUNC_POS                               RBA_REG_MC_RGM_UL(10)
#define RBA_REG_MC_RGM_FBRE_BE_JTAG_FUNC_LEN                               RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FBRE_BE_HSM_FUNC (RW) */
#define RBA_REG_MC_RGM_FBRE_BE_HSM_FUNC_POS                                RBA_REG_MC_RGM_UL(15)
#define RBA_REG_MC_RGM_FBRE_BE_HSM_FUNC_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FBRE_BE_TSR_FUNC (RW) */
#define RBA_REG_MC_RGM_FBRE_BE_TSR_FUNC_POS                                RBA_REG_MC_RGM_UL(23)
#define RBA_REG_MC_RGM_FBRE_BE_TSR_FUNC_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FBRE_BE_VOR_FUNC (RW) */
#define RBA_REG_MC_RGM_FBRE_BE_VOR_FUNC_POS                                RBA_REG_MC_RGM_UL(24)
#define RBA_REG_MC_RGM_FBRE_BE_VOR_FUNC_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FESS_SS_ESR0 (RW) */
#define RBA_REG_MC_RGM_FESS_SS_ESR0_POS                                    RBA_REG_MC_RGM_UL(0)
#define RBA_REG_MC_RGM_FESS_SS_ESR0_LEN                                    RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FESS_SS_ESR1 (RW) */
#define RBA_REG_MC_RGM_FESS_SS_ESR1_POS                                    RBA_REG_MC_RGM_UL(1)
#define RBA_REG_MC_RGM_FESS_SS_ESR1_LEN                                    RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FESS_SS_ST_DONE (RW) */
#define RBA_REG_MC_RGM_FESS_SS_ST_DONE_POS                                 RBA_REG_MC_RGM_UL(2)
#define RBA_REG_MC_RGM_FESS_SS_ST_DONE_LEN                                 RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FESS_SS_SOFT_FUNC (RW) */
#define RBA_REG_MC_RGM_FESS_SS_SOFT_FUNC_POS                               RBA_REG_MC_RGM_UL(3)
#define RBA_REG_MC_RGM_FESS_SS_SOFT_FUNC_LEN                               RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FESS_SS_FCCU_HARD (RW) */
#define RBA_REG_MC_RGM_FESS_SS_FCCU_HARD_POS                               RBA_REG_MC_RGM_UL(5)
#define RBA_REG_MC_RGM_FESS_SS_FCCU_HARD_LEN                               RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FESS_SS_FCCU_SOFT (RW) */
#define RBA_REG_MC_RGM_FESS_SS_FCCU_SOFT_POS                               RBA_REG_MC_RGM_UL(6)
#define RBA_REG_MC_RGM_FESS_SS_FCCU_SOFT_LEN                               RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FESS_SS_JTAG_FUNC (RW) */
#define RBA_REG_MC_RGM_FESS_SS_JTAG_FUNC_POS                               RBA_REG_MC_RGM_UL(10)
#define RBA_REG_MC_RGM_FESS_SS_JTAG_FUNC_LEN                               RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FESS_SS_HSM_FUNC (RW) */
#define RBA_REG_MC_RGM_FESS_SS_HSM_FUNC_POS                                RBA_REG_MC_RGM_UL(15)
#define RBA_REG_MC_RGM_FESS_SS_HSM_FUNC_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FESS_SS_TSR_FUNC (RW) */
#define RBA_REG_MC_RGM_FESS_SS_TSR_FUNC_POS                                RBA_REG_MC_RGM_UL(23)
#define RBA_REG_MC_RGM_FESS_SS_TSR_FUNC_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FESS_SS_VOR_FUNC (RW) */
#define RBA_REG_MC_RGM_FESS_SS_VOR_FUNC_POS                                RBA_REG_MC_RGM_UL(24)
#define RBA_REG_MC_RGM_FESS_SS_VOR_FUNC_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FRET_FRET (RW) */
#define RBA_REG_MC_RGM_FRET_FRET_POS                                       RBA_REG_MC_RGM_UL(0)
#define RBA_REG_MC_RGM_FRET_FRET_LEN                                       RBA_REG_MC_RGM_UL(4)

/* RBA_REG_MC_RGM_DRET_DRET (RW) */
#define RBA_REG_MC_RGM_DRET_DRET_POS                                       RBA_REG_MC_RGM_UL(0)
#define RBA_REG_MC_RGM_DRET_DRET_LEN                                       RBA_REG_MC_RGM_UL(4)

/* RBA_REG_MC_RGM_EROEC_EROEC (W1C) */
#define RBA_REG_MC_RGM_EROEC_EROEC_POS                                     RBA_REG_MC_RGM_UL(0)
#define RBA_REG_MC_RGM_EROEC_EROEC_LEN                                     RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_EROEC_ERIS (RO) */
#define RBA_REG_MC_RGM_EROEC_ERIS_POS                                      RBA_REG_MC_RGM_UL(1)
#define RBA_REG_MC_RGM_EROEC_ERIS_LEN                                      RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST0_DIGRF_0_RST (RO) */
#define RBA_REG_MC_RGM_PRST0_DIGRF_0_RST_POS                               RBA_REG_MC_RGM_UL(9)
#define RBA_REG_MC_RGM_PRST0_DIGRF_0_RST_LEN                               RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST0_PIT_RTI_0_RST (RO) */
#define RBA_REG_MC_RGM_PRST0_PIT_RTI_0_RST_POS                             RBA_REG_MC_RGM_UL(30)
#define RBA_REG_MC_RGM_PRST0_PIT_RTI_0_RST_LEN                             RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST1_DMA_CH_MUX0_RST (RO) */
#define RBA_REG_MC_RGM_PRST1_DMA_CH_MUX0_RST_POS                           RBA_REG_MC_RGM_UL(4)
#define RBA_REG_MC_RGM_PRST1_DMA_CH_MUX0_RST_LEN                           RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST1_CRC_A0_RST (RO) */
#define RBA_REG_MC_RGM_PRST1_CRC_A0_RST_POS                                RBA_REG_MC_RGM_UL(6)
#define RBA_REG_MC_RGM_PRST1_CRC_A0_RST_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST1_ADCSD_A2_RST (RO) */
#define RBA_REG_MC_RGM_PRST1_ADCSD_A2_RST_POS                              RBA_REG_MC_RGM_UL(26)
#define RBA_REG_MC_RGM_PRST1_ADCSD_A2_RST_LEN                              RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST1_ADCSD_A1_RST (RO) */
#define RBA_REG_MC_RGM_PRST1_ADCSD_A1_RST_POS                              RBA_REG_MC_RGM_UL(27)
#define RBA_REG_MC_RGM_PRST1_ADCSD_A1_RST_LEN                              RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST1_ADCSD_A0_RST (RO) */
#define RBA_REG_MC_RGM_PRST1_ADCSD_A0_RST_POS                              RBA_REG_MC_RGM_UL(28)
#define RBA_REG_MC_RGM_PRST1_ADCSD_A0_RST_LEN                              RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST2_MCAN_3_RST (RO) */
#define RBA_REG_MC_RGM_PRST2_MCAN_3_RST_POS                                RBA_REG_MC_RGM_UL(4)
#define RBA_REG_MC_RGM_PRST2_MCAN_3_RST_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST2_MCAN_2_RST (RO) */
#define RBA_REG_MC_RGM_PRST2_MCAN_2_RST_POS                                RBA_REG_MC_RGM_UL(5)
#define RBA_REG_MC_RGM_PRST2_MCAN_2_RST_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST2_MCAN_1_RST (RO) */
#define RBA_REG_MC_RGM_PRST2_MCAN_1_RST_POS                                RBA_REG_MC_RGM_UL(6)
#define RBA_REG_MC_RGM_PRST2_MCAN_1_RST_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST2_TTCAN_A0_RST (RO) */
#define RBA_REG_MC_RGM_PRST2_TTCAN_A0_RST_POS                              RBA_REG_MC_RGM_UL(8)
#define RBA_REG_MC_RGM_PRST2_TTCAN_A0_RST_LEN                              RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST2_CAN_RAM_CTRL0_RST (RO) */
#define RBA_REG_MC_RGM_PRST2_CAN_RAM_CTRL0_RST_POS                         RBA_REG_MC_RGM_UL(10)
#define RBA_REG_MC_RGM_PRST2_CAN_RAM_CTRL0_RST_LEN                         RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST2_LINFLEX_A2_RST (RO) */
#define RBA_REG_MC_RGM_PRST2_LINFLEX_A2_RST_POS                            RBA_REG_MC_RGM_UL(26)
#define RBA_REG_MC_RGM_PRST2_LINFLEX_A2_RST_LEN                            RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST2_LINFLEX_A1_RST (RO) */
#define RBA_REG_MC_RGM_PRST2_LINFLEX_A1_RST_POS                            RBA_REG_MC_RGM_UL(27)
#define RBA_REG_MC_RGM_PRST2_LINFLEX_A1_RST_LEN                            RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST2_LINFLEX_A0_RST (RO) */
#define RBA_REG_MC_RGM_PRST2_LINFLEX_A0_RST_POS                            RBA_REG_MC_RGM_UL(28)
#define RBA_REG_MC_RGM_PRST2_LINFLEX_A0_RST_LEN                            RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST3_DSPI_A2_RST (RO) */
#define RBA_REG_MC_RGM_PRST3_DSPI_A2_RST_POS                               RBA_REG_MC_RGM_UL(1)
#define RBA_REG_MC_RGM_PRST3_DSPI_A2_RST_LEN                               RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST3_DSPI_A1_RST (RO) */
#define RBA_REG_MC_RGM_PRST3_DSPI_A1_RST_POS                               RBA_REG_MC_RGM_UL(2)
#define RBA_REG_MC_RGM_PRST3_DSPI_A1_RST_LEN                               RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST3_DSPI_A0_RST (RO) */
#define RBA_REG_MC_RGM_PRST3_DSPI_A0_RST_POS                               RBA_REG_MC_RGM_UL(3)
#define RBA_REG_MC_RGM_PRST3_DSPI_A0_RST_LEN                               RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST3_IIC_A0_RST (RO) */
#define RBA_REG_MC_RGM_PRST3_IIC_A0_RST_POS                                RBA_REG_MC_RGM_UL(5)
#define RBA_REG_MC_RGM_PRST3_IIC_A0_RST_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST3_SENT_A0_RST (RO) */
#define RBA_REG_MC_RGM_PRST3_SENT_A0_RST_POS                               RBA_REG_MC_RGM_UL(8)
#define RBA_REG_MC_RGM_PRST3_SENT_A0_RST_LEN                               RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST3_FLEXRAY_A0_RST (RO) */
#define RBA_REG_MC_RGM_PRST3_FLEXRAY_A0_RST_POS                            RBA_REG_MC_RGM_UL(11)
#define RBA_REG_MC_RGM_PRST3_FLEXRAY_A0_RST_LEN                            RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST3_PSI5_A0_RST (RO) */
#define RBA_REG_MC_RGM_PRST3_PSI5_A0_RST_POS                               RBA_REG_MC_RGM_UL(15)
#define RBA_REG_MC_RGM_PRST3_PSI5_A0_RST_LEN                               RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST3_ADCSARB_RST (RO) */
#define RBA_REG_MC_RGM_PRST3_ADCSARB_RST_POS                               RBA_REG_MC_RGM_UL(16)
#define RBA_REG_MC_RGM_PRST3_ADCSARB_RST_LEN                               RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST3_ADCSAR_A1_RST (RO) */
#define RBA_REG_MC_RGM_PRST3_ADCSAR_A1_RST_POS                             RBA_REG_MC_RGM_UL(30)
#define RBA_REG_MC_RGM_PRST3_ADCSAR_A1_RST_LEN                             RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST3_ADCSAR_A0_RST (RO) */
#define RBA_REG_MC_RGM_PRST3_ADCSAR_A0_RST_POS                             RBA_REG_MC_RGM_UL(31)
#define RBA_REG_MC_RGM_PRST3_ADCSAR_A0_RST_LEN                             RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST5_DMA_CH_MUX1_RST (RO) */
#define RBA_REG_MC_RGM_PRST5_DMA_CH_MUX1_RST_POS                           RBA_REG_MC_RGM_UL(4)
#define RBA_REG_MC_RGM_PRST5_DMA_CH_MUX1_RST_LEN                           RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST5_CRC_B0_RST (RO) */
#define RBA_REG_MC_RGM_PRST5_CRC_B0_RST_POS                                RBA_REG_MC_RGM_UL(6)
#define RBA_REG_MC_RGM_PRST5_CRC_B0_RST_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST5_ADCSD_B2_RST (RO) */
#define RBA_REG_MC_RGM_PRST5_ADCSD_B2_RST_POS                              RBA_REG_MC_RGM_UL(26)
#define RBA_REG_MC_RGM_PRST5_ADCSD_B2_RST_LEN                              RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST5_ADCSD_B1_RST (RO) */
#define RBA_REG_MC_RGM_PRST5_ADCSD_B1_RST_POS                              RBA_REG_MC_RGM_UL(27)
#define RBA_REG_MC_RGM_PRST5_ADCSD_B1_RST_LEN                              RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST5_ADCSD_B0_RST (RO) */
#define RBA_REG_MC_RGM_PRST5_ADCSD_B0_RST_POS                              RBA_REG_MC_RGM_UL(28)
#define RBA_REG_MC_RGM_PRST5_ADCSD_B0_RST_LEN                              RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST6_LINFLEX_B1_RST (RO) */
#define RBA_REG_MC_RGM_PRST6_LINFLEX_B1_RST_POS                            RBA_REG_MC_RGM_UL(27)
#define RBA_REG_MC_RGM_PRST6_LINFLEX_B1_RST_LEN                            RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST6_LINFLEX_B0_RST (RO) */
#define RBA_REG_MC_RGM_PRST6_LINFLEX_B0_RST_POS                            RBA_REG_MC_RGM_UL(28)
#define RBA_REG_MC_RGM_PRST6_LINFLEX_B0_RST_LEN                            RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST7_DSPI_B0_RST (RO) */
#define RBA_REG_MC_RGM_PRST7_DSPI_B0_RST_POS                               RBA_REG_MC_RGM_UL(1)
#define RBA_REG_MC_RGM_PRST7_DSPI_B0_RST_LEN                               RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST7_DSPI_B1_RST (RO) */
#define RBA_REG_MC_RGM_PRST7_DSPI_B1_RST_POS                               RBA_REG_MC_RGM_UL(2)
#define RBA_REG_MC_RGM_PRST7_DSPI_B1_RST_LEN                               RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST7_DSPI_B2_RST (RO) */
#define RBA_REG_MC_RGM_PRST7_DSPI_B2_RST_POS                               RBA_REG_MC_RGM_UL(3)
#define RBA_REG_MC_RGM_PRST7_DSPI_B2_RST_LEN                               RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST7_SENT_B0_RST (RO) */
#define RBA_REG_MC_RGM_PRST7_SENT_B0_RST_POS                               RBA_REG_MC_RGM_UL(8)
#define RBA_REG_MC_RGM_PRST7_SENT_B0_RST_LEN                               RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST7_PSI5_B0_RST (RO) */
#define RBA_REG_MC_RGM_PRST7_PSI5_B0_RST_POS                               RBA_REG_MC_RGM_UL(15)
#define RBA_REG_MC_RGM_PRST7_PSI5_B0_RST_LEN                               RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST7_ADCSAR_B4_RST (RO) */
#define RBA_REG_MC_RGM_PRST7_ADCSAR_B4_RST_POS                             RBA_REG_MC_RGM_UL(25)
#define RBA_REG_MC_RGM_PRST7_ADCSAR_B4_RST_LEN                             RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST7_ADCSAR_B3_RST (RO) */
#define RBA_REG_MC_RGM_PRST7_ADCSAR_B3_RST_POS                             RBA_REG_MC_RGM_UL(26)
#define RBA_REG_MC_RGM_PRST7_ADCSAR_B3_RST_LEN                             RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST7_ADCSAR_B2_RST (RO) */
#define RBA_REG_MC_RGM_PRST7_ADCSAR_B2_RST_POS                             RBA_REG_MC_RGM_UL(27)
#define RBA_REG_MC_RGM_PRST7_ADCSAR_B2_RST_LEN                             RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST7_ADCSAR_B1_RST (RO) */
#define RBA_REG_MC_RGM_PRST7_ADCSAR_B1_RST_POS                             RBA_REG_MC_RGM_UL(28)
#define RBA_REG_MC_RGM_PRST7_ADCSAR_B1_RST_LEN                             RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST7_ADCSAR_B0_RST (RO) */
#define RBA_REG_MC_RGM_PRST7_ADCSAR_B0_RST_POS                             RBA_REG_MC_RGM_UL(29)
#define RBA_REG_MC_RGM_PRST7_ADCSAR_B0_RST_LEN                             RBA_REG_MC_RGM_UL(1)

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
