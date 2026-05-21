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

#ifndef RBA_MC_RGM_ST_DEV3PLUS_C1_H
#define RBA_MC_RGM_ST_DEV3PLUS_C1_H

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
    volatile uint32 DES;                                             //[0xF7FA8000] : 'Destructive' Event Status Register
    volatile uint32 RESERVED0[3];                                    //[0xF7FA8004...0xF7FA800F] : reserved space
    volatile uint32 DERD;                                            //[0xF7FA8010] : 'Destructive' Event Reset Disable Register
    volatile uint32 RESERVED1[3];                                    //[0xF7FA8014...0xF7FA801F] : reserved space
    volatile uint32 DEAR;                                            //[0xF7FA8020] : 'Destructive' Event Alternate Request Register
    volatile uint32 RESERVED2[3];                                    //[0xF7FA8024...0xF7FA802F] : reserved space
    volatile uint32 DBRE;                                            //[0xF7FA8030] : 'Destructive' Bidirectional Reset Enable Register
    volatile uint32 RESERVED3[179];                                  //[0xF7FA8034...0xF7FA82FF] : reserved space
    volatile uint32 FES;                                             //[0xF7FA8300] : 'Functional' Event Status Register
    volatile uint32 RESERVED4[3];                                    //[0xF7FA8304...0xF7FA830F] : reserved space
    volatile uint32 FERD;                                            //[0xF7FA8310] : 'Functional' Event Reset Disable Register
    volatile uint32 RESERVED5[3];                                    //[0xF7FA8314...0xF7FA831F] : reserved space
    volatile uint32 FEAR;                                            //[0xF7FA8320] : 'Functional' Event Alternate Request Register
    volatile uint32 RESERVED6[3];                                    //[0xF7FA8324...0xF7FA832F] : reserved space
    volatile uint32 FBRE;                                            //[0xF7FA8330] : 'Functional' Bidirectional Reset Enable Register
    volatile uint32 RESERVED7[3];                                    //[0xF7FA8334...0xF7FA833F] : reserved space
    volatile uint32 FESS;                                            //[0xF7FA8340] : 'Functional' Event Short Sequence
    volatile uint32 RESERVED8[176];                                  //[0xF7FA8344...0xF7FA8603] : reserved space
    volatile uint8 FRET;                                             //[0xF7FA8604] : 'Functional' Reset Escalation Threshold Register
    volatile uint8 RESERVED9[3];                                     //[0xF7FA8605...0xF7FA8607] : reserved space
    volatile uint8 DRET;                                             //[0xF7FA8608] : Destructive Reset Escalation Threshold Register
    volatile uint8 RESERVED10[3];                                    //[0xF7FA8609...0xF7FA860B] : reserved space
    volatile uint8 EROEC;                                            //[0xF7FA860C] : External Reset Output Extension Control Register
    volatile uint8 RESERVED11[3];                                    //[0xF7FA860D...0xF7FA860F] : reserved space
    volatile uint32 PRST[8];                                         //[0xF7FA8610...0xF7FA862C] : Peripheral Reset Register 0
    volatile uint32 PSTAT[8];                                        //[0xF7FA8630...0xF7FA8648] : Peripheral Reset Status Register 0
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

/* RBA_REG_MC_RGM_DES_F_POR (W1C) */
#define RBA_REG_MC_RGM_DES_F_POR_POS                                       RBA_REG_MC_RGM_UL(0)
#define RBA_REG_MC_RGM_DES_F_POR_LEN                                       RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DES_F_PORST (W1C) */
#define RBA_REG_MC_RGM_DES_F_PORST_POS                                     RBA_REG_MC_RGM_UL(1)
#define RBA_REG_MC_RGM_DES_F_PORST_LEN                                     RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DES_F_SOFT_DEST (W1C) */
#define RBA_REG_MC_RGM_DES_F_SOFT_DEST_POS                                 RBA_REG_MC_RGM_UL(3)
#define RBA_REG_MC_RGM_DES_F_SOFT_DEST_LEN                                 RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DES_F_FFRR (W1C) */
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

/* RBA_REG_MC_RGM_DES_F_SSCM_DEST (W1C) */
#define RBA_REG_MC_RGM_DES_F_SSCM_DEST_POS                                 RBA_REG_MC_RGM_UL(14)
#define RBA_REG_MC_RGM_DES_F_SSCM_DEST_LEN                                 RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DES_F_HSM_DEST (W1C) */
#define RBA_REG_MC_RGM_DES_F_HSM_DEST_POS                                  RBA_REG_MC_RGM_UL(15)
#define RBA_REG_MC_RGM_DES_F_HSM_DEST_LEN                                  RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DES_F_TSR_DEST (W1C) */
#define RBA_REG_MC_RGM_DES_F_TSR_DEST_POS                                  RBA_REG_MC_RGM_UL(23)
#define RBA_REG_MC_RGM_DES_F_TSR_DEST_LEN                                  RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DES_F_VOR_DEST (W1C) */
#define RBA_REG_MC_RGM_DES_F_VOR_DEST_POS                                  RBA_REG_MC_RGM_UL(24)
#define RBA_REG_MC_RGM_DES_F_VOR_DEST_LEN                                  RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DES_F_VOR_STDBY (W1C) */
#define RBA_REG_MC_RGM_DES_F_VOR_STDBY_POS                                 RBA_REG_MC_RGM_UL(25)
#define RBA_REG_MC_RGM_DES_F_VOR_STDBY_LEN                                 RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DERD_D_POR (RO) */
#define RBA_REG_MC_RGM_DERD_D_POR_POS                                      RBA_REG_MC_RGM_UL(0)
#define RBA_REG_MC_RGM_DERD_D_POR_LEN                                      RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DERD_D_PORST (RW) */
#define RBA_REG_MC_RGM_DERD_D_PORST_POS                                    RBA_REG_MC_RGM_UL(1)
#define RBA_REG_MC_RGM_DERD_D_PORST_LEN                                    RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DERD_D_SOFT_DEST (RO) */
#define RBA_REG_MC_RGM_DERD_D_SOFT_DEST_POS                                RBA_REG_MC_RGM_UL(3)
#define RBA_REG_MC_RGM_DERD_D_SOFT_DEST_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DERD_D_FFRR (RO) */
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

/* RBA_REG_MC_RGM_DERD_D_SSCM_DEST (RO) */
#define RBA_REG_MC_RGM_DERD_D_SSCM_DEST_POS                                RBA_REG_MC_RGM_UL(14)
#define RBA_REG_MC_RGM_DERD_D_SSCM_DEST_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DERD_D_HSM_DEST (RO) */
#define RBA_REG_MC_RGM_DERD_D_HSM_DEST_POS                                 RBA_REG_MC_RGM_UL(15)
#define RBA_REG_MC_RGM_DERD_D_HSM_DEST_LEN                                 RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DERD_D_TSR_DEST (RW) */
#define RBA_REG_MC_RGM_DERD_D_TSR_DEST_POS                                 RBA_REG_MC_RGM_UL(23)
#define RBA_REG_MC_RGM_DERD_D_TSR_DEST_LEN                                 RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DERD_D_VOR_DEST (RO) */
#define RBA_REG_MC_RGM_DERD_D_VOR_DEST_POS                                 RBA_REG_MC_RGM_UL(24)
#define RBA_REG_MC_RGM_DERD_D_VOR_DEST_LEN                                 RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DERD_D_VOR_STDBY (RO) */
#define RBA_REG_MC_RGM_DERD_D_VOR_STDBY_POS                                RBA_REG_MC_RGM_UL(25)
#define RBA_REG_MC_RGM_DERD_D_VOR_STDBY_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DEAR_AR_PORST (RW) */
#define RBA_REG_MC_RGM_DEAR_AR_PORST_POS                                   RBA_REG_MC_RGM_UL(1)
#define RBA_REG_MC_RGM_DEAR_AR_PORST_LEN                                   RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DEAR_AR_TSR (RW) */
#define RBA_REG_MC_RGM_DEAR_AR_TSR_POS                                     RBA_REG_MC_RGM_UL(23)
#define RBA_REG_MC_RGM_DEAR_AR_TSR_LEN                                     RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DBRE_BE_POR (RO) */
#define RBA_REG_MC_RGM_DBRE_BE_POR_POS                                     RBA_REG_MC_RGM_UL(0)
#define RBA_REG_MC_RGM_DBRE_BE_POR_LEN                                     RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DBRE_BE_PORST (RO) */
#define RBA_REG_MC_RGM_DBRE_BE_PORST_POS                                   RBA_REG_MC_RGM_UL(1)
#define RBA_REG_MC_RGM_DBRE_BE_PORST_LEN                                   RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DBRE_BE_SOFT_DEST (RO) */
#define RBA_REG_MC_RGM_DBRE_BE_SOFT_DEST_POS                               RBA_REG_MC_RGM_UL(3)
#define RBA_REG_MC_RGM_DBRE_BE_SOFT_DEST_LEN                               RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DBRE_BE_FFRR (RO) */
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

