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

#ifndef RBA_SDMA_IFX_DEV3_H
#define RBA_SDMA_IFX_DEV3_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_SDMA_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module SDMA on TC27xA
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 CHSR;                                            //[0xF0011080] : SDMA Channel 100 Status Register
    volatile uint32 CHCR;                                            //[0xF0011084] : SDMA Channel 100 Control Register
    volatile uint32 CHICR;                                           //[0xF0011088] : SDMA Channel 100 Interrupt Control Register
    volatile uint32 ADRCR;                                           //[0xF001108C] : SDMA Channel 100 Address Control Register
    volatile uint32 SADR;                                            //[0xF0011090] : SDMA Channel 100 Source Address Register
    volatile uint32 DADR;                                            //[0xF0011094] : SDMA Channel 100 Destination Address Register
    volatile uint32 SHADR;                                           //[0xF0011098] : SDMA Channel 100 Shadow Address Register
    volatile uint32 RESERVED0[1];                                    //[0xF001109C...0xF001109F] : reserved space
} rba_Reg_SDMA_Chan_tst;

 typedef struct
{
    volatile uint32 CLC;                                             //[0xF0010000] : SDMA Sub-block 0 Clock Control Register
    volatile uint32 RESERVED0[1];                                    //[0xF0010004...0xF0010007] : reserved space
    volatile uint32 ID;                                              //[0xF0010008] : Module Identification Register
    volatile uint32 OTSS;                                            //[0xF001000C] : SDMA OCDS Trigger Set Select
    volatile uint32 RESERVED1[4];                                    //[0xF0010010...0xF001001F] : reserved space
    volatile uint32 EER;                                             //[0xF0010020] : SDMA Enable Error Register 0
    volatile uint32 ERRSR;                                           //[0xF0010024] : SDMA Error Status Register 0
    volatile uint32 CLRE;                                            //[0xF0010028] : SDMA Clear Error Register 0
    volatile uint32 RESERVED2[1];                                    //[0xF001002C...0xF001002F] : reserved space
    volatile uint32 MExSR;                                           //[0xF0010030] : SDMA Move Engine 0 Status Register
    volatile uint32 MExR;                                            //[0xF0010034] : SDMA Move Engine 0 Read Register
    volatile uint32 MExINTR;                                         //[0xF0010038] : SDMA Move Engine 0 Interrupt Set Register
    volatile uint32 MExPR;                                           //[0xF001003C] : SDMA Move Engine 0 Pattern Read Register
    volatile uint32 CHRSTRx0;                                        //[0xF0010040] : SDMA Channel Reset Request Register 00
    volatile uint32 RESERVED3[7];                                    //[0xF0010044...0xF001005F] : reserved space
    volatile uint32 SUSENRx0;                                        //[0xF0010060] : SDMA Suspend Enable Register 00
    volatile uint32 RESERVED4[1];                                    //[0xF0010064...0xF0010067] : reserved space
    volatile uint32 SUSACRx0;                                        //[0xF0010068] : SDMA Suspend Acknowledge Register 00
    volatile uint32 RESERVED5[1];                                    //[0xF001006C...0xF001006F] : reserved space
    volatile uint32 CHINTRx0;                                        //[0xF0010070] : SDMA Channel Interrupt Set Register 00
    volatile uint32 RESERVED6[3];                                    //[0xF0010074...0xF001007F] : reserved space
    rba_Reg_SDMA_Chan_tst          CH[8];
    volatile uint32 RESERVED7[478];                                  //[0xF001017C...0xF00108F7] : reserved space
    volatile uint32 ACCENx1;                                         //[0xF00108F8] : SDMA Sub-block 0 Access Enable Register 1
    volatile uint32 ACCENx0;                                         //[0xF00108FC] : SDMA Sub-block 0 Access Enable Register 0
    volatile uint32 RESERVED8[448];                                  //[0xF0010900...0xF0010FFF] : reserved space
} rba_Reg_SDMA_Sb_tst;

typedef struct
{
    volatile uint32 RESERVED0[6];                                    //[0xF0011900...0xF0012017] : reserved space
    volatile uint32 RDCRC;                                           //[0xF0012018] : SDMA Channel 000 Read Data CRC Register
    volatile uint32 SDCRC;                                           //[0xF001201C] : SDMA Channel 000 Source and Destination Address CRC Register
} rba_Reg_SDMA_Crc_tst;

typedef struct
{
    rba_Reg_SDMA_Crc_tst           CRC[8];
    volatile uint32  RESERVED0[448];
} rba_Reg_SDMA_Sb_Crc_tst;

 typedef struct
{
    rba_Reg_SDMA_Sb_tst            SB[2];
    rba_Reg_SDMA_Sb_Crc_tst        SB_CRC[2];
} rba_Reg_SDMA_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_SDMA_tst SDMA            RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_SDMA_CLC_DISR (rw) */
#define RBA_REG_SDMA_CLC_DISR_POS                                          RBA_REG_SDMA_UL(0)
#define RBA_REG_SDMA_CLC_DISR_LEN                                          RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_CLC_DISS (rh) */
#define RBA_REG_SDMA_CLC_DISS_POS                                          RBA_REG_SDMA_UL(1)
#define RBA_REG_SDMA_CLC_DISS_LEN                                          RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_CLC_EDIS (rw) */
#define RBA_REG_SDMA_CLC_EDIS_POS                                          RBA_REG_SDMA_UL(3)
#define RBA_REG_SDMA_CLC_EDIS_LEN                                          RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_ID_MOD_REV (r) */
#define RBA_REG_SDMA_ID_MODREV_POS                                         RBA_REG_SDMA_UL(0)
#define RBA_REG_SDMA_ID_MODREV_LEN                                         RBA_REG_SDMA_UL(8)

