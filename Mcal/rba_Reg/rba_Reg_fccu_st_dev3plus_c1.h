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

#ifndef RBA_FCCU_ST_DEV3PLUS_C1_H
#define RBA_FCCU_ST_DEV3PLUS_C1_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_FCCU_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module FCCU on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 CTRL;                                            //[0xFBF58000] : Control Register
    volatile uint32 CTRLK;                                           //[0xFBF58004] : CTRL Key Register
    volatile uint32 CFG;                                             //[0xFBF58008] : Configuration Register
    volatile uint32 RESERVED0[4];                                    //[0xFBF5800C...0xFBF5801B] : reserved space
    volatile uint32 RF_CFG[4];                                       //[0xFBF5801C...0xFBF58028] : NF Freeze Status Register
    volatile uint32 RESERVED1[8];                                    //[0xFBF5802C...0xFBF5804B] : reserved space
    volatile uint32 RFS_CFG[8];                                      //[0xFBF5804C...0xFBF58068] : Configuration Register
    volatile uint32 RESERVED2[5];                                    //[0xFBF5806C...0xFBF5807F] : reserved space
    volatile uint32 RF_S[4];                                         //[0xFBF58080...0xFBF5808C] : IRQ Status Register
    volatile uint32 RFK;                                             //[0xFBF58090] : RF Key Register
    volatile uint32 RF_E[4];                                         //[0xFBF58094...0xFBF580A0] : Delta T Register
    volatile uint32 RF_TOE[4];                                       //[0xFBF580A4...0xFBF580B0] : XTMR Register
    volatile uint32 RF_TO;                                           //[0xFBF580B4] : Status Register
    volatile uint32 CFG_TO;                                          //[0xFBF580B8] : CFG Timeout Register
    volatile uint32 EINOUT;                                          //[0xFBF580BC] : IO Control Register
    volatile uint32 STAT;                                            //[0xFBF580C0] : Status Register
    volatile uint32 N2AF_STATUS;                                     //[0xFBF580C4] : NA Freeze Status Register
    volatile uint32 A2FF_STATUS;                                     //[0xFBF580C8] : AF Freeze Status Register
    volatile uint32 N2FF_STATUS;                                     //[0xFBF580CC] : NF Freeze Status Register
    volatile uint32 F2A_STATUS;                                      //[0xFBF580D0] : FA Freeze Status Register
    volatile uint32 RESERVED3[2];                                    //[0xFBF580D4...0xFBF580DB] : reserved space
    volatile uint32 RFF;                                             //[0xFBF580DC] : MCS Register
    volatile uint32 IRQ_STAT;                                        //[0xFBF580E0] : IRQ Status Register
    volatile uint32 IRQ_EN;                                          //[0xFBF580E4] : IRQ Enable Register
    volatile uint32 XTMR;                                            //[0xFBF580E8] : XTMR Register
    volatile uint32 MCS;                                             //[0xFBF580EC] : MCS Register
    volatile uint32 TRANS_LOCK;                                      //[0xFBF580F0] : Transient Lock Register
    volatile uint32 PERMNT_LOCK;                                     //[0xFBF580F4] : Permanent Lock Register
    volatile uint32 DELTA_T;                                         //[0xFBF580F8] : Delta T Register
    volatile uint32 IRQ_ALARM_EN[4];                                 //[0xFBF580FC...0xFBF58108] : IRQ Alarm Enable Register
    volatile uint32 NMI_EN[4];                                       //[0xFBF5810C...0xFBF58118] : NMI Enable Register
    volatile uint32 EOUT_SIG_EN[4];                                  //[0xFBF5811C...0xFBF58124] : EOUT Signaling Enable Register
} rba_Reg_FCCU_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_FCCU_tst FCCU            RBA_REG_ATTR_MEM_BSS_SECTION;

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

 /* Compatibility Macros to map with old register names */

#define NCF_CFG        RF_CFG
#define NCFS_CFG       RFS_CFG
#define NCFS           RF_S
#define NCFK           RFK
#define NCFE           RF_E
#define NCF_TOE        RF_TOE
#define NCF_TO         RF_TO
#define NAFS           N2AF_STATUS
#define AFFS           A2FF_STATUS
#define NFFS           N2FF_STATUS
#define FAFS           F2A_STATUS
#define NCFF           RFF

/* RBA_REG_FCCU_NCF_CFGx_NCFC0 (RW) */
#define RBA_REG_FCCU_NCF_CFGx_NCFC0_POS                                    RBA_REG_FCCU_UL(0)
#define RBA_REG_FCCU_NCF_CFGx_NCFC0_LEN                                    RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_CFGx_NCFC1 (RW) */
#define RBA_REG_FCCU_NCF_CFGx_NCFC1_POS                                    RBA_REG_FCCU_UL(1)
#define RBA_REG_FCCU_NCF_CFGx_NCFC1_LEN                                    RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_CFGx_NCFC2 (RW) */
#define RBA_REG_FCCU_NCF_CFGx_NCFC2_POS                                    RBA_REG_FCCU_UL(2)
#define RBA_REG_FCCU_NCF_CFGx_NCFC2_LEN                                    RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_CFGx_NCFC3 (RW) */
#define RBA_REG_FCCU_NCF_CFGx_NCFC3_POS                                    RBA_REG_FCCU_UL(3)
#define RBA_REG_FCCU_NCF_CFGx_NCFC3_LEN                                    RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_CFGx_NCFC4 (RW) */
#define RBA_REG_FCCU_NCF_CFGx_NCFC4_POS                                    RBA_REG_FCCU_UL(4)
#define RBA_REG_FCCU_NCF_CFGx_NCFC4_LEN                                    RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_CFGx_NCFC5 (RW) */
#define RBA_REG_FCCU_NCF_CFGx_NCFC5_POS                                    RBA_REG_FCCU_UL(5)
#define RBA_REG_FCCU_NCF_CFGx_NCFC5_LEN                                    RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_CFGx_NCFC6 (RW) */
#define RBA_REG_FCCU_NCF_CFGx_NCFC6_POS                                    RBA_REG_FCCU_UL(6)
#define RBA_REG_FCCU_NCF_CFGx_NCFC6_LEN                                    RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_CFGx_NCFC7 (RW) */
#define RBA_REG_FCCU_NCF_CFGx_NCFC7_POS                                    RBA_REG_FCCU_UL(7)
#define RBA_REG_FCCU_NCF_CFGx_NCFC7_LEN                                    RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_CFGx_NCFC8 (RW) */
#define RBA_REG_FCCU_NCF_CFGx_NCFC8_POS                                    RBA_REG_FCCU_UL(8)
#define RBA_REG_FCCU_NCF_CFGx_NCFC8_LEN                                    RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_CFGx_NCFC9 (RW) */
#define RBA_REG_FCCU_NCF_CFGx_NCFC9_POS                                    RBA_REG_FCCU_UL(9)
#define RBA_REG_FCCU_NCF_CFGx_NCFC9_LEN                                    RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_CFGx_NCFC10 (RW) */
#define RBA_REG_FCCU_NCF_CFGx_NCFC10_POS                                   RBA_REG_FCCU_UL(10)
#define RBA_REG_FCCU_NCF_CFGx_NCFC10_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_CFGx_NCFC11 (RW) */
#define RBA_REG_FCCU_NCF_CFGx_NCFC11_POS                                   RBA_REG_FCCU_UL(11)
#define RBA_REG_FCCU_NCF_CFGx_NCFC11_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_CFGx_NCFC12 (RW) */
#define RBA_REG_FCCU_NCF_CFGx_NCFC12_POS                                   RBA_REG_FCCU_UL(12)
#define RBA_REG_FCCU_NCF_CFGx_NCFC12_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_CFGx_NCFC13 (RW) */
#define RBA_REG_FCCU_NCF_CFGx_NCFC13_POS                                   RBA_REG_FCCU_UL(13)
#define RBA_REG_FCCU_NCF_CFGx_NCFC13_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_CFGx_NCFC14 (RW) */
#define RBA_REG_FCCU_NCF_CFGx_NCFC14_POS                                   RBA_REG_FCCU_UL(14)
#define RBA_REG_FCCU_NCF_CFGx_NCFC14_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_CFGx_NCFC15 (RW) */
#define RBA_REG_FCCU_NCF_CFGx_NCFC15_POS                                   RBA_REG_FCCU_UL(15)
#define RBA_REG_FCCU_NCF_CFGx_NCFC15_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_CFGx_NCFC16 (RW) */
#define RBA_REG_FCCU_NCF_CFGx_NCFC16_POS                                   RBA_REG_FCCU_UL(16)
#define RBA_REG_FCCU_NCF_CFGx_NCFC16_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_CFGx_NCFC17 (RW) */
#define RBA_REG_FCCU_NCF_CFGx_NCFC17_POS                                   RBA_REG_FCCU_UL(17)
#define RBA_REG_FCCU_NCF_CFGx_NCFC17_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_CFGx_NCFC18 (RW) */
#define RBA_REG_FCCU_NCF_CFGx_NCFC18_POS                                   RBA_REG_FCCU_UL(18)
#define RBA_REG_FCCU_NCF_CFGx_NCFC18_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_CFGx_NCFC19 (RW) */
#define RBA_REG_FCCU_NCF_CFGx_NCFC19_POS                                   RBA_REG_FCCU_UL(19)
#define RBA_REG_FCCU_NCF_CFGx_NCFC19_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_CFGx_NCFC20 (RW) */
#define RBA_REG_FCCU_NCF_CFGx_NCFC20_POS                                   RBA_REG_FCCU_UL(20)
#define RBA_REG_FCCU_NCF_CFGx_NCFC20_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_CFGx_NCFC21 (RW) */
#define RBA_REG_FCCU_NCF_CFGx_NCFC21_POS                                   RBA_REG_FCCU_UL(21)
#define RBA_REG_FCCU_NCF_CFGx_NCFC21_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_CFGx_NCFC22 (RW) */
#define RBA_REG_FCCU_NCF_CFGx_NCFC22_POS                                   RBA_REG_FCCU_UL(22)
#define RBA_REG_FCCU_NCF_CFGx_NCFC22_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_CFGx_NCFC23 (RW) */
#define RBA_REG_FCCU_NCF_CFGx_NCFC23_POS                                   RBA_REG_FCCU_UL(23)
#define RBA_REG_FCCU_NCF_CFGx_NCFC23_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_CFGx_NCFC24 (RW) */
#define RBA_REG_FCCU_NCF_CFGx_NCFC24_POS                                   RBA_REG_FCCU_UL(24)
#define RBA_REG_FCCU_NCF_CFGx_NCFC24_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_CFGx_NCFC25 (RW) */
#define RBA_REG_FCCU_NCF_CFGx_NCFC25_POS                                   RBA_REG_FCCU_UL(25)
#define RBA_REG_FCCU_NCF_CFGx_NCFC25_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_CFGx_NCFC26 (RW) */
#define RBA_REG_FCCU_NCF_CFGx_NCFC26_POS                                   RBA_REG_FCCU_UL(26)
#define RBA_REG_FCCU_NCF_CFGx_NCFC26_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_CFGx_NCFC27 (RW) */
#define RBA_REG_FCCU_NCF_CFGx_NCFC27_POS                                   RBA_REG_FCCU_UL(27)
#define RBA_REG_FCCU_NCF_CFGx_NCFC27_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_CFGx_NCFC28 (RW) */
#define RBA_REG_FCCU_NCF_CFGx_NCFC28_POS                                   RBA_REG_FCCU_UL(28)
#define RBA_REG_FCCU_NCF_CFGx_NCFC28_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_CFGx_NCFC29 (RW) */
#define RBA_REG_FCCU_NCF_CFGx_NCFC29_POS                                   RBA_REG_FCCU_UL(29)
#define RBA_REG_FCCU_NCF_CFGx_NCFC29_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_CFGx_NCFC30 (RW) */
#define RBA_REG_FCCU_NCF_CFGx_NCFC30_POS                                   RBA_REG_FCCU_UL(30)
#define RBA_REG_FCCU_NCF_CFGx_NCFC30_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_CFGx_NCFC31 (RW) */
#define RBA_REG_FCCU_NCF_CFGx_NCFC31_POS                                   RBA_REG_FCCU_UL(31)
#define RBA_REG_FCCU_NCF_CFGx_NCFC31_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFS_CFGx_NCFSC0 (RW) */
#define RBA_REG_FCCU_NCFS_CFGx_NCFSC0_POS                                  RBA_REG_FCCU_UL(0)
#define RBA_REG_FCCU_NCFS_CFGx_NCFSC0_LEN                                  RBA_REG_FCCU_UL(2)

/* RBA_REG_FCCU_NCFS_CFGx_NCFSC1 (RW) */
#define RBA_REG_FCCU_NCFS_CFGx_NCFSC1_POS                                  RBA_REG_FCCU_UL(2)
#define RBA_REG_FCCU_NCFS_CFGx_NCFSC1_LEN                                  RBA_REG_FCCU_UL(2)

/* RBA_REG_FCCU_NCFS_CFGx_NCFSC2 (RW) */
#define RBA_REG_FCCU_NCFS_CFGx_NCFSC2_POS                                  RBA_REG_FCCU_UL(4)
#define RBA_REG_FCCU_NCFS_CFGx_NCFSC2_LEN                                  RBA_REG_FCCU_UL(2)

/* RBA_REG_FCCU_NCFS_CFGx_NCFSC3 (RW) */
#define RBA_REG_FCCU_NCFS_CFGx_NCFSC3_POS                                  RBA_REG_FCCU_UL(6)
#define RBA_REG_FCCU_NCFS_CFGx_NCFSC3_LEN                                  RBA_REG_FCCU_UL(2)