/* RBA_REG_MC_RGM_DBRE_BE_SSCM_DEST (RO) */
#define RBA_REG_MC_RGM_DBRE_BE_SSCM_DEST_POS                               RBA_REG_MC_RGM_UL(14)
#define RBA_REG_MC_RGM_DBRE_BE_SSCM_DEST_LEN                               RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DBRE_BE_HSM_DEST (RW) */
#define RBA_REG_MC_RGM_DBRE_BE_HSM_DEST_POS                                RBA_REG_MC_RGM_UL(15)
#define RBA_REG_MC_RGM_DBRE_BE_HSM_DEST_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DBRE_BE_TSR_DEST (RO) */
#define RBA_REG_MC_RGM_DBRE_BE_TSR_DEST_POS                                RBA_REG_MC_RGM_UL(23)
#define RBA_REG_MC_RGM_DBRE_BE_TSR_DEST_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DBRE_BE_VOR_DEST (RO) */
#define RBA_REG_MC_RGM_DBRE_BE_VOR_DEST_POS                                RBA_REG_MC_RGM_UL(24)
#define RBA_REG_MC_RGM_DBRE_BE_VOR_DEST_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_DBRE_BE_VOR_STDBY (RO) */
#define RBA_REG_MC_RGM_DBRE_BE_VOR_STDBY_POS                               RBA_REG_MC_RGM_UL(25)
#define RBA_REG_MC_RGM_DBRE_BE_VOR_STDBY_LEN                               RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FES_F_ESR0 (W1C) */
#define RBA_REG_MC_RGM_FES_F_ESR0_POS                                      RBA_REG_MC_RGM_UL(0)
#define RBA_REG_MC_RGM_FES_F_ESR0_LEN                                      RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FES_F_ESR1 (W1C) */
#define RBA_REG_MC_RGM_FES_F_ESR1_POS                                      RBA_REG_MC_RGM_UL(1)
#define RBA_REG_MC_RGM_FES_F_ESR1_LEN                                      RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FES_F_ST_DONE (W1C) */
#define RBA_REG_MC_RGM_FES_F_ST_DONE_POS                                   RBA_REG_MC_RGM_UL(2)
#define RBA_REG_MC_RGM_FES_F_ST_DONE_LEN                                   RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FES_F_SOFT_FUNC (W1C) */
#define RBA_REG_MC_RGM_FES_F_SOFT_FUNC_POS                                 RBA_REG_MC_RGM_UL(3)
#define RBA_REG_MC_RGM_FES_F_SOFT_FUNC_LEN                                 RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FES_F_FCCU_HARD (W1C) */
#define RBA_REG_MC_RGM_FES_F_FCCU_HARD_POS                                 RBA_REG_MC_RGM_UL(5)
#define RBA_REG_MC_RGM_FES_F_FCCU_HARD_LEN                                 RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FES_F_FCCU_SOFT (W1C) */
#define RBA_REG_MC_RGM_FES_F_FCCU_SOFT_POS                                 RBA_REG_MC_RGM_UL(6)
#define RBA_REG_MC_RGM_FES_F_FCCU_SOFT_LEN                                 RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FES_F_JTAG_FUNC (W1C) */
#define RBA_REG_MC_RGM_FES_F_JTAG_FUNC_POS                                 RBA_REG_MC_RGM_UL(10)
#define RBA_REG_MC_RGM_FES_F_JTAG_FUNC_LEN                                 RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FES_F_HSM_FUNC (W1C) */
#define RBA_REG_MC_RGM_FES_F_HSM_FUNC_POS                                  RBA_REG_MC_RGM_UL(15)
#define RBA_REG_MC_RGM_FES_F_HSM_FUNC_LEN                                  RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FES_F_TSR_FUNC (W1C) */
#define RBA_REG_MC_RGM_FES_F_TSR_FUNC_POS                                  RBA_REG_MC_RGM_UL(23)
#define RBA_REG_MC_RGM_FES_F_TSR_FUNC_LEN                                  RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FES_F_VOR_FUNC (W1C) */
#define RBA_REG_MC_RGM_FES_F_VOR_FUNC_POS                                  RBA_REG_MC_RGM_UL(24)
#define RBA_REG_MC_RGM_FES_F_VOR_FUNC_LEN                                  RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FES_F_VOR_FUNC_STDBY (W1C) */
#define RBA_REG_MC_RGM_FES_F_VOR_FUNC_STDBY_POS                            RBA_REG_MC_RGM_UL(25)
#define RBA_REG_MC_RGM_FES_F_VOR_FUNC_STDBY_LEN                            RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FERD_D_ESR0 (RO) */
#define RBA_REG_MC_RGM_FERD_D_ESR0_POS                                     RBA_REG_MC_RGM_UL(0)
#define RBA_REG_MC_RGM_FERD_D_ESR0_LEN                                     RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FERD_D_ESR1 (RW) */
#define RBA_REG_MC_RGM_FERD_D_ESR1_POS                                     RBA_REG_MC_RGM_UL(1)
#define RBA_REG_MC_RGM_FERD_D_ESR1_LEN                                     RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FERD_D_ST_DONE (RO) */
#define RBA_REG_MC_RGM_FERD_D_ST_DONE_POS                                  RBA_REG_MC_RGM_UL(2)
#define RBA_REG_MC_RGM_FERD_D_ST_DONE_LEN                                  RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FERD_D_SOFT_FUNC (RO) */
#define RBA_REG_MC_RGM_FERD_D_SOFT_FUNC_POS                                RBA_REG_MC_RGM_UL(3)
#define RBA_REG_MC_RGM_FERD_D_SOFT_FUNC_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FERD_D_FCCU_HARD (RO) */
#define RBA_REG_MC_RGM_FERD_D_FCCU_HARD_POS                                RBA_REG_MC_RGM_UL(5)
#define RBA_REG_MC_RGM_FERD_D_FCCU_HARD_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FERD_D_FCCU_SOFT (RW) */
#define RBA_REG_MC_RGM_FERD_D_FCCU_SOFT_POS                                RBA_REG_MC_RGM_UL(6)
#define RBA_REG_MC_RGM_FERD_D_FCCU_SOFT_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FERD_D_JTAG_FUNC (RO) */
#define RBA_REG_MC_RGM_FERD_D_JTAG_FUNC_POS                                RBA_REG_MC_RGM_UL(10)
#define RBA_REG_MC_RGM_FERD_D_JTAG_FUNC_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FERD_D_HSM_FUNC (RO) */
#define RBA_REG_MC_RGM_FERD_D_HSM_FUNC_POS                                 RBA_REG_MC_RGM_UL(15)
#define RBA_REG_MC_RGM_FERD_D_HSM_FUNC_LEN                                 RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FERD_D_TSR_FUNC (RW) */
#define RBA_REG_MC_RGM_FERD_D_TSR_FUNC_POS                                 RBA_REG_MC_RGM_UL(23)
#define RBA_REG_MC_RGM_FERD_D_TSR_FUNC_LEN                                 RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FERD_D_VOR_FUNC (RW) */
#define RBA_REG_MC_RGM_FERD_D_VOR_FUNC_POS                                 RBA_REG_MC_RGM_UL(24)
#define RBA_REG_MC_RGM_FERD_D_VOR_FUNC_LEN                                 RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FERD_D_VOR_FUNC_STDBY (RW) */
#define RBA_REG_MC_RGM_FERD_D_VOR_FUNC_STDBY_POS                           RBA_REG_MC_RGM_UL(25)
#define RBA_REG_MC_RGM_FERD_D_VOR_FUNC_STDBY_LEN                           RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FEAR_AR_TSR_FUNC (RW) */
#define RBA_REG_MC_RGM_FEAR_AR_TSR_FUNC_POS                                RBA_REG_MC_RGM_UL(23)
#define RBA_REG_MC_RGM_FEAR_AR_TSR_FUNC_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FEAR_AR_VOR_FUNC (RW) */
#define RBA_REG_MC_RGM_FEAR_AR_VOR_FUNC_POS                                RBA_REG_MC_RGM_UL(24)
#define RBA_REG_MC_RGM_FEAR_AR_VOR_FUNC_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FEAR_AR_VOR_FUNC_STDBY (RW) */
#define RBA_REG_MC_RGM_FEAR_AR_VOR_FUNC_STDBY_POS                          RBA_REG_MC_RGM_UL(25)
#define RBA_REG_MC_RGM_FEAR_AR_VOR_FUNC_STDBY_LEN                          RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FBRE_BE_ESR0 (RO) */
#define RBA_REG_MC_RGM_FBRE_BE_ESR0_POS                                    RBA_REG_MC_RGM_UL(0)
#define RBA_REG_MC_RGM_FBRE_BE_ESR0_LEN                                    RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FBRE_BE_ESR1 (RW) */
#define RBA_REG_MC_RGM_FBRE_BE_ESR1_POS                                    RBA_REG_MC_RGM_UL(1)
#define RBA_REG_MC_RGM_FBRE_BE_ESR1_LEN                                    RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FBRE_BE_ST_DONE (RO) */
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

