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

#ifndef RBA_MTU_IFX_DEV3_H
#define RBA_MTU_IFX_DEV3_H

#include "rba_Reg_attrb.h"

/*ul suffix in C context */

#define RBA_REG_MTU_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module MTU87 on TC27xA
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint16 CONFIG[2];                                       //[0xF0061000...0xF0061002] : Configuration Register 0
    volatile uint16 MCONTROL;                                        //[0xF0061004] : MBIST Control Register
    volatile uint16 MSTATUS;                                         //[0xF0061006] : Status Register
    volatile uint16 RANGE;                                           //[0xF0061008] : Range Register, single address mode
    volatile uint16 RESERVED0[1];                                    //[0xF006100A...0xF006100B] : reserved space
    volatile uint16 REVID;                                           //[0xF006100C] : Revision ID Register
    volatile uint16 ECCS;                                            //[0xF006100E] : ECC Safety Register
    volatile uint16 ECCD;                                            //[0xF0061010] : Memory ECC Detection Register
    volatile uint16 ETRR[4];                                         //[0xF0061012...0xF0061018] : Error Tracking Register
    volatile uint16 RESERVED1[67];                                   //[0xF006101A...0xF006109F] : reserved space
    volatile uint16 RDBFL[40];                                       //[0xF00610A0...0xF00610EE] : Read Data and Bit Flip Register 0
    volatile uint16 RESERVED2[8];                                    //[0xF00610F0...0xF00610FF] : reserved space
} rba_Reg_MTU_Conf_tst;

typedef  rba_Reg_MTU_Conf_tst Mtu_Conf_Reg_t;

typedef struct
{
    volatile uint32 ID;                                              //[0xF0060008] : Identification Register
    volatile uint32 RESERVED0[1];                                    //[0xF006000C...0xF006000F] : reserved space
    volatile uint32 MEMTEST[3];                                      //[0xF0060010...0xF006001B] : Memory MBIST Enable Register 0
    volatile uint32 RESERVED1[7];                                    //[0xF006001C...0xF0060037] : reserved space
    volatile uint32 MEMSTAT[3];                                      //[0xF0060038...0xF0060043] : Memory Autoinitialize Status Register 0
    volatile uint32 RESERVED2[45];                                   //[0xF0060044...0xF00600F7] : reserved space
    volatile uint32 ACCEN1;                                          //[0xF00600F8] : Access Enable Register 1
    volatile uint32 ACCEN0;                                          //[0xF00600FC] : Access Enable Register 0
    volatile uint32 RESERVED3[960];                                  //[0xF0060100...0xF0060FFF] : reserved space
    rba_Reg_MTU_Conf_tst           MC[88];
} rba_Reg_MTU_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_MTU_tst MTU              RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_MTU_ID_MODREV (r) */
#define RBA_REG_MTU_ID_MODREV_POS                                          RBA_REG_MTU_UL(0)
#define RBA_REG_MTU_ID_MODREV_LEN                                          RBA_REG_MTU_UL(8)

/* RBA_REG_MTU_ID_MODTYPE (r) */
#define RBA_REG_MTU_ID_MODTYPE_POS                                         RBA_REG_MTU_UL(8)
#define RBA_REG_MTU_ID_MODTYPE_LEN                                         RBA_REG_MTU_UL(8)

/* RBA_REG_MTU_ID_MODNUMBER (r) */
#define RBA_REG_MTU_ID_MODNUMBER_POS                                       RBA_REG_MTU_UL(16)
#define RBA_REG_MTU_ID_MODNUMBER_LEN                                       RBA_REG_MTU_UL(16)

