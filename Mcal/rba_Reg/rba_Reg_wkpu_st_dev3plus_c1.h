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

#ifndef RBA_WKPU_ST_DEV3PLUS_C1_H
#define RBA_WKPU_ST_DEV3PLUS_C1_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_WKPU_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module WKPU on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 NSR;                                             //[0xFFF98000] : NMI Status Flag Register
    volatile uint32 RESERVED0[1];                                    //[0xFFF98004...0xFFF98007] : reserved space
    volatile uint32 NCR;                                             //[0xFFF98008] : NMI Configuration Register
    volatile uint32 RESERVED1[2];                                    //[0xF7F9800C...0xF7F98013] : reserved space
    volatile uint32 WISR;                                            //[0xF7F98014] : Wakeup/Interrupt Status Flag Register
    volatile uint32 IRER;                                            //[0xF7F98018] : Interrupt Request Enable Register
    volatile uint32 WRER;                                            //[0xF7F9801C] : Wakeup Request Enable Register
    volatile uint32 RESERVED2[2];                                    //[0xF7F98020...0xF7F98027] : reserved space
    volatile uint32 WIREER;                                          //[0xF7F98028] : Wakeup/Interrupt Rising-Edge Event Enable Register
    volatile uint32 WIFEER;                                          //[0xF7F9802C] : Wakeup/Interrupt Falling-Edge Event Enable Register
    volatile uint32 WIFER;                                           //[0xF7F98030] : Wakeup/Interrupt Filter Enable Register
    volatile uint32 WIPUER;                                          //[0xF7F98034] : Wakeup/Interrupt Pullup Enable Register
} rba_Reg_WKPU_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_WKPU_tst WKPU            RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_WKPU_NSR_NOVF3 (W1C) */
#define RBA_REG_WKPU_NSR_NOVF3_POS                                         RBA_REG_WKPU_UL(6)
#define RBA_REG_WKPU_NSR_NOVF3_LEN                                         RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_NSR_NIF3 (W1C) */
#define RBA_REG_WKPU_NSR_NIF3_POS                                          RBA_REG_WKPU_UL(7)
#define RBA_REG_WKPU_NSR_NIF3_LEN                                          RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_NSR_ROVF (W1C) */
#define RBA_REG_WKPU_NSR_ROVF_POS                                          RBA_REG_WKPU_UL(6)
#define RBA_REG_WKPU_NSR_ROVF_LEN                                          RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_NSR_RIF (W1C) */
#define RBA_REG_WKPU_NSR_RIF_POS                                           RBA_REG_WKPU_UL(7)
#define RBA_REG_WKPU_NSR_RIF_LEN                                           RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_NSR_NOVF2 (W1C) */
#define RBA_REG_WKPU_NSR_NOVF2_POS                                         RBA_REG_WKPU_UL(14)
#define RBA_REG_WKPU_NSR_NOVF2_LEN                                         RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_NSR_NIF2 (W1C) */
#define RBA_REG_WKPU_NSR_NIF2_POS                                          RBA_REG_WKPU_UL(15)
#define RBA_REG_WKPU_NSR_NIF2_LEN                                          RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_NSR_NOVF1 (W1C) */
#define RBA_REG_WKPU_NSR_NOVF1_POS                                         RBA_REG_WKPU_UL(22)
#define RBA_REG_WKPU_NSR_NOVF1_LEN                                         RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_NSR_NIF1 (W1C) */
#define RBA_REG_WKPU_NSR_NIF1_POS                                          RBA_REG_WKPU_UL(23)
#define RBA_REG_WKPU_NSR_NIF1_LEN                                          RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_NSR_NOVF0 (W1C) */
#define RBA_REG_WKPU_NSR_NOVF0_POS                                         RBA_REG_WKPU_UL(30)
#define RBA_REG_WKPU_NSR_NOVF0_LEN                                         RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_NSR_NIF0 (W1C) */
#define RBA_REG_WKPU_NSR_NIF0_POS                                          RBA_REG_WKPU_UL(31)
#define RBA_REG_WKPU_NSR_NIF0_LEN                                          RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_NCR_NFE3 (RW) */
#define RBA_REG_WKPU_NCR_NFE3_POS                                          RBA_REG_WKPU_UL(0)
#define RBA_REG_WKPU_NCR_NFE3_LEN                                          RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_NCR_NFEE3 (RW) */
#define RBA_REG_WKPU_NCR_NFEE3_POS                                         RBA_REG_WKPU_UL(1)
#define RBA_REG_WKPU_NCR_NFEE3_LEN                                         RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_NCR_NREE3 (RW) */
#define RBA_REG_WKPU_NCR_NREE3_POS                                         RBA_REG_WKPU_UL(2)
#define RBA_REG_WKPU_NCR_NREE3_LEN                                         RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_NCR_NWRE3 (RW) */
#define RBA_REG_WKPU_NCR_NWRE3_POS                                         RBA_REG_WKPU_UL(4)
#define RBA_REG_WKPU_NCR_NWRE3_LEN                                         RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_NCR_NDSS3 (RW) */
#define RBA_REG_WKPU_NCR_NDSS3_POS                                         RBA_REG_WKPU_UL(5)
#define RBA_REG_WKPU_NCR_NDSS3_LEN                                         RBA_REG_WKPU_UL(2)

/* RBA_REG_WKPU_NCR_NLOCK3 (RW) */
#define RBA_REG_WKPU_NCR_NLOCK3_POS                                        RBA_REG_WKPU_UL(7)
#define RBA_REG_WKPU_NCR_NLOCK3_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_NCR_RFEE (RW) */
#define RBA_REG_WKPU_NCR_RFEE_POS                                          RBA_REG_WKPU_UL(1)
#define RBA_REG_WKPU_NCR_RFEE_LEN                                          RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_NCR_RREE (RW) */
#define RBA_REG_WKPU_NCR_RREE_POS                                          RBA_REG_WKPU_UL(2)
#define RBA_REG_WKPU_NCR_RREE_LEN                                          RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_NCR_RWRE (RW) */
#define RBA_REG_WKPU_NCR_RWRE_POS                                          RBA_REG_WKPU_UL(4)
#define RBA_REG_WKPU_NCR_RWRE_LEN                                          RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_NCR_RDSS (RW) */
#define RBA_REG_WKPU_NCR_RDSS_POS                                          RBA_REG_WKPU_UL(5)
#define RBA_REG_WKPU_NCR_RDSS_LEN                                          RBA_REG_WKPU_UL(2)

/* RBA_REG_WKPU_NCR_RLOCK (RW) */
#define RBA_REG_WKPU_NCR_RLOCK_POS                                         RBA_REG_WKPU_UL(7)
#define RBA_REG_WKPU_NCR_RLOCK_LEN                                         RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_NCR_NFE2 (RW) */
#define RBA_REG_WKPU_NCR_NFE2_POS                                          RBA_REG_WKPU_UL(8)
#define RBA_REG_WKPU_NCR_NFE2_LEN                                          RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_NCR_NFEE2 (RW) */
#define RBA_REG_WKPU_NCR_NFEE2_POS                                         RBA_REG_WKPU_UL(9)
#define RBA_REG_WKPU_NCR_NFEE2_LEN                                         RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_NCR_NREE2 (RW) */
#define RBA_REG_WKPU_NCR_NREE2_POS                                         RBA_REG_WKPU_UL(10)
#define RBA_REG_WKPU_NCR_NREE2_LEN                                         RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_NCR_NWRE2 (RW) */
#define RBA_REG_WKPU_NCR_NWRE2_POS                                         RBA_REG_WKPU_UL(12)
#define RBA_REG_WKPU_NCR_NWRE2_LEN                                         RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_NCR_NDSS2 (RW) */
#define RBA_REG_WKPU_NCR_NDSS2_POS                                         RBA_REG_WKPU_UL(13)
#define RBA_REG_WKPU_NCR_NDSS2_LEN                                         RBA_REG_WKPU_UL(2)