/* RBA_REG_MC_RGM_FBRE_BE_VOR_FUNC_STDBY (RW) */
#define RBA_REG_MC_RGM_FBRE_BE_VOR_FUNC_STDBY_POS                          RBA_REG_MC_RGM_UL(25)
#define RBA_REG_MC_RGM_FBRE_BE_VOR_FUNC_STDBY_LEN                          RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FESS_SS_ESR0 (RW) */
#define RBA_REG_MC_RGM_FESS_SS_ESR0_POS                                    RBA_REG_MC_RGM_UL(0)
#define RBA_REG_MC_RGM_FESS_SS_ESR0_LEN                                    RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FESS_SS_ESR1 (RW) */
#define RBA_REG_MC_RGM_FESS_SS_ESR1_POS                                    RBA_REG_MC_RGM_UL(1)
#define RBA_REG_MC_RGM_FESS_SS_ESR1_LEN                                    RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FESS_SS_ST_DONE (RO) */
#define RBA_REG_MC_RGM_FESS_SS_ST_DONE_POS                                 RBA_REG_MC_RGM_UL(2)
#define RBA_REG_MC_RGM_FESS_SS_ST_DONE_LEN                                 RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FESS_SS_SOFT_FUNC (RW) */
#define RBA_REG_MC_RGM_FESS_SS_SOFT_FUNC_POS                               RBA_REG_MC_RGM_UL(3)
#define RBA_REG_MC_RGM_FESS_SS_SOFT_FUNC_LEN                               RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FESS_SS_FCCU_HARD (RO) */
#define RBA_REG_MC_RGM_FESS_SS_FCCU_HARD_POS                               RBA_REG_MC_RGM_UL(5)
#define RBA_REG_MC_RGM_FESS_SS_FCCU_HARD_LEN                               RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FESS_SS_FCCU_SOFT (RO) */
#define RBA_REG_MC_RGM_FESS_SS_FCCU_SOFT_POS                               RBA_REG_MC_RGM_UL(6)
#define RBA_REG_MC_RGM_FESS_SS_FCCU_SOFT_LEN                               RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FESS_SS_JTAG_FUNC (RW) */
#define RBA_REG_MC_RGM_FESS_SS_JTAG_FUNC_POS                               RBA_REG_MC_RGM_UL(10)
#define RBA_REG_MC_RGM_FESS_SS_JTAG_FUNC_LEN                               RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FESS_SS_HSM_FUNC (RO) */
#define RBA_REG_MC_RGM_FESS_SS_HSM_FUNC_POS                                RBA_REG_MC_RGM_UL(15)
#define RBA_REG_MC_RGM_FESS_SS_HSM_FUNC_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FESS_SS_TSR_FUNC (RW) */
#define RBA_REG_MC_RGM_FESS_SS_TSR_FUNC_POS                                RBA_REG_MC_RGM_UL(23)
#define RBA_REG_MC_RGM_FESS_SS_TSR_FUNC_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FESS_SS_VOR_FUNC (RW) */
#define RBA_REG_MC_RGM_FESS_SS_VOR_FUNC_POS                                RBA_REG_MC_RGM_UL(24)
#define RBA_REG_MC_RGM_FESS_SS_VOR_FUNC_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_FESS_SS_VOR_FUNC_STDBY (RW) */
#define RBA_REG_MC_RGM_FESS_SS_VOR_FUNC_STDBY_POS                          RBA_REG_MC_RGM_UL(25)
#define RBA_REG_MC_RGM_FESS_SS_VOR_FUNC_STDBY_LEN                          RBA_REG_MC_RGM_UL(1)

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

/* RBA_REG_MC_RGM_PRST0_LFAST_0_RST (RW) */
#define RBA_REG_MC_RGM_PRST0_LFAST_0_RST_POS                               RBA_REG_MC_RGM_UL(9)
#define RBA_REG_MC_RGM_PRST0_LFAST_0_RST_LEN                               RBA_REG_MC_RGM_UL(1)

/*Compatibility Macro */
/* RBA_REG_MC_RGM_PRST0_DIGRF_0_RST (RW) */
#define RBA_REG_MC_RGM_PRST0_DIGRF_0_RST_POS                               RBA_REG_MC_RGM_UL(9)
#define RBA_REG_MC_RGM_PRST0_DIGRF_0_RST_LEN                               RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST0_SIPI_0_RST (RW) */
#define RBA_REG_MC_RGM_PRST0_SIPI_0_RST_POS                                RBA_REG_MC_RGM_UL(11)
#define RBA_REG_MC_RGM_PRST0_SIPI_0_RST_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST0_SIUL_RST (RW) */
#define RBA_REG_MC_RGM_PRST0_SIUL_RST_POS                                  RBA_REG_MC_RGM_UL(15)
#define RBA_REG_MC_RGM_PRST0_SIUL_RST_LEN                                  RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST0_PIT_RTC_0_RST (RW) */
#define RBA_REG_MC_RGM_PRST0_PIT_RTC_0_RST_POS                             RBA_REG_MC_RGM_UL(30)
#define RBA_REG_MC_RGM_PRST0_PIT_RTC_0_RST_LEN                             RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST1_PSI5_S_0_RST (RW) */
#define RBA_REG_MC_RGM_PRST1_PSI5_S_0_RST_POS                              RBA_REG_MC_RGM_UL(1)
#define RBA_REG_MC_RGM_PRST1_PSI5_S_0_RST_LEN                              RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST1_DMAMUX_4_2_0_RST (RW) */
#define RBA_REG_MC_RGM_PRST1_DMAMUX_4_2_0_RST_POS                          RBA_REG_MC_RGM_UL(4)
#define RBA_REG_MC_RGM_PRST1_DMAMUX_4_2_0_RST_LEN                          RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST1_CRC_0_RST (RW) */
#define RBA_REG_MC_RGM_PRST1_CRC_0_RST_POS                                 RBA_REG_MC_RGM_UL(6)
#define RBA_REG_MC_RGM_PRST1_CRC_0_RST_LEN                                 RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST1_ADCSD_4_RST (RW) */
#define RBA_REG_MC_RGM_PRST1_ADCSD_4_RST_POS                               RBA_REG_MC_RGM_UL(26)
#define RBA_REG_MC_RGM_PRST1_ADCSD_4_RST_LEN                               RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST1_ADCSD_2_RST (RW) */
#define RBA_REG_MC_RGM_PRST1_ADCSD_2_RST_POS                               RBA_REG_MC_RGM_UL(27)
#define RBA_REG_MC_RGM_PRST1_ADCSD_2_RST_LEN                               RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST1_ADCSD_0_RST (RW) */
#define RBA_REG_MC_RGM_PRST1_ADCSD_0_RST_POS                               RBA_REG_MC_RGM_UL(28)
#define RBA_REG_MC_RGM_PRST1_ADCSD_0_RST_LEN                               RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST1_CCU_RST (RW) */
#define RBA_REG_MC_RGM_PRST1_CCU_RST_POS                                   RBA_REG_MC_RGM_UL(30)
#define RBA_REG_MC_RGM_PRST1_CCU_RST_LEN                                   RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST2_MCAN_3_0_RST (RW) */
#define RBA_REG_MC_RGM_PRST2_MCAN_3_0_RST_POS                              RBA_REG_MC_RGM_UL(4)
#define RBA_REG_MC_RGM_PRST2_MCAN_3_0_RST_LEN                              RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST2_MCAN_2_0_RST (RW) */
#define RBA_REG_MC_RGM_PRST2_MCAN_2_0_RST_POS                              RBA_REG_MC_RGM_UL(5)
#define RBA_REG_MC_RGM_PRST2_MCAN_2_0_RST_LEN                              RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST2_MCAN_1_0_RST (RW) */
#define RBA_REG_MC_RGM_PRST2_MCAN_1_0_RST_POS                              RBA_REG_MC_RGM_UL(6)
#define RBA_REG_MC_RGM_PRST2_MCAN_1_0_RST_LEN                              RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST2_TTCAN_RST (RW) */
#define RBA_REG_MC_RGM_PRST2_TTCAN_RST_POS                                 RBA_REG_MC_RGM_UL(8)
#define RBA_REG_MC_RGM_PRST2_TTCAN_RST_LEN                                 RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST2_CAN_0_RAM_CTR_RST (RW) */
#define RBA_REG_MC_RGM_PRST2_CAN_0_RAM_CTR_RST_POS                         RBA_REG_MC_RGM_UL(10)
#define RBA_REG_MC_RGM_PRST2_CAN_0_RAM_CTR_RST_LEN                         RBA_REG_MC_RGM_UL(1)

 /* Compatibility macros */