/* RBA_REG_SDMA_ID_MOD_TYPE (r) */
#define RBA_REG_SDMA_ID_MODTYPE_POS                                        RBA_REG_SDMA_UL(8)
#define RBA_REG_SDMA_ID_MODTYPE_LEN                                        RBA_REG_SDMA_UL(8)

/* RBA_REG_SDMA_ID_MOD_NUMBER (r) */
#define RBA_REG_SDMA_ID_MODNUMBER_POS                                      RBA_REG_SDMA_UL(16)
#define RBA_REG_SDMA_ID_MODNUMBER_LEN                                      RBA_REG_SDMA_UL(16)

/* RBA_REG_SDMA_OTSS_TGS (rw) */
#define RBA_REG_SDMA_OTSS_TGS_POS                                          RBA_REG_SDMA_UL(0)
#define RBA_REG_SDMA_OTSS_TGS_LEN                                          RBA_REG_SDMA_UL(4)

/* RBA_REG_SDMA_OTSS_BS (rw) */
#define RBA_REG_SDMA_OTSS_BS_POS                                           RBA_REG_SDMA_UL(7)
#define RBA_REG_SDMA_OTSS_BS_LEN                                           RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_EERx_ESER (rw) */
#define RBA_REG_SDMA_EERx_ESER_POS                                         RBA_REG_SDMA_UL(16)
#define RBA_REG_SDMA_EERx_ESER_LEN                                         RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_EERx_EDER (rw) */
#define RBA_REG_SDMA_EERx_EDER_POS                                         RBA_REG_SDMA_UL(17)
#define RBA_REG_SDMA_EERx_EDER_LEN                                         RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_ERRSRx_LEC (rh) */
#define RBA_REG_SDMA_ERRSRx_LEC_POS                                        RBA_REG_SDMA_UL(0)
#define RBA_REG_SDMA_ERRSRx_LEC_LEN                                        RBA_REG_SDMA_UL(6)

/* RBA_REG_SDMA_ERRSRx_SER (rh) */
#define RBA_REG_SDMA_ERRSRx_SER_POS                                        RBA_REG_SDMA_UL(16)
#define RBA_REG_SDMA_ERRSRx_SER_LEN                                        RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_ERRSRx_DER (rh) */
#define RBA_REG_SDMA_ERRSRx_DER_POS                                        RBA_REG_SDMA_UL(17)
#define RBA_REG_SDMA_ERRSRx_DER_LEN                                        RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_ERRSRx_FPIER (rh) */
#define RBA_REG_SDMA_ERRSRx_FPIER_POS                                      RBA_REG_SDMA_UL(20)
#define RBA_REG_SDMA_ERRSRx_FPIER_LEN                                      RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_ERRSRx_SRIER (rh) */
#define RBA_REG_SDMA_ERRSRx_SRIER_POS                                      RBA_REG_SDMA_UL(21)
#define RBA_REG_SDMA_ERRSRx_SRIER_LEN                                      RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_ERRSRx_PERER (rh) */
#define RBA_REG_SDMA_ERRSRx_PERER_POS                                      RBA_REG_SDMA_UL(22)
#define RBA_REG_SDMA_ERRSRx_PERER_LEN                                      RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_CLREx_CMExSER (w) */
#define RBA_REG_SDMA_CLREx_CMExSER_POS                                     RBA_REG_SDMA_UL(16)
#define RBA_REG_SDMA_CLREx_CMExSER_LEN                                     RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_CLREx_CMExDER (w) */
#define RBA_REG_SDMA_CLREx_CMExDER_POS                                     RBA_REG_SDMA_UL(17)
#define RBA_REG_SDMA_CLREx_CMExDER_LEN                                     RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_CLREx_CFPIER (w) */
#define RBA_REG_SDMA_CLREx_CFPIER_POS                                      RBA_REG_SDMA_UL(20)
#define RBA_REG_SDMA_CLREx_CFPIER_LEN                                      RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_CLREx_CSRIER (w) */
#define RBA_REG_SDMA_CLREx_CSRIER_POS                                      RBA_REG_SDMA_UL(21)
#define RBA_REG_SDMA_CLREx_CSRIER_LEN                                      RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_CLREx_CPERER (w) */
#define RBA_REG_SDMA_CLREx_CPERER_POS                                      RBA_REG_SDMA_UL(22)
#define RBA_REG_SDMA_CLREx_CPERER_LEN                                      RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_MExSR_RS (rh) */
#define RBA_REG_SDMA_MExSR_RS_POS                                          RBA_REG_SDMA_UL(0)
#define RBA_REG_SDMA_MExSR_RS_LEN                                          RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_MExSR_WS (rh) */
#define RBA_REG_SDMA_MExSR_WS_POS                                          RBA_REG_SDMA_UL(4)
#define RBA_REG_SDMA_MExSR_WS_LEN                                          RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_MExSR_CH (rh) */
#define RBA_REG_SDMA_MExSR_CH_POS                                          RBA_REG_SDMA_UL(16)
#define RBA_REG_SDMA_MExSR_CH_LEN                                          RBA_REG_SDMA_UL(6)

