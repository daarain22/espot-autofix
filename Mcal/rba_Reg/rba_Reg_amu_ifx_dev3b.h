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

#ifndef RBA_AMU_IFX_DEV3B_H
#define RBA_AMU_IFX_DEV3B_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_AMU_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module AMU on TC27xA
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */


typedef struct
{
    volatile uint32 CTRL1;                                //[0xF8700x00] : Control Register 1
    volatile uint32 EER;                                  //[0xF8700x04] : Error Enable Register
    volatile uint32 P10SINT;                              //[0xF8700x08] : Parameter p10 Register
    volatile uint32 P6SINT;                               //[0xF8700x0C] : Parameter p6 Register
    volatile uint32 P7SINT;                               //[0xF8700x10] : Parameter p7 Register
    volatile uint32 P8SINT;                               //[0xF8700x14] : Parameter p8 Register
    volatile uint32 P9DOUBLELOW32;                        //[0xF8700x18] : Parameter p9 Register
    volatile uint32 P9DOUBLEHIGH32;                       //[0xF8700x1C] : Parameter p9 Register
    volatile const float32* VPFLOAT;                      //[0xF8700x20] : Coefficient Matrix V Register
    volatile const float32* LPFLOAT;                      //[0xF8700x24] : Coefficient Matrix L Register
    volatile const float32* P1PFLOAT;                     //[0xF8700x28] : Parameter p1 Register
    volatile const float32* P2PFLOAT;                     //[0xF8700x2C] : Parameter p2 Register
    volatile const float32* P3PFLOAT;                     //[0xF8700x30] : Parameter p3 Register
    volatile float32 P4FLOAT;                             //[0xF8700x34] : Parameter p4 Register
    volatile float32 P5FLOAT;                             //[0xF8700x38] : Parameter p5 Register
    volatile const float32* UPFLOAT;                      //[0xF8700x3C] : Input Vector u Register
    volatile uint32 OLCOMP;                               //[0xF8700x40] : P8 Comparator Register
    volatile uint32 CTRL0;                                //[0xF8700x44] : Control Register 0
    volatile uint32 RESERVED0[14];                        //[0xF8700x48...0xF8700x7C] : reserved space
    volatile uint32 ZDOUBLELOW32;                         //[0xF8700x80] : Z Result Low word
    volatile uint32 ZDOUBLEHIGH32;                        //[0xF8700x84] : Z Result High Word
    volatile float32 ZFLOAT;                              //[0xF8700x88] : Z Result (single)
    volatile uint32 CTRL0MIR;                             //[0xF8700x8C] : Mirror of Control Register 0
    volatile uint32 YDOUBLELOW32;                         //[0xF8700x90] : Intermediate Result v Register
    volatile uint32 YDOUBLEHIGH32;                        //[0xF8700x94] : Intermediate Result v Register
    volatile float32 YFLOAT;                              //[0xF8700x98] : Intermediate Result (single)
    volatile uint32 ERRSR;                                //[0xF8700x9C] : Error Status Register
    volatile uint32 P8SINTMIR;                            //[0xF8700xA0] : P8 Mirror Register
    volatile uint32 RESERVED2;                            //[0xF8700xA4] : reserved space
    volatile const float32* UCURRPFLOAT;                  //[0xF8700xA8] : Current Input Vector Pointer Register
    volatile const float32* P1CURRPFLOAT;                 //[0xF8700xAC] : Current Parameter p1 Pointer Register
    volatile const float32* P2CURRPFLOAT;                 //[0xF8700xB0] : Current Parameter p2 Pointer Register
    volatile const float32* P3CURRPFLOAT;                 //[0xF8700xB4] : Current Parameter p3 Pointer Register
    volatile const float32* VCURRPFLOAT;                  //[0xF8700xB8] : Current Coefficient Matrix V Pointer Register
    volatile const float32* LCURRPFLOAT;                  //[0xF8700xBC] : Current Coefficient Array L Pointer Register
    volatile uint32 RESERVED3[16];                        //[0xF8700xC0...0xF8700xFC] Reserved space
} rba_Reg_AMU_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_AMU_tst AMU0             RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_AMU_tst AMU1             RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_AMU_tst AMU[2]           RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_AMU_MODID_MODREV (r) */
#define RBA_REG_AMU_MODID_MODREV_POS                                       RBA_REG_AMU_UL(0)
#define RBA_REG_AMU_MODID_MODREV_LEN                                       RBA_REG_AMU_UL(8)

/* RBA_REG_AMU_MODID_MODTYPE (r) */
#define RBA_REG_AMU_MODID_MODTYPE_POS                                      RBA_REG_AMU_UL(8)
#define RBA_REG_AMU_MODID_MODTYPE_LEN                                      RBA_REG_AMU_UL(8)

/* RBA_REG_AMU_MODID_MODNUMBER (r) */
#define RBA_REG_AMU_MODID_MODNUMBER_POS                                    RBA_REG_AMU_UL(16)
#define RBA_REG_AMU_MODID_MODNUMBER_LEN                                    RBA_REG_AMU_UL(16)

/* RBA_REG_AMU_CTRL1_EXPFIX (rw) */
#define RBA_REG_AMU_CTRL1_EXPFIX_POS                                       RBA_REG_AMU_UL(0)
#define RBA_REG_AMU_CTRL1_EXPFIX_LEN                                       RBA_REG_AMU_UL(7)

/* RBA_REG_AMU_CTRL1_VFRMT (rw) */
#define RBA_REG_AMU_CTRL1_VFRMT_POS                                        RBA_REG_AMU_UL(16)
#define RBA_REG_AMU_CTRL1_VFRMT_LEN                                        RBA_REG_AMU_UL(2)

/* RBA_REG_AMU_CTRL1_CFGSET (r) */
#define RBA_REG_AMU_CTRL1_CFGSET_POS                                       RBA_REG_AMU_UL(18)
#define RBA_REG_AMU_CTRL1_CFGSET_LEN                                       RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_EER_P7MAX (rw) */
#define RBA_REG_AMU_EER_P7MAX_POS                                          RBA_REG_AMU_UL(0)
#define RBA_REG_AMU_EER_P7MAX_LEN                                          RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_EER_IINF (rw) */
#define RBA_REG_AMU_EER_IINF_POS                                           RBA_REG_AMU_UL(1)
#define RBA_REG_AMU_EER_IINF_LEN                                           RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_EER_INAN (rw) */
#define RBA_REG_AMU_EER_INAN_POS                                           RBA_REG_AMU_UL(2)
#define RBA_REG_AMU_EER_INAN_LEN                                           RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_EER_OOV (rw) */
#define RBA_REG_AMU_EER_OOV_POS                                            RBA_REG_AMU_UL(3)
#define RBA_REG_AMU_EER_OOV_LEN                                            RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_EER_ME (rw) */
#define RBA_REG_AMU_EER_ME_POS                                             RBA_REG_AMU_UL(4)
#define RBA_REG_AMU_EER_ME_LEN                                             RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_EER_REGACC (rw) */
#define RBA_REG_AMU_EER_REGACC_POS                                         RBA_REG_AMU_UL(5)
#define RBA_REG_AMU_EER_REGACC_LEN                                         RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_EER_DENORM (rw) */
#define RBA_REG_AMU_EER_DENORM_POS                                         RBA_REG_AMU_UL(6)
#define RBA_REG_AMU_EER_DENORM_LEN                                         RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_EER_RES (r) */
#define RBA_REG_AMU_EER_RES_POS                                            RBA_REG_AMU_UL(7)
#define RBA_REG_AMU_EER_RES_LEN                                            RBA_REG_AMU_UL(8)

/* RBA_REG_AMU_EER_ECC_STOP (r) */
#define RBA_REG_AMU_EER_ECC_STOP_POS                                       RBA_REG_AMU_UL(15)
#define RBA_REG_AMU_EER_ECC_STOP_LEN                                       RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_EER_DENEN (rwh) */
#define RBA_REG_AMU_EER_DENEN_POS                                          RBA_REG_AMU_UL(22)
#define RBA_REG_AMU_EER_DENEN_LEN                                          RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_EER_EECN (w) */
#define RBA_REG_AMU_EER_EECN_POS                                           RBA_REG_AMU_UL(23)
#define RBA_REG_AMU_EER_EECN_LEN                                           RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_EER_CMEEN (rwh) */
#define RBA_REG_AMU_EER_CMEEN_POS                                          RBA_REG_AMU_UL(30)
#define RBA_REG_AMU_EER_CMEEN_LEN                                          RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_EER_CMECN (rwh) */
#define RBA_REG_AMU_EER_CMECN_POS                                          RBA_REG_AMU_UL(31)
#define RBA_REG_AMU_EER_CMECN_LEN                                          RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_P10SINT_NCROSSING (rw) */
#define RBA_REG_AMU_P10SINT_NCROSSING_POS                                  RBA_REG_AMU_UL(0)
#define RBA_REG_AMU_P10SINT_NCROSSING_LEN                                  RBA_REG_AMU_UL(16)

/* RBA_REG_AMU_P10SINT_RES (r) */
#define RBA_REG_AMU_P10SINT_RES_POS                                        RBA_REG_AMU_UL(16)
#define RBA_REG_AMU_P10SINT_RES_LEN                                        RBA_REG_AMU_UL(16)

/* RBA_REG_AMU_P6SINT_NEND (rw) */
#define RBA_REG_AMU_P6SINT_NEND_POS                                        RBA_REG_AMU_UL(0)
#define RBA_REG_AMU_P6SINT_NEND_LEN                                        RBA_REG_AMU_UL(16)

/* RBA_REG_AMU_P6SINT_RES (r) */
#define RBA_REG_AMU_P6SINT_RES_POS                                         RBA_REG_AMU_UL(16)
#define RBA_REG_AMU_P6SINT_RES_LEN                                         RBA_REG_AMU_UL(16)

/* RBA_REG_AMU_P7SINT_M (rw) */
#define RBA_REG_AMU_P7SINT_M_POS                                           RBA_REG_AMU_UL(0)
#define RBA_REG_AMU_P7SINT_M_LEN                                           RBA_REG_AMU_UL(16)

/* RBA_REG_AMU_P7SINT_RES (r) */
#define RBA_REG_AMU_P7SINT_RES_POS                                         RBA_REG_AMU_UL(16)
#define RBA_REG_AMU_P7SINT_RES_LEN                                         RBA_REG_AMU_UL(16)

/* RBA_REG_AMU_P8SINT_NSTART (rw) */
#define RBA_REG_AMU_P8SINT_NSTART_POS                                      RBA_REG_AMU_UL(0)
#define RBA_REG_AMU_P8SINT_NSTART_LEN                                      RBA_REG_AMU_UL(16)