/* RBA_REG_MC_RGM_PRST2_MCAN_3_RST (RW) */
#define RBA_REG_MC_RGM_PRST2_MCAN_3_RST_POS                                RBA_REG_MC_RGM_UL(4)
#define RBA_REG_MC_RGM_PRST2_MCAN_3_RST_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST2_MCAN_2_RST (RW) */
#define RBA_REG_MC_RGM_PRST2_MCAN_2_RST_POS                                RBA_REG_MC_RGM_UL(5)
#define RBA_REG_MC_RGM_PRST2_MCAN_2_RST_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST2_MCAN_1_RST (RW) */
#define RBA_REG_MC_RGM_PRST2_MCAN_1_RST_POS                                RBA_REG_MC_RGM_UL(6)
#define RBA_REG_MC_RGM_PRST2_MCAN_1_RST_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST2_TTCAN_RST (RW) */
#define RBA_REG_MC_RGM_PRST2_TTCAN_RST_POS                                 RBA_REG_MC_RGM_UL(8)
#define RBA_REG_MC_RGM_PRST2_TTCAN_RST_LEN                                 RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST2_CAN_RAM_CTR_RST (RW) */
#define RBA_REG_MC_RGM_PRST2_CAN_RAM_CTR_RST_POS                           RBA_REG_MC_RGM_UL(10)
#define RBA_REG_MC_RGM_PRST2_CAN_RAM_CTR_RST_LEN                           RBA_REG_MC_RGM_UL(1)
/* End of compatibility */