/* RBA_REG_FCCU_NCFS_CFGx_NCFSC4 (RW) */
#define RBA_REG_FCCU_NCFS_CFGx_NCFSC4_POS                                  RBA_REG_FCCU_UL(8)
#define RBA_REG_FCCU_NCFS_CFGx_NCFSC4_LEN                                  RBA_REG_FCCU_UL(2)

/* RBA_REG_FCCU_NCFS_CFGx_NCFSC5 (RW) */
#define RBA_REG_FCCU_NCFS_CFGx_NCFSC5_POS                                  RBA_REG_FCCU_UL(10)
#define RBA_REG_FCCU_NCFS_CFGx_NCFSC5_LEN                                  RBA_REG_FCCU_UL(2)

/* RBA_REG_FCCU_NCFS_CFGx_NCFSC6 (RW) */
#define RBA_REG_FCCU_NCFS_CFGx_NCFSC6_POS                                  RBA_REG_FCCU_UL(12)
#define RBA_REG_FCCU_NCFS_CFGx_NCFSC6_LEN                                  RBA_REG_FCCU_UL(2)

/* RBA_REG_FCCU_NCFS_CFGx_NCFSC7 (RW) */
#define RBA_REG_FCCU_NCFS_CFGx_NCFSC7_POS                                  RBA_REG_FCCU_UL(14)
#define RBA_REG_FCCU_NCFS_CFGx_NCFSC7_LEN                                  RBA_REG_FCCU_UL(2)

/* RBA_REG_FCCU_NCFS_CFGx_NCFSC8 (RW) */
#define RBA_REG_FCCU_NCFS_CFGx_NCFSC8_POS                                  RBA_REG_FCCU_UL(16)
#define RBA_REG_FCCU_NCFS_CFGx_NCFSC8_LEN                                  RBA_REG_FCCU_UL(2)

/* RBA_REG_FCCU_NCFS_CFGx_NCFSC9 (RW) */
#define RBA_REG_FCCU_NCFS_CFGx_NCFSC9_POS                                  RBA_REG_FCCU_UL(18)
#define RBA_REG_FCCU_NCFS_CFGx_NCFSC9_LEN                                  RBA_REG_FCCU_UL(2)

/* RBA_REG_FCCU_NCFS_CFGx_NCFSC10 (RW) */
#define RBA_REG_FCCU_NCFS_CFGx_NCFSC10_POS                                 RBA_REG_FCCU_UL(20)
#define RBA_REG_FCCU_NCFS_CFGx_NCFSC10_LEN                                 RBA_REG_FCCU_UL(2)

/* RBA_REG_FCCU_NCFS_CFGx_NCFSC11 (RW) */
#define RBA_REG_FCCU_NCFS_CFGx_NCFSC11_POS                                 RBA_REG_FCCU_UL(22)
#define RBA_REG_FCCU_NCFS_CFGx_NCFSC11_LEN                                 RBA_REG_FCCU_UL(2)

/* RBA_REG_FCCU_NCFS_CFGx_NCFSC12 (RW) */
#define RBA_REG_FCCU_NCFS_CFGx_NCFSC12_POS                                 RBA_REG_FCCU_UL(24)
#define RBA_REG_FCCU_NCFS_CFGx_NCFSC12_LEN                                 RBA_REG_FCCU_UL(2)

/* RBA_REG_FCCU_NCFS_CFGx_NCFSC13 (RW) */
#define RBA_REG_FCCU_NCFS_CFGx_NCFSC13_POS                                 RBA_REG_FCCU_UL(26)
#define RBA_REG_FCCU_NCFS_CFGx_NCFSC13_LEN                                 RBA_REG_FCCU_UL(2)

/* RBA_REG_FCCU_NCFS_CFGx_NCFSC14 (RW) */
#define RBA_REG_FCCU_NCFS_CFGx_NCFSC14_POS                                 RBA_REG_FCCU_UL(28)
#define RBA_REG_FCCU_NCFS_CFGx_NCFSC14_LEN                                 RBA_REG_FCCU_UL(2)

/* RBA_REG_FCCU_NCFS_CFGx_NCFSC15 (RW) */
#define RBA_REG_FCCU_NCFS_CFGx_NCFSC15_POS                                 RBA_REG_FCCU_UL(30)
#define RBA_REG_FCCU_NCFS_CFGx_NCFSC15_LEN                                 RBA_REG_FCCU_UL(2)

/* RBA_REG_FCCU_NCFSx_NCFS0 (RW) */
#define RBA_REG_FCCU_NCFSx_NCFS0_POS                                       RBA_REG_FCCU_UL(0)
#define RBA_REG_FCCU_NCFSx_NCFS0_LEN                                       RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFSx_NCFS1 (RW) */
#define RBA_REG_FCCU_NCFSx_NCFS1_POS                                       RBA_REG_FCCU_UL(1)
#define RBA_REG_FCCU_NCFSx_NCFS1_LEN                                       RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFSx_NCFS2 (RW) */
#define RBA_REG_FCCU_NCFSx_NCFS2_POS                                       RBA_REG_FCCU_UL(2)
#define RBA_REG_FCCU_NCFSx_NCFS2_LEN                                       RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFSx_NCFS3 (RW) */
#define RBA_REG_FCCU_NCFSx_NCFS3_POS                                       RBA_REG_FCCU_UL(3)
#define RBA_REG_FCCU_NCFSx_NCFS3_LEN                                       RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFSx_NCFS4 (RW) */
#define RBA_REG_FCCU_NCFSx_NCFS4_POS                                       RBA_REG_FCCU_UL(4)
#define RBA_REG_FCCU_NCFSx_NCFS4_LEN                                       RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFSx_NCFS5 (RW) */
#define RBA_REG_FCCU_NCFSx_NCFS5_POS                                       RBA_REG_FCCU_UL(5)
#define RBA_REG_FCCU_NCFSx_NCFS5_LEN                                       RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFSx_NCFS6 (RW) */
#define RBA_REG_FCCU_NCFSx_NCFS6_POS                                       RBA_REG_FCCU_UL(6)
#define RBA_REG_FCCU_NCFSx_NCFS6_LEN                                       RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFSx_NCFS7 (RW) */
#define RBA_REG_FCCU_NCFSx_NCFS7_POS                                       RBA_REG_FCCU_UL(7)
#define RBA_REG_FCCU_NCFSx_NCFS7_LEN                                       RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFSx_NCFS8 (RW) */
#define RBA_REG_FCCU_NCFSx_NCFS8_POS                                       RBA_REG_FCCU_UL(8)
#define RBA_REG_FCCU_NCFSx_NCFS8_LEN                                       RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFSx_NCFS9 (RW) */
#define RBA_REG_FCCU_NCFSx_NCFS9_POS                                       RBA_REG_FCCU_UL(9)
#define RBA_REG_FCCU_NCFSx_NCFS9_LEN                                       RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFSx_NCFS10 (RW) */
#define RBA_REG_FCCU_NCFSx_NCFS10_POS                                      RBA_REG_FCCU_UL(10)
#define RBA_REG_FCCU_NCFSx_NCFS10_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFSx_NCFS11 (RW) */
#define RBA_REG_FCCU_NCFSx_NCFS11_POS                                      RBA_REG_FCCU_UL(11)
#define RBA_REG_FCCU_NCFSx_NCFS11_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFSx_NCFS12 (RW) */
#define RBA_REG_FCCU_NCFSx_NCFS12_POS                                      RBA_REG_FCCU_UL(12)
#define RBA_REG_FCCU_NCFSx_NCFS12_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFSx_NCFS13 (RW) */
#define RBA_REG_FCCU_NCFSx_NCFS13_POS                                      RBA_REG_FCCU_UL(13)
#define RBA_REG_FCCU_NCFSx_NCFS13_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFSx_NCFS14 (RW) */
#define RBA_REG_FCCU_NCFSx_NCFS14_POS                                      RBA_REG_FCCU_UL(14)
#define RBA_REG_FCCU_NCFSx_NCFS14_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFSx_NCFS15 (RW) */
#define RBA_REG_FCCU_NCFSx_NCFS15_POS                                      RBA_REG_FCCU_UL(15)
#define RBA_REG_FCCU_NCFSx_NCFS15_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFSx_NCFS16 (RW) */
#define RBA_REG_FCCU_NCFSx_NCFS16_POS                                      RBA_REG_FCCU_UL(16)
#define RBA_REG_FCCU_NCFSx_NCFS16_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFSx_NCFS17 (RW) */
#define RBA_REG_FCCU_NCFSx_NCFS17_POS                                      RBA_REG_FCCU_UL(17)
#define RBA_REG_FCCU_NCFSx_NCFS17_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFSx_NCFS18 (RW) */
#define RBA_REG_FCCU_NCFSx_NCFS18_POS                                      RBA_REG_FCCU_UL(18)
#define RBA_REG_FCCU_NCFSx_NCFS18_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFSx_NCFS19 (RW) */
#define RBA_REG_FCCU_NCFSx_NCFS19_POS                                      RBA_REG_FCCU_UL(19)
#define RBA_REG_FCCU_NCFSx_NCFS19_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFSx_NCFS20 (RW) */
#define RBA_REG_FCCU_NCFSx_NCFS20_POS                                      RBA_REG_FCCU_UL(20)
#define RBA_REG_FCCU_NCFSx_NCFS20_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFSx_NCFS21 (RW) */
#define RBA_REG_FCCU_NCFSx_NCFS21_POS                                      RBA_REG_FCCU_UL(21)
#define RBA_REG_FCCU_NCFSx_NCFS21_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFSx_NCFS22 (RW) */
#define RBA_REG_FCCU_NCFSx_NCFS22_POS                                      RBA_REG_FCCU_UL(22)
#define RBA_REG_FCCU_NCFSx_NCFS22_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFSx_NCFS23 (RW) */
#define RBA_REG_FCCU_NCFSx_NCFS23_POS                                      RBA_REG_FCCU_UL(23)
#define RBA_REG_FCCU_NCFSx_NCFS23_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFSx_NCFS24 (RW) */
#define RBA_REG_FCCU_NCFSx_NCFS24_POS                                      RBA_REG_FCCU_UL(24)
#define RBA_REG_FCCU_NCFSx_NCFS24_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFSx_NCFS25 (RW) */
#define RBA_REG_FCCU_NCFSx_NCFS25_POS                                      RBA_REG_FCCU_UL(25)
#define RBA_REG_FCCU_NCFSx_NCFS25_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFSx_NCFS26 (RW) */
#define RBA_REG_FCCU_NCFSx_NCFS26_POS                                      RBA_REG_FCCU_UL(26)
#define RBA_REG_FCCU_NCFSx_NCFS26_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFSx_NCFS27 (RW) */
#define RBA_REG_FCCU_NCFSx_NCFS27_POS                                      RBA_REG_FCCU_UL(27)
#define RBA_REG_FCCU_NCFSx_NCFS27_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFSx_NCFS28 (RW) */
#define RBA_REG_FCCU_NCFSx_NCFS28_POS                                      RBA_REG_FCCU_UL(28)
#define RBA_REG_FCCU_NCFSx_NCFS28_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFSx_NCFS29 (RW) */
#define RBA_REG_FCCU_NCFSx_NCFS29_POS                                      RBA_REG_FCCU_UL(29)
#define RBA_REG_FCCU_NCFSx_NCFS29_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFSx_NCFS30 (RW) */
#define RBA_REG_FCCU_NCFSx_NCFS30_POS                                      RBA_REG_FCCU_UL(30)
#define RBA_REG_FCCU_NCFSx_NCFS30_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFSx_NCFS31 (RW) */
#define RBA_REG_FCCU_NCFSx_NCFS31_POS                                      RBA_REG_FCCU_UL(31)
#define RBA_REG_FCCU_NCFSx_NCFS31_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFK_NCFK (RW) */
#define RBA_REG_FCCU_NCFK_NCFK_POS                                         RBA_REG_FCCU_UL(0)
#define RBA_REG_FCCU_NCFK_NCFK_LEN                                         RBA_REG_FCCU_UL(32)

