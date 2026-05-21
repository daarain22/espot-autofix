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

#ifndef RBA_BMU_IFX_DEV3_H
#define RBA_BMU_IFX_DEV3_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_BMU_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module BMU on TC27xA
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 CLC;                                             //[0xF0030800] : Clock Control Register
    volatile uint32 RESERVED0[1];                                    //[0xF0030804...0xF0030807] : reserved space
    volatile uint32 ID;                                              //[0xF0030808] : Module Identification Register
    volatile uint32 RESERVED1[5];                                    //[0xF003080C...0xF003081F] : reserved space
    volatile uint32 CTL;                                             //[0xF0030820] : Transaction Filtering Control
    volatile uint32 PTR;                                             //[0xF0030824] : Pointer Information for Bus Transaction Fifo
    volatile uint32 FULLNESS;                                        //[0xF0030828] : Fullness Information for Bus Transaction Fifo
    volatile uint32 RESERVED2[1];                                    //[0xF003082C...0xF003082F] : reserved space
    volatile uint32 PSET0;                                           // [0xF0030830] : Peripheral Set 0 Configuration
    volatile uint32 PSET1;                                           // [0xF0030834] : Peripheral Set 1 Configuration
    volatile uint32 PSET2;                                           // [0xF0030838] : Peripheral Set 2 Configuration
    volatile uint32 TID;                                             //[0xF003083C] : FPI Transaction ID Set 0 Configuration
    volatile uint32 FMCTL;                                           //[0xF0030840] : Fifo Monitor control register
    volatile uint32 FMSTS;                                           //[0xF0030844] : Fifo Monitor Status Register
    volatile uint32 FMTH;                                            //[0xF0030848] : Fifo Monitor: Fullness Threshold Register
    volatile uint32 RESERVED3[43];                                   //[0xF003084C...0xF00308F7] : reserved space
    volatile uint32 ACCEN1;                                          //[0xF00308F8] : Access Enable Register 1
    volatile uint32 ACCEN0;                                          //[0xF00308FC] : Access Enable Register 0
} rba_Reg_BMU_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_BMU_tst BMU              RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_BMU_CLC_DISR (rw) */
#define RBA_REG_BMU_CLC_DISR_POS                                           RBA_REG_BMU_UL(0)
#define RBA_REG_BMU_CLC_DISR_LEN                                           RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_CLC_DISS (rh) */
#define RBA_REG_BMU_CLC_DISS_POS                                           RBA_REG_BMU_UL(1)
#define RBA_REG_BMU_CLC_DISS_LEN                                           RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_CLC_EDIS (rw) */
#define RBA_REG_BMU_CLC_EDIS_POS                                           RBA_REG_BMU_UL(3)
#define RBA_REG_BMU_CLC_EDIS_LEN                                           RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_CLC_RMC (r) */
#define RBA_REG_BMU_CLC_RMC_POS                                            RBA_REG_BMU_UL(8)
#define RBA_REG_BMU_CLC_RMC_LEN                                            RBA_REG_BMU_UL(8)

/* RBA_REG_BMU_ID_MODREV (r) */
#define RBA_REG_BMU_ID_MODREV_POS                                          RBA_REG_BMU_UL(0)
#define RBA_REG_BMU_ID_MODREV_LEN                                          RBA_REG_BMU_UL(8)

/* RBA_REG_BMU_ID_MODTYPE (r) */
#define RBA_REG_BMU_ID_MODTYPE_POS                                         RBA_REG_BMU_UL(8)
#define RBA_REG_BMU_ID_MODTYPE_LEN                                         RBA_REG_BMU_UL(8)

/* RBA_REG_BMU_ID_MODNUMBER (r) */
#define RBA_REG_BMU_ID_MODNUMBER_POS                                       RBA_REG_BMU_UL(16)
#define RBA_REG_BMU_ID_MODNUMBER_LEN                                       RBA_REG_BMU_UL(16)

/* RBA_REG_BMU_CTL_MODE (rw) */
#define RBA_REG_BMU_CTL_MODE_POS                                           RBA_REG_BMU_UL(0)
#define RBA_REG_BMU_CTL_MODE_LEN                                           RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_CTL_TMF (r) */
#define RBA_REG_BMU_CTL_TMF_POS                                            RBA_REG_BMU_UL(1)
#define RBA_REG_BMU_CTL_TMF_LEN                                            RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PTR_RPTR (rh) */
#define RBA_REG_BMU_PTR_RPTR_POS                                           RBA_REG_BMU_UL(0)
#define RBA_REG_BMU_PTR_RPTR_LEN                                           RBA_REG_BMU_UL(8)

/* RBA_REG_BMU_PTR_WPTR (rh) */
#define RBA_REG_BMU_PTR_WPTR_POS                                           RBA_REG_BMU_UL(16)
#define RBA_REG_BMU_PTR_WPTR_LEN                                           RBA_REG_BMU_UL(8)