/* RBA_REG_MC_RGM_PRST2_LINFLEXD_14_RST (RW) */
#define RBA_REG_MC_RGM_PRST2_LINFLEXD_14_RST_POS                           RBA_REG_MC_RGM_UL(21)
#define RBA_REG_MC_RGM_PRST2_LINFLEXD_14_RST_LEN                           RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST2_LINFLEXD_12_RST (RW) */
#define RBA_REG_MC_RGM_PRST2_LINFLEXD_12_RST_POS                           RBA_REG_MC_RGM_UL(22)
#define RBA_REG_MC_RGM_PRST2_LINFLEXD_12_RST_LEN                           RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST2_LINFLEXD_10_RST (RW) */
#define RBA_REG_MC_RGM_PRST2_LINFLEXD_10_RST_POS                           RBA_REG_MC_RGM_UL(23)
#define RBA_REG_MC_RGM_PRST2_LINFLEXD_10_RST_LEN                           RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST2_LINFLEXD_8_RST (RW) */
#define RBA_REG_MC_RGM_PRST2_LINFLEXD_8_RST_POS                            RBA_REG_MC_RGM_UL(24)
#define RBA_REG_MC_RGM_PRST2_LINFLEXD_8_RST_LEN                            RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST2_LINFLEXD_6_RST (RW) */
#define RBA_REG_MC_RGM_PRST2_LINFLEXD_6_RST_POS                            RBA_REG_MC_RGM_UL(25)
#define RBA_REG_MC_RGM_PRST2_LINFLEXD_6_RST_LEN                            RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST2_LINFLEXD_4_RST (RW) */
#define RBA_REG_MC_RGM_PRST2_LINFLEXD_4_RST_POS                            RBA_REG_MC_RGM_UL(26)
#define RBA_REG_MC_RGM_PRST2_LINFLEXD_4_RST_LEN                            RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST2_LINFLEXD_2_RST (RW) */
#define RBA_REG_MC_RGM_PRST2_LINFLEXD_2_RST_POS                            RBA_REG_MC_RGM_UL(27)
#define RBA_REG_MC_RGM_PRST2_LINFLEXD_2_RST_LEN                            RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST2_LINFLEXD_0_RST (RW) */
#define RBA_REG_MC_RGM_PRST2_LINFLEXD_0_RST_POS                            RBA_REG_MC_RGM_UL(28)
#define RBA_REG_MC_RGM_PRST2_LINFLEXD_0_RST_LEN                            RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST2_DSPI_8_RST (RW) */
#define RBA_REG_MC_RGM_PRST2_DSPI_8_RST_POS                                RBA_REG_MC_RGM_UL(31)
#define RBA_REG_MC_RGM_PRST2_DSPI_8_RST_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST3_DSPI_6_RST (RW) */
#define RBA_REG_MC_RGM_PRST3_DSPI_6_RST_POS                                RBA_REG_MC_RGM_UL(0)
#define RBA_REG_MC_RGM_PRST3_DSPI_6_RST_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST3_DSPI_4_RST (RW) */
#define RBA_REG_MC_RGM_PRST3_DSPI_4_RST_POS                                RBA_REG_MC_RGM_UL(1)
#define RBA_REG_MC_RGM_PRST3_DSPI_4_RST_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST3_DSPI_2_RST (RW) */
#define RBA_REG_MC_RGM_PRST3_DSPI_2_RST_POS                                RBA_REG_MC_RGM_UL(2)
#define RBA_REG_MC_RGM_PRST3_DSPI_2_RST_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST3_DSPI_0_RST (RW) */
#define RBA_REG_MC_RGM_PRST3_DSPI_0_RST_POS                                RBA_REG_MC_RGM_UL(3)
#define RBA_REG_MC_RGM_PRST3_DSPI_0_RST_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST3_IIC_0_RST (RW) */
#define RBA_REG_MC_RGM_PRST3_IIC_0_RST_POS                                 RBA_REG_MC_RGM_UL(5)
#define RBA_REG_MC_RGM_PRST3_IIC_0_RST_LEN                                 RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST3_SENT_0_RST (RW) */
#define RBA_REG_MC_RGM_PRST3_SENT_0_RST_POS                                RBA_REG_MC_RGM_UL(8)
#define RBA_REG_MC_RGM_PRST3_SENT_0_RST_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST3_FLEXRAY_0_RST (RW) */
#define RBA_REG_MC_RGM_PRST3_FLEXRAY_0_RST_POS                             RBA_REG_MC_RGM_UL(11)
#define RBA_REG_MC_RGM_PRST3_FLEXRAY_0_RST_LEN                             RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST3_PSI5_0_RST (RW) */
#define RBA_REG_MC_RGM_PRST3_PSI5_0_RST_POS                                RBA_REG_MC_RGM_UL(15)
#define RBA_REG_MC_RGM_PRST3_PSI5_0_RST_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST3_ADCSAR_B_RST (RW) */
#define RBA_REG_MC_RGM_PRST3_ADCSAR_B_RST_POS                              RBA_REG_MC_RGM_UL(16)
#define RBA_REG_MC_RGM_PRST3_ADCSAR_B_RST_LEN                              RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST3_SARADC_10BIT_STDBY_RST (RW) */
#define RBA_REG_MC_RGM_PRST3_SARADC_10BIT_STDBY_RST_POS                    RBA_REG_MC_RGM_UL(18)
#define RBA_REG_MC_RGM_PRST3_SARADC_10BIT_STDBY_RST_LEN                    RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST3_SARADC_10BIT_0_RST (RW) */
#define RBA_REG_MC_RGM_PRST3_SARADC_10BIT_0_RST_POS                        RBA_REG_MC_RGM_UL(23)
#define RBA_REG_MC_RGM_PRST3_SARADC_10BIT_0_RST_LEN                        RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST3_ADCSAR_2_RST (RW) */
#define RBA_REG_MC_RGM_PRST3_ADCSAR_2_RST_POS                              RBA_REG_MC_RGM_UL(30)
#define RBA_REG_MC_RGM_PRST3_ADCSAR_2_RST_LEN                              RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST3_ADCSAR_0_RST (RW) */
#define RBA_REG_MC_RGM_PRST3_ADCSAR_0_RST_POS                              RBA_REG_MC_RGM_UL(31)
#define RBA_REG_MC_RGM_PRST3_ADCSAR_0_RST_LEN                              RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST4_GTMINT_RST (RW) */
#define RBA_REG_MC_RGM_PRST4_GTMINT_RST_POS                                RBA_REG_MC_RGM_UL(0)
#define RBA_REG_MC_RGM_PRST4_GTMINT_RST_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST4_ADCSAR_B_SEQ_RST (RW) */
#define RBA_REG_MC_RGM_PRST4_ADCSAR_B_SEQ_RST_POS                          RBA_REG_MC_RGM_UL(1)
#define RBA_REG_MC_RGM_PRST4_ADCSAR_B_SEQ_RST_LEN                          RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST4_SARADC_10BIT_STDBY_SEQ_RST (RW) */
#define RBA_REG_MC_RGM_PRST4_SARADC_10BIT_STDBY_SEQ_RST_POS                RBA_REG_MC_RGM_UL(2)
#define RBA_REG_MC_RGM_PRST4_SARADC_10BIT_STDBY_SEQ_RST_LEN                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST4_SARADC_10BIT_1_SEQ_RST (RW) */
#define RBA_REG_MC_RGM_PRST4_SARADC_10BIT_1_SEQ_RST_POS                    RBA_REG_MC_RGM_UL(6)
#define RBA_REG_MC_RGM_PRST4_SARADC_10BIT_1_SEQ_RST_LEN                    RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST4_SARADC_10BIT_0_SEQ_RST (RW) */
#define RBA_REG_MC_RGM_PRST4_SARADC_10BIT_0_SEQ_RST_POS                    RBA_REG_MC_RGM_UL(7)
#define RBA_REG_MC_RGM_PRST4_SARADC_10BIT_0_SEQ_RST_LEN                    RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST4_ADCSAR_3_SEQ_RST (RW) */
#define RBA_REG_MC_RGM_PRST4_ADCSAR_3_SEQ_RST_POS                          RBA_REG_MC_RGM_UL(12)
#define RBA_REG_MC_RGM_PRST4_ADCSAR_3_SEQ_RST_LEN                          RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST4_ADCSAR_1_SEQ_RST (RW) */
#define RBA_REG_MC_RGM_PRST4_ADCSAR_1_SEQ_RST_POS                          RBA_REG_MC_RGM_UL(13)
#define RBA_REG_MC_RGM_PRST4_ADCSAR_1_SEQ_RST_LEN                          RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST4_ADCSAR_2_SEQ_RST (RW) */
#define RBA_REG_MC_RGM_PRST4_ADCSAR_2_SEQ_RST_POS                          RBA_REG_MC_RGM_UL(14)
#define RBA_REG_MC_RGM_PRST4_ADCSAR_2_SEQ_RST_LEN                          RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST4_ADCSAR_0_SEQ_RST (RW) */
#define RBA_REG_MC_RGM_PRST4_ADCSAR_0_SEQ_RST_POS                          RBA_REG_MC_RGM_UL(15)
#define RBA_REG_MC_RGM_PRST4_ADCSAR_0_SEQ_RST_LEN                          RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST4_PIT_1_RST (RW) */
#define RBA_REG_MC_RGM_PRST4_PIT_1_RST_POS                                 RBA_REG_MC_RGM_UL(30)
#define RBA_REG_MC_RGM_PRST4_PIT_1_RST_LEN                                 RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST5_PSI5_S_0_RST (RW) */
#define RBA_REG_MC_RGM_PRST5_PSI5_S_0_RST_POS                              RBA_REG_MC_RGM_UL(2)
#define RBA_REG_MC_RGM_PRST5_PSI5_S_0_RST_LEN                              RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST5_DMAMUX_5_3_1_RST (RW) */
#define RBA_REG_MC_RGM_PRST5_DMAMUX_5_3_1_RST_POS                          RBA_REG_MC_RGM_UL(4)
#define RBA_REG_MC_RGM_PRST5_DMAMUX_5_3_1_RST_LEN                          RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST5_CRC_1_RST (RW) */
#define RBA_REG_MC_RGM_PRST5_CRC_1_RST_POS                                 RBA_REG_MC_RGM_UL(6)
#define RBA_REG_MC_RGM_PRST5_CRC_1_RST_LEN                                 RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST5_FCCU_RST (RW) */
#define RBA_REG_MC_RGM_PRST5_FCCU_RST_POS                                  RBA_REG_MC_RGM_UL(9)
#define RBA_REG_MC_RGM_PRST5_FCCU_RST_LEN                                  RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST5_ADCSD_5_RST (RW) */
#define RBA_REG_MC_RGM_PRST5_ADCSD_5_RST_POS                               RBA_REG_MC_RGM_UL(26)
#define RBA_REG_MC_RGM_PRST5_ADCSD_5_RST_LEN                               RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST5_ADCSD_3_RST (RW) */
#define RBA_REG_MC_RGM_PRST5_ADCSD_3_RST_POS                               RBA_REG_MC_RGM_UL(27)
#define RBA_REG_MC_RGM_PRST5_ADCSD_3_RST_LEN                               RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST5_ADCSD_1_RST (RW) */
#define RBA_REG_MC_RGM_PRST5_ADCSD_1_RST_POS                               RBA_REG_MC_RGM_UL(28)
#define RBA_REG_MC_RGM_PRST5_ADCSD_1_RST_LEN                               RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST6_MCAN_4_1_RST (RW) */
#define RBA_REG_MC_RGM_PRST6_MCAN_4_1_RST_POS                              RBA_REG_MC_RGM_UL(3)
#define RBA_REG_MC_RGM_PRST6_MCAN_4_1_RST_LEN                              RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST6_MCAN_3_1_RST (RW) */
#define RBA_REG_MC_RGM_PRST6_MCAN_3_1_RST_POS                              RBA_REG_MC_RGM_UL(4)
#define RBA_REG_MC_RGM_PRST6_MCAN_3_1_RST_LEN                              RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST6_MCAN_2_1_RST (RW) */
#define RBA_REG_MC_RGM_PRST6_MCAN_2_1_RST_POS                              RBA_REG_MC_RGM_UL(5)
#define RBA_REG_MC_RGM_PRST6_MCAN_2_1_RST_LEN                              RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST6_MCAN_1_1_RST (RW) */
#define RBA_REG_MC_RGM_PRST6_MCAN_1_1_RST_POS                              RBA_REG_MC_RGM_UL(6)
#define RBA_REG_MC_RGM_PRST6_MCAN_1_1_RST_LEN                              RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST6_CAN_1_RAM_CTR_RST (RW) */
#define RBA_REG_MC_RGM_PRST6_CAN_1_RAM_CTR_RST_POS                         RBA_REG_MC_RGM_UL(10)
#define RBA_REG_MC_RGM_PRST6_CAN_1_RAM_CTR_RST_LEN                         RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST6_LINFLEXD_15_RST (RW) */
#define RBA_REG_MC_RGM_PRST6_LINFLEXD_15_RST_POS                           RBA_REG_MC_RGM_UL(21)
#define RBA_REG_MC_RGM_PRST6_LINFLEXD_15_RST_LEN                           RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST6_LINFLEXD_13_RST (RW) */
#define RBA_REG_MC_RGM_PRST6_LINFLEXD_13_RST_POS                           RBA_REG_MC_RGM_UL(22)
#define RBA_REG_MC_RGM_PRST6_LINFLEXD_13_RST_LEN                           RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST6_LINFLEXD_11_RST (RW) */
#define RBA_REG_MC_RGM_PRST6_LINFLEXD_11_RST_POS                           RBA_REG_MC_RGM_UL(23)
#define RBA_REG_MC_RGM_PRST6_LINFLEXD_11_RST_LEN                           RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST6_LINFLEXD_9_RST (RW) */
#define RBA_REG_MC_RGM_PRST6_LINFLEXD_9_RST_POS                            RBA_REG_MC_RGM_UL(24)
#define RBA_REG_MC_RGM_PRST6_LINFLEXD_9_RST_LEN                            RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST6_LINFLEXD_7_RST (RW) */
#define RBA_REG_MC_RGM_PRST6_LINFLEXD_7_RST_POS                            RBA_REG_MC_RGM_UL(25)
#define RBA_REG_MC_RGM_PRST6_LINFLEXD_7_RST_LEN                            RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST6_LINFLEXD_5_RST (RW) */
#define RBA_REG_MC_RGM_PRST6_LINFLEXD_5_RST_POS                            RBA_REG_MC_RGM_UL(26)
#define RBA_REG_MC_RGM_PRST6_LINFLEXD_5_RST_LEN                            RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST6_LINFLEXD_3_RST (RW) */
#define RBA_REG_MC_RGM_PRST6_LINFLEXD_3_RST_POS                            RBA_REG_MC_RGM_UL(27)
#define RBA_REG_MC_RGM_PRST6_LINFLEXD_3_RST_LEN                            RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST6_LINFLEXD_1_RST (RW) */
#define RBA_REG_MC_RGM_PRST6_LINFLEXD_1_RST_POS                            RBA_REG_MC_RGM_UL(28)
#define RBA_REG_MC_RGM_PRST6_LINFLEXD_1_RST_LEN                            RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST6_DSPI_9_RST (RW) */
#define RBA_REG_MC_RGM_PRST6_DSPI_9_RST_POS                                RBA_REG_MC_RGM_UL(31)
#define RBA_REG_MC_RGM_PRST6_DSPI_9_RST_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST7_DSPI_7_RST (RW) */
#define RBA_REG_MC_RGM_PRST7_DSPI_7_RST_POS                                RBA_REG_MC_RGM_UL(0)
#define RBA_REG_MC_RGM_PRST7_DSPI_7_RST_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST7_DSPI_5_RST (RW) */
#define RBA_REG_MC_RGM_PRST7_DSPI_5_RST_POS                                RBA_REG_MC_RGM_UL(1)
#define RBA_REG_MC_RGM_PRST7_DSPI_5_RST_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST7_DSPI_3_RST (RW) */
#define RBA_REG_MC_RGM_PRST7_DSPI_3_RST_POS                                RBA_REG_MC_RGM_UL(2)
#define RBA_REG_MC_RGM_PRST7_DSPI_3_RST_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST7_DSPI_1_RST (RW) */
#define RBA_REG_MC_RGM_PRST7_DSPI_1_RST_POS                                RBA_REG_MC_RGM_UL(3)
#define RBA_REG_MC_RGM_PRST7_DSPI_1_RST_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST7_SENT_1_RST (RW) */
#define RBA_REG_MC_RGM_PRST7_SENT_1_RST_POS                                RBA_REG_MC_RGM_UL(8)
#define RBA_REG_MC_RGM_PRST7_SENT_1_RST_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST7_FLEXRAY_1_RST (RW) */
#define RBA_REG_MC_RGM_PRST7_FLEXRAY_1_RST_POS                             RBA_REG_MC_RGM_UL(11)
#define RBA_REG_MC_RGM_PRST7_FLEXRAY_1_RST_LEN                             RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST7_PSI5_1_RST (RW) */
#define RBA_REG_MC_RGM_PRST7_PSI5_1_RST_POS                                RBA_REG_MC_RGM_UL(15)
#define RBA_REG_MC_RGM_PRST7_PSI5_1_RST_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST7_EMIOS_1_RST (RW) */
#define RBA_REG_MC_RGM_PRST7_EMIOS_1_RST_POS                               RBA_REG_MC_RGM_UL(16)
#define RBA_REG_MC_RGM_PRST7_EMIOS_1_RST_LEN                               RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST7_EMIOS_0_RST (RW) */
#define RBA_REG_MC_RGM_PRST7_EMIOS_0_RST_POS                               RBA_REG_MC_RGM_UL(17)
#define RBA_REG_MC_RGM_PRST7_EMIOS_0_RST_LEN                               RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST7_STDBY_CTU_0_RST (RW) */
#define RBA_REG_MC_RGM_PRST7_STDBY_CTU_0_RST_POS                           RBA_REG_MC_RGM_UL(18)
#define RBA_REG_MC_RGM_PRST7_STDBY_CTU_0_RST_LEN                           RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST7_BODY_CTU_0_RST (RW) */
#define RBA_REG_MC_RGM_PRST7_BODY_CTU_0_RST_POS                            RBA_REG_MC_RGM_UL(19)
#define RBA_REG_MC_RGM_PRST7_BODY_CTU_0_RST_LEN                            RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST7_ECTU_0_RST (RW) */
#define RBA_REG_MC_RGM_PRST7_ECTU_0_RST_POS                                RBA_REG_MC_RGM_UL(20)
#define RBA_REG_MC_RGM_PRST7_ECTU_0_RST_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST7_ECTU_1_RST (RW) */
#define RBA_REG_MC_RGM_PRST7_ECTU_1_RST_POS                                RBA_REG_MC_RGM_UL(21)
#define RBA_REG_MC_RGM_PRST7_ECTU_1_RST_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST7_SARADC_10BIT_1_RST (RW) */
#define RBA_REG_MC_RGM_PRST7_SARADC_10BIT_1_RST_POS                        RBA_REG_MC_RGM_UL(23)
#define RBA_REG_MC_RGM_PRST7_SARADC_10BIT_1_RST_LEN                        RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST7_ADCSAR_3_RST (RW) */
#define RBA_REG_MC_RGM_PRST7_ADCSAR_3_RST_POS                              RBA_REG_MC_RGM_UL(30)
#define RBA_REG_MC_RGM_PRST7_ADCSAR_3_RST_LEN                              RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PRST7_ADCSAR_1_RST (RW) */
#define RBA_REG_MC_RGM_PRST7_ADCSAR_1_RST_POS                              RBA_REG_MC_RGM_UL(31)
#define RBA_REG_MC_RGM_PRST7_ADCSAR_1_RST_LEN                              RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT0_LFAST_0_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT0_LFAST_0_STAT_POS                             RBA_REG_MC_RGM_UL(9)
#define RBA_REG_MC_RGM_PSTAT0_LFAST_0_STAT_LEN                             RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT0_SIPI_0_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT0_SIPI_0_STAT_POS                              RBA_REG_MC_RGM_UL(11)
#define RBA_REG_MC_RGM_PSTAT0_SIPI_0_STAT_LEN                              RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT0_SIUL_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT0_SIUL_STAT_POS                                RBA_REG_MC_RGM_UL(15)
#define RBA_REG_MC_RGM_PSTAT0_SIUL_STAT_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT0_PIT_RTC_0_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT0_PIT_RTC_0_STAT_POS                           RBA_REG_MC_RGM_UL(30)
#define RBA_REG_MC_RGM_PSTAT0_PIT_RTC_0_STAT_LEN                           RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT1_PSI5_S_0_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT1_PSI5_S_0_STAT_POS                            RBA_REG_MC_RGM_UL(1)
#define RBA_REG_MC_RGM_PSTAT1_PSI5_S_0_STAT_LEN                            RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT1_DMAMUX_4_2_0_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT1_DMAMUX_4_2_0_STAT_POS                        RBA_REG_MC_RGM_UL(4)
#define RBA_REG_MC_RGM_PSTAT1_DMAMUX_4_2_0_STAT_LEN                        RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT1_CRC_0_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT1_CRC_0_STAT_POS                               RBA_REG_MC_RGM_UL(6)
#define RBA_REG_MC_RGM_PSTAT1_CRC_0_STAT_LEN                               RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT1_ADCSD_4_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT1_ADCSD_4_STAT_POS                             RBA_REG_MC_RGM_UL(26)
#define RBA_REG_MC_RGM_PSTAT1_ADCSD_4_STAT_LEN                             RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT1_ADCSD_2_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT1_ADCSD_2_STAT_POS                             RBA_REG_MC_RGM_UL(27)
#define RBA_REG_MC_RGM_PSTAT1_ADCSD_2_STAT_LEN                             RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT1_ADCSD_0_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT1_ADCSD_0_STAT_POS                             RBA_REG_MC_RGM_UL(28)
#define RBA_REG_MC_RGM_PSTAT1_ADCSD_0_STAT_LEN                             RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT1_CCCU_RST (RO) */
#define RBA_REG_MC_RGM_PSTAT1_CCCU_RST_POS                                 RBA_REG_MC_RGM_UL(30)
#define RBA_REG_MC_RGM_PSTAT1_CCCU_RST_LEN                                 RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT2_MCAN_3_SUB_0_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT2_MCAN_3_SUB_0_STAT_POS                        RBA_REG_MC_RGM_UL(3)
#define RBA_REG_MC_RGM_PSTAT2_MCAN_3_SUB_0_STAT_LEN                        RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT2_MCAN_2_SUB_0_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT2_MCAN_2_SUB_0_STAT_POS                        RBA_REG_MC_RGM_UL(4)
#define RBA_REG_MC_RGM_PSTAT2_MCAN_2_SUB_0_STAT_LEN                        RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT2_MCAN_1_SUB_0_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT2_MCAN_1_SUB_0_STAT_POS                        RBA_REG_MC_RGM_UL(5)
#define RBA_REG_MC_RGM_PSTAT2_MCAN_1_SUB_0_STAT_LEN                        RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT2_TTCAN_0_SUB_0_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT2_TTCAN_0_SUB_0_STAT_POS                       RBA_REG_MC_RGM_UL(8)
#define RBA_REG_MC_RGM_PSTAT2_TTCAN_0_SUB_0_STAT_LEN                       RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT2_CAN_RAM_SUB_0_CTR_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT2_CAN_RAM_SUB_0_CTR_STAT_POS                   RBA_REG_MC_RGM_UL(10)
#define RBA_REG_MC_RGM_PSTAT2_CAN_RAM_SUB_0_CTR_STAT_LEN                   RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT2_LINFLEXD_14_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT2_LINFLEXD_14_STAT_POS                         RBA_REG_MC_RGM_UL(21)
#define RBA_REG_MC_RGM_PSTAT2_LINFLEXD_14_STAT_LEN                         RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT2_LINFLEXD_12_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT2_LINFLEXD_12_STAT_POS                         RBA_REG_MC_RGM_UL(22)
#define RBA_REG_MC_RGM_PSTAT2_LINFLEXD_12_STAT_LEN                         RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT2_LINFLEXD_10_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT2_LINFLEXD_10_STAT_POS                         RBA_REG_MC_RGM_UL(23)
#define RBA_REG_MC_RGM_PSTAT2_LINFLEXD_10_STAT_LEN                         RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT2_LINFLEXD_8_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT2_LINFLEXD_8_STAT_POS                          RBA_REG_MC_RGM_UL(24)
#define RBA_REG_MC_RGM_PSTAT2_LINFLEXD_8_STAT_LEN                          RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT2_LINFLEXD_6_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT2_LINFLEXD_6_STAT_POS                          RBA_REG_MC_RGM_UL(25)
#define RBA_REG_MC_RGM_PSTAT2_LINFLEXD_6_STAT_LEN                          RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT2_LINFLEXD_4_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT2_LINFLEXD_4_STAT_POS                          RBA_REG_MC_RGM_UL(26)
#define RBA_REG_MC_RGM_PSTAT2_LINFLEXD_4_STAT_LEN                          RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT2_LINFLEXD_2_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT2_LINFLEXD_2_STAT_POS                          RBA_REG_MC_RGM_UL(27)
#define RBA_REG_MC_RGM_PSTAT2_LINFLEXD_2_STAT_LEN                          RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT2_LINFLEXD_0_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT2_LINFLEXD_0_STAT_POS                          RBA_REG_MC_RGM_UL(28)
#define RBA_REG_MC_RGM_PSTAT2_LINFLEXD_0_STAT_LEN                          RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT2_DSPI_8_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT2_DSPI_8_STAT_POS                              RBA_REG_MC_RGM_UL(31)
#define RBA_REG_MC_RGM_PSTAT2_DSPI_8_STAT_LEN                              RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT3_DSPI_6_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT3_DSPI_6_STAT_POS                              RBA_REG_MC_RGM_UL(0)
#define RBA_REG_MC_RGM_PSTAT3_DSPI_6_STAT_LEN                              RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT3_DSPI_4_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT3_DSPI_4_STAT_POS                              RBA_REG_MC_RGM_UL(1)
#define RBA_REG_MC_RGM_PSTAT3_DSPI_4_STAT_LEN                              RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT3_DSPI_2_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT3_DSPI_2_STAT_POS                              RBA_REG_MC_RGM_UL(2)
#define RBA_REG_MC_RGM_PSTAT3_DSPI_2_STAT_LEN                              RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT3_DSPI_0_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT3_DSPI_0_STAT_POS                              RBA_REG_MC_RGM_UL(3)
#define RBA_REG_MC_RGM_PSTAT3_DSPI_0_STAT_LEN                              RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT3_IIC_0_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT3_IIC_0_STAT_POS                               RBA_REG_MC_RGM_UL(5)
#define RBA_REG_MC_RGM_PSTAT3_IIC_0_STAT_LEN                               RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT3_SENT_0_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT3_SENT_0_STAT_POS                              RBA_REG_MC_RGM_UL(8)
#define RBA_REG_MC_RGM_PSTAT3_SENT_0_STAT_LEN                              RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT3_FLEXRAY_0_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT3_FLEXRAY_0_STAT_POS                           RBA_REG_MC_RGM_UL(11)
#define RBA_REG_MC_RGM_PSTAT3_FLEXRAY_0_STAT_LEN                           RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT3_PSI5_0_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT3_PSI5_0_STAT_POS                              RBA_REG_MC_RGM_UL(15)
#define RBA_REG_MC_RGM_PSTAT3_PSI5_0_STAT_LEN                              RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT3_SARADC_B_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT3_SARADC_B_STAT_POS                            RBA_REG_MC_RGM_UL(16)
#define RBA_REG_MC_RGM_PSTAT3_SARADC_B_STAT_LEN                            RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT3_SARADC_10BIT_STDBY_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT3_SARADC_10BIT_STDBY_STAT_POS                  RBA_REG_MC_RGM_UL(18)
#define RBA_REG_MC_RGM_PSTAT3_SARADC_10BIT_STDBY_STAT_LEN                  RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT3_SARADC_10BIT_0_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT3_SARADC_10BIT_0_STAT_POS                      RBA_REG_MC_RGM_UL(23)
#define RBA_REG_MC_RGM_PSTAT3_SARADC_10BIT_0_STAT_LEN                      RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT3_SARADC_2_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT3_SARADC_2_STAT_POS                            RBA_REG_MC_RGM_UL(30)
#define RBA_REG_MC_RGM_PSTAT3_SARADC_2_STAT_LEN                            RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT3_SARADC_0_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT3_SARADC_0_STAT_POS                            RBA_REG_MC_RGM_UL(31)
#define RBA_REG_MC_RGM_PSTAT3_SARADC_0_STAT_LEN                            RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT4_GTMINT_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT4_GTMINT_STAT_POS                              RBA_REG_MC_RGM_UL(0)
#define RBA_REG_MC_RGM_PSTAT4_GTMINT_STAT_LEN                              RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT4_SARADC_B_SEQ_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT4_SARADC_B_SEQ_STAT_POS                        RBA_REG_MC_RGM_UL(1)
#define RBA_REG_MC_RGM_PSTAT4_SARADC_B_SEQ_STAT_LEN                        RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT4_SARADC_10BIT_STDBY_SEQ_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT4_SARADC_10BIT_STDBY_SEQ_STAT_POS              RBA_REG_MC_RGM_UL(2)
#define RBA_REG_MC_RGM_PSTAT4_SARADC_10BIT_STDBY_SEQ_STAT_LEN              RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT4_SARADC_10BIT_1_SEQ_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT4_SARADC_10BIT_1_SEQ_STAT_POS                  RBA_REG_MC_RGM_UL(6)
#define RBA_REG_MC_RGM_PSTAT4_SARADC_10BIT_1_SEQ_STAT_LEN                  RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT4_SARADC_10BIT_0_SEQ_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT4_SARADC_10BIT_0_SEQ_STAT_POS                  RBA_REG_MC_RGM_UL(7)
#define RBA_REG_MC_RGM_PSTAT4_SARADC_10BIT_0_SEQ_STAT_LEN                  RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT4_SARADC_3_SEQ_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT4_SARADC_3_SEQ_STAT_POS                        RBA_REG_MC_RGM_UL(12)
#define RBA_REG_MC_RGM_PSTAT4_SARADC_3_SEQ_STAT_LEN                        RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT4_SARADC_1_SEQ_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT4_SARADC_1_SEQ_STAT_POS                        RBA_REG_MC_RGM_UL(13)
#define RBA_REG_MC_RGM_PSTAT4_SARADC_1_SEQ_STAT_LEN                        RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT4_SARADC_2_SEQ_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT4_SARADC_2_SEQ_STAT_POS                        RBA_REG_MC_RGM_UL(14)
#define RBA_REG_MC_RGM_PSTAT4_SARADC_2_SEQ_STAT_LEN                        RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT4_SARADC_0_SEQ_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT4_SARADC_0_SEQ_STAT_POS                        RBA_REG_MC_RGM_UL(15)
#define RBA_REG_MC_RGM_PSTAT4_SARADC_0_SEQ_STAT_LEN                        RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT4_PIT_1_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT4_PIT_1_STAT_POS                               RBA_REG_MC_RGM_UL(30)
#define RBA_REG_MC_RGM_PSTAT4_PIT_1_STAT_LEN                               RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT5_PSI5_S_0_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT5_PSI5_S_0_STAT_POS                            RBA_REG_MC_RGM_UL(2)
#define RBA_REG_MC_RGM_PSTAT5_PSI5_S_0_STAT_LEN                            RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT5_DMAMUX_5_3_1_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT5_DMAMUX_5_3_1_STAT_POS                        RBA_REG_MC_RGM_UL(4)
#define RBA_REG_MC_RGM_PSTAT5_DMAMUX_5_3_1_STAT_LEN                        RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT5_CRC_1_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT5_CRC_1_STAT_POS                               RBA_REG_MC_RGM_UL(6)
#define RBA_REG_MC_RGM_PSTAT5_CRC_1_STAT_LEN                               RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT5_FCCU_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT5_FCCU_STAT_POS                                RBA_REG_MC_RGM_UL(9)
#define RBA_REG_MC_RGM_PSTAT5_FCCU_STAT_LEN                                RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT5_ADCSD_5_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT5_ADCSD_5_STAT_POS                             RBA_REG_MC_RGM_UL(26)
#define RBA_REG_MC_RGM_PSTAT5_ADCSD_5_STAT_LEN                             RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT5_ADCSD_3_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT5_ADCSD_3_STAT_POS                             RBA_REG_MC_RGM_UL(27)
#define RBA_REG_MC_RGM_PSTAT5_ADCSD_3_STAT_LEN                             RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT5_ADCSD_1_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT5_ADCSD_1_STAT_POS                             RBA_REG_MC_RGM_UL(28)
#define RBA_REG_MC_RGM_PSTAT5_ADCSD_1_STAT_LEN                             RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT6_MCAN_4_SUB_1_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT6_MCAN_4_SUB_1_STAT_POS                        RBA_REG_MC_RGM_UL(3)
#define RBA_REG_MC_RGM_PSTAT6_MCAN_4_SUB_1_STAT_LEN                        RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT6_MCAN_3_SUB_1_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT6_MCAN_3_SUB_1_STAT_POS                        RBA_REG_MC_RGM_UL(4)
#define RBA_REG_MC_RGM_PSTAT6_MCAN_3_SUB_1_STAT_LEN                        RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT6_MCAN_2_SUB_1_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT6_MCAN_2_SUB_1_STAT_POS                        RBA_REG_MC_RGM_UL(5)
#define RBA_REG_MC_RGM_PSTAT6_MCAN_2_SUB_1_STAT_LEN                        RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT6_MCAN_1_SUB_1_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT6_MCAN_1_SUB_1_STAT_POS                        RBA_REG_MC_RGM_UL(6)
#define RBA_REG_MC_RGM_PSTAT6_MCAN_1_SUB_1_STAT_LEN                        RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT6_CAN_RAM_SUB_1_CTR_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT6_CAN_RAM_SUB_1_CTR_STAT_POS                   RBA_REG_MC_RGM_UL(10)
#define RBA_REG_MC_RGM_PSTAT6_CAN_RAM_SUB_1_CTR_STAT_LEN                   RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT6_LINFLEXD_15_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT6_LINFLEXD_15_STAT_POS                         RBA_REG_MC_RGM_UL(21)
#define RBA_REG_MC_RGM_PSTAT6_LINFLEXD_15_STAT_LEN                         RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT6_LINFLEXD_13_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT6_LINFLEXD_13_STAT_POS                         RBA_REG_MC_RGM_UL(22)
#define RBA_REG_MC_RGM_PSTAT6_LINFLEXD_13_STAT_LEN                         RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT6_LINFLEXD_11_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT6_LINFLEXD_11_STAT_POS                         RBA_REG_MC_RGM_UL(23)
#define RBA_REG_MC_RGM_PSTAT6_LINFLEXD_11_STAT_LEN                         RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT6_LINFLEXD_9_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT6_LINFLEXD_9_STAT_POS                          RBA_REG_MC_RGM_UL(24)
#define RBA_REG_MC_RGM_PSTAT6_LINFLEXD_9_STAT_LEN                          RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT6_LINFLEXD_7_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT6_LINFLEXD_7_STAT_POS                          RBA_REG_MC_RGM_UL(25)
#define RBA_REG_MC_RGM_PSTAT6_LINFLEXD_7_STAT_LEN                          RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT6_LINFLEXD_5_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT6_LINFLEXD_5_STAT_POS                          RBA_REG_MC_RGM_UL(26)
#define RBA_REG_MC_RGM_PSTAT6_LINFLEXD_5_STAT_LEN                          RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT6_LINFLEXD_3_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT6_LINFLEXD_3_STAT_POS                          RBA_REG_MC_RGM_UL(27)
#define RBA_REG_MC_RGM_PSTAT6_LINFLEXD_3_STAT_LEN                          RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT6_LINFLEXD_1_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT6_LINFLEXD_1_STAT_POS                          RBA_REG_MC_RGM_UL(28)
#define RBA_REG_MC_RGM_PSTAT6_LINFLEXD_1_STAT_LEN                          RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT6_DSPI_9_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT6_DSPI_9_STAT_POS                              RBA_REG_MC_RGM_UL(31)
#define RBA_REG_MC_RGM_PSTAT6_DSPI_9_STAT_LEN                              RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT7_DSPI_7_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT7_DSPI_7_STAT_POS                              RBA_REG_MC_RGM_UL(0)
#define RBA_REG_MC_RGM_PSTAT7_DSPI_7_STAT_LEN                              RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT7_DSPI_5_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT7_DSPI_5_STAT_POS                              RBA_REG_MC_RGM_UL(1)
#define RBA_REG_MC_RGM_PSTAT7_DSPI_5_STAT_LEN                              RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT7_DSPI_3_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT7_DSPI_3_STAT_POS                              RBA_REG_MC_RGM_UL(2)
#define RBA_REG_MC_RGM_PSTAT7_DSPI_3_STAT_LEN                              RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT7_DSPI_1_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT7_DSPI_1_STAT_POS                              RBA_REG_MC_RGM_UL(3)
#define RBA_REG_MC_RGM_PSTAT7_DSPI_1_STAT_LEN                              RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT7_SENT_1_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT7_SENT_1_STAT_POS                              RBA_REG_MC_RGM_UL(8)
#define RBA_REG_MC_RGM_PSTAT7_SENT_1_STAT_LEN                              RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT7_FLEXRAY_1_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT7_FLEXRAY_1_STAT_POS                           RBA_REG_MC_RGM_UL(11)
#define RBA_REG_MC_RGM_PSTAT7_FLEXRAY_1_STAT_LEN                           RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT7_PSI5_1_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT7_PSI5_1_STAT_POS                              RBA_REG_MC_RGM_UL(15)
#define RBA_REG_MC_RGM_PSTAT7_PSI5_1_STAT_LEN                              RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT7_EMIOS_1_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT7_EMIOS_1_STAT_POS                             RBA_REG_MC_RGM_UL(16)
#define RBA_REG_MC_RGM_PSTAT7_EMIOS_1_STAT_LEN                             RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT7_EMIOS_0_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT7_EMIOS_0_STAT_POS                             RBA_REG_MC_RGM_UL(17)
#define RBA_REG_MC_RGM_PSTAT7_EMIOS_0_STAT_LEN                             RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT7_STDBY_CTU_0_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT7_STDBY_CTU_0_STAT_POS                         RBA_REG_MC_RGM_UL(18)
#define RBA_REG_MC_RGM_PSTAT7_STDBY_CTU_0_STAT_LEN                         RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT7_BODY_CTU_0_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT7_BODY_CTU_0_STAT_POS                          RBA_REG_MC_RGM_UL(19)
#define RBA_REG_MC_RGM_PSTAT7_BODY_CTU_0_STAT_LEN                          RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT7_ECTU_0_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT7_ECTU_0_STAT_POS                              RBA_REG_MC_RGM_UL(20)
#define RBA_REG_MC_RGM_PSTAT7_ECTU_0_STAT_LEN                              RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT7_ECTU_1_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT7_ECTU_1_STAT_POS                              RBA_REG_MC_RGM_UL(21)
#define RBA_REG_MC_RGM_PSTAT7_ECTU_1_STAT_LEN                              RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT7_SARADC_10BIT_1_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT7_SARADC_10BIT_1_STAT_POS                      RBA_REG_MC_RGM_UL(23)
#define RBA_REG_MC_RGM_PSTAT7_SARADC_10BIT_1_STAT_LEN                      RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT7_SARADC_3_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT7_SARADC_3_STAT_POS                            RBA_REG_MC_RGM_UL(30)
#define RBA_REG_MC_RGM_PSTAT7_SARADC_3_STAT_LEN                            RBA_REG_MC_RGM_UL(1)

/* RBA_REG_MC_RGM_PSTAT7_SARADC_1_STAT (RO) */
#define RBA_REG_MC_RGM_PSTAT7_SARADC_1_STAT_POS                            RBA_REG_MC_RGM_UL(31)
#define RBA_REG_MC_RGM_PSTAT7_SARADC_1_STAT_LEN                            RBA_REG_MC_RGM_UL(1)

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