/* RBA_REG_FCCU_NCFEx_NCFE0 (RW) */
#define RBA_REG_FCCU_NCFEx_NCFE0_POS                                       RBA_REG_FCCU_UL(0)
#define RBA_REG_FCCU_NCFEx_NCFE0_LEN                                       RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFEx_NCFE1 (RW) */
#define RBA_REG_FCCU_NCFEx_NCFE1_POS                                       RBA_REG_FCCU_UL(1)
#define RBA_REG_FCCU_NCFEx_NCFE1_LEN                                       RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFEx_NCFE2 (RW) */
#define RBA_REG_FCCU_NCFEx_NCFE2_POS                                       RBA_REG_FCCU_UL(2)
#define RBA_REG_FCCU_NCFEx_NCFE2_LEN                                       RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFEx_NCFE3 (RW) */
#define RBA_REG_FCCU_NCFEx_NCFE3_POS                                       RBA_REG_FCCU_UL(3)
#define RBA_REG_FCCU_NCFEx_NCFE3_LEN                                       RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFEx_NCFE4 (RW) */
#define RBA_REG_FCCU_NCFEx_NCFE4_POS                                       RBA_REG_FCCU_UL(4)
#define RBA_REG_FCCU_NCFEx_NCFE4_LEN                                       RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFEx_NCFE5 (RW) */
#define RBA_REG_FCCU_NCFEx_NCFE5_POS                                       RBA_REG_FCCU_UL(5)
#define RBA_REG_FCCU_NCFEx_NCFE5_LEN                                       RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFEx_NCFE6 (RW) */
#define RBA_REG_FCCU_NCFEx_NCFE6_POS                                       RBA_REG_FCCU_UL(6)
#define RBA_REG_FCCU_NCFEx_NCFE6_LEN                                       RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFEx_NCFE7 (RW) */
#define RBA_REG_FCCU_NCFEx_NCFE7_POS                                       RBA_REG_FCCU_UL(7)
#define RBA_REG_FCCU_NCFEx_NCFE7_LEN                                       RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFEx_NCFE8 (RW) */
#define RBA_REG_FCCU_NCFEx_NCFE8_POS                                       RBA_REG_FCCU_UL(8)
#define RBA_REG_FCCU_NCFEx_NCFE8_LEN                                       RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFEx_NCFE9 (RW) */
#define RBA_REG_FCCU_NCFEx_NCFE9_POS                                       RBA_REG_FCCU_UL(9)
#define RBA_REG_FCCU_NCFEx_NCFE9_LEN                                       RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFEx_NCFE10 (RW) */
#define RBA_REG_FCCU_NCFEx_NCFE10_POS                                      RBA_REG_FCCU_UL(10)
#define RBA_REG_FCCU_NCFEx_NCFE10_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFEx_NCFE11 (RW) */
#define RBA_REG_FCCU_NCFEx_NCFE11_POS                                      RBA_REG_FCCU_UL(11)
#define RBA_REG_FCCU_NCFEx_NCFE11_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFEx_NCFE12 (RW) */
#define RBA_REG_FCCU_NCFEx_NCFE12_POS                                      RBA_REG_FCCU_UL(12)
#define RBA_REG_FCCU_NCFEx_NCFE12_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFEx_NCFE13 (RW) */
#define RBA_REG_FCCU_NCFEx_NCFE13_POS                                      RBA_REG_FCCU_UL(13)
#define RBA_REG_FCCU_NCFEx_NCFE13_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFEx_NCFE14 (RW) */
#define RBA_REG_FCCU_NCFEx_NCFE14_POS                                      RBA_REG_FCCU_UL(14)
#define RBA_REG_FCCU_NCFEx_NCFE14_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFEx_NCFE15 (RW) */
#define RBA_REG_FCCU_NCFEx_NCFE15_POS                                      RBA_REG_FCCU_UL(15)
#define RBA_REG_FCCU_NCFEx_NCFE15_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFEx_NCFE16 (RW) */
#define RBA_REG_FCCU_NCFEx_NCFE16_POS                                      RBA_REG_FCCU_UL(16)
#define RBA_REG_FCCU_NCFEx_NCFE16_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFEx_NCFE17 (RW) */
#define RBA_REG_FCCU_NCFEx_NCFE17_POS                                      RBA_REG_FCCU_UL(17)
#define RBA_REG_FCCU_NCFEx_NCFE17_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFEx_NCFE18 (RW) */
#define RBA_REG_FCCU_NCFEx_NCFE18_POS                                      RBA_REG_FCCU_UL(18)
#define RBA_REG_FCCU_NCFEx_NCFE18_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFEx_NCFE19 (RW) */
#define RBA_REG_FCCU_NCFEx_NCFE19_POS                                      RBA_REG_FCCU_UL(19)
#define RBA_REG_FCCU_NCFEx_NCFE19_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFEx_NCFE20 (RW) */
#define RBA_REG_FCCU_NCFEx_NCFE20_POS                                      RBA_REG_FCCU_UL(20)
#define RBA_REG_FCCU_NCFEx_NCFE20_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFEx_NCFE21 (RW) */
#define RBA_REG_FCCU_NCFEx_NCFE21_POS                                      RBA_REG_FCCU_UL(21)
#define RBA_REG_FCCU_NCFEx_NCFE21_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFEx_NCFE22 (RW) */
#define RBA_REG_FCCU_NCFEx_NCFE22_POS                                      RBA_REG_FCCU_UL(22)
#define RBA_REG_FCCU_NCFEx_NCFE22_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFEx_NCFE23 (RW) */
#define RBA_REG_FCCU_NCFEx_NCFE23_POS                                      RBA_REG_FCCU_UL(23)
#define RBA_REG_FCCU_NCFEx_NCFE23_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFEx_NCFE24 (RW) */
#define RBA_REG_FCCU_NCFEx_NCFE24_POS                                      RBA_REG_FCCU_UL(24)
#define RBA_REG_FCCU_NCFEx_NCFE24_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFEx_NCFE25 (RW) */
#define RBA_REG_FCCU_NCFEx_NCFE25_POS                                      RBA_REG_FCCU_UL(25)
#define RBA_REG_FCCU_NCFEx_NCFE25_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFEx_NCFE26 (RW) */
#define RBA_REG_FCCU_NCFEx_NCFE26_POS                                      RBA_REG_FCCU_UL(26)
#define RBA_REG_FCCU_NCFEx_NCFE26_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFEx_NCFE27 (RW) */
#define RBA_REG_FCCU_NCFEx_NCFE27_POS                                      RBA_REG_FCCU_UL(27)
#define RBA_REG_FCCU_NCFEx_NCFE27_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFEx_NCFE28 (RW) */
#define RBA_REG_FCCU_NCFEx_NCFE28_POS                                      RBA_REG_FCCU_UL(28)
#define RBA_REG_FCCU_NCFEx_NCFE28_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFEx_NCFE29 (RW) */
#define RBA_REG_FCCU_NCFEx_NCFE29_POS                                      RBA_REG_FCCU_UL(29)
#define RBA_REG_FCCU_NCFEx_NCFE29_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFEx_NCFE30 (RW) */
#define RBA_REG_FCCU_NCFEx_NCFE30_POS                                      RBA_REG_FCCU_UL(30)
#define RBA_REG_FCCU_NCFEx_NCFE30_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCFEx_NCFE31 (RW) */
#define RBA_REG_FCCU_NCFEx_NCFE31_POS                                      RBA_REG_FCCU_UL(31)
#define RBA_REG_FCCU_NCFEx_NCFE31_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_TOEx_NCFTOE0 (RW) */
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE0_POS                                  RBA_REG_FCCU_UL(0)
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE0_LEN                                  RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_TOEx_NCFTOE1 (RW) */
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE1_POS                                  RBA_REG_FCCU_UL(1)
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE1_LEN                                  RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_TOEx_NCFTOE2 (RW) */
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE2_POS                                  RBA_REG_FCCU_UL(2)
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE2_LEN                                  RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_TOEx_NCFTOE3 (RW) */
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE3_POS                                  RBA_REG_FCCU_UL(3)
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE3_LEN                                  RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_TOEx_NCFTOE4 (RW) */
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE4_POS                                  RBA_REG_FCCU_UL(4)
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE4_LEN                                  RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_TOEx_NCFTOE5 (RW) */
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE5_POS                                  RBA_REG_FCCU_UL(5)
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE5_LEN                                  RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_TOEx_NCFTOE6 (RW) */
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE6_POS                                  RBA_REG_FCCU_UL(6)
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE6_LEN                                  RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_TOEx_NCFTOE7 (RW) */
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE7_POS                                  RBA_REG_FCCU_UL(7)
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE7_LEN                                  RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_TOEx_NCFTOE8 (RW) */
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE8_POS                                  RBA_REG_FCCU_UL(8)
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE8_LEN                                  RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_TOEx_NCFTOE9 (RW) */
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE9_POS                                  RBA_REG_FCCU_UL(9)
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE9_LEN                                  RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_TOEx_NCFTOE10 (RW) */
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE10_POS                                 RBA_REG_FCCU_UL(10)
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE10_LEN                                 RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_TOEx_NCFTOE11 (RW) */
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE11_POS                                 RBA_REG_FCCU_UL(11)
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE11_LEN                                 RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_TOEx_NCFTOE12 (RW) */
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE12_POS                                 RBA_REG_FCCU_UL(12)
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE12_LEN                                 RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_TOEx_NCFTOE13 (RW) */
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE13_POS                                 RBA_REG_FCCU_UL(13)
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE13_LEN                                 RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_TOEx_NCFTOE14 (RW) */
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE14_POS                                 RBA_REG_FCCU_UL(14)
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE14_LEN                                 RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_TOEx_NCFTOE15 (RW) */
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE15_POS                                 RBA_REG_FCCU_UL(15)
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE15_LEN                                 RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_TOEx_NCFTOE16 (RW) */
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE16_POS                                 RBA_REG_FCCU_UL(16)
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE16_LEN                                 RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_TOEx_NCFTOE17 (RW) */
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE17_POS                                 RBA_REG_FCCU_UL(17)
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE17_LEN                                 RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_TOEx_NCFTOE18 (RW) */
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE18_POS                                 RBA_REG_FCCU_UL(18)
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE18_LEN                                 RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_TOEx_NCFTOE19 (RW) */
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE19_POS                                 RBA_REG_FCCU_UL(19)
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE19_LEN                                 RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_TOEx_NCFTOE20 (RW) */
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE20_POS                                 RBA_REG_FCCU_UL(20)
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE20_LEN                                 RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_TOEx_NCFTOE21 (RW) */
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE21_POS                                 RBA_REG_FCCU_UL(21)
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE21_LEN                                 RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_TOEx_NCFTOE22 (RW) */
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE22_POS                                 RBA_REG_FCCU_UL(22)
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE22_LEN                                 RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_TOEx_NCFTOE23 (RW) */
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE23_POS                                 RBA_REG_FCCU_UL(23)
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE23_LEN                                 RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_TOEx_NCFTOE24 (RW) */
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE24_POS                                 RBA_REG_FCCU_UL(24)
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE24_LEN                                 RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_TOEx_NCFTOE25 (RW) */
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE25_POS                                 RBA_REG_FCCU_UL(25)
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE25_LEN                                 RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_TOEx_NCFTOE26 (RW) */
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE26_POS                                 RBA_REG_FCCU_UL(26)
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE26_LEN                                 RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_TOEx_NCFTOE27 (RW) */
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE27_POS                                 RBA_REG_FCCU_UL(27)
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE27_LEN                                 RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_TOEx_NCFTOE28 (RW) */
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE28_POS                                 RBA_REG_FCCU_UL(28)
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE28_LEN                                 RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_TOEx_NCFTOE29 (RW) */
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE29_POS                                 RBA_REG_FCCU_UL(29)
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE29_LEN                                 RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_TOEx_NCFTOE30 (RW) */
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE30_POS                                 RBA_REG_FCCU_UL(30)
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE30_LEN                                 RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_TOEx_NCFTOE31 (RW) */
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE31_POS                                 RBA_REG_FCCU_UL(31)
#define RBA_REG_FCCU_NCF_TOEx_NCFTOE31_LEN                                 RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NCF_TO_TO (RW) */
#define RBA_REG_FCCU_NCF_TO_TO_POS                                         RBA_REG_FCCU_UL(0)
#define RBA_REG_FCCU_NCF_TO_TO_LEN                                         RBA_REG_FCCU_UL(32)

/* RBA_REG_FCCU_NAFS_NAFS (RW) */
#define RBA_REG_FCCU_NAFS_NAFS_POS                                         RBA_REG_FCCU_UL(0)
#define RBA_REG_FCCU_NAFS_NAFS_LEN                                         RBA_REG_FCCU_UL(9)

/* RBA_REG_FCCU_AFFS_AFFS (RW) */
#define RBA_REG_FCCU_AFFS_AFFS_POS                                         RBA_REG_FCCU_UL(0)
#define RBA_REG_FCCU_AFFS_AFFS_LEN                                         RBA_REG_FCCU_UL(8)

/* RBA_REG_FCCU_AFFS_SRC (RW) */
#define RBA_REG_FCCU_AFFS_SRC_POS                                          RBA_REG_FCCU_UL(8)
#define RBA_REG_FCCU_AFFS_SRC_LEN                                          RBA_REG_FCCU_UL(2)

/* RBA_REG_FCCU_NFFS_NFFS (RW) */
#define RBA_REG_FCCU_NFFS_NFFS_POS                                         RBA_REG_FCCU_UL(0)
#define RBA_REG_FCCU_NFFS_NFFS_LEN                                         RBA_REG_FCCU_UL(8)

/* RBA_REG_FCCU_NFFS_SRC (RW) */
#define RBA_REG_FCCU_NFFS_SRC_POS                                          RBA_REG_FCCU_UL(8)
#define RBA_REG_FCCU_NFFS_SRC_LEN                                          RBA_REG_FCCU_UL(2)

/* RBA_REG_FCCU_FAFS_FAFS (RW) */
#define RBA_REG_FCCU_FAFS_FAFS_POS                                         RBA_REG_FCCU_UL(0)
#define RBA_REG_FCCU_FAFS_FAFS_LEN                                         RBA_REG_FCCU_UL(9)

/* RBA_REG_FCCU_NCFF_FNCFC (RW) */
#define RBA_REG_FCCU_NCFF_FNCFC_POS                                        RBA_REG_FCCU_UL(0)
#define RBA_REG_FCCU_NCFF_FNCFC_LEN                                        RBA_REG_FCCU_UL(7)