/* RBA_REG_BMU_FULLNESS_UCELLS (rh) */
#define RBA_REG_BMU_FULLNESS_UCELLS_POS                                    RBA_REG_BMU_UL(0)
#define RBA_REG_BMU_FULLNESS_UCELLS_LEN                                    RBA_REG_BMU_UL(9)

/* RBA_REG_BMU_FULLNESS_FCELLS (rh) */
#define RBA_REG_BMU_FULLNESS_FCELLS_POS                                    RBA_REG_BMU_UL(16)
#define RBA_REG_BMU_FULLNESS_FCELLS_LEN                                    RBA_REG_BMU_UL(9)

/* RBA_REG_BMU_PSET0_FPI_SEL0 (rw) */
#define RBA_REG_BMU_PSET0_FPI_SEL0_POS                                     RBA_REG_BMU_UL(0)
#define RBA_REG_BMU_PSET0_FPI_SEL0_LEN                                     RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET0_FPI_SEL1 (rw) */
#define RBA_REG_BMU_PSET0_FPI_SEL1_POS                                     RBA_REG_BMU_UL(1)
#define RBA_REG_BMU_PSET0_FPI_SEL1_LEN                                     RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET0_FPI_SEL2 (rw) */
#define RBA_REG_BMU_PSET0_FPI_SEL2_POS                                     RBA_REG_BMU_UL(2)
#define RBA_REG_BMU_PSET0_FPI_SEL2_LEN                                     RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET0_FPI_SEL3 (rw) */
#define RBA_REG_BMU_PSET0_FPI_SEL3_POS                                     RBA_REG_BMU_UL(3)
#define RBA_REG_BMU_PSET0_FPI_SEL3_LEN                                     RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET0_FPI_SEL4 (rw) */
#define RBA_REG_BMU_PSET0_FPI_SEL4_POS                                     RBA_REG_BMU_UL(4)
#define RBA_REG_BMU_PSET0_FPI_SEL4_LEN                                     RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET0_FPI_SEL5 (rw) */
#define RBA_REG_BMU_PSET0_FPI_SEL5_POS                                     RBA_REG_BMU_UL(5)
#define RBA_REG_BMU_PSET0_FPI_SEL5_LEN                                     RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET0_FPI_SEL6 (rw) */
#define RBA_REG_BMU_PSET0_FPI_SEL6_POS                                     RBA_REG_BMU_UL(6)
#define RBA_REG_BMU_PSET0_FPI_SEL6_LEN                                     RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET0_FPI_SEL7 (rw) */
#define RBA_REG_BMU_PSET0_FPI_SEL7_POS                                     RBA_REG_BMU_UL(7)
#define RBA_REG_BMU_PSET0_FPI_SEL7_LEN                                     RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET0_FPI_SEL8 (rw) */
#define RBA_REG_BMU_PSET0_FPI_SEL8_POS                                     RBA_REG_BMU_UL(8)
#define RBA_REG_BMU_PSET0_FPI_SEL8_LEN                                     RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET0_FPI_SEL9 (rw) */
#define RBA_REG_BMU_PSET0_FPI_SEL9_POS                                     RBA_REG_BMU_UL(9)
#define RBA_REG_BMU_PSET0_FPI_SEL9_LEN                                     RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET0_FPI_SEL10 (rw) */
#define RBA_REG_BMU_PSET0_FPI_SEL10_POS                                    RBA_REG_BMU_UL(10)
#define RBA_REG_BMU_PSET0_FPI_SEL10_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET0_FPI_SEL11 (rw) */
#define RBA_REG_BMU_PSET0_FPI_SEL11_POS                                    RBA_REG_BMU_UL(11)
#define RBA_REG_BMU_PSET0_FPI_SEL11_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET0_FPI_SEL12 (rw) */
#define RBA_REG_BMU_PSET0_FPI_SEL12_POS                                    RBA_REG_BMU_UL(12)
#define RBA_REG_BMU_PSET0_FPI_SEL12_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET0_FPI_SEL13 (rw) */
#define RBA_REG_BMU_PSET0_FPI_SEL13_POS                                    RBA_REG_BMU_UL(13)
#define RBA_REG_BMU_PSET0_FPI_SEL13_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET0_FPI_SEL14 (rw) */
#define RBA_REG_BMU_PSET0_FPI_SEL14_POS                                    RBA_REG_BMU_UL(14)
#define RBA_REG_BMU_PSET0_FPI_SEL14_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET0_FPI_SEL15 (rw) */
#define RBA_REG_BMU_PSET0_FPI_SEL15_POS                                    RBA_REG_BMU_UL(15)
#define RBA_REG_BMU_PSET0_FPI_SEL15_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET0_FPI_SEL16 (rw) */
#define RBA_REG_BMU_PSET0_FPI_SEL16_POS                                    RBA_REG_BMU_UL(16)
#define RBA_REG_BMU_PSET0_FPI_SEL16_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET0_FPI_SEL17 (rw) */
#define RBA_REG_BMU_PSET0_FPI_SEL17_POS                                    RBA_REG_BMU_UL(17)
#define RBA_REG_BMU_PSET0_FPI_SEL17_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET0_FPI_SEL18 (rw) */
#define RBA_REG_BMU_PSET0_FPI_SEL18_POS                                    RBA_REG_BMU_UL(18)
#define RBA_REG_BMU_PSET0_FPI_SEL18_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET0_FPI_SEL19 (rw) */
#define RBA_REG_BMU_PSET0_FPI_SEL19_POS                                    RBA_REG_BMU_UL(19)
#define RBA_REG_BMU_PSET0_FPI_SEL19_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET0_FPI_SEL20 (rw) */
#define RBA_REG_BMU_PSET0_FPI_SEL20_POS                                    RBA_REG_BMU_UL(20)
#define RBA_REG_BMU_PSET0_FPI_SEL20_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET0_FPI_SEL21 (rw) */
#define RBA_REG_BMU_PSET0_FPI_SEL21_POS                                    RBA_REG_BMU_UL(21)
#define RBA_REG_BMU_PSET0_FPI_SEL21_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET0_FPI_SEL22 (rw) */
#define RBA_REG_BMU_PSET0_FPI_SEL22_POS                                    RBA_REG_BMU_UL(22)
#define RBA_REG_BMU_PSET0_FPI_SEL22_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET0_FPI_SEL23 (rw) */
#define RBA_REG_BMU_PSET0_FPI_SEL23_POS                                    RBA_REG_BMU_UL(23)
#define RBA_REG_BMU_PSET0_FPI_SEL23_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET0_FPI_SEL24 (rw) */
#define RBA_REG_BMU_PSET0_FPI_SEL24_POS                                    RBA_REG_BMU_UL(24)
#define RBA_REG_BMU_PSET0_FPI_SEL24_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET0_FPI_SEL25 (rw) */
#define RBA_REG_BMU_PSET0_FPI_SEL25_POS                                    RBA_REG_BMU_UL(25)
#define RBA_REG_BMU_PSET0_FPI_SEL25_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET0_FPI_SEL26 (rw) */
#define RBA_REG_BMU_PSET0_FPI_SEL26_POS                                    RBA_REG_BMU_UL(26)
#define RBA_REG_BMU_PSET0_FPI_SEL26_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET0_FPI_SEL27 (rw) */
#define RBA_REG_BMU_PSET0_FPI_SEL27_POS                                    RBA_REG_BMU_UL(27)
#define RBA_REG_BMU_PSET0_FPI_SEL27_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET0_FPI_SEL28 (rw) */
#define RBA_REG_BMU_PSET0_FPI_SEL28_POS                                    RBA_REG_BMU_UL(28)
#define RBA_REG_BMU_PSET0_FPI_SEL28_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET0_FPI_SEL29 (rw) */
#define RBA_REG_BMU_PSET0_FPI_SEL29_POS                                    RBA_REG_BMU_UL(29)
#define RBA_REG_BMU_PSET0_FPI_SEL29_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET0_FPI_SEL30 (rw) */
#define RBA_REG_BMU_PSET0_FPI_SEL30_POS                                    RBA_REG_BMU_UL(30)
#define RBA_REG_BMU_PSET0_FPI_SEL30_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET0_FPI_SEL31 (rw) */
#define RBA_REG_BMU_PSET0_FPI_SEL31_POS                                    RBA_REG_BMU_UL(31)
#define RBA_REG_BMU_PSET0_FPI_SEL31_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET1_FPI_SEL32 (rw) */
#define RBA_REG_BMU_PSET1_FPI_SEL32_POS                                    RBA_REG_BMU_UL(0)
#define RBA_REG_BMU_PSET1_FPI_SEL32_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET1_FPI_SEL33 (rw) */
#define RBA_REG_BMU_PSET1_FPI_SEL33_POS                                    RBA_REG_BMU_UL(1)
#define RBA_REG_BMU_PSET1_FPI_SEL33_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET1_FPI_SEL34 (rw) */
#define RBA_REG_BMU_PSET1_FPI_SEL34_POS                                    RBA_REG_BMU_UL(2)
#define RBA_REG_BMU_PSET1_FPI_SEL34_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET1_FPI_SEL35 (rw) */
#define RBA_REG_BMU_PSET1_FPI_SEL35_POS                                    RBA_REG_BMU_UL(3)
#define RBA_REG_BMU_PSET1_FPI_SEL35_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET1_FPI_SEL36 (rw) */
#define RBA_REG_BMU_PSET1_FPI_SEL36_POS                                    RBA_REG_BMU_UL(4)
#define RBA_REG_BMU_PSET1_FPI_SEL36_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET1_FPI_SEL37 (rw) */
#define RBA_REG_BMU_PSET1_FPI_SEL37_POS                                    RBA_REG_BMU_UL(5)
#define RBA_REG_BMU_PSET1_FPI_SEL37_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET1_FPI_SEL38 (rw) */
#define RBA_REG_BMU_PSET1_FPI_SEL38_POS                                    RBA_REG_BMU_UL(6)
#define RBA_REG_BMU_PSET1_FPI_SEL38_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET1_FPI_SEL39 (rw) */
#define RBA_REG_BMU_PSET1_FPI_SEL39_POS                                    RBA_REG_BMU_UL(7)
#define RBA_REG_BMU_PSET1_FPI_SEL39_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET1_FPI_SEL40 (rw) */
#define RBA_REG_BMU_PSET1_FPI_SEL40_POS                                    RBA_REG_BMU_UL(8)
#define RBA_REG_BMU_PSET1_FPI_SEL40_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET1_FPI_SEL41 (rw) */
#define RBA_REG_BMU_PSET1_FPI_SEL41_POS                                    RBA_REG_BMU_UL(9)
#define RBA_REG_BMU_PSET1_FPI_SEL41_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET1_FPI_SEL42 (rw) */
#define RBA_REG_BMU_PSET1_FPI_SEL42_POS                                    RBA_REG_BMU_UL(10)
#define RBA_REG_BMU_PSET1_FPI_SEL42_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET1_FPI_SEL43 (rw) */
#define RBA_REG_BMU_PSET1_FPI_SEL43_POS                                    RBA_REG_BMU_UL(11)
#define RBA_REG_BMU_PSET1_FPI_SEL43_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET1_FPI_SEL44 (rw) */
#define RBA_REG_BMU_PSET1_FPI_SEL44_POS                                    RBA_REG_BMU_UL(12)
#define RBA_REG_BMU_PSET1_FPI_SEL44_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET1_FPI_SEL45 (rw) */
#define RBA_REG_BMU_PSET1_FPI_SEL45_POS                                    RBA_REG_BMU_UL(13)
#define RBA_REG_BMU_PSET1_FPI_SEL45_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET1_FPI_SEL46 (rw) */
#define RBA_REG_BMU_PSET1_FPI_SEL46_POS                                    RBA_REG_BMU_UL(14)
#define RBA_REG_BMU_PSET1_FPI_SEL46_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET1_FPI_SEL47 (rw) */
#define RBA_REG_BMU_PSET1_FPI_SEL47_POS                                    RBA_REG_BMU_UL(15)
#define RBA_REG_BMU_PSET1_FPI_SEL47_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET1_FPI_SEL48 (rw) */
#define RBA_REG_BMU_PSET1_FPI_SEL48_POS                                    RBA_REG_BMU_UL(16)
#define RBA_REG_BMU_PSET1_FPI_SEL48_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET1_FPI_SEL49 (rw) */
#define RBA_REG_BMU_PSET1_FPI_SEL49_POS                                    RBA_REG_BMU_UL(17)
#define RBA_REG_BMU_PSET1_FPI_SEL49_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET1_FPI_SEL50 (rw) */
#define RBA_REG_BMU_PSET1_FPI_SEL50_POS                                    RBA_REG_BMU_UL(18)
#define RBA_REG_BMU_PSET1_FPI_SEL50_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET1_FPI_SEL51 (rw) */
#define RBA_REG_BMU_PSET1_FPI_SEL51_POS                                    RBA_REG_BMU_UL(19)
#define RBA_REG_BMU_PSET1_FPI_SEL51_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET1_FPI_SEL52 (rw) */
#define RBA_REG_BMU_PSET1_FPI_SEL52_POS                                    RBA_REG_BMU_UL(20)
#define RBA_REG_BMU_PSET1_FPI_SEL52_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET1_FPI_SEL53 (rw) */
#define RBA_REG_BMU_PSET1_FPI_SEL53_POS                                    RBA_REG_BMU_UL(21)
#define RBA_REG_BMU_PSET1_FPI_SEL53_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET1_FPI_SEL54 (rw) */
#define RBA_REG_BMU_PSET1_FPI_SEL54_POS                                    RBA_REG_BMU_UL(22)
#define RBA_REG_BMU_PSET1_FPI_SEL54_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET1_FPI_SEL55 (rw) */
#define RBA_REG_BMU_PSET1_FPI_SEL55_POS                                    RBA_REG_BMU_UL(23)
#define RBA_REG_BMU_PSET1_FPI_SEL55_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET1_FPI_SEL56 (rw) */
#define RBA_REG_BMU_PSET1_FPI_SEL56_POS                                    RBA_REG_BMU_UL(24)
#define RBA_REG_BMU_PSET1_FPI_SEL56_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET1_FPI_SEL57 (rw) */
#define RBA_REG_BMU_PSET1_FPI_SEL57_POS                                    RBA_REG_BMU_UL(25)
#define RBA_REG_BMU_PSET1_FPI_SEL57_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET1_FPI_SEL58 (rw) */
#define RBA_REG_BMU_PSET1_FPI_SEL58_POS                                    RBA_REG_BMU_UL(26)
#define RBA_REG_BMU_PSET1_FPI_SEL58_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET1_FPI_SEL59 (rw) */
#define RBA_REG_BMU_PSET1_FPI_SEL59_POS                                    RBA_REG_BMU_UL(27)
#define RBA_REG_BMU_PSET1_FPI_SEL59_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET1_FPI_SEL60 (rw) */
#define RBA_REG_BMU_PSET1_FPI_SEL60_POS                                    RBA_REG_BMU_UL(28)
#define RBA_REG_BMU_PSET1_FPI_SEL60_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET1_FPI_SEL61 (rw) */
#define RBA_REG_BMU_PSET1_FPI_SEL61_POS                                    RBA_REG_BMU_UL(29)
#define RBA_REG_BMU_PSET1_FPI_SEL61_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET1_FPI_SEL62 (rw) */
#define RBA_REG_BMU_PSET1_FPI_SEL62_POS                                    RBA_REG_BMU_UL(30)
#define RBA_REG_BMU_PSET1_FPI_SEL62_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET1_FPI_SEL63 (rw) */
#define RBA_REG_BMU_PSET1_FPI_SEL63_POS                                    RBA_REG_BMU_UL(31)
#define RBA_REG_BMU_PSET1_FPI_SEL63_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET2_FPI_SEL64 (rw) */
#define RBA_REG_BMU_PSET2_FPI_SEL64_POS                                    RBA_REG_BMU_UL(0)
#define RBA_REG_BMU_PSET2_FPI_SEL64_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET2_FPI_SEL65 (rw) */
#define RBA_REG_BMU_PSET2_FPI_SEL65_POS                                    RBA_REG_BMU_UL(1)
#define RBA_REG_BMU_PSET2_FPI_SEL65_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET2_FPI_SEL66 (rw) */
#define RBA_REG_BMU_PSET2_FPI_SEL66_POS                                    RBA_REG_BMU_UL(2)
#define RBA_REG_BMU_PSET2_FPI_SEL66_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET2_FPI_SEL67 (rw) */
#define RBA_REG_BMU_PSET2_FPI_SEL67_POS                                    RBA_REG_BMU_UL(3)
#define RBA_REG_BMU_PSET2_FPI_SEL67_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET2_FPI_SEL68 (rw) */
#define RBA_REG_BMU_PSET2_FPI_SEL68_POS                                    RBA_REG_BMU_UL(4)
#define RBA_REG_BMU_PSET2_FPI_SEL68_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET2_FPI_SEL69 (rw) */
#define RBA_REG_BMU_PSET2_FPI_SEL69_POS                                    RBA_REG_BMU_UL(5)
#define RBA_REG_BMU_PSET2_FPI_SEL69_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET2_FPI_SEL70 (rw) */
#define RBA_REG_BMU_PSET2_FPI_SEL70_POS                                    RBA_REG_BMU_UL(6)
#define RBA_REG_BMU_PSET2_FPI_SEL70_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET2_FPI_SEL71 (rw) */
#define RBA_REG_BMU_PSET2_FPI_SEL71_POS                                    RBA_REG_BMU_UL(7)
#define RBA_REG_BMU_PSET2_FPI_SEL71_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET2_FPI_SEL72 (rw) */
#define RBA_REG_BMU_PSET2_FPI_SEL72_POS                                    RBA_REG_BMU_UL(8)
#define RBA_REG_BMU_PSET2_FPI_SEL72_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET2_FPI_SEL73 (rw) */
#define RBA_REG_BMU_PSET2_FPI_SEL73_POS                                    RBA_REG_BMU_UL(9)
#define RBA_REG_BMU_PSET2_FPI_SEL73_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET2_FPI_SEL74 (rw) */
#define RBA_REG_BMU_PSET2_FPI_SEL74_POS                                    RBA_REG_BMU_UL(10)
#define RBA_REG_BMU_PSET2_FPI_SEL74_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET2_FPI_SEL75 (rw) */
#define RBA_REG_BMU_PSET2_FPI_SEL75_POS                                    RBA_REG_BMU_UL(11)
#define RBA_REG_BMU_PSET2_FPI_SEL75_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET2_FPI_SEL76 (rw) */
#define RBA_REG_BMU_PSET2_FPI_SEL76_POS                                    RBA_REG_BMU_UL(12)
#define RBA_REG_BMU_PSET2_FPI_SEL76_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET2_FPI_SEL77 (rw) */
#define RBA_REG_BMU_PSET2_FPI_SEL77_POS                                    RBA_REG_BMU_UL(13)
#define RBA_REG_BMU_PSET2_FPI_SEL77_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET2_FPI_SEL78 (rw) */
#define RBA_REG_BMU_PSET2_FPI_SEL78_POS                                    RBA_REG_BMU_UL(14)
#define RBA_REG_BMU_PSET2_FPI_SEL78_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET2_FPI_SEL79 (rw) */
#define RBA_REG_BMU_PSET2_FPI_SEL79_POS                                    RBA_REG_BMU_UL(15)
#define RBA_REG_BMU_PSET2_FPI_SEL79_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET2_FPI_SEL80 (rw) */
#define RBA_REG_BMU_PSET2_FPI_SEL80_POS                                    RBA_REG_BMU_UL(16)
#define RBA_REG_BMU_PSET2_FPI_SEL80_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET2_FPI_SEL81 (rw) */
#define RBA_REG_BMU_PSET2_FPI_SEL81_POS                                    RBA_REG_BMU_UL(17)
#define RBA_REG_BMU_PSET2_FPI_SEL81_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET2_FPI_SEL82 (rw) */
#define RBA_REG_BMU_PSET2_FPI_SEL82_POS                                    RBA_REG_BMU_UL(18)
#define RBA_REG_BMU_PSET2_FPI_SEL82_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET2_FPI_SEL83 (rw) */
#define RBA_REG_BMU_PSET2_FPI_SEL83_POS                                    RBA_REG_BMU_UL(19)
#define RBA_REG_BMU_PSET2_FPI_SEL83_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET2_FPI_SEL84 (rw) */
#define RBA_REG_BMU_PSET2_FPI_SEL84_POS                                    RBA_REG_BMU_UL(20)
#define RBA_REG_BMU_PSET2_FPI_SEL84_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET2_FPI_SEL85 (rw) */
#define RBA_REG_BMU_PSET2_FPI_SEL85_POS                                    RBA_REG_BMU_UL(21)
#define RBA_REG_BMU_PSET2_FPI_SEL85_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET2_FPI_SEL86 (rw) */
#define RBA_REG_BMU_PSET2_FPI_SEL86_POS                                    RBA_REG_BMU_UL(22)
#define RBA_REG_BMU_PSET2_FPI_SEL86_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET2_FPI_SEL87 (rw) */
#define RBA_REG_BMU_PSET2_FPI_SEL87_POS                                    RBA_REG_BMU_UL(23)
#define RBA_REG_BMU_PSET2_FPI_SEL87_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET2_FPI_SEL88 (rw) */
#define RBA_REG_BMU_PSET2_FPI_SEL88_POS                                    RBA_REG_BMU_UL(24)
#define RBA_REG_BMU_PSET2_FPI_SEL88_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET2_FPI_SEL89 (rw) */
#define RBA_REG_BMU_PSET2_FPI_SEL89_POS                                    RBA_REG_BMU_UL(25)
#define RBA_REG_BMU_PSET2_FPI_SEL89_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET2_FPI_SEL90 (rw) */
#define RBA_REG_BMU_PSET2_FPI_SEL90_POS                                    RBA_REG_BMU_UL(26)
#define RBA_REG_BMU_PSET2_FPI_SEL90_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET2_FPI_SEL91 (rw) */
#define RBA_REG_BMU_PSET2_FPI_SEL91_POS                                    RBA_REG_BMU_UL(27)
#define RBA_REG_BMU_PSET2_FPI_SEL91_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET2_FPI_SEL92 (rw) */
#define RBA_REG_BMU_PSET2_FPI_SEL92_POS                                    RBA_REG_BMU_UL(28)
#define RBA_REG_BMU_PSET2_FPI_SEL92_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET2_FPI_SEL93 (rw) */
#define RBA_REG_BMU_PSET2_FPI_SEL93_POS                                    RBA_REG_BMU_UL(29)
#define RBA_REG_BMU_PSET2_FPI_SEL93_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET2_FPI_SEL94 (rw) */
#define RBA_REG_BMU_PSET2_FPI_SEL94_POS                                    RBA_REG_BMU_UL(30)
#define RBA_REG_BMU_PSET2_FPI_SEL94_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_PSET2_FPI_SEL95 (rw) */
#define RBA_REG_BMU_PSET2_FPI_SEL95_POS                                    RBA_REG_BMU_UL(31)
#define RBA_REG_BMU_PSET2_FPI_SEL95_LEN                                    RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_TID_TID0 (r) */
#define RBA_REG_BMU_TID_TID0_POS                                           RBA_REG_BMU_UL(0)
#define RBA_REG_BMU_TID_TID0_LEN                                           RBA_REG_BMU_UL(4)