/* RBA_REG_AMU_P8SINT_RES (r) */
#define RBA_REG_AMU_P8SINT_RES_POS                                         RBA_REG_AMU_UL(16)
#define RBA_REG_AMU_P8SINT_RES_LEN                                         RBA_REG_AMU_UL(16)

/* RBA_REG_AMU_P9DOUBLELOW32_P9DOUBLE (rw) */
#define RBA_REG_AMU_P9DOUBLELOW32_P9DOUBLE_POS                             RBA_REG_AMU_UL(0)
#define RBA_REG_AMU_P9DOUBLELOW32_P9DOUBLE_LEN                             RBA_REG_AMU_UL(32)

/* RBA_REG_AMU_P9DOUBLEHIGH32_P9DOUBLE (rw) */
#define RBA_REG_AMU_P9DOUBLEHIGH32_P9DOUBLE_POS                            RBA_REG_AMU_UL(0)
#define RBA_REG_AMU_P9DOUBLEHIGH32_P9DOUBLE_LEN                            RBA_REG_AMU_UL(32)

/* RBA_REG_AMU_VPFLOAT_VPFLOAT (rw) */
#define RBA_REG_AMU_VPFLOAT_VPFLOAT_POS                                    RBA_REG_AMU_UL(0)
#define RBA_REG_AMU_VPFLOAT_VPFLOAT_LEN                                    RBA_REG_AMU_UL(32)

/* RBA_REG_AMU_P1PFLOAT_P1PFLOAT (rwh) */
#define RBA_REG_AMU_P1PFLOAT_P1PFLOAT_POS                                  RBA_REG_AMU_UL(0)
#define RBA_REG_AMU_P1PFLOAT_P1PFLOAT_LEN                                  RBA_REG_AMU_UL(32)

/* RBA_REG_AMU_P2PFLOAT_P2PFLOAT (rwh) */
#define RBA_REG_AMU_P2PFLOAT_P2PFLOAT_POS                                  RBA_REG_AMU_UL(0)
#define RBA_REG_AMU_P2PFLOAT_P2PFLOAT_LEN                                  RBA_REG_AMU_UL(32)

/* RBA_REG_AMU_P3PFLOAT_P3PFLOAT (rwh) */
#define RBA_REG_AMU_P3PFLOAT_P3PFLOAT_POS                                  RBA_REG_AMU_UL(0)
#define RBA_REG_AMU_P3PFLOAT_P3PFLOAT_LEN                                  RBA_REG_AMU_UL(32)

/* RBA_REG_AMU_P4FLOAT_P4FLOAT (rw) */
#define RBA_REG_AMU_P4FLOAT_P4FLOAT_POS                                    RBA_REG_AMU_UL(0)
#define RBA_REG_AMU_P4FLOAT_P4FLOAT_LEN                                    RBA_REG_AMU_UL(32)

/* RBA_REG_AMU_P5FLOAT_P5FLOAT (rw) */
#define RBA_REG_AMU_P5FLOAT_P5FLOAT_POS                                    RBA_REG_AMU_UL(0)
#define RBA_REG_AMU_P5FLOAT_P5FLOAT_LEN                                    RBA_REG_AMU_UL(32)

/* RBA_REG_AMU_UPFLOAT_UPFLOAT (rwh) */
#define RBA_REG_AMU_UPFLOAT_UPFLOAT_POS                                    RBA_REG_AMU_UL(0)
#define RBA_REG_AMU_UPFLOAT_UPFLOAT_LEN                                    RBA_REG_AMU_UL(32)

/* RBA_REG_AMU_CTRL0_EN (rwh) */
#define RBA_REG_AMU_CTRL0_EN_POS                                           RBA_REG_AMU_UL(0)
#define RBA_REG_AMU_CTRL0_EN_LEN                                           RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_CTRL0_ENCN (rw) */
#define RBA_REG_AMU_CTRL0_ENCN_POS                                         RBA_REG_AMU_UL(1)
#define RBA_REG_AMU_CTRL0_ENCN_LEN                                         RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_CTRL0_READY (rh) */
#define RBA_REG_AMU_CTRL0_READY_POS                                        RBA_REG_AMU_UL(2)
#define RBA_REG_AMU_CTRL0_READY_LEN                                        RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_CTRL0_SDOWN (rw) */
#define RBA_REG_AMU_CTRL0_SDOWN_POS                                        RBA_REG_AMU_UL(3)
#define RBA_REG_AMU_CTRL0_SDOWN_LEN                                        RBA_REG_AMU_UL(2)

/* RBA_REG_AMU_CTRL0_SDOWNCN (rw) */
#define RBA_REG_AMU_CTRL0_SDOWNCN_POS                                      RBA_REG_AMU_UL(5)
#define RBA_REG_AMU_CTRL0_SDOWNCN_LEN                                      RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_CTRL0_LI (rh) */
#define RBA_REG_AMU_CTRL0_LI_POS                                           RBA_REG_AMU_UL(6)
#define RBA_REG_AMU_CTRL0_LI_LEN                                           RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_CTRL0_ERR (rh) */
#define RBA_REG_AMU_CTRL0_ERR_POS                                          RBA_REG_AMU_UL(7)
#define RBA_REG_AMU_CTRL0_ERR_LEN                                          RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_CTRL0_LIM2RDY (rw) */
#define RBA_REG_AMU_CTRL0_LIM2RDY_POS                                      RBA_REG_AMU_UL(8)
#define RBA_REG_AMU_CTRL0_LIM2RDY_LEN                                      RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_CTRL0_RDY2LIM (rw) */
#define RBA_REG_AMU_CTRL0_RDY2LIM_POS                                      RBA_REG_AMU_UL(9)
#define RBA_REG_AMU_CTRL0_RDY2LIM_LEN                                      RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_CTRL0_SL (rw) */
#define RBA_REG_AMU_CTRL0_SL_POS                                           RBA_REG_AMU_UL(10)
#define RBA_REG_AMU_CTRL0_SL_LEN                                           RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_CTRL0_REGACCEN (rw) */
#define RBA_REG_AMU_CTRL0_REGACCEN_POS                                     RBA_REG_AMU_UL(11)
#define RBA_REG_AMU_CTRL0_REGACCEN_LEN                                     RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_CTRL0_MAX (rw) */
#define RBA_REG_AMU_CTRL0_MAX_POS                                          RBA_REG_AMU_UL(12)
#define RBA_REG_AMU_CTRL0_MAX_LEN                                          RBA_REG_AMU_UL(3)

/* RBA_REG_AMU_CTRL0_MAXCN (rw) */
#define RBA_REG_AMU_CTRL0_MAXCN_POS                                        RBA_REG_AMU_UL(15)
#define RBA_REG_AMU_CTRL0_MAXCN_LEN                                        RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_CTRL0_ID (rw) */
#define RBA_REG_AMU_CTRL0_ID_POS                                           RBA_REG_AMU_UL(16)
#define RBA_REG_AMU_CTRL0_ID_LEN                                           RBA_REG_AMU_UL(7)

/* RBA_REG_AMU_CTRL0_IDCN (rw) */
#define RBA_REG_AMU_CTRL0_IDCN_POS                                         RBA_REG_AMU_UL(23)
#define RBA_REG_AMU_CTRL0_IDCN_LEN                                         RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_CTRL0_CSH (rw) */
#define RBA_REG_AMU_CTRL0_CSH_POS                                          RBA_REG_AMU_UL(24)
#define RBA_REG_AMU_CTRL0_CSH_LEN                                          RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_CTRL0_CSHCN (w) */
#define RBA_REG_AMU_CTRL0_CSHCN_POS                                        RBA_REG_AMU_UL(25)
#define RBA_REG_AMU_CTRL0_CSHCN_LEN                                        RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_CTRL0_HSPEED (rw) */
#define RBA_REG_AMU_CTRL0_HSPEED_POS                                       RBA_REG_AMU_UL(26)
#define RBA_REG_AMU_CTRL0_HSPEED_LEN                                       RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_CTRL0_HSPEEDCN (w) */
#define RBA_REG_AMU_CTRL0_HSPEEDCN_POS                                     RBA_REG_AMU_UL(27)
#define RBA_REG_AMU_CTRL0_HSPEEDCN_LEN                                     RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_CTRL0_CSHS (rh) */
#define RBA_REG_AMU_CTRL0_CSHS_POS                                         RBA_REG_AMU_UL(30)
#define RBA_REG_AMU_CTRL0_CSHS_LEN                                         RBA_REG_AMU_UL(2)

/* RBA_REG_AMU_RETURN_RETURN (rh) */
#define RBA_REG_AMU_RETURN_RETURN_POS                                      RBA_REG_AMU_UL(0)
#define RBA_REG_AMU_RETURN_RETURN_LEN                                      RBA_REG_AMU_UL(32)

/* RBA_REG_AMU_CTRL0MIR_EN (rh) */
#define RBA_REG_AMU_CTRL0MIR_EN_POS                                        RBA_REG_AMU_UL(0)
#define RBA_REG_AMU_CTRL0MIR_EN_LEN                                        RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_CTRL0MIR_RES (r) */
#define RBA_REG_AMU_CTRL0MIR_RES_POS                                       RBA_REG_AMU_UL(1)
#define RBA_REG_AMU_CTRL0MIR_RES_LEN                                       RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_CTRL0MIR_READY (rh) */
#define RBA_REG_AMU_CTRL0MIR_READY_POS                                     RBA_REG_AMU_UL(2)
#define RBA_REG_AMU_CTRL0MIR_READY_LEN                                     RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_CTRL0MIR_SDOWN (rh) */
#define RBA_REG_AMU_CTRL0MIR_SDOWN_POS                                     RBA_REG_AMU_UL(3)
#define RBA_REG_AMU_CTRL0MIR_SDOWN_LEN                                     RBA_REG_AMU_UL(2)