/* RBA_REG_WKPU_NCR_NLOCK2 (RW) */
#define RBA_REG_WKPU_NCR_NLOCK2_POS                                        RBA_REG_WKPU_UL(15)
#define RBA_REG_WKPU_NCR_NLOCK2_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_NCR_NFE1 (RW) */
#define RBA_REG_WKPU_NCR_NFE1_POS                                          RBA_REG_WKPU_UL(16)
#define RBA_REG_WKPU_NCR_NFE1_LEN                                          RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_NCR_NFEE1 (RW) */
#define RBA_REG_WKPU_NCR_NFEE1_POS                                         RBA_REG_WKPU_UL(17)
#define RBA_REG_WKPU_NCR_NFEE1_LEN                                         RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_NCR_NREE1 (RW) */
#define RBA_REG_WKPU_NCR_NREE1_POS                                         RBA_REG_WKPU_UL(18)
#define RBA_REG_WKPU_NCR_NREE1_LEN                                         RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_NCR_NWRE1 (RW) */
#define RBA_REG_WKPU_NCR_NWRE1_POS                                         RBA_REG_WKPU_UL(20)
#define RBA_REG_WKPU_NCR_NWRE1_LEN                                         RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_NCR_NDSS1 (RW) */
#define RBA_REG_WKPU_NCR_NDSS1_POS                                         RBA_REG_WKPU_UL(21)
#define RBA_REG_WKPU_NCR_NDSS1_LEN                                         RBA_REG_WKPU_UL(2)

/* RBA_REG_WKPU_NCR_NLOCK1 (RW) */
#define RBA_REG_WKPU_NCR_NLOCK1_POS                                        RBA_REG_WKPU_UL(23)
#define RBA_REG_WKPU_NCR_NLOCK1_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_NCR_NFE0 (RW) */
#define RBA_REG_WKPU_NCR_NFE0_POS                                          RBA_REG_WKPU_UL(24)
#define RBA_REG_WKPU_NCR_NFE0_LEN                                          RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_NCR_NFEE0 (RW) */
#define RBA_REG_WKPU_NCR_NFEE0_POS                                         RBA_REG_WKPU_UL(25)
#define RBA_REG_WKPU_NCR_NFEE0_LEN                                         RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_NCR_NREE0 (RW) */
#define RBA_REG_WKPU_NCR_NREE0_POS                                         RBA_REG_WKPU_UL(26)
#define RBA_REG_WKPU_NCR_NREE0_LEN                                         RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_NCR_NWRE0 (RW) */
#define RBA_REG_WKPU_NCR_NWRE0_POS                                         RBA_REG_WKPU_UL(28)
#define RBA_REG_WKPU_NCR_NWRE0_LEN                                         RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_NCR_NDSS0 (RW) */
#define RBA_REG_WKPU_NCR_NDSS0_POS                                         RBA_REG_WKPU_UL(29)
#define RBA_REG_WKPU_NCR_NDSS0_LEN                                         RBA_REG_WKPU_UL(2)