/* RBA_REG_FCCU_RF_CFGx_RFC0 (RW) */
#define RBA_REG_FCCU_RF_CFGx_RFC0_POS                                      RBA_REG_FCCU_UL(0)
#define RBA_REG_FCCU_RF_CFGx_RFC0_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_CFGx_RFC1 (RW) */
#define RBA_REG_FCCU_RF_CFGx_RFC1_POS                                      RBA_REG_FCCU_UL(1)
#define RBA_REG_FCCU_RF_CFGx_RFC1_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_CFGx_RFC2 (RW) */
#define RBA_REG_FCCU_RF_CFGx_RFC2_POS                                      RBA_REG_FCCU_UL(2)
#define RBA_REG_FCCU_RF_CFGx_RFC2_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_CFGx_RFC3 (RW) */
#define RBA_REG_FCCU_RF_CFGx_RFC3_POS                                      RBA_REG_FCCU_UL(3)
#define RBA_REG_FCCU_RF_CFGx_RFC3_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_CFGx_RFC4 (RW) */
#define RBA_REG_FCCU_RF_CFGx_RFC4_POS                                      RBA_REG_FCCU_UL(4)
#define RBA_REG_FCCU_RF_CFGx_RFC4_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_CFGx_RFC5 (RW) */
#define RBA_REG_FCCU_RF_CFGx_RFC5_POS                                      RBA_REG_FCCU_UL(5)
#define RBA_REG_FCCU_RF_CFGx_RFC5_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_CFGx_RFC6 (RW) */
#define RBA_REG_FCCU_RF_CFGx_RFC6_POS                                      RBA_REG_FCCU_UL(6)
#define RBA_REG_FCCU_RF_CFGx_RFC6_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_CFGx_RFC7 (RW) */
#define RBA_REG_FCCU_RF_CFGx_RFC7_POS                                      RBA_REG_FCCU_UL(7)
#define RBA_REG_FCCU_RF_CFGx_RFC7_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_CFGx_RFC8 (RW) */
#define RBA_REG_FCCU_RF_CFGx_RFC8_POS                                      RBA_REG_FCCU_UL(8)
#define RBA_REG_FCCU_RF_CFGx_RFC8_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_CFGx_RFC9 (RW) */
#define RBA_REG_FCCU_RF_CFGx_RFC9_POS                                      RBA_REG_FCCU_UL(9)
#define RBA_REG_FCCU_RF_CFGx_RFC9_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_CFGx_RFC10 (RW) */
#define RBA_REG_FCCU_RF_CFGx_RFC10_POS                                     RBA_REG_FCCU_UL(10)
#define RBA_REG_FCCU_RF_CFGx_RFC10_LEN                                     RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_CFGx_RFC11 (RW) */
#define RBA_REG_FCCU_RF_CFGx_RFC11_POS                                     RBA_REG_FCCU_UL(11)
#define RBA_REG_FCCU_RF_CFGx_RFC11_LEN                                     RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_CFGx_RFC12 (RW) */
#define RBA_REG_FCCU_RF_CFGx_RFC12_POS                                     RBA_REG_FCCU_UL(12)
#define RBA_REG_FCCU_RF_CFGx_RFC12_LEN                                     RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_CFGx_RFC13 (RW) */
#define RBA_REG_FCCU_RF_CFGx_RFC13_POS                                     RBA_REG_FCCU_UL(13)
#define RBA_REG_FCCU_RF_CFGx_RFC13_LEN                                     RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_CFGx_RFC14 (RW) */
#define RBA_REG_FCCU_RF_CFGx_RFC14_POS                                     RBA_REG_FCCU_UL(14)
#define RBA_REG_FCCU_RF_CFGx_RFC14_LEN                                     RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_CFGx_RFC15 (RW) */
#define RBA_REG_FCCU_RF_CFGx_RFC15_POS                                     RBA_REG_FCCU_UL(15)
#define RBA_REG_FCCU_RF_CFGx_RFC15_LEN                                     RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_CFGx_RFC16 (RW) */
#define RBA_REG_FCCU_RF_CFGx_RFC16_POS                                     RBA_REG_FCCU_UL(16)
#define RBA_REG_FCCU_RF_CFGx_RFC16_LEN                                     RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_CFGx_RFC17 (RW) */
#define RBA_REG_FCCU_RF_CFGx_RFC17_POS                                     RBA_REG_FCCU_UL(17)
#define RBA_REG_FCCU_RF_CFGx_RFC17_LEN                                     RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_CFGx_RFC18 (RW) */
#define RBA_REG_FCCU_RF_CFGx_RFC18_POS                                     RBA_REG_FCCU_UL(18)
#define RBA_REG_FCCU_RF_CFGx_RFC18_LEN                                     RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_CFGx_RFC19 (RW) */
#define RBA_REG_FCCU_RF_CFGx_RFC19_POS                                     RBA_REG_FCCU_UL(19)
#define RBA_REG_FCCU_RF_CFGx_RFC19_LEN                                     RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_CFGx_RFC20 (RW) */
#define RBA_REG_FCCU_RF_CFGx_RFC20_POS                                     RBA_REG_FCCU_UL(20)
#define RBA_REG_FCCU_RF_CFGx_RFC20_LEN                                     RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_CFGx_RFC21 (RW) */
#define RBA_REG_FCCU_RF_CFGx_RFC21_POS                                     RBA_REG_FCCU_UL(21)
#define RBA_REG_FCCU_RF_CFGx_RFC21_LEN                                     RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_CFGx_RFC22 (RW) */
#define RBA_REG_FCCU_RF_CFGx_RFC22_POS                                     RBA_REG_FCCU_UL(22)
#define RBA_REG_FCCU_RF_CFGx_RFC22_LEN                                     RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_CFGx_RFC23 (RW) */
#define RBA_REG_FCCU_RF_CFGx_RFC23_POS                                     RBA_REG_FCCU_UL(23)
#define RBA_REG_FCCU_RF_CFGx_RFC23_LEN                                     RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_CFGx_RFC24 (RW) */
#define RBA_REG_FCCU_RF_CFGx_RFC24_POS                                     RBA_REG_FCCU_UL(24)
#define RBA_REG_FCCU_RF_CFGx_RFC24_LEN                                     RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_CFGx_RFC25 (RW) */
#define RBA_REG_FCCU_RF_CFGx_RFC25_POS                                     RBA_REG_FCCU_UL(25)
#define RBA_REG_FCCU_RF_CFGx_RFC25_LEN                                     RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_CFGx_RFC26 (RW) */
#define RBA_REG_FCCU_RF_CFGx_RFC26_POS                                     RBA_REG_FCCU_UL(26)
#define RBA_REG_FCCU_RF_CFGx_RFC26_LEN                                     RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_CFGx_RFC27 (RW) */
#define RBA_REG_FCCU_RF_CFGx_RFC27_POS                                     RBA_REG_FCCU_UL(27)
#define RBA_REG_FCCU_RF_CFGx_RFC27_LEN                                     RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_CFGx_RFC28 (RW) */
#define RBA_REG_FCCU_RF_CFGx_RFC28_POS                                     RBA_REG_FCCU_UL(28)
#define RBA_REG_FCCU_RF_CFGx_RFC28_LEN                                     RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_CFGx_RFC29 (RW) */
#define RBA_REG_FCCU_RF_CFGx_RFC29_POS                                     RBA_REG_FCCU_UL(29)
#define RBA_REG_FCCU_RF_CFGx_RFC29_LEN                                     RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_CFGx_RFC30 (RW) */
#define RBA_REG_FCCU_RF_CFGx_RFC30_POS                                     RBA_REG_FCCU_UL(30)
#define RBA_REG_FCCU_RF_CFGx_RFC30_LEN                                     RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_CFGx_RFC31 (RW) */
#define RBA_REG_FCCU_RF_CFGx_RFC31_POS                                     RBA_REG_FCCU_UL(31)
#define RBA_REG_FCCU_RF_CFGx_RFC31_LEN                                     RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RFS_CFGx_RFSC0 (RW) */
#define RBA_REG_FCCU_RFS_CFGx_RFSC0_POS                                    RBA_REG_FCCU_UL(0)
#define RBA_REG_FCCU_RFS_CFGx_RFSC0_LEN                                    RBA_REG_FCCU_UL(2)

/* RBA_REG_FCCU_RFS_CFGx_RFSC1 (RW) */
#define RBA_REG_FCCU_RFS_CFGx_RFSC1_POS                                    RBA_REG_FCCU_UL(2)
#define RBA_REG_FCCU_RFS_CFGx_RFSC1_LEN                                    RBA_REG_FCCU_UL(2)

/* RBA_REG_FCCU_RFS_CFGx_RFSC2 (RW) */
#define RBA_REG_FCCU_RFS_CFGx_RFSC2_POS                                    RBA_REG_FCCU_UL(4)
#define RBA_REG_FCCU_RFS_CFGx_RFSC2_LEN                                    RBA_REG_FCCU_UL(2)

/* RBA_REG_FCCU_RFS_CFGx_RFSC3 (RW) */
#define RBA_REG_FCCU_RFS_CFGx_RFSC3_POS                                    RBA_REG_FCCU_UL(6)
#define RBA_REG_FCCU_RFS_CFGx_RFSC3_LEN                                    RBA_REG_FCCU_UL(2)

/* RBA_REG_FCCU_RFS_CFGx_RFSC4 (RW) */
#define RBA_REG_FCCU_RFS_CFGx_RFSC4_POS                                    RBA_REG_FCCU_UL(8)
#define RBA_REG_FCCU_RFS_CFGx_RFSC4_LEN                                    RBA_REG_FCCU_UL(2)

/* RBA_REG_FCCU_RFS_CFGx_RFSC5 (RW) */
#define RBA_REG_FCCU_RFS_CFGx_RFSC5_POS                                    RBA_REG_FCCU_UL(10)
#define RBA_REG_FCCU_RFS_CFGx_RFSC5_LEN                                    RBA_REG_FCCU_UL(2)

/* RBA_REG_FCCU_RFS_CFGx_RFSC6 (RW) */
#define RBA_REG_FCCU_RFS_CFGx_RFSC6_POS                                    RBA_REG_FCCU_UL(12)
#define RBA_REG_FCCU_RFS_CFGx_RFSC6_LEN                                    RBA_REG_FCCU_UL(2)

/* RBA_REG_FCCU_RFS_CFGx_RFSC7 (RW) */
#define RBA_REG_FCCU_RFS_CFGx_RFSC7_POS                                    RBA_REG_FCCU_UL(14)
#define RBA_REG_FCCU_RFS_CFGx_RFSC7_LEN                                    RBA_REG_FCCU_UL(2)

/* RBA_REG_FCCU_RFS_CFGx_RFSC8 (RW) */
#define RBA_REG_FCCU_RFS_CFGx_RFSC8_POS                                    RBA_REG_FCCU_UL(16)
#define RBA_REG_FCCU_RFS_CFGx_RFSC8_LEN                                    RBA_REG_FCCU_UL(2)

/* RBA_REG_FCCU_RFS_CFGx_RFSC9 (RW) */
#define RBA_REG_FCCU_RFS_CFGx_RFSC9_POS                                    RBA_REG_FCCU_UL(18)
#define RBA_REG_FCCU_RFS_CFGx_RFSC9_LEN                                    RBA_REG_FCCU_UL(2)

/* RBA_REG_FCCU_RFS_CFGx_RFSC10 (RW) */
#define RBA_REG_FCCU_RFS_CFGx_RFSC10_POS                                   RBA_REG_FCCU_UL(20)
#define RBA_REG_FCCU_RFS_CFGx_RFSC10_LEN                                   RBA_REG_FCCU_UL(2)

/* RBA_REG_FCCU_RFS_CFGx_RFSC11 (RW) */
#define RBA_REG_FCCU_RFS_CFGx_RFSC11_POS                                   RBA_REG_FCCU_UL(22)
#define RBA_REG_FCCU_RFS_CFGx_RFSC11_LEN                                   RBA_REG_FCCU_UL(2)

/* RBA_REG_FCCU_RFS_CFGx_RFSC12 (RW) */
#define RBA_REG_FCCU_RFS_CFGx_RFSC12_POS                                   RBA_REG_FCCU_UL(24)
#define RBA_REG_FCCU_RFS_CFGx_RFSC12_LEN                                   RBA_REG_FCCU_UL(2)

/* RBA_REG_FCCU_RFS_CFGx_RFSC13 (RW) */
#define RBA_REG_FCCU_RFS_CFGx_RFSC13_POS                                   RBA_REG_FCCU_UL(26)
#define RBA_REG_FCCU_RFS_CFGx_RFSC13_LEN                                   RBA_REG_FCCU_UL(2)

/* RBA_REG_FCCU_RFS_CFGx_RFSC14 (RW) */
#define RBA_REG_FCCU_RFS_CFGx_RFSC14_POS                                   RBA_REG_FCCU_UL(28)
#define RBA_REG_FCCU_RFS_CFGx_RFSC14_LEN                                   RBA_REG_FCCU_UL(2)

/* RBA_REG_FCCU_RFS_CFGx_RFSC15 (RW) */
#define RBA_REG_FCCU_RFS_CFGx_RFSC15_POS                                   RBA_REG_FCCU_UL(30)
#define RBA_REG_FCCU_RFS_CFGx_RFSC15_LEN                                   RBA_REG_FCCU_UL(2)