/* RBA_REG_AMU_CTRL0MIR_LI (rh) */
#define RBA_REG_AMU_CTRL0MIR_LI_POS                                        RBA_REG_AMU_UL(6)
#define RBA_REG_AMU_CTRL0MIR_LI_LEN                                        RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_CTRL0MIR_ERR (rh) */
#define RBA_REG_AMU_CTRL0MIR_ERR_POS                                       RBA_REG_AMU_UL(7)
#define RBA_REG_AMU_CTRL0MIR_ERR_LEN                                       RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_CTRL0MIR_LIM2RDY (rh) */
#define RBA_REG_AMU_CTRL0MIR_LIM2RDY_POS                                   RBA_REG_AMU_UL(8)
#define RBA_REG_AMU_CTRL0MIR_LIM2RDY_LEN                                   RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_CTRL0MIR_RDY2LIM (rh) */
#define RBA_REG_AMU_CTRL0MIR_RDY2LIM_POS                                   RBA_REG_AMU_UL(9)
#define RBA_REG_AMU_CTRL0MIR_RDY2LIM_LEN                                   RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_CTRL0MIR_MAX (rh) */
#define RBA_REG_AMU_CTRL0MIR_MAX_POS                                       RBA_REG_AMU_UL(12)
#define RBA_REG_AMU_CTRL0MIR_MAX_LEN                                       RBA_REG_AMU_UL(3)

/* RBA_REG_AMU_CTRL0MIR_ID (rh) */
#define RBA_REG_AMU_CTRL0MIR_ID_POS                                        RBA_REG_AMU_UL(16)
#define RBA_REG_AMU_CTRL0MIR_ID_LEN                                        RBA_REG_AMU_UL(7)

/* RBA_REG_AMU_VDOUBLELOW32_VDOUBLE (rh) */
#define RBA_REG_AMU_VDOUBLELOW32_VDOUBLE_POS                               RBA_REG_AMU_UL(0)
#define RBA_REG_AMU_VDOUBLELOW32_VDOUBLE_LEN                               RBA_REG_AMU_UL(32)

/* RBA_REG_AMU_VDOUBLEHIGH32_VDOUBLE (rh) */
#define RBA_REG_AMU_VDOUBLEHIGH32_VDOUBLE_POS                              RBA_REG_AMU_UL(0)
#define RBA_REG_AMU_VDOUBLEHIGH32_VDOUBLE_LEN                              RBA_REG_AMU_UL(32)

/* RBA_REG_AMU_VFLOAT_VFLOAT (rh) */
#define RBA_REG_AMU_VFLOAT_VFLOAT_POS                                      RBA_REG_AMU_UL(0)
#define RBA_REG_AMU_VFLOAT_VFLOAT_LEN                                      RBA_REG_AMU_UL(32)

/* RBA_REG_AMU_ERRSR_P7MAX (rh) */
#define RBA_REG_AMU_ERRSR_P7MAX_POS                                        RBA_REG_AMU_UL(0)
#define RBA_REG_AMU_ERRSR_P7MAX_LEN                                        RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_ERRSR_IINF (rh) */
#define RBA_REG_AMU_ERRSR_IINF_POS                                         RBA_REG_AMU_UL(1)
#define RBA_REG_AMU_ERRSR_IINF_LEN                                         RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_ERRSR_INAN (rh) */
#define RBA_REG_AMU_ERRSR_INAN_POS                                         RBA_REG_AMU_UL(2)
#define RBA_REG_AMU_ERRSR_INAN_LEN                                         RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_ERRSR_OOV (rh) */
#define RBA_REG_AMU_ERRSR_OOV_POS                                          RBA_REG_AMU_UL(3)
#define RBA_REG_AMU_ERRSR_OOV_LEN                                          RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_ERRSR_ME (rh) */
#define RBA_REG_AMU_ERRSR_ME_POS                                           RBA_REG_AMU_UL(4)
#define RBA_REG_AMU_ERRSR_ME_LEN                                           RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_ERRSR_REGACC (rh) */
#define RBA_REG_AMU_ERRSR_REGACC_POS                                       RBA_REG_AMU_UL(5)
#define RBA_REG_AMU_ERRSR_REGACC_LEN                                       RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_ERRSR_DENORM (rh) */
#define RBA_REG_AMU_ERRSR_DENORM_POS                                       RBA_REG_AMU_UL(6)
#define RBA_REG_AMU_ERRSR_DENORM_LEN                                       RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_ERRSR_RES (r) */
#define RBA_REG_AMU_ERRSR_RES_POS                                          RBA_REG_AMU_UL(7)
#define RBA_REG_AMU_ERRSR_RES_LEN                                          RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_ERRSR_ALGOPOS (rh) */
#define RBA_REG_AMU_ERRSR_ALGOPOS_POS                                      RBA_REG_AMU_UL(8)
#define RBA_REG_AMU_ERRSR_ALGOPOS_LEN                                      RBA_REG_AMU_UL(4)

/* RBA_REG_AMU_ERRSR_MEC (rh) */
#define RBA_REG_AMU_ERRSR_MEC_POS                                          RBA_REG_AMU_UL(12)
#define RBA_REG_AMU_ERRSR_MEC_LEN                                          RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_ERRSR_MEU (rh) */
#define RBA_REG_AMU_ERRSR_MEU_POS                                          RBA_REG_AMU_UL(13)
#define RBA_REG_AMU_ERRSR_MEU_LEN                                          RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_ERRSR_CME (rh) */
#define RBA_REG_AMU_ERRSR_CME_POS                                          RBA_REG_AMU_UL(14)
#define RBA_REG_AMU_ERRSR_CME_LEN                                          RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_ERRSR_SRI_ECC (rh) */
#define RBA_REG_AMU_ERRSR_SRI_ECC_POS                                      RBA_REG_AMU_UL(15)
#define RBA_REG_AMU_ERRSR_SRI_ECC_LEN                                      RBA_REG_AMU_UL(1)

/* RBA_REG_AMU_P8SINTMIR_NSTART (rh) */
#define RBA_REG_AMU_P8SINTMIR_NSTART_POS                                   RBA_REG_AMU_UL(0)
#define RBA_REG_AMU_P8SINTMIR_NSTART_LEN                                   RBA_REG_AMU_UL(16)

/* RBA_REG_AMU_P8SINTMIR_RES (r) */
#define RBA_REG_AMU_P8SINTMIR_RES_POS                                      RBA_REG_AMU_UL(16)
#define RBA_REG_AMU_P8SINTMIR_RES_LEN                                      RBA_REG_AMU_UL(16)

/* RBA_REG_AMU_UCURRPFLOAT_UPFLOAT (rh) */
#define RBA_REG_AMU_UCURRPFLOAT_UPFLOAT_POS                                RBA_REG_AMU_UL(0)
#define RBA_REG_AMU_UCURRPFLOAT_UPFLOAT_LEN                                RBA_REG_AMU_UL(32)

/* RBA_REG_AMU_P1CURRPFLOAT_P1PFLOAT (rh) */
#define RBA_REG_AMU_P1CURRPFLOAT_P1PFLOAT_POS                              RBA_REG_AMU_UL(0)
#define RBA_REG_AMU_P1CURRPFLOAT_P1PFLOAT_LEN                              RBA_REG_AMU_UL(32)

/* RBA_REG_AMU_P2CURRPFLOAT_P2PFLOAT (rh) */
#define RBA_REG_AMU_P2CURRPFLOAT_P2PFLOAT_POS                              RBA_REG_AMU_UL(0)
#define RBA_REG_AMU_P2CURRPFLOAT_P2PFLOAT_LEN                              RBA_REG_AMU_UL(32)

/* RBA_REG_AMU_P3CURRPFLOAT_P3PFLOAT (rh) */
#define RBA_REG_AMU_P3CURRPFLOAT_P3PFLOAT_POS                              RBA_REG_AMU_UL(0)
#define RBA_REG_AMU_P3CURRPFLOAT_P3PFLOAT_LEN                              RBA_REG_AMU_UL(32)

/* RBA_REG_AMU_VCURRPFLOAT_VPFLOAT (rh) */
#define RBA_REG_AMU_VCURRPFLOAT_VPFLOAT_POS                                RBA_REG_AMU_UL(0)
#define RBA_REG_AMU_VCURRPFLOAT_VPFLOAT_LEN                                RBA_REG_AMU_UL(32)

/* RBA_REG_AMU_OLCOMP_CP8H2N (rw) */
#define RBA_REG_AMU_OLCOMP_CP8H2N_POS                                      RBA_REG_AMU_UL(0)
#define RBA_REG_AMU_OLCOMP_CP8H2N_LEN                                      RBA_REG_AMU_UL(16)

/* RBA_REG_AMU_OLCOMP_CPHN2H (rh) */
#define RBA_REG_AMU_OLCOMP_CPHN2H_POS                                      RBA_REG_AMU_UL(16)
#define RBA_REG_AMU_OLCOMP_CPHN2H_LEN                                      RBA_REG_AMU_UL(16)

/* RBA_REG_AMU0_MODID_MODREV (r) */
#define RBA_REG_AMU0_MODID_MODREV_POS                                      RBA_REG_AMU_UL(0)
#define RBA_REG_AMU0_MODID_MODREV_LEN                                      RBA_REG_AMU_UL(8)

/* RBA_REG_AMU0_MODID_MODTYPE (r) */
#define RBA_REG_AMU0_MODID_MODTYPE_POS                                     RBA_REG_AMU_UL(8)
#define RBA_REG_AMU0_MODID_MODTYPE_LEN                                     RBA_REG_AMU_UL(8)

/* RBA_REG_AMU0_MODID_MODNUMBER (r) */
#define RBA_REG_AMU0_MODID_MODNUMBER_POS                                   RBA_REG_AMU_UL(16)
#define RBA_REG_AMU0_MODID_MODNUMBER_LEN                                   RBA_REG_AMU_UL(16)

/* RBA_REG_AMU0_CTRL1_EXPFIX (rw) */
#define RBA_REG_AMU0_CTRL1_EXPFIX_POS                                      RBA_REG_AMU_UL(0)
#define RBA_REG_AMU0_CTRL1_EXPFIX_LEN                                      RBA_REG_AMU_UL(7)

/* RBA_REG_AMU0_CTRL1_VFRMT (rw) */
#define RBA_REG_AMU0_CTRL1_VFRMT_POS                                       RBA_REG_AMU_UL(16)
#define RBA_REG_AMU0_CTRL1_VFRMT_LEN                                       RBA_REG_AMU_UL(2)

/* RBA_REG_AMU0_CTRL1_CFGSET (r) */
#define RBA_REG_AMU0_CTRL1_CFGSET_POS                                      RBA_REG_AMU_UL(18)
#define RBA_REG_AMU0_CTRL1_CFGSET_LEN                                      RBA_REG_AMU_UL(1)

/* RBA_REG_AMU0_EER_P7MAX (rw) */
#define RBA_REG_AMU0_EER_P7MAX_POS                                         RBA_REG_AMU_UL(0)
#define RBA_REG_AMU0_EER_P7MAX_LEN                                         RBA_REG_AMU_UL(1)