/* RBA_REG_MTU_MEMTEST0_CPU2DSEN (rw) */
#define RBA_REG_MTU_MEMTEST0_CPU2DSEN_POS                                  RBA_REG_MTU_UL(0)
#define RBA_REG_MTU_MEMTEST0_CPU2DSEN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST0_CPU2DCEN (rw) */
#define RBA_REG_MTU_MEMTEST0_CPU2DCEN_POS                                  RBA_REG_MTU_UL(1)
#define RBA_REG_MTU_MEMTEST0_CPU2DCEN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST0_CPU2DTEN (rw) */
#define RBA_REG_MTU_MEMTEST0_CPU2DTEN_POS                                  RBA_REG_MTU_UL(2)
#define RBA_REG_MTU_MEMTEST0_CPU2DTEN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST0_CPU2PSEN (rw) */
#define RBA_REG_MTU_MEMTEST0_CPU2PSEN_POS                                  RBA_REG_MTU_UL(3)
#define RBA_REG_MTU_MEMTEST0_CPU2PSEN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST0_CPU2PCEN (rw) */
#define RBA_REG_MTU_MEMTEST0_CPU2PCEN_POS                                  RBA_REG_MTU_UL(4)
#define RBA_REG_MTU_MEMTEST0_CPU2PCEN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST0_CPU2PTEN (rw) */
#define RBA_REG_MTU_MEMTEST0_CPU2PTEN_POS                                  RBA_REG_MTU_UL(5)
#define RBA_REG_MTU_MEMTEST0_CPU2PTEN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST0_CPU1DSEN (rw) */
#define RBA_REG_MTU_MEMTEST0_CPU1DSEN_POS                                  RBA_REG_MTU_UL(6)
#define RBA_REG_MTU_MEMTEST0_CPU1DSEN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST0_CPU1DCEN (rw) */
#define RBA_REG_MTU_MEMTEST0_CPU1DCEN_POS                                  RBA_REG_MTU_UL(7)
#define RBA_REG_MTU_MEMTEST0_CPU1DCEN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST0_CPU1DTEN (rw) */
#define RBA_REG_MTU_MEMTEST0_CPU1DTEN_POS                                  RBA_REG_MTU_UL(8)
#define RBA_REG_MTU_MEMTEST0_CPU1DTEN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST0_CPU1PSEN (rw) */
#define RBA_REG_MTU_MEMTEST0_CPU1PSEN_POS                                  RBA_REG_MTU_UL(9)
#define RBA_REG_MTU_MEMTEST0_CPU1PSEN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST0_CPU1PCEN (rw) */
#define RBA_REG_MTU_MEMTEST0_CPU1PCEN_POS                                  RBA_REG_MTU_UL(10)
#define RBA_REG_MTU_MEMTEST0_CPU1PCEN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST0_CPU1PTEN (rw) */
#define RBA_REG_MTU_MEMTEST0_CPU1PTEN_POS                                  RBA_REG_MTU_UL(11)
#define RBA_REG_MTU_MEMTEST0_CPU1PTEN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST0_RES (rw) */
#define RBA_REG_MTU_MEMTEST0_RES_POS                                       RBA_REG_MTU_UL(12)
#define RBA_REG_MTU_MEMTEST0_RES_LEN                                       RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST0_CPU0DSEN (rw) */
#define RBA_REG_MTU_MEMTEST0_CPU0DSEN_POS                                  RBA_REG_MTU_UL(14)
#define RBA_REG_MTU_MEMTEST0_CPU0DSEN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST0_CPU0PCEN (rw) */
#define RBA_REG_MTU_MEMTEST0_CPU0PCEN_POS                                  RBA_REG_MTU_UL(15)
#define RBA_REG_MTU_MEMTEST0_CPU0PCEN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST0_CPU0PSEN (rw) */
#define RBA_REG_MTU_MEMTEST0_CPU0PSEN_POS                                  RBA_REG_MTU_UL(16)
#define RBA_REG_MTU_MEMTEST0_CPU0PSEN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST0_CPU0PTEN (rw) */
#define RBA_REG_MTU_MEMTEST0_CPU0PTEN_POS                                  RBA_REG_MTU_UL(17)
#define RBA_REG_MTU_MEMTEST0_CPU0PTEN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST0_ETHEN (rw) */
#define RBA_REG_MTU_MEMTEST0_ETHEN_POS                                     RBA_REG_MTU_UL(22)
#define RBA_REG_MTU_MEMTEST0_ETHEN_LEN                                     RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST0_HSMCEN (rw) */
#define RBA_REG_MTU_MEMTEST0_HSMCEN_POS                                    RBA_REG_MTU_UL(23)
#define RBA_REG_MTU_MEMTEST0_HSMCEN_LEN                                    RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST0_HSMTEN (rw) */
#define RBA_REG_MTU_MEMTEST0_HSMTEN_POS                                    RBA_REG_MTU_UL(24)
#define RBA_REG_MTU_MEMTEST0_HSMTEN_LEN                                    RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST0_HSMREN (rw) */
#define RBA_REG_MTU_MEMTEST0_HSMREN_POS                                    RBA_REG_MTU_UL(25)
#define RBA_REG_MTU_MEMTEST0_HSMREN_LEN                                    RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST0_FSI0EN (rw) */
#define RBA_REG_MTU_MEMTEST0_FSI0EN_POS                                    RBA_REG_MTU_UL(26)
#define RBA_REG_MTU_MEMTEST0_FSI0EN_LEN                                    RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST0_GTMFEN (rw) */
#define RBA_REG_MTU_MEMTEST0_GTMFEN_POS                                    RBA_REG_MTU_UL(28)
#define RBA_REG_MTU_MEMTEST0_GTMFEN_LEN                                    RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST0_GTMM0EN (rw) */
#define RBA_REG_MTU_MEMTEST0_GTMM0EN_POS                                   RBA_REG_MTU_UL(29)
#define RBA_REG_MTU_MEMTEST0_GTMM0EN_LEN                                   RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST0_GTMM1EN (rw) */
#define RBA_REG_MTU_MEMTEST0_GTMM1EN_POS                                   RBA_REG_MTU_UL(30)
#define RBA_REG_MTU_MEMTEST0_GTMM1EN_LEN                                   RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST0_GTM1AEN (rw) */
#define RBA_REG_MTU_MEMTEST0_GTM1AEN_POS                                   RBA_REG_MTU_UL(31)
#define RBA_REG_MTU_MEMTEST0_GTM1AEN_LEN                                   RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST1_GTM1BEN (rw) */
#define RBA_REG_MTU_MEMTEST1_GTM1BEN_POS                                   RBA_REG_MTU_UL(0)
#define RBA_REG_MTU_MEMTEST1_GTM1BEN_LEN                                   RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST1_GTM2EN (rw) */
#define RBA_REG_MTU_MEMTEST1_GTM2EN_POS                                    RBA_REG_MTU_UL(1)
#define RBA_REG_MTU_MEMTEST1_GTM2EN_LEN                                    RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST1_PSI5EN (rw) */
#define RBA_REG_MTU_MEMTEST1_PSI5EN_POS                                    RBA_REG_MTU_UL(2)
#define RBA_REG_MTU_MEMTEST1_PSI5EN_LEN                                    RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST1_BMUEN (rw) */
#define RBA_REG_MTU_MEMTEST1_BMUEN_POS                                     RBA_REG_MTU_UL(3)
#define RBA_REG_MTU_MEMTEST1_BMUEN_LEN                                     RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST1_MCAN0EN (rw) */
#define RBA_REG_MTU_MEMTEST1_MCAN0EN_POS                                   RBA_REG_MTU_UL(4)
#define RBA_REG_MTU_MEMTEST1_MCAN0EN_LEN                                   RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST1_RES (rw) */
#define RBA_REG_MTU_MEMTEST1_RES_POS                                       RBA_REG_MTU_UL(5)
#define RBA_REG_MTU_MEMTEST1_RES_LEN                                       RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST1_ERAY0OEN (rw) */
#define RBA_REG_MTU_MEMTEST1_ERAY0OEN_POS                                  RBA_REG_MTU_UL(6)
#define RBA_REG_MTU_MEMTEST1_ERAY0OEN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST1_ERAY0TEN (rw) */
#define RBA_REG_MTU_MEMTEST1_ERAY0TEN_POS                                  RBA_REG_MTU_UL(7)
#define RBA_REG_MTU_MEMTEST1_ERAY0TEN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST1_ERAY0MEN (rw) */
#define RBA_REG_MTU_MEMTEST1_ERAY0MEN_POS                                  RBA_REG_MTU_UL(8)
#define RBA_REG_MTU_MEMTEST1_ERAY0MEN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST1_MCDSEN (rw) */
#define RBA_REG_MTU_MEMTEST1_MCDSEN_POS                                    RBA_REG_MTU_UL(13)
#define RBA_REG_MTU_MEMTEST1_MCDSEN_LEN                                    RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST1_EMEML0EN (rw) */
#define RBA_REG_MTU_MEMTEST1_EMEML0EN_POS                                  RBA_REG_MTU_UL(14)
#define RBA_REG_MTU_MEMTEST1_EMEML0EN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST1_EMEML1EN (rw) */
#define RBA_REG_MTU_MEMTEST1_EMEML1EN_POS                                  RBA_REG_MTU_UL(15)
#define RBA_REG_MTU_MEMTEST1_EMEML1EN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST1_EMEML2EN (rw) */
#define RBA_REG_MTU_MEMTEST1_EMEML2EN_POS                                  RBA_REG_MTU_UL(16)
#define RBA_REG_MTU_MEMTEST1_EMEML2EN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST1_EMEML3EN (rw) */
#define RBA_REG_MTU_MEMTEST1_EMEML3EN_POS                                  RBA_REG_MTU_UL(17)
#define RBA_REG_MTU_MEMTEST1_EMEML3EN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST1_EMEML4EN (rw) */
#define RBA_REG_MTU_MEMTEST1_EMEML4EN_POS                                  RBA_REG_MTU_UL(18)
#define RBA_REG_MTU_MEMTEST1_EMEML4EN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST1_EMEML5EN (rw) */
#define RBA_REG_MTU_MEMTEST1_EMEML5EN_POS                                  RBA_REG_MTU_UL(19)
#define RBA_REG_MTU_MEMTEST1_EMEML5EN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST1_EMEML6EN (rw) */
#define RBA_REG_MTU_MEMTEST1_EMEML6EN_POS                                  RBA_REG_MTU_UL(20)
#define RBA_REG_MTU_MEMTEST1_EMEML6EN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST1_EMEML7EN (rw) */
#define RBA_REG_MTU_MEMTEST1_EMEML7EN_POS                                  RBA_REG_MTU_UL(21)
#define RBA_REG_MTU_MEMTEST1_EMEML7EN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST1_EMEML8EN (rw) */
#define RBA_REG_MTU_MEMTEST1_EMEML8EN_POS                                  RBA_REG_MTU_UL(22)
#define RBA_REG_MTU_MEMTEST1_EMEML8EN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST1_EMEML9EN (rw) */
#define RBA_REG_MTU_MEMTEST1_EMEML9EN_POS                                  RBA_REG_MTU_UL(23)
#define RBA_REG_MTU_MEMTEST1_EMEML9EN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST1_EMEML10EN (rw) */
#define RBA_REG_MTU_MEMTEST1_EMEML10EN_POS                                 RBA_REG_MTU_UL(24)
#define RBA_REG_MTU_MEMTEST1_EMEML10EN_LEN                                 RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST1_EMEML11EN (rw) */
#define RBA_REG_MTU_MEMTEST1_EMEML11EN_POS                                 RBA_REG_MTU_UL(25)
#define RBA_REG_MTU_MEMTEST1_EMEML11EN_LEN                                 RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST1_EMEML12EN (rw) */
#define RBA_REG_MTU_MEMTEST1_EMEML12EN_POS                                 RBA_REG_MTU_UL(26)
#define RBA_REG_MTU_MEMTEST1_EMEML12EN_LEN                                 RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST1_EMEML13EN (rw) */
#define RBA_REG_MTU_MEMTEST1_EMEML13EN_POS                                 RBA_REG_MTU_UL(27)
#define RBA_REG_MTU_MEMTEST1_EMEML13EN_LEN                                 RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST1_EMEML14EN (rw) */
#define RBA_REG_MTU_MEMTEST1_EMEML14EN_POS                                 RBA_REG_MTU_UL(28)
#define RBA_REG_MTU_MEMTEST1_EMEML14EN_LEN                                 RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST1_EMEML15EN (rw) */
#define RBA_REG_MTU_MEMTEST1_EMEML15EN_POS                                 RBA_REG_MTU_UL(29)
#define RBA_REG_MTU_MEMTEST1_EMEML15EN_LEN                                 RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST2_RES (rw) */
#define RBA_REG_MTU_MEMTEST2_RES_POS                                       RBA_REG_MTU_UL(0)
#define RBA_REG_MTU_MEMTEST2_RES_LEN                                       RBA_REG_MTU_UL(14)