/* RBA_REG_BMU_FMCTL_FHT_INT (rw) */
#define RBA_REG_BMU_FMCTL_FHT_INT_POS                                      RBA_REG_BMU_UL(0)
#define RBA_REG_BMU_FMCTL_FHT_INT_LEN                                      RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_FMCTL_OVF_INT (rw) */
#define RBA_REG_BMU_FMCTL_OVF_INT_POS                                      RBA_REG_BMU_UL(1)
#define RBA_REG_BMU_FMCTL_OVF_INT_LEN                                      RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_FMCTL_UDF_INT (rw) */
#define RBA_REG_BMU_FMCTL_UDF_INT_POS                                      RBA_REG_BMU_UL(2)
#define RBA_REG_BMU_FMCTL_UDF_INT_LEN                                      RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_FMSTS_FHT_STS (rwh) */
#define RBA_REG_BMU_FMSTS_FHT_STS_POS                                      RBA_REG_BMU_UL(0)
#define RBA_REG_BMU_FMSTS_FHT_STS_LEN                                      RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_FMSTS_OVF_STS (rwh) */
#define RBA_REG_BMU_FMSTS_OVF_STS_POS                                      RBA_REG_BMU_UL(1)
#define RBA_REG_BMU_FMSTS_OVF_STS_LEN                                      RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_FMSTS_UDF_STS (rwh) */
#define RBA_REG_BMU_FMSTS_UDF_STS_POS                                      RBA_REG_BMU_UL(2)
#define RBA_REG_BMU_FMSTS_UDF_STS_LEN                                      RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_FMTH_FHT (rw) */
#define RBA_REG_BMU_FMTH_FHT_POS                                           RBA_REG_BMU_UL(0)
#define RBA_REG_BMU_FMTH_FHT_LEN                                           RBA_REG_BMU_UL(8)