/* RBA_REG_AMU0_EER_IINF (rw) */
#define RBA_REG_AMU0_EER_IINF_POS                                          RBA_REG_AMU_UL(1)
#define RBA_REG_AMU0_EER_IINF_LEN                                          RBA_REG_AMU_UL(1)

/* RBA_REG_AMU0_EER_INAN (rw) */
#define RBA_REG_AMU0_EER_INAN_POS                                          RBA_REG_AMU_UL(2)
#define RBA_REG_AMU0_EER_INAN_LEN                                          RBA_REG_AMU_UL(1)

/* RBA_REG_AMU0_EER_OOV (rw) */
#define RBA_REG_AMU0_EER_OOV_POS                                           RBA_REG_AMU_UL(3)
#define RBA_REG_AMU0_EER_OOV_LEN                                           RBA_REG_AMU_UL(1)

/* RBA_REG_AMU0_EER_ME (rw) */
#define RBA_REG_AMU0_EER_ME_POS                                            RBA_REG_AMU_UL(4)
#define RBA_REG_AMU0_EER_ME_LEN                                            RBA_REG_AMU_UL(1)

/* RBA_REG_AMU0_EER_REGACC (rw) */
#define RBA_REG_AMU0_EER_REGACC_POS                                        RBA_REG_AMU_UL(5)
#define RBA_REG_AMU0_EER_REGACC_LEN                                        RBA_REG_AMU_UL(1)

/* RBA_REG_AMU0_EER_DENORM (rw) */
#define RBA_REG_AMU0_EER_DENORM_POS                                        RBA_REG_AMU_UL(6)
#define RBA_REG_AMU0_EER_DENORM_LEN                                        RBA_REG_AMU_UL(1)

/* RBA_REG_AMU0_EER_RES (r) */
#define RBA_REG_AMU0_EER_RES_POS                                           RBA_REG_AMU_UL(7)
#define RBA_REG_AMU0_EER_RES_LEN                                           RBA_REG_AMU_UL(8)

/* RBA_REG_AMU0_EER_ECC_STOP (r) */
#define RBA_REG_AMU0_EER_ECC_STOP_POS                                      RBA_REG_AMU_UL(15)
#define RBA_REG_AMU0_EER_ECC_STOP_LEN                                      RBA_REG_AMU_UL(1)

/* RBA_REG_AMU0_EER_DENEN (rwh) */
#define RBA_REG_AMU0_EER_DENEN_POS                                         RBA_REG_AMU_UL(22)
#define RBA_REG_AMU0_EER_DENEN_LEN                                         RBA_REG_AMU_UL(1)

/* RBA_REG_AMU0_EER_EECN (w) */
#define RBA_REG_AMU0_EER_EECN_POS                                          RBA_REG_AMU_UL(23)
#define RBA_REG_AMU0_EER_EECN_LEN                                          RBA_REG_AMU_UL(1)

/* RBA_REG_AMU0_EER_CMEEN (rwh) */
#define RBA_REG_AMU0_EER_CMEEN_POS                                         RBA_REG_AMU_UL(30)
#define RBA_REG_AMU0_EER_CMEEN_LEN                                         RBA_REG_AMU_UL(1)

/* RBA_REG_AMU0_EER_CMECN (rwh) */
#define RBA_REG_AMU0_EER_CMECN_POS                                         RBA_REG_AMU_UL(31)
#define RBA_REG_AMU0_EER_CMECN_LEN                                         RBA_REG_AMU_UL(1)

/* RBA_REG_AMU0_P10SINT_NCROSSING (rw) */
#define RBA_REG_AMU0_P10SINT_NCROSSING_POS                                 RBA_REG_AMU_UL(0)
#define RBA_REG_AMU0_P10SINT_NCROSSING_LEN                                 RBA_REG_AMU_UL(16)

/* RBA_REG_AMU0_P10SINT_RES (r) */
#define RBA_REG_AMU0_P10SINT_RES_POS                                       RBA_REG_AMU_UL(16)
#define RBA_REG_AMU0_P10SINT_RES_LEN                                       RBA_REG_AMU_UL(16)

/* RBA_REG_AMU0_P6SINT_NEND (rw) */
#define RBA_REG_AMU0_P6SINT_NEND_POS                                       RBA_REG_AMU_UL(0)
#define RBA_REG_AMU0_P6SINT_NEND_LEN                                       RBA_REG_AMU_UL(16)

/* RBA_REG_AMU0_P6SINT_RES (r) */
#define RBA_REG_AMU0_P6SINT_RES_POS                                        RBA_REG_AMU_UL(16)
#define RBA_REG_AMU0_P6SINT_RES_LEN                                        RBA_REG_AMU_UL(16)

/* RBA_REG_AMU0_P7SINT_M (rw) */
#define RBA_REG_AMU0_P7SINT_M_POS                                          RBA_REG_AMU_UL(0)
#define RBA_REG_AMU0_P7SINT_M_LEN                                          RBA_REG_AMU_UL(16)

/* RBA_REG_AMU0_P7SINT_RES (r) */
#define RBA_REG_AMU0_P7SINT_RES_POS                                        RBA_REG_AMU_UL(16)
#define RBA_REG_AMU0_P7SINT_RES_LEN                                        RBA_REG_AMU_UL(16)

/* RBA_REG_AMU0_P8SINT_NSTART (rw) */
#define RBA_REG_AMU0_P8SINT_NSTART_POS                                     RBA_REG_AMU_UL(0)
#define RBA_REG_AMU0_P8SINT_NSTART_LEN                                     RBA_REG_AMU_UL(16)

/* RBA_REG_AMU0_P8SINT_RES (r) */
#define RBA_REG_AMU0_P8SINT_RES_POS                                        RBA_REG_AMU_UL(16)
#define RBA_REG_AMU0_P8SINT_RES_LEN                                        RBA_REG_AMU_UL(16)

/* RBA_REG_AMU0_P9DOUBLELOW32_P9DOUBLE (rw) */
#define RBA_REG_AMU0_P9DOUBLELOW32_P9DOUBLE_POS                            RBA_REG_AMU_UL(0)
#define RBA_REG_AMU0_P9DOUBLELOW32_P9DOUBLE_LEN                            RBA_REG_AMU_UL(32)

/* RBA_REG_AMU0_P9DOUBLEHIGH32_P9DOUBLE (rw) */
#define RBA_REG_AMU0_P9DOUBLEHIGH32_P9DOUBLE_POS                           RBA_REG_AMU_UL(0)
#define RBA_REG_AMU0_P9DOUBLEHIGH32_P9DOUBLE_LEN                           RBA_REG_AMU_UL(32)

/* RBA_REG_AMU0_VPFLOAT_VPFLOAT (rw) */
#define RBA_REG_AMU0_VPFLOAT_VPFLOAT_POS                                   RBA_REG_AMU_UL(0)
#define RBA_REG_AMU0_VPFLOAT_VPFLOAT_LEN                                   RBA_REG_AMU_UL(32)

/* RBA_REG_AMU0_P1PFLOAT_P1PFLOAT (rwh) */
#define RBA_REG_AMU0_P1PFLOAT_P1PFLOAT_POS                                 RBA_REG_AMU_UL(0)
#define RBA_REG_AMU0_P1PFLOAT_P1PFLOAT_LEN                                 RBA_REG_AMU_UL(32)

/* RBA_REG_AMU0_P2PFLOAT_P2PFLOAT (rwh) */
#define RBA_REG_AMU0_P2PFLOAT_P2PFLOAT_POS                                 RBA_REG_AMU_UL(0)
#define RBA_REG_AMU0_P2PFLOAT_P2PFLOAT_LEN                                 RBA_REG_AMU_UL(32)

/* RBA_REG_AMU0_P3PFLOAT_P3PFLOAT (rwh) */
#define RBA_REG_AMU0_P3PFLOAT_P3PFLOAT_POS                                 RBA_REG_AMU_UL(0)
#define RBA_REG_AMU0_P3PFLOAT_P3PFLOAT_LEN                                 RBA_REG_AMU_UL(32)

/* RBA_REG_AMU0_P4FLOAT_P4FLOAT (rw) */
#define RBA_REG_AMU0_P4FLOAT_P4FLOAT_POS                                   RBA_REG_AMU_UL(0)
#define RBA_REG_AMU0_P4FLOAT_P4FLOAT_LEN                                   RBA_REG_AMU_UL(32)

/* RBA_REG_AMU0_P5FLOAT_P5FLOAT (rw) */
#define RBA_REG_AMU0_P5FLOAT_P5FLOAT_POS                                   RBA_REG_AMU_UL(0)
#define RBA_REG_AMU0_P5FLOAT_P5FLOAT_LEN                                   RBA_REG_AMU_UL(32)

/* RBA_REG_AMU0_UPFLOAT_UPFLOAT (rwh) */
#define RBA_REG_AMU0_UPFLOAT_UPFLOAT_POS                                   RBA_REG_AMU_UL(0)
#define RBA_REG_AMU0_UPFLOAT_UPFLOAT_LEN                                   RBA_REG_AMU_UL(32)

/* RBA_REG_AMU0_CTRL0_EN (rwh) */
#define RBA_REG_AMU0_CTRL0_EN_POS                                          RBA_REG_AMU_UL(0)
#define RBA_REG_AMU0_CTRL0_EN_LEN                                          RBA_REG_AMU_UL(1)

/* RBA_REG_AMU0_CTRL0_ENCN (rw) */
#define RBA_REG_AMU0_CTRL0_ENCN_POS                                        RBA_REG_AMU_UL(1)
#define RBA_REG_AMU0_CTRL0_ENCN_LEN                                        RBA_REG_AMU_UL(1)

/* RBA_REG_AMU0_CTRL0_READY (rh) */
#define RBA_REG_AMU0_CTRL0_READY_POS                                       RBA_REG_AMU_UL(2)
#define RBA_REG_AMU0_CTRL0_READY_LEN                                       RBA_REG_AMU_UL(1)

/* RBA_REG_AMU0_CTRL0_SDOWN (rw) */
#define RBA_REG_AMU0_CTRL0_SDOWN_POS                                       RBA_REG_AMU_UL(3)
#define RBA_REG_AMU0_CTRL0_SDOWN_LEN                                       RBA_REG_AMU_UL(2)

/* RBA_REG_AMU0_CTRL0_SDOWNCN (rw) */
#define RBA_REG_AMU0_CTRL0_SDOWNCN_POS                                     RBA_REG_AMU_UL(5)
#define RBA_REG_AMU0_CTRL0_SDOWNCN_LEN                                     RBA_REG_AMU_UL(1)