/* RBA_REG_MTU_MEMTEST2_CIF0EN (rw) */
#define RBA_REG_MTU_MEMTEST2_CIF0EN_POS                                    RBA_REG_MTU_UL(14)
#define RBA_REG_MTU_MEMTEST2_CIF0EN_LEN                                    RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST2_DAMEN (rw) */
#define RBA_REG_MTU_MEMTEST2_DAMEN_POS                                     RBA_REG_MTU_UL(15)
#define RBA_REG_MTU_MEMTEST2_DAMEN_LEN                                     RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST2_CIF1EN (rw) */
#define RBA_REG_MTU_MEMTEST2_CIF1EN_POS                                    RBA_REG_MTU_UL(16)
#define RBA_REG_MTU_MEMTEST2_CIF1EN_LEN                                    RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST2_CIF2EN (rw) */
#define RBA_REG_MTU_MEMTEST2_CIF2EN_POS                                    RBA_REG_MTU_UL(17)
#define RBA_REG_MTU_MEMTEST2_CIF2EN_LEN                                    RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT0_MEM0AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT0_MEM0AIU_POS                                   RBA_REG_MTU_UL(0)
#define RBA_REG_MTU_MEMSTAT0_MEM0AIU_LEN                                   RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT0_MEM1AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT0_MEM1AIU_POS                                   RBA_REG_MTU_UL(1)
#define RBA_REG_MTU_MEMSTAT0_MEM1AIU_LEN                                   RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT0_MEM2AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT0_MEM2AIU_POS                                   RBA_REG_MTU_UL(2)
#define RBA_REG_MTU_MEMSTAT0_MEM2AIU_LEN                                   RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT0_MEM3AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT0_MEM3AIU_POS                                   RBA_REG_MTU_UL(3)
#define RBA_REG_MTU_MEMSTAT0_MEM3AIU_LEN                                   RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT0_MEM4AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT0_MEM4AIU_POS                                   RBA_REG_MTU_UL(4)
#define RBA_REG_MTU_MEMSTAT0_MEM4AIU_LEN                                   RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT0_MEM5AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT0_MEM5AIU_POS                                   RBA_REG_MTU_UL(5)
#define RBA_REG_MTU_MEMSTAT0_MEM5AIU_LEN                                   RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT0_MEM6AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT0_MEM6AIU_POS                                   RBA_REG_MTU_UL(6)
#define RBA_REG_MTU_MEMSTAT0_MEM6AIU_LEN                                   RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT0_MEM7AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT0_MEM7AIU_POS                                   RBA_REG_MTU_UL(7)
#define RBA_REG_MTU_MEMSTAT0_MEM7AIU_LEN                                   RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT0_MEM8AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT0_MEM8AIU_POS                                   RBA_REG_MTU_UL(8)
#define RBA_REG_MTU_MEMSTAT0_MEM8AIU_LEN                                   RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT0_MEM9AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT0_MEM9AIU_POS                                   RBA_REG_MTU_UL(9)
#define RBA_REG_MTU_MEMSTAT0_MEM9AIU_LEN                                   RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT0_MEM10AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT0_MEM10AIU_POS                                  RBA_REG_MTU_UL(10)
#define RBA_REG_MTU_MEMSTAT0_MEM10AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT0_MEM11AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT0_MEM11AIU_POS                                  RBA_REG_MTU_UL(11)
#define RBA_REG_MTU_MEMSTAT0_MEM11AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT0_MEM12AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT0_MEM12AIU_POS                                  RBA_REG_MTU_UL(12)
#define RBA_REG_MTU_MEMSTAT0_MEM12AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT0_MEM13AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT0_MEM13AIU_POS                                  RBA_REG_MTU_UL(13)
#define RBA_REG_MTU_MEMSTAT0_MEM13AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT0_MEM14AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT0_MEM14AIU_POS                                  RBA_REG_MTU_UL(14)
#define RBA_REG_MTU_MEMSTAT0_MEM14AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT0_MEM15AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT0_MEM15AIU_POS                                  RBA_REG_MTU_UL(15)
#define RBA_REG_MTU_MEMSTAT0_MEM15AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT0_MEM16AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT0_MEM16AIU_POS                                  RBA_REG_MTU_UL(16)
#define RBA_REG_MTU_MEMSTAT0_MEM16AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT0_MEM17AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT0_MEM17AIU_POS                                  RBA_REG_MTU_UL(17)
#define RBA_REG_MTU_MEMSTAT0_MEM17AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT0_MEM18AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT0_MEM18AIU_POS                                  RBA_REG_MTU_UL(18)
#define RBA_REG_MTU_MEMSTAT0_MEM18AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT0_MEM19AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT0_MEM19AIU_POS                                  RBA_REG_MTU_UL(19)
#define RBA_REG_MTU_MEMSTAT0_MEM19AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT0_MEM20AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT0_MEM20AIU_POS                                  RBA_REG_MTU_UL(20)
#define RBA_REG_MTU_MEMSTAT0_MEM20AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT0_MEM21AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT0_MEM21AIU_POS                                  RBA_REG_MTU_UL(21)
#define RBA_REG_MTU_MEMSTAT0_MEM21AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT0_MEM22AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT0_MEM22AIU_POS                                  RBA_REG_MTU_UL(22)
#define RBA_REG_MTU_MEMSTAT0_MEM22AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT0_MEM23AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT0_MEM23AIU_POS                                  RBA_REG_MTU_UL(23)
#define RBA_REG_MTU_MEMSTAT0_MEM23AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT0_MEM24AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT0_MEM24AIU_POS                                  RBA_REG_MTU_UL(24)
#define RBA_REG_MTU_MEMSTAT0_MEM24AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT0_MEM25AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT0_MEM25AIU_POS                                  RBA_REG_MTU_UL(25)
#define RBA_REG_MTU_MEMSTAT0_MEM25AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT0_MEM26AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT0_MEM26AIU_POS                                  RBA_REG_MTU_UL(26)
#define RBA_REG_MTU_MEMSTAT0_MEM26AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT0_MEM27AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT0_MEM27AIU_POS                                  RBA_REG_MTU_UL(27)
#define RBA_REG_MTU_MEMSTAT0_MEM27AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT0_MEM28AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT0_MEM28AIU_POS                                  RBA_REG_MTU_UL(28)
#define RBA_REG_MTU_MEMSTAT0_MEM28AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT0_MEM29AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT0_MEM29AIU_POS                                  RBA_REG_MTU_UL(29)
#define RBA_REG_MTU_MEMSTAT0_MEM29AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT0_MEM30AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT0_MEM30AIU_POS                                  RBA_REG_MTU_UL(30)
#define RBA_REG_MTU_MEMSTAT0_MEM30AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT0_MEM31AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT0_MEM31AIU_POS                                  RBA_REG_MTU_UL(31)
#define RBA_REG_MTU_MEMSTAT0_MEM31AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT1_MEM63AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT1_MEM63AIU_POS                                  RBA_REG_MTU_UL(63)
#define RBA_REG_MTU_MEMSTAT1_MEM63AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT1_MEM62AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT1_MEM62AIU_POS                                  RBA_REG_MTU_UL(62)
#define RBA_REG_MTU_MEMSTAT1_MEM62AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT1_MEM61AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT1_MEM61AIU_POS                                  RBA_REG_MTU_UL(61)
#define RBA_REG_MTU_MEMSTAT1_MEM61AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT1_MEM60AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT1_MEM60AIU_POS                                  RBA_REG_MTU_UL(60)
#define RBA_REG_MTU_MEMSTAT1_MEM60AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT1_MEM59AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT1_MEM59AIU_POS                                  RBA_REG_MTU_UL(59)
#define RBA_REG_MTU_MEMSTAT1_MEM59AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT1_MEM58AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT1_MEM58AIU_POS                                  RBA_REG_MTU_UL(58)
#define RBA_REG_MTU_MEMSTAT1_MEM58AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT1_MEM57AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT1_MEM57AIU_POS                                  RBA_REG_MTU_UL(57)
#define RBA_REG_MTU_MEMSTAT1_MEM57AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT1_MEM56AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT1_MEM56AIU_POS                                  RBA_REG_MTU_UL(56)
#define RBA_REG_MTU_MEMSTAT1_MEM56AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT1_MEM55AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT1_MEM55AIU_POS                                  RBA_REG_MTU_UL(55)
#define RBA_REG_MTU_MEMSTAT1_MEM55AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT1_MEM54AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT1_MEM54AIU_POS                                  RBA_REG_MTU_UL(54)
#define RBA_REG_MTU_MEMSTAT1_MEM54AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT1_MEM53AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT1_MEM53AIU_POS                                  RBA_REG_MTU_UL(53)
#define RBA_REG_MTU_MEMSTAT1_MEM53AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT1_MEM52AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT1_MEM52AIU_POS                                  RBA_REG_MTU_UL(52)
#define RBA_REG_MTU_MEMSTAT1_MEM52AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT1_MEM51AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT1_MEM51AIU_POS                                  RBA_REG_MTU_UL(51)
#define RBA_REG_MTU_MEMSTAT1_MEM51AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT1_MEM50AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT1_MEM50AIU_POS                                  RBA_REG_MTU_UL(50)
#define RBA_REG_MTU_MEMSTAT1_MEM50AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT1_MEM49AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT1_MEM49AIU_POS                                  RBA_REG_MTU_UL(49)
#define RBA_REG_MTU_MEMSTAT1_MEM49AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT1_MEM48AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT1_MEM48AIU_POS                                  RBA_REG_MTU_UL(48)
#define RBA_REG_MTU_MEMSTAT1_MEM48AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT1_MEM47AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT1_MEM47AIU_POS                                  RBA_REG_MTU_UL(47)
#define RBA_REG_MTU_MEMSTAT1_MEM47AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT1_MEM46AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT1_MEM46AIU_POS                                  RBA_REG_MTU_UL(46)
#define RBA_REG_MTU_MEMSTAT1_MEM46AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT1_MEM45AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT1_MEM45AIU_POS                                  RBA_REG_MTU_UL(45)
#define RBA_REG_MTU_MEMSTAT1_MEM45AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT1_MEM44AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT1_MEM44AIU_POS                                  RBA_REG_MTU_UL(44)
#define RBA_REG_MTU_MEMSTAT1_MEM44AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT1_MEM43AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT1_MEM43AIU_POS                                  RBA_REG_MTU_UL(43)
#define RBA_REG_MTU_MEMSTAT1_MEM43AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT1_MEM42AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT1_MEM42AIU_POS                                  RBA_REG_MTU_UL(42)
#define RBA_REG_MTU_MEMSTAT1_MEM42AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT1_MEM41AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT1_MEM41AIU_POS                                  RBA_REG_MTU_UL(41)
#define RBA_REG_MTU_MEMSTAT1_MEM41AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT1_MEM40AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT1_MEM40AIU_POS                                  RBA_REG_MTU_UL(40)
#define RBA_REG_MTU_MEMSTAT1_MEM40AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT1_MEM39AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT1_MEM39AIU_POS                                  RBA_REG_MTU_UL(39)
#define RBA_REG_MTU_MEMSTAT1_MEM39AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT1_MEM38AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT1_MEM38AIU_POS                                  RBA_REG_MTU_UL(38)
#define RBA_REG_MTU_MEMSTAT1_MEM38AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT1_MEM37AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT1_MEM37AIU_POS                                  RBA_REG_MTU_UL(37)
#define RBA_REG_MTU_MEMSTAT1_MEM37AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT1_MEM36AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT1_MEM36AIU_POS                                  RBA_REG_MTU_UL(36)
#define RBA_REG_MTU_MEMSTAT1_MEM36AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT1_MEM35AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT1_MEM35AIU_POS                                  RBA_REG_MTU_UL(35)
#define RBA_REG_MTU_MEMSTAT1_MEM35AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT1_MEM34AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT1_MEM34AIU_POS                                  RBA_REG_MTU_UL(34)
#define RBA_REG_MTU_MEMSTAT1_MEM34AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT1_MEM33AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT1_MEM33AIU_POS                                  RBA_REG_MTU_UL(33)
#define RBA_REG_MTU_MEMSTAT1_MEM33AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT1_MEM32AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT1_MEM32AIU_POS                                  RBA_REG_MTU_UL(32)
#define RBA_REG_MTU_MEMSTAT1_MEM32AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT2_MEM87AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT2_MEM87AIU_POS                                  RBA_REG_MTU_UL(87)
#define RBA_REG_MTU_MEMSTAT2_MEM87AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT2_MEM86AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT2_MEM86AIU_POS                                  RBA_REG_MTU_UL(86)
#define RBA_REG_MTU_MEMSTAT2_MEM86AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT2_MEM85AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT2_MEM85AIU_POS                                  RBA_REG_MTU_UL(85)
#define RBA_REG_MTU_MEMSTAT2_MEM85AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT2_MEM84AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT2_MEM84AIU_POS                                  RBA_REG_MTU_UL(84)
#define RBA_REG_MTU_MEMSTAT2_MEM84AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT2_MEM83AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT2_MEM83AIU_POS                                  RBA_REG_MTU_UL(83)
#define RBA_REG_MTU_MEMSTAT2_MEM83AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT2_MEM82AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT2_MEM82AIU_POS                                  RBA_REG_MTU_UL(82)
#define RBA_REG_MTU_MEMSTAT2_MEM82AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT2_MEM81AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT2_MEM81AIU_POS                                  RBA_REG_MTU_UL(81)
#define RBA_REG_MTU_MEMSTAT2_MEM81AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT2_MEM80AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT2_MEM80AIU_POS                                  RBA_REG_MTU_UL(80)
#define RBA_REG_MTU_MEMSTAT2_MEM80AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT2_MEM79AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT2_MEM79AIU_POS                                  RBA_REG_MTU_UL(79)
#define RBA_REG_MTU_MEMSTAT2_MEM79AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT2_MEM78AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT2_MEM78AIU_POS                                  RBA_REG_MTU_UL(78)
#define RBA_REG_MTU_MEMSTAT2_MEM78AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT2_MEM77AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT2_MEM77AIU_POS                                  RBA_REG_MTU_UL(77)
#define RBA_REG_MTU_MEMSTAT2_MEM77AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT2_MEM76AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT2_MEM76AIU_POS                                  RBA_REG_MTU_UL(76)
#define RBA_REG_MTU_MEMSTAT2_MEM76AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT2_MEM75AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT2_MEM75AIU_POS                                  RBA_REG_MTU_UL(75)
#define RBA_REG_MTU_MEMSTAT2_MEM75AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT2_MEM74AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT2_MEM74AIU_POS                                  RBA_REG_MTU_UL(74)
#define RBA_REG_MTU_MEMSTAT2_MEM74AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT2_MEM73AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT2_MEM73AIU_POS                                  RBA_REG_MTU_UL(73)
#define RBA_REG_MTU_MEMSTAT2_MEM73AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT2_MEM72AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT2_MEM72AIU_POS                                  RBA_REG_MTU_UL(72)
#define RBA_REG_MTU_MEMSTAT2_MEM72AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT2_MEM71AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT2_MEM71AIU_POS                                  RBA_REG_MTU_UL(71)
#define RBA_REG_MTU_MEMSTAT2_MEM71AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT2_MEM70AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT2_MEM70AIU_POS                                  RBA_REG_MTU_UL(70)
#define RBA_REG_MTU_MEMSTAT2_MEM70AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT2_MEM69AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT2_MEM69AIU_POS                                  RBA_REG_MTU_UL(69)
#define RBA_REG_MTU_MEMSTAT2_MEM69AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT2_MEM68AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT2_MEM68AIU_POS                                  RBA_REG_MTU_UL(68)
#define RBA_REG_MTU_MEMSTAT2_MEM68AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT2_MEM67AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT2_MEM67AIU_POS                                  RBA_REG_MTU_UL(67)
#define RBA_REG_MTU_MEMSTAT2_MEM67AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT2_MEM66AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT2_MEM66AIU_POS                                  RBA_REG_MTU_UL(66)
#define RBA_REG_MTU_MEMSTAT2_MEM66AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT2_MEM65AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT2_MEM65AIU_POS                                  RBA_REG_MTU_UL(65)
#define RBA_REG_MTU_MEMSTAT2_MEM65AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT2_MEM64AIU (rwh) */
#define RBA_REG_MTU_MEMSTAT2_MEM64AIU_POS                                  RBA_REG_MTU_UL(64)
#define RBA_REG_MTU_MEMSTAT2_MEM64AIU_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN1_RES (r) */
#define RBA_REG_MTU_ACCEN1_RES_POS                                         RBA_REG_MTU_UL(0)
#define RBA_REG_MTU_ACCEN1_RES_LEN                                         RBA_REG_MTU_UL(32)