/* RBA_REG_FCCU_RF_Sx_RF_S0 (RW) */
#define RBA_REG_FCCU_RF_Sx_RF_S0_POS                                       RBA_REG_FCCU_UL(0)
#define RBA_REG_FCCU_RF_Sx_RF_S0_LEN                                       RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Sx_RF_S1 (RW) */
#define RBA_REG_FCCU_RF_Sx_RF_S1_POS                                       RBA_REG_FCCU_UL(1)
#define RBA_REG_FCCU_RF_Sx_RF_S1_LEN                                       RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Sx_RF_S2 (RW) */
#define RBA_REG_FCCU_RF_Sx_RF_S2_POS                                       RBA_REG_FCCU_UL(2)
#define RBA_REG_FCCU_RF_Sx_RF_S2_LEN                                       RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Sx_RF_S3 (RW) */
#define RBA_REG_FCCU_RF_Sx_RF_S3_POS                                       RBA_REG_FCCU_UL(3)
#define RBA_REG_FCCU_RF_Sx_RF_S3_LEN                                       RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Sx_RF_S4 (RW) */
#define RBA_REG_FCCU_RF_Sx_RF_S4_POS                                       RBA_REG_FCCU_UL(4)
#define RBA_REG_FCCU_RF_Sx_RF_S4_LEN                                       RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Sx_RF_S5 (RW) */
#define RBA_REG_FCCU_RF_Sx_RF_S5_POS                                       RBA_REG_FCCU_UL(5)
#define RBA_REG_FCCU_RF_Sx_RF_S5_LEN                                       RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Sx_RF_S6 (RW) */
#define RBA_REG_FCCU_RF_Sx_RF_S6_POS                                       RBA_REG_FCCU_UL(6)
#define RBA_REG_FCCU_RF_Sx_RF_S6_LEN                                       RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Sx_RF_S7 (RW) */
#define RBA_REG_FCCU_RF_Sx_RF_S7_POS                                       RBA_REG_FCCU_UL(7)
#define RBA_REG_FCCU_RF_Sx_RF_S7_LEN                                       RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Sx_RF_S8 (RW) */
#define RBA_REG_FCCU_RF_Sx_RF_S8_POS                                       RBA_REG_FCCU_UL(8)
#define RBA_REG_FCCU_RF_Sx_RF_S8_LEN                                       RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Sx_RF_S9 (RW) */
#define RBA_REG_FCCU_RF_Sx_RF_S9_POS                                       RBA_REG_FCCU_UL(9)
#define RBA_REG_FCCU_RF_Sx_RF_S9_LEN                                       RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Sx_RF_S10 (RW) */
#define RBA_REG_FCCU_RF_Sx_RF_S10_POS                                      RBA_REG_FCCU_UL(10)
#define RBA_REG_FCCU_RF_Sx_RF_S10_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Sx_RF_S11 (RW) */
#define RBA_REG_FCCU_RF_Sx_RF_S11_POS                                      RBA_REG_FCCU_UL(11)
#define RBA_REG_FCCU_RF_Sx_RF_S11_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Sx_RF_S12 (RW) */
#define RBA_REG_FCCU_RF_Sx_RF_S12_POS                                      RBA_REG_FCCU_UL(12)
#define RBA_REG_FCCU_RF_Sx_RF_S12_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Sx_RF_S13 (RW) */
#define RBA_REG_FCCU_RF_Sx_RF_S13_POS                                      RBA_REG_FCCU_UL(13)
#define RBA_REG_FCCU_RF_Sx_RF_S13_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Sx_RF_S14 (RW) */
#define RBA_REG_FCCU_RF_Sx_RF_S14_POS                                      RBA_REG_FCCU_UL(14)
#define RBA_REG_FCCU_RF_Sx_RF_S14_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Sx_RF_S15 (RW) */
#define RBA_REG_FCCU_RF_Sx_RF_S15_POS                                      RBA_REG_FCCU_UL(15)
#define RBA_REG_FCCU_RF_Sx_RF_S15_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Sx_RF_S16 (RW) */
#define RBA_REG_FCCU_RF_Sx_RF_S16_POS                                      RBA_REG_FCCU_UL(16)
#define RBA_REG_FCCU_RF_Sx_RF_S16_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Sx_RF_S17 (RW) */
#define RBA_REG_FCCU_RF_Sx_RF_S17_POS                                      RBA_REG_FCCU_UL(17)
#define RBA_REG_FCCU_RF_Sx_RF_S17_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Sx_RF_S18 (RW) */
#define RBA_REG_FCCU_RF_Sx_RF_S18_POS                                      RBA_REG_FCCU_UL(18)
#define RBA_REG_FCCU_RF_Sx_RF_S18_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Sx_RF_S19 (RW) */
#define RBA_REG_FCCU_RF_Sx_RF_S19_POS                                      RBA_REG_FCCU_UL(19)
#define RBA_REG_FCCU_RF_Sx_RF_S19_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Sx_RF_S20 (RW) */
#define RBA_REG_FCCU_RF_Sx_RF_S20_POS                                      RBA_REG_FCCU_UL(20)
#define RBA_REG_FCCU_RF_Sx_RF_S20_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Sx_RF_S21 (RW) */
#define RBA_REG_FCCU_RF_Sx_RF_S21_POS                                      RBA_REG_FCCU_UL(21)
#define RBA_REG_FCCU_RF_Sx_RF_S21_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Sx_RF_S22 (RW) */
#define RBA_REG_FCCU_RF_Sx_RF_S22_POS                                      RBA_REG_FCCU_UL(22)
#define RBA_REG_FCCU_RF_Sx_RF_S22_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Sx_RF_S23 (RW) */
#define RBA_REG_FCCU_RF_Sx_RF_S23_POS                                      RBA_REG_FCCU_UL(23)
#define RBA_REG_FCCU_RF_Sx_RF_S23_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Sx_RF_S24 (RW) */
#define RBA_REG_FCCU_RF_Sx_RF_S24_POS                                      RBA_REG_FCCU_UL(24)
#define RBA_REG_FCCU_RF_Sx_RF_S24_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Sx_RF_S25 (RW) */
#define RBA_REG_FCCU_RF_Sx_RF_S25_POS                                      RBA_REG_FCCU_UL(25)
#define RBA_REG_FCCU_RF_Sx_RF_S25_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Sx_RF_S26 (RW) */
#define RBA_REG_FCCU_RF_Sx_RF_S26_POS                                      RBA_REG_FCCU_UL(26)
#define RBA_REG_FCCU_RF_Sx_RF_S26_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Sx_RF_S27 (RW) */
#define RBA_REG_FCCU_RF_Sx_RF_S27_POS                                      RBA_REG_FCCU_UL(27)
#define RBA_REG_FCCU_RF_Sx_RF_S27_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Sx_RF_S28 (RW) */
#define RBA_REG_FCCU_RF_Sx_RF_S28_POS                                      RBA_REG_FCCU_UL(28)
#define RBA_REG_FCCU_RF_Sx_RF_S28_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Sx_RF_S29 (RW) */
#define RBA_REG_FCCU_RF_Sx_RF_S29_POS                                      RBA_REG_FCCU_UL(29)
#define RBA_REG_FCCU_RF_Sx_RF_S29_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Sx_RF_S30 (RW) */
#define RBA_REG_FCCU_RF_Sx_RF_S30_POS                                      RBA_REG_FCCU_UL(30)
#define RBA_REG_FCCU_RF_Sx_RF_S30_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Sx_RF_S31 (RW) */
#define RBA_REG_FCCU_RF_Sx_RF_S31_POS                                      RBA_REG_FCCU_UL(31)
#define RBA_REG_FCCU_RF_Sx_RF_S31_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Ex_RFE0 (RW) */
#define RBA_REG_FCCU_RF_Ex_RFE0_POS                                        RBA_REG_FCCU_UL(0)
#define RBA_REG_FCCU_RF_Ex_RFE0_LEN                                        RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Ex_RFE1 (RW) */
#define RBA_REG_FCCU_RF_Ex_RFE1_POS                                        RBA_REG_FCCU_UL(1)
#define RBA_REG_FCCU_RF_Ex_RFE1_LEN                                        RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Ex_RFE2 (RW) */
#define RBA_REG_FCCU_RF_Ex_RFE2_POS                                        RBA_REG_FCCU_UL(2)
#define RBA_REG_FCCU_RF_Ex_RFE2_LEN                                        RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Ex_RFE3 (RW) */
#define RBA_REG_FCCU_RF_Ex_RFE3_POS                                        RBA_REG_FCCU_UL(3)
#define RBA_REG_FCCU_RF_Ex_RFE3_LEN                                        RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Ex_RFE4 (RW) */
#define RBA_REG_FCCU_RF_Ex_RFE4_POS                                        RBA_REG_FCCU_UL(4)
#define RBA_REG_FCCU_RF_Ex_RFE4_LEN                                        RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Ex_RFE5 (RW) */
#define RBA_REG_FCCU_RF_Ex_RFE5_POS                                        RBA_REG_FCCU_UL(5)
#define RBA_REG_FCCU_RF_Ex_RFE5_LEN                                        RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Ex_RFE6 (RW) */
#define RBA_REG_FCCU_RF_Ex_RFE6_POS                                        RBA_REG_FCCU_UL(6)
#define RBA_REG_FCCU_RF_Ex_RFE6_LEN                                        RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Ex_RFE7 (RW) */
#define RBA_REG_FCCU_RF_Ex_RFE7_POS                                        RBA_REG_FCCU_UL(7)
#define RBA_REG_FCCU_RF_Ex_RFE7_LEN                                        RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Ex_RFE8 (RW) */
#define RBA_REG_FCCU_RF_Ex_RFE8_POS                                        RBA_REG_FCCU_UL(8)
#define RBA_REG_FCCU_RF_Ex_RFE8_LEN                                        RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Ex_RFE9 (RW) */
#define RBA_REG_FCCU_RF_Ex_RFE9_POS                                        RBA_REG_FCCU_UL(9)
#define RBA_REG_FCCU_RF_Ex_RFE9_LEN                                        RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Ex_RFE10 (RW) */
#define RBA_REG_FCCU_RF_Ex_RFE10_POS                                       RBA_REG_FCCU_UL(10)
#define RBA_REG_FCCU_RF_Ex_RFE10_LEN                                       RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Ex_RFE11 (RW) */
#define RBA_REG_FCCU_RF_Ex_RFE11_POS                                       RBA_REG_FCCU_UL(11)
#define RBA_REG_FCCU_RF_Ex_RFE11_LEN                                       RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Ex_RFE12 (RW) */
#define RBA_REG_FCCU_RF_Ex_RFE12_POS                                       RBA_REG_FCCU_UL(12)
#define RBA_REG_FCCU_RF_Ex_RFE12_LEN                                       RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Ex_RFE13 (RW) */
#define RBA_REG_FCCU_RF_Ex_RFE13_POS                                       RBA_REG_FCCU_UL(13)
#define RBA_REG_FCCU_RF_Ex_RFE13_LEN                                       RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Ex_RFE14 (RW) */
#define RBA_REG_FCCU_RF_Ex_RFE14_POS                                       RBA_REG_FCCU_UL(14)
#define RBA_REG_FCCU_RF_Ex_RFE14_LEN                                       RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Ex_RFE15 (RW) */
#define RBA_REG_FCCU_RF_Ex_RFE15_POS                                       RBA_REG_FCCU_UL(15)
#define RBA_REG_FCCU_RF_Ex_RFE15_LEN                                       RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Ex_RFE16 (RW) */
#define RBA_REG_FCCU_RF_Ex_RFE16_POS                                       RBA_REG_FCCU_UL(16)
#define RBA_REG_FCCU_RF_Ex_RFE16_LEN                                       RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Ex_RFE17 (RW) */
#define RBA_REG_FCCU_RF_Ex_RFE17_POS                                       RBA_REG_FCCU_UL(17)
#define RBA_REG_FCCU_RF_Ex_RFE17_LEN                                       RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Ex_RFE18 (RW) */
#define RBA_REG_FCCU_RF_Ex_RFE18_POS                                       RBA_REG_FCCU_UL(18)
#define RBA_REG_FCCU_RF_Ex_RFE18_LEN                                       RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Ex_RFE19 (RW) */
#define RBA_REG_FCCU_RF_Ex_RFE19_POS                                       RBA_REG_FCCU_UL(19)
#define RBA_REG_FCCU_RF_Ex_RFE19_LEN                                       RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Ex_RFE20 (RW) */
#define RBA_REG_FCCU_RF_Ex_RFE20_POS                                       RBA_REG_FCCU_UL(20)
#define RBA_REG_FCCU_RF_Ex_RFE20_LEN                                       RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Ex_RFE21 (RW) */
#define RBA_REG_FCCU_RF_Ex_RFE21_POS                                       RBA_REG_FCCU_UL(21)
#define RBA_REG_FCCU_RF_Ex_RFE21_LEN                                       RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Ex_RFE22 (RW) */
#define RBA_REG_FCCU_RF_Ex_RFE22_POS                                       RBA_REG_FCCU_UL(22)
#define RBA_REG_FCCU_RF_Ex_RFE22_LEN                                       RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Ex_RFE23 (RW) */
#define RBA_REG_FCCU_RF_Ex_RFE23_POS                                       RBA_REG_FCCU_UL(23)
#define RBA_REG_FCCU_RF_Ex_RFE23_LEN                                       RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Ex_RFE24 (RW) */
#define RBA_REG_FCCU_RF_Ex_RFE24_POS                                       RBA_REG_FCCU_UL(24)
#define RBA_REG_FCCU_RF_Ex_RFE24_LEN                                       RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Ex_RFE25 (RW) */
#define RBA_REG_FCCU_RF_Ex_RFE25_POS                                       RBA_REG_FCCU_UL(25)
#define RBA_REG_FCCU_RF_Ex_RFE25_LEN                                       RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Ex_RFE26 (RW) */
#define RBA_REG_FCCU_RF_Ex_RFE26_POS                                       RBA_REG_FCCU_UL(26)
#define RBA_REG_FCCU_RF_Ex_RFE26_LEN                                       RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Ex_RFE27 (RW) */
#define RBA_REG_FCCU_RF_Ex_RFE27_POS                                       RBA_REG_FCCU_UL(27)
#define RBA_REG_FCCU_RF_Ex_RFE27_LEN                                       RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Ex_RFE28 (RW) */
#define RBA_REG_FCCU_RF_Ex_RFE28_POS                                       RBA_REG_FCCU_UL(28)
#define RBA_REG_FCCU_RF_Ex_RFE28_LEN                                       RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Ex_RFE29 (RW) */
#define RBA_REG_FCCU_RF_Ex_RFE29_POS                                       RBA_REG_FCCU_UL(29)
#define RBA_REG_FCCU_RF_Ex_RFE29_LEN                                       RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Ex_RFE30 (RW) */
#define RBA_REG_FCCU_RF_Ex_RFE30_POS                                       RBA_REG_FCCU_UL(30)
#define RBA_REG_FCCU_RF_Ex_RFE30_LEN                                       RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_Ex_RFE31 (RW) */
#define RBA_REG_FCCU_RF_Ex_RFE31_POS                                       RBA_REG_FCCU_UL(31)
#define RBA_REG_FCCU_RF_Ex_RFE31_LEN                                       RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_TOEx_RFTOE0 (RW) */
#define RBA_REG_FCCU_RF_TOEx_RFTOE0_POS                                    RBA_REG_FCCU_UL(0)
#define RBA_REG_FCCU_RF_TOEx_RFTOE0_LEN                                    RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_TOEx_RFTOE1 (RW) */
#define RBA_REG_FCCU_RF_TOEx_RFTOE1_POS                                    RBA_REG_FCCU_UL(1)
#define RBA_REG_FCCU_RF_TOEx_RFTOE1_LEN                                    RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_TOEx_RFTOE2 (RW) */
#define RBA_REG_FCCU_RF_TOEx_RFTOE2_POS                                    RBA_REG_FCCU_UL(2)
#define RBA_REG_FCCU_RF_TOEx_RFTOE2_LEN                                    RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_TOEx_RFTOE3 (RW) */
#define RBA_REG_FCCU_RF_TOEx_RFTOE3_POS                                    RBA_REG_FCCU_UL(3)
#define RBA_REG_FCCU_RF_TOEx_RFTOE3_LEN                                    RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_TOEx_RFTOE4 (RW) */
#define RBA_REG_FCCU_RF_TOEx_RFTOE4_POS                                    RBA_REG_FCCU_UL(4)
#define RBA_REG_FCCU_RF_TOEx_RFTOE4_LEN                                    RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_TOEx_RFTOE5 (RW) */
#define RBA_REG_FCCU_RF_TOEx_RFTOE5_POS                                    RBA_REG_FCCU_UL(5)
#define RBA_REG_FCCU_RF_TOEx_RFTOE5_LEN                                    RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_TOEx_RFTOE6 (RW) */
#define RBA_REG_FCCU_RF_TOEx_RFTOE6_POS                                    RBA_REG_FCCU_UL(6)
#define RBA_REG_FCCU_RF_TOEx_RFTOE6_LEN                                    RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_TOEx_RFTOE7 (RW) */
#define RBA_REG_FCCU_RF_TOEx_RFTOE7_POS                                    RBA_REG_FCCU_UL(7)
#define RBA_REG_FCCU_RF_TOEx_RFTOE7_LEN                                    RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_TOEx_RFTOE8 (RW) */
#define RBA_REG_FCCU_RF_TOEx_RFTOE8_POS                                    RBA_REG_FCCU_UL(8)
#define RBA_REG_FCCU_RF_TOEx_RFTOE8_LEN                                    RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_TOEx_RFTOE9 (RW) */
#define RBA_REG_FCCU_RF_TOEx_RFTOE9_POS                                    RBA_REG_FCCU_UL(9)
#define RBA_REG_FCCU_RF_TOEx_RFTOE9_LEN                                    RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_TOEx_RFTOE10 (RW) */
#define RBA_REG_FCCU_RF_TOEx_RFTOE10_POS                                   RBA_REG_FCCU_UL(10)
#define RBA_REG_FCCU_RF_TOEx_RFTOE10_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_TOEx_RFTOE11 (RW) */
#define RBA_REG_FCCU_RF_TOEx_RFTOE11_POS                                   RBA_REG_FCCU_UL(11)
#define RBA_REG_FCCU_RF_TOEx_RFTOE11_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_TOEx_RFTOE12 (RW) */
#define RBA_REG_FCCU_RF_TOEx_RFTOE12_POS                                   RBA_REG_FCCU_UL(12)
#define RBA_REG_FCCU_RF_TOEx_RFTOE12_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_TOEx_RFTOE13 (RW) */
#define RBA_REG_FCCU_RF_TOEx_RFTOE13_POS                                   RBA_REG_FCCU_UL(13)
#define RBA_REG_FCCU_RF_TOEx_RFTOE13_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_TOEx_RFTOE14 (RW) */
#define RBA_REG_FCCU_RF_TOEx_RFTOE14_POS                                   RBA_REG_FCCU_UL(14)
#define RBA_REG_FCCU_RF_TOEx_RFTOE14_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_TOEx_RFTOE15 (RW) */
#define RBA_REG_FCCU_RF_TOEx_RFTOE15_POS                                   RBA_REG_FCCU_UL(15)
#define RBA_REG_FCCU_RF_TOEx_RFTOE15_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_TOEx_RFTOE16 (RW) */
#define RBA_REG_FCCU_RF_TOEx_RFTOE16_POS                                   RBA_REG_FCCU_UL(16)
#define RBA_REG_FCCU_RF_TOEx_RFTOE16_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_TOEx_RFTOE17 (RW) */
#define RBA_REG_FCCU_RF_TOEx_RFTOE17_POS                                   RBA_REG_FCCU_UL(17)
#define RBA_REG_FCCU_RF_TOEx_RFTOE17_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_TOEx_RFTOE18 (RW) */
#define RBA_REG_FCCU_RF_TOEx_RFTOE18_POS                                   RBA_REG_FCCU_UL(18)
#define RBA_REG_FCCU_RF_TOEx_RFTOE18_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_TOEx_RFTOE19 (RW) */
#define RBA_REG_FCCU_RF_TOEx_RFTOE19_POS                                   RBA_REG_FCCU_UL(19)
#define RBA_REG_FCCU_RF_TOEx_RFTOE19_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_TOEx_RFTOE20 (RW) */
#define RBA_REG_FCCU_RF_TOEx_RFTOE20_POS                                   RBA_REG_FCCU_UL(20)
#define RBA_REG_FCCU_RF_TOEx_RFTOE20_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_TOEx_RFTOE21 (RW) */
#define RBA_REG_FCCU_RF_TOEx_RFTOE21_POS                                   RBA_REG_FCCU_UL(21)
#define RBA_REG_FCCU_RF_TOEx_RFTOE21_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_TOEx_RFTOE22 (RW) */
#define RBA_REG_FCCU_RF_TOEx_RFTOE22_POS                                   RBA_REG_FCCU_UL(22)
#define RBA_REG_FCCU_RF_TOEx_RFTOE22_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_TOEx_RFTOE23 (RW) */
#define RBA_REG_FCCU_RF_TOEx_RFTOE23_POS                                   RBA_REG_FCCU_UL(23)
#define RBA_REG_FCCU_RF_TOEx_RFTOE23_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_TOEx_RFTOE24 (RW) */
#define RBA_REG_FCCU_RF_TOEx_RFTOE24_POS                                   RBA_REG_FCCU_UL(24)
#define RBA_REG_FCCU_RF_TOEx_RFTOE24_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_TOEx_RFTOE25 (RW) */
#define RBA_REG_FCCU_RF_TOEx_RFTOE25_POS                                   RBA_REG_FCCU_UL(25)
#define RBA_REG_FCCU_RF_TOEx_RFTOE25_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_TOEx_RFTOE26 (RW) */
#define RBA_REG_FCCU_RF_TOEx_RFTOE26_POS                                   RBA_REG_FCCU_UL(26)
#define RBA_REG_FCCU_RF_TOEx_RFTOE26_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_TOEx_RFTOE27 (RW) */
#define RBA_REG_FCCU_RF_TOEx_RFTOE27_POS                                   RBA_REG_FCCU_UL(27)
#define RBA_REG_FCCU_RF_TOEx_RFTOE27_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_TOEx_RFTOE28 (RW) */
#define RBA_REG_FCCU_RF_TOEx_RFTOE28_POS                                   RBA_REG_FCCU_UL(28)
#define RBA_REG_FCCU_RF_TOEx_RFTOE28_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_TOEx_RFTOE29 (RW) */
#define RBA_REG_FCCU_RF_TOEx_RFTOE29_POS                                   RBA_REG_FCCU_UL(29)
#define RBA_REG_FCCU_RF_TOEx_RFTOE29_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_TOEx_RFTOE30 (RW) */
#define RBA_REG_FCCU_RF_TOEx_RFTOE30_POS                                   RBA_REG_FCCU_UL(30)
#define RBA_REG_FCCU_RF_TOEx_RFTOE30_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_TOEx_RFTOE31 (RW) */
#define RBA_REG_FCCU_RF_TOEx_RFTOE31_POS                                   RBA_REG_FCCU_UL(31)
#define RBA_REG_FCCU_RF_TOEx_RFTOE31_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN0 (RW) */
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN0_POS                              RBA_REG_FCCU_UL(0)
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN0_LEN                              RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN1 (RW) */
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN1_POS                              RBA_REG_FCCU_UL(1)
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN1_LEN                              RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN2 (RW) */
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN2_POS                              RBA_REG_FCCU_UL(2)
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN2_LEN                              RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN3 (RW) */
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN3_POS                              RBA_REG_FCCU_UL(3)
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN3_LEN                              RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN4 (RW) */
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN4_POS                              RBA_REG_FCCU_UL(4)
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN4_LEN                              RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN5 (RW) */
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN5_POS                              RBA_REG_FCCU_UL(5)
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN5_LEN                              RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN6 (RW) */
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN6_POS                              RBA_REG_FCCU_UL(6)
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN6_LEN                              RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN7 (RW) */
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN7_POS                              RBA_REG_FCCU_UL(7)
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN7_LEN                              RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN8 (RW) */
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN8_POS                              RBA_REG_FCCU_UL(8)
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN8_LEN                              RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN9 (RW) */
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN9_POS                              RBA_REG_FCCU_UL(9)
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN9_LEN                              RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN10 (RW) */
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN10_POS                             RBA_REG_FCCU_UL(10)
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN10_LEN                             RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN11 (RW) */
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN11_POS                             RBA_REG_FCCU_UL(11)
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN11_LEN                             RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN12 (RW) */
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN12_POS                             RBA_REG_FCCU_UL(12)
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN12_LEN                             RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN13 (RW) */
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN13_POS                             RBA_REG_FCCU_UL(13)
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN13_LEN                             RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN14 (RW) */
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN14_POS                             RBA_REG_FCCU_UL(14)
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN14_LEN                             RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN15 (RW) */
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN15_POS                             RBA_REG_FCCU_UL(15)
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN15_LEN                             RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN16 (RW) */
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN16_POS                             RBA_REG_FCCU_UL(16)
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN16_LEN                             RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN17 (RW) */
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN17_POS                             RBA_REG_FCCU_UL(17)
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN17_LEN                             RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN18 (RW) */
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN18_POS                             RBA_REG_FCCU_UL(18)
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN18_LEN                             RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN19 (RW) */
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN19_POS                             RBA_REG_FCCU_UL(19)
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN19_LEN                             RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN20 (RW) */
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN20_POS                             RBA_REG_FCCU_UL(20)
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN20_LEN                             RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN21 (RW) */
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN21_POS                             RBA_REG_FCCU_UL(21)
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN21_LEN                             RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN22 (RW) */
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN22_POS                             RBA_REG_FCCU_UL(22)
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN22_LEN                             RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN23 (RW) */
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN23_POS                             RBA_REG_FCCU_UL(23)
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN23_LEN                             RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN24 (RW) */
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN24_POS                             RBA_REG_FCCU_UL(24)
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN24_LEN                             RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN25 (RW) */
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN25_POS                             RBA_REG_FCCU_UL(25)
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN25_LEN                             RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN26 (RW) */
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN26_POS                             RBA_REG_FCCU_UL(26)
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN26_LEN                             RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN27 (RW) */
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN27_POS                             RBA_REG_FCCU_UL(27)
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN27_LEN                             RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN28 (RW) */
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN28_POS                             RBA_REG_FCCU_UL(28)
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN28_LEN                             RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN29 (RW) */
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN29_POS                             RBA_REG_FCCU_UL(29)
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN29_LEN                             RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN30 (RW) */
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN30_POS                             RBA_REG_FCCU_UL(30)
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN30_LEN                             RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN31 (RW) */
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN31_POS                             RBA_REG_FCCU_UL(31)
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQEN31_LEN                             RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NMI_ENx_NMIEN0 (RW) */
#define RBA_REG_FCCU_NMI_ENx_NMIEN0_POS                                    RBA_REG_FCCU_UL(0)
#define RBA_REG_FCCU_NMI_ENx_NMIEN0_LEN                                    RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NMI_ENx_NMIEN1 (RW) */
#define RBA_REG_FCCU_NMI_ENx_NMIEN1_POS                                    RBA_REG_FCCU_UL(1)
#define RBA_REG_FCCU_NMI_ENx_NMIEN1_LEN                                    RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NMI_ENx_NMIEN2 (RW) */
#define RBA_REG_FCCU_NMI_ENx_NMIEN2_POS                                    RBA_REG_FCCU_UL(2)
#define RBA_REG_FCCU_NMI_ENx_NMIEN2_LEN                                    RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NMI_ENx_NMIEN3 (RW) */
#define RBA_REG_FCCU_NMI_ENx_NMIEN3_POS                                    RBA_REG_FCCU_UL(3)
#define RBA_REG_FCCU_NMI_ENx_NMIEN3_LEN                                    RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NMI_ENx_NMIEN4 (RW) */
#define RBA_REG_FCCU_NMI_ENx_NMIEN4_POS                                    RBA_REG_FCCU_UL(4)
#define RBA_REG_FCCU_NMI_ENx_NMIEN4_LEN                                    RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NMI_ENx_NMIEN5 (RW) */
#define RBA_REG_FCCU_NMI_ENx_NMIEN5_POS                                    RBA_REG_FCCU_UL(5)
#define RBA_REG_FCCU_NMI_ENx_NMIEN5_LEN                                    RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NMI_ENx_NMIEN6 (RW) */
#define RBA_REG_FCCU_NMI_ENx_NMIEN6_POS                                    RBA_REG_FCCU_UL(6)
#define RBA_REG_FCCU_NMI_ENx_NMIEN6_LEN                                    RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NMI_ENx_NMIEN7 (RW) */
#define RBA_REG_FCCU_NMI_ENx_NMIEN7_POS                                    RBA_REG_FCCU_UL(7)
#define RBA_REG_FCCU_NMI_ENx_NMIEN7_LEN                                    RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NMI_ENx_NMIEN8 (RW) */
#define RBA_REG_FCCU_NMI_ENx_NMIEN8_POS                                    RBA_REG_FCCU_UL(8)
#define RBA_REG_FCCU_NMI_ENx_NMIEN8_LEN                                    RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NMI_ENx_NMIEN9 (RW) */
#define RBA_REG_FCCU_NMI_ENx_NMIEN9_POS                                    RBA_REG_FCCU_UL(9)
#define RBA_REG_FCCU_NMI_ENx_NMIEN9_LEN                                    RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NMI_ENx_NMIEN10 (RW) */
#define RBA_REG_FCCU_NMI_ENx_NMIEN10_POS                                   RBA_REG_FCCU_UL(10)
#define RBA_REG_FCCU_NMI_ENx_NMIEN10_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NMI_ENx_NMIEN11 (RW) */
#define RBA_REG_FCCU_NMI_ENx_NMIEN11_POS                                   RBA_REG_FCCU_UL(11)
#define RBA_REG_FCCU_NMI_ENx_NMIEN11_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NMI_ENx_NMIEN12 (RW) */
#define RBA_REG_FCCU_NMI_ENx_NMIEN12_POS                                   RBA_REG_FCCU_UL(12)
#define RBA_REG_FCCU_NMI_ENx_NMIEN12_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NMI_ENx_NMIEN13 (RW) */
#define RBA_REG_FCCU_NMI_ENx_NMIEN13_POS                                   RBA_REG_FCCU_UL(13)
#define RBA_REG_FCCU_NMI_ENx_NMIEN13_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NMI_ENx_NMIEN14 (RW) */
#define RBA_REG_FCCU_NMI_ENx_NMIEN14_POS                                   RBA_REG_FCCU_UL(14)
#define RBA_REG_FCCU_NMI_ENx_NMIEN14_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NMI_ENx_NMIEN15 (RW) */
#define RBA_REG_FCCU_NMI_ENx_NMIEN15_POS                                   RBA_REG_FCCU_UL(15)
#define RBA_REG_FCCU_NMI_ENx_NMIEN15_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NMI_ENx_NMIEN16 (RW) */
#define RBA_REG_FCCU_NMI_ENx_NMIEN16_POS                                   RBA_REG_FCCU_UL(16)
#define RBA_REG_FCCU_NMI_ENx_NMIEN16_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NMI_ENx_NMIEN17 (RW) */
#define RBA_REG_FCCU_NMI_ENx_NMIEN17_POS                                   RBA_REG_FCCU_UL(17)
#define RBA_REG_FCCU_NMI_ENx_NMIEN17_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NMI_ENx_NMIEN18 (RW) */
#define RBA_REG_FCCU_NMI_ENx_NMIEN18_POS                                   RBA_REG_FCCU_UL(18)
#define RBA_REG_FCCU_NMI_ENx_NMIEN18_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NMI_ENx_NMIEN19 (RW) */
#define RBA_REG_FCCU_NMI_ENx_NMIEN19_POS                                   RBA_REG_FCCU_UL(19)
#define RBA_REG_FCCU_NMI_ENx_NMIEN19_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NMI_ENx_NMIEN20 (RW) */
#define RBA_REG_FCCU_NMI_ENx_NMIEN20_POS                                   RBA_REG_FCCU_UL(20)
#define RBA_REG_FCCU_NMI_ENx_NMIEN20_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NMI_ENx_NMIEN21 (RW) */
#define RBA_REG_FCCU_NMI_ENx_NMIEN21_POS                                   RBA_REG_FCCU_UL(21)
#define RBA_REG_FCCU_NMI_ENx_NMIEN21_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NMI_ENx_NMIEN22 (RW) */
#define RBA_REG_FCCU_NMI_ENx_NMIEN22_POS                                   RBA_REG_FCCU_UL(22)
#define RBA_REG_FCCU_NMI_ENx_NMIEN22_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NMI_ENx_NMIEN23 (RW) */
#define RBA_REG_FCCU_NMI_ENx_NMIEN23_POS                                   RBA_REG_FCCU_UL(23)
#define RBA_REG_FCCU_NMI_ENx_NMIEN23_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NMI_ENx_NMIEN24 (RW) */
#define RBA_REG_FCCU_NMI_ENx_NMIEN24_POS                                   RBA_REG_FCCU_UL(24)
#define RBA_REG_FCCU_NMI_ENx_NMIEN24_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NMI_ENx_NMIEN25 (RW) */
#define RBA_REG_FCCU_NMI_ENx_NMIEN25_POS                                   RBA_REG_FCCU_UL(25)
#define RBA_REG_FCCU_NMI_ENx_NMIEN25_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NMI_ENx_NMIEN26 (RW) */
#define RBA_REG_FCCU_NMI_ENx_NMIEN26_POS                                   RBA_REG_FCCU_UL(26)
#define RBA_REG_FCCU_NMI_ENx_NMIEN26_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NMI_ENx_NMIEN27 (RW) */
#define RBA_REG_FCCU_NMI_ENx_NMIEN27_POS                                   RBA_REG_FCCU_UL(27)
#define RBA_REG_FCCU_NMI_ENx_NMIEN27_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NMI_ENx_NMIEN28 (RW) */
#define RBA_REG_FCCU_NMI_ENx_NMIEN28_POS                                   RBA_REG_FCCU_UL(28)
#define RBA_REG_FCCU_NMI_ENx_NMIEN28_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NMI_ENx_NMIEN29 (RW) */
#define RBA_REG_FCCU_NMI_ENx_NMIEN29_POS                                   RBA_REG_FCCU_UL(29)
#define RBA_REG_FCCU_NMI_ENx_NMIEN29_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NMI_ENx_NMIEN30 (RW) */
#define RBA_REG_FCCU_NMI_ENx_NMIEN30_POS                                   RBA_REG_FCCU_UL(30)
#define RBA_REG_FCCU_NMI_ENx_NMIEN30_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_NMI_ENx_NMIEN31 (RW) */
#define RBA_REG_FCCU_NMI_ENx_NMIEN31_POS                                   RBA_REG_FCCU_UL(31)
#define RBA_REG_FCCU_NMI_ENx_NMIEN31_LEN                                   RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN0 (RW) */
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN0_POS                              RBA_REG_FCCU_UL(0)
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN0_LEN                              RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN1 (RW) */
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN1_POS                              RBA_REG_FCCU_UL(1)
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN1_LEN                              RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN2 (RW) */
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN2_POS                              RBA_REG_FCCU_UL(2)
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN2_LEN                              RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN3 (RW) */
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN3_POS                              RBA_REG_FCCU_UL(3)
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN3_LEN                              RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN4 (RW) */
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN4_POS                              RBA_REG_FCCU_UL(4)
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN4_LEN                              RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN5 (RW) */
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN5_POS                              RBA_REG_FCCU_UL(5)
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN5_LEN                              RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN6 (RW) */
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN6_POS                              RBA_REG_FCCU_UL(6)
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN6_LEN                              RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN7 (RW) */
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN7_POS                              RBA_REG_FCCU_UL(7)
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN7_LEN                              RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN8 (RW) */
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN8_POS                              RBA_REG_FCCU_UL(8)
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN8_LEN                              RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN9 (RW) */
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN9_POS                              RBA_REG_FCCU_UL(9)
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN9_LEN                              RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN10 (RW) */
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN10_POS                             RBA_REG_FCCU_UL(10)
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN10_LEN                             RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN11 (RW) */
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN11_POS                             RBA_REG_FCCU_UL(11)
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN11_LEN                             RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN12 (RW) */
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN12_POS                             RBA_REG_FCCU_UL(12)
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN12_LEN                             RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN13 (RW) */
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN13_POS                             RBA_REG_FCCU_UL(13)
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN13_LEN                             RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN14 (RW) */
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN14_POS                             RBA_REG_FCCU_UL(14)
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN14_LEN                             RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN15 (RW) */
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN15_POS                             RBA_REG_FCCU_UL(15)
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN15_LEN                             RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN16 (RW) */
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN16_POS                             RBA_REG_FCCU_UL(16)
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN16_LEN                             RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN17 (RW) */
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN17_POS                             RBA_REG_FCCU_UL(17)
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN17_LEN                             RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN18 (RW) */
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN18_POS                             RBA_REG_FCCU_UL(18)
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN18_LEN                             RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN19 (RW) */
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN19_POS                             RBA_REG_FCCU_UL(19)
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN19_LEN                             RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN20 (RW) */
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN20_POS                             RBA_REG_FCCU_UL(20)
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN20_LEN                             RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN21 (RW) */
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN21_POS                             RBA_REG_FCCU_UL(21)
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN21_LEN                             RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN22 (RW) */
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN22_POS                             RBA_REG_FCCU_UL(22)
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN22_LEN                             RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN23 (RW) */
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN23_POS                             RBA_REG_FCCU_UL(23)
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN23_LEN                             RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN24 (RW) */
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN24_POS                             RBA_REG_FCCU_UL(24)
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN24_LEN                             RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN25 (RW) */
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN25_POS                             RBA_REG_FCCU_UL(25)
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN25_LEN                             RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN26 (RW) */
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN26_POS                             RBA_REG_FCCU_UL(26)
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN26_LEN                             RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN27 (RW) */
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN27_POS                             RBA_REG_FCCU_UL(27)
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN27_LEN                             RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN28 (RW) */
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN28_POS                             RBA_REG_FCCU_UL(28)
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN28_LEN                             RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN29 (RW) */
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN29_POS                             RBA_REG_FCCU_UL(29)
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN29_LEN                             RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN30 (RW) */
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN30_POS                             RBA_REG_FCCU_UL(30)
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN30_LEN                             RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN31 (RW) */
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN31_POS                             RBA_REG_FCCU_UL(31)
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTEN31_LEN                             RBA_REG_FCCU_UL(1)

