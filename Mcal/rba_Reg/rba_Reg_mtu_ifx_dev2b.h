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

#ifndef RBA_MTU_IFX_DEV2B_H
#define RBA_MTU_IFX_DEV2B_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_MTU_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module MTU on TC26x
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint16 CONFIG[2];                                       //Configuration Register 0
    volatile uint16 MCONTROL;                                        //MBIST Control Register
    volatile uint16 MSTATUS;                                         //Status Register
    volatile uint16 RANGE;                                           //Range Register, single address mode
    volatile uint16 RESERVED0[1];                                    //reserved space
    volatile uint16 REVID;                                           //Revision ID Register
    volatile uint16 ECCS;                                            //ECC Safety Register
    volatile uint16 ECCD;                                            //Memory ECC Detection Register
    volatile uint16 ETRR[5];                                         // Error Tracking Register 0
    volatile uint16 RESERVED1[66];                                   //reserved space
    volatile uint16 RDBFL[40];                                       //Read Data and Bit Flip Register 0
    volatile uint16 RESERVED2[8];                                    //reserved space
} rba_Reg_MTU_Conf_tst;

typedef  rba_Reg_MTU_Conf_tst Mtu_Conf_Reg_t;

typedef struct
{
    volatile uint32 CLC;                                             //[0xF0060000] : Identification Register
    volatile uint32 RESERVED0[1];                                    //[0xF0060004...0xF0060007] : reserved space
    volatile uint32 ID;                                              //[0xF0060008] : Identification Register
    volatile uint32 RESERVED1[1];                                    //[0xF006000C...0xF006000F] : reserved space
    volatile uint32 MEMTEST[3];                                      //[0xF0060010...0xF0060018] : Memory MBISTEnable Register 0
    volatile uint32 MEMMAP;                                          //[0xF006001C] : Memory Mapping Enable Register
    volatile uint32 RESERVED2[6];                                    //[0xF0060020...0xF0060034] : Reserved Register
    volatile uint32 MEMSTAT[3];                                      //[0xF0060038...0xF0060040] : Memory Status Register 0
    volatile uint32 RESERVED3[45];                                   //[0xF0060044...0xF00600F7] : reserved space
    volatile uint32 ACCEN1;                                          //[0xF00600F8] : Access Enable Register 1
    volatile uint32 ACCEN0;                                          //[0xF00600FC] : Access Enable Register 0
    volatile uint32 RESERVED4[960];                                  //[0xF0060100...0xF0060FFF] : reserved space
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

/* RBA_REG_MTU_CLC_DISR (RW) */
#define RBA_REG_MTU_CLC_DISR_POS                                           RBA_REG_MTU_UL(0)
#define RBA_REG_MTU_CLC_DISR_LEN                                           RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_CLC_DISS (RH) */
#define RBA_REG_MTU_CLC_DISS_POS                                           RBA_REG_MTU_UL(1)
#define RBA_REG_MTU_CLC_DISS_LEN                                           RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_CLC_RESVD (RW) */
#define RBA_REG_MTU_CLC_RESVD_POS                                          RBA_REG_MTU_UL(2)
#define RBA_REG_MTU_CLC_RESVD_LEN                                          RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_CLC_EDIS (RW) */
#define RBA_REG_MTU_CLC_EDIS_POS                                           RBA_REG_MTU_UL(3)
#define RBA_REG_MTU_CLC_EDIS_LEN                                           RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ID_MODREV (R) */
#define RBA_REG_MTU_ID_MODREV_POS                                          RBA_REG_MTU_UL(0)
#define RBA_REG_MTU_ID_MODREV_LEN                                          RBA_REG_MTU_UL(8)

/* RBA_REG_MTU_ID_MODTYPE (R) */
#define RBA_REG_MTU_ID_MODTYPE_POS                                         RBA_REG_MTU_UL(8)
#define RBA_REG_MTU_ID_MODTYPE_LEN                                         RBA_REG_MTU_UL(8)

/* RBA_REG_MTU_ID_MODNUMBER (R) */
#define RBA_REG_MTU_ID_MODNUMBER_POS                                       RBA_REG_MTU_UL(16)
#define RBA_REG_MTU_ID_MODNUMBER_LEN                                       RBA_REG_MTU_UL(16)

/* RBA_REG_MTU_MEMTEST0_CPU2DSEN (RWH) */
#define RBA_REG_MTU_MEMTEST0_CPU2DSEN_POS                                  RBA_REG_MTU_UL(0)
#define RBA_REG_MTU_MEMTEST0_CPU2DSEN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST0_CPU2DTEN (RWH) */
#define RBA_REG_MTU_MEMTEST0_CPU2DTEN_POS                                  RBA_REG_MTU_UL(2)
#define RBA_REG_MTU_MEMTEST0_CPU2DTEN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST0_CPU2PSEN (RWH) */
#define RBA_REG_MTU_MEMTEST0_CPU2PSEN_POS                                  RBA_REG_MTU_UL(3)
#define RBA_REG_MTU_MEMTEST0_CPU2PSEN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST0_CPU2PTEN (RWH) */
#define RBA_REG_MTU_MEMTEST0_CPU2PTEN_POS                                  RBA_REG_MTU_UL(5)
#define RBA_REG_MTU_MEMTEST0_CPU2PTEN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST0_CPU1DSEN (RWH) */
#define RBA_REG_MTU_MEMTEST0_CPU1DSEN_POS                                  RBA_REG_MTU_UL(6)
#define RBA_REG_MTU_MEMTEST0_CPU1DSEN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST0_CPU1DTEN (RWH) */
#define RBA_REG_MTU_MEMTEST0_CPU1DTEN_POS                                  RBA_REG_MTU_UL(8)
#define RBA_REG_MTU_MEMTEST0_CPU1DTEN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST0_CPU1PSEN (RWH) */
#define RBA_REG_MTU_MEMTEST0_CPU1PSEN_POS                                  RBA_REG_MTU_UL(9)
#define RBA_REG_MTU_MEMTEST0_CPU1PSEN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST0_CPU1PTEN (RWH) */
#define RBA_REG_MTU_MEMTEST0_CPU1PTEN_POS                                  RBA_REG_MTU_UL(11)
#define RBA_REG_MTU_MEMTEST0_CPU1PTEN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST0_LMUEN (R) */
#define RBA_REG_MTU_MEMTEST0_LMUEN_POS                                     RBA_REG_MTU_UL(12)
#define RBA_REG_MTU_MEMTEST0_LMUEN_LEN                                     RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST0_MMCDSEN (R) */
#define RBA_REG_MTU_MEMTEST0_MMCDSEN_POS                                   RBA_REG_MTU_UL(13)
#define RBA_REG_MTU_MEMTEST0_MMCDSEN_LEN                                   RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST0_CPU0DSEN (RWH) */
#define RBA_REG_MTU_MEMTEST0_CPU0DSEN_POS                                  RBA_REG_MTU_UL(14)
#define RBA_REG_MTU_MEMTEST0_CPU0DSEN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST0_CPU0PSEN (RWH) */
#define RBA_REG_MTU_MEMTEST0_CPU0PSEN_POS                                  RBA_REG_MTU_UL(16)
#define RBA_REG_MTU_MEMTEST0_CPU0PSEN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST0_CPU0PTEN (RWH) */
#define RBA_REG_MTU_MEMTEST0_CPU0PTEN_POS                                  RBA_REG_MTU_UL(17)
#define RBA_REG_MTU_MEMTEST0_CPU0PTEN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST0_CPU0DTEN (R) */
#define RBA_REG_MTU_MEMTEST0_CPU0DTEN_POS                                  RBA_REG_MTU_UL(19)
#define RBA_REG_MTU_MEMTEST0_CPU0DTEN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST0_CPU1DS2EN (RWH) */
#define RBA_REG_MTU_MEMTEST0_CPU1DS2EN_POS                                 RBA_REG_MTU_UL(20)
#define RBA_REG_MTU_MEMTEST0_CPU1DS2EN_LEN                                 RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST0_CPU2DS2EN (RWH) */
#define RBA_REG_MTU_MEMTEST0_CPU2DS2EN_POS                                 RBA_REG_MTU_UL(21)
#define RBA_REG_MTU_MEMTEST0_CPU2DS2EN_LEN                                 RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST0_ETHEN (RWH) */
#define RBA_REG_MTU_MEMTEST0_ETHEN_POS                                     RBA_REG_MTU_UL(22)
#define RBA_REG_MTU_MEMTEST0_ETHEN_LEN                                     RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST0_FSI0EN (RWH) */
#define RBA_REG_MTU_MEMTEST0_FSI0EN_POS                                    RBA_REG_MTU_UL(26)
#define RBA_REG_MTU_MEMTEST0_FSI0EN_LEN                                    RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST0_CPU0DS2EN (R) */
#define RBA_REG_MTU_MEMTEST0_CPU0DS2EN_POS                                 RBA_REG_MTU_UL(27)
#define RBA_REG_MTU_MEMTEST0_CPU0DS2EN_LEN                                 RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST0_GTMFEN (RWH) */
#define RBA_REG_MTU_MEMTEST0_GTMFEN_POS                                    RBA_REG_MTU_UL(28)
#define RBA_REG_MTU_MEMTEST0_GTMFEN_LEN                                    RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST0_GTMM0EN (RWH) */
#define RBA_REG_MTU_MEMTEST0_GTMM0EN_POS                                   RBA_REG_MTU_UL(29)
#define RBA_REG_MTU_MEMTEST0_GTMM0EN_LEN                                   RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST0_GTMM1EN (RWH) */
#define RBA_REG_MTU_MEMTEST0_GTMM1EN_POS                                   RBA_REG_MTU_UL(30)
#define RBA_REG_MTU_MEMTEST0_GTMM1EN_LEN                                   RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST0_GTM1AEN (RWH) */
#define RBA_REG_MTU_MEMTEST0_GTM1AEN_POS                                   RBA_REG_MTU_UL(31)
#define RBA_REG_MTU_MEMTEST0_GTM1AEN_LEN                                   RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST1_GTM1BEN (RWH) */
#define RBA_REG_MTU_MEMTEST1_GTM1BEN_POS                                   RBA_REG_MTU_UL(0)
#define RBA_REG_MTU_MEMTEST1_GTM1BEN_LEN                                   RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST1_GTM2EN (RWH) */
#define RBA_REG_MTU_MEMTEST1_GTM2EN_POS                                    RBA_REG_MTU_UL(1)
#define RBA_REG_MTU_MEMTEST1_GTM2EN_LEN                                    RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST1_PSI5EN (RWH) */
#define RBA_REG_MTU_MEMTEST1_PSI5EN_POS                                    RBA_REG_MTU_UL(2)
#define RBA_REG_MTU_MEMTEST1_PSI5EN_LEN                                    RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST1_MCAN0EN (RWH) */
#define RBA_REG_MTU_MEMTEST1_MCAN0EN_POS                                   RBA_REG_MTU_UL(4)
#define RBA_REG_MTU_MEMTEST1_MCAN0EN_LEN                                   RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST1_MCAN1EN (R) */
#define RBA_REG_MTU_MEMTEST1_MCAN1EN_POS                                   RBA_REG_MTU_UL(5)
#define RBA_REG_MTU_MEMTEST1_MCAN1EN_LEN                                   RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST1_ERAY0OEN (RWH) */
#define RBA_REG_MTU_MEMTEST1_ERAY0OEN_POS                                  RBA_REG_MTU_UL(6)
#define RBA_REG_MTU_MEMTEST1_ERAY0OEN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST1_ERAY0TEN (RWH) */
#define RBA_REG_MTU_MEMTEST1_ERAY0TEN_POS                                  RBA_REG_MTU_UL(7)
#define RBA_REG_MTU_MEMTEST1_ERAY0TEN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST1_ERAY0MEN (RWH) */
#define RBA_REG_MTU_MEMTEST1_ERAY0MEN_POS                                  RBA_REG_MTU_UL(8)
#define RBA_REG_MTU_MEMTEST1_ERAY0MEN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST1_ERAY1OEN (RWH) */
#define RBA_REG_MTU_MEMTEST1_ERAY1OEN_POS                                  RBA_REG_MTU_UL(9)
#define RBA_REG_MTU_MEMTEST1_ERAY1OEN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST1_ERAY1TEN (RWH) */
#define RBA_REG_MTU_MEMTEST1_ERAY1TEN_POS                                  RBA_REG_MTU_UL(10)
#define RBA_REG_MTU_MEMTEST1_ERAY1TEN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST1_ERAY1MEN (RWH) */
#define RBA_REG_MTU_MEMTEST1_ERAY1MEN_POS                                  RBA_REG_MTU_UL(11)
#define RBA_REG_MTU_MEMTEST1_ERAY1MEN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST1_STBY1EN (R) */
#define RBA_REG_MTU_MEMTEST1_STBY1EN_POS                                   RBA_REG_MTU_UL(12)
#define RBA_REG_MTU_MEMTEST1_STBY1EN_LEN                                   RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST1_MCDSEN (RWH) */
#define RBA_REG_MTU_MEMTEST1_MCDSEN_POS                                    RBA_REG_MTU_UL(13)
#define RBA_REG_MTU_MEMTEST1_MCDSEN_LEN                                    RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST1_EMEML0EN (RWH) */
#define RBA_REG_MTU_MEMTEST1_EMEML0EN_POS                                  RBA_REG_MTU_UL(14)
#define RBA_REG_MTU_MEMTEST1_EMEML0EN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST1_EMEML1EN (RWH) */
#define RBA_REG_MTU_MEMTEST1_EMEML1EN_POS                                  RBA_REG_MTU_UL(15)
#define RBA_REG_MTU_MEMTEST1_EMEML1EN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST1_EMEML2EN (RWH) */
#define RBA_REG_MTU_MEMTEST1_EMEML2EN_POS                                  RBA_REG_MTU_UL(16)
#define RBA_REG_MTU_MEMTEST1_EMEML2EN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST1_EMEML3EN (RWH) */
#define RBA_REG_MTU_MEMTEST1_EMEML3EN_POS                                  RBA_REG_MTU_UL(17)
#define RBA_REG_MTU_MEMTEST1_EMEML3EN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST1_EMEML4EN (RWH) */
#define RBA_REG_MTU_MEMTEST1_EMEML4EN_POS                                  RBA_REG_MTU_UL(18)
#define RBA_REG_MTU_MEMTEST1_EMEML4EN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST1_EMEML5EN (RWH) */
#define RBA_REG_MTU_MEMTEST1_EMEML5EN_POS                                  RBA_REG_MTU_UL(19)
#define RBA_REG_MTU_MEMTEST1_EMEML5EN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST1_EMEML6EN (RWH) */
#define RBA_REG_MTU_MEMTEST1_EMEML6EN_POS                                  RBA_REG_MTU_UL(20)
#define RBA_REG_MTU_MEMTEST1_EMEML6EN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST1_EMEML7EN (RWH) */
#define RBA_REG_MTU_MEMTEST1_EMEML7EN_POS                                  RBA_REG_MTU_UL(21)
#define RBA_REG_MTU_MEMTEST1_EMEML7EN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST1_EMEML8EN (RWH) */
#define RBA_REG_MTU_MEMTEST1_EMEML8EN_POS                                  RBA_REG_MTU_UL(22)
#define RBA_REG_MTU_MEMTEST1_EMEML8EN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST1_EMEML9EN (RWH) */
#define RBA_REG_MTU_MEMTEST1_EMEML9EN_POS                                  RBA_REG_MTU_UL(23)
#define RBA_REG_MTU_MEMTEST1_EMEML9EN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST1_EMEML10EN (RWH) */
#define RBA_REG_MTU_MEMTEST1_EMEML10EN_POS                                 RBA_REG_MTU_UL(24)
#define RBA_REG_MTU_MEMTEST1_EMEML10EN_LEN                                 RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST1_EMEML11EN (RWH) */
#define RBA_REG_MTU_MEMTEST1_EMEML11EN_POS                                 RBA_REG_MTU_UL(25)
#define RBA_REG_MTU_MEMTEST1_EMEML11EN_LEN                                 RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST1_EMEML12EN (RWH) */
#define RBA_REG_MTU_MEMTEST1_EMEML12EN_POS                                 RBA_REG_MTU_UL(26)
#define RBA_REG_MTU_MEMTEST1_EMEML12EN_LEN                                 RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST1_EMEML13EN (RWH) */
#define RBA_REG_MTU_MEMTEST1_EMEML13EN_POS                                 RBA_REG_MTU_UL(27)
#define RBA_REG_MTU_MEMTEST1_EMEML13EN_LEN                                 RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST1_EMEML14EN (RWH) */
#define RBA_REG_MTU_MEMTEST1_EMEML14EN_POS                                 RBA_REG_MTU_UL(28)
#define RBA_REG_MTU_MEMTEST1_EMEML14EN_LEN                                 RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST1_EMEML15EN (RWH) */
#define RBA_REG_MTU_MEMTEST1_EMEML15EN_POS                                 RBA_REG_MTU_UL(29)
#define RBA_REG_MTU_MEMTEST1_EMEML15EN_LEN                                 RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST1_EMEMU0EN (RWH) */
#define RBA_REG_MTU_MEMTEST1_EMEMU0EN_POS                                  RBA_REG_MTU_UL(30)
#define RBA_REG_MTU_MEMTEST1_EMEMU0EN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST1_EMEMU1EN (RWH) */
#define RBA_REG_MTU_MEMTEST1_EMEMU1EN_POS                                  RBA_REG_MTU_UL(31)
#define RBA_REG_MTU_MEMTEST1_EMEMU1EN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST2_EMEMU2EN (RWH) */
#define RBA_REG_MTU_MEMTEST2_EMEMU2EN_POS                                  RBA_REG_MTU_UL(0)
#define RBA_REG_MTU_MEMTEST2_EMEMU2EN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST2_EMEMU3EN (RWH) */
#define RBA_REG_MTU_MEMTEST2_EMEMU3EN_POS                                  RBA_REG_MTU_UL(1)
#define RBA_REG_MTU_MEMTEST2_EMEMU3EN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST2_EMEMU4EN (RWH) */
#define RBA_REG_MTU_MEMTEST2_EMEMU4EN_POS                                  RBA_REG_MTU_UL(2)
#define RBA_REG_MTU_MEMTEST2_EMEMU4EN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST2_EMEMU5EN (RWH) */
#define RBA_REG_MTU_MEMTEST2_EMEMU5EN_POS                                  RBA_REG_MTU_UL(3)
#define RBA_REG_MTU_MEMTEST2_EMEMU5EN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST2_EMEMU6EN (RWH) */
#define RBA_REG_MTU_MEMTEST2_EMEMU6EN_POS                                  RBA_REG_MTU_UL(4)
#define RBA_REG_MTU_MEMTEST2_EMEMU6EN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST2_EMEMU7EN (RWH) */
#define RBA_REG_MTU_MEMTEST2_EMEMU7EN_POS                                  RBA_REG_MTU_UL(5)
#define RBA_REG_MTU_MEMTEST2_EMEMU7EN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST2_EMEMU8EN (RWH) */
#define RBA_REG_MTU_MEMTEST2_EMEMU8EN_POS                                  RBA_REG_MTU_UL(6)
#define RBA_REG_MTU_MEMTEST2_EMEMU8EN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST2_EMEMU9EN (RWH) */
#define RBA_REG_MTU_MEMTEST2_EMEMU9EN_POS                                  RBA_REG_MTU_UL(7)
#define RBA_REG_MTU_MEMTEST2_EMEMU9EN_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST2_EMEMU10EN (RWH) */
#define RBA_REG_MTU_MEMTEST2_EMEMU10EN_POS                                 RBA_REG_MTU_UL(8)
#define RBA_REG_MTU_MEMTEST2_EMEMU10EN_LEN                                 RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST2_EMEMU11EN (RWH) */
#define RBA_REG_MTU_MEMTEST2_EMEMU11EN_POS                                 RBA_REG_MTU_UL(9)
#define RBA_REG_MTU_MEMTEST2_EMEMU11EN_LEN                                 RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST2_EMEMU12EN (RWH) */
#define RBA_REG_MTU_MEMTEST2_EMEMU12EN_POS                                 RBA_REG_MTU_UL(10)
#define RBA_REG_MTU_MEMTEST2_EMEMU12EN_LEN                                 RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST2_EMEMU13EN (RWH) */
#define RBA_REG_MTU_MEMTEST2_EMEMU13EN_POS                                 RBA_REG_MTU_UL(11)
#define RBA_REG_MTU_MEMTEST2_EMEMU13EN_LEN                                 RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST2_EMEMU14EN (RWH) */
#define RBA_REG_MTU_MEMTEST2_EMEMU14EN_POS                                 RBA_REG_MTU_UL(12)
#define RBA_REG_MTU_MEMTEST2_EMEMU14EN_LEN                                 RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST2_EMEMU15EN (RWH) */
#define RBA_REG_MTU_MEMTEST2_EMEMU15EN_POS                                 RBA_REG_MTU_UL(13)
#define RBA_REG_MTU_MEMTEST2_EMEMU15EN_LEN                                 RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST2_CIF0EN (RWH) */
#define RBA_REG_MTU_MEMTEST2_CIF0EN_POS                                    RBA_REG_MTU_UL(14)
#define RBA_REG_MTU_MEMTEST2_CIF0EN_LEN                                    RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST2_DAMEN (R) */
#define RBA_REG_MTU_MEMTEST2_DAMEN_POS                                     RBA_REG_MTU_UL(15)
#define RBA_REG_MTU_MEMTEST2_DAMEN_LEN                                     RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST2_CIF1EN (RWH) */
#define RBA_REG_MTU_MEMTEST2_CIF1EN_POS                                    RBA_REG_MTU_UL(16)
#define RBA_REG_MTU_MEMTEST2_CIF1EN_LEN                                    RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST2_CIF2EN (RWH) */
#define RBA_REG_MTU_MEMTEST2_CIF2EN_POS                                    RBA_REG_MTU_UL(17)
#define RBA_REG_MTU_MEMTEST2_CIF2EN_LEN                                    RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST2_STBY2EN (RWH) */
#define RBA_REG_MTU_MEMTEST2_STBY2EN_POS                                   RBA_REG_MTU_UL(18)
#define RBA_REG_MTU_MEMTEST2_STBY2EN_LEN                                   RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST2_DMAEN (RWH) */
#define RBA_REG_MTU_MEMTEST2_DMAEN_POS                                     RBA_REG_MTU_UL(19)
#define RBA_REG_MTU_MEMTEST2_DMAEN_LEN                                     RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST2_XTM0EN (RWH) */
#define RBA_REG_MTU_MEMTEST2_XTM0EN_POS                                    RBA_REG_MTU_UL(20)
#define RBA_REG_MTU_MEMTEST2_XTM0EN_LEN                                    RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST2_XTM1EN (RWH) */
#define RBA_REG_MTU_MEMTEST2_XTM1EN_POS                                    RBA_REG_MTU_UL(21)
#define RBA_REG_MTU_MEMTEST2_XTM1EN_LEN                                    RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST2_FFT0EN (RWH) */
#define RBA_REG_MTU_MEMTEST2_FFT0EN_POS                                    RBA_REG_MTU_UL(22)
#define RBA_REG_MTU_MEMTEST2_FFT0EN_LEN                                    RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMTEST2_FFT1EN (RWH) */
#define RBA_REG_MTU_MEMTEST2_FFT1EN_POS                                    RBA_REG_MTU_UL(23)
#define RBA_REG_MTU_MEMTEST2_FFT1EN_LEN                                    RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMMAP_CPU2DCMAP (RWH) */
#define RBA_REG_MTU_MEMMAP_CPU2DCMAP_POS                                   RBA_REG_MTU_UL(1)
#define RBA_REG_MTU_MEMMAP_CPU2DCMAP_LEN                                   RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMMAP_CPU2DTMAP (RH) */
#define RBA_REG_MTU_MEMMAP_CPU2DTMAP_POS                                   RBA_REG_MTU_UL(2)
#define RBA_REG_MTU_MEMMAP_CPU2DTMAP_LEN                                   RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMMAP_CPU2PCMAP (RWH) */
#define RBA_REG_MTU_MEMMAP_CPU2PCMAP_POS                                   RBA_REG_MTU_UL(4)
#define RBA_REG_MTU_MEMMAP_CPU2PCMAP_LEN                                   RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMMAP_CPU2PTMAP (RH) */
#define RBA_REG_MTU_MEMMAP_CPU2PTMAP_POS                                   RBA_REG_MTU_UL(5)
#define RBA_REG_MTU_MEMMAP_CPU2PTMAP_LEN                                   RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMMAP_CPU1DCMAP (RWH) */
#define RBA_REG_MTU_MEMMAP_CPU1DCMAP_POS                                   RBA_REG_MTU_UL(7)
#define RBA_REG_MTU_MEMMAP_CPU1DCMAP_LEN                                   RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMMAP_CPU1DTMAP (RH) */
#define RBA_REG_MTU_MEMMAP_CPU1DTMAP_POS                                   RBA_REG_MTU_UL(8)
#define RBA_REG_MTU_MEMMAP_CPU1DTMAP_LEN                                   RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMMAP_CPU1PCMAP (RWH) */
#define RBA_REG_MTU_MEMMAP_CPU1PCMAP_POS                                   RBA_REG_MTU_UL(10)
#define RBA_REG_MTU_MEMMAP_CPU1PCMAP_LEN                                   RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMMAP_CPU1PTMAP (RH) */
#define RBA_REG_MTU_MEMMAP_CPU1PTMAP_POS                                   RBA_REG_MTU_UL(11)
#define RBA_REG_MTU_MEMMAP_CPU1PTMAP_LEN                                   RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMMAP_CPU0PCMAP (RWH) */
#define RBA_REG_MTU_MEMMAP_CPU0PCMAP_POS                                   RBA_REG_MTU_UL(15)
#define RBA_REG_MTU_MEMMAP_CPU0PCMAP_LEN                                   RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMMAP_CPU0PTMAP (RH) */
#define RBA_REG_MTU_MEMMAP_CPU0PTMAP_POS                                   RBA_REG_MTU_UL(17)
#define RBA_REG_MTU_MEMMAP_CPU0PTMAP_LEN                                   RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMMAP_CPU0DCMAP (RWH) */
#define RBA_REG_MTU_MEMMAP_CPU0DCMAP_POS                                   RBA_REG_MTU_UL(18)
#define RBA_REG_MTU_MEMMAP_CPU0DCMAP_LEN                                   RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMMAP_CPU0DTMAP (RH) */
#define RBA_REG_MTU_MEMMAP_CPU0DTMAP_POS                                   RBA_REG_MTU_UL(19)
#define RBA_REG_MTU_MEMMAP_CPU0DTMAP_LEN                                   RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT0_CPU2DSAIU (R) */
#define RBA_REG_MTU_MEMSTAT0_CPU2DSAIU_POS                                 RBA_REG_MTU_UL(0)
#define RBA_REG_MTU_MEMSTAT0_CPU2DSAIU_LEN                                 RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT0_CPU2DTAIU (R) */
#define RBA_REG_MTU_MEMSTAT0_CPU2DTAIU_POS                                 RBA_REG_MTU_UL(2)
#define RBA_REG_MTU_MEMSTAT0_CPU2DTAIU_LEN                                 RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT0_CPU2PSAIU (R) */
#define RBA_REG_MTU_MEMSTAT0_CPU2PSAIU_POS                                 RBA_REG_MTU_UL(3)
#define RBA_REG_MTU_MEMSTAT0_CPU2PSAIU_LEN                                 RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT0_CPU2PTAIU (R) */
#define RBA_REG_MTU_MEMSTAT0_CPU2PTAIU_POS                                 RBA_REG_MTU_UL(5)
#define RBA_REG_MTU_MEMSTAT0_CPU2PTAIU_LEN                                 RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT0_CPU1DSAIU (RH) */
#define RBA_REG_MTU_MEMSTAT0_CPU1DSAIU_POS                                 RBA_REG_MTU_UL(6)
#define RBA_REG_MTU_MEMSTAT0_CPU1DSAIU_LEN                                 RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT0_CPU1DTAIU (RH) */
#define RBA_REG_MTU_MEMSTAT0_CPU1DTAIU_POS                                 RBA_REG_MTU_UL(8)
#define RBA_REG_MTU_MEMSTAT0_CPU1DTAIU_LEN                                 RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT0_CPU1PSAIU (RH) */
#define RBA_REG_MTU_MEMSTAT0_CPU1PSAIU_POS                                 RBA_REG_MTU_UL(9)
#define RBA_REG_MTU_MEMSTAT0_CPU1PSAIU_LEN                                 RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT0_CPU1PTAIU (RH) */
#define RBA_REG_MTU_MEMSTAT0_CPU1PTAIU_POS                                 RBA_REG_MTU_UL(11)
#define RBA_REG_MTU_MEMSTAT0_CPU1PTAIU_LEN                                 RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT0_CPU0DSAIU (R) */
#define RBA_REG_MTU_MEMSTAT0_CPU0DSAIU_POS                                 RBA_REG_MTU_UL(14)
#define RBA_REG_MTU_MEMSTAT0_CPU0DSAIU_LEN                                 RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT0_CPU0PSAIU (RH) */
#define RBA_REG_MTU_MEMSTAT0_CPU0PSAIU_POS                                 RBA_REG_MTU_UL(16)
#define RBA_REG_MTU_MEMSTAT0_CPU0PSAIU_LEN                                 RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT0_CPU0PTAIU (RH) */
#define RBA_REG_MTU_MEMSTAT0_CPU0PTAIU_POS                                 RBA_REG_MTU_UL(17)
#define RBA_REG_MTU_MEMSTAT0_CPU0PTAIU_LEN                                 RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT0_CPU0DTAIU (R) */
#define RBA_REG_MTU_MEMSTAT0_CPU0DTAIU_POS                                 RBA_REG_MTU_UL(19)
#define RBA_REG_MTU_MEMSTAT0_CPU0DTAIU_LEN                                 RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT0_CPU1DS2AIU (R) */
#define RBA_REG_MTU_MEMSTAT0_CPU1DS2AIU_POS                                RBA_REG_MTU_UL(20)
#define RBA_REG_MTU_MEMSTAT0_CPU1DS2AIU_LEN                                RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT0_CPU2DS2AIU (R) */
#define RBA_REG_MTU_MEMSTAT0_CPU2DS2AIU_POS                                RBA_REG_MTU_UL(21)
#define RBA_REG_MTU_MEMSTAT0_CPU2DS2AIU_LEN                                RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT0_HSMCAIU (R) */
#define RBA_REG_MTU_MEMSTAT0_HSMCAIU_POS                                   RBA_REG_MTU_UL(23)
#define RBA_REG_MTU_MEMSTAT0_HSMCAIU_LEN                                   RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT0_HSMTAIU (R) */
#define RBA_REG_MTU_MEMSTAT0_HSMTAIU_POS                                   RBA_REG_MTU_UL(24)
#define RBA_REG_MTU_MEMSTAT0_HSMTAIU_LEN                                   RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT0_HSMRAIU (R) */
#define RBA_REG_MTU_MEMSTAT0_HSMRAIU_POS                                   RBA_REG_MTU_UL(25)
#define RBA_REG_MTU_MEMSTAT0_HSMRAIU_LEN                                   RBA_REG_MTU_UL(1)

/* Compatibility macros */
/* RBA_REG_MTU_MEMSTAT0_HSMXAIU (R) */
#define RBA_REG_MTU_MEMSTAT0_HSMXAIU_POS                                   RBA_REG_MTU_UL(23)
#define RBA_REG_MTU_MEMSTAT0_HSMXAIU_LEN                                   RBA_REG_MTU_UL(3)

/* RBA_REG_MTU_MEMSTAT0_FSI0AIU (RH) */
#define RBA_REG_MTU_MEMSTAT0_FSI0AIU_POS                                   RBA_REG_MTU_UL(26)
#define RBA_REG_MTU_MEMSTAT0_FSI0AIU_LEN                                   RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT0_CPU0DS2AIU (R) */
#define RBA_REG_MTU_MEMSTAT0_CPU0DS2AIU_POS                                RBA_REG_MTU_UL(27)
#define RBA_REG_MTU_MEMSTAT0_CPU0DS2AIU_LEN                                RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MEMSTAT1_RES (R) */
#define RBA_REG_MTU_MEMSTAT1_RES_POS                                       RBA_REG_MTU_UL(0)
#define RBA_REG_MTU_MEMSTAT1_RES_LEN                                       RBA_REG_MTU_UL(32)

/* RBA_REG_MTU_MEMSTAT2_RES (R) */
#define RBA_REG_MTU_MEMSTAT2_RES_POS                                       RBA_REG_MTU_UL(0)
#define RBA_REG_MTU_MEMSTAT2_RES_LEN                                       RBA_REG_MTU_UL(32)

/* RBA_REG_MTU_ACCEN1_RES (R) */
#define RBA_REG_MTU_ACCEN1_RES_POS                                         RBA_REG_MTU_UL(0)
#define RBA_REG_MTU_ACCEN1_RES_LEN                                         RBA_REG_MTU_UL(32)

/* RBA_REG_MTU_ACCEN0_EN0 (RW) */
#define RBA_REG_MTU_ACCEN0_EN0_POS                                         RBA_REG_MTU_UL(0)
#define RBA_REG_MTU_ACCEN0_EN0_LEN                                         RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN1 (RW) */
#define RBA_REG_MTU_ACCEN0_EN1_POS                                         RBA_REG_MTU_UL(1)
#define RBA_REG_MTU_ACCEN0_EN1_LEN                                         RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN2 (RW) */
#define RBA_REG_MTU_ACCEN0_EN2_POS                                         RBA_REG_MTU_UL(2)
#define RBA_REG_MTU_ACCEN0_EN2_LEN                                         RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN3 (RW) */
#define RBA_REG_MTU_ACCEN0_EN3_POS                                         RBA_REG_MTU_UL(3)
#define RBA_REG_MTU_ACCEN0_EN3_LEN                                         RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN4 (RW) */
#define RBA_REG_MTU_ACCEN0_EN4_POS                                         RBA_REG_MTU_UL(4)
#define RBA_REG_MTU_ACCEN0_EN4_LEN                                         RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN5 (RW) */
#define RBA_REG_MTU_ACCEN0_EN5_POS                                         RBA_REG_MTU_UL(5)
#define RBA_REG_MTU_ACCEN0_EN5_LEN                                         RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN6 (RW) */
#define RBA_REG_MTU_ACCEN0_EN6_POS                                         RBA_REG_MTU_UL(6)
#define RBA_REG_MTU_ACCEN0_EN6_LEN                                         RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN7 (RW) */
#define RBA_REG_MTU_ACCEN0_EN7_POS                                         RBA_REG_MTU_UL(7)
#define RBA_REG_MTU_ACCEN0_EN7_LEN                                         RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN8 (RW) */
#define RBA_REG_MTU_ACCEN0_EN8_POS                                         RBA_REG_MTU_UL(8)
#define RBA_REG_MTU_ACCEN0_EN8_LEN                                         RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN9 (RW) */
#define RBA_REG_MTU_ACCEN0_EN9_POS                                         RBA_REG_MTU_UL(9)
#define RBA_REG_MTU_ACCEN0_EN9_LEN                                         RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN10 (RW) */
#define RBA_REG_MTU_ACCEN0_EN10_POS                                        RBA_REG_MTU_UL(10)
#define RBA_REG_MTU_ACCEN0_EN10_LEN                                        RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN11 (RW) */
#define RBA_REG_MTU_ACCEN0_EN11_POS                                        RBA_REG_MTU_UL(11)
#define RBA_REG_MTU_ACCEN0_EN11_LEN                                        RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN12 (RW) */
#define RBA_REG_MTU_ACCEN0_EN12_POS                                        RBA_REG_MTU_UL(12)
#define RBA_REG_MTU_ACCEN0_EN12_LEN                                        RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN13 (RW) */
#define RBA_REG_MTU_ACCEN0_EN13_POS                                        RBA_REG_MTU_UL(13)
#define RBA_REG_MTU_ACCEN0_EN13_LEN                                        RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN14 (RW) */
#define RBA_REG_MTU_ACCEN0_EN14_POS                                        RBA_REG_MTU_UL(14)
#define RBA_REG_MTU_ACCEN0_EN14_LEN                                        RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN15 (RW) */
#define RBA_REG_MTU_ACCEN0_EN15_POS                                        RBA_REG_MTU_UL(15)
#define RBA_REG_MTU_ACCEN0_EN15_LEN                                        RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN16 (RW) */
#define RBA_REG_MTU_ACCEN0_EN16_POS                                        RBA_REG_MTU_UL(16)
#define RBA_REG_MTU_ACCEN0_EN16_LEN                                        RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN17 (RW) */
#define RBA_REG_MTU_ACCEN0_EN17_POS                                        RBA_REG_MTU_UL(17)
#define RBA_REG_MTU_ACCEN0_EN17_LEN                                        RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN18 (RW) */
#define RBA_REG_MTU_ACCEN0_EN18_POS                                        RBA_REG_MTU_UL(18)
#define RBA_REG_MTU_ACCEN0_EN18_LEN                                        RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN19 (RW) */
#define RBA_REG_MTU_ACCEN0_EN19_POS                                        RBA_REG_MTU_UL(19)
#define RBA_REG_MTU_ACCEN0_EN19_LEN                                        RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN20 (RW) */
#define RBA_REG_MTU_ACCEN0_EN20_POS                                        RBA_REG_MTU_UL(20)
#define RBA_REG_MTU_ACCEN0_EN20_LEN                                        RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN21 (RW) */
#define RBA_REG_MTU_ACCEN0_EN21_POS                                        RBA_REG_MTU_UL(21)
#define RBA_REG_MTU_ACCEN0_EN21_LEN                                        RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN22 (RW) */
#define RBA_REG_MTU_ACCEN0_EN22_POS                                        RBA_REG_MTU_UL(22)
#define RBA_REG_MTU_ACCEN0_EN22_LEN                                        RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN23 (RW) */
#define RBA_REG_MTU_ACCEN0_EN23_POS                                        RBA_REG_MTU_UL(23)
#define RBA_REG_MTU_ACCEN0_EN23_LEN                                        RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN24 (RW) */
#define RBA_REG_MTU_ACCEN0_EN24_POS                                        RBA_REG_MTU_UL(24)
#define RBA_REG_MTU_ACCEN0_EN24_LEN                                        RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN25 (RW) */
#define RBA_REG_MTU_ACCEN0_EN25_POS                                        RBA_REG_MTU_UL(25)
#define RBA_REG_MTU_ACCEN0_EN25_LEN                                        RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN26 (RW) */
#define RBA_REG_MTU_ACCEN0_EN26_POS                                        RBA_REG_MTU_UL(26)
#define RBA_REG_MTU_ACCEN0_EN26_LEN                                        RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN27 (RW) */
#define RBA_REG_MTU_ACCEN0_EN27_POS                                        RBA_REG_MTU_UL(27)
#define RBA_REG_MTU_ACCEN0_EN27_LEN                                        RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN28 (RW) */
#define RBA_REG_MTU_ACCEN0_EN28_POS                                        RBA_REG_MTU_UL(28)
#define RBA_REG_MTU_ACCEN0_EN28_LEN                                        RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN29 (RW) */
#define RBA_REG_MTU_ACCEN0_EN29_POS                                        RBA_REG_MTU_UL(29)
#define RBA_REG_MTU_ACCEN0_EN29_LEN                                        RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN30 (RW) */
#define RBA_REG_MTU_ACCEN0_EN30_POS                                        RBA_REG_MTU_UL(30)
#define RBA_REG_MTU_ACCEN0_EN30_LEN                                        RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_ACCEN0_EN31 (RW) */
#define RBA_REG_MTU_ACCEN0_EN31_POS                                        RBA_REG_MTU_UL(31)
#define RBA_REG_MTU_ACCEN0_EN31_LEN                                        RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MC0_CONFIG0_ACCSTYPE (RW) */
#define RBA_REG_MTU_MC0_CONFIG0_ACCSTYPE_POS                               RBA_REG_MTU_UL(0)
#define RBA_REG_MTU_MC0_CONFIG0_ACCSTYPE_LEN                               RBA_REG_MTU_UL(8)

/* RBA_REG_MTU_MC0_CONFIG0_NUMACCS (RW) */
#define RBA_REG_MTU_MC0_CONFIG0_NUMACCS_POS                                RBA_REG_MTU_UL(12)
#define RBA_REG_MTU_MC0_CONFIG0_NUMACCS_LEN                                RBA_REG_MTU_UL(4)

/* RBA_REG_MTU_MCx_CONFIG1_ACCSPAT (RW) */
#define RBA_REG_MTU_MCx_CONFIG1_ACCSPAT_POS                                RBA_REG_MTU_UL(0)
#define RBA_REG_MTU_MCx_CONFIG1_ACCSPAT_LEN                                RBA_REG_MTU_UL(8)

/* RBA_REG_MTU_MCx_CONFIG1_SELFASTB (RW) */
#define RBA_REG_MTU_MCx_CONFIG1_SELFASTB_POS                               RBA_REG_MTU_UL(8)
#define RBA_REG_MTU_MCx_CONFIG1_SELFASTB_LEN                               RBA_REG_MTU_UL(4)

/* RBA_REG_MTU_MCx_CONFIG1_AG_MOD (RW) */
#define RBA_REG_MTU_MCx_CONFIG1_AG_MOD_POS                                 RBA_REG_MTU_UL(12)
#define RBA_REG_MTU_MCx_CONFIG1_AG_MOD_LEN                                 RBA_REG_MTU_UL(4)

/* RBA_REG_MTU_MCx_MCONTROL_START (RW) */
#define RBA_REG_MTU_MCx_MCONTROL_START_POS                                 RBA_REG_MTU_UL(0)
#define RBA_REG_MTU_MCx_MCONTROL_START_LEN                                 RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_MCONTROL_RESUME (RWH) */
#define RBA_REG_MTU_MCx_MCONTROL_RESUME_POS                                RBA_REG_MTU_UL(1)
#define RBA_REG_MTU_MCx_MCONTROL_RESUME_LEN                                RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_MCONTROL_ESTF (RW) */
#define RBA_REG_MTU_MCx_MCONTROL_ESTF_POS                                  RBA_REG_MTU_UL(2)
#define RBA_REG_MTU_MCx_MCONTROL_ESTF_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_MCONTROL_DIR (RW) */
#define RBA_REG_MTU_MCx_MCONTROL_DIR_POS                                   RBA_REG_MTU_UL(3)
#define RBA_REG_MTU_MCx_MCONTROL_DIR_LEN                                   RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_MCONTROL_DINIT (RW) */
#define RBA_REG_MTU_MCx_MCONTROL_DINIT_POS                                 RBA_REG_MTU_UL(4)
#define RBA_REG_MTU_MCx_MCONTROL_DINIT_LEN                                 RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_MCONTROL_RCADR (RW) */
#define RBA_REG_MTU_MCx_MCONTROL_RCADR_POS                                 RBA_REG_MTU_UL(5)
#define RBA_REG_MTU_MCx_MCONTROL_RCADR_LEN                                 RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_MCONTROL_ROWTOG (RW) */
#define RBA_REG_MTU_MCx_MCONTROL_ROWTOG_POS                                RBA_REG_MTU_UL(6)
#define RBA_REG_MTU_MCx_MCONTROL_ROWTOG_LEN                                RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_MCONTROL_BITTOG (RW) */
#define RBA_REG_MTU_MCx_MCONTROL_BITTOG_POS                                RBA_REG_MTU_UL(7)
#define RBA_REG_MTU_MCx_MCONTROL_BITTOG_LEN                                RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_MCONTROL_GP_BASE (RW) */
#define RBA_REG_MTU_MCx_MCONTROL_GP_BASE_POS                               RBA_REG_MTU_UL(8)
#define RBA_REG_MTU_MCx_MCONTROL_GP_BASE_LEN                               RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_MCONTROL_FAILDMP (RW) */
#define RBA_REG_MTU_MCx_MCONTROL_FAILDMP_POS                               RBA_REG_MTU_UL(9)
#define RBA_REG_MTU_MCx_MCONTROL_FAILDMP_LEN                               RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_MCONTROL_RES (R) */
#define RBA_REG_MTU_MCx_MCONTROL_RES_POS                                   RBA_REG_MTU_UL(10)
#define RBA_REG_MTU_MCx_MCONTROL_RES_LEN                                   RBA_REG_MTU_UL(5)

/* RBA_REG_MTU_MCx_MSTATUS_DONE (RH) */
#define RBA_REG_MTU_MCx_MSTATUS_DONE_POS                                   RBA_REG_MTU_UL(0)
#define RBA_REG_MTU_MCx_MSTATUS_DONE_LEN                                   RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_MSTATUS_FAIL (RH) */
#define RBA_REG_MTU_MCx_MSTATUS_FAIL_POS                                   RBA_REG_MTU_UL(1)
#define RBA_REG_MTU_MCx_MSTATUS_FAIL_LEN                                   RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_MSTATUS_FDA (RH) */
#define RBA_REG_MTU_MCx_MSTATUS_FDA_POS                                    RBA_REG_MTU_UL(2)
#define RBA_REG_MTU_MCx_MSTATUS_FDA_LEN                                    RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_MSTATUS_SFAIL (RH) */
#define RBA_REG_MTU_MCx_MSTATUS_SFAIL_POS                                  RBA_REG_MTU_UL(3)
#define RBA_REG_MTU_MCx_MSTATUS_SFAIL_LEN                                  RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_MSTATUS_RES (R) */
#define RBA_REG_MTU_MCx_MSTATUS_RES_POS                                    RBA_REG_MTU_UL(4)
#define RBA_REG_MTU_MCx_MSTATUS_RES_LEN                                    RBA_REG_MTU_UL(12)

/* RBA_REG_MTU_MCx_RANGE_ADDR (RW) */
#define RBA_REG_MTU_MCx_RANGE_ADDR_POS                                     RBA_REG_MTU_UL(0)
#define RBA_REG_MTU_MCx_RANGE_ADDR_LEN                                     RBA_REG_MTU_UL(15)

/* RBA_REG_MTU_MCx_RANGE_RAEN (RW) */
#define RBA_REG_MTU_MCx_RANGE_RAEN_POS                                     RBA_REG_MTU_UL(15)
#define RBA_REG_MTU_MCx_RANGE_RAEN_LEN                                     RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_REVID_REV_ID (R) */
#define RBA_REG_MTU_MCx_REVID_REV_ID_POS                                   RBA_REG_MTU_UL(0)
#define RBA_REG_MTU_MCx_REVID_REV_ID_LEN                                   RBA_REG_MTU_UL(16)

/* RBA_REG_MTU_MCx_ECCS_CENE (RW) */
#define RBA_REG_MTU_MCx_ECCS_CENE_POS                                      RBA_REG_MTU_UL(0)
#define RBA_REG_MTU_MCx_ECCS_CENE_LEN                                      RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_ECCS_UENE (RW) */
#define RBA_REG_MTU_MCx_ECCS_UENE_POS                                      RBA_REG_MTU_UL(1)
#define RBA_REG_MTU_MCx_ECCS_UENE_LEN                                      RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_ECCS_AENE (RW) */
#define RBA_REG_MTU_MCx_ECCS_AENE_POS                                      RBA_REG_MTU_UL(2)
#define RBA_REG_MTU_MCx_ECCS_AENE_LEN                                      RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_ECCS_ECE (RW) */
#define RBA_REG_MTU_MCx_ECCS_ECE_POS                                       RBA_REG_MTU_UL(3)
#define RBA_REG_MTU_MCx_ECCS_ECE_LEN                                       RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_ECCS_TRE (RW) */
#define RBA_REG_MTU_MCx_ECCS_TRE_POS                                       RBA_REG_MTU_UL(4)
#define RBA_REG_MTU_MCx_ECCS_TRE_LEN                                       RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_ECCS_BFLE (RW) */
#define RBA_REG_MTU_MCx_ECCS_BFLE_POS                                      RBA_REG_MTU_UL(5)
#define RBA_REG_MTU_MCx_ECCS_BFLE_LEN                                      RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_ECCS_SFLE (RW) */
#define RBA_REG_MTU_MCx_ECCS_SFLE_POS                                      RBA_REG_MTU_UL(6)
#define RBA_REG_MTU_MCx_ECCS_SFLE_LEN                                      RBA_REG_MTU_UL(2)

/* RBA_REG_MTU_MCx_ECCS_ECCMAP (RW) */
#define RBA_REG_MTU_MCx_ECCS_ECCMAP_POS                                    RBA_REG_MTU_UL(8)
#define RBA_REG_MTU_MCx_ECCS_ECCMAP_LEN                                    RBA_REG_MTU_UL(2)

/* RBA_REG_MTU_MCx_ECCS_TC_WAY_SEL (RW) */
#define RBA_REG_MTU_MCx_ECCS_TC_WAY_SEL_POS                                RBA_REG_MTU_UL(10)
#define RBA_REG_MTU_MCx_ECCS_TC_WAY_SEL_LEN                                RBA_REG_MTU_UL(2)

/* RBA_REG_MTU_MCx_ECCS_RES (R) */
#define RBA_REG_MTU_MCx_ECCS_RES_POS                                       RBA_REG_MTU_UL(12)
#define RBA_REG_MTU_MCx_ECCS_RES_LEN                                       RBA_REG_MTU_UL(4)

/* RBA_REG_MTU_MCx_ECCD_SERR (RWH) */
#define RBA_REG_MTU_MCx_ECCD_SERR_POS                                      RBA_REG_MTU_UL(0)
#define RBA_REG_MTU_MCx_ECCD_SERR_LEN                                      RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_ECCD_CERR (RWH) */
#define RBA_REG_MTU_MCx_ECCD_CERR_POS                                      RBA_REG_MTU_UL(1)
#define RBA_REG_MTU_MCx_ECCD_CERR_LEN                                      RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_ECCD_UERR (RWH) */
#define RBA_REG_MTU_MCx_ECCD_UERR_POS                                      RBA_REG_MTU_UL(2)
#define RBA_REG_MTU_MCx_ECCD_UERR_LEN                                      RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_ECCD_AERR (RWH) */
#define RBA_REG_MTU_MCx_ECCD_AERR_POS                                      RBA_REG_MTU_UL(3)
#define RBA_REG_MTU_MCx_ECCD_AERR_LEN                                      RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_ECCD_TRC (W) */
#define RBA_REG_MTU_MCx_ECCD_TRC_POS                                       RBA_REG_MTU_UL(4)
#define RBA_REG_MTU_MCx_ECCD_TRC_LEN                                       RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_ECCD_VAL (RH) */
#define RBA_REG_MTU_MCx_ECCD_VAL_POS                                       RBA_REG_MTU_UL(5)
#define RBA_REG_MTU_MCx_ECCD_VAL_LEN                                       RBA_REG_MTU_UL(5)

/* RBA_REG_MTU_MCx_ECCD_RES (R) */
#define RBA_REG_MTU_MCx_ECCD_RES_POS                                       RBA_REG_MTU_UL(10)
#define RBA_REG_MTU_MCx_ECCD_RES_LEN                                       RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_ECCD_CENE (RW) */
#define RBA_REG_MTU_MCx_ECCD_CENE_POS                                      RBA_REG_MTU_UL(11)
#define RBA_REG_MTU_MCx_ECCD_CENE_LEN                                      RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_ECCD_UENE (RW) */
#define RBA_REG_MTU_MCx_ECCD_UENE_POS                                      RBA_REG_MTU_UL(12)
#define RBA_REG_MTU_MCx_ECCD_UENE_LEN                                      RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_ECCD_AENE (RW) */
#define RBA_REG_MTU_MCx_ECCD_AENE_POS                                      RBA_REG_MTU_UL(13)
#define RBA_REG_MTU_MCx_ECCD_AENE_LEN                                      RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_ECCD_ECE (RW) */
#define RBA_REG_MTU_MCx_ECCD_ECE_POS                                       RBA_REG_MTU_UL(14)
#define RBA_REG_MTU_MCx_ECCD_ECE_LEN                                       RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_ECCD_EOV (RH) */
#define RBA_REG_MTU_MCx_ECCD_EOV_POS                                       RBA_REG_MTU_UL(15)
#define RBA_REG_MTU_MCx_ECCD_EOV_LEN                                       RBA_REG_MTU_UL(1)

/* RBA_REG_MTU_MCx_ETRRy_ADDR (RH) */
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