/* RBA_REG_MTU_ACCEN0_EN0 (rw) */
#define RBA_REG_MTU_ACCEN0_EN0_POS                                         RBA_REG_MTU_UL(0)
#define RBA_REG_MTU_ACCEN0_EN0_LEN                                         RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN1 (rw) */
#define RBA_REG_MTU_ACCEN0_EN1_POS                                         RBA_REG_MTU_UL(1)
#define RBA_REG_MTU_ACCEN0_EN1_LEN                                         RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN2 (rw) */
#define RBA_REG_MTU_ACCEN0_EN2_POS                                         RBA_REG_MTU_UL(2)
#define RBA_REG_MTU_ACCEN0_EN2_LEN                                         RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN3 (rw) */
#define RBA_REG_MTU_ACCEN0_EN3_POS                                         RBA_REG_MTU_UL(3)
#define RBA_REG_MTU_ACCEN0_EN3_LEN                                         RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN4 (rw) */
#define RBA_REG_MTU_ACCEN0_EN4_POS                                         RBA_REG_MTU_UL(4)
#define RBA_REG_MTU_ACCEN0_EN4_LEN                                         RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN5 (rw) */
#define RBA_REG_MTU_ACCEN0_EN5_POS                                         RBA_REG_MTU_UL(5)
#define RBA_REG_MTU_ACCEN0_EN5_LEN                                         RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN6 (rw) */
#define RBA_REG_MTU_ACCEN0_EN6_POS                                         RBA_REG_MTU_UL(6)
#define RBA_REG_MTU_ACCEN0_EN6_LEN                                         RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN7 (rw) */
#define RBA_REG_MTU_ACCEN0_EN7_POS                                         RBA_REG_MTU_UL(7)
#define RBA_REG_MTU_ACCEN0_EN7_LEN                                         RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN8 (rw) */
#define RBA_REG_MTU_ACCEN0_EN8_POS                                         RBA_REG_MTU_UL(8)
#define RBA_REG_MTU_ACCEN0_EN8_LEN                                         RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN9 (rw) */
#define RBA_REG_MTU_ACCEN0_EN9_POS                                         RBA_REG_MTU_UL(9)
#define RBA_REG_MTU_ACCEN0_EN9_LEN                                         RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN10 (rw) */
#define RBA_REG_MTU_ACCEN0_EN10_POS                                        RBA_REG_MTU_UL(10)
#define RBA_REG_MTU_ACCEN0_EN10_LEN                                        RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN11 (rw) */
#define RBA_REG_MTU_ACCEN0_EN11_POS                                        RBA_REG_MTU_UL(11)
#define RBA_REG_MTU_ACCEN0_EN11_LEN                                        RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN12 (rw) */
#define RBA_REG_MTU_ACCEN0_EN12_POS                                        RBA_REG_MTU_UL(12)
#define RBA_REG_MTU_ACCEN0_EN12_LEN                                        RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN13 (rw) */
#define RBA_REG_MTU_ACCEN0_EN13_POS                                        RBA_REG_MTU_UL(13)
#define RBA_REG_MTU_ACCEN0_EN13_LEN                                        RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN14 (rw) */
#define RBA_REG_MTU_ACCEN0_EN14_POS                                        RBA_REG_MTU_UL(14)
#define RBA_REG_MTU_ACCEN0_EN14_LEN                                        RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN15 (rw) */
#define RBA_REG_MTU_ACCEN0_EN15_POS                                        RBA_REG_MTU_UL(15)
#define RBA_REG_MTU_ACCEN0_EN15_LEN                                        RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN16 (rw) */
#define RBA_REG_MTU_ACCEN0_EN16_POS                                        RBA_REG_MTU_UL(16)
#define RBA_REG_MTU_ACCEN0_EN16_LEN                                        RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN17 (rw) */
#define RBA_REG_MTU_ACCEN0_EN17_POS                                        RBA_REG_MTU_UL(17)
#define RBA_REG_MTU_ACCEN0_EN17_LEN                                        RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN18 (rw) */
#define RBA_REG_MTU_ACCEN0_EN18_POS                                        RBA_REG_MTU_UL(18)
#define RBA_REG_MTU_ACCEN0_EN18_LEN                                        RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN19 (rw) */
#define RBA_REG_MTU_ACCEN0_EN19_POS                                        RBA_REG_MTU_UL(19)
#define RBA_REG_MTU_ACCEN0_EN19_LEN                                        RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN20 (rw) */
#define RBA_REG_MTU_ACCEN0_EN20_POS                                        RBA_REG_MTU_UL(20)
#define RBA_REG_MTU_ACCEN0_EN20_LEN                                        RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN21 (rw) */
#define RBA_REG_MTU_ACCEN0_EN21_POS                                        RBA_REG_MTU_UL(21)
#define RBA_REG_MTU_ACCEN0_EN21_LEN                                        RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN22 (rw) */
#define RBA_REG_MTU_ACCEN0_EN22_POS                                        RBA_REG_MTU_UL(22)
#define RBA_REG_MTU_ACCEN0_EN22_LEN                                        RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN23 (rw) */
#define RBA_REG_MTU_ACCEN0_EN23_POS                                        RBA_REG_MTU_UL(23)
#define RBA_REG_MTU_ACCEN0_EN23_LEN                                        RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN24 (rw) */
#define RBA_REG_MTU_ACCEN0_EN24_POS                                        RBA_REG_MTU_UL(24)
#define RBA_REG_MTU_ACCEN0_EN24_LEN                                        RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN25 (rw) */
#define RBA_REG_MTU_ACCEN0_EN25_POS                                        RBA_REG_MTU_UL(25)
#define RBA_REG_MTU_ACCEN0_EN25_LEN                                        RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN26 (rw) */
#define RBA_REG_MTU_ACCEN0_EN26_POS                                        RBA_REG_MTU_UL(26)
#define RBA_REG_MTU_ACCEN0_EN26_LEN                                        RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN27 (rw) */
#define RBA_REG_MTU_ACCEN0_EN27_POS                                        RBA_REG_MTU_UL(27)
#define RBA_REG_MTU_ACCEN0_EN27_LEN                                        RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN28 (rw) */
#define RBA_REG_MTU_ACCEN0_EN28_POS                                        RBA_REG_MTU_UL(28)
#define RBA_REG_MTU_ACCEN0_EN28_LEN                                        RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN29 (rw) */
#define RBA_REG_MTU_ACCEN0_EN29_POS                                        RBA_REG_MTU_UL(29)
#define RBA_REG_MTU_ACCEN0_EN29_LEN                                        RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN30 (rw) */
#define RBA_REG_MTU_ACCEN0_EN30_POS                                        RBA_REG_MTU_UL(30)
#define RBA_REG_MTU_ACCEN0_EN30_LEN                                        RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN31 (rw) */
#define RBA_REG_MTU_ACCEN0_EN31_POS                                        RBA_REG_MTU_UL(31)
#define RBA_REG_MTU_ACCEN0_EN31_LEN                                        RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_CONFIGy_NUMACCS (rw) */
#define RBA_REG_MTU_MCx_CONFIGy_NUMACCS_POS                                RBA_REG_MTU_UL(12)
#define RBA_REG_MTU_MCx_CONFIGy_NUMACCS_LEN                                RBA_REG_MTU_UL(4)