/* RBA_REG_BMU_ACCEN0_EN0 (rw) */
#define RBA_REG_BMU_ACCEN0_EN0_POS                                         RBA_REG_BMU_UL(0)
#define RBA_REG_BMU_ACCEN0_EN0_LEN                                         RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_ACCEN0_EN1 (rw) */
#define RBA_REG_BMU_ACCEN0_EN1_POS                                         RBA_REG_BMU_UL(1)
#define RBA_REG_BMU_ACCEN0_EN1_LEN                                         RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_ACCEN0_EN2 (rw) */
#define RBA_REG_BMU_ACCEN0_EN2_POS                                         RBA_REG_BMU_UL(2)
#define RBA_REG_BMU_ACCEN0_EN2_LEN                                         RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_ACCEN0_EN3 (rw) */
#define RBA_REG_BMU_ACCEN0_EN3_POS                                         RBA_REG_BMU_UL(3)
#define RBA_REG_BMU_ACCEN0_EN3_LEN                                         RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_ACCEN0_EN4 (rw) */
#define RBA_REG_BMU_ACCEN0_EN4_POS                                         RBA_REG_BMU_UL(4)
#define RBA_REG_BMU_ACCEN0_EN4_LEN                                         RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_ACCEN0_EN5 (rw) */
#define RBA_REG_BMU_ACCEN0_EN5_POS                                         RBA_REG_BMU_UL(5)
#define RBA_REG_BMU_ACCEN0_EN5_LEN                                         RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_ACCEN0_EN6 (rw) */
#define RBA_REG_BMU_ACCEN0_EN6_POS                                         RBA_REG_BMU_UL(6)
#define RBA_REG_BMU_ACCEN0_EN6_LEN                                         RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_ACCEN0_EN7 (rw) */
#define RBA_REG_BMU_ACCEN0_EN7_POS                                         RBA_REG_BMU_UL(7)
#define RBA_REG_BMU_ACCEN0_EN7_LEN                                         RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_ACCEN0_EN8 (rw) */
#define RBA_REG_BMU_ACCEN0_EN8_POS                                         RBA_REG_BMU_UL(8)
#define RBA_REG_BMU_ACCEN0_EN8_LEN                                         RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_ACCEN0_EN9 (rw) */
#define RBA_REG_BMU_ACCEN0_EN9_POS                                         RBA_REG_BMU_UL(9)
#define RBA_REG_BMU_ACCEN0_EN9_LEN                                         RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_ACCEN0_EN10 (rw) */
#define RBA_REG_BMU_ACCEN0_EN10_POS                                        RBA_REG_BMU_UL(10)
#define RBA_REG_BMU_ACCEN0_EN10_LEN                                        RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_ACCEN0_EN11 (rw) */
#define RBA_REG_BMU_ACCEN0_EN11_POS                                        RBA_REG_BMU_UL(11)
#define RBA_REG_BMU_ACCEN0_EN11_LEN                                        RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_ACCEN0_EN12 (rw) */
#define RBA_REG_BMU_ACCEN0_EN12_POS                                        RBA_REG_BMU_UL(12)
#define RBA_REG_BMU_ACCEN0_EN12_LEN                                        RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_ACCEN0_EN13 (rw) */
#define RBA_REG_BMU_ACCEN0_EN13_POS                                        RBA_REG_BMU_UL(13)
#define RBA_REG_BMU_ACCEN0_EN13_LEN                                        RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_ACCEN0_EN14 (rw) */
#define RBA_REG_BMU_ACCEN0_EN14_POS                                        RBA_REG_BMU_UL(14)
#define RBA_REG_BMU_ACCEN0_EN14_LEN                                        RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_ACCEN0_EN15 (rw) */
#define RBA_REG_BMU_ACCEN0_EN15_POS                                        RBA_REG_BMU_UL(15)
#define RBA_REG_BMU_ACCEN0_EN15_LEN                                        RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_ACCEN0_EN16 (rw) */
#define RBA_REG_BMU_ACCEN0_EN16_POS                                        RBA_REG_BMU_UL(16)
#define RBA_REG_BMU_ACCEN0_EN16_LEN                                        RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_ACCEN0_EN17 (rw) */
#define RBA_REG_BMU_ACCEN0_EN17_POS                                        RBA_REG_BMU_UL(17)
#define RBA_REG_BMU_ACCEN0_EN17_LEN                                        RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_ACCEN0_EN18 (rw) */
#define RBA_REG_BMU_ACCEN0_EN18_POS                                        RBA_REG_BMU_UL(18)
#define RBA_REG_BMU_ACCEN0_EN18_LEN                                        RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_ACCEN0_EN19 (rw) */
#define RBA_REG_BMU_ACCEN0_EN19_POS                                        RBA_REG_BMU_UL(19)
#define RBA_REG_BMU_ACCEN0_EN19_LEN                                        RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_ACCEN0_EN20 (rw) */
#define RBA_REG_BMU_ACCEN0_EN20_POS                                        RBA_REG_BMU_UL(20)
#define RBA_REG_BMU_ACCEN0_EN20_LEN                                        RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_ACCEN0_EN21 (rw) */
#define RBA_REG_BMU_ACCEN0_EN21_POS                                        RBA_REG_BMU_UL(21)
#define RBA_REG_BMU_ACCEN0_EN21_LEN                                        RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_ACCEN0_EN22 (rw) */
#define RBA_REG_BMU_ACCEN0_EN22_POS                                        RBA_REG_BMU_UL(22)
#define RBA_REG_BMU_ACCEN0_EN22_LEN                                        RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_ACCEN0_EN23 (rw) */
#define RBA_REG_BMU_ACCEN0_EN23_POS                                        RBA_REG_BMU_UL(23)
#define RBA_REG_BMU_ACCEN0_EN23_LEN                                        RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_ACCEN0_EN24 (rw) */
#define RBA_REG_BMU_ACCEN0_EN24_POS                                        RBA_REG_BMU_UL(24)
#define RBA_REG_BMU_ACCEN0_EN24_LEN                                        RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_ACCEN0_EN25 (rw) */
#define RBA_REG_BMU_ACCEN0_EN25_POS                                        RBA_REG_BMU_UL(25)
#define RBA_REG_BMU_ACCEN0_EN25_LEN                                        RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_ACCEN0_EN26 (rw) */
#define RBA_REG_BMU_ACCEN0_EN26_POS                                        RBA_REG_BMU_UL(26)
#define RBA_REG_BMU_ACCEN0_EN26_LEN                                        RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_ACCEN0_EN27 (rw) */
#define RBA_REG_BMU_ACCEN0_EN27_POS                                        RBA_REG_BMU_UL(27)
#define RBA_REG_BMU_ACCEN0_EN27_LEN                                        RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_ACCEN0_EN28 (rw) */
#define RBA_REG_BMU_ACCEN0_EN28_POS                                        RBA_REG_BMU_UL(28)
#define RBA_REG_BMU_ACCEN0_EN28_LEN                                        RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_ACCEN0_EN29 (rw) */
#define RBA_REG_BMU_ACCEN0_EN29_POS                                        RBA_REG_BMU_UL(29)
#define RBA_REG_BMU_ACCEN0_EN29_LEN                                        RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_ACCEN0_EN30 (rw) */
#define RBA_REG_BMU_ACCEN0_EN30_POS                                        RBA_REG_BMU_UL(30)
#define RBA_REG_BMU_ACCEN0_EN30_LEN                                        RBA_REG_BMU_UL(1)

/* RBA_REG_BMU_ACCEN0_EN31 (rw) */
#define RBA_REG_BMU_ACCEN0_EN31_POS                                        RBA_REG_BMU_UL(31)
#define RBA_REG_BMU_ACCEN0_EN31_LEN                                        RBA_REG_BMU_UL(1)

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