/* RBA_REG_SDMA_MExR_RD00 (rh) */
#define RBA_REG_SDMA_MExR_RD00_POS                                         RBA_REG_SDMA_UL(0)
#define RBA_REG_SDMA_MExR_RD00_LEN                                         RBA_REG_SDMA_UL(8)

/* RBA_REG_SDMA_MExR_RD01 (rh) */
#define RBA_REG_SDMA_MExR_RD01_POS                                         RBA_REG_SDMA_UL(8)
#define RBA_REG_SDMA_MExR_RD01_LEN                                         RBA_REG_SDMA_UL(8)

/* RBA_REG_SDMA_MExR_RD02 (rh) */
#define RBA_REG_SDMA_MExR_RD02_POS                                         RBA_REG_SDMA_UL(16)
#define RBA_REG_SDMA_MExR_RD02_LEN                                         RBA_REG_SDMA_UL(8)

/* RBA_REG_SDMA_MExR_RD03 (rh) */
#define RBA_REG_SDMA_MExR_RD03_POS                                         RBA_REG_SDMA_UL(24)
#define RBA_REG_SDMA_MExR_RD03_LEN                                         RBA_REG_SDMA_UL(8)

/* RBA_REG_SDMA_MExINTR_SIT (w) */
#define RBA_REG_SDMA_MExINTR_SIT_POS                                       RBA_REG_SDMA_UL(0)
#define RBA_REG_SDMA_MExINTR_SIT_LEN                                       RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_MExPR_PAT00 (rw) */
#define RBA_REG_SDMA_MExPR_PAT00_POS                                       RBA_REG_SDMA_UL(0)
#define RBA_REG_SDMA_MExPR_PAT00_LEN                                       RBA_REG_SDMA_UL(8)

/* RBA_REG_SDMA_MExPR_PAT01 (rw) */
#define RBA_REG_SDMA_MExPR_PAT01_POS                                       RBA_REG_SDMA_UL(8)
#define RBA_REG_SDMA_MExPR_PAT01_LEN                                       RBA_REG_SDMA_UL(8)

/* RBA_REG_SDMA_MExPR_PAT02 (rw) */
#define RBA_REG_SDMA_MExPR_PAT02_POS                                       RBA_REG_SDMA_UL(16)
#define RBA_REG_SDMA_MExPR_PAT02_LEN                                       RBA_REG_SDMA_UL(8)

/* RBA_REG_SDMA_MExPR_PAT03 (rw) */
#define RBA_REG_SDMA_MExPR_PAT03_POS                                       RBA_REG_SDMA_UL(24)
#define RBA_REG_SDMA_MExPR_PAT03_LEN                                       RBA_REG_SDMA_UL(8)