/* RBA_REG_MTU_MCx_CONFIGy_ACCSTYPE (rw) */
#define RBA_REG_MTU_MCx_CONFIGy_ACCSTYPE_POS                               RBA_REG_MTU_UL(0)
#define RBA_REG_MTU_MCx_CONFIGy_ACCSTYPE_LEN                               RBA_REG_MTU_UL(8)

/* RBA_REG_MTU_MCx_MCONTROL_RAR_ECC (rw) */
#define RBA_REG_MTU_MCx_MCONTROL_RAR_ECC_POS                               RBA_REG_MTU_UL(15)
#define RBA_REG_MTU_MCx_MCONTROL_RAR_ECC_LEN                               RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_MCONTROL_USERED (rw) */
#define RBA_REG_MTU_MCx_MCONTROL_USERED_POS                                RBA_REG_MTU_UL(14)
#define RBA_REG_MTU_MCx_MCONTROL_USERED_LEN                                RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_MCONTROL_LDRED (rw) */
#define RBA_REG_MTU_MCx_MCONTROL_LDRED_POS                                 RBA_REG_MTU_UL(13)
#define RBA_REG_MTU_MCx_MCONTROL_LDRED_LEN                                 RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_MCONTROL_INITRED (rw) */
#define RBA_REG_MTU_MCx_MCONTROL_INITRED_POS                               RBA_REG_MTU_UL(12)
#define RBA_REG_MTU_MCx_MCONTROL_INITRED_LEN                               RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_MCONTROL_RESUME (rw) */
#define RBA_REG_MTU_MCx_MCONTROL_RESUME_POS                                RBA_REG_MTU_UL(11)
#define RBA_REG_MTU_MCx_MCONTROL_RESUME_LEN                                RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_MCONTROL_RSF (rwh) */
#define RBA_REG_MTU_MCx_MCONTROL_RSF_POS                                   RBA_REG_MTU_UL(10)
#define RBA_REG_MTU_MCx_MCONTROL_RSF_LEN                                   RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_MCONTROL_FAILDMP (rw) */
#define RBA_REG_MTU_MCx_MCONTROL_FAILDMP_POS                               RBA_REG_MTU_UL(9)
#define RBA_REG_MTU_MCx_MCONTROL_FAILDMP_LEN                               RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_MCONTROL_GP_BASE (rw) */
#define RBA_REG_MTU_MCx_MCONTROL_GP_BASE_POS                               RBA_REG_MTU_UL(8)
#define RBA_REG_MTU_MCx_MCONTROL_GP_BASE_LEN                               RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_MCONTROL_BITTOG (rw) */
#define RBA_REG_MTU_MCx_MCONTROL_BITTOG_POS                                RBA_REG_MTU_UL(7)
#define RBA_REG_MTU_MCx_MCONTROL_BITTOG_LEN                                RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_MCONTROL_ROWTOG (rw) */
#define RBA_REG_MTU_MCx_MCONTROL_ROWTOG_POS                                RBA_REG_MTU_UL(6)
#define RBA_REG_MTU_MCx_MCONTROL_ROWTOG_LEN                                RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_MCONTROL_RCADR (rw) */
#define RBA_REG_MTU_MCx_MCONTROL_RCADR_POS                                 RBA_REG_MTU_UL(5)
#define RBA_REG_MTU_MCx_MCONTROL_RCADR_LEN                                 RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_MCONTROL_DINIT (rw) */
#define RBA_REG_MTU_MCx_MCONTROL_DINIT_POS                                 RBA_REG_MTU_UL(4)
#define RBA_REG_MTU_MCx_MCONTROL_DINIT_LEN                                 RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_MCONTROL_CHEN (rw) */
#define RBA_REG_MTU_MCx_MCONTROL_CHEN_POS                                  RBA_REG_MTU_UL(3)
#define RBA_REG_MTU_MCx_MCONTROL_CHEN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_MCONTROL_MARS (rw) */
#define RBA_REG_MTU_MCx_MCONTROL_MARS_POS                                  RBA_REG_MTU_UL(2)
#define RBA_REG_MTU_MCx_MCONTROL_MARS_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_MCONTROL_MAREN (rw) */
#define RBA_REG_MTU_MCx_MCONTROL_MAREN_POS                                 RBA_REG_MTU_UL(1)
#define RBA_REG_MTU_MCx_MCONTROL_MAREN_LEN                                 RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_MCONTROL_START (rwh) */
#define RBA_REG_MTU_MCx_MCONTROL_START_POS                                 RBA_REG_MTU_UL(0)
#define RBA_REG_MTU_MCx_MCONTROL_START_LEN                                 RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_MSTATUS_FDA (rwh) */
#define RBA_REG_MTU_MCx_MSTATUS_FDA_POS                                    RBA_REG_MTU_UL(10)
#define RBA_REG_MTU_MCx_MSTATUS_FDA_LEN                                    RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_MSTATUS_MTOF (rh) */
#define RBA_REG_MTU_MCx_MSTATUS_MTOF_POS                                   RBA_REG_MTU_UL(9)
#define RBA_REG_MTU_MCx_MSTATUS_MTOF_LEN                                   RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_MSTATUS_RUPD (rh) */
#define RBA_REG_MTU_MCx_MSTATUS_RUPD_POS                                   RBA_REG_MTU_UL(8)
#define RBA_REG_MTU_MCx_MSTATUS_RUPD_LEN                                   RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_MSTATUS_FAIL_COUNT (rh) */
#define RBA_REG_MTU_MCx_MSTATUS_FAIL_COUNT_POS                             RBA_REG_MTU_UL(2)
#define RBA_REG_MTU_MCx_MSTATUS_FAIL_COUNT_LEN                             RBA_REG_MTU_UL(6)