/* RBA_REG_WKPU_NCR_NLOCK0 (RW) */
#define RBA_REG_WKPU_NCR_NLOCK0_POS                                        RBA_REG_WKPU_UL(31)
#define RBA_REG_WKPU_NCR_NLOCK0_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WISR_EIF0 (W1C) */
#define RBA_REG_WKPU_WISR_EIF0_POS                                         RBA_REG_WKPU_UL(0)
#define RBA_REG_WKPU_WISR_EIF0_LEN                                         RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WISR_EIF1 (W1C) */
#define RBA_REG_WKPU_WISR_EIF1_POS                                         RBA_REG_WKPU_UL(1)
#define RBA_REG_WKPU_WISR_EIF1_LEN                                         RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WISR_EIF2 (W1C) */
#define RBA_REG_WKPU_WISR_EIF2_POS                                         RBA_REG_WKPU_UL(2)
#define RBA_REG_WKPU_WISR_EIF2_LEN                                         RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WISR_EIF3 (W1C) */
#define RBA_REG_WKPU_WISR_EIF3_POS                                         RBA_REG_WKPU_UL(3)
#define RBA_REG_WKPU_WISR_EIF3_LEN                                         RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WISR_EIF4 (W1C) */
#define RBA_REG_WKPU_WISR_EIF4_POS                                         RBA_REG_WKPU_UL(4)
#define RBA_REG_WKPU_WISR_EIF4_LEN                                         RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WISR_EIF5 (W1C) */
#define RBA_REG_WKPU_WISR_EIF5_POS                                         RBA_REG_WKPU_UL(5)
#define RBA_REG_WKPU_WISR_EIF5_LEN                                         RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WISR_EIF6 (W1C) */
#define RBA_REG_WKPU_WISR_EIF6_POS                                         RBA_REG_WKPU_UL(6)
#define RBA_REG_WKPU_WISR_EIF6_LEN                                         RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WISR_EIF7 (W1C) */
#define RBA_REG_WKPU_WISR_EIF7_POS                                         RBA_REG_WKPU_UL(7)
#define RBA_REG_WKPU_WISR_EIF7_LEN                                         RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WISR_EIF8 (W1C) */
#define RBA_REG_WKPU_WISR_EIF8_POS                                         RBA_REG_WKPU_UL(8)
#define RBA_REG_WKPU_WISR_EIF8_LEN                                         RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WISR_EIF9 (W1C) */
#define RBA_REG_WKPU_WISR_EIF9_POS                                         RBA_REG_WKPU_UL(9)
#define RBA_REG_WKPU_WISR_EIF9_LEN                                         RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WISR_EIF10 (W1C) */
#define RBA_REG_WKPU_WISR_EIF10_POS                                        RBA_REG_WKPU_UL(10)
#define RBA_REG_WKPU_WISR_EIF10_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WISR_EIF11 (W1C) */
#define RBA_REG_WKPU_WISR_EIF11_POS                                        RBA_REG_WKPU_UL(11)
#define RBA_REG_WKPU_WISR_EIF11_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WISR_EIF12 (W1C) */
#define RBA_REG_WKPU_WISR_EIF12_POS                                        RBA_REG_WKPU_UL(12)
#define RBA_REG_WKPU_WISR_EIF12_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WISR_EIF13 (W1C) */
#define RBA_REG_WKPU_WISR_EIF13_POS                                        RBA_REG_WKPU_UL(13)
#define RBA_REG_WKPU_WISR_EIF13_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WISR_EIF14 (W1C) */
#define RBA_REG_WKPU_WISR_EIF14_POS                                        RBA_REG_WKPU_UL(14)
#define RBA_REG_WKPU_WISR_EIF14_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WISR_EIF15 (W1C) */
#define RBA_REG_WKPU_WISR_EIF15_POS                                        RBA_REG_WKPU_UL(15)
#define RBA_REG_WKPU_WISR_EIF15_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WISR_EIF16 (W1C) */
#define RBA_REG_WKPU_WISR_EIF16_POS                                        RBA_REG_WKPU_UL(16)
#define RBA_REG_WKPU_WISR_EIF16_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WISR_EIF17 (W1C) */
#define RBA_REG_WKPU_WISR_EIF17_POS                                        RBA_REG_WKPU_UL(17)
#define RBA_REG_WKPU_WISR_EIF17_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WISR_EIF18 (W1C) */
#define RBA_REG_WKPU_WISR_EIF18_POS                                        RBA_REG_WKPU_UL(18)
#define RBA_REG_WKPU_WISR_EIF18_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WISR_EIF19 (W1C) */
#define RBA_REG_WKPU_WISR_EIF19_POS                                        RBA_REG_WKPU_UL(19)
#define RBA_REG_WKPU_WISR_EIF19_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WISR_EIF20 (W1C) */
#define RBA_REG_WKPU_WISR_EIF20_POS                                        RBA_REG_WKPU_UL(20)
#define RBA_REG_WKPU_WISR_EIF20_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WISR_EIF21 (W1C) */
#define RBA_REG_WKPU_WISR_EIF21_POS                                        RBA_REG_WKPU_UL(21)
#define RBA_REG_WKPU_WISR_EIF21_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WISR_EIF22 (W1C) */
#define RBA_REG_WKPU_WISR_EIF22_POS                                        RBA_REG_WKPU_UL(22)
#define RBA_REG_WKPU_WISR_EIF22_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WISR_EIF23 (W1C) */
#define RBA_REG_WKPU_WISR_EIF23_POS                                        RBA_REG_WKPU_UL(23)
#define RBA_REG_WKPU_WISR_EIF23_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WISR_EIF24 (W1C) */
#define RBA_REG_WKPU_WISR_EIF24_POS                                        RBA_REG_WKPU_UL(24)
#define RBA_REG_WKPU_WISR_EIF24_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WISR_EIF25 (W1C) */
#define RBA_REG_WKPU_WISR_EIF25_POS                                        RBA_REG_WKPU_UL(25)
#define RBA_REG_WKPU_WISR_EIF25_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WISR_EIF26 (W1C) */
#define RBA_REG_WKPU_WISR_EIF26_POS                                        RBA_REG_WKPU_UL(26)
#define RBA_REG_WKPU_WISR_EIF26_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WISR_EIF27 (W1C) */
#define RBA_REG_WKPU_WISR_EIF27_POS                                        RBA_REG_WKPU_UL(27)
#define RBA_REG_WKPU_WISR_EIF27_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WISR_EIF28 (W1C) */
#define RBA_REG_WKPU_WISR_EIF28_POS                                        RBA_REG_WKPU_UL(28)
#define RBA_REG_WKPU_WISR_EIF28_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WISR_EIF29 (W1C) */
#define RBA_REG_WKPU_WISR_EIF29_POS                                        RBA_REG_WKPU_UL(29)
#define RBA_REG_WKPU_WISR_EIF29_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WISR_EIF30 (W1C) */
#define RBA_REG_WKPU_WISR_EIF30_POS                                        RBA_REG_WKPU_UL(30)
#define RBA_REG_WKPU_WISR_EIF30_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WISR_EIF31 (W1C) */
#define RBA_REG_WKPU_WISR_EIF31_POS                                        RBA_REG_WKPU_UL(31)
#define RBA_REG_WKPU_WISR_EIF31_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_IRER_EIRE0 (RW) */
#define RBA_REG_WKPU_IRER_EIRE0_POS                                        RBA_REG_WKPU_UL(0)
#define RBA_REG_WKPU_IRER_EIRE0_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_IRER_EIRE1 (RW) */
#define RBA_REG_WKPU_IRER_EIRE1_POS                                        RBA_REG_WKPU_UL(1)
#define RBA_REG_WKPU_IRER_EIRE1_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_IRER_EIRE2 (RW) */
#define RBA_REG_WKPU_IRER_EIRE2_POS                                        RBA_REG_WKPU_UL(2)
#define RBA_REG_WKPU_IRER_EIRE2_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_IRER_EIRE3 (RW) */
#define RBA_REG_WKPU_IRER_EIRE3_POS                                        RBA_REG_WKPU_UL(3)
#define RBA_REG_WKPU_IRER_EIRE3_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_IRER_EIRE4 (RW) */
#define RBA_REG_WKPU_IRER_EIRE4_POS                                        RBA_REG_WKPU_UL(4)
#define RBA_REG_WKPU_IRER_EIRE4_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_IRER_EIRE5 (RW) */
#define RBA_REG_WKPU_IRER_EIRE5_POS                                        RBA_REG_WKPU_UL(5)
#define RBA_REG_WKPU_IRER_EIRE5_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_IRER_EIRE6 (RW) */
#define RBA_REG_WKPU_IRER_EIRE6_POS                                        RBA_REG_WKPU_UL(6)
#define RBA_REG_WKPU_IRER_EIRE6_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_IRER_EIRE7 (RW) */
#define RBA_REG_WKPU_IRER_EIRE7_POS                                        RBA_REG_WKPU_UL(7)
#define RBA_REG_WKPU_IRER_EIRE7_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_IRER_EIRE8 (RW) */
#define RBA_REG_WKPU_IRER_EIRE8_POS                                        RBA_REG_WKPU_UL(8)
#define RBA_REG_WKPU_IRER_EIRE8_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_IRER_EIRE9 (RW) */
#define RBA_REG_WKPU_IRER_EIRE9_POS                                        RBA_REG_WKPU_UL(9)
#define RBA_REG_WKPU_IRER_EIRE9_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_IRER_EIRE10 (RW) */
#define RBA_REG_WKPU_IRER_EIRE10_POS                                       RBA_REG_WKPU_UL(10)
#define RBA_REG_WKPU_IRER_EIRE10_LEN                                       RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_IRER_EIRE11 (RW) */
#define RBA_REG_WKPU_IRER_EIRE11_POS                                       RBA_REG_WKPU_UL(11)
#define RBA_REG_WKPU_IRER_EIRE11_LEN                                       RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_IRER_EIRE12 (RW) */
#define RBA_REG_WKPU_IRER_EIRE12_POS                                       RBA_REG_WKPU_UL(12)
#define RBA_REG_WKPU_IRER_EIRE12_LEN                                       RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_IRER_EIRE13 (RW) */
#define RBA_REG_WKPU_IRER_EIRE13_POS                                       RBA_REG_WKPU_UL(13)
#define RBA_REG_WKPU_IRER_EIRE13_LEN                                       RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_IRER_EIRE14 (RW) */
#define RBA_REG_WKPU_IRER_EIRE14_POS                                       RBA_REG_WKPU_UL(14)
#define RBA_REG_WKPU_IRER_EIRE14_LEN                                       RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_IRER_EIRE15 (RW) */
#define RBA_REG_WKPU_IRER_EIRE15_POS                                       RBA_REG_WKPU_UL(15)
#define RBA_REG_WKPU_IRER_EIRE15_LEN                                       RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_IRER_EIRE16 (RW) */
#define RBA_REG_WKPU_IRER_EIRE16_POS                                       RBA_REG_WKPU_UL(16)
#define RBA_REG_WKPU_IRER_EIRE16_LEN                                       RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_IRER_EIRE17 (RW) */
#define RBA_REG_WKPU_IRER_EIRE17_POS                                       RBA_REG_WKPU_UL(17)
#define RBA_REG_WKPU_IRER_EIRE17_LEN                                       RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_IRER_EIRE18 (RW) */
#define RBA_REG_WKPU_IRER_EIRE18_POS                                       RBA_REG_WKPU_UL(18)
#define RBA_REG_WKPU_IRER_EIRE18_LEN                                       RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_IRER_EIRE19 (RW) */
#define RBA_REG_WKPU_IRER_EIRE19_POS                                       RBA_REG_WKPU_UL(19)
#define RBA_REG_WKPU_IRER_EIRE19_LEN                                       RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_IRER_EIRE20 (RW) */
#define RBA_REG_WKPU_IRER_EIRE20_POS                                       RBA_REG_WKPU_UL(20)
#define RBA_REG_WKPU_IRER_EIRE20_LEN                                       RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_IRER_EIRE21 (RW) */
#define RBA_REG_WKPU_IRER_EIRE21_POS                                       RBA_REG_WKPU_UL(21)
#define RBA_REG_WKPU_IRER_EIRE21_LEN                                       RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_IRER_EIRE22 (RW) */
#define RBA_REG_WKPU_IRER_EIRE22_POS                                       RBA_REG_WKPU_UL(22)
#define RBA_REG_WKPU_IRER_EIRE22_LEN                                       RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_IRER_EIRE23 (RW) */
#define RBA_REG_WKPU_IRER_EIRE23_POS                                       RBA_REG_WKPU_UL(23)
#define RBA_REG_WKPU_IRER_EIRE23_LEN                                       RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_IRER_EIRE24 (RW) */
#define RBA_REG_WKPU_IRER_EIRE24_POS                                       RBA_REG_WKPU_UL(24)
#define RBA_REG_WKPU_IRER_EIRE24_LEN                                       RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_IRER_EIRE25 (RW) */
#define RBA_REG_WKPU_IRER_EIRE25_POS                                       RBA_REG_WKPU_UL(25)
#define RBA_REG_WKPU_IRER_EIRE25_LEN                                       RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_IRER_EIRE26 (RW) */
#define RBA_REG_WKPU_IRER_EIRE26_POS                                       RBA_REG_WKPU_UL(26)
#define RBA_REG_WKPU_IRER_EIRE26_LEN                                       RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_IRER_EIRE27 (RW) */
#define RBA_REG_WKPU_IRER_EIRE27_POS                                       RBA_REG_WKPU_UL(27)
#define RBA_REG_WKPU_IRER_EIRE27_LEN                                       RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_IRER_EIRE28 (RW) */
#define RBA_REG_WKPU_IRER_EIRE28_POS                                       RBA_REG_WKPU_UL(28)
#define RBA_REG_WKPU_IRER_EIRE28_LEN                                       RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_IRER_EIRE29 (RW) */
#define RBA_REG_WKPU_IRER_EIRE29_POS                                       RBA_REG_WKPU_UL(29)
#define RBA_REG_WKPU_IRER_EIRE29_LEN                                       RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_IRER_EIRE30 (RW) */
#define RBA_REG_WKPU_IRER_EIRE30_POS                                       RBA_REG_WKPU_UL(30)
#define RBA_REG_WKPU_IRER_EIRE30_LEN                                       RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_IRER_EIRE31 (RW) */
#define RBA_REG_WKPU_IRER_EIRE31_POS                                       RBA_REG_WKPU_UL(31)
#define RBA_REG_WKPU_IRER_EIRE31_LEN                                       RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WRER_WRE0 (RW) */
#define RBA_REG_WKPU_WRER_WRE0_POS                                         RBA_REG_WKPU_UL(0)
#define RBA_REG_WKPU_WRER_WRE0_LEN                                         RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WRER_WRE1 (RW) */
#define RBA_REG_WKPU_WRER_WRE1_POS                                         RBA_REG_WKPU_UL(1)
#define RBA_REG_WKPU_WRER_WRE1_LEN                                         RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WRER_WRE2 (RW) */
#define RBA_REG_WKPU_WRER_WRE2_POS                                         RBA_REG_WKPU_UL(2)
#define RBA_REG_WKPU_WRER_WRE2_LEN                                         RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WRER_WRE3 (RW) */
#define RBA_REG_WKPU_WRER_WRE3_POS                                         RBA_REG_WKPU_UL(3)
#define RBA_REG_WKPU_WRER_WRE3_LEN                                         RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WRER_WRE4 (RW) */
#define RBA_REG_WKPU_WRER_WRE4_POS                                         RBA_REG_WKPU_UL(4)
#define RBA_REG_WKPU_WRER_WRE4_LEN                                         RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WRER_WRE5 (RW) */
#define RBA_REG_WKPU_WRER_WRE5_POS                                         RBA_REG_WKPU_UL(5)
#define RBA_REG_WKPU_WRER_WRE5_LEN                                         RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WRER_WRE6 (RW) */
#define RBA_REG_WKPU_WRER_WRE6_POS                                         RBA_REG_WKPU_UL(6)
#define RBA_REG_WKPU_WRER_WRE6_LEN                                         RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WRER_WRE7 (RW) */
#define RBA_REG_WKPU_WRER_WRE7_POS                                         RBA_REG_WKPU_UL(7)
#define RBA_REG_WKPU_WRER_WRE7_LEN                                         RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WRER_WRE8 (RW) */
#define RBA_REG_WKPU_WRER_WRE8_POS                                         RBA_REG_WKPU_UL(8)
#define RBA_REG_WKPU_WRER_WRE8_LEN                                         RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WRER_WRE9 (RW) */
#define RBA_REG_WKPU_WRER_WRE9_POS                                         RBA_REG_WKPU_UL(9)
#define RBA_REG_WKPU_WRER_WRE9_LEN                                         RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WRER_WRE10 (RW) */
#define RBA_REG_WKPU_WRER_WRE10_POS                                        RBA_REG_WKPU_UL(10)
#define RBA_REG_WKPU_WRER_WRE10_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WRER_WRE11 (RW) */
#define RBA_REG_WKPU_WRER_WRE11_POS                                        RBA_REG_WKPU_UL(11)
#define RBA_REG_WKPU_WRER_WRE11_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WRER_WRE12 (RW) */
#define RBA_REG_WKPU_WRER_WRE12_POS                                        RBA_REG_WKPU_UL(12)
#define RBA_REG_WKPU_WRER_WRE12_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WRER_WRE13 (RW) */
#define RBA_REG_WKPU_WRER_WRE13_POS                                        RBA_REG_WKPU_UL(13)
#define RBA_REG_WKPU_WRER_WRE13_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WRER_WRE14 (RW) */
#define RBA_REG_WKPU_WRER_WRE14_POS                                        RBA_REG_WKPU_UL(14)
#define RBA_REG_WKPU_WRER_WRE14_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WRER_WRE15 (RW) */
#define RBA_REG_WKPU_WRER_WRE15_POS                                        RBA_REG_WKPU_UL(15)
#define RBA_REG_WKPU_WRER_WRE15_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WRER_WRE16 (RW) */
#define RBA_REG_WKPU_WRER_WRE16_POS                                        RBA_REG_WKPU_UL(16)
#define RBA_REG_WKPU_WRER_WRE16_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WRER_WRE17 (RW) */
#define RBA_REG_WKPU_WRER_WRE17_POS                                        RBA_REG_WKPU_UL(17)
#define RBA_REG_WKPU_WRER_WRE17_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WRER_WRE18 (RW) */
#define RBA_REG_WKPU_WRER_WRE18_POS                                        RBA_REG_WKPU_UL(18)
#define RBA_REG_WKPU_WRER_WRE18_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WRER_WRE19 (RW) */
#define RBA_REG_WKPU_WRER_WRE19_POS                                        RBA_REG_WKPU_UL(19)
#define RBA_REG_WKPU_WRER_WRE19_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WRER_WRE20 (RW) */
#define RBA_REG_WKPU_WRER_WRE20_POS                                        RBA_REG_WKPU_UL(20)
#define RBA_REG_WKPU_WRER_WRE20_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WRER_WRE21 (RW) */
#define RBA_REG_WKPU_WRER_WRE21_POS                                        RBA_REG_WKPU_UL(21)
#define RBA_REG_WKPU_WRER_WRE21_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WRER_WRE22 (RW) */
#define RBA_REG_WKPU_WRER_WRE22_POS                                        RBA_REG_WKPU_UL(22)
#define RBA_REG_WKPU_WRER_WRE22_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WRER_WRE23 (RW) */
#define RBA_REG_WKPU_WRER_WRE23_POS                                        RBA_REG_WKPU_UL(23)
#define RBA_REG_WKPU_WRER_WRE23_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WRER_WRE24 (RW) */
#define RBA_REG_WKPU_WRER_WRE24_POS                                        RBA_REG_WKPU_UL(24)
#define RBA_REG_WKPU_WRER_WRE24_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WRER_WRE25 (RW) */
#define RBA_REG_WKPU_WRER_WRE25_POS                                        RBA_REG_WKPU_UL(25)
#define RBA_REG_WKPU_WRER_WRE25_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WRER_WRE26 (RW) */
#define RBA_REG_WKPU_WRER_WRE26_POS                                        RBA_REG_WKPU_UL(26)
#define RBA_REG_WKPU_WRER_WRE26_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WRER_WRE27 (RW) */
#define RBA_REG_WKPU_WRER_WRE27_POS                                        RBA_REG_WKPU_UL(27)
#define RBA_REG_WKPU_WRER_WRE27_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WRER_WRE28 (RW) */
#define RBA_REG_WKPU_WRER_WRE28_POS                                        RBA_REG_WKPU_UL(28)
#define RBA_REG_WKPU_WRER_WRE28_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WRER_WRE29 (RW) */
#define RBA_REG_WKPU_WRER_WRE29_POS                                        RBA_REG_WKPU_UL(29)
#define RBA_REG_WKPU_WRER_WRE29_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WRER_WRE30 (RW) */
#define RBA_REG_WKPU_WRER_WRE30_POS                                        RBA_REG_WKPU_UL(30)
#define RBA_REG_WKPU_WRER_WRE30_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WRER_WRE31 (RW) */
#define RBA_REG_WKPU_WRER_WRE31_POS                                        RBA_REG_WKPU_UL(31)
#define RBA_REG_WKPU_WRER_WRE31_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIREER_IREE0 (RW) */
#define RBA_REG_WKPU_WIREER_IREE0_POS                                      RBA_REG_WKPU_UL(0)
#define RBA_REG_WKPU_WIREER_IREE0_LEN                                      RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIREER_IREE1 (RW) */
#define RBA_REG_WKPU_WIREER_IREE1_POS                                      RBA_REG_WKPU_UL(1)
#define RBA_REG_WKPU_WIREER_IREE1_LEN                                      RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIREER_IREE2 (RW) */
#define RBA_REG_WKPU_WIREER_IREE2_POS                                      RBA_REG_WKPU_UL(2)
#define RBA_REG_WKPU_WIREER_IREE2_LEN                                      RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIREER_IREE3 (RW) */
#define RBA_REG_WKPU_WIREER_IREE3_POS                                      RBA_REG_WKPU_UL(3)
#define RBA_REG_WKPU_WIREER_IREE3_LEN                                      RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIREER_IREE4 (RW) */
#define RBA_REG_WKPU_WIREER_IREE4_POS                                      RBA_REG_WKPU_UL(4)
#define RBA_REG_WKPU_WIREER_IREE4_LEN                                      RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIREER_IREE5 (RW) */
#define RBA_REG_WKPU_WIREER_IREE5_POS                                      RBA_REG_WKPU_UL(5)
#define RBA_REG_WKPU_WIREER_IREE5_LEN                                      RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIREER_IREE6 (RW) */
#define RBA_REG_WKPU_WIREER_IREE6_POS                                      RBA_REG_WKPU_UL(6)
#define RBA_REG_WKPU_WIREER_IREE6_LEN                                      RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIREER_IREE7 (RW) */
#define RBA_REG_WKPU_WIREER_IREE7_POS                                      RBA_REG_WKPU_UL(7)
#define RBA_REG_WKPU_WIREER_IREE7_LEN                                      RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIREER_IREE8 (RW) */
#define RBA_REG_WKPU_WIREER_IREE8_POS                                      RBA_REG_WKPU_UL(8)
#define RBA_REG_WKPU_WIREER_IREE8_LEN                                      RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIREER_IREE9 (RW) */
#define RBA_REG_WKPU_WIREER_IREE9_POS                                      RBA_REG_WKPU_UL(9)
#define RBA_REG_WKPU_WIREER_IREE9_LEN                                      RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIREER_IREE10 (RW) */
#define RBA_REG_WKPU_WIREER_IREE10_POS                                     RBA_REG_WKPU_UL(10)
#define RBA_REG_WKPU_WIREER_IREE10_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIREER_IREE11 (RW) */
#define RBA_REG_WKPU_WIREER_IREE11_POS                                     RBA_REG_WKPU_UL(11)
#define RBA_REG_WKPU_WIREER_IREE11_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIREER_IREE12 (RW) */
#define RBA_REG_WKPU_WIREER_IREE12_POS                                     RBA_REG_WKPU_UL(12)
#define RBA_REG_WKPU_WIREER_IREE12_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIREER_IREE13 (RW) */
#define RBA_REG_WKPU_WIREER_IREE13_POS                                     RBA_REG_WKPU_UL(13)
#define RBA_REG_WKPU_WIREER_IREE13_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIREER_IREE14 (RW) */
#define RBA_REG_WKPU_WIREER_IREE14_POS                                     RBA_REG_WKPU_UL(14)
#define RBA_REG_WKPU_WIREER_IREE14_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIREER_IREE15 (RW) */
#define RBA_REG_WKPU_WIREER_IREE15_POS                                     RBA_REG_WKPU_UL(15)
#define RBA_REG_WKPU_WIREER_IREE15_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIREER_IREE16 (RW) */
#define RBA_REG_WKPU_WIREER_IREE16_POS                                     RBA_REG_WKPU_UL(16)
#define RBA_REG_WKPU_WIREER_IREE16_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIREER_IREE17 (RW) */
#define RBA_REG_WKPU_WIREER_IREE17_POS                                     RBA_REG_WKPU_UL(17)
#define RBA_REG_WKPU_WIREER_IREE17_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIREER_IREE18 (RW) */
#define RBA_REG_WKPU_WIREER_IREE18_POS                                     RBA_REG_WKPU_UL(18)
#define RBA_REG_WKPU_WIREER_IREE18_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIREER_IREE19 (RW) */
#define RBA_REG_WKPU_WIREER_IREE19_POS                                     RBA_REG_WKPU_UL(19)
#define RBA_REG_WKPU_WIREER_IREE19_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIREER_IREE20 (RW) */
#define RBA_REG_WKPU_WIREER_IREE20_POS                                     RBA_REG_WKPU_UL(20)
#define RBA_REG_WKPU_WIREER_IREE20_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIREER_IREE21 (RW) */
#define RBA_REG_WKPU_WIREER_IREE21_POS                                     RBA_REG_WKPU_UL(21)
#define RBA_REG_WKPU_WIREER_IREE21_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIREER_IREE22 (RW) */
#define RBA_REG_WKPU_WIREER_IREE22_POS                                     RBA_REG_WKPU_UL(22)
#define RBA_REG_WKPU_WIREER_IREE22_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIREER_IREE23 (RW) */
#define RBA_REG_WKPU_WIREER_IREE23_POS                                     RBA_REG_WKPU_UL(23)
#define RBA_REG_WKPU_WIREER_IREE23_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIREER_IREE24 (RW) */
#define RBA_REG_WKPU_WIREER_IREE24_POS                                     RBA_REG_WKPU_UL(24)
#define RBA_REG_WKPU_WIREER_IREE24_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIREER_IREE25 (RW) */
#define RBA_REG_WKPU_WIREER_IREE25_POS                                     RBA_REG_WKPU_UL(25)
#define RBA_REG_WKPU_WIREER_IREE25_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIREER_IREE26 (RW) */
#define RBA_REG_WKPU_WIREER_IREE26_POS                                     RBA_REG_WKPU_UL(26)
#define RBA_REG_WKPU_WIREER_IREE26_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIREER_IREE27 (RW) */
#define RBA_REG_WKPU_WIREER_IREE27_POS                                     RBA_REG_WKPU_UL(27)
#define RBA_REG_WKPU_WIREER_IREE27_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIREER_IREE28 (RW) */
#define RBA_REG_WKPU_WIREER_IREE28_POS                                     RBA_REG_WKPU_UL(28)
#define RBA_REG_WKPU_WIREER_IREE28_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIREER_IREE29 (RW) */
#define RBA_REG_WKPU_WIREER_IREE29_POS                                     RBA_REG_WKPU_UL(29)
#define RBA_REG_WKPU_WIREER_IREE29_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIREER_IREE30 (RW) */
#define RBA_REG_WKPU_WIREER_IREE30_POS                                     RBA_REG_WKPU_UL(30)
#define RBA_REG_WKPU_WIREER_IREE30_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIREER_IREE31 (RW) */
#define RBA_REG_WKPU_WIREER_IREE31_POS                                     RBA_REG_WKPU_UL(31)
#define RBA_REG_WKPU_WIREER_IREE31_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFEER_IFEE0 (RW) */
#define RBA_REG_WKPU_WIFEER_IFEE0_POS                                      RBA_REG_WKPU_UL(0)
#define RBA_REG_WKPU_WIFEER_IFEE0_LEN                                      RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFEER_IFEE1 (RW) */
#define RBA_REG_WKPU_WIFEER_IFEE1_POS                                      RBA_REG_WKPU_UL(1)
#define RBA_REG_WKPU_WIFEER_IFEE1_LEN                                      RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFEER_IFEE2 (RW) */
#define RBA_REG_WKPU_WIFEER_IFEE2_POS                                      RBA_REG_WKPU_UL(2)
#define RBA_REG_WKPU_WIFEER_IFEE2_LEN                                      RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFEER_IFEE3 (RW) */
#define RBA_REG_WKPU_WIFEER_IFEE3_POS                                      RBA_REG_WKPU_UL(3)
#define RBA_REG_WKPU_WIFEER_IFEE3_LEN                                      RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFEER_IFEE4 (RW) */
#define RBA_REG_WKPU_WIFEER_IFEE4_POS                                      RBA_REG_WKPU_UL(4)
#define RBA_REG_WKPU_WIFEER_IFEE4_LEN                                      RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFEER_IFEE5 (RW) */
#define RBA_REG_WKPU_WIFEER_IFEE5_POS                                      RBA_REG_WKPU_UL(5)
#define RBA_REG_WKPU_WIFEER_IFEE5_LEN                                      RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFEER_IFEE6 (RW) */
#define RBA_REG_WKPU_WIFEER_IFEE6_POS                                      RBA_REG_WKPU_UL(6)
#define RBA_REG_WKPU_WIFEER_IFEE6_LEN                                      RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFEER_IFEE7 (RW) */
#define RBA_REG_WKPU_WIFEER_IFEE7_POS                                      RBA_REG_WKPU_UL(7)
#define RBA_REG_WKPU_WIFEER_IFEE7_LEN                                      RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFEER_IFEE8 (RW) */
#define RBA_REG_WKPU_WIFEER_IFEE8_POS                                      RBA_REG_WKPU_UL(8)
#define RBA_REG_WKPU_WIFEER_IFEE8_LEN                                      RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFEER_IFEE9 (RW) */
#define RBA_REG_WKPU_WIFEER_IFEE9_POS                                      RBA_REG_WKPU_UL(9)
#define RBA_REG_WKPU_WIFEER_IFEE9_LEN                                      RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFEER_IFEE10 (RW) */
#define RBA_REG_WKPU_WIFEER_IFEE10_POS                                     RBA_REG_WKPU_UL(10)
#define RBA_REG_WKPU_WIFEER_IFEE10_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFEER_IFEE11 (RW) */
#define RBA_REG_WKPU_WIFEER_IFEE11_POS                                     RBA_REG_WKPU_UL(11)
#define RBA_REG_WKPU_WIFEER_IFEE11_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFEER_IFEE12 (RW) */
#define RBA_REG_WKPU_WIFEER_IFEE12_POS                                     RBA_REG_WKPU_UL(12)
#define RBA_REG_WKPU_WIFEER_IFEE12_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFEER_IFEE13 (RW) */
#define RBA_REG_WKPU_WIFEER_IFEE13_POS                                     RBA_REG_WKPU_UL(13)
#define RBA_REG_WKPU_WIFEER_IFEE13_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFEER_IFEE14 (RW) */
#define RBA_REG_WKPU_WIFEER_IFEE14_POS                                     RBA_REG_WKPU_UL(14)
#define RBA_REG_WKPU_WIFEER_IFEE14_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFEER_IFEE15 (RW) */
#define RBA_REG_WKPU_WIFEER_IFEE15_POS                                     RBA_REG_WKPU_UL(15)
#define RBA_REG_WKPU_WIFEER_IFEE15_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFEER_IFEE16 (RW) */
#define RBA_REG_WKPU_WIFEER_IFEE16_POS                                     RBA_REG_WKPU_UL(16)
#define RBA_REG_WKPU_WIFEER_IFEE16_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFEER_IFEE17 (RW) */
#define RBA_REG_WKPU_WIFEER_IFEE17_POS                                     RBA_REG_WKPU_UL(17)
#define RBA_REG_WKPU_WIFEER_IFEE17_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFEER_IFEE18 (RW) */
#define RBA_REG_WKPU_WIFEER_IFEE18_POS                                     RBA_REG_WKPU_UL(18)
#define RBA_REG_WKPU_WIFEER_IFEE18_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFEER_IFEE19 (RW) */
#define RBA_REG_WKPU_WIFEER_IFEE19_POS                                     RBA_REG_WKPU_UL(19)
#define RBA_REG_WKPU_WIFEER_IFEE19_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFEER_IFEE20 (RW) */
#define RBA_REG_WKPU_WIFEER_IFEE20_POS                                     RBA_REG_WKPU_UL(20)
#define RBA_REG_WKPU_WIFEER_IFEE20_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFEER_IFEE21 (RW) */
#define RBA_REG_WKPU_WIFEER_IFEE21_POS                                     RBA_REG_WKPU_UL(21)
#define RBA_REG_WKPU_WIFEER_IFEE21_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFEER_IFEE22 (RW) */
#define RBA_REG_WKPU_WIFEER_IFEE22_POS                                     RBA_REG_WKPU_UL(22)
#define RBA_REG_WKPU_WIFEER_IFEE22_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFEER_IFEE23 (RW) */
#define RBA_REG_WKPU_WIFEER_IFEE23_POS                                     RBA_REG_WKPU_UL(23)
#define RBA_REG_WKPU_WIFEER_IFEE23_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFEER_IFEE24 (RW) */
#define RBA_REG_WKPU_WIFEER_IFEE24_POS                                     RBA_REG_WKPU_UL(24)
#define RBA_REG_WKPU_WIFEER_IFEE24_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFEER_IFEE25 (RW) */
#define RBA_REG_WKPU_WIFEER_IFEE25_POS                                     RBA_REG_WKPU_UL(25)
#define RBA_REG_WKPU_WIFEER_IFEE25_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFEER_IFEE26 (RW) */
#define RBA_REG_WKPU_WIFEER_IFEE26_POS                                     RBA_REG_WKPU_UL(26)
#define RBA_REG_WKPU_WIFEER_IFEE26_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFEER_IFEE27 (RW) */
#define RBA_REG_WKPU_WIFEER_IFEE27_POS                                     RBA_REG_WKPU_UL(27)
#define RBA_REG_WKPU_WIFEER_IFEE27_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFEER_IFEE28 (RW) */
#define RBA_REG_WKPU_WIFEER_IFEE28_POS                                     RBA_REG_WKPU_UL(28)
#define RBA_REG_WKPU_WIFEER_IFEE28_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFEER_IFEE29 (RW) */
#define RBA_REG_WKPU_WIFEER_IFEE29_POS                                     RBA_REG_WKPU_UL(29)
#define RBA_REG_WKPU_WIFEER_IFEE29_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFEER_IFEE30 (RW) */
#define RBA_REG_WKPU_WIFEER_IFEE30_POS                                     RBA_REG_WKPU_UL(30)
#define RBA_REG_WKPU_WIFEER_IFEE30_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFEER_IFEE31 (RW) */
#define RBA_REG_WKPU_WIFEER_IFEE31_POS                                     RBA_REG_WKPU_UL(31)
#define RBA_REG_WKPU_WIFEER_IFEE31_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFER_IFE0 (RW) */
#define RBA_REG_WKPU_WIFER_IFE0_POS                                        RBA_REG_WKPU_UL(0)
#define RBA_REG_WKPU_WIFER_IFE0_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFER_IFE1 (RW) */
#define RBA_REG_WKPU_WIFER_IFE1_POS                                        RBA_REG_WKPU_UL(1)
#define RBA_REG_WKPU_WIFER_IFE1_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFER_IFE2 (RW) */
#define RBA_REG_WKPU_WIFER_IFE2_POS                                        RBA_REG_WKPU_UL(2)
#define RBA_REG_WKPU_WIFER_IFE2_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFER_IFE3 (RW) */
#define RBA_REG_WKPU_WIFER_IFE3_POS                                        RBA_REG_WKPU_UL(3)
#define RBA_REG_WKPU_WIFER_IFE3_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFER_IFE4 (RW) */
#define RBA_REG_WKPU_WIFER_IFE4_POS                                        RBA_REG_WKPU_UL(4)
#define RBA_REG_WKPU_WIFER_IFE4_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFER_IFE5 (RW) */
#define RBA_REG_WKPU_WIFER_IFE5_POS                                        RBA_REG_WKPU_UL(5)
#define RBA_REG_WKPU_WIFER_IFE5_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFER_IFE6 (RW) */
#define RBA_REG_WKPU_WIFER_IFE6_POS                                        RBA_REG_WKPU_UL(6)
#define RBA_REG_WKPU_WIFER_IFE6_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFER_IFE7 (RW) */
#define RBA_REG_WKPU_WIFER_IFE7_POS                                        RBA_REG_WKPU_UL(7)
#define RBA_REG_WKPU_WIFER_IFE7_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFER_IFE8 (RW) */
#define RBA_REG_WKPU_WIFER_IFE8_POS                                        RBA_REG_WKPU_UL(8)
#define RBA_REG_WKPU_WIFER_IFE8_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFER_IFE9 (RW) */
#define RBA_REG_WKPU_WIFER_IFE9_POS                                        RBA_REG_WKPU_UL(9)
#define RBA_REG_WKPU_WIFER_IFE9_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFER_IFE10 (RW) */
#define RBA_REG_WKPU_WIFER_IFE10_POS                                       RBA_REG_WKPU_UL(10)
#define RBA_REG_WKPU_WIFER_IFE10_LEN                                       RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFER_IFE11 (RW) */
#define RBA_REG_WKPU_WIFER_IFE11_POS                                       RBA_REG_WKPU_UL(11)
#define RBA_REG_WKPU_WIFER_IFE11_LEN                                       RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFER_IFE12 (RW) */
#define RBA_REG_WKPU_WIFER_IFE12_POS                                       RBA_REG_WKPU_UL(12)
#define RBA_REG_WKPU_WIFER_IFE12_LEN                                       RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFER_IFE13 (RW) */
#define RBA_REG_WKPU_WIFER_IFE13_POS                                       RBA_REG_WKPU_UL(13)
#define RBA_REG_WKPU_WIFER_IFE13_LEN                                       RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFER_IFE14 (RW) */
#define RBA_REG_WKPU_WIFER_IFE14_POS                                       RBA_REG_WKPU_UL(14)
#define RBA_REG_WKPU_WIFER_IFE14_LEN                                       RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFER_IFE15 (RW) */
#define RBA_REG_WKPU_WIFER_IFE15_POS                                       RBA_REG_WKPU_UL(15)
#define RBA_REG_WKPU_WIFER_IFE15_LEN                                       RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFER_IFE16 (RW) */
#define RBA_REG_WKPU_WIFER_IFE16_POS                                       RBA_REG_WKPU_UL(16)
#define RBA_REG_WKPU_WIFER_IFE16_LEN                                       RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFER_IFE17 (RW) */
#define RBA_REG_WKPU_WIFER_IFE17_POS                                       RBA_REG_WKPU_UL(17)
#define RBA_REG_WKPU_WIFER_IFE17_LEN                                       RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFER_IFE18 (RW) */
#define RBA_REG_WKPU_WIFER_IFE18_POS                                       RBA_REG_WKPU_UL(18)
#define RBA_REG_WKPU_WIFER_IFE18_LEN                                       RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFER_IFE19 (RW) */
#define RBA_REG_WKPU_WIFER_IFE19_POS                                       RBA_REG_WKPU_UL(19)
#define RBA_REG_WKPU_WIFER_IFE19_LEN                                       RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFER_IFE20 (RW) */
#define RBA_REG_WKPU_WIFER_IFE20_POS                                       RBA_REG_WKPU_UL(20)
#define RBA_REG_WKPU_WIFER_IFE20_LEN                                       RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFER_IFE21 (RW) */
#define RBA_REG_WKPU_WIFER_IFE21_POS                                       RBA_REG_WKPU_UL(21)
#define RBA_REG_WKPU_WIFER_IFE21_LEN                                       RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFER_IFE22 (RW) */
#define RBA_REG_WKPU_WIFER_IFE22_POS                                       RBA_REG_WKPU_UL(22)
#define RBA_REG_WKPU_WIFER_IFE22_LEN                                       RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFER_IFE23 (RW) */
#define RBA_REG_WKPU_WIFER_IFE23_POS                                       RBA_REG_WKPU_UL(23)
#define RBA_REG_WKPU_WIFER_IFE23_LEN                                       RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFER_IFE24 (RW) */
#define RBA_REG_WKPU_WIFER_IFE24_POS                                       RBA_REG_WKPU_UL(24)
#define RBA_REG_WKPU_WIFER_IFE24_LEN                                       RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFER_IFE25 (RW) */
#define RBA_REG_WKPU_WIFER_IFE25_POS                                       RBA_REG_WKPU_UL(25)
#define RBA_REG_WKPU_WIFER_IFE25_LEN                                       RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFER_IFE26 (RW) */
#define RBA_REG_WKPU_WIFER_IFE26_POS                                       RBA_REG_WKPU_UL(26)
#define RBA_REG_WKPU_WIFER_IFE26_LEN                                       RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFER_IFE27 (RW) */
#define RBA_REG_WKPU_WIFER_IFE27_POS                                       RBA_REG_WKPU_UL(27)
#define RBA_REG_WKPU_WIFER_IFE27_LEN                                       RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFER_IFE28 (RW) */
#define RBA_REG_WKPU_WIFER_IFE28_POS                                       RBA_REG_WKPU_UL(28)
#define RBA_REG_WKPU_WIFER_IFE28_LEN                                       RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFER_IFE29 (RW) */
#define RBA_REG_WKPU_WIFER_IFE29_POS                                       RBA_REG_WKPU_UL(29)
#define RBA_REG_WKPU_WIFER_IFE29_LEN                                       RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFER_IFE30 (RW) */
#define RBA_REG_WKPU_WIFER_IFE30_POS                                       RBA_REG_WKPU_UL(30)
#define RBA_REG_WKPU_WIFER_IFE30_LEN                                       RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFER_IFE31 (RW) */
#define RBA_REG_WKPU_WIFER_IFE31_POS                                       RBA_REG_WKPU_UL(31)
#define RBA_REG_WKPU_WIFER_IFE31_LEN                                       RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIPUER_IPUE0 (RW) */
#define RBA_REG_WKPU_WIPUER_IPUE0_POS                                      RBA_REG_WKPU_UL(0)
#define RBA_REG_WKPU_WIPUER_IPUE0_LEN                                      RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIPUER_IPUE1 (RW) */
#define RBA_REG_WKPU_WIPUER_IPUE1_POS                                      RBA_REG_WKPU_UL(1)
#define RBA_REG_WKPU_WIPUER_IPUE1_LEN                                      RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIPUER_IPUE2 (RW) */
#define RBA_REG_WKPU_WIPUER_IPUE2_POS                                      RBA_REG_WKPU_UL(2)
#define RBA_REG_WKPU_WIPUER_IPUE2_LEN                                      RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIPUER_IPUE3 (RW) */
#define RBA_REG_WKPU_WIPUER_IPUE3_POS                                      RBA_REG_WKPU_UL(3)
#define RBA_REG_WKPU_WIPUER_IPUE3_LEN                                      RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIPUER_IPUE4 (RW) */
#define RBA_REG_WKPU_WIPUER_IPUE4_POS                                      RBA_REG_WKPU_UL(4)
#define RBA_REG_WKPU_WIPUER_IPUE4_LEN                                      RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIPUER_IPUE5 (RW) */
#define RBA_REG_WKPU_WIPUER_IPUE5_POS                                      RBA_REG_WKPU_UL(5)
#define RBA_REG_WKPU_WIPUER_IPUE5_LEN                                      RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIPUER_IPUE6 (RW) */
#define RBA_REG_WKPU_WIPUER_IPUE6_POS                                      RBA_REG_WKPU_UL(6)
#define RBA_REG_WKPU_WIPUER_IPUE6_LEN                                      RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIPUER_IPUE7 (RW) */
#define RBA_REG_WKPU_WIPUER_IPUE7_POS                                      RBA_REG_WKPU_UL(7)
#define RBA_REG_WKPU_WIPUER_IPUE7_LEN                                      RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIPUER_IPUE8 (RW) */
#define RBA_REG_WKPU_WIPUER_IPUE8_POS                                      RBA_REG_WKPU_UL(8)
#define RBA_REG_WKPU_WIPUER_IPUE8_LEN                                      RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIPUER_IPUE9 (RW) */
#define RBA_REG_WKPU_WIPUER_IPUE9_POS                                      RBA_REG_WKPU_UL(9)
#define RBA_REG_WKPU_WIPUER_IPUE9_LEN                                      RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIPUER_IPUE10 (RW) */
#define RBA_REG_WKPU_WIPUER_IPUE10_POS                                     RBA_REG_WKPU_UL(10)
#define RBA_REG_WKPU_WIPUER_IPUE10_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIPUER_IPUE11 (RW) */
#define RBA_REG_WKPU_WIPUER_IPUE11_POS                                     RBA_REG_WKPU_UL(11)
#define RBA_REG_WKPU_WIPUER_IPUE11_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIPUER_IPUE12 (RW) */
#define RBA_REG_WKPU_WIPUER_IPUE12_POS                                     RBA_REG_WKPU_UL(12)
#define RBA_REG_WKPU_WIPUER_IPUE12_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIPUER_IPUE13 (RW) */
#define RBA_REG_WKPU_WIPUER_IPUE13_POS                                     RBA_REG_WKPU_UL(13)
#define RBA_REG_WKPU_WIPUER_IPUE13_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIPUER_IPUE14 (RW) */
#define RBA_REG_WKPU_WIPUER_IPUE14_POS                                     RBA_REG_WKPU_UL(14)
#define RBA_REG_WKPU_WIPUER_IPUE14_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIPUER_IPUE15 (RW) */
#define RBA_REG_WKPU_WIPUER_IPUE15_POS                                     RBA_REG_WKPU_UL(15)
#define RBA_REG_WKPU_WIPUER_IPUE15_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIPUER_IPUE16 (RW) */
#define RBA_REG_WKPU_WIPUER_IPUE16_POS                                     RBA_REG_WKPU_UL(16)
#define RBA_REG_WKPU_WIPUER_IPUE16_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIPUER_IPUE17 (RW) */
#define RBA_REG_WKPU_WIPUER_IPUE17_POS                                     RBA_REG_WKPU_UL(17)
#define RBA_REG_WKPU_WIPUER_IPUE17_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIPUER_IPUE18 (RW) */
#define RBA_REG_WKPU_WIPUER_IPUE18_POS                                     RBA_REG_WKPU_UL(18)
#define RBA_REG_WKPU_WIPUER_IPUE18_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIPUER_IPUE19 (RW) */
#define RBA_REG_WKPU_WIPUER_IPUE19_POS                                     RBA_REG_WKPU_UL(19)
#define RBA_REG_WKPU_WIPUER_IPUE19_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIPUER_IPUE20 (RW) */
#define RBA_REG_WKPU_WIPUER_IPUE20_POS                                     RBA_REG_WKPU_UL(20)
#define RBA_REG_WKPU_WIPUER_IPUE20_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIPUER_IPUE21 (RW) */
#define RBA_REG_WKPU_WIPUER_IPUE21_POS                                     RBA_REG_WKPU_UL(21)
#define RBA_REG_WKPU_WIPUER_IPUE21_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIPUER_IPUE22 (RW) */
#define RBA_REG_WKPU_WIPUER_IPUE22_POS                                     RBA_REG_WKPU_UL(22)
#define RBA_REG_WKPU_WIPUER_IPUE22_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIPUER_IPUE23 (RW) */
#define RBA_REG_WKPU_WIPUER_IPUE23_POS                                     RBA_REG_WKPU_UL(23)
#define RBA_REG_WKPU_WIPUER_IPUE23_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIPUER_IPUE24 (RW) */
#define RBA_REG_WKPU_WIPUER_IPUE24_POS                                     RBA_REG_WKPU_UL(24)
#define RBA_REG_WKPU_WIPUER_IPUE24_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIPUER_IPUE25 (RW) */
#define RBA_REG_WKPU_WIPUER_IPUE25_POS                                     RBA_REG_WKPU_UL(25)
#define RBA_REG_WKPU_WIPUER_IPUE25_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIPUER_IPUE26 (RW) */
#define RBA_REG_WKPU_WIPUER_IPUE26_POS                                     RBA_REG_WKPU_UL(26)
#define RBA_REG_WKPU_WIPUER_IPUE26_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIPUER_IPUE27 (RW) */
#define RBA_REG_WKPU_WIPUER_IPUE27_POS                                     RBA_REG_WKPU_UL(27)
#define RBA_REG_WKPU_WIPUER_IPUE27_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIPUER_IPUE28 (RW) */
#define RBA_REG_WKPU_WIPUER_IPUE28_POS                                     RBA_REG_WKPU_UL(28)
#define RBA_REG_WKPU_WIPUER_IPUE28_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIPUER_IPUE29 (RW) */
#define RBA_REG_WKPU_WIPUER_IPUE29_POS                                     RBA_REG_WKPU_UL(29)
#define RBA_REG_WKPU_WIPUER_IPUE29_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIPUER_IPUE30 (RW) */
#define RBA_REG_WKPU_WIPUER_IPUE30_POS                                     RBA_REG_WKPU_UL(30)
#define RBA_REG_WKPU_WIPUER_IPUE30_LEN                                     RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIPUER_IPUE31 (RW) */
#define RBA_REG_WKPU_WIPUER_IPUE31_POS                                     RBA_REG_WKPU_UL(31)
#define RBA_REG_WKPU_WIPUER_IPUE31_LEN                                     RBA_REG_WKPU_UL(1)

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