/* End of Compatibility Macros */

/* RBA_REG_FCCU_CTRL_OPR (RW) */
#define RBA_REG_FCCU_CTRL_OPR_POS                                          RBA_REG_FCCU_UL(0)
#define RBA_REG_FCCU_CTRL_OPR_LEN                                          RBA_REG_FCCU_UL(5)

/* RBA_REG_FCCU_CTRL_OPS (RO) */
#define RBA_REG_FCCU_CTRL_OPS_POS                                          RBA_REG_FCCU_UL(6)
#define RBA_REG_FCCU_CTRL_OPS_LEN                                          RBA_REG_FCCU_UL(2)

/* RBA_REG_FCCU_CTRL_DEBUG (RW) */
#define RBA_REG_FCCU_CTRL_DEBUG_POS                                        RBA_REG_FCCU_UL(9)
#define RBA_REG_FCCU_CTRL_DEBUG_LEN                                        RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_CTRL_FILTER_WIDTH (RW) */
#define RBA_REG_FCCU_CTRL_FILTER_WIDTH_POS                                 RBA_REG_FCCU_UL(29)
#define RBA_REG_FCCU_CTRL_FILTER_WIDTH_LEN                                 RBA_REG_FCCU_UL(2)

/* RBA_REG_FCCU_CTRL_FILTER_BYPASS (RW) */
#define RBA_REG_FCCU_CTRL_FILTER_BYPASS_POS                                RBA_REG_FCCU_UL(31)
#define RBA_REG_FCCU_CTRL_FILTER_BYPASS_LEN                                RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_CTRLK_CTRLK (WO) */
#define RBA_REG_FCCU_CTRLK_CTRLK_POS                                       RBA_REG_FCCU_UL(0)
#define RBA_REG_FCCU_CTRLK_CTRLK_LEN                                       RBA_REG_FCCU_UL(32)