/* RBA_REG_SDMA_CHRSTR00_CH0 (rwh) */
#define RBA_REG_SDMA_CHRSTR00_CH0_POS                                      RBA_REG_SDMA_UL(0)
#define RBA_REG_SDMA_CHRSTR00_CH0_LEN                                      RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_CHRSTR00_CH1 (rwh) */
#define RBA_REG_SDMA_CHRSTR00_CH1_POS                                      RBA_REG_SDMA_UL(1)
#define RBA_REG_SDMA_CHRSTR00_CH1_LEN                                      RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_CHRSTR00_CH2 (rwh) */
#define RBA_REG_SDMA_CHRSTR00_CH2_POS                                      RBA_REG_SDMA_UL(2)
#define RBA_REG_SDMA_CHRSTR00_CH2_LEN                                      RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_CHRSTR00_CH3 (rwh) */
#define RBA_REG_SDMA_CHRSTR00_CH3_POS                                      RBA_REG_SDMA_UL(3)
#define RBA_REG_SDMA_CHRSTR00_CH3_LEN                                      RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_CHRSTR00_CH4 (rwh) */
#define RBA_REG_SDMA_CHRSTR00_CH4_POS                                      RBA_REG_SDMA_UL(4)
#define RBA_REG_SDMA_CHRSTR00_CH4_LEN                                      RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_CHRSTR00_CH5 (rwh) */
#define RBA_REG_SDMA_CHRSTR00_CH5_POS                                      RBA_REG_SDMA_UL(5)
#define RBA_REG_SDMA_CHRSTR00_CH5_LEN                                      RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_CHRSTR00_CH6 (rwh) */
#define RBA_REG_SDMA_CHRSTR00_CH6_POS                                      RBA_REG_SDMA_UL(6)
#define RBA_REG_SDMA_CHRSTR00_CH6_LEN                                      RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_CHRSTR00_CH7 (rwh) */
#define RBA_REG_SDMA_CHRSTR00_CH7_POS                                      RBA_REG_SDMA_UL(7)
#define RBA_REG_SDMA_CHRSTR00_CH7_LEN                                      RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_SUSENR00_SUSEN0 (rw) */
#define RBA_REG_SDMA_SUSENR00_SUSEN0_POS                                   RBA_REG_SDMA_UL(0)
#define RBA_REG_SDMA_SUSENR00_SUSEN0_LEN                                   RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_SUSENR00_SUSEN1 (rw) */
#define RBA_REG_SDMA_SUSENR00_SUSEN1_POS                                   RBA_REG_SDMA_UL(1)
#define RBA_REG_SDMA_SUSENR00_SUSEN1_LEN                                   RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_SUSENR00_SUSEN2 (rw) */
#define RBA_REG_SDMA_SUSENR00_SUSEN2_POS                                   RBA_REG_SDMA_UL(2)
#define RBA_REG_SDMA_SUSENR00_SUSEN2_LEN                                   RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_SUSENR00_SUSEN3 (rw) */
#define RBA_REG_SDMA_SUSENR00_SUSEN3_POS                                   RBA_REG_SDMA_UL(3)
#define RBA_REG_SDMA_SUSENR00_SUSEN3_LEN                                   RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_SUSENR00_SUSEN4 (rw) */
#define RBA_REG_SDMA_SUSENR00_SUSEN4_POS                                   RBA_REG_SDMA_UL(4)
#define RBA_REG_SDMA_SUSENR00_SUSEN4_LEN                                   RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_SUSENR00_SUSEN5 (rw) */
#define RBA_REG_SDMA_SUSENR00_SUSEN5_POS                                   RBA_REG_SDMA_UL(5)
#define RBA_REG_SDMA_SUSENR00_SUSEN5_LEN                                   RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_SUSENR00_SUSEN6 (rw) */
#define RBA_REG_SDMA_SUSENR00_SUSEN6_POS                                   RBA_REG_SDMA_UL(6)
#define RBA_REG_SDMA_SUSENR00_SUSEN6_LEN                                   RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_SUSENR00_SUSEN7 (rw) */
#define RBA_REG_SDMA_SUSENR00_SUSEN7_POS                                   RBA_REG_SDMA_UL(7)
#define RBA_REG_SDMA_SUSENR00_SUSEN7_LEN                                   RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_SUSACR00_SUSAC0 (rh) */
#define RBA_REG_SDMA_SUSACR00_SUSAC0_POS                                   RBA_REG_SDMA_UL(0)
#define RBA_REG_SDMA_SUSACR00_SUSAC0_LEN                                   RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_SUSACR00_SUSAC1 (rh) */
#define RBA_REG_SDMA_SUSACR00_SUSAC1_POS                                   RBA_REG_SDMA_UL(1)
#define RBA_REG_SDMA_SUSACR00_SUSAC1_LEN                                   RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_SUSACR00_SUSAC2 (rh) */
#define RBA_REG_SDMA_SUSACR00_SUSAC2_POS                                   RBA_REG_SDMA_UL(2)
#define RBA_REG_SDMA_SUSACR00_SUSAC2_LEN                                   RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_SUSACR00_SUSAC3 (rh) */
#define RBA_REG_SDMA_SUSACR00_SUSAC3_POS                                   RBA_REG_SDMA_UL(3)
#define RBA_REG_SDMA_SUSACR00_SUSAC3_LEN                                   RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_SUSACR00_SUSAC4 (rh) */
#define RBA_REG_SDMA_SUSACR00_SUSAC4_POS                                   RBA_REG_SDMA_UL(4)
#define RBA_REG_SDMA_SUSACR00_SUSAC4_LEN                                   RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_SUSACR00_SUSAC5 (rh) */
#define RBA_REG_SDMA_SUSACR00_SUSAC5_POS                                   RBA_REG_SDMA_UL(5)
#define RBA_REG_SDMA_SUSACR00_SUSAC5_LEN                                   RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_SUSACR00_SUSAC6 (rh) */
#define RBA_REG_SDMA_SUSACR00_SUSAC6_POS                                   RBA_REG_SDMA_UL(6)
#define RBA_REG_SDMA_SUSACR00_SUSAC6_LEN                                   RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_SUSACR00_SUSAC7 (rh) */
#define RBA_REG_SDMA_SUSACR00_SUSAC7_POS                                   RBA_REG_SDMA_UL(7)
#define RBA_REG_SDMA_SUSACR00_SUSAC7_LEN                                   RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_CHINTR00_SIT0 (w) */
#define RBA_REG_SDMA_CHINTR00_SIT0_POS                                     RBA_REG_SDMA_UL(0)
#define RBA_REG_SDMA_CHINTR00_SIT0_LEN                                     RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_CHINTR00_SIT1 (w) */
#define RBA_REG_SDMA_CHINTR00_SIT1_POS                                     RBA_REG_SDMA_UL(1)
#define RBA_REG_SDMA_CHINTR00_SIT1_LEN                                     RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_CHINTR00_SIT2 (w) */
#define RBA_REG_SDMA_CHINTR00_SIT2_POS                                     RBA_REG_SDMA_UL(2)
#define RBA_REG_SDMA_CHINTR00_SIT2_LEN                                     RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_CHINTR00_SIT3 (w) */
#define RBA_REG_SDMA_CHINTR00_SIT3_POS                                     RBA_REG_SDMA_UL(3)
#define RBA_REG_SDMA_CHINTR00_SIT3_LEN                                     RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_CHINTR00_SIT4 (w) */
#define RBA_REG_SDMA_CHINTR00_SIT4_POS                                     RBA_REG_SDMA_UL(4)
#define RBA_REG_SDMA_CHINTR00_SIT4_LEN                                     RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_CHINTR00_SIT5 (w) */
#define RBA_REG_SDMA_CHINTR00_SIT5_POS                                     RBA_REG_SDMA_UL(5)
#define RBA_REG_SDMA_CHINTR00_SIT5_LEN                                     RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_CHINTR00_SIT6 (w) */
#define RBA_REG_SDMA_CHINTR00_SIT6_POS                                     RBA_REG_SDMA_UL(6)
#define RBA_REG_SDMA_CHINTR00_SIT6_LEN                                     RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_CHINTR00_SIT7 (w) */
#define RBA_REG_SDMA_CHINTR00_SIT7_POS                                     RBA_REG_SDMA_UL(7)
#define RBA_REG_SDMA_CHINTR00_SIT7_LEN                                     RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_CHSRx0x_TCOUNT (rh) */
#define RBA_REG_SDMA_CHSRx0x_TCOUNT_POS                                    RBA_REG_SDMA_UL(0)
#define RBA_REG_SDMA_CHSRx0x_TCOUNT_LEN                                    RBA_REG_SDMA_UL(14)