/* RBA_REG_AMU0_CTRL0_LI (rh) */
#define RBA_REG_AMU0_CTRL0_LI_POS                                          RBA_REG_AMU_UL(6)
#define RBA_REG_AMU0_CTRL0_LI_LEN                                          RBA_REG_AMU_UL(1)

/* RBA_REG_AMU0_CTRL0_ERR (rh) */
#define RBA_REG_AMU0_CTRL0_ERR_POS                                         RBA_REG_AMU_UL(7)
#define RBA_REG_AMU0_CTRL0_ERR_LEN                                         RBA_REG_AMU_UL(1)

/* RBA_REG_AMU0_CTRL0_LIM2RDY (rw) */
#define RBA_REG_AMU0_CTRL0_LIM2RDY_POS                                     RBA_REG_AMU_UL(8)
#define RBA_REG_AMU0_CTRL0_LIM2RDY_LEN                                     RBA_REG_AMU_UL(1)

/* RBA_REG_AMU0_CTRL0_RDY2LIM (rw) */
#define RBA_REG_AMU0_CTRL0_RDY2LIM_POS                                     RBA_REG_AMU_UL(9)
#define RBA_REG_AMU0_CTRL0_RDY2LIM_LEN                                     RBA_REG_AMU_UL(1)

/* RBA_REG_AMU0_CTRL0_SL (rw) */
#define RBA_REG_AMU0_CTRL0_SL_POS                                          RBA_REG_AMU_UL(10)
#define RBA_REG_AMU0_CTRL0_SL_LEN                                          RBA_REG_AMU_UL(1)

/* RBA_REG_AMU0_CTRL0_REGACCEN (rw) */
#define RBA_REG_AMU0_CTRL0_REGACCEN_POS                                    RBA_REG_AMU_UL(11)
#define RBA_REG_AMU0_CTRL0_REGACCEN_LEN                                    RBA_REG_AMU_UL(1)

/* RBA_REG_AMU0_CTRL0_MAX (rw) */
#define RBA_REG_AMU0_CTRL0_MAX_POS                                         RBA_REG_AMU_UL(12)
#define RBA_REG_AMU0_CTRL0_MAX_LEN                                         RBA_REG_AMU_UL(3)

/* RBA_REG_AMU0_CTRL0_MAXCN (rw) */
#define RBA_REG_AMU0_CTRL0_MAXCN_POS                                       RBA_REG_AMU_UL(15)
#define RBA_REG_AMU0_CTRL0_MAXCN_LEN                                       RBA_REG_AMU_UL(1)

/* RBA_REG_AMU0_CTRL0_ID (rw) */
#define RBA_REG_AMU0_CTRL0_ID_POS                                          RBA_REG_AMU_UL(16)
#define RBA_REG_AMU0_CTRL0_ID_LEN                                          RBA_REG_AMU_UL(7)

/* RBA_REG_AMU0_CTRL0_IDCN (rw) */
#define RBA_REG_AMU0_CTRL0_IDCN_POS                                        RBA_REG_AMU_UL(23)
#define RBA_REG_AMU0_CTRL0_IDCN_LEN                                        RBA_REG_AMU_UL(1)

/* RBA_REG_AMU0_RETURN_RETURN (rh) */
#define RBA_REG_AMU0_RETURN_RETURN_POS                                     RBA_REG_AMU_UL(0)
#define RBA_REG_AMU0_RETURN_RETURN_LEN                                     RBA_REG_AMU_UL(32)

/* RBA_REG_AMU0_CTRL0MIR_EN (rh) */
#define RBA_REG_AMU0_CTRL0MIR_EN_POS                                       RBA_REG_AMU_UL(0)
#define RBA_REG_AMU0_CTRL0MIR_EN_LEN                                       RBA_REG_AMU_UL(1)

/* RBA_REG_AMU0_CTRL0MIR_RES (r) */
#define RBA_REG_AMU0_CTRL0MIR_RES_POS                                      RBA_REG_AMU_UL(1)
#define RBA_REG_AMU0_CTRL0MIR_RES_LEN                                      RBA_REG_AMU_UL(1)

/* RBA_REG_AMU0_CTRL0MIR_READY (rh) */
#define RBA_REG_AMU0_CTRL0MIR_READY_POS                                    RBA_REG_AMU_UL(2)
#define RBA_REG_AMU0_CTRL0MIR_READY_LEN                                    RBA_REG_AMU_UL(1)

/* RBA_REG_AMU0_CTRL0MIR_SDOWN (rh) */
#define RBA_REG_AMU0_CTRL0MIR_SDOWN_POS                                    RBA_REG_AMU_UL(3)
#define RBA_REG_AMU0_CTRL0MIR_SDOWN_LEN                                    RBA_REG_AMU_UL(2)

/* RBA_REG_AMU0_CTRL0MIR_LI (rh) */
#define RBA_REG_AMU0_CTRL0MIR_LI_POS                                       RBA_REG_AMU_UL(6)
#define RBA_REG_AMU0_CTRL0MIR_LI_LEN                                       RBA_REG_AMU_UL(1)

/* RBA_REG_AMU0_CTRL0MIR_ERR (rh) */
#define RBA_REG_AMU0_CTRL0MIR_ERR_POS                                      RBA_REG_AMU_UL(7)
#define RBA_REG_AMU0_CTRL0MIR_ERR_LEN                                      RBA_REG_AMU_UL(1)

/* RBA_REG_AMU0_CTRL0MIR_LIM2RDY (rh) */
#define RBA_REG_AMU0_CTRL0MIR_LIM2RDY_POS                                  RBA_REG_AMU_UL(8)
#define RBA_REG_AMU0_CTRL0MIR_LIM2RDY_LEN                                  RBA_REG_AMU_UL(1)

/* RBA_REG_AMU0_CTRL0MIR_RDY2LIM (rh) */
#define RBA_REG_AMU0_CTRL0MIR_RDY2LIM_POS                                  RBA_REG_AMU_UL(9)
#define RBA_REG_AMU0_CTRL0MIR_RDY2LIM_LEN                                  RBA_REG_AMU_UL(1)

/* RBA_REG_AMU0_CTRL0MIR_MAX (rh) */
#define RBA_REG_AMU0_CTRL0MIR_MAX_POS                                      RBA_REG_AMU_UL(12)
#define RBA_REG_AMU0_CTRL0MIR_MAX_LEN                                      RBA_REG_AMU_UL(3)

/* RBA_REG_AMU0_CTRL0MIR_ID (rh) */
#define RBA_REG_AMU0_CTRL0MIR_ID_POS                                       RBA_REG_AMU_UL(16)
#define RBA_REG_AMU0_CTRL0MIR_ID_LEN                                       RBA_REG_AMU_UL(7)

/* RBA_REG_AMU0_VDOUBLELOW32_VDOUBLE (rh) */
#define RBA_REG_AMU0_VDOUBLELOW32_VDOUBLE_POS                              RBA_REG_AMU_UL(0)
#define RBA_REG_AMU0_VDOUBLELOW32_VDOUBLE_LEN                              RBA_REG_AMU_UL(32)

/* RBA_REG_AMU0_VDOUBLEHIGH32_VDOUBLE (rh) */
#define RBA_REG_AMU0_VDOUBLEHIGH32_VDOUBLE_POS                             RBA_REG_AMU_UL(0)
#define RBA_REG_AMU0_VDOUBLEHIGH32_VDOUBLE_LEN                             RBA_REG_AMU_UL(32)

/* RBA_REG_AMU0_VFLOAT_VFLOAT (rh) */
#define RBA_REG_AMU0_VFLOAT_VFLOAT_POS                                     RBA_REG_AMU_UL(0)
#define RBA_REG_AMU0_VFLOAT_VFLOAT_LEN                                     RBA_REG_AMU_UL(32)

/* RBA_REG_AMU0_ERRSR_P7MAX (rh) */
#define RBA_REG_AMU0_ERRSR_P7MAX_POS                                       RBA_REG_AMU_UL(0)
#define RBA_REG_AMU0_ERRSR_P7MAX_LEN                                       RBA_REG_AMU_UL(1)

/* RBA_REG_AMU0_ERRSR_IINF (rh) */
#define RBA_REG_AMU0_ERRSR_IINF_POS                                        RBA_REG_AMU_UL(1)
#define RBA_REG_AMU0_ERRSR_IINF_LEN                                        RBA_REG_AMU_UL(1)

/* RBA_REG_AMU0_ERRSR_INAN (rh) */
#define RBA_REG_AMU0_ERRSR_INAN_POS                                        RBA_REG_AMU_UL(2)
#define RBA_REG_AMU0_ERRSR_INAN_LEN                                        RBA_REG_AMU_UL(1)

/* RBA_REG_AMU0_ERRSR_OOV (rh) */
#define RBA_REG_AMU0_ERRSR_OOV_POS                                         RBA_REG_AMU_UL(3)
#define RBA_REG_AMU0_ERRSR_OOV_LEN                                         RBA_REG_AMU_UL(1)

/* RBA_REG_AMU0_ERRSR_ME (rh) */
#define RBA_REG_AMU0_ERRSR_ME_POS                                          RBA_REG_AMU_UL(4)
#define RBA_REG_AMU0_ERRSR_ME_LEN                                          RBA_REG_AMU_UL(1)

/* RBA_REG_AMU0_ERRSR_REGACC (rh) */
#define RBA_REG_AMU0_ERRSR_REGACC_POS                                      RBA_REG_AMU_UL(5)
#define RBA_REG_AMU0_ERRSR_REGACC_LEN                                      RBA_REG_AMU_UL(1)

/* RBA_REG_AMU0_ERRSR_DENORM (rh) */
#define RBA_REG_AMU0_ERRSR_DENORM_POS                                      RBA_REG_AMU_UL(6)
#define RBA_REG_AMU0_ERRSR_DENORM_LEN                                      RBA_REG_AMU_UL(1)

/* RBA_REG_AMU0_ERRSR_RES (r) */
#define RBA_REG_AMU0_ERRSR_RES_POS                                         RBA_REG_AMU_UL(7)
#define RBA_REG_AMU0_ERRSR_RES_LEN                                         RBA_REG_AMU_UL(1)

/* RBA_REG_AMU0_ERRSR_ALGOPOS (rh) */
#define RBA_REG_AMU0_ERRSR_ALGOPOS_POS                                     RBA_REG_AMU_UL(8)
#define RBA_REG_AMU0_ERRSR_ALGOPOS_LEN                                     RBA_REG_AMU_UL(4)

/* RBA_REG_AMU0_ERRSR_MEC (rh) */
#define RBA_REG_AMU0_ERRSR_MEC_POS                                         RBA_REG_AMU_UL(12)
#define RBA_REG_AMU0_ERRSR_MEC_LEN                                         RBA_REG_AMU_UL(1)