/* RBA_REG_FCCU_CFG_FOM (RW) */
#define RBA_REG_FCCU_CFG_FOM_POS                                           RBA_REG_FCCU_UL(6)
#define RBA_REG_FCCU_CFG_FOM_LEN                                           RBA_REG_FCCU_UL(3)

/* RBA_REG_FCCU_CFG_PS (RW) */
#define RBA_REG_FCCU_CFG_PS_POS                                            RBA_REG_FCCU_UL(9)
#define RBA_REG_FCCU_CFG_PS_LEN                                            RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_CFG_SM (RW) */
#define RBA_REG_FCCU_CFG_SM_POS                                            RBA_REG_FCCU_UL(10)
#define RBA_REG_FCCU_CFG_SM_LEN                                            RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_CFG_OD (RW) */
#define RBA_REG_FCCU_CFG_OD_POS                                            RBA_REG_FCCU_UL(12)
#define RBA_REG_FCCU_CFG_OD_LEN                                            RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_CFG_FCCU_SET_CLEAR (RW) */
#define RBA_REG_FCCU_CFG_FCCU_SET_CLEAR_POS                                RBA_REG_FCCU_UL(22)
#define RBA_REG_FCCU_CFG_FCCU_SET_CLEAR_LEN                                RBA_REG_FCCU_UL(2)