/* RBA_REG_SDMA_CHSRx0x_LXO (rh) */
#define RBA_REG_SDMA_CHSRx0x_LXO_POS                                       RBA_REG_SDMA_UL(15)
#define RBA_REG_SDMA_CHSRx0x_LXO_LEN                                       RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_CHSRx0x_WRPS (rh) */
#define RBA_REG_SDMA_CHSRx0x_WRPS_POS                                      RBA_REG_SDMA_UL(16)
#define RBA_REG_SDMA_CHSRx0x_WRPS_LEN                                      RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_CHSRx0x_WRPD (rh) */
#define RBA_REG_SDMA_CHSRx0x_WRPD_POS                                      RBA_REG_SDMA_UL(17)
#define RBA_REG_SDMA_CHSRx0x_WRPD_LEN                                      RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_CHSRx0x_ICH (rh) */
#define RBA_REG_SDMA_CHSRx0x_ICH_POS                                       RBA_REG_SDMA_UL(18)
#define RBA_REG_SDMA_CHSRx0x_ICH_LEN                                       RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_CHSRx0x_IPM (rh) */
#define RBA_REG_SDMA_CHSRx0x_IPM_POS                                       RBA_REG_SDMA_UL(19)
#define RBA_REG_SDMA_CHSRx0x_IPM_LEN                                       RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_CHSRx0x_TRL (rh) */
#define RBA_REG_SDMA_CHSRx0x_TRL_POS                                       RBA_REG_SDMA_UL(20)
#define RBA_REG_SDMA_CHSRx0x_TRL_LEN                                       RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_CHSRx0x_CH (rh) */
#define RBA_REG_SDMA_CHSRx0x_CH_POS                                        RBA_REG_SDMA_UL(24)
#define RBA_REG_SDMA_CHSRx0x_CH_LEN                                        RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_CHSRx0x_HTRE (rh) */
#define RBA_REG_SDMA_CHSRx0x_HTRE_POS                                      RBA_REG_SDMA_UL(25)
#define RBA_REG_SDMA_CHSRx0x_HTRE_LEN                                      RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_CHCRx0x_TREL (rw) */
#define RBA_REG_SDMA_CHCRx0x_TREL_POS                                      RBA_REG_SDMA_UL(0)
#define RBA_REG_SDMA_CHCRx0x_TREL_LEN                                      RBA_REG_SDMA_UL(14)

/* RBA_REG_SDMA_CHCRx0x_BLKM (rw) */
#define RBA_REG_SDMA_CHCRx0x_BLKM_POS                                      RBA_REG_SDMA_UL(16)
#define RBA_REG_SDMA_CHCRx0x_BLKM_LEN                                      RBA_REG_SDMA_UL(3)

/* RBA_REG_SDMA_CHCRx0x_RROAT (rw) */
#define RBA_REG_SDMA_CHCRx0x_RROAT_POS                                     RBA_REG_SDMA_UL(19)
#define RBA_REG_SDMA_CHCRx0x_RROAT_LEN                                     RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_CHCRx0x_CHMODE (rw) */
#define RBA_REG_SDMA_CHCRx0x_CHMODE_POS                                    RBA_REG_SDMA_UL(20)
#define RBA_REG_SDMA_CHCRx0x_CHMODE_LEN                                    RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_CHCRx0x_CHDW (rw) */
#define RBA_REG_SDMA_CHCRx0x_CHDW_POS                                      RBA_REG_SDMA_UL(21)
#define RBA_REG_SDMA_CHCRx0x_CHDW_LEN                                      RBA_REG_SDMA_UL(2)

/* RBA_REG_SDMA_CHCRx0x_PATSEL (rw) */
#define RBA_REG_SDMA_CHCRx0x_PATSEL_POS                                    RBA_REG_SDMA_UL(24)
#define RBA_REG_SDMA_CHCRx0x_PATSEL_LEN                                    RBA_REG_SDMA_UL(2)