/* RBA_REG_AMU0_ERRSR_MEU (rh) */
#define RBA_REG_AMU0_ERRSR_MEU_POS                                         RBA_REG_AMU_UL(13)
#define RBA_REG_AMU0_ERRSR_MEU_LEN                                         RBA_REG_AMU_UL(1)

/* RBA_REG_AMU0_ERRSR_CME (rh) */
#define RBA_REG_AMU0_ERRSR_CME_POS                                         RBA_REG_AMU_UL(14)
#define RBA_REG_AMU0_ERRSR_CME_LEN                                         RBA_REG_AMU_UL(1)

/* RBA_REG_AMU0_ERRSR_SRI_ECC (rh) */
#define RBA_REG_AMU0_ERRSR_SRI_ECC_POS                                     RBA_REG_AMU_UL(15)
#define RBA_REG_AMU0_ERRSR_SRI_ECC_LEN                                     RBA_REG_AMU_UL(1)

/* RBA_REG_AMU0_P8SINTMIR_NSTART (rh) */
#define RBA_REG_AMU0_P8SINTMIR_NSTART_POS                                  RBA_REG_AMU_UL(0)
#define RBA_REG_AMU0_P8SINTMIR_NSTART_LEN                                  RBA_REG_AMU_UL(16)

/* RBA_REG_AMU0_P8SINTMIR_RES (r) */
#define RBA_REG_AMU0_P8SINTMIR_RES_POS                                     RBA_REG_AMU_UL(16)
#define RBA_REG_AMU0_P8SINTMIR_RES_LEN                                     RBA_REG_AMU_UL(16)

/* RBA_REG_AMU0_UCURRPFLOAT_UPFLOAT (rh) */
#define RBA_REG_AMU0_UCURRPFLOAT_UPFLOAT_POS                               RBA_REG_AMU_UL(0)
#define RBA_REG_AMU0_UCURRPFLOAT_UPFLOAT_LEN                               RBA_REG_AMU_UL(32)

/* RBA_REG_AMU0_P1CURRPFLOAT_P1PFLOAT (rh) */
#define RBA_REG_AMU0_P1CURRPFLOAT_P1PFLOAT_POS                             RBA_REG_AMU_UL(0)
#define RBA_REG_AMU0_P1CURRPFLOAT_P1PFLOAT_LEN                             RBA_REG_AMU_UL(32)

/* RBA_REG_AMU0_P2CURRPFLOAT_P2PFLOAT (rh) */
#define RBA_REG_AMU0_P2CURRPFLOAT_P2PFLOAT_POS                             RBA_REG_AMU_UL(0)
#define RBA_REG_AMU0_P2CURRPFLOAT_P2PFLOAT_LEN                             RBA_REG_AMU_UL(32)

/* RBA_REG_AMU0_P3CURRPFLOAT_P3PFLOAT (rh) */
#define RBA_REG_AMU0_P3CURRPFLOAT_P3PFLOAT_POS                             RBA_REG_AMU_UL(0)
#define RBA_REG_AMU0_P3CURRPFLOAT_P3PFLOAT_LEN                             RBA_REG_AMU_UL(32)

/* RBA_REG_AMU0_VCURRPFLOAT_VPFLOAT (rh) */
#define RBA_REG_AMU0_VCURRPFLOAT_VPFLOAT_POS                               RBA_REG_AMU_UL(0)
#define RBA_REG_AMU0_VCURRPFLOAT_VPFLOAT_LEN                               RBA_REG_AMU_UL(32)

/* RBA_REG_AMU0_OLCOMP_CP8H2N (rw) */
#define RBA_REG_AMU0_OLCOMP_CP8H2N_POS                                     RBA_REG_AMU_UL(0)
#define RBA_REG_AMU0_OLCOMP_CP8H2N_LEN                                     RBA_REG_AMU_UL(16)

/* RBA_REG_AMU0_OLCOMP_CPHN2H (rh) */
#define RBA_REG_AMU0_OLCOMP_CPHN2H_POS                                     RBA_REG_AMU_UL(16)
#define RBA_REG_AMU0_OLCOMP_CPHN2H_LEN                                     RBA_REG_AMU_UL(16)

/* RBA_REG_AMU1_MODID_MODREV (r) */
#define RBA_REG_AMU1_MODID_MODREV_POS                                      RBA_REG_AMU_UL(0)
#define RBA_REG_AMU1_MODID_MODREV_LEN                                      RBA_REG_AMU_UL(8)

/* RBA_REG_AMU1_MODID_MODTYPE (r) */
#define RBA_REG_AMU1_MODID_MODTYPE_POS                                     RBA_REG_AMU_UL(8)
#define RBA_REG_AMU1_MODID_MODTYPE_LEN                                     RBA_REG_AMU_UL(8)

/* RBA_REG_AMU1_MODID_MODNUMBER (r) */
#define RBA_REG_AMU1_MODID_MODNUMBER_POS                                   RBA_REG_AMU_UL(16)
#define RBA_REG_AMU1_MODID_MODNUMBER_LEN                                   RBA_REG_AMU_UL(16)

/* RBA_REG_AMU1_CTRL1_EXPFIX (rw) */
#define RBA_REG_AMU1_CTRL1_EXPFIX_POS                                      RBA_REG_AMU_UL(0)
#define RBA_REG_AMU1_CTRL1_EXPFIX_LEN                                      RBA_REG_AMU_UL(7)

/* RBA_REG_AMU1_CTRL1_VFRMT (rw) */
#define RBA_REG_AMU1_CTRL1_VFRMT_POS                                       RBA_REG_AMU_UL(16)
#define RBA_REG_AMU1_CTRL1_VFRMT_LEN                                       RBA_REG_AMU_UL(2)

/* RBA_REG_AMU1_CTRL1_CFGSET (r) */
#define RBA_REG_AMU1_CTRL1_CFGSET_POS                                      RBA_REG_AMU_UL(18)
#define RBA_REG_AMU1_CTRL1_CFGSET_LEN                                      RBA_REG_AMU_UL(1)

/* RBA_REG_AMU1_EER_P7MAX (rw) */
#define RBA_REG_AMU1_EER_P7MAX_POS                                         RBA_REG_AMU_UL(0)
#define RBA_REG_AMU1_EER_P7MAX_LEN                                         RBA_REG_AMU_UL(1)

/* RBA_REG_AMU1_EER_IINF (rw) */
#define RBA_REG_AMU1_EER_IINF_POS                                          RBA_REG_AMU_UL(1)
#define RBA_REG_AMU1_EER_IINF_LEN                                          RBA_REG_AMU_UL(1)

/* RBA_REG_AMU1_EER_INAN (rw) */
#define RBA_REG_AMU1_EER_INAN_POS                                          RBA_REG_AMU_UL(2)
#define RBA_REG_AMU1_EER_INAN_LEN                                          RBA_REG_AMU_UL(1)

/* RBA_REG_AMU1_EER_OOV (rw) */
#define RBA_REG_AMU1_EER_OOV_POS                                           RBA_REG_AMU_UL(3)
#define RBA_REG_AMU1_EER_OOV_LEN                                           RBA_REG_AMU_UL(1)

/* RBA_REG_AMU1_EER_ME (rw) */
#define RBA_REG_AMU1_EER_ME_POS                                            RBA_REG_AMU_UL(4)
#define RBA_REG_AMU1_EER_ME_LEN                                            RBA_REG_AMU_UL(1)

/* RBA_REG_AMU1_EER_REGACC (rw) */
#define RBA_REG_AMU1_EER_REGACC_POS                                        RBA_REG_AMU_UL(5)
#define RBA_REG_AMU1_EER_REGACC_LEN                                        RBA_REG_AMU_UL(1)

/* RBA_REG_AMU1_EER_DENORM (rw) */
#define RBA_REG_AMU1_EER_DENORM_POS                                        RBA_REG_AMU_UL(6)
#define RBA_REG_AMU1_EER_DENORM_LEN                                        RBA_REG_AMU_UL(1)

/* RBA_REG_AMU1_EER_RES (r) */
#define RBA_REG_AMU1_EER_RES_POS                                           RBA_REG_AMU_UL(7)
#define RBA_REG_AMU1_EER_RES_LEN                                           RBA_REG_AMU_UL(8)

/* RBA_REG_AMU1_EER_ECC_STOP (r) */
#define RBA_REG_AMU1_EER_ECC_STOP_POS                                      RBA_REG_AMU_UL(15)
#define RBA_REG_AMU1_EER_ECC_STOP_LEN                                      RBA_REG_AMU_UL(1)

/* RBA_REG_AMU1_EER_DENEN (rwh) */
#define RBA_REG_AMU1_EER_DENEN_POS                                         RBA_REG_AMU_UL(22)
#define RBA_REG_AMU1_EER_DENEN_LEN                                         RBA_REG_AMU_UL(1)

/* RBA_REG_AMU1_EER_EECN (w) */
#define RBA_REG_AMU1_EER_EECN_POS                                          RBA_REG_AMU_UL(23)
#define RBA_REG_AMU1_EER_EECN_LEN                                          RBA_REG_AMU_UL(1)

/* RBA_REG_AMU1_EER_CMEEN (rwh) */
#define RBA_REG_AMU1_EER_CMEEN_POS                                         RBA_REG_AMU_UL(30)
#define RBA_REG_AMU1_EER_CMEEN_LEN                                         RBA_REG_AMU_UL(1)

/* RBA_REG_AMU1_EER_CMECN (rwh) */
#define RBA_REG_AMU1_EER_CMECN_POS                                         RBA_REG_AMU_UL(31)
#define RBA_REG_AMU1_EER_CMECN_LEN                                         RBA_REG_AMU_UL(1)

/* RBA_REG_AMU1_P10SINT_NCROSSING (rw) */
#define RBA_REG_AMU1_P10SINT_NCROSSING_POS                                 RBA_REG_AMU_UL(0)
#define RBA_REG_AMU1_P10SINT_NCROSSING_LEN                                 RBA_REG_AMU_UL(16)

/* RBA_REG_AMU1_P10SINT_RES (r) */
#define RBA_REG_AMU1_P10SINT_RES_POS                                       RBA_REG_AMU_UL(16)
#define RBA_REG_AMU1_P10SINT_RES_LEN                                       RBA_REG_AMU_UL(16)

/* RBA_REG_AMU1_P6SINT_NEND (rw) */
#define RBA_REG_AMU1_P6SINT_NEND_POS                                       RBA_REG_AMU_UL(0)
#define RBA_REG_AMU1_P6SINT_NEND_LEN                                       RBA_REG_AMU_UL(16)