/* RBA_REG_MTU_MCx_MSTATUS_FAIL (rh) */
#define RBA_REG_MTU_MCx_MSTATUS_FAIL_POS                                   RBA_REG_MTU_UL(1)
#define RBA_REG_MTU_MCx_MSTATUS_FAIL_LEN                                   RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_MSTATUS_DONE (rh) */
#define RBA_REG_MTU_MCx_MSTATUS_DONE_POS                                   RBA_REG_MTU_UL(0)
#define RBA_REG_MTU_MCx_MSTATUS_DONE_LEN                                   RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_RANGE_RAEN (rw) */
#define RBA_REG_MTU_MCx_RANGE_RAEN_POS                                     RBA_REG_MTU_UL(15)
#define RBA_REG_MTU_MCx_RANGE_RAEN_LEN                                     RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_RANGE_ADDR (rw) */
#define RBA_REG_MTU_MCx_RANGE_ADDR_POS                                     RBA_REG_MTU_UL(0)
#define RBA_REG_MTU_MCx_RANGE_ADDR_LEN                                     RBA_REG_MTU_UL(15)

/* RBA_REG_MTU_MCx_REVID_REV_ID (rh) */
#define RBA_REG_MTU_MCx_REVID_REV_ID_POS                                   RBA_REG_MTU_UL(0)
#define RBA_REG_MTU_MCx_REVID_REV_ID_LEN                                   RBA_REG_MTU_UL(16)