/* RBA_REG_SDMA_CHCRx0x_ECH (w) */
#define RBA_REG_SDMA_CHCRx0x_ECH_POS                                       RBA_REG_SDMA_UL(26)
#define RBA_REG_SDMA_CHCRx0x_ECH_LEN                                       RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_CHCRx0x_DCH (w) */
#define RBA_REG_SDMA_CHCRx0x_DCH_POS                                       RBA_REG_SDMA_UL(27)
#define RBA_REG_SDMA_CHCRx0x_DCH_LEN                                       RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_CHCRx0x_PRSEL (rw) */
#define RBA_REG_SDMA_CHCRx0x_PRSEL_POS                                     RBA_REG_SDMA_UL(28)
#define RBA_REG_SDMA_CHCRx0x_PRSEL_LEN                                     RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_CHCRx0x_SCH (w) */
#define RBA_REG_SDMA_CHCRx0x_SCH_POS                                       RBA_REG_SDMA_UL(29)
#define RBA_REG_SDMA_CHCRx0x_SCH_LEN                                       RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_CHCRx0x_DMAPRIO (rw) */
#define RBA_REG_SDMA_CHCRx0x_DMAPRIO_POS                                   RBA_REG_SDMA_UL(30)
#define RBA_REG_SDMA_CHCRx0x_DMAPRIO_LEN                                   RBA_REG_SDMA_UL(2)

/* RBA_REG_SDMA_CHICRx0x_WRPSE (rw) */
#define RBA_REG_SDMA_CHICRx0x_WRPSE_POS                                    RBA_REG_SDMA_UL(0)
#define RBA_REG_SDMA_CHICRx0x_WRPSE_LEN                                    RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_CHICRx0x_WRPDE (rw) */
#define RBA_REG_SDMA_CHICRx0x_WRPDE_POS                                    RBA_REG_SDMA_UL(1)
#define RBA_REG_SDMA_CHICRx0x_WRPDE_LEN                                    RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_CHICRx0x_INTCT (rw) */
#define RBA_REG_SDMA_CHICRx0x_INTCT_POS                                    RBA_REG_SDMA_UL(2)
#define RBA_REG_SDMA_CHICRx0x_INTCT_LEN                                    RBA_REG_SDMA_UL(2)

/* RBA_REG_SDMA_CHICRx0x_ETRL (rw) */
#define RBA_REG_SDMA_CHICRx0x_ETRL_POS                                     RBA_REG_SDMA_UL(4)
#define RBA_REG_SDMA_CHICRx0x_ETRL_LEN                                     RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_CHICRx0x_IRDV (rw) */
#define RBA_REG_SDMA_CHICRx0x_IRDV_POS                                     RBA_REG_SDMA_UL(12)
#define RBA_REG_SDMA_CHICRx0x_IRDV_LEN                                     RBA_REG_SDMA_UL(4)

/* RBA_REG_SDMA_CHICRx0x_CWRP (w) */
#define RBA_REG_SDMA_CHICRx0x_CWRP_POS                                     RBA_REG_SDMA_UL(16)
#define RBA_REG_SDMA_CHICRx0x_CWRP_LEN                                     RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_CHICRx0x_CICH (w) */
#define RBA_REG_SDMA_CHICRx0x_CICH_POS                                     RBA_REG_SDMA_UL(18)
#define RBA_REG_SDMA_CHICRx0x_CICH_LEN                                     RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_CHICRx0x_CTL (w) */
#define RBA_REG_SDMA_CHICRx0x_CTL_POS                                      RBA_REG_SDMA_UL(20)
#define RBA_REG_SDMA_CHICRx0x_CTL_LEN                                      RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_ADRCRx0x_SMF (rw) */
#define RBA_REG_SDMA_ADRCRx0x_SMF_POS                                      RBA_REG_SDMA_UL(0)
#define RBA_REG_SDMA_ADRCRx0x_SMF_LEN                                      RBA_REG_SDMA_UL(3)

/* RBA_REG_SDMA_ADRCRx0x_INCS (rw) */
#define RBA_REG_SDMA_ADRCRx0x_INCS_POS                                     RBA_REG_SDMA_UL(3)
#define RBA_REG_SDMA_ADRCRx0x_INCS_LEN                                     RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_ADRCRx0x_DMF (rw) */
#define RBA_REG_SDMA_ADRCRx0x_DMF_POS                                      RBA_REG_SDMA_UL(4)
#define RBA_REG_SDMA_ADRCRx0x_DMF_LEN                                      RBA_REG_SDMA_UL(3)

/* RBA_REG_SDMA_ADRCRx0x_INCD (rw) */
#define RBA_REG_SDMA_ADRCRx0x_INCD_POS                                     RBA_REG_SDMA_UL(7)
#define RBA_REG_SDMA_ADRCRx0x_INCD_LEN                                     RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_ADRCRx0x_CBLS (rw) */
#define RBA_REG_SDMA_ADRCRx0x_CBLS_POS                                     RBA_REG_SDMA_UL(8)
#define RBA_REG_SDMA_ADRCRx0x_CBLS_LEN                                     RBA_REG_SDMA_UL(4)

/* RBA_REG_SDMA_ADRCRx0x_CBLD (rw) */
#define RBA_REG_SDMA_ADRCRx0x_CBLD_POS                                     RBA_REG_SDMA_UL(12)
#define RBA_REG_SDMA_ADRCRx0x_CBLD_LEN                                     RBA_REG_SDMA_UL(4)

/* RBA_REG_SDMA_ADRCRx0x_SHCT (rw) */
#define RBA_REG_SDMA_ADRCRx0x_SHCT_POS                                     RBA_REG_SDMA_UL(16)
#define RBA_REG_SDMA_ADRCRx0x_SHCT_LEN                                     RBA_REG_SDMA_UL(2)