/* RBA_REG_FCCU_CFG_FCCU_SET_AFTER_RESET (RW) */
#define RBA_REG_FCCU_CFG_FCCU_SET_AFTER_RESET_POS                          RBA_REG_FCCU_UL(24)
#define RBA_REG_FCCU_CFG_FCCU_SET_AFTER_RESET_LEN                          RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_RF_CFGx_RFCx (RW) */
#define RBA_REG_FCCU_RF_CFGx_RFCx_POS                                      RBA_REG_FCCU_UL(0)
#define RBA_REG_FCCU_RF_CFGx_RFCx_LEN                                      RBA_REG_FCCU_UL(32)

/* RBA_REG_FCCU_RFS_CFGx_RFSCx (RW) */
#define RBA_REG_FCCU_RFS_CFGx_RFSCx_POS                                    RBA_REG_FCCU_UL(0)
#define RBA_REG_FCCU_RFS_CFGx_RFSCx_LEN                                    RBA_REG_FCCU_UL(32)

/* RBA_REG_FCCU_RF_Sx_RF_Sx (W1C) */
#define RBA_REG_FCCU_RF_Sx_RF_Sx_POS                                       RBA_REG_FCCU_UL(0)
#define RBA_REG_FCCU_RF_Sx_RF_Sx_LEN                                       RBA_REG_FCCU_UL(32)

/* RBA_REG_FCCU_RFK_RFK (WORZ) */
#define RBA_REG_FCCU_RFK_RFK_POS                                           RBA_REG_FCCU_UL(0)
#define RBA_REG_FCCU_RFK_RFK_LEN                                           RBA_REG_FCCU_UL(32)

/* RBA_REG_FCCU_RF_Ex_REFx (RW) */
#define RBA_REG_FCCU_RF_Ex_REFx_POS                                        RBA_REG_FCCU_UL(0)
#define RBA_REG_FCCU_RF_Ex_REFx_LEN                                        RBA_REG_FCCU_UL(32)

/* RBA_REG_FCCU_RF_TOEx_RFTOEx (RW) */
#define RBA_REG_FCCU_RF_TOEx_RFTOEx_POS                                    RBA_REG_FCCU_UL(0)
#define RBA_REG_FCCU_RF_TOEx_RFTOEx_LEN                                    RBA_REG_FCCU_UL(32)

/* RBA_REG_FCCU_RF_TO_TO (RW) */
#define RBA_REG_FCCU_RF_TO_TO_POS                                          RBA_REG_FCCU_UL(0)
#define RBA_REG_FCCU_RF_TO_TO_LEN                                          RBA_REG_FCCU_UL(32)

/* RBA_REG_FCCU_CFG_TO_TO (RW) */
#define RBA_REG_FCCU_CFG_TO_TO_POS                                         RBA_REG_FCCU_UL(0)
#define RBA_REG_FCCU_CFG_TO_TO_LEN                                         RBA_REG_FCCU_UL(3)

/* RBA_REG_FCCU_EINOUT_EOUT0 (RW) */
#define RBA_REG_FCCU_EINOUT_EOUT0_POS                                      RBA_REG_FCCU_UL(0)
#define RBA_REG_FCCU_EINOUT_EOUT0_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_EINOUT_EOUT1 (RW) */
#define RBA_REG_FCCU_EINOUT_EOUT1_POS                                      RBA_REG_FCCU_UL(1)
#define RBA_REG_FCCU_EINOUT_EOUT1_LEN                                      RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_EINOUT_EIN0 (RO) */
#define RBA_REG_FCCU_EINOUT_EIN0_POS                                       RBA_REG_FCCU_UL(4)
#define RBA_REG_FCCU_EINOUT_EIN0_LEN                                       RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_EINOUT_EIN1 (RO) */
#define RBA_REG_FCCU_EINOUT_EIN1_POS                                       RBA_REG_FCCU_UL(5)
#define RBA_REG_FCCU_EINOUT_EIN1_LEN                                       RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_STAT_STATUS (RO) */
#define RBA_REG_FCCU_STAT_STATUS_POS                                       RBA_REG_FCCU_UL(0)
#define RBA_REG_FCCU_STAT_STATUS_LEN                                       RBA_REG_FCCU_UL(3)

/* RBA_REG_FCCU_STAT_ESTAT (RW) */
#define RBA_REG_FCCU_STAT_ESTAT_POS                                        RBA_REG_FCCU_UL(3)
#define RBA_REG_FCCU_STAT_ESTAT_LEN                                        RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_STAT_PHYSICERRORPIN (RO) */
#define RBA_REG_FCCU_STAT_PHYSICERRORPIN_POS                               RBA_REG_FCCU_UL(4)
#define RBA_REG_FCCU_STAT_PHYSICERRORPIN_LEN                               RBA_REG_FCCU_UL(2)

/* RBA_REG_FCCU_N2AF_STATUS_NAFS (RO) */
#define RBA_REG_FCCU_N2AF_STATUS_NAFS_POS                                  RBA_REG_FCCU_UL(0)
#define RBA_REG_FCCU_N2AF_STATUS_NAFS_LEN                                  RBA_REG_FCCU_UL(8)

/* RBA_REG_FCCU_A2FF_STATUS_AFFS (RW) */
#define RBA_REG_FCCU_A2FF_STATUS_AFFS_POS                                  RBA_REG_FCCU_UL(0)
#define RBA_REG_FCCU_A2FF_STATUS_AFFS_LEN                                  RBA_REG_FCCU_UL(8)

/* RBA_REG_FCCU_A2FF_STATUS_AF_SRC (RW) */
#define RBA_REG_FCCU_A2FF_STATUS_AF_SRC_POS                                RBA_REG_FCCU_UL(8)
#define RBA_REG_FCCU_A2FF_STATUS_AF_SRC_LEN                                RBA_REG_FCCU_UL(2)

/* RBA_REG_FCCU_N2FF_STATUS_NFFS (RW) */
#define RBA_REG_FCCU_N2FF_STATUS_NFFS_POS                                  RBA_REG_FCCU_UL(0)
#define RBA_REG_FCCU_N2FF_STATUS_NFFS_LEN                                  RBA_REG_FCCU_UL(8)

/* RBA_REG_FCCU_N2FF_STATUS_NF_SRC (RW) */
#define RBA_REG_FCCU_N2FF_STATUS_NF_SRC_POS                                RBA_REG_FCCU_UL(8)
#define RBA_REG_FCCU_N2FF_STATUS_NF_SRC_LEN                                RBA_REG_FCCU_UL(2)

/* RBA_REG_FCCU_F2A_STATUS_FAFS (RO) */
#define RBA_REG_FCCU_F2A_STATUS_FAFS_POS                                   RBA_REG_FCCU_UL(0)
#define RBA_REG_FCCU_F2A_STATUS_FAFS_LEN                                   RBA_REG_FCCU_UL(8)

/* RBA_REG_FCCU_RFF_FRFC (WO) */
#define RBA_REG_FCCU_RFF_FRFC_POS                                          RBA_REG_FCCU_UL(0)
#define RBA_REG_FCCU_RFF_FRFC_LEN                                          RBA_REG_FCCU_UL(7)

/* RBA_REG_FCCU_IRQ_STAT_CFG_TO_STAT (W1C) */
#define RBA_REG_FCCU_IRQ_STAT_CFG_TO_STAT_POS                              RBA_REG_FCCU_UL(0)
#define RBA_REG_FCCU_IRQ_STAT_CFG_TO_STAT_LEN                              RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_IRQ_STAT_ALRM_STAT (RO) */
#define RBA_REG_FCCU_IRQ_STAT_ALRM_STAT_POS                                RBA_REG_FCCU_UL(1)
#define RBA_REG_FCCU_IRQ_STAT_ALRM_STAT_LEN                                RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_IRQ_STAT_NMI_STAT (RO) */
#define RBA_REG_FCCU_IRQ_STAT_NMI_STAT_POS                                 RBA_REG_FCCU_UL(2)
#define RBA_REG_FCCU_IRQ_STAT_NMI_STAT_LEN                                 RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_IRQ_EN_CFG_TO_IEN (RW) */
#define RBA_REG_FCCU_IRQ_EN_CFG_TO_IEN_POS                                 RBA_REG_FCCU_UL(0)
#define RBA_REG_FCCU_IRQ_EN_CFG_TO_IEN_LEN                                 RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_XTMR_XTMR (RO) */
#define RBA_REG_FCCU_XTMR_XTMR_POS                                         RBA_REG_FCCU_UL(0)
#define RBA_REG_FCCU_XTMR_XTMR_LEN                                         RBA_REG_FCCU_UL(32)

/* RBA_REG_FCCU_MCS_MCS0 (RO) */
#define RBA_REG_FCCU_MCS_MCS0_POS                                          RBA_REG_FCCU_UL(0)
#define RBA_REG_FCCU_MCS_MCS0_LEN                                          RBA_REG_FCCU_UL(4)

/* RBA_REG_FCCU_MCS_FS0 (RO) */
#define RBA_REG_FCCU_MCS_FS0_POS                                           RBA_REG_FCCU_UL(6)
#define RBA_REG_FCCU_MCS_FS0_LEN                                           RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_MCS_VL0 (RO) */
#define RBA_REG_FCCU_MCS_VL0_POS                                           RBA_REG_FCCU_UL(7)
#define RBA_REG_FCCU_MCS_VL0_LEN                                           RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_MCS_MCS1 (RO) */
#define RBA_REG_FCCU_MCS_MCS1_POS                                          RBA_REG_FCCU_UL(8)
#define RBA_REG_FCCU_MCS_MCS1_LEN                                          RBA_REG_FCCU_UL(4)

/* RBA_REG_FCCU_MCS_FS1 (RO) */
#define RBA_REG_FCCU_MCS_FS1_POS                                           RBA_REG_FCCU_UL(14)
#define RBA_REG_FCCU_MCS_FS1_LEN                                           RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_MCS_VL1 (RO) */
#define RBA_REG_FCCU_MCS_VL1_POS                                           RBA_REG_FCCU_UL(15)
#define RBA_REG_FCCU_MCS_VL1_LEN                                           RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_MCS_MCS2 (RO) */
#define RBA_REG_FCCU_MCS_MCS2_POS                                          RBA_REG_FCCU_UL(16)
#define RBA_REG_FCCU_MCS_MCS2_LEN                                          RBA_REG_FCCU_UL(4)

/* RBA_REG_FCCU_MCS_FS2 (RO) */
#define RBA_REG_FCCU_MCS_FS2_POS                                           RBA_REG_FCCU_UL(22)
#define RBA_REG_FCCU_MCS_FS2_LEN                                           RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_MCS_VL2 (RO) */
#define RBA_REG_FCCU_MCS_VL2_POS                                           RBA_REG_FCCU_UL(23)
#define RBA_REG_FCCU_MCS_VL2_LEN                                           RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_MCS_MCS3 (RO) */
#define RBA_REG_FCCU_MCS_MCS3_POS                                          RBA_REG_FCCU_UL(24)
#define RBA_REG_FCCU_MCS_MCS3_LEN                                          RBA_REG_FCCU_UL(4)

/* RBA_REG_FCCU_MCS_FS3 (RO) */
#define RBA_REG_FCCU_MCS_FS3_POS                                           RBA_REG_FCCU_UL(30)
#define RBA_REG_FCCU_MCS_FS3_LEN                                           RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_MCS_VL3 (RO) */
#define RBA_REG_FCCU_MCS_VL3_POS                                           RBA_REG_FCCU_UL(31)
#define RBA_REG_FCCU_MCS_VL3_LEN                                           RBA_REG_FCCU_UL(1)

/* RBA_REG_FCCU_TRANS_LOCK_TRANSKEY (WO) */
#define RBA_REG_FCCU_TRANS_LOCK_TRANSKEY_POS                               RBA_REG_FCCU_UL(0)
#define RBA_REG_FCCU_TRANS_LOCK_TRANSKEY_LEN                               RBA_REG_FCCU_UL(8)

/* RBA_REG_FCCU_PERMNT_LOCK_PERMNTKEY (WO) */
#define RBA_REG_FCCU_PERMNT_LOCK_PERMNTKEY_POS                             RBA_REG_FCCU_UL(0)
#define RBA_REG_FCCU_PERMNT_LOCK_PERMNTKEY_LEN                             RBA_REG_FCCU_UL(8)

/* RBA_REG_FCCU_DELTA_T_DELTA_T (RW) */
#define RBA_REG_FCCU_DELTA_T_DELTA_T_POS                                   RBA_REG_FCCU_UL(0)
#define RBA_REG_FCCU_DELTA_T_DELTA_T_LEN                                   RBA_REG_FCCU_UL(14)

/* RBA_REG_FCCU_IRQ_ALARM_ENx_IRQENX (RW) */
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQENX_POS                              RBA_REG_FCCU_UL(0)
#define RBA_REG_FCCU_IRQ_ALARM_ENx_IRQENX_LEN                              RBA_REG_FCCU_UL(32)

/* RBA_REG_FCCU_NMI_ENx_NMIENX (RW) */
#define RBA_REG_FCCU_NMI_ENx_NMIENX_POS                                    RBA_REG_FCCU_UL(0)
#define RBA_REG_FCCU_NMI_ENx_NMIENX_LEN                                    RBA_REG_FCCU_UL(32)

/* RBA_REG_FCCU_EOUT_SIG_ENx_EOUTENX (RW) */
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTENX_POS                              RBA_REG_FCCU_UL(0)
#define RBA_REG_FCCU_EOUT_SIG_ENx_EOUTENX_LEN                              RBA_REG_FCCU_UL(32)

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