/* RBA_REG_AMU1_P6SINT_RES (r) */
#define RBA_REG_AMU1_P6SINT_RES_POS                                        RBA_REG_AMU_UL(16)
#define RBA_REG_AMU1_P6SINT_RES_LEN                                        RBA_REG_AMU_UL(16)

/* RBA_REG_AMU1_P7SINT_M (rw) */
#define RBA_REG_AMU1_P7SINT_M_POS                                          RBA_REG_AMU_UL(0)
#define RBA_REG_AMU1_P7SINT_M_LEN                                          RBA_REG_AMU_UL(16)

/* RBA_REG_AMU1_P7SINT_RES (r) */
#define RBA_REG_AMU1_P7SINT_RES_POS                                        RBA_REG_AMU_UL(16)
#define RBA_REG_AMU1_P7SINT_RES_LEN                                        RBA_REG_AMU_UL(16)

/* RBA_REG_AMU1_P8SINT_NSTART (rw) */
#define RBA_REG_AMU1_P8SINT_NSTART_POS                                     RBA_REG_AMU_UL(0)
#define RBA_REG_AMU1_P8SINT_NSTART_LEN                                     RBA_REG_AMU_UL(16)

/* RBA_REG_AMU1_P8SINT_RES (r) */
#define RBA_REG_AMU1_P8SINT_RES_POS                                        RBA_REG_AMU_UL(16)
#define RBA_REG_AMU1_P8SINT_RES_LEN                                        RBA_REG_AMU_UL(16)

/* RBA_REG_AMU1_P9DOUBLELOW32_P9DOUBLE (rw) */
#define RBA_REG_AMU1_P9DOUBLELOW32_P9DOUBLE_POS                            RBA_REG_AMU_UL(0)
#define RBA_REG_AMU1_P9DOUBLELOW32_P9DOUBLE_LEN                            RBA_REG_AMU_UL(32)

/* RBA_REG_AMU1_P9DOUBLEHIGH32_P9DOUBLE (rw) */
#define RBA_REG_AMU1_P9DOUBLEHIGH32_P9DOUBLE_POS                           RBA_REG_AMU_UL(0)
#define RBA_REG_AMU1_P9DOUBLEHIGH32_P9DOUBLE_LEN                           RBA_REG_AMU_UL(32)

/* RBA_REG_AMU1_VPFLOAT_VPFLOAT (rw) */
#define RBA_REG_AMU1_VPFLOAT_VPFLOAT_POS                                   RBA_REG_AMU_UL(0)
#define RBA_REG_AMU1_VPFLOAT_VPFLOAT_LEN                                   RBA_REG_AMU_UL(32)

/* RBA_REG_AMU1_P1PFLOAT_P1PFLOAT (rwh) */
#define RBA_REG_AMU1_P1PFLOAT_P1PFLOAT_POS                                 RBA_REG_AMU_UL(0)
#define RBA_REG_AMU1_P1PFLOAT_P1PFLOAT_LEN                                 RBA_REG_AMU_UL(32)

/* RBA_REG_AMU1_P2PFLOAT_P2PFLOAT (rwh) */
#define RBA_REG_AMU1_P2PFLOAT_P2PFLOAT_POS                                 RBA_REG_AMU_UL(0)
#define RBA_REG_AMU1_P2PFLOAT_P2PFLOAT_LEN                                 RBA_REG_AMU_UL(32)

/* RBA_REG_AMU1_P3PFLOAT_P3PFLOAT (rwh) */
#define RBA_REG_AMU1_P3PFLOAT_P3PFLOAT_POS                                 RBA_REG_AMU_UL(0)
#define RBA_REG_AMU1_P3PFLOAT_P3PFLOAT_LEN                                 RBA_REG_AMU_UL(32)

/* RBA_REG_AMU1_P4FLOAT_P4FLOAT (rw) */
#define RBA_REG_AMU1_P4FLOAT_P4FLOAT_POS                                   RBA_REG_AMU_UL(0)
#define RBA_REG_AMU1_P4FLOAT_P4FLOAT_LEN                                   RBA_REG_AMU_UL(32)

/* RBA_REG_AMU1_P5FLOAT_P5FLOAT (rw) */
#define RBA_REG_AMU1_P5FLOAT_P5FLOAT_POS                                   RBA_REG_AMU_UL(0)
#define RBA_REG_AMU1_P5FLOAT_P5FLOAT_LEN                                   RBA_REG_AMU_UL(32)

/* RBA_REG_AMU1_UPFLOAT_UPFLOAT (rwh) */
#define RBA_REG_AMU1_UPFLOAT_UPFLOAT_POS                                   RBA_REG_AMU_UL(0)
#define RBA_REG_AMU1_UPFLOAT_UPFLOAT_LEN                                   RBA_REG_AMU_UL(32)

/* RBA_REG_AMU1_CTRL0_EN (rwh) */
#define RBA_REG_AMU1_CTRL0_EN_POS                                          RBA_REG_AMU_UL(0)
#define RBA_REG_AMU1_CTRL0_EN_LEN                                          RBA_REG_AMU_UL(1)

/* RBA_REG_AMU1_CTRL0_ENCN (rw) */
#define RBA_REG_AMU1_CTRL0_ENCN_POS                                        RBA_REG_AMU_UL(1)
#define RBA_REG_AMU1_CTRL0_ENCN_LEN                                        RBA_REG_AMU_UL(1)

/* RBA_REG_AMU1_CTRL0_READY (rh) */
#define RBA_REG_AMU1_CTRL0_READY_POS                                       RBA_REG_AMU_UL(2)
#define RBA_REG_AMU1_CTRL0_READY_LEN                                       RBA_REG_AMU_UL(1)

/* RBA_REG_AMU1_CTRL0_SDOWN (rw) */
#define RBA_REG_AMU1_CTRL0_SDOWN_POS                                       RBA_REG_AMU_UL(3)
#define RBA_REG_AMU1_CTRL0_SDOWN_LEN                                       RBA_REG_AMU_UL(2)

/* RBA_REG_AMU1_CTRL0_SDOWNCN (rw) */
#define RBA_REG_AMU1_CTRL0_SDOWNCN_POS                                     RBA_REG_AMU_UL(5)
#define RBA_REG_AMU1_CTRL0_SDOWNCN_LEN                                     RBA_REG_AMU_UL(1)

/* RBA_REG_AMU1_CTRL0_LI (rh) */
#define RBA_REG_AMU1_CTRL0_LI_POS                                          RBA_REG_AMU_UL(6)
#define RBA_REG_AMU1_CTRL0_LI_LEN                                          RBA_REG_AMU_UL(1)

/* RBA_REG_AMU1_CTRL0_ERR (rh) */
#define RBA_REG_AMU1_CTRL0_ERR_POS                                         RBA_REG_AMU_UL(7)
#define RBA_REG_AMU1_CTRL0_ERR_LEN                                         RBA_REG_AMU_UL(1)

/* RBA_REG_AMU1_CTRL0_LIM2RDY (rw) */
#define RBA_REG_AMU1_CTRL0_LIM2RDY_POS                                     RBA_REG_AMU_UL(8)
#define RBA_REG_AMU1_CTRL0_LIM2RDY_LEN                                     RBA_REG_AMU_UL(1)

/* RBA_REG_AMU1_CTRL0_RDY2LIM (rw) */
#define RBA_REG_AMU1_CTRL0_RDY2LIM_POS                                     RBA_REG_AMU_UL(9)
#define RBA_REG_AMU1_CTRL0_RDY2LIM_LEN                                     RBA_REG_AMU_UL(1)

/* RBA_REG_AMU1_CTRL0_SL (rw) */
#define RBA_REG_AMU1_CTRL0_SL_POS                                          RBA_REG_AMU_UL(10)
#define RBA_REG_AMU1_CTRL0_SL_LEN                                          RBA_REG_AMU_UL(1)

/* RBA_REG_AMU1_CTRL0_REGACCEN (rw) */
#define RBA_REG_AMU1_CTRL0_REGACCEN_POS                                    RBA_REG_AMU_UL(11)
#define RBA_REG_AMU1_CTRL0_REGACCEN_LEN                                    RBA_REG_AMU_UL(1)

/* RBA_REG_AMU1_CTRL0_MAX (rw) */
#define RBA_REG_AMU1_CTRL0_MAX_POS                                         RBA_REG_AMU_UL(12)
#define RBA_REG_AMU1_CTRL0_MAX_LEN                                         RBA_REG_AMU_UL(3)

/* RBA_REG_AMU1_CTRL0_MAXCN (rw) */
#define RBA_REG_AMU1_CTRL0_MAXCN_POS                                       RBA_REG_AMU_UL(15)
#define RBA_REG_AMU1_CTRL0_MAXCN_LEN                                       RBA_REG_AMU_UL(1)

/* RBA_REG_AMU1_CTRL0_ID (rw) */
#define RBA_REG_AMU1_CTRL0_ID_POS                                          RBA_REG_AMU_UL(16)
#define RBA_REG_AMU1_CTRL0_ID_LEN                                          RBA_REG_AMU_UL(7)

/* RBA_REG_AMU1_CTRL0_IDCN (rw) */
#define RBA_REG_AMU1_CTRL0_IDCN_POS                                        RBA_REG_AMU_UL(23)
#define RBA_REG_AMU1_CTRL0_IDCN_LEN                                        RBA_REG_AMU_UL(1)

/* RBA_REG_AMU1_RETURN_RETURN (rh) */
#define RBA_REG_AMU1_RETURN_RETURN_POS                                     RBA_REG_AMU_UL(0)
#define RBA_REG_AMU1_RETURN_RETURN_LEN                                     RBA_REG_AMU_UL(32)

/* RBA_REG_AMU1_CTRL0MIR_EN (rh) */
#define RBA_REG_AMU1_CTRL0MIR_EN_POS                                       RBA_REG_AMU_UL(0)
#define RBA_REG_AMU1_CTRL0MIR_EN_LEN                                       RBA_REG_AMU_UL(1)

/* RBA_REG_AMU1_CTRL0MIR_RES (r) */
#define RBA_REG_AMU1_CTRL0MIR_RES_POS                                      RBA_REG_AMU_UL(1)
#define RBA_REG_AMU1_CTRL0MIR_RES_LEN                                      RBA_REG_AMU_UL(1)

/* RBA_REG_AMU1_CTRL0MIR_READY (rh) */
#define RBA_REG_AMU1_CTRL0MIR_READY_POS                                    RBA_REG_AMU_UL(2)
#define RBA_REG_AMU1_CTRL0MIR_READY_LEN                                    RBA_REG_AMU_UL(1)