/* RBA_REG_MTU_MCx_ECCS_TC_WAY_SEL (rw) */
#define RBA_REG_MTU_MCx_ECCS_TC_WAY_SEL_POS                                RBA_REG_MTU_UL(10)
#define RBA_REG_MTU_MCx_ECCS_TC_WAY_SEL_LEN                                RBA_REG_MTU_UL(2)

/* RBA_REG_MTU_MCx_ECCS_ECCMAP (rw) */
#define RBA_REG_MTU_MCx_ECCS_ECCMAP_POS                                    RBA_REG_MTU_UL(8)
#define RBA_REG_MTU_MCx_ECCS_ECCMAP_LEN                                    RBA_REG_MTU_UL(2)

/* RBA_REG_MTU_MCx_ECCS_SFLE (rw) */
#define RBA_REG_MTU_MCx_ECCS_SFLE_POS                                      RBA_REG_MTU_UL(6)
#define RBA_REG_MTU_MCx_ECCS_SFLE_LEN                                      RBA_REG_MTU_UL(2)

/* RBA_REG_MTU_MCx_ECCS_BFLE (rw) */
#define RBA_REG_MTU_MCx_ECCS_BFLE_POS                                      RBA_REG_MTU_UL(5)
#define RBA_REG_MTU_MCx_ECCS_BFLE_LEN                                      RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_ECCS_TRE (rw) */
#define RBA_REG_MTU_MCx_ECCS_TRE_POS                                       RBA_REG_MTU_UL(4)
#define RBA_REG_MTU_MCx_ECCS_TRE_LEN                                       RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_ECCS_ECE (rw) */
#define RBA_REG_MTU_MCx_ECCS_ECE_POS                                       RBA_REG_MTU_UL(3)
#define RBA_REG_MTU_MCx_ECCS_ECE_LEN                                       RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_ECCS_AENE (rw) */
#define RBA_REG_MTU_MCx_ECCS_AENE_POS                                      RBA_REG_MTU_UL(2)
#define RBA_REG_MTU_MCx_ECCS_AENE_LEN                                      RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_ECCS_UENE (rw) */
#define RBA_REG_MTU_MCx_ECCS_UENE_POS                                      RBA_REG_MTU_UL(1)
#define RBA_REG_MTU_MCx_ECCS_UENE_LEN                                      RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_ECCS_CENE (rw) */
#define RBA_REG_MTU_MCx_ECCS_CENE_POS                                      RBA_REG_MTU_UL(0)
#define RBA_REG_MTU_MCx_ECCS_CENE_LEN                                      RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_ECCD_EOV (rh) */
#define RBA_REG_MTU_MCx_ECCD_EOV_POS                                       RBA_REG_MTU_UL(15)
#define RBA_REG_MTU_MCx_ECCD_EOV_LEN                                       RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_ECCD_VAL (rh) */
#define RBA_REG_MTU_MCx_ECCD_VAL_POS                                       RBA_REG_MTU_UL(5)
#define RBA_REG_MTU_MCx_ECCD_VAL_LEN                                       RBA_REG_MTU_UL(4)