/* RBA_REG_SDMA_ADRCRx0x_SHWEN (rw) */
#define RBA_REG_SDMA_ADRCRx0x_SHWEN_POS                                    RBA_REG_SDMA_UL(18)
#define RBA_REG_SDMA_ADRCRx0x_SHWEN_LEN                                    RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_SADRx0x_SADR (rwh) */
#define RBA_REG_SDMA_SADRx0x_SADR_POS                                      RBA_REG_SDMA_UL(0)
#define RBA_REG_SDMA_SADRx0x_SADR_LEN                                      RBA_REG_SDMA_UL(32)

/* RBA_REG_SDMA_DADRx0x_DADR (rwh) */
#define RBA_REG_SDMA_DADRx0x_DADR_POS                                      RBA_REG_SDMA_UL(0)
#define RBA_REG_SDMA_DADRx0x_DADR_LEN                                      RBA_REG_SDMA_UL(32)

/* RBA_REG_SDMA_SHADRx0x_SHADR (rwh) */
#define RBA_REG_SDMA_SHADRx0x_SHADR_POS                                    RBA_REG_SDMA_UL(0)
#define RBA_REG_SDMA_SHADRx0x_SHADR_LEN                                    RBA_REG_SDMA_UL(32)

/* RBA_REG_SDMA_ACCENx0_EN0 (rw) */
#define RBA_REG_SDMA_ACCENx0_EN0_POS                                       RBA_REG_SDMA_UL(0)
#define RBA_REG_SDMA_ACCENx0_EN0_LEN                                       RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_ACCENx0_EN1 (rw) */
#define RBA_REG_SDMA_ACCENx0_EN1_POS                                       RBA_REG_SDMA_UL(1)
#define RBA_REG_SDMA_ACCENx0_EN1_LEN                                       RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_ACCENx0_EN2 (rw) */
#define RBA_REG_SDMA_ACCENx0_EN2_POS                                       RBA_REG_SDMA_UL(2)
#define RBA_REG_SDMA_ACCENx0_EN2_LEN                                       RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_ACCENx0_EN3 (rw) */
#define RBA_REG_SDMA_ACCENx0_EN3_POS                                       RBA_REG_SDMA_UL(3)
#define RBA_REG_SDMA_ACCENx0_EN3_LEN                                       RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_ACCENx0_EN4 (rw) */
#define RBA_REG_SDMA_ACCENx0_EN4_POS                                       RBA_REG_SDMA_UL(4)
#define RBA_REG_SDMA_ACCENx0_EN4_LEN                                       RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_ACCENx0_EN5 (rw) */
#define RBA_REG_SDMA_ACCENx0_EN5_POS                                       RBA_REG_SDMA_UL(5)
#define RBA_REG_SDMA_ACCENx0_EN5_LEN                                       RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_ACCENx0_EN6 (rw) */
#define RBA_REG_SDMA_ACCENx0_EN6_POS                                       RBA_REG_SDMA_UL(6)
#define RBA_REG_SDMA_ACCENx0_EN6_LEN                                       RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_ACCENx0_EN7 (rw) */
#define RBA_REG_SDMA_ACCENx0_EN7_POS                                       RBA_REG_SDMA_UL(7)
#define RBA_REG_SDMA_ACCENx0_EN7_LEN                                       RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_ACCENx0_EN8 (rw) */
#define RBA_REG_SDMA_ACCENx0_EN8_POS                                       RBA_REG_SDMA_UL(8)
#define RBA_REG_SDMA_ACCENx0_EN8_LEN                                       RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_ACCENx0_EN9 (rw) */
#define RBA_REG_SDMA_ACCENx0_EN9_POS                                       RBA_REG_SDMA_UL(9)
#define RBA_REG_SDMA_ACCENx0_EN9_LEN                                       RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_ACCENx0_EN10 (rw) */
#define RBA_REG_SDMA_ACCENx0_EN10_POS                                      RBA_REG_SDMA_UL(10)
#define RBA_REG_SDMA_ACCENx0_EN10_LEN                                      RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_ACCENx0_EN11 (rw) */
#define RBA_REG_SDMA_ACCENx0_EN11_POS                                      RBA_REG_SDMA_UL(11)
#define RBA_REG_SDMA_ACCENx0_EN11_LEN                                      RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_ACCENx0_EN12 (rw) */
#define RBA_REG_SDMA_ACCENx0_EN12_POS                                      RBA_REG_SDMA_UL(12)
#define RBA_REG_SDMA_ACCENx0_EN12_LEN                                      RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_ACCENx0_EN13 (rw) */
#define RBA_REG_SDMA_ACCENx0_EN13_POS                                      RBA_REG_SDMA_UL(13)
#define RBA_REG_SDMA_ACCENx0_EN13_LEN                                      RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_ACCENx0_EN14 (rw) */
#define RBA_REG_SDMA_ACCENx0_EN14_POS                                      RBA_REG_SDMA_UL(14)
#define RBA_REG_SDMA_ACCENx0_EN14_LEN                                      RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_ACCENx0_EN15 (rw) */
#define RBA_REG_SDMA_ACCENx0_EN15_POS                                      RBA_REG_SDMA_UL(15)
#define RBA_REG_SDMA_ACCENx0_EN15_LEN                                      RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_ACCENx0_EN16 (rw) */
#define RBA_REG_SDMA_ACCENx0_EN16_POS                                      RBA_REG_SDMA_UL(16)
#define RBA_REG_SDMA_ACCENx0_EN16_LEN                                      RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_ACCENx0_EN17 (rw) */
#define RBA_REG_SDMA_ACCENx0_EN17_POS                                      RBA_REG_SDMA_UL(17)
#define RBA_REG_SDMA_ACCENx0_EN17_LEN                                      RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_ACCENx0_EN18 (rw) */
#define RBA_REG_SDMA_ACCENx0_EN18_POS                                      RBA_REG_SDMA_UL(18)
#define RBA_REG_SDMA_ACCENx0_EN18_LEN                                      RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_ACCENx0_EN19 (rw) */
#define RBA_REG_SDMA_ACCENx0_EN19_POS                                      RBA_REG_SDMA_UL(19)
#define RBA_REG_SDMA_ACCENx0_EN19_LEN                                      RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_ACCENx0_EN20 (rw) */
#define RBA_REG_SDMA_ACCENx0_EN20_POS                                      RBA_REG_SDMA_UL(20)
#define RBA_REG_SDMA_ACCENx0_EN20_LEN                                      RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_ACCENx0_EN21 (rw) */
#define RBA_REG_SDMA_ACCENx0_EN21_POS                                      RBA_REG_SDMA_UL(21)
#define RBA_REG_SDMA_ACCENx0_EN21_LEN                                      RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_ACCENx0_EN22 (rw) */
#define RBA_REG_SDMA_ACCENx0_EN22_POS                                      RBA_REG_SDMA_UL(22)
#define RBA_REG_SDMA_ACCENx0_EN22_LEN                                      RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_ACCENx0_EN23 (rw) */
#define RBA_REG_SDMA_ACCENx0_EN23_POS                                      RBA_REG_SDMA_UL(23)
#define RBA_REG_SDMA_ACCENx0_EN23_LEN                                      RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_ACCENx0_EN24 (rw) */
#define RBA_REG_SDMA_ACCENx0_EN24_POS                                      RBA_REG_SDMA_UL(24)
#define RBA_REG_SDMA_ACCENx0_EN24_LEN                                      RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_ACCENx0_EN25 (rw) */
#define RBA_REG_SDMA_ACCENx0_EN25_POS                                      RBA_REG_SDMA_UL(25)
#define RBA_REG_SDMA_ACCENx0_EN25_LEN                                      RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_ACCENx0_EN26 (rw) */
#define RBA_REG_SDMA_ACCENx0_EN26_POS                                      RBA_REG_SDMA_UL(26)
#define RBA_REG_SDMA_ACCENx0_EN26_LEN                                      RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_ACCENx0_EN27 (rw) */
#define RBA_REG_SDMA_ACCENx0_EN27_POS                                      RBA_REG_SDMA_UL(27)
#define RBA_REG_SDMA_ACCENx0_EN27_LEN                                      RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_ACCENx0_EN28 (rw) */
#define RBA_REG_SDMA_ACCENx0_EN28_POS                                      RBA_REG_SDMA_UL(28)
#define RBA_REG_SDMA_ACCENx0_EN28_LEN                                      RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_ACCENx0_EN29 (rw) */
#define RBA_REG_SDMA_ACCENx0_EN29_POS                                      RBA_REG_SDMA_UL(29)
#define RBA_REG_SDMA_ACCENx0_EN29_LEN                                      RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_ACCENx0_EN30 (rw) */
#define RBA_REG_SDMA_ACCENx0_EN30_POS                                      RBA_REG_SDMA_UL(30)
#define RBA_REG_SDMA_ACCENx0_EN30_LEN                                      RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_ACCENx0_EN31 (rw) */
#define RBA_REG_SDMA_ACCENx0_EN31_POS                                      RBA_REG_SDMA_UL(31)
#define RBA_REG_SDMA_ACCENx0_EN31_LEN                                      RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_CLC1_DISR (rw) */
#define RBA_REG_SDMA_CLC1_DISR_POS                                         RBA_REG_SDMA_UL(0)
#define RBA_REG_SDMA_CLC1_DISR_LEN                                         RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_CLC1_DISS (rh) */
#define RBA_REG_SDMA_CLC1_DISS_POS                                         RBA_REG_SDMA_UL(1)
#define RBA_REG_SDMA_CLC1_DISS_LEN                                         RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_CLC1_EDIS (rw) */
#define RBA_REG_SDMA_CLC1_EDIS_POS                                         RBA_REG_SDMA_UL(3)
#define RBA_REG_SDMA_CLC1_EDIS_LEN                                         RBA_REG_SDMA_UL(1)

/* RBA_REG_SDMA_RDCRCx0x_RDCRC (rwh) */
#define RBA_REG_SDMA_RDCRCx0x_RDCRC_POS                                    RBA_REG_SDMA_UL(0)
#define RBA_REG_SDMA_RDCRCx0x_RDCRC_LEN                                    RBA_REG_SDMA_UL(32)

/* RBA_REG_SDMA_SDCRCx0x_SDCRC (rwh) */
#define RBA_REG_SDMA_SDCRCx0x_SDCRC_POS                                    RBA_REG_SDMA_UL(0)
#define RBA_REG_SDMA_SDCRCx0x_SDCRC_LEN                                    RBA_REG_SDMA_UL(32)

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