/* RBA_REG_AMU1_CTRL0MIR_SDOWN (rh) */
#define RBA_REG_AMU1_CTRL0MIR_SDOWN_POS                                    RBA_REG_AMU_UL(3)
#define RBA_REG_AMU1_CTRL0MIR_SDOWN_LEN                                    RBA_REG_AMU_UL(2)

/* RBA_REG_AMU1_CTRL0MIR_LI (rh) */
#define RBA_REG_AMU1_CTRL0MIR_LI_POS                                       RBA_REG_AMU_UL(6)
#define RBA_REG_AMU1_CTRL0MIR_LI_LEN                                       RBA_REG_AMU_UL(1)

/* RBA_REG_AMU1_CTRL0MIR_ERR (rh) */
#define RBA_REG_AMU1_CTRL0MIR_ERR_POS                                      RBA_REG_AMU_UL(7)
#define RBA_REG_AMU1_CTRL0MIR_ERR_LEN                                      RBA_REG_AMU_UL(1)

/* RBA_REG_AMU1_CTRL0MIR_LIM2RDY (rh) */
#define RBA_REG_AMU1_CTRL0MIR_LIM2RDY_POS                                  RBA_REG_AMU_UL(8)
#define RBA_REG_AMU1_CTRL0MIR_LIM2RDY_LEN                                  RBA_REG_AMU_UL(1)

/* RBA_REG_AMU1_CTRL0MIR_RDY2LIM (rh) */
#define RBA_REG_AMU1_CTRL0MIR_RDY2LIM_POS                                  RBA_REG_AMU_UL(9)
#define RBA_REG_AMU1_CTRL0MIR_RDY2LIM_LEN                                  RBA_REG_AMU_UL(1)

/* RBA_REG_AMU1_CTRL0MIR_MAX (rh) */
#define RBA_REG_AMU1_CTRL0MIR_MAX_POS                                      RBA_REG_AMU_UL(12)
#define RBA_REG_AMU1_CTRL0MIR_MAX_LEN                                      RBA_REG_AMU_UL(3)

/* RBA_REG_AMU1_CTRL0MIR_ID (rh) */
#define RBA_REG_AMU1_CTRL0MIR_ID_POS                                       RBA_REG_AMU_UL(16)
#define RBA_REG_AMU1_CTRL0MIR_ID_LEN                                       RBA_REG_AMU_UL(7)

/* RBA_REG_AMU1_VDOUBLELOW32_VDOUBLE (rh) */
#define RBA_REG_AMU1_VDOUBLELOW32_VDOUBLE_POS                              RBA_REG_AMU_UL(0)
#define RBA_REG_AMU1_VDOUBLELOW32_VDOUBLE_LEN                              RBA_REG_AMU_UL(32)

/* RBA_REG_AMU1_VDOUBLEHIGH32_VDOUBLE (rh) */
#define RBA_REG_AMU1_VDOUBLEHIGH32_VDOUBLE_POS                             RBA_REG_AMU_UL(0)
#define RBA_REG_AMU1_VDOUBLEHIGH32_VDOUBLE_LEN                             RBA_REG_AMU_UL(32)

/* RBA_REG_AMU1_VFLOAT_VFLOAT (rh) */
#define RBA_REG_AMU1_VFLOAT_VFLOAT_POS                                     RBA_REG_AMU_UL(0)
#define RBA_REG_AMU1_VFLOAT_VFLOAT_LEN                                     RBA_REG_AMU_UL(32)

/* RBA_REG_AMU1_ERRSR_P7MAX (rh) */
#define RBA_REG_AMU1_ERRSR_P7MAX_POS                                       RBA_REG_AMU_UL(0)
#define RBA_REG_AMU1_ERRSR_P7MAX_LEN                                       RBA_REG_AMU_UL(1)

/* RBA_REG_AMU1_ERRSR_IINF (rh) */
#define RBA_REG_AMU1_ERRSR_IINF_POS                                        RBA_REG_AMU_UL(1)
#define RBA_REG_AMU1_ERRSR_IINF_LEN                                        RBA_REG_AMU_UL(1)

/* RBA_REG_AMU1_ERRSR_INAN (rh) */
#define RBA_REG_AMU1_ERRSR_INAN_POS                                        RBA_REG_AMU_UL(2)
#define RBA_REG_AMU1_ERRSR_INAN_LEN                                        RBA_REG_AMU_UL(1)

/* RBA_REG_AMU1_ERRSR_OOV (rh) */
#define RBA_REG_AMU1_ERRSR_OOV_POS                                         RBA_REG_AMU_UL(3)
#define RBA_REG_AMU1_ERRSR_OOV_LEN                                         RBA_REG_AMU_UL(1)

/* RBA_REG_AMU1_ERRSR_ME (rh) */
#define RBA_REG_AMU1_ERRSR_ME_POS                                          RBA_REG_AMU_UL(4)
#define RBA_REG_AMU1_ERRSR_ME_LEN                                          RBA_REG_AMU_UL(1)

/* RBA_REG_AMU1_ERRSR_REGACC (rh) */
#define RBA_REG_AMU1_ERRSR_REGACC_POS                                      RBA_REG_AMU_UL(5)
#define RBA_REG_AMU1_ERRSR_REGACC_LEN                                      RBA_REG_AMU_UL(1)

/* RBA_REG_AMU1_ERRSR_DENORM (rh) */
#define RBA_REG_AMU1_ERRSR_DENORM_POS                                      RBA_REG_AMU_UL(6)
#define RBA_REG_AMU1_ERRSR_DENORM_LEN                                      RBA_REG_AMU_UL(1)

/* RBA_REG_AMU1_ERRSR_RES (r) */
#define RBA_REG_AMU1_ERRSR_RES_POS                                         RBA_REG_AMU_UL(7)
#define RBA_REG_AMU1_ERRSR_RES_LEN                                         RBA_REG_AMU_UL(1)

/* RBA_REG_AMU1_ERRSR_ALGOPOS (rh) */
#define RBA_REG_AMU1_ERRSR_ALGOPOS_POS                                     RBA_REG_AMU_UL(8)
#define RBA_REG_AMU1_ERRSR_ALGOPOS_LEN                                     RBA_REG_AMU_UL(4)

/* RBA_REG_AMU1_ERRSR_MEC (rh) */
#define RBA_REG_AMU1_ERRSR_MEC_POS                                         RBA_REG_AMU_UL(12)
#define RBA_REG_AMU1_ERRSR_MEC_LEN                                         RBA_REG_AMU_UL(1)

/* RBA_REG_AMU1_ERRSR_MEU (rh) */
#define RBA_REG_AMU1_ERRSR_MEU_POS                                         RBA_REG_AMU_UL(13)
#define RBA_REG_AMU1_ERRSR_MEU_LEN                                         RBA_REG_AMU_UL(1)

/* RBA_REG_AMU1_ERRSR_CME (rh) */
#define RBA_REG_AMU1_ERRSR_CME_POS                                         RBA_REG_AMU_UL(14)
#define RBA_REG_AMU1_ERRSR_CME_LEN                                         RBA_REG_AMU_UL(1)

/* RBA_REG_AMU1_ERRSR_SRI_ECC (rh) */
#define RBA_REG_AMU1_ERRSR_SRI_ECC_POS                                     RBA_REG_AMU_UL(15)
#define RBA_REG_AMU1_ERRSR_SRI_ECC_LEN                                     RBA_REG_AMU_UL(1)

/* RBA_REG_AMU1_P8SINTMIR_NSTART (rh) */
#define RBA_REG_AMU1_P8SINTMIR_NSTART_POS                                  RBA_REG_AMU_UL(0)
#define RBA_REG_AMU1_P8SINTMIR_NSTART_LEN                                  RBA_REG_AMU_UL(16)

/* RBA_REG_AMU1_P8SINTMIR_RES (r) */
#define RBA_REG_AMU1_P8SINTMIR_RES_POS                                     RBA_REG_AMU_UL(16)
#define RBA_REG_AMU1_P8SINTMIR_RES_LEN                                     RBA_REG_AMU_UL(16)

/* RBA_REG_AMU1_UCURRPFLOAT_UPFLOAT (rh) */
#define RBA_REG_AMU1_UCURRPFLOAT_UPFLOAT_POS                               RBA_REG_AMU_UL(0)
#define RBA_REG_AMU1_UCURRPFLOAT_UPFLOAT_LEN                               RBA_REG_AMU_UL(32)

/* RBA_REG_AMU1_P1CURRPFLOAT_P1PFLOAT (rh) */
#define RBA_REG_AMU1_P1CURRPFLOAT_P1PFLOAT_POS                             RBA_REG_AMU_UL(0)
#define RBA_REG_AMU1_P1CURRPFLOAT_P1PFLOAT_LEN                             RBA_REG_AMU_UL(32)

/* RBA_REG_AMU1_P2CURRPFLOAT_P2PFLOAT (rh) */
#define RBA_REG_AMU1_P2CURRPFLOAT_P2PFLOAT_POS                             RBA_REG_AMU_UL(0)
#define RBA_REG_AMU1_P2CURRPFLOAT_P2PFLOAT_LEN                             RBA_REG_AMU_UL(32)

/* RBA_REG_AMU1_P3CURRPFLOAT_P3PFLOAT (rh) */
#define RBA_REG_AMU1_P3CURRPFLOAT_P3PFLOAT_POS                             RBA_REG_AMU_UL(0)
#define RBA_REG_AMU1_P3CURRPFLOAT_P3PFLOAT_LEN                             RBA_REG_AMU_UL(32)

/* RBA_REG_AMU1_VCURRPFLOAT_VPFLOAT (rh) */
#define RBA_REG_AMU1_VCURRPFLOAT_VPFLOAT_POS                               RBA_REG_AMU_UL(0)
#define RBA_REG_AMU1_VCURRPFLOAT_VPFLOAT_LEN                               RBA_REG_AMU_UL(32)

/* RBA_REG_AMU1_OLCOMP_CP8H2N (rw) */
#define RBA_REG_AMU1_OLCOMP_CP8H2N_POS                                     RBA_REG_AMU_UL(0)
#define RBA_REG_AMU1_OLCOMP_CP8H2N_LEN                                     RBA_REG_AMU_UL(16)

/* RBA_REG_AMU1_OLCOMP_CPHN2H (rh) */
#define RBA_REG_AMU1_OLCOMP_CPHN2H_POS                                     RBA_REG_AMU_UL(16)
#define RBA_REG_AMU1_OLCOMP_CPHN2H_LEN                                     RBA_REG_AMU_UL(16)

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