/* RBA_REG_MTU_MCx_ECCD_TRC (rh) */
#define RBA_REG_MTU_MCx_ECCD_TRC_POS                                       RBA_REG_MTU_UL(4)
#define RBA_REG_MTU_MCx_ECCD_TRC_LEN                                       RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_ECCD_AERR (rwh) */
#define RBA_REG_MTU_MCx_ECCD_AERR_POS                                      RBA_REG_MTU_UL(3)
#define RBA_REG_MTU_MCx_ECCD_AERR_LEN                                      RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_ECCD_UERR (rwh) */
#define RBA_REG_MTU_MCx_ECCD_UERR_POS                                      RBA_REG_MTU_UL(2)
#define RBA_REG_MTU_MCx_ECCD_UERR_LEN                                      RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_ECCD_CERR (rwh) */
#define RBA_REG_MTU_MCx_ECCD_CERR_POS                                      RBA_REG_MTU_UL(1)
#define RBA_REG_MTU_MCx_ECCD_CERR_LEN                                      RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_ECCD_SERR (rwh) */
#define RBA_REG_MTU_MCx_ECCD_SERR_POS                                      RBA_REG_MTU_UL(0)
#define RBA_REG_MTU_MCx_ECCD_SERR_LEN                                      RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_ETRRy_ADDR (rh) */
#define RBA_REG_MTU_MCx_ETRRy_ADDR_POS                                     RBA_REG_MTU_UL(0)
#define RBA_REG_MTU_MCx_ETRRy_ADDR_LEN                                     RBA_REG_MTU_UL(13)

/* RBA_REG_MTU_MCx_ETRRy_MBI (RH) */
#define RBA_REG_MTU_MCx_ETRRy_MBI_POS                                      RBA_REG_MTU_UL(13)
#define RBA_REG_MTU_MCx_ETRRy_MBI_LEN                                      RBA_REG_MTU_UL(3)

/* RBA_REG_MTU_MCx_RDBFLy_WDATA (RWH) */
#define RBA_REG_MTU_MCx_RDBFLy_WDATA_POS                                   RBA_REG_MTU_UL(0)
#define RBA_REG_MTU_MCx_RDBFLy_WDATA_LEN                                   RBA_REG_MTU_UL(16)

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
