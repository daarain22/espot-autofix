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

#ifndef RBA_PSI5_JDP_DEV3_H
#define RBA_PSI5_JDP_DEV3_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_PSI5_UL(x) x##UL

typedef struct
{
    volatile uint32 PMRL;
    volatile uint32 PMRH;
} rba_Reg_PSI5_DataFrame_tst;

typedef struct
{
    volatile uint32 PCCR;                                            //[0xFBE40008] : CHn PSI5 Control Register
    volatile uint32 DCR;                                             //[0xFBE4000C] : CHn DMA Control Register
    volatile uint32 DSR;                                             //[0xFBE40010] : CHn DMA Status Register
    volatile uint32 GICR;                                            //[0xFBE40014] : CHn General Interrupt Control Register
    volatile uint32 NDICR;                                           //[0xFBE40018] : CHn New Data Interrupt Control Register
    volatile uint32 OWICR;                                           //[0xFBE4001C] : CHn Overwrite Interrupt Control Register
    volatile uint32 EICR;                                            //[0xFBE40020] : CHn Error Interrupt Control Register
    volatile uint32 GISR;                                            //[0xFBE40024] : CHn General Interrupt Status Register
    volatile uint32 DPMR;                                            //[0xFBE40028] : CHn DMA PSI5 Message Register
    volatile uint32 DSFR;                                            //[0xFBE4002C] : CHn DMA SENT Frame Register
    volatile uint32 DDSR;                                            //[0xFBE40030] : CHn DMA Diagnostic Status Register
    volatile uint32 PMRRL;                                           //[0xFBE40034] : CHn PSI5 Message Receive Register Low
    volatile uint32 PMRRH;                                           //[0xFBE40038] : CHn PSI5 Message Receive Register High
    rba_Reg_PSI5_DataFrame_tst     MSG[32];
    volatile uint32 SFR1;                                            //[0xFBE4013C] : CH0 Sent Frame i RX Register
    volatile uint32 SFR2;                                            //[0xFBE40140] : CH0 Sent Frame i RX Register
    volatile uint32 SFR3;                                            //[0xFBE40144] : CH0 Sent Frame i RX Register
    volatile uint32 SFR4;                                            //[0xFBE40148] : CH0 Sent Frame i RX Register
    volatile uint32 SFR5;                                            //[0xFBE4014C] : CH0 Sent Frame i RX Register
    volatile uint32 SFR6;                                            //[0xFBE40150] : CH0 Sent Frame i RX Register
    volatile uint32 NDSR;                                            //[0xFBE40154] : CHn New Data Status Register
    volatile uint32 OWSR;                                            //[0xFBE40158] : CHn Overwrite Status Register
    volatile uint32 EISR;                                            //[0xFBE4015C] : CHn Error Indication Status Register
    volatile uint32 SNDSR;                                           //[0xFBE40160] : CHn Set New Data Status Register
    volatile uint32 SOWSR;                                           //[0xFBE40164] : CHn Set Overwrite Status Register
    volatile uint32 SEISR;                                           //[0xFBE40168] : CHn Set Error Status Register
    volatile uint32 SSESR;                                           //[0xFBE4016C] : CHn Set SENT Error Status Register
    volatile uint32 STSRR;                                           //[0xFBE40170] : CHn Sync Time Stamp Read Register
    volatile uint32 DTSRR;                                           //[0xFBE40174] : CHn Data Reception Time Stamp Read Register
    volatile uint32 SF1CR;                                           //[0xFBE40178] : CH0 Slot i Frame Configuration Register
    volatile uint32 SF2CR;                                           //[0xFBE4017C] : CH0 Slot i Frame Configuration Register
    volatile uint32 SF3CR;                                           //[0xFBE40180] : CH0 Slot i Frame Configuration Register
    volatile uint32 SF4CR;                                           //[0xFBE40184] : CH0 Slot i Frame Configuration Register
    volatile uint32 SF5CR;                                           //[0xFBE40188] : CH0 Slot i Frame Configuration Register
    volatile uint32 SF6CR;                                           //[0xFBE4018C] : CH0 Slot i Frame Configuration Register
    volatile uint16 SS1BR;                                           //[0xFBE40190] : CH0 Slot i Start Boundary Register
    volatile uint16 SS2BR;                                           //[0xFBE40192] : CH0 Slot i Start Boundary Register
    volatile uint16 SS3BR;                                           //[0xFBE40194] : CH0 Slot i Start Boundary Register
    volatile uint16 SS4BR;                                           //[0xFBE40196] : CH0 Slot i Start Boundary Register
    volatile uint16 SS5BR;                                           //[0xFBE40198] : CH0 Slot i Start Boundary Register
    volatile uint16 SS6BR;                                           //[0xFBE4019A] : CH0 Slot i Start Boundary Register
    volatile uint32 SNEBR;                                           //[0xFBE4019C] : CH0 Slot End Boundary Register
    volatile uint16 DOBCR;                                           //[0xFBE401A0] : CHn Data Output Block Configuration Register
    volatile uint16 MDDIS_OFF;                                       //[0xFBE401A2] : CHn Manchestor Decoder Disable Offset
    volatile uint16 PW0D;                                            //[0xFBE401A4] : CHn Pulse Width for Data Bit Value 0
    volatile uint16 PW1D;                                            //[0xFBE401A6] : CHn Pulse Width for Data Bit Value 1
    volatile uint16 CTPR;                                            //[0xFBE401A8] : CHn Counter Target Pulse Register
    volatile uint16 CIPR;                                            //[0xFBE401AA] : CHn Counter Initialize Pulse Register
    volatile uint32 DPRL;                                            //[0xFBE401AC] : CHn Data Preparation Register Low Word
    volatile uint32 DPRH;                                            //[0xFBE401B0] : CHn Data Preparation Register High Word
    volatile uint32 DBRL;                                            //[0xFBE401B4] : CHn Data Buffer Register Low Word
    volatile uint32 DBRH;                                            //[0xFBE401B8] : CHn Data Buffer Register( High Word
    volatile uint32 DSRL;                                            //[0xFBE401BC] : CHn Data Shift Register Low Word
    volatile uint32 DSRH;                                            //[0xFBE401C0] : CHn Data Shift Register High Word
} rba_Reg_PSI5_Channel_tst;

/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module PSI5 on
 *
 * \scope           [API]
 ***************************************************************************************************
*/

/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 GCR;                                             //[0xFBE40000] : Global Control Register
    volatile uint32 RESERVED0[1];                                    //[0xFBE40004...0xFBE40007] : reserved space
    rba_Reg_PSI5_Channel_tst       CH[5];
} rba_Reg_PSI5_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_PSI5_tst PSI5_0          RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_PSI5_tst PSI5_1          RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_PSI5_GCR_GLOBAL_DISABLE_REQ (RW) */
#define RBA_REG_PSI5_GCR_GLOBAL_DISABLE_REQ_POS                            RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_GCR_GLOBAL_DISABLE_REQ_LEN                            RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_GCR_CTC_GED (RW) */
#define RBA_REG_PSI5_GCR_CTC_GED_POS                                       RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_GCR_CTC_GED_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_PCCR_PSI5_CH_EN (RW) */
#define RBA_REG_PSI5_CHx_PCCR_PSI5_CH_EN_POS                               RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_PCCR_PSI5_CH_EN_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_PCCR_PSI5_CH_CONFIG (RW) */
#define RBA_REG_PSI5_CHx_PCCR_PSI5_CH_CONFIG_POS                           RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_CHx_PCCR_PSI5_CH_CONFIG_LEN                           RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_PCCR_MODE (RW) */
#define RBA_REG_PSI5_CHx_PCCR_MODE_POS                                     RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_CHx_PCCR_MODE_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_PCCR_BIT_RATE (RW) */
#define RBA_REG_PSI5_CHx_PCCR_BIT_RATE_POS                                 RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_CHx_PCCR_BIT_RATE_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_PCCR_FAST_CLR_PSI5 (RW) */
#define RBA_REG_PSI5_CHx_PCCR_FAST_CLR_PSI5_POS                            RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_CHx_PCCR_FAST_CLR_PSI5_LEN                            RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_PCCR_FAST_CLR_SENT (RW) */
#define RBA_REG_PSI5_CHx_PCCR_FAST_CLR_SENT_POS                            RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_CHx_PCCR_FAST_CLR_SENT_LEN                            RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_PCCR_SP_TS_CLK_SEL (RW) */
#define RBA_REG_PSI5_CHx_PCCR_SP_TS_CLK_SEL_POS                            RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_CHx_PCCR_SP_TS_CLK_SEL_LEN                            RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_PCCR_DEBUG_FREE_E_CTRL (RW) */
#define RBA_REG_PSI5_CHx_PCCR_DEBUG_FREE_E_CTRL_POS                        RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_CHx_PCCR_DEBUG_FREE_E_CTRL_LEN                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_PCCR_DEBUG_EN (RW) */
#define RBA_REG_PSI5_CHx_PCCR_DEBUG_EN_POS                                 RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_CHx_PCCR_DEBUG_EN_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_PCCR_ERROR_SELECT (RW) */
#define RBA_REG_PSI5_CHx_PCCR_ERROR_SELECT_POS                             RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_CHx_PCCR_ERROR_SELECT_LEN                             RBA_REG_PSI5_UL(5)

/* RBA_REG_PSI5_CHx_PCCR_MEM_DEPTH (RW) */
#define RBA_REG_PSI5_CHx_PCCR_MEM_DEPTH_POS                                RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_CHx_PCCR_MEM_DEPTH_LEN                                RBA_REG_PSI5_UL(5)

/* RBA_REG_PSI5_CHx_PCCR_CTC_ED (RW) */
#define RBA_REG_PSI5_CHx_PCCR_CTC_ED_POS                                   RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_CHx_PCCR_CTC_ED_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_PCCR_CTC_GED_SEL (RW) */
#define RBA_REG_PSI5_CHx_PCCR_CTC_GED_SEL_POS                              RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_CHx_PCCR_CTC_GED_SEL_LEN                              RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_DCR_DMA_PM_DS_CONFIG (RW) */
#define RBA_REG_PSI5_CHx_DCR_DMA_PM_DS_CONFIG_POS                          RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_DCR_DMA_PM_DS_CONFIG_LEN                          RBA_REG_PSI5_UL(2)

/* RBA_REG_PSI5_CHx_DCR_DMA_EN_SF (RW) */
#define RBA_REG_PSI5_CHx_DCR_DMA_EN_SF_POS                                 RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_CHx_DCR_DMA_EN_SF_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_DCR_IE_DMA_PM_DS_UF (RW) */
#define RBA_REG_PSI5_CHx_DCR_IE_DMA_PM_DS_UF_POS                           RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_CHx_DCR_IE_DMA_PM_DS_UF_LEN                           RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_DCR_IE_DMA_SFUF (RW) */
#define RBA_REG_PSI5_CHx_DCR_IE_DMA_SFUF_POS                               RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_CHx_DCR_IE_DMA_SFUF_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_DCR_IE_DMA_PM_DS_FIFO_FULL (RW) */
#define RBA_REG_PSI5_CHx_DCR_IE_DMA_PM_DS_FIFO_FULL_POS                    RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_CHx_DCR_IE_DMA_PM_DS_FIFO_FULL_LEN                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_DCR_IE_DMA_TF_PM_DS (RW) */
#define RBA_REG_PSI5_CHx_DCR_IE_DMA_TF_PM_DS_POS                           RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_CHx_DCR_IE_DMA_TF_PM_DS_LEN                           RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_DCR_IE_DMA_TF_SF (RW) */
#define RBA_REG_PSI5_CHx_DCR_IE_DMA_TF_SF_POS                              RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_CHx_DCR_IE_DMA_TF_SF_LEN                              RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_DCR_DMA_PM_DS_WM (RW) */
#define RBA_REG_PSI5_CHx_DCR_DMA_PM_DS_WM_POS                              RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_CHx_DCR_DMA_PM_DS_WM_LEN                              RBA_REG_PSI5_UL(5)

/* RBA_REG_PSI5_CHx_DSR_IS_DMA_PM_DS_UF (RW) */
#define RBA_REG_PSI5_CHx_DSR_IS_DMA_PM_DS_UF_POS                           RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_CHx_DSR_IS_DMA_PM_DS_UF_LEN                           RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_DSR_IS_DMA_SFUF (RW) */
#define RBA_REG_PSI5_CHx_DSR_IS_DMA_SFUF_POS                               RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_CHx_DSR_IS_DMA_SFUF_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_DSR_IS_DMA_PM_DS_FIFO_FULL (RW) */
#define RBA_REG_PSI5_CHx_DSR_IS_DMA_PM_DS_FIFO_FULL_POS                    RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_CHx_DSR_IS_DMA_PM_DS_FIFO_FULL_LEN                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_DSR_IS_DMA_TF_PM_DS (W1C) */
#define RBA_REG_PSI5_CHx_DSR_IS_DMA_TF_PM_DS_POS                           RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_CHx_DSR_IS_DMA_TF_PM_DS_LEN                           RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_DSR_IS_DMA_TF_SF (RW) */
#define RBA_REG_PSI5_CHx_DSR_IS_DMA_TF_SF_POS                              RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_CHx_DSR_IS_DMA_TF_SF_LEN                              RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_GICR_IE_NVSM (RW) */
#define RBA_REG_PSI5_CHx_GICR_IE_NVSM_POS                                  RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_GICR_IE_NVSM_LEN                                  RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_CHx_GICR_IE_OWSM (RW) */
#define RBA_REG_PSI5_CHx_GICR_IE_OWSM_POS                                  RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_CHx_GICR_IE_OWSM_LEN                                  RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_CHx_GICR_IE_PRR (RW) */
#define RBA_REG_PSI5_CHx_GICR_IE_PRR_POS                                   RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_CHx_GICR_IE_PRR_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_GICR_IE_BRR (RW) */
#define RBA_REG_PSI5_CHx_GICR_IE_BRR_POS                                   RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_CHx_GICR_IE_BRR_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_GICR_IE_DSRR (RW) */
#define RBA_REG_PSI5_CHx_GICR_IE_DSRR_POS                                  RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_CHx_GICR_IE_DSRR_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_GICR_IE_PROW (RW) */
#define RBA_REG_PSI5_CHx_GICR_IE_PROW_POS                                  RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_CHx_GICR_IE_PROW_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_GICR_IE_BROW (RW) */
#define RBA_REG_PSI5_CHx_GICR_IE_BROW_POS                                  RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_CHx_GICR_IE_BROW_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_GICR_IE_DSROW (RW) */
#define RBA_REG_PSI5_CHx_GICR_IE_DSROW_POS                                 RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_CHx_GICR_IE_DSROW_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_GICR_IE_DTS (RW) */
#define RBA_REG_PSI5_CHx_GICR_IE_DTS_POS                                   RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_CHx_GICR_IE_DTS_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_GICR_IE_STS (RW) */
#define RBA_REG_PSI5_CHx_GICR_IE_STS_POS                                   RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_CHx_GICR_IE_STS_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_GICR_IE_CESM (RW) */
#define RBA_REG_PSI5_CHx_GICR_IE_CESM_POS                                  RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_CHx_GICR_IE_CESM_LEN                                  RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_CHx_NDICR_IE_ND (RW) */
#define RBA_REG_PSI5_CHx_NDICR_IE_ND_POS                                   RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_NDICR_IE_ND_LEN                                   RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_CHx_OWICR_IE_OW (RW) */
#define RBA_REG_PSI5_CHx_OWICR_IE_OW_POS                                   RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_OWICR_IE_OW_LEN                                   RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_CHx_EICR_IE_ERROR (RW) */
#define RBA_REG_PSI5_CHx_EICR_IE_ERROR_POS                                 RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_EICR_IE_ERROR_LEN                                 RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_CHx_GISR_IS_NVSM (RW) */
#define RBA_REG_PSI5_CHx_GISR_IS_NVSM_POS                                  RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_GISR_IS_NVSM_LEN                                  RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_CHx_GISR_IS_OWSM (RW) */
#define RBA_REG_PSI5_CHx_GISR_IS_OWSM_POS                                  RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_CHx_GISR_IS_OWSM_LEN                                  RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_CHx_GISR_DPR_RDY (RW) */
#define RBA_REG_PSI5_CHx_GISR_DPR_RDY_POS                                  RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_CHx_GISR_DPR_RDY_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_GISR_DBR_RDY (RW) */
#define RBA_REG_PSI5_CHx_GISR_DBR_RDY_POS                                  RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_CHx_GISR_DBR_RDY_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_GISR_DSR_RDY (RW) */
#define RBA_REG_PSI5_CHx_GISR_DSR_RDY_POS                                  RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_CHx_GISR_DSR_RDY_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_GISR_IS_PROW (RW) */
#define RBA_REG_PSI5_CHx_GISR_IS_PROW_POS                                  RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_CHx_GISR_IS_PROW_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_GISR_IS_BROW (RW) */
#define RBA_REG_PSI5_CHx_GISR_IS_BROW_POS                                  RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_CHx_GISR_IS_BROW_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_GISR_IS_DSROW (RW) */
#define RBA_REG_PSI5_CHx_GISR_IS_DSROW_POS                                 RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_CHx_GISR_IS_DSROW_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_GISR_IS_DTS (RW) */
#define RBA_REG_PSI5_CHx_GISR_IS_DTS_POS                                   RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_CHx_GISR_IS_DTS_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_GISR_IS_STS (RW) */
#define RBA_REG_PSI5_CHx_GISR_IS_STS_POS                                   RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_CHx_GISR_IS_STS_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_GISR_IS_CESM (RW) */
#define RBA_REG_PSI5_CHx_GISR_IS_CESM_POS                                  RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_CHx_GISR_IS_CESM_LEN                                  RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_CHx_DPMR_PSI5_RXDATA (RO) */
#define RBA_REG_PSI5_CHx_DPMR_PSI5_RXDATA_POS                              RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_DPMR_PSI5_RXDATA_LEN                              RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_CHx_DSFR_SENT_RXDAT (RO) */
#define RBA_REG_PSI5_CHx_DSFR_SENT_RXDAT_POS                               RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_DSFR_SENT_RXDAT_LEN                               RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_CHx_DDSR_DDS (RO) */
#define RBA_REG_PSI5_CHx_DDSR_DDS_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_DDSR_DDS_LEN                                      RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_CHx_PMRRL_C (RO) */
#define RBA_REG_PSI5_CHx_PMRRL_C_POS                                       RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_PMRRL_C_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_PMRRL_CRC (RO) */
#define RBA_REG_PSI5_CHx_PMRRL_CRC_POS                                     RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_CHx_PMRRL_CRC_LEN                                     RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_CHx_PMRRL_DATA_REGION (RO) */
#define RBA_REG_PSI5_CHx_PMRRL_DATA_REGION_POS                             RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_CHx_PMRRL_DATA_REGION_LEN                             RBA_REG_PSI5_UL(28)

/* RBA_REG_PSI5_CHx_PMRRH_TIMESTAMPVALUE (RO) */
#define RBA_REG_PSI5_CHx_PMRRH_TIMESTAMPVALUE_POS                          RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_PMRRH_TIMESTAMPVALUE_LEN                          RBA_REG_PSI5_UL(24)

/* RBA_REG_PSI5_CHx_PMRRH_SLOTCOUNTER (RO) */
#define RBA_REG_PSI5_CHx_PMRRH_SLOTCOUNTER_POS                             RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_CHx_PMRRH_SLOTCOUNTER_LEN                             RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_CHx_PMRRH_T (RO) */
#define RBA_REG_PSI5_CHx_PMRRH_T_POS                                       RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_CHx_PMRRH_T_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_PMRRH_E (RO) */
#define RBA_REG_PSI5_CHx_PMRRH_E_POS                                       RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_CHx_PMRRH_E_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_PMRRH_EM (RO) */
#define RBA_REG_PSI5_CHx_PMRRH_EM_POS                                      RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_CHx_PMRRH_EM_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_PMRRH_F (RO) */
#define RBA_REG_PSI5_CHx_PMRRH_F_POS                                       RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_CHx_PMRRH_F_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_PMRLy_C (RO) */
#define RBA_REG_PSI5_CHx_PMRLy_C_POS                                       RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_PMRLy_C_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_PMRLy_CRCP (RO) */
#define RBA_REG_PSI5_CHx_PMRLy_CRCP_POS                                    RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_CHx_PMRLy_CRCP_LEN                                    RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_CHx_PMRLy_DATA_REGION (RO) */
#define RBA_REG_PSI5_CHx_PMRLy_DATA_REGION_POS                             RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_CHx_PMRLy_DATA_REGION_LEN                             RBA_REG_PSI5_UL(28)

/* RBA_REG_PSI5_CHx_PMRHy_TIMESTAMPVALUE (RO) */
#define RBA_REG_PSI5_CHx_PMRHy_TIMESTAMPVALUE_POS                          RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_PMRHy_TIMESTAMPVALUE_LEN                          RBA_REG_PSI5_UL(24)

/* RBA_REG_PSI5_CHx_PMRHy_SLOT_COUNTER (RO) */
#define RBA_REG_PSI5_CHx_PMRHy_SLOT_COUNTER_POS                            RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_CHx_PMRHy_SLOT_COUNTER_LEN                            RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_CHx_PMRHy_T (RO) */
#define RBA_REG_PSI5_CHx_PMRHy_T_POS                                       RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_CHx_PMRHy_T_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_PMRHy_E (RO) */
#define RBA_REG_PSI5_CHx_PMRHy_E_POS                                       RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_CHx_PMRHy_E_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_PMRHy_EM (RO) */
#define RBA_REG_PSI5_CHx_PMRHy_EM_POS                                      RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_CHx_PMRHy_EM_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_PMRHy_F (RO) */
#define RBA_REG_PSI5_CHx_PMRHy_F_POS                                       RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_CHx_PMRHy_F_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_PMRHy_O (RO) */
#define RBA_REG_PSI5_CHx_PMRHy_O_POS                                       RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_CHx_PMRHy_O_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFR1_DATA (RO) */
#define RBA_REG_PSI5_CHx_SFR1_DATA_POS                                     RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_SFR1_DATA_LEN                                     RBA_REG_PSI5_UL(12)

/* RBA_REG_PSI5_CHx_SFR1_IDDATA (RO) */
#define RBA_REG_PSI5_CHx_SFR1_IDDATA_POS                                   RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_CHx_SFR1_IDDATA_LEN                                   RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_CHx_SFR1_ID (RW) */
#define RBA_REG_PSI5_CHx_SFR1_ID_POS                                       RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_CHx_SFR1_ID_LEN                                       RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_CHx_SFR1_C (RO) */
#define RBA_REG_PSI5_CHx_SFR1_C_POS                                        RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_CHx_SFR1_C_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFR1_CRC (RW) */
#define RBA_REG_PSI5_CHx_SFR1_CRC_POS                                      RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_CHx_SFR1_CRC_LEN                                      RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_CHx_SFR1_OW (RO) */
#define RBA_REG_PSI5_CHx_SFR1_OW_POS                                       RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_CHx_SFR1_OW_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFR1_CER (RO) */
#define RBA_REG_PSI5_CHx_SFR1_CER_POS                                      RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_CHx_SFR1_CER_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFR1_SLOT_NO (RO) */
#define RBA_REG_PSI5_CHx_SFR1_SLOT_NO_POS                                  RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_CHx_SFR1_SLOT_NO_LEN                                  RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_CHx_SFR2_DATA (RO) */
#define RBA_REG_PSI5_CHx_SFR2_DATA_POS                                     RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_SFR2_DATA_LEN                                     RBA_REG_PSI5_UL(12)

/* RBA_REG_PSI5_CHx_SFR2_IDDATA (RO) */
#define RBA_REG_PSI5_CHx_SFR2_IDDATA_POS                                   RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_CHx_SFR2_IDDATA_LEN                                   RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_CHx_SFR2_ID (RW) */
#define RBA_REG_PSI5_CHx_SFR2_ID_POS                                       RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_CHx_SFR2_ID_LEN                                       RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_CHx_SFR2_C (RO) */
#define RBA_REG_PSI5_CHx_SFR2_C_POS                                        RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_CHx_SFR2_C_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFR2_CRC (RW) */
#define RBA_REG_PSI5_CHx_SFR2_CRC_POS                                      RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_CHx_SFR2_CRC_LEN                                      RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_CHx_SFR2_OW (RO) */
#define RBA_REG_PSI5_CHx_SFR2_OW_POS                                       RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_CHx_SFR2_OW_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFR2_CER (RO) */
#define RBA_REG_PSI5_CHx_SFR2_CER_POS                                      RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_CHx_SFR2_CER_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFR2_SLOT_NO (RO) */
#define RBA_REG_PSI5_CHx_SFR2_SLOT_NO_POS                                  RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_CHx_SFR2_SLOT_NO_LEN                                  RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_CHx_SFR3_DATA (RO) */
#define RBA_REG_PSI5_CHx_SFR3_DATA_POS                                     RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_SFR3_DATA_LEN                                     RBA_REG_PSI5_UL(12)

/* RBA_REG_PSI5_CHx_SFR3_IDDATA (RO) */
#define RBA_REG_PSI5_CHx_SFR3_IDDATA_POS                                   RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_CHx_SFR3_IDDATA_LEN                                   RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_CHx_SFR3_ID (RW) */
#define RBA_REG_PSI5_CHx_SFR3_ID_POS                                       RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_CHx_SFR3_ID_LEN                                       RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_CHx_SFR3_C (RO) */
#define RBA_REG_PSI5_CHx_SFR3_C_POS                                        RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_CHx_SFR3_C_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFR3_CRC (RW) */
#define RBA_REG_PSI5_CHx_SFR3_CRC_POS                                      RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_CHx_SFR3_CRC_LEN                                      RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_CHx_SFR3_OW (RO) */
#define RBA_REG_PSI5_CHx_SFR3_OW_POS                                       RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_CHx_SFR3_OW_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFR3_CER (RO) */
#define RBA_REG_PSI5_CHx_SFR3_CER_POS                                      RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_CHx_SFR3_CER_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFR3_SLOT_NO (RO) */
#define RBA_REG_PSI5_CHx_SFR3_SLOT_NO_POS                                  RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_CHx_SFR3_SLOT_NO_LEN                                  RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_CHx_SFR4_DATA (RO) */
#define RBA_REG_PSI5_CHx_SFR4_DATA_POS                                     RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_SFR4_DATA_LEN                                     RBA_REG_PSI5_UL(12)

/* RBA_REG_PSI5_CHx_SFR4_IDDATA (RO) */
#define RBA_REG_PSI5_CHx_SFR4_IDDATA_POS                                   RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_CHx_SFR4_IDDATA_LEN                                   RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_CHx_SFR4_ID (RW) */
#define RBA_REG_PSI5_CHx_SFR4_ID_POS                                       RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_CHx_SFR4_ID_LEN                                       RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_CHx_SFR4_C (RO) */
#define RBA_REG_PSI5_CHx_SFR4_C_POS                                        RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_CHx_SFR4_C_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFR4_CRC (RW) */
#define RBA_REG_PSI5_CHx_SFR4_CRC_POS                                      RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_CHx_SFR4_CRC_LEN                                      RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_CHx_SFR4_OW (RO) */
#define RBA_REG_PSI5_CHx_SFR4_OW_POS                                       RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_CHx_SFR4_OW_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFR4_CER (RO) */
#define RBA_REG_PSI5_CHx_SFR4_CER_POS                                      RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_CHx_SFR4_CER_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFR4_SLOT_NO (RO) */
#define RBA_REG_PSI5_CHx_SFR4_SLOT_NO_POS                                  RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_CHx_SFR4_SLOT_NO_LEN                                  RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_CHx_SFR5_DATA (RO) */
#define RBA_REG_PSI5_CHx_SFR5_DATA_POS                                     RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_SFR5_DATA_LEN                                     RBA_REG_PSI5_UL(12)

/* RBA_REG_PSI5_CHx_SFR5_IDDATA (RO) */
#define RBA_REG_PSI5_CHx_SFR5_IDDATA_POS                                   RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_CHx_SFR5_IDDATA_LEN                                   RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_CHx_SFR5_ID (RW) */
#define RBA_REG_PSI5_CHx_SFR5_ID_POS                                       RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_CHx_SFR5_ID_LEN                                       RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_CHx_SFR5_C (RO) */
#define RBA_REG_PSI5_CHx_SFR5_C_POS                                        RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_CHx_SFR5_C_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFR5_CRC (RW) */
#define RBA_REG_PSI5_CHx_SFR5_CRC_POS                                      RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_CHx_SFR5_CRC_LEN                                      RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_CHx_SFR5_OW (RO) */
#define RBA_REG_PSI5_CHx_SFR5_OW_POS                                       RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_CHx_SFR5_OW_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFR5_CER (RO) */
#define RBA_REG_PSI5_CHx_SFR5_CER_POS                                      RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_CHx_SFR5_CER_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFR5_SLOT_NO (RO) */
#define RBA_REG_PSI5_CHx_SFR5_SLOT_NO_POS                                  RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_CHx_SFR5_SLOT_NO_LEN                                  RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_CHx_SFR6_DATA (RO) */
#define RBA_REG_PSI5_CHx_SFR6_DATA_POS                                     RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_SFR6_DATA_LEN                                     RBA_REG_PSI5_UL(12)

/* RBA_REG_PSI5_CHx_SFR6_IDDATA (RO) */
#define RBA_REG_PSI5_CHx_SFR6_IDDATA_POS                                   RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_CHx_SFR6_IDDATA_LEN                                   RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_CHx_SFR6_ID (RW) */
#define RBA_REG_PSI5_CHx_SFR6_ID_POS                                       RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_CHx_SFR6_ID_LEN                                       RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_CHx_SFR6_C (RO) */
#define RBA_REG_PSI5_CHx_SFR6_C_POS                                        RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_CHx_SFR6_C_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFR6_CRC (RW) */
#define RBA_REG_PSI5_CHx_SFR6_CRC_POS                                      RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_CHx_SFR6_CRC_LEN                                      RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_CHx_SFR6_OW (RO) */
#define RBA_REG_PSI5_CHx_SFR6_OW_POS                                       RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_CHx_SFR6_OW_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFR6_CER (RO) */
#define RBA_REG_PSI5_CHx_SFR6_CER_POS                                      RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_CHx_SFR6_CER_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFR6_SLOT_NO (RO) */
#define RBA_REG_PSI5_CHx_SFR6_SLOT_NO_POS                                  RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_CHx_SFR6_SLOT_NO_LEN                                  RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_CHx_NDSR_NDS (RW) */
#define RBA_REG_PSI5_CHx_NDSR_NDS_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_NDSR_NDS_LEN                                      RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_CHx_OWSR_OWS (RW) */
#define RBA_REG_PSI5_CHx_OWSR_OWS_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_OWSR_OWS_LEN                                      RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_CHx_EISR_ERROR (RW) */
#define RBA_REG_PSI5_CHx_EISR_ERROR_POS                                    RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_EISR_ERROR_LEN                                    RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_CHx_SNDSR_SNDS (RW) */
#define RBA_REG_PSI5_CHx_SNDSR_SNDS_POS                                    RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_SNDSR_SNDS_LEN                                    RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_CHx_SOWSR_SOWS (RW) */
#define RBA_REG_PSI5_CHx_SOWSR_SOWS_POS                                    RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_SOWSR_SOWS_LEN                                    RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_CHx_SEISR_SERROR (RW) */
#define RBA_REG_PSI5_CHx_SEISR_SERROR_POS                                  RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_SEISR_SERROR_LEN                                  RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_CHx_SSESR_SNVSM (RW) */
#define RBA_REG_PSI5_CHx_SSESR_SNVSM_POS                                   RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_SSESR_SNVSM_LEN                                   RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_CHx_SSESR_SOWSM (RW) */
#define RBA_REG_PSI5_CHx_SSESR_SOWSM_POS                                   RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_CHx_SSESR_SOWSM_LEN                                   RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_CHx_SSESR_SCESM (RW) */
#define RBA_REG_PSI5_CHx_SSESR_SCESM_POS                                   RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_CHx_SSESR_SCESM_LEN                                   RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_CHx_STSRR_STSV (RO) */
#define RBA_REG_PSI5_CHx_STSRR_STSV_POS                                    RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_STSRR_STSV_LEN                                    RBA_REG_PSI5_UL(24)

/* RBA_REG_PSI5_CHx_DTSRR_DTSV (RO) */
#define RBA_REG_PSI5_CHx_DTSRR_DTSV_POS                                    RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_DTSRR_DTSV_LEN                                    RBA_REG_PSI5_UL(24)

/* RBA_REG_PSI5_CHx_DTSRR_SLOT_COUNTER (RO) */
#define RBA_REG_PSI5_CHx_DTSRR_SLOT_COUNTER_POS                            RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_CHx_DTSRR_SLOT_COUNTER_LEN                            RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_CHx_SFCR1_CRCP (RO) */
#define RBA_REG_PSI5_CHx_SFCR1_CRCP_POS                                    RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_SFCR1_CRCP_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFCR1_DRL (RO) */
#define RBA_REG_PSI5_CHx_SFCR1_DRL_POS                                     RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_CHx_SFCR1_DRL_LEN                                     RBA_REG_PSI5_UL(5)

/* RBA_REG_PSI5_CHx_SFCR1_SMCL (RO) */
#define RBA_REG_PSI5_CHx_SFCR1_SMCL_POS                                    RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_CHx_SFCR1_SMCL_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFCR1_TS_CAPT (RO) */
#define RBA_REG_PSI5_CHx_SFCR1_TS_CAPT_POS                                 RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_CHx_SFCR1_TS_CAPT_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFCR1_SLOT_EN (RO) */
#define RBA_REG_PSI5_CHx_SFCR1_SLOT_EN_POS                                 RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_CHx_SFCR1_SLOT_EN_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFCR2_CRCP (RO) */
#define RBA_REG_PSI5_CHx_SFCR2_CRCP_POS                                    RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_SFCR2_CRCP_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFCR2_DRL (RO) */
#define RBA_REG_PSI5_CHx_SFCR2_DRL_POS                                     RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_CHx_SFCR2_DRL_LEN                                     RBA_REG_PSI5_UL(5)

/* RBA_REG_PSI5_CHx_SFCR2_SMCL (RO) */
#define RBA_REG_PSI5_CHx_SFCR2_SMCL_POS                                    RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_CHx_SFCR2_SMCL_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFCR2_TS_CAPT (RO) */
#define RBA_REG_PSI5_CHx_SFCR2_TS_CAPT_POS                                 RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_CHx_SFCR2_TS_CAPT_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFCR2_SLOT_EN (RO) */
#define RBA_REG_PSI5_CHx_SFCR2_SLOT_EN_POS                                 RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_CHx_SFCR2_SLOT_EN_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFCR3_CRCP (RO) */
#define RBA_REG_PSI5_CHx_SFCR3_CRCP_POS                                    RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_SFCR3_CRCP_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFCR3_DRL (RO) */
#define RBA_REG_PSI5_CHx_SFCR3_DRL_POS                                     RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_CHx_SFCR3_DRL_LEN                                     RBA_REG_PSI5_UL(5)

/* RBA_REG_PSI5_CHx_SFCR3_SMCL (RO) */
#define RBA_REG_PSI5_CHx_SFCR3_SMCL_POS                                    RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_CHx_SFCR3_SMCL_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFCR3_TS_CAPT (RO) */
#define RBA_REG_PSI5_CHx_SFCR3_TS_CAPT_POS                                 RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_CHx_SFCR3_TS_CAPT_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFCR3_SLOT_EN (RO) */
#define RBA_REG_PSI5_CHx_SFCR3_SLOT_EN_POS                                 RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_CHx_SFCR3_SLOT_EN_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFCR4_CRCP (RO) */
#define RBA_REG_PSI5_CHx_SFCR4_CRCP_POS                                    RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_SFCR4_CRCP_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFCR4_DRL (RO) */
#define RBA_REG_PSI5_CHx_SFCR4_DRL_POS                                     RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_CHx_SFCR4_DRL_LEN                                     RBA_REG_PSI5_UL(5)

/* RBA_REG_PSI5_CHx_SFCR4_SMCL (RO) */
#define RBA_REG_PSI5_CHx_SFCR4_SMCL_POS                                    RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_CHx_SFCR4_SMCL_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFCR4_TS_CAPT (RO) */
#define RBA_REG_PSI5_CHx_SFCR4_TS_CAPT_POS                                 RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_CHx_SFCR4_TS_CAPT_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFCR4_SLOT_EN (RO) */
#define RBA_REG_PSI5_CHx_SFCR4_SLOT_EN_POS                                 RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_CHx_SFCR4_SLOT_EN_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFCR5_CRCP (RO) */
#define RBA_REG_PSI5_CHx_SFCR5_CRCP_POS                                    RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_SFCR5_CRCP_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFCR5_DRL (RO) */
#define RBA_REG_PSI5_CHx_SFCR5_DRL_POS                                     RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_CHx_SFCR5_DRL_LEN                                     RBA_REG_PSI5_UL(5)

/* RBA_REG_PSI5_CHx_SFCR5_SMCL (RO) */
#define RBA_REG_PSI5_CHx_SFCR5_SMCL_POS                                    RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_CHx_SFCR5_SMCL_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFCR5_TS_CAPT (RO) */
#define RBA_REG_PSI5_CHx_SFCR5_TS_CAPT_POS                                 RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_CHx_SFCR5_TS_CAPT_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFCR5_SLOT_EN (RO) */
#define RBA_REG_PSI5_CHx_SFCR5_SLOT_EN_POS                                 RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_CHx_SFCR5_SLOT_EN_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFCR6_CRCP (RO) */
#define RBA_REG_PSI5_CHx_SFCR6_CRCP_POS                                    RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_SFCR6_CRCP_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFCR6_DRL (RO) */
#define RBA_REG_PSI5_CHx_SFCR6_DRL_POS                                     RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_CHx_SFCR6_DRL_LEN                                     RBA_REG_PSI5_UL(5)

/* RBA_REG_PSI5_CHx_SFCR6_SMCL (RO) */
#define RBA_REG_PSI5_CHx_SFCR6_SMCL_POS                                    RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_CHx_SFCR6_SMCL_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFCR6_TS_CAPT (RO) */
#define RBA_REG_PSI5_CHx_SFCR6_TS_CAPT_POS                                 RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_CHx_SFCR6_TS_CAPT_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFCR6_SLOT_EN (RO) */
#define RBA_REG_PSI5_CHx_SFCR6_SLOT_EN_POS                                 RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_CHx_SFCR6_SLOT_EN_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_S1SBR_S1SBT (RO) */
#define RBA_REG_PSI5_CHx_S1SBR_S1SBT_POS                                   RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_S1SBR_S1SBT_LEN                                   RBA_REG_PSI5_UL(15)

/* RBA_REG_PSI5_CHx_S2SBR_S2SBT (RO) */
#define RBA_REG_PSI5_CHx_S2SBR_S2SBT_POS                                   RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_S2SBR_S2SBT_LEN                                   RBA_REG_PSI5_UL(15)

/* RBA_REG_PSI5_CHx_S3SBR_S3SBT (RO) */
#define RBA_REG_PSI5_CHx_S3SBR_S3SBT_POS                                   RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_S3SBR_S3SBT_LEN                                   RBA_REG_PSI5_UL(15)

/* RBA_REG_PSI5_CHx_S4SBR_S4SBT (RO) */
#define RBA_REG_PSI5_CHx_S4SBR_S4SBT_POS                                   RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_S4SBR_S4SBT_LEN                                   RBA_REG_PSI5_UL(15)

/* RBA_REG_PSI5_CHx_S5SBR_S5SBT (RO) */
#define RBA_REG_PSI5_CHx_S5SBR_S5SBT_POS                                   RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_S5SBR_S5SBT_LEN                                   RBA_REG_PSI5_UL(15)

/* RBA_REG_PSI5_CHx_S6SBR_S6SBT (RO) */
#define RBA_REG_PSI5_CHx_S6SBR_S6SBT_POS                                   RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_S6SBR_S6SBT_LEN                                   RBA_REG_PSI5_UL(15)

/* RBA_REG_PSI5_CHx_SNEBR_SNEBT (RW) */
#define RBA_REG_PSI5_CHx_SNEBR_SNEBT_POS                                   RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_SNEBR_SNEBT_LEN                                   RBA_REG_PSI5_UL(15)

/* RBA_REG_PSI5_CHx_SNEBR_SLOT_NO (RO) */
#define RBA_REG_PSI5_CHx_SNEBR_SLOT_NO_POS                                 RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_CHx_SNEBR_SLOT_NO_LEN                                 RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_CHx_DOBCR_OP_SEL (RW) */
#define RBA_REG_PSI5_CHx_DOBCR_OP_SEL_POS                                  RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_CHx_DOBCR_OP_SEL_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_DOBCR_SP_PULSE_SEL (RW) */
#define RBA_REG_PSI5_CHx_DOBCR_SP_PULSE_SEL_POS                            RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_CHx_DOBCR_SP_PULSE_SEL_LEN                            RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_DOBCR_GTM_TRIG_SEL (RW) */
#define RBA_REG_PSI5_CHx_DOBCR_GTM_TRIG_SEL_POS                            RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_CHx_DOBCR_GTM_TRIG_SEL_LEN                            RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_DOBCR_V13_EN (RW) */
#define RBA_REG_PSI5_CHx_DOBCR_V13_EN_POS                                  RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_CHx_DOBCR_V13_EN_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_DOBCR_DSR_RST (RW) */
#define RBA_REG_PSI5_CHx_DOBCR_DSR_RST_POS                                 RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_CHx_DOBCR_DSR_RST_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_DOBCR_DBR_RST (RW) */
#define RBA_REG_PSI5_CHx_DOBCR_DBR_RST_POS                                 RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_CHx_DOBCR_DBR_RST_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_MDDIS_OFF_MDDIS_OFF (RO) */
#define RBA_REG_PSI5_CHx_MDDIS_OFF_MDDIS_OFF_POS                           RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_MDDIS_OFF_MDDIS_OFF_LEN                           RBA_REG_PSI5_UL(7)

/* RBA_REG_PSI5_CHx_PW0D_PULSE_WIDTH0 (RO) */
#define RBA_REG_PSI5_CHx_PW0D_PULSE_WIDTH0_POS                             RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_PW0D_PULSE_WIDTH0_LEN                             RBA_REG_PSI5_UL(7)

/* RBA_REG_PSI5_CHx_PW1D_PULSE_WIDTH1 (RO) */
#define RBA_REG_PSI5_CHx_PW1D_PULSE_WIDTH1_POS                             RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_PW1D_PULSE_WIDTH1_LEN                             RBA_REG_PSI5_UL(7)

/* RBA_REG_PSI5_CHx_CTPR_CTPR (RO) */
#define RBA_REG_PSI5_CHx_CTPR_CTPR_POS                                     RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_CTPR_CTPR_LEN                                     RBA_REG_PSI5_UL(16)

/* RBA_REG_PSI5_CHx_CIPR_CIPR (RO) */
#define RBA_REG_PSI5_CHx_CIPR_CIPR_POS                                     RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_CIPR_CIPR_LEN                                     RBA_REG_PSI5_UL(16)

/* RBA_REG_PSI5_CHx_DPRL_A (RW) */
#define RBA_REG_PSI5_CHx_DPRL_A_POS                                        RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_DPRL_A_LEN                                        RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_CHx_DPRL_D (RW) */
#define RBA_REG_PSI5_CHx_DPRL_D_POS                                        RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_CHx_DPRL_D_LEN                                        RBA_REG_PSI5_UL(20)

/* RBA_REG_PSI5_CHx_DPRH_DPRH (RO) */
#define RBA_REG_PSI5_CHx_DPRH_DPRH_POS                                     RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_DPRH_DPRH_LEN                                     RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_CHx_DBRL_STARTSEQ (RW) */
#define RBA_REG_PSI5_CHx_DBRL_STARTSEQ_POS                                 RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_DBRL_STARTSEQ_LEN                                 RBA_REG_PSI5_UL(9)

/* RBA_REG_PSI5_CHx_DBRL_SNRADRCTL (RW) */
#define RBA_REG_PSI5_CHx_DBRL_SNRADRCTL_POS                                RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_CHx_DBRL_SNRADRCTL_LEN                                RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_CHx_DBRL_CMDPAYLD3 (RW) */
#define RBA_REG_PSI5_CHx_DBRL_CMDPAYLD3_POS                                RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_CHx_DBRL_CMDPAYLD3_LEN                                RBA_REG_PSI5_UL(2)

/* RBA_REG_PSI5_CHx_DBRL_STUFF2 (RW) */
#define RBA_REG_PSI5_CHx_DBRL_STUFF2_POS                                   RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_CHx_DBRL_STUFF2_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_DBRL_CMDPAYLD2 (RW) */
#define RBA_REG_PSI5_CHx_DBRL_CMDPAYLD2_POS                                RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_CHx_DBRL_CMDPAYLD2_LEN                                RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_CHx_DBRL_STUFF1 (RW) */
#define RBA_REG_PSI5_CHx_DBRL_STUFF1_POS                                   RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_CHx_DBRL_STUFF1_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_DBRL_CMDPAYLD1 (RW) */
#define RBA_REG_PSI5_CHx_DBRL_CMDPAYLD1_POS                                RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_CHx_DBRL_CMDPAYLD1_LEN                                RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_CHx_DBRL_STUFF0 (RW) */
#define RBA_REG_PSI5_CHx_DBRL_STUFF0_POS                                   RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_CHx_DBRL_STUFF0_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_DBRL_CMDPAYLD0 (RW) */
#define RBA_REG_PSI5_CHx_DBRL_CMDPAYLD0_POS                                RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_CHx_DBRL_CMDPAYLD0_LEN                                RBA_REG_PSI5_UL(2)

/* RBA_REG_PSI5_CHx_DBRH_CMDPAYLD0 (RW) */
#define RBA_REG_PSI5_CHx_DBRH_CMDPAYLD0_POS                                RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_DBRH_CMDPAYLD0_LEN                                RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_CHx_DBRH_STUFF (RW) */
#define RBA_REG_PSI5_CHx_DBRH_STUFF_POS                                    RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_CHx_DBRH_STUFF_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_DBRH_CRC (RW) */
#define RBA_REG_PSI5_CHx_DBRH_CRCPOS                                       RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_CHx_DBRH_CRC_LEN                                      RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_CHx_DSRL_STARTSEQ (RW) */
#define RBA_REG_PSI5_CHx_DSRL_STARTSEQ_POS                                 RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_DSRL_STARTSEQ_LEN                                 RBA_REG_PSI5_UL(9)

/* RBA_REG_PSI5_CHx_DSRL_SNRADRCTL (RW) */
#define RBA_REG_PSI5_CHx_DSRL_SNRADRCTL_POS                                RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_CHx_DSRL_SNRADRCTL_LEN                                RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_CHx_DSRL_CMDPAYLD3 (RW) */
#define RBA_REG_PSI5_CHx_DSRL_CMDPAYLD3_POS                                RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_CHx_DSRL_CMDPAYLD3_LEN                                RBA_REG_PSI5_UL(2)

/* RBA_REG_PSI5_CHx_DSRL_STUFF2 (RW) */
#define RBA_REG_PSI5_CHx_DSRL_STUFF2_POS                                   RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_CHx_DSRL_STUFF2_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_DSRL_CMDPAYLD2 (RW) */
#define RBA_REG_PSI5_CHx_DSRL_CMDPAYLD2_POS                                RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_CHx_DSRL_CMDPAYLD2_LEN                                RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_CHx_DSRL_STUFF1 (RW) */
#define RBA_REG_PSI5_CHx_DSRL_STUFF1_POS                                   RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_CHx_DSRL_STUFF1_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_DSRL_CMDPAYLD1 (RW) */
#define RBA_REG_PSI5_CHx_DSRL_CMDPAYLD1_POS                                RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_CHx_DSRL_CMDPAYLD1_LEN                                RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_CHx_DSRL_STUFF0 (RW) */
#define RBA_REG_PSI5_CHx_DSRL_STUFF0_POS                                   RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_CHx_DSRL_STUFF0_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_DSRL_CMDPAYLD0 (RW) */
#define RBA_REG_PSI5_CHx_DSRL_CMDPAYLD0_POS                                RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_CHx_DSRL_CMDPAYLD0_LEN                                RBA_REG_PSI5_UL(2)

/* RBA_REG_PSI5_CHx_DSRH_D (RW) */
#define RBA_REG_PSI5_CHx_DSRH_D_POS                                        RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_DSRH_D_LEN                                        RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_CHx_DSRH_STUFF (RW) */
#define RBA_REG_PSI5_CHx_DSRH_STUFF_POS                                    RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_CHx_DSRH_STUFF_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_DSRH_CRC (RW) */
#define RBA_REG_PSI5_CHx_DSRH_CRCPOS                                       RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_CHx_DSRH_CRC_LEN                                      RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_0_GCR_GLOBAL_DISABLE_REQ (RW) */
#define RBA_REG_PSI5_0_GCR_GLOBAL_DISABLE_REQ_POS                          RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_GCR_GLOBAL_DISABLE_REQ_LEN                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_GCR_CTC_GED (RW) */
#define RBA_REG_PSI5_0_GCR_CTC_GED_POS                                     RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_0_GCR_CTC_GED_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_PCCR_PSI5_CH_EN (RW) */
#define RBA_REG_PSI5_0_CHx_PCCR_PSI5_CH_EN_POS                             RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_PCCR_PSI5_CH_EN_LEN                             RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_PCCR_PSI5_CH_CONFIG (RW) */
#define RBA_REG_PSI5_0_CHx_PCCR_PSI5_CH_CONFIG_POS                         RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_0_CHx_PCCR_PSI5_CH_CONFIG_LEN                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_PCCR_MODE (RW) */
#define RBA_REG_PSI5_0_CHx_PCCR_MODE_POS                                   RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_0_CHx_PCCR_MODE_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_PCCR_BIT_RATE (RW) */
#define RBA_REG_PSI5_0_CHx_PCCR_BIT_RATE_POS                               RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_0_CHx_PCCR_BIT_RATE_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_PCCR_FAST_CLR_PSI5 (RW) */
#define RBA_REG_PSI5_0_CHx_PCCR_FAST_CLR_PSI5_POS                          RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_0_CHx_PCCR_FAST_CLR_PSI5_LEN                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_PCCR_FAST_CLR_SENT (RW) */
#define RBA_REG_PSI5_0_CHx_PCCR_FAST_CLR_SENT_POS                          RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_0_CHx_PCCR_FAST_CLR_SENT_LEN                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_PCCR_SP_TS_CLK_SEL (RW) */
#define RBA_REG_PSI5_0_CHx_PCCR_SP_TS_CLK_SEL_POS                          RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_0_CHx_PCCR_SP_TS_CLK_SEL_LEN                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_PCCR_DEBUG_FREE_E_CTRL (RW) */
#define RBA_REG_PSI5_0_CHx_PCCR_DEBUG_FREE_E_CTRL_POS                      RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_0_CHx_PCCR_DEBUG_FREE_E_CTRL_LEN                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_PCCR_DEBUG_EN (RW) */
#define RBA_REG_PSI5_0_CHx_PCCR_DEBUG_EN_POS                               RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_0_CHx_PCCR_DEBUG_EN_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_PCCR_ERROR_SELECT (RW) */
#define RBA_REG_PSI5_0_CHx_PCCR_ERROR_SELECT_POS                           RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_0_CHx_PCCR_ERROR_SELECT_LEN                           RBA_REG_PSI5_UL(5)

/* RBA_REG_PSI5_0_CHx_PCCR_MEM_DEPTH (RW) */
#define RBA_REG_PSI5_0_CHx_PCCR_MEM_DEPTH_POS                              RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_0_CHx_PCCR_MEM_DEPTH_LEN                              RBA_REG_PSI5_UL(5)

/* RBA_REG_PSI5_0_CHx_PCCR_CTC_ED (RW) */
#define RBA_REG_PSI5_0_CHx_PCCR_CTC_ED_POS                                 RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_0_CHx_PCCR_CTC_ED_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_PCCR_CTC_GED_SEL (RW) */
#define RBA_REG_PSI5_0_CHx_PCCR_CTC_GED_SEL_POS                            RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_0_CHx_PCCR_CTC_GED_SEL_LEN                            RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_DCR_DMA_PM_DS_CONFIG (RW) */
#define RBA_REG_PSI5_0_CHx_DCR_DMA_PM_DS_CONFIG_POS                        RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_DCR_DMA_PM_DS_CONFIG_LEN                        RBA_REG_PSI5_UL(2)

/* RBA_REG_PSI5_0_CHx_DCR_DMA_EN_SF (RW) */
#define RBA_REG_PSI5_0_CHx_DCR_DMA_EN_SF_POS                               RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_0_CHx_DCR_DMA_EN_SF_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_DCR_IE_DMA_PM_DS_UF (RW) */
#define RBA_REG_PSI5_0_CHx_DCR_IE_DMA_PM_DS_UF_POS                         RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_0_CHx_DCR_IE_DMA_PM_DS_UF_LEN                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_DCR_IE_DMA_SFUF (RW) */
#define RBA_REG_PSI5_0_CHx_DCR_IE_DMA_SFUF_POS                             RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_0_CHx_DCR_IE_DMA_SFUF_LEN                             RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_DCR_IE_DMA_PM_DS_FIFO_FULL (RW) */
#define RBA_REG_PSI5_0_CHx_DCR_IE_DMA_PM_DS_FIFO_FULL_POS                  RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_0_CHx_DCR_IE_DMA_PM_DS_FIFO_FULL_LEN                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_DCR_IE_DMA_TF_PM_DS (RW) */
#define RBA_REG_PSI5_0_CHx_DCR_IE_DMA_TF_PM_DS_POS                         RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_0_CHx_DCR_IE_DMA_TF_PM_DS_LEN                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_DCR_IE_DMA_TF_SF (RW) */
#define RBA_REG_PSI5_0_CHx_DCR_IE_DMA_TF_SF_POS                            RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_0_CHx_DCR_IE_DMA_TF_SF_LEN                            RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_DCR_DMA_PM_DS_WM (RW) */
#define RBA_REG_PSI5_0_CHx_DCR_DMA_PM_DS_WM_POS                            RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_0_CHx_DCR_DMA_PM_DS_WM_LEN                            RBA_REG_PSI5_UL(5)

/* RBA_REG_PSI5_0_CHx_DSR_IS_DMA_PM_DS_UF (RW) */
#define RBA_REG_PSI5_0_CHx_DSR_IS_DMA_PM_DS_UF_POS                         RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_0_CHx_DSR_IS_DMA_PM_DS_UF_LEN                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_DSR_IS_DMA_SFUF (RW) */
#define RBA_REG_PSI5_0_CHx_DSR_IS_DMA_SFUF_POS                             RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_0_CHx_DSR_IS_DMA_SFUF_LEN                             RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_DSR_IS_DMA_PM_DS_FIFO_FULL (RW) */
#define RBA_REG_PSI5_0_CHx_DSR_IS_DMA_PM_DS_FIFO_FULL_POS                  RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_0_CHx_DSR_IS_DMA_PM_DS_FIFO_FULL_LEN                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_DSR_IS_DMA_TF_PM_DS (W1C) */
#define RBA_REG_PSI5_0_CHx_DSR_IS_DMA_TF_PM_DS_POS                         RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_0_CHx_DSR_IS_DMA_TF_PM_DS_LEN                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_DSR_IS_DMA_TF_SF (RW) */
#define RBA_REG_PSI5_0_CHx_DSR_IS_DMA_TF_SF_POS                            RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_0_CHx_DSR_IS_DMA_TF_SF_LEN                            RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_GICR_IE_NVSM (RW) */
#define RBA_REG_PSI5_0_CHx_GICR_IE_NVSM_POS                                RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_GICR_IE_NVSM_LEN                                RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_0_CHx_GICR_IE_OWSM (RW) */
#define RBA_REG_PSI5_0_CHx_GICR_IE_OWSM_POS                                RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_0_CHx_GICR_IE_OWSM_LEN                                RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_0_CHx_GICR_IE_PRR (RW) */
#define RBA_REG_PSI5_0_CHx_GICR_IE_PRR_POS                                 RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_0_CHx_GICR_IE_PRR_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_GICR_IE_BRR (RW) */
#define RBA_REG_PSI5_0_CHx_GICR_IE_BRR_POS                                 RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_0_CHx_GICR_IE_BRR_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_GICR_IE_DSRR (RW) */
#define RBA_REG_PSI5_0_CHx_GICR_IE_DSRR_POS                                RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_0_CHx_GICR_IE_DSRR_LEN                                RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_GICR_IE_PROW (RW) */
#define RBA_REG_PSI5_0_CHx_GICR_IE_PROW_POS                                RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_0_CHx_GICR_IE_PROW_LEN                                RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_GICR_IE_BROW (RW) */
#define RBA_REG_PSI5_0_CHx_GICR_IE_BROW_POS                                RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_0_CHx_GICR_IE_BROW_LEN                                RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_GICR_IE_DSROW (RW) */
#define RBA_REG_PSI5_0_CHx_GICR_IE_DSROW_POS                               RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_0_CHx_GICR_IE_DSROW_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_GICR_IE_DTS (RW) */
#define RBA_REG_PSI5_0_CHx_GICR_IE_DTS_POS                                 RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_0_CHx_GICR_IE_DTS_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_GICR_IE_STS (RW) */
#define RBA_REG_PSI5_0_CHx_GICR_IE_STS_POS                                 RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_0_CHx_GICR_IE_STS_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_GICR_IE_CESM (RW) */
#define RBA_REG_PSI5_0_CHx_GICR_IE_CESM_POS                                RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_0_CHx_GICR_IE_CESM_LEN                                RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_0_CHx_NDICR_IE_ND (RW) */
#define RBA_REG_PSI5_0_CHx_NDICR_IE_ND_POS                                 RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_NDICR_IE_ND_LEN                                 RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_0_CHx_OWICR_IE_OW (RW) */
#define RBA_REG_PSI5_0_CHx_OWICR_IE_OW_POS                                 RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_OWICR_IE_OW_LEN                                 RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_0_CHx_EICR_IE_ERROR (RW) */
#define RBA_REG_PSI5_0_CHx_EICR_IE_ERROR_POS                               RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_EICR_IE_ERROR_LEN                               RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_0_CHx_GISR_IS_NVSM (RW) */
#define RBA_REG_PSI5_0_CHx_GISR_IS_NVSM_POS                                RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_GISR_IS_NVSM_LEN                                RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_0_CHx_GISR_IS_OWSM (RW) */
#define RBA_REG_PSI5_0_CHx_GISR_IS_OWSM_POS                                RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_0_CHx_GISR_IS_OWSM_LEN                                RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_0_CHx_GISR_DPR_RDY (RW) */
#define RBA_REG_PSI5_0_CHx_GISR_DPR_RDY_POS                                RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_0_CHx_GISR_DPR_RDY_LEN                                RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_GISR_DBR_RDY (RW) */
#define RBA_REG_PSI5_0_CHx_GISR_DBR_RDY_POS                                RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_0_CHx_GISR_DBR_RDY_LEN                                RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_GISR_DSR_RDY (RW) */
#define RBA_REG_PSI5_0_CHx_GISR_DSR_RDY_POS                                RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_0_CHx_GISR_DSR_RDY_LEN                                RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_GISR_IS_PROW (RW) */
#define RBA_REG_PSI5_0_CHx_GISR_IS_PROW_POS                                RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_0_CHx_GISR_IS_PROW_LEN                                RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_GISR_IS_BROW (RW) */
#define RBA_REG_PSI5_0_CHx_GISR_IS_BROW_POS                                RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_0_CHx_GISR_IS_BROW_LEN                                RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_GISR_IS_DSROW (RW) */
#define RBA_REG_PSI5_0_CHx_GISR_IS_DSROW_POS                               RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_0_CHx_GISR_IS_DSROW_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_GISR_IS_DTS (RW) */
#define RBA_REG_PSI5_0_CHx_GISR_IS_DTS_POS                                 RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_0_CHx_GISR_IS_DTS_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_GISR_IS_STS (RW) */
#define RBA_REG_PSI5_0_CHx_GISR_IS_STS_POS                                 RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_0_CHx_GISR_IS_STS_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_GISR_IS_CESM (RW) */
#define RBA_REG_PSI5_0_CHx_GISR_IS_CESM_POS                                RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_0_CHx_GISR_IS_CESM_LEN                                RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_0_CHx_DPMR_PSI5_RXDATA (RO) */
#define RBA_REG_PSI5_0_CHx_DPMR_PSI5_RXDATA_POS                            RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_DPMR_PSI5_RXDATA_LEN                            RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_0_CHx_DSFR_SENT_RXDAT (RO) */
#define RBA_REG_PSI5_0_CHx_DSFR_SENT_RXDAT_POS                             RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_DSFR_SENT_RXDAT_LEN                             RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_0_CHx_DDSR_DDS (RO) */
#define RBA_REG_PSI5_0_CHx_DDSR_DDS_POS                                    RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_DDSR_DDS_LEN                                    RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_0_CHx_PMRRL_C (RO) */
#define RBA_REG_PSI5_0_CHx_PMRRL_C_POS                                     RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_PMRRL_C_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_PMRRL_CRC (RO) */
#define RBA_REG_PSI5_0_CHx_PMRRL_CRC_POS                                   RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_0_CHx_PMRRL_CRC_LEN                                   RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_0_CHx_PMRRL_DATA_REGION (RO) */
#define RBA_REG_PSI5_0_CHx_PMRRL_DATA_REGION_POS                           RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_0_CHx_PMRRL_DATA_REGION_LEN                           RBA_REG_PSI5_UL(28)

/* RBA_REG_PSI5_0_CHx_PMRRH_TIMESTAMPVALUE (RO) */
#define RBA_REG_PSI5_0_CHx_PMRRH_TIMESTAMPVALUE_POS                        RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_PMRRH_TIMESTAMPVALUE_LEN                        RBA_REG_PSI5_UL(24)

/* RBA_REG_PSI5_0_CHx_PMRRH_SLOTCOUNTER (RO) */
#define RBA_REG_PSI5_0_CHx_PMRRH_SLOTCOUNTER_POS                           RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_0_CHx_PMRRH_SLOTCOUNTER_LEN                           RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_0_CHx_PMRRH_T (RO) */
#define RBA_REG_PSI5_0_CHx_PMRRH_T_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_0_CHx_PMRRH_T_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_PMRRH_E (RO) */
#define RBA_REG_PSI5_0_CHx_PMRRH_E_POS                                     RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_0_CHx_PMRRH_E_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_PMRRH_EM (RO) */
#define RBA_REG_PSI5_0_CHx_PMRRH_EM_POS                                    RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_0_CHx_PMRRH_EM_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_PMRRH_F (RO) */
#define RBA_REG_PSI5_0_CHx_PMRRH_F_POS                                     RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_0_CHx_PMRRH_F_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_PMRLy_C (RO) */
#define RBA_REG_PSI5_0_CHx_PMRLy_C_POS                                     RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_PMRLy_C_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_PMRLy_CRCP (RO) */
#define RBA_REG_PSI5_0_CHx_PMRLy_CRCP_POS                                  RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_0_CHx_PMRLy_CRCP_LEN                                  RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_0_CHx_PMRLy_DATA_REGION (RO) */
#define RBA_REG_PSI5_0_CHx_PMRLy_DATA_REGION_POS                           RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_0_CHx_PMRLy_DATA_REGION_LEN                           RBA_REG_PSI5_UL(28)

/* RBA_REG_PSI5_0_CHx_PMRHy_TIMESTAMPVALUE (RO) */
#define RBA_REG_PSI5_0_CHx_PMRHy_TIMESTAMPVALUE_POS                        RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_PMRHy_TIMESTAMPVALUE_LEN                        RBA_REG_PSI5_UL(24)

/* RBA_REG_PSI5_0_CHx_PMRHy_SLOT_COUNTER (RO) */
#define RBA_REG_PSI5_0_CHx_PMRHy_SLOT_COUNTER_POS                          RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_0_CHx_PMRHy_SLOT_COUNTER_LEN                          RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_0_CHx_PMRHy_T (RO) */
#define RBA_REG_PSI5_0_CHx_PMRHy_T_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_0_CHx_PMRHy_T_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_PMRHy_E (RO) */
#define RBA_REG_PSI5_0_CHx_PMRHy_E_POS                                     RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_0_CHx_PMRHy_E_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_PMRHy_EM (RO) */
#define RBA_REG_PSI5_0_CHx_PMRHy_EM_POS                                    RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_0_CHx_PMRHy_EM_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_PMRHy_F (RO) */
#define RBA_REG_PSI5_0_CHx_PMRHy_F_POS                                     RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_0_CHx_PMRHy_F_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_PMRHy_O (RO) */
#define RBA_REG_PSI5_0_CHx_PMRHy_O_POS                                     RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_0_CHx_PMRHy_O_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFR1_DATA (RO) */
#define RBA_REG_PSI5_0_CHx_SFR1_DATA_POS                                   RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_SFR1_DATA_LEN                                   RBA_REG_PSI5_UL(12)

/* RBA_REG_PSI5_0_CHx_SFR1_IDDATA (RO) */
#define RBA_REG_PSI5_0_CHx_SFR1_IDDATA_POS                                 RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_0_CHx_SFR1_IDDATA_LEN                                 RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_0_CHx_SFR1_ID (RW) */
#define RBA_REG_PSI5_0_CHx_SFR1_ID_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_0_CHx_SFR1_ID_LEN                                     RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_0_CHx_SFR1_C (RO) */
#define RBA_REG_PSI5_0_CHx_SFR1_C_POS                                      RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_0_CHx_SFR1_C_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFR1_CRC (RW) */
#define RBA_REG_PSI5_0_CHx_SFR1_CRC_POS                                    RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_0_CHx_SFR1_CRC_LEN                                    RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_0_CHx_SFR1_OW (RO) */
#define RBA_REG_PSI5_0_CHx_SFR1_OW_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_0_CHx_SFR1_OW_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFR1_CER (RO) */
#define RBA_REG_PSI5_0_CHx_SFR1_CER_POS                                    RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_0_CHx_SFR1_CER_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFR1_SLOT_NO (RO) */
#define RBA_REG_PSI5_0_CHx_SFR1_SLOT_NO_POS                                RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_0_CHx_SFR1_SLOT_NO_LEN                                RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_0_CHx_SFR2_DATA (RO) */
#define RBA_REG_PSI5_0_CHx_SFR2_DATA_POS                                   RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_SFR2_DATA_LEN                                   RBA_REG_PSI5_UL(12)

/* RBA_REG_PSI5_0_CHx_SFR2_IDDATA (RO) */
#define RBA_REG_PSI5_0_CHx_SFR2_IDDATA_POS                                 RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_0_CHx_SFR2_IDDATA_LEN                                 RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_0_CHx_SFR2_ID (RW) */
#define RBA_REG_PSI5_0_CHx_SFR2_ID_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_0_CHx_SFR2_ID_LEN                                     RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_0_CHx_SFR2_C (RO) */
#define RBA_REG_PSI5_0_CHx_SFR2_C_POS                                      RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_0_CHx_SFR2_C_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFR2_CRC (RW) */
#define RBA_REG_PSI5_0_CHx_SFR2_CRC_POS                                    RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_0_CHx_SFR2_CRC_LEN                                    RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_0_CHx_SFR2_OW (RO) */
#define RBA_REG_PSI5_0_CHx_SFR2_OW_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_0_CHx_SFR2_OW_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFR2_CER (RO) */
#define RBA_REG_PSI5_0_CHx_SFR2_CER_POS                                    RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_0_CHx_SFR2_CER_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFR2_SLOT_NO (RO) */
#define RBA_REG_PSI5_0_CHx_SFR2_SLOT_NO_POS                                RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_0_CHx_SFR2_SLOT_NO_LEN                                RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_0_CHx_SFR3_DATA (RO) */
#define RBA_REG_PSI5_0_CHx_SFR3_DATA_POS                                   RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_SFR3_DATA_LEN                                   RBA_REG_PSI5_UL(12)

/* RBA_REG_PSI5_0_CHx_SFR3_IDDATA (RO) */
#define RBA_REG_PSI5_0_CHx_SFR3_IDDATA_POS                                 RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_0_CHx_SFR3_IDDATA_LEN                                 RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_0_CHx_SFR3_ID (RW) */
#define RBA_REG_PSI5_0_CHx_SFR3_ID_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_0_CHx_SFR3_ID_LEN                                     RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_0_CHx_SFR3_C (RO) */
#define RBA_REG_PSI5_0_CHx_SFR3_C_POS                                      RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_0_CHx_SFR3_C_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFR3_CRC (RW) */
#define RBA_REG_PSI5_0_CHx_SFR3_CRC_POS                                    RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_0_CHx_SFR3_CRC_LEN                                    RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_0_CHx_SFR3_OW (RO) */
#define RBA_REG_PSI5_0_CHx_SFR3_OW_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_0_CHx_SFR3_OW_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFR3_CER (RO) */
#define RBA_REG_PSI5_0_CHx_SFR3_CER_POS                                    RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_0_CHx_SFR3_CER_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFR3_SLOT_NO (RO) */
#define RBA_REG_PSI5_0_CHx_SFR3_SLOT_NO_POS                                RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_0_CHx_SFR3_SLOT_NO_LEN                                RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_0_CHx_SFR4_DATA (RO) */
#define RBA_REG_PSI5_0_CHx_SFR4_DATA_POS                                   RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_SFR4_DATA_LEN                                   RBA_REG_PSI5_UL(12)

/* RBA_REG_PSI5_0_CHx_SFR4_IDDATA (RO) */
#define RBA_REG_PSI5_0_CHx_SFR4_IDDATA_POS                                 RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_0_CHx_SFR4_IDDATA_LEN                                 RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_0_CHx_SFR4_ID (RW) */
#define RBA_REG_PSI5_0_CHx_SFR4_ID_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_0_CHx_SFR4_ID_LEN                                     RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_0_CHx_SFR4_C (RO) */
#define RBA_REG_PSI5_0_CHx_SFR4_C_POS                                      RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_0_CHx_SFR4_C_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFR4_CRC (RW) */
#define RBA_REG_PSI5_0_CHx_SFR4_CRC_POS                                    RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_0_CHx_SFR4_CRC_LEN                                    RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_0_CHx_SFR4_OW (RO) */
#define RBA_REG_PSI5_0_CHx_SFR4_OW_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_0_CHx_SFR4_OW_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFR4_CER (RO) */
#define RBA_REG_PSI5_0_CHx_SFR4_CER_POS                                    RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_0_CHx_SFR4_CER_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFR4_SLOT_NO (RO) */
#define RBA_REG_PSI5_0_CHx_SFR4_SLOT_NO_POS                                RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_0_CHx_SFR4_SLOT_NO_LEN                                RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_0_CHx_SFR5_DATA (RO) */
#define RBA_REG_PSI5_0_CHx_SFR5_DATA_POS                                   RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_SFR5_DATA_LEN                                   RBA_REG_PSI5_UL(12)

/* RBA_REG_PSI5_0_CHx_SFR5_IDDATA (RO) */
#define RBA_REG_PSI5_0_CHx_SFR5_IDDATA_POS                                 RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_0_CHx_SFR5_IDDATA_LEN                                 RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_0_CHx_SFR5_ID (RW) */
#define RBA_REG_PSI5_0_CHx_SFR5_ID_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_0_CHx_SFR5_ID_LEN                                     RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_0_CHx_SFR5_C (RO) */
#define RBA_REG_PSI5_0_CHx_SFR5_C_POS                                      RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_0_CHx_SFR5_C_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFR5_CRC (RW) */
#define RBA_REG_PSI5_0_CHx_SFR5_CRC_POS                                    RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_0_CHx_SFR5_CRC_LEN                                    RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_0_CHx_SFR5_OW (RO) */
#define RBA_REG_PSI5_0_CHx_SFR5_OW_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_0_CHx_SFR5_OW_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFR5_CER (RO) */
#define RBA_REG_PSI5_0_CHx_SFR5_CER_POS                                    RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_0_CHx_SFR5_CER_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFR5_SLOT_NO (RO) */
#define RBA_REG_PSI5_0_CHx_SFR5_SLOT_NO_POS                                RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_0_CHx_SFR5_SLOT_NO_LEN                                RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_0_CHx_SFR6_DATA (RO) */
#define RBA_REG_PSI5_0_CHx_SFR6_DATA_POS                                   RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_SFR6_DATA_LEN                                   RBA_REG_PSI5_UL(12)

/* RBA_REG_PSI5_0_CHx_SFR6_IDDATA (RO) */
#define RBA_REG_PSI5_0_CHx_SFR6_IDDATA_POS                                 RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_0_CHx_SFR6_IDDATA_LEN                                 RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_0_CHx_SFR6_ID (RW) */
#define RBA_REG_PSI5_0_CHx_SFR6_ID_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_0_CHx_SFR6_ID_LEN                                     RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_0_CHx_SFR6_C (RO) */
#define RBA_REG_PSI5_0_CHx_SFR6_C_POS                                      RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_0_CHx_SFR6_C_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFR6_CRC (RW) */
#define RBA_REG_PSI5_0_CHx_SFR6_CRC_POS                                    RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_0_CHx_SFR6_CRC_LEN                                    RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_0_CHx_SFR6_OW (RO) */
#define RBA_REG_PSI5_0_CHx_SFR6_OW_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_0_CHx_SFR6_OW_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFR6_CER (RO) */
#define RBA_REG_PSI5_0_CHx_SFR6_CER_POS                                    RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_0_CHx_SFR6_CER_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFR6_SLOT_NO (RO) */
#define RBA_REG_PSI5_0_CHx_SFR6_SLOT_NO_POS                                RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_0_CHx_SFR6_SLOT_NO_LEN                                RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_0_CHx_NDSR_NDS (RW) */
#define RBA_REG_PSI5_0_CHx_NDSR_NDS_POS                                    RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_NDSR_NDS_LEN                                    RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_0_CHx_OWSR_OWS (RW) */
#define RBA_REG_PSI5_0_CHx_OWSR_OWS_POS                                    RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_OWSR_OWS_LEN                                    RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_0_CHx_EISR_ERROR (RW) */
#define RBA_REG_PSI5_0_CHx_EISR_ERROR_POS                                  RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_EISR_ERROR_LEN                                  RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_0_CHx_SNDSR_SNDS (RW) */
#define RBA_REG_PSI5_0_CHx_SNDSR_SNDS_POS                                  RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_SNDSR_SNDS_LEN                                  RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_0_CHx_SOWSR_SOWS (RW) */
#define RBA_REG_PSI5_0_CHx_SOWSR_SOWS_POS                                  RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_SOWSR_SOWS_LEN                                  RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_0_CHx_SEISR_SERROR (RW) */
#define RBA_REG_PSI5_0_CHx_SEISR_SERROR_POS                                RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_SEISR_SERROR_LEN                                RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_0_CHx_SSESR_SNVSM (RW) */
#define RBA_REG_PSI5_0_CHx_SSESR_SNVSM_POS                                 RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_SSESR_SNVSM_LEN                                 RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_0_CHx_SSESR_SOWSM (RW) */
#define RBA_REG_PSI5_0_CHx_SSESR_SOWSM_POS                                 RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_0_CHx_SSESR_SOWSM_LEN                                 RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_0_CHx_SSESR_SCESM (RW) */
#define RBA_REG_PSI5_0_CHx_SSESR_SCESM_POS                                 RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_0_CHx_SSESR_SCESM_LEN                                 RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_0_CHx_STSRR_STSV (RO) */
#define RBA_REG_PSI5_0_CHx_STSRR_STSV_POS                                  RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_STSRR_STSV_LEN                                  RBA_REG_PSI5_UL(24)

/* RBA_REG_PSI5_0_CHx_DTSRR_DTSV (RO) */
#define RBA_REG_PSI5_0_CHx_DTSRR_DTSV_POS                                  RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_DTSRR_DTSV_LEN                                  RBA_REG_PSI5_UL(24)

/* RBA_REG_PSI5_0_CHx_DTSRR_SLOT_COUNTER (RO) */
#define RBA_REG_PSI5_0_CHx_DTSRR_SLOT_COUNTER_POS                          RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_0_CHx_DTSRR_SLOT_COUNTER_LEN                          RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_0_CHx_SFCR1_CRCP (RO) */
#define RBA_REG_PSI5_0_CHx_SFCR1_CRCP_POS                                  RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_SFCR1_CRCP_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFCR1_DRL (RO) */
#define RBA_REG_PSI5_0_CHx_SFCR1_DRL_POS                                   RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_0_CHx_SFCR1_DRL_LEN                                   RBA_REG_PSI5_UL(5)

/* RBA_REG_PSI5_0_CHx_SFCR1_SMCL (RO) */
#define RBA_REG_PSI5_0_CHx_SFCR1_SMCL_POS                                  RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_0_CHx_SFCR1_SMCL_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFCR1_TS_CAPT (RO) */
#define RBA_REG_PSI5_0_CHx_SFCR1_TS_CAPT_POS                               RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_0_CHx_SFCR1_TS_CAPT_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFCR1_SLOT_EN (RO) */
#define RBA_REG_PSI5_0_CHx_SFCR1_SLOT_EN_POS                               RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_0_CHx_SFCR1_SLOT_EN_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFCR2_CRCP (RO) */
#define RBA_REG_PSI5_0_CHx_SFCR2_CRCP_POS                                  RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_SFCR2_CRCP_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFCR2_DRL (RO) */
#define RBA_REG_PSI5_0_CHx_SFCR2_DRL_POS                                   RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_0_CHx_SFCR2_DRL_LEN                                   RBA_REG_PSI5_UL(5)

/* RBA_REG_PSI5_0_CHx_SFCR2_SMCL (RO) */
#define RBA_REG_PSI5_0_CHx_SFCR2_SMCL_POS                                  RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_0_CHx_SFCR2_SMCL_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFCR2_TS_CAPT (RO) */
#define RBA_REG_PSI5_0_CHx_SFCR2_TS_CAPT_POS                               RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_0_CHx_SFCR2_TS_CAPT_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFCR2_SLOT_EN (RO) */
#define RBA_REG_PSI5_0_CHx_SFCR2_SLOT_EN_POS                               RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_0_CHx_SFCR2_SLOT_EN_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFCR3_CRCP (RO) */
#define RBA_REG_PSI5_0_CHx_SFCR3_CRCP_POS                                  RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_SFCR3_CRCP_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFCR3_DRL (RO) */
#define RBA_REG_PSI5_0_CHx_SFCR3_DRL_POS                                   RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_0_CHx_SFCR3_DRL_LEN                                   RBA_REG_PSI5_UL(5)

/* RBA_REG_PSI5_0_CHx_SFCR3_SMCL (RO) */
#define RBA_REG_PSI5_0_CHx_SFCR3_SMCL_POS                                  RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_0_CHx_SFCR3_SMCL_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFCR3_TS_CAPT (RO) */
#define RBA_REG_PSI5_0_CHx_SFCR3_TS_CAPT_POS                               RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_0_CHx_SFCR3_TS_CAPT_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFCR3_SLOT_EN (RO) */
#define RBA_REG_PSI5_0_CHx_SFCR3_SLOT_EN_POS                               RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_0_CHx_SFCR3_SLOT_EN_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFCR4_CRCP (RO) */
#define RBA_REG_PSI5_0_CHx_SFCR4_CRCP_POS                                  RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_SFCR4_CRCP_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFCR4_DRL (RO) */
#define RBA_REG_PSI5_0_CHx_SFCR4_DRL_POS                                   RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_0_CHx_SFCR4_DRL_LEN                                   RBA_REG_PSI5_UL(5)

/* RBA_REG_PSI5_0_CHx_SFCR4_SMCL (RO) */
#define RBA_REG_PSI5_0_CHx_SFCR4_SMCL_POS                                  RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_0_CHx_SFCR4_SMCL_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFCR4_TS_CAPT (RO) */
#define RBA_REG_PSI5_0_CHx_SFCR4_TS_CAPT_POS                               RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_0_CHx_SFCR4_TS_CAPT_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFCR4_SLOT_EN (RO) */
#define RBA_REG_PSI5_0_CHx_SFCR4_SLOT_EN_POS                               RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_0_CHx_SFCR4_SLOT_EN_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFCR5_CRCP (RO) */
#define RBA_REG_PSI5_0_CHx_SFCR5_CRCP_POS                                  RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_SFCR5_CRCP_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFCR5_DRL (RO) */
#define RBA_REG_PSI5_0_CHx_SFCR5_DRL_POS                                   RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_0_CHx_SFCR5_DRL_LEN                                   RBA_REG_PSI5_UL(5)

/* RBA_REG_PSI5_0_CHx_SFCR5_SMCL (RO) */
#define RBA_REG_PSI5_0_CHx_SFCR5_SMCL_POS                                  RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_0_CHx_SFCR5_SMCL_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFCR5_TS_CAPT (RO) */
#define RBA_REG_PSI5_0_CHx_SFCR5_TS_CAPT_POS                               RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_0_CHx_SFCR5_TS_CAPT_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFCR5_SLOT_EN (RO) */
#define RBA_REG_PSI5_0_CHx_SFCR5_SLOT_EN_POS                               RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_0_CHx_SFCR5_SLOT_EN_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFCR6_CRCP (RO) */
#define RBA_REG_PSI5_0_CHx_SFCR6_CRCP_POS                                  RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_SFCR6_CRCP_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFCR6_DRL (RO) */
#define RBA_REG_PSI5_0_CHx_SFCR6_DRL_POS                                   RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_0_CHx_SFCR6_DRL_LEN                                   RBA_REG_PSI5_UL(5)

/* RBA_REG_PSI5_0_CHx_SFCR6_SMCL (RO) */
#define RBA_REG_PSI5_0_CHx_SFCR6_SMCL_POS                                  RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_0_CHx_SFCR6_SMCL_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFCR6_TS_CAPT (RO) */
#define RBA_REG_PSI5_0_CHx_SFCR6_TS_CAPT_POS                               RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_0_CHx_SFCR6_TS_CAPT_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFCR6_SLOT_EN (RO) */
#define RBA_REG_PSI5_0_CHx_SFCR6_SLOT_EN_POS                               RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_0_CHx_SFCR6_SLOT_EN_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_S1SBR_S1SBT (RO) */
#define RBA_REG_PSI5_0_CHx_S1SBR_S1SBT_POS                                 RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_S1SBR_S1SBT_LEN                                 RBA_REG_PSI5_UL(15)

/* RBA_REG_PSI5_0_CHx_S2SBR_S2SBT (RO) */
#define RBA_REG_PSI5_0_CHx_S2SBR_S2SBT_POS                                 RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_S2SBR_S2SBT_LEN                                 RBA_REG_PSI5_UL(15)

/* RBA_REG_PSI5_0_CHx_S3SBR_S3SBT (RO) */
#define RBA_REG_PSI5_0_CHx_S3SBR_S3SBT_POS                                 RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_S3SBR_S3SBT_LEN                                 RBA_REG_PSI5_UL(15)

/* RBA_REG_PSI5_0_CHx_S4SBR_S4SBT (RO) */
#define RBA_REG_PSI5_0_CHx_S4SBR_S4SBT_POS                                 RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_S4SBR_S4SBT_LEN                                 RBA_REG_PSI5_UL(15)

/* RBA_REG_PSI5_0_CHx_S5SBR_S5SBT (RO) */
#define RBA_REG_PSI5_0_CHx_S5SBR_S5SBT_POS                                 RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_S5SBR_S5SBT_LEN                                 RBA_REG_PSI5_UL(15)

/* RBA_REG_PSI5_0_CHx_S6SBR_S6SBT (RO) */
#define RBA_REG_PSI5_0_CHx_S6SBR_S6SBT_POS                                 RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_S6SBR_S6SBT_LEN                                 RBA_REG_PSI5_UL(15)

/* RBA_REG_PSI5_0_CHx_SNEBR_SNEBT (RW) */
#define RBA_REG_PSI5_0_CHx_SNEBR_SNEBT_POS                                 RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_SNEBR_SNEBT_LEN                                 RBA_REG_PSI5_UL(15)

/* RBA_REG_PSI5_0_CHx_SNEBR_SLOT_NO (RO) */
#define RBA_REG_PSI5_0_CHx_SNEBR_SLOT_NO_POS                               RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_0_CHx_SNEBR_SLOT_NO_LEN                               RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_0_CHx_DOBCR_OP_SEL (RW) */
#define RBA_REG_PSI5_0_CHx_DOBCR_OP_SEL_POS                                RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_0_CHx_DOBCR_OP_SEL_LEN                                RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_DOBCR_SP_PULSE_SEL (RW) */
#define RBA_REG_PSI5_0_CHx_DOBCR_SP_PULSE_SEL_POS                          RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_0_CHx_DOBCR_SP_PULSE_SEL_LEN                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_DOBCR_GTM_TRIG_SEL (RW) */
#define RBA_REG_PSI5_0_CHx_DOBCR_GTM_TRIG_SEL_POS                          RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_0_CHx_DOBCR_GTM_TRIG_SEL_LEN                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_DOBCR_V13_EN (RW) */
#define RBA_REG_PSI5_0_CHx_DOBCR_V13_EN_POS                                RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_0_CHx_DOBCR_V13_EN_LEN                                RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_DOBCR_DSR_RST (RW) */
#define RBA_REG_PSI5_0_CHx_DOBCR_DSR_RST_POS                               RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_0_CHx_DOBCR_DSR_RST_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_DOBCR_DBR_RST (RW) */
#define RBA_REG_PSI5_0_CHx_DOBCR_DBR_RST_POS                               RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_0_CHx_DOBCR_DBR_RST_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_MDDIS_OFF_MDDIS_OFF (RO) */
#define RBA_REG_PSI5_0_CHx_MDDIS_OFF_MDDIS_OFF_POS                         RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_MDDIS_OFF_MDDIS_OFF_LEN                         RBA_REG_PSI5_UL(7)

/* RBA_REG_PSI5_0_CHx_PW0D_PULSE_WIDTH0 (RO) */
#define RBA_REG_PSI5_0_CHx_PW0D_PULSE_WIDTH0_POS                           RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_PW0D_PULSE_WIDTH0_LEN                           RBA_REG_PSI5_UL(7)

/* RBA_REG_PSI5_0_CHx_PW1D_PULSE_WIDTH1 (RO) */
#define RBA_REG_PSI5_0_CHx_PW1D_PULSE_WIDTH1_POS                           RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_PW1D_PULSE_WIDTH1_LEN                           RBA_REG_PSI5_UL(7)

/* RBA_REG_PSI5_0_CHx_CTPR_CTPR (RO) */
#define RBA_REG_PSI5_0_CHx_CTPR_CTPR_POS                                   RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_CTPR_CTPR_LEN                                   RBA_REG_PSI5_UL(16)

/* RBA_REG_PSI5_0_CHx_CIPR_CIPR (RO) */
#define RBA_REG_PSI5_0_CHx_CIPR_CIPR_POS                                   RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_CIPR_CIPR_LEN                                   RBA_REG_PSI5_UL(16)

/* RBA_REG_PSI5_0_CHx_DPRL_A (RW) */
#define RBA_REG_PSI5_0_CHx_DPRL_A_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_DPRL_A_LEN                                      RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_0_CHx_DPRL_D (RW) */
#define RBA_REG_PSI5_0_CHx_DPRL_D_POS                                      RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_0_CHx_DPRL_D_LEN                                      RBA_REG_PSI5_UL(20)

/* RBA_REG_PSI5_0_CHx_DPRH_DPRH (RO) */
#define RBA_REG_PSI5_0_CHx_DPRH_DPRH_POS                                   RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_DPRH_DPRH_LEN                                   RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_0_CHx_DBRL_STARTSEQ (RW) */
#define RBA_REG_PSI5_0_CHx_DBRL_STARTSEQ_POS                               RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_DBRL_STARTSEQ_LEN                               RBA_REG_PSI5_UL(9)

/* RBA_REG_PSI5_0_CHx_DBRL_SNRADRCTL (RW) */
#define RBA_REG_PSI5_0_CHx_DBRL_SNRADRCTL_POS                              RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_0_CHx_DBRL_SNRADRCTL_LEN                              RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_0_CHx_DBRL_CMDPAYLD3 (RW) */
#define RBA_REG_PSI5_0_CHx_DBRL_CMDPAYLD3_POS                              RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_0_CHx_DBRL_CMDPAYLD3_LEN                              RBA_REG_PSI5_UL(2)

/* RBA_REG_PSI5_0_CHx_DBRL_STUFF2 (RW) */
#define RBA_REG_PSI5_0_CHx_DBRL_STUFF2_POS                                 RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_0_CHx_DBRL_STUFF2_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_DBRL_CMDPAYLD2 (RW) */
#define RBA_REG_PSI5_0_CHx_DBRL_CMDPAYLD2_POS                              RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_0_CHx_DBRL_CMDPAYLD2_LEN                              RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_0_CHx_DBRL_STUFF1 (RW) */
#define RBA_REG_PSI5_0_CHx_DBRL_STUFF1_POS                                 RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_0_CHx_DBRL_STUFF1_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_DBRL_CMDPAYLD1 (RW) */
#define RBA_REG_PSI5_0_CHx_DBRL_CMDPAYLD1_POS                              RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_0_CHx_DBRL_CMDPAYLD1_LEN                              RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_0_CHx_DBRL_STUFF0 (RW) */
#define RBA_REG_PSI5_0_CHx_DBRL_STUFF0_POS                                 RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_0_CHx_DBRL_STUFF0_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_DBRL_CMDPAYLD0 (RW) */
#define RBA_REG_PSI5_0_CHx_DBRL_CMDPAYLD0_POS                              RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_0_CHx_DBRL_CMDPAYLD0_LEN                              RBA_REG_PSI5_UL(2)

/* RBA_REG_PSI5_0_CHx_DBRH_CMDPAYLD0 (RW) */
#define RBA_REG_PSI5_0_CHx_DBRH_CMDPAYLD0_POS                              RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_DBRH_CMDPAYLD0_LEN                              RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_0_CHx_DBRH_STUFF (RW) */
#define RBA_REG_PSI5_0_CHx_DBRH_STUFF_POS                                  RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_0_CHx_DBRH_STUFF_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_DBRH_CRC (RW) */
#define RBA_REG_PSI5_0_CHx_DBRH_CRC_POS                                    RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_0_CHx_DBRH_CRC_LEN                                    RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_0_CHx_DSRL_STARTSEQ (RW) */
#define RBA_REG_PSI5_0_CHx_DSRL_STARTSEQ_POS                               RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_DSRL_STARTSEQ_LEN                               RBA_REG_PSI5_UL(9)

/* RBA_REG_PSI5_0_CHx_DSRL_SNRADRCTL (RW) */
#define RBA_REG_PSI5_0_CHx_DSRL_SNRADRCTL_POS                              RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_0_CHx_DSRL_SNRADRCTL_LEN                              RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_0_CHx_DSRL_CMDPAYLD3 (RW) */
#define RBA_REG_PSI5_0_CHx_DSRL_CMDPAYLD3_POS                              RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_0_CHx_DSRL_CMDPAYLD3_LEN                              RBA_REG_PSI5_UL(2)

/* RBA_REG_PSI5_0_CHx_DSRL_STUFF2 (RW) */
#define RBA_REG_PSI5_0_CHx_DSRL_STUFF2_POS                                 RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_0_CHx_DSRL_STUFF2_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_DSRL_CMDPAYLD2 (RW) */
#define RBA_REG_PSI5_0_CHx_DSRL_CMDPAYLD2_POS                              RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_0_CHx_DSRL_CMDPAYLD2_LEN                              RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_0_CHx_DSRL_STUFF1 (RW) */
#define RBA_REG_PSI5_0_CHx_DSRL_STUFF1_POS                                 RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_0_CHx_DSRL_STUFF1_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_DSRL_CMDPAYLD1 (RW) */
#define RBA_REG_PSI5_0_CHx_DSRL_CMDPAYLD1_POS                              RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_0_CHx_DSRL_CMDPAYLD1_LEN                              RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_0_CHx_DSRL_STUFF0 (RW) */
#define RBA_REG_PSI5_0_CHx_DSRL_STUFF0_POS                                 RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_0_CHx_DSRL_STUFF0_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_DSRL_CMDPAYLD0 (RW) */
#define RBA_REG_PSI5_0_CHx_DSRL_CMDPAYLD0_POS                              RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_0_CHx_DSRL_CMDPAYLD0_LEN                              RBA_REG_PSI5_UL(2)

/* RBA_REG_PSI5_0_CHx_DSRH_D (RW) */
#define RBA_REG_PSI5_0_CHx_DSRH_D_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_DSRH_D_LEN                                      RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_0_CHx_DSRH_STUFF (RW) */
#define RBA_REG_PSI5_0_CHx_DSRH_STUFF_POS                                  RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_0_CHx_DSRH_STUFF_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_DSRH_CRC (RW) */
#define RBA_REG_PSI5_0_CHx_DSRH_CRC_POS                                    RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_0_CHx_DSRH_CRC_LEN                                    RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_1_GCR_GLOBAL_DISABLE_REQ (RW) */
#define RBA_REG_PSI5_1_GCR_GLOBAL_DISABLE_REQ_POS                          RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_GCR_GLOBAL_DISABLE_REQ_LEN                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_GCR_CTC_GED (RW) */
#define RBA_REG_PSI5_1_GCR_CTC_GED_POS                                     RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_1_GCR_CTC_GED_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_PCCR_PSI5_CH_EN (RW) */
#define RBA_REG_PSI5_1_CHx_PCCR_PSI5_CH_EN_POS                             RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_PCCR_PSI5_CH_EN_LEN                             RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_PCCR_PSI5_CH_CONFIG (RW) */
#define RBA_REG_PSI5_1_CHx_PCCR_PSI5_CH_CONFIG_POS                         RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_1_CHx_PCCR_PSI5_CH_CONFIG_LEN                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_PCCR_MODE (RW) */
#define RBA_REG_PSI5_1_CHx_PCCR_MODE_POS                                   RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_1_CHx_PCCR_MODE_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_PCCR_BIT_RATE (RW) */
#define RBA_REG_PSI5_1_CHx_PCCR_BIT_RATE_POS                               RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_1_CHx_PCCR_BIT_RATE_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_PCCR_FAST_CLR_PSI5 (RW) */
#define RBA_REG_PSI5_1_CHx_PCCR_FAST_CLR_PSI5_POS                          RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_1_CHx_PCCR_FAST_CLR_PSI5_LEN                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_PCCR_FAST_CLR_SENT (RW) */
#define RBA_REG_PSI5_1_CHx_PCCR_FAST_CLR_SENT_POS                          RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_1_CHx_PCCR_FAST_CLR_SENT_LEN                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_PCCR_SP_TS_CLK_SEL (RW) */
#define RBA_REG_PSI5_1_CHx_PCCR_SP_TS_CLK_SEL_POS                          RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_1_CHx_PCCR_SP_TS_CLK_SEL_LEN                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_PCCR_DEBUG_FREE_E_CTRL (RW) */
#define RBA_REG_PSI5_1_CHx_PCCR_DEBUG_FREE_E_CTRL_POS                      RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_1_CHx_PCCR_DEBUG_FREE_E_CTRL_LEN                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_PCCR_DEBUG_EN (RW) */
#define RBA_REG_PSI5_1_CHx_PCCR_DEBUG_EN_POS                               RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_1_CHx_PCCR_DEBUG_EN_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_PCCR_ERROR_SELECT (RW) */
#define RBA_REG_PSI5_1_CHx_PCCR_ERROR_SELECT_POS                           RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_1_CHx_PCCR_ERROR_SELECT_LEN                           RBA_REG_PSI5_UL(5)

/* RBA_REG_PSI5_1_CHx_PCCR_MEM_DEPTH (RW) */
#define RBA_REG_PSI5_1_CHx_PCCR_MEM_DEPTH_POS                              RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_1_CHx_PCCR_MEM_DEPTH_LEN                              RBA_REG_PSI5_UL(5)

/* RBA_REG_PSI5_1_CHx_PCCR_CTC_ED (RW) */
#define RBA_REG_PSI5_1_CHx_PCCR_CTC_ED_POS                                 RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_1_CHx_PCCR_CTC_ED_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_PCCR_CTC_GED_SEL (RW) */
#define RBA_REG_PSI5_1_CHx_PCCR_CTC_GED_SEL_POS                            RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_1_CHx_PCCR_CTC_GED_SEL_LEN                            RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_DCR_DMA_PM_DS_CONFIG (RW) */
#define RBA_REG_PSI5_1_CHx_DCR_DMA_PM_DS_CONFIG_POS                        RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_DCR_DMA_PM_DS_CONFIG_LEN                        RBA_REG_PSI5_UL(2)

/* RBA_REG_PSI5_1_CHx_DCR_DMA_EN_SF (RW) */
#define RBA_REG_PSI5_1_CHx_DCR_DMA_EN_SF_POS                               RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_1_CHx_DCR_DMA_EN_SF_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_DCR_IE_DMA_PM_DS_UF (RW) */
#define RBA_REG_PSI5_1_CHx_DCR_IE_DMA_PM_DS_UF_POS                         RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_1_CHx_DCR_IE_DMA_PM_DS_UF_LEN                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_DCR_IE_DMA_SFUF (RW) */
#define RBA_REG_PSI5_1_CHx_DCR_IE_DMA_SFUF_POS                             RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_1_CHx_DCR_IE_DMA_SFUF_LEN                             RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_DCR_IE_DMA_PM_DS_FIFO_FULL (RW) */
#define RBA_REG_PSI5_1_CHx_DCR_IE_DMA_PM_DS_FIFO_FULL_POS                  RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_1_CHx_DCR_IE_DMA_PM_DS_FIFO_FULL_LEN                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_DCR_IE_DMA_TF_PM_DS (RW) */
#define RBA_REG_PSI5_1_CHx_DCR_IE_DMA_TF_PM_DS_POS                         RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_1_CHx_DCR_IE_DMA_TF_PM_DS_LEN                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_DCR_IE_DMA_TF_SF (RW) */
#define RBA_REG_PSI5_1_CHx_DCR_IE_DMA_TF_SF_POS                            RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_1_CHx_DCR_IE_DMA_TF_SF_LEN                            RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_DCR_DMA_PM_DS_WM (RW) */
#define RBA_REG_PSI5_1_CHx_DCR_DMA_PM_DS_WM_POS                            RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_1_CHx_DCR_DMA_PM_DS_WM_LEN                            RBA_REG_PSI5_UL(5)

/* RBA_REG_PSI5_1_CHx_DSR_IS_DMA_PM_DS_UF (RW) */
#define RBA_REG_PSI5_1_CHx_DSR_IS_DMA_PM_DS_UF_POS                         RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_1_CHx_DSR_IS_DMA_PM_DS_UF_LEN                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_DSR_IS_DMA_SFUF (RW) */
#define RBA_REG_PSI5_1_CHx_DSR_IS_DMA_SFUF_POS                             RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_1_CHx_DSR_IS_DMA_SFUF_LEN                             RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_DSR_IS_DMA_PM_DS_FIFO_FULL (RW) */
#define RBA_REG_PSI5_1_CHx_DSR_IS_DMA_PM_DS_FIFO_FULL_POS                  RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_1_CHx_DSR_IS_DMA_PM_DS_FIFO_FULL_LEN                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_DSR_IS_DMA_TF_PM_DS (W1C) */
#define RBA_REG_PSI5_1_CHx_DSR_IS_DMA_TF_PM_DS_POS                         RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_1_CHx_DSR_IS_DMA_TF_PM_DS_LEN                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_DSR_IS_DMA_TF_SF (RW) */
#define RBA_REG_PSI5_1_CHx_DSR_IS_DMA_TF_SF_POS                            RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_1_CHx_DSR_IS_DMA_TF_SF_LEN                            RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_GICR_IE_NVSM (RW) */
#define RBA_REG_PSI5_1_CHx_GICR_IE_NVSM_POS                                RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_GICR_IE_NVSM_LEN                                RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_1_CHx_GICR_IE_OWSM (RW) */
#define RBA_REG_PSI5_1_CHx_GICR_IE_OWSM_POS                                RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_1_CHx_GICR_IE_OWSM_LEN                                RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_1_CHx_GICR_IE_PRR (RW) */
#define RBA_REG_PSI5_1_CHx_GICR_IE_PRR_POS                                 RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_1_CHx_GICR_IE_PRR_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_GICR_IE_BRR (RW) */
#define RBA_REG_PSI5_1_CHx_GICR_IE_BRR_POS                                 RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_1_CHx_GICR_IE_BRR_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_GICR_IE_DSRR (RW) */
#define RBA_REG_PSI5_1_CHx_GICR_IE_DSRR_POS                                RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_1_CHx_GICR_IE_DSRR_LEN                                RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_GICR_IE_PROW (RW) */
#define RBA_REG_PSI5_1_CHx_GICR_IE_PROW_POS                                RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_1_CHx_GICR_IE_PROW_LEN                                RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_GICR_IE_BROW (RW) */
#define RBA_REG_PSI5_1_CHx_GICR_IE_BROW_POS                                RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_1_CHx_GICR_IE_BROW_LEN                                RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_GICR_IE_DSROW (RW) */
#define RBA_REG_PSI5_1_CHx_GICR_IE_DSROW_POS                               RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_1_CHx_GICR_IE_DSROW_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_GICR_IE_DTS (RW) */
#define RBA_REG_PSI5_1_CHx_GICR_IE_DTS_POS                                 RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_1_CHx_GICR_IE_DTS_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_GICR_IE_STS (RW) */
#define RBA_REG_PSI5_1_CHx_GICR_IE_STS_POS                                 RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_1_CHx_GICR_IE_STS_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_GICR_IE_CESM (RW) */
#define RBA_REG_PSI5_1_CHx_GICR_IE_CESM_POS                                RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_1_CHx_GICR_IE_CESM_LEN                                RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_1_CHx_NDICR_IE_ND (RW) */
#define RBA_REG_PSI5_1_CHx_NDICR_IE_ND_POS                                 RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_NDICR_IE_ND_LEN                                 RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_1_CHx_OWICR_IE_OW (RW) */
#define RBA_REG_PSI5_1_CHx_OWICR_IE_OW_POS                                 RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_OWICR_IE_OW_LEN                                 RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_1_CHx_EICR_IE_ERROR (RW) */
#define RBA_REG_PSI5_1_CHx_EICR_IE_ERROR_POS                               RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_EICR_IE_ERROR_LEN                               RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_1_CHx_GISR_IS_NVSM (RW) */
#define RBA_REG_PSI5_1_CHx_GISR_IS_NVSM_POS                                RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_GISR_IS_NVSM_LEN                                RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_1_CHx_GISR_IS_OWSM (RW) */
#define RBA_REG_PSI5_1_CHx_GISR_IS_OWSM_POS                                RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_1_CHx_GISR_IS_OWSM_LEN                                RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_1_CHx_GISR_DPR_RDY (RW) */
#define RBA_REG_PSI5_1_CHx_GISR_DPR_RDY_POS                                RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_1_CHx_GISR_DPR_RDY_LEN                                RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_GISR_DBR_RDY (RW) */
#define RBA_REG_PSI5_1_CHx_GISR_DBR_RDY_POS                                RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_1_CHx_GISR_DBR_RDY_LEN                                RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_GISR_DSR_RDY (RW) */
#define RBA_REG_PSI5_1_CHx_GISR_DSR_RDY_POS                                RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_1_CHx_GISR_DSR_RDY_LEN                                RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_GISR_IS_PROW (RW) */
#define RBA_REG_PSI5_1_CHx_GISR_IS_PROW_POS                                RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_1_CHx_GISR_IS_PROW_LEN                                RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_GISR_IS_BROW (RW) */
#define RBA_REG_PSI5_1_CHx_GISR_IS_BROW_POS                                RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_1_CHx_GISR_IS_BROW_LEN                                RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_GISR_IS_DSROW (RW) */
#define RBA_REG_PSI5_1_CHx_GISR_IS_DSROW_POS                               RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_1_CHx_GISR_IS_DSROW_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_GISR_IS_DTS (RW) */
#define RBA_REG_PSI5_1_CHx_GISR_IS_DTS_POS                                 RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_1_CHx_GISR_IS_DTS_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_GISR_IS_STS (RW) */
#define RBA_REG_PSI5_1_CHx_GISR_IS_STS_POS                                 RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_1_CHx_GISR_IS_STS_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_GISR_IS_CESM (RW) */
#define RBA_REG_PSI5_1_CHx_GISR_IS_CESM_POS                                RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_1_CHx_GISR_IS_CESM_LEN                                RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_1_CHx_DPMR_PSI5_RXDATA (RO) */
#define RBA_REG_PSI5_1_CHx_DPMR_PSI5_RXDATA_POS                            RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_DPMR_PSI5_RXDATA_LEN                            RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_1_CHx_DSFR_SENT_RXDAT (RO) */
#define RBA_REG_PSI5_1_CHx_DSFR_SENT_RXDAT_POS                             RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_DSFR_SENT_RXDAT_LEN                             RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_1_CHx_DDSR_DDS (RO) */
#define RBA_REG_PSI5_1_CHx_DDSR_DDS_POS                                    RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_DDSR_DDS_LEN                                    RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_1_CHx_PMRRL_C (RO) */
#define RBA_REG_PSI5_1_CHx_PMRRL_C_POS                                     RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_PMRRL_C_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_PMRRL_CRC (RO) */
#define RBA_REG_PSI5_1_CHx_PMRRL_CRC_POS                                   RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_1_CHx_PMRRL_CRC_LEN                                   RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_1_CHx_PMRRL_DATA_REGION (RO) */
#define RBA_REG_PSI5_1_CHx_PMRRL_DATA_REGION_POS                           RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_1_CHx_PMRRL_DATA_REGION_LEN                           RBA_REG_PSI5_UL(28)

/* RBA_REG_PSI5_1_CHx_PMRRH_TIMESTAMPVALUE (RO) */
#define RBA_REG_PSI5_1_CHx_PMRRH_TIMESTAMPVALUE_POS                        RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_PMRRH_TIMESTAMPVALUE_LEN                        RBA_REG_PSI5_UL(24)

/* RBA_REG_PSI5_1_CHx_PMRRH_SLOTCOUNTER (RO) */
#define RBA_REG_PSI5_1_CHx_PMRRH_SLOTCOUNTER_POS                           RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_1_CHx_PMRRH_SLOTCOUNTER_LEN                           RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_1_CHx_PMRRH_T (RO) */
#define RBA_REG_PSI5_1_CHx_PMRRH_T_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_1_CHx_PMRRH_T_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_PMRRH_E (RO) */
#define RBA_REG_PSI5_1_CHx_PMRRH_E_POS                                     RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_1_CHx_PMRRH_E_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_PMRRH_EM (RO) */
#define RBA_REG_PSI5_1_CHx_PMRRH_EM_POS                                    RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_1_CHx_PMRRH_EM_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_PMRRH_F (RO) */
#define RBA_REG_PSI5_1_CHx_PMRRH_F_POS                                     RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_1_CHx_PMRRH_F_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_PMRLy_C (RO) */
#define RBA_REG_PSI5_1_CHx_PMRLy_C_POS                                     RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_PMRLy_C_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_PMRLy_CRCP (RO) */
#define RBA_REG_PSI5_1_CHx_PMRLy_CRCP_POS                                  RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_1_CHx_PMRLy_CRCP_LEN                                  RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_1_CHx_PMRLy_DATA_REGION (RO) */
#define RBA_REG_PSI5_1_CHx_PMRLy_DATA_REGION_POS                           RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_1_CHx_PMRLy_DATA_REGION_LEN                           RBA_REG_PSI5_UL(28)

/* RBA_REG_PSI5_1_CHx_PMRHy_TIMESTAMPVALUE (RO) */
#define RBA_REG_PSI5_1_CHx_PMRHy_TIMESTAMPVALUE_POS                        RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_PMRHy_TIMESTAMPVALUE_LEN                        RBA_REG_PSI5_UL(24)

/* RBA_REG_PSI5_1_CHx_PMRHy_SLOT_COUNTER (RO) */
#define RBA_REG_PSI5_1_CHx_PMRHy_SLOT_COUNTER_POS                          RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_1_CHx_PMRHy_SLOT_COUNTER_LEN                          RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_1_CHx_PMRHy_T (RO) */
#define RBA_REG_PSI5_1_CHx_PMRHy_T_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_1_CHx_PMRHy_T_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_PMRHy_E (RO) */
#define RBA_REG_PSI5_1_CHx_PMRHy_E_POS                                     RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_1_CHx_PMRHy_E_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_PMRHy_EM (RO) */
#define RBA_REG_PSI5_1_CHx_PMRHy_EM_POS                                    RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_1_CHx_PMRHy_EM_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_PMRHy_F (RO) */
#define RBA_REG_PSI5_1_CHx_PMRHy_F_POS                                     RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_1_CHx_PMRHy_F_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_PMRHy_O (RO) */
#define RBA_REG_PSI5_1_CHx_PMRHy_O_POS                                     RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_1_CHx_PMRHy_O_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFR1_DATA (RO) */
#define RBA_REG_PSI5_1_CHx_SFR1_DATA_POS                                   RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_SFR1_DATA_LEN                                   RBA_REG_PSI5_UL(12)

/* RBA_REG_PSI5_1_CHx_SFR1_IDDATA (RO) */
#define RBA_REG_PSI5_1_CHx_SFR1_IDDATA_POS                                 RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_1_CHx_SFR1_IDDATA_LEN                                 RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_1_CHx_SFR1_ID (RO) */
#define RBA_REG_PSI5_1_CHx_SFR1_ID_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_1_CHx_SFR1_ID_LEN                                     RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_1_CHx_SFR1_C (RO) */
#define RBA_REG_PSI5_1_CHx_SFR1_C_POS                                      RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_1_CHx_SFR1_C_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFR1_CRC (RO) */
#define RBA_REG_PSI5_1_CHx_SFR1_CRC_POS                                    RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_1_CHx_SFR1_CRC_LEN                                    RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_1_CHx_SFR1_OW (RO) */
#define RBA_REG_PSI5_1_CHx_SFR1_OW_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_1_CHx_SFR1_OW_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFR1_CER (RO) */
#define RBA_REG_PSI5_1_CHx_SFR1_CER_POS                                    RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_1_CHx_SFR1_CER_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFR1_SLOT_NO (RO) */
#define RBA_REG_PSI5_1_CHx_SFR1_SLOT_NO_POS                                RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_1_CHx_SFR1_SLOT_NO_LEN                                RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_1_CHx_SFR2_DATA (RO) */
#define RBA_REG_PSI5_1_CHx_SFR2_DATA_POS                                   RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_SFR2_DATA_LEN                                   RBA_REG_PSI5_UL(12)

/* RBA_REG_PSI5_1_CHx_SFR2_IDDATA (RO) */
#define RBA_REG_PSI5_1_CHx_SFR2_IDDATA_POS                                 RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_1_CHx_SFR2_IDDATA_LEN                                 RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_1_CHx_SFR2_ID (RO) */
#define RBA_REG_PSI5_1_CHx_SFR2_ID_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_1_CHx_SFR2_ID_LEN                                     RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_1_CHx_SFR2_C (RO) */
#define RBA_REG_PSI5_1_CHx_SFR2_C_POS                                      RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_1_CHx_SFR2_C_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFR2_CRC (RO) */
#define RBA_REG_PSI5_1_CHx_SFR2_CRC_POS                                    RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_1_CHx_SFR2_CRC_LEN                                    RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_1_CHx_SFR2_OW (RO) */
#define RBA_REG_PSI5_1_CHx_SFR2_OW_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_1_CHx_SFR2_OW_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFR2_CER (RO) */
#define RBA_REG_PSI5_1_CHx_SFR2_CER_POS                                    RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_1_CHx_SFR2_CER_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFR2_SLOT_NO (RO) */
#define RBA_REG_PSI5_1_CHx_SFR2_SLOT_NO_POS                                RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_1_CHx_SFR2_SLOT_NO_LEN                                RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_1_CHx_SFR3_DATA (RO) */
#define RBA_REG_PSI5_1_CHx_SFR3_DATA_POS                                   RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_SFR3_DATA_LEN                                   RBA_REG_PSI5_UL(12)

/* RBA_REG_PSI5_1_CHx_SFR3_IDDATA (RO) */
#define RBA_REG_PSI5_1_CHx_SFR3_IDDATA_POS                                 RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_1_CHx_SFR3_IDDATA_LEN                                 RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_1_CHx_SFR3_ID (RO) */
#define RBA_REG_PSI5_1_CHx_SFR3_ID_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_1_CHx_SFR3_ID_LEN                                     RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_1_CHx_SFR3_C (RO) */
#define RBA_REG_PSI5_1_CHx_SFR3_C_POS                                      RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_1_CHx_SFR3_C_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFR3_CRC (RO) */
#define RBA_REG_PSI5_1_CHx_SFR3_CRC_POS                                    RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_1_CHx_SFR3_CRC_LEN                                    RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_1_CHx_SFR3_OW (RO) */
#define RBA_REG_PSI5_1_CHx_SFR3_OW_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_1_CHx_SFR3_OW_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFR3_CER (RO) */
#define RBA_REG_PSI5_1_CHx_SFR3_CER_POS                                    RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_1_CHx_SFR3_CER_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFR3_SLOT_NO (RO) */
#define RBA_REG_PSI5_1_CHx_SFR3_SLOT_NO_POS                                RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_1_CHx_SFR3_SLOT_NO_LEN                                RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_1_CHx_SFR4_DATA (RO) */
#define RBA_REG_PSI5_1_CHx_SFR4_DATA_POS                                   RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_SFR4_DATA_LEN                                   RBA_REG_PSI5_UL(12)

/* RBA_REG_PSI5_1_CHx_SFR4_IDDATA (RO) */
#define RBA_REG_PSI5_1_CHx_SFR4_IDDATA_POS                                 RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_1_CHx_SFR4_IDDATA_LEN                                 RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_1_CHx_SFR4_ID (RO) */
#define RBA_REG_PSI5_1_CHx_SFR4_ID_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_1_CHx_SFR4_ID_LEN                                     RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_1_CHx_SFR4_C (RO) */
#define RBA_REG_PSI5_1_CHx_SFR4_C_POS                                      RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_1_CHx_SFR4_C_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFR4_CRC (RO) */
#define RBA_REG_PSI5_1_CHx_SFR4_CRC_POS                                    RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_1_CHx_SFR4_CRC_LEN                                    RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_1_CHx_SFR4_OW (RO) */
#define RBA_REG_PSI5_1_CHx_SFR4_OW_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_1_CHx_SFR4_OW_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFR4_CER (RO) */
#define RBA_REG_PSI5_1_CHx_SFR4_CER_POS                                    RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_1_CHx_SFR4_CER_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFR4_SLOT_NO (RO) */
#define RBA_REG_PSI5_1_CHx_SFR4_SLOT_NO_POS                                RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_1_CHx_SFR4_SLOT_NO_LEN                                RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_1_CHx_SFR5_DATA (RO) */
#define RBA_REG_PSI5_1_CHx_SFR5_DATA_POS                                   RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_SFR5_DATA_LEN                                   RBA_REG_PSI5_UL(12)

/* RBA_REG_PSI5_1_CHx_SFR5_IDDATA (RO) */
#define RBA_REG_PSI5_1_CHx_SFR5_IDDATA_POS                                 RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_1_CHx_SFR5_IDDATA_LEN                                 RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_1_CHx_SFR5_ID (RO) */
#define RBA_REG_PSI5_1_CHx_SFR5_ID_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_1_CHx_SFR5_ID_LEN                                     RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_1_CHx_SFR5_C (RO) */
#define RBA_REG_PSI5_1_CHx_SFR5_C_POS                                      RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_1_CHx_SFR5_C_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFR5_CRC (RO) */
#define RBA_REG_PSI5_1_CHx_SFR5_CRC_POS                                    RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_1_CHx_SFR5_CRC_LEN                                    RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_1_CHx_SFR5_OW (RO) */
#define RBA_REG_PSI5_1_CHx_SFR5_OW_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_1_CHx_SFR5_OW_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFR5_CER (RO) */
#define RBA_REG_PSI5_1_CHx_SFR5_CER_POS                                    RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_1_CHx_SFR5_CER_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFR5_SLOT_NO (RO) */
#define RBA_REG_PSI5_1_CHx_SFR5_SLOT_NO_POS                                RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_1_CHx_SFR5_SLOT_NO_LEN                                RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_1_CHx_SFR6_DATA (RO) */
#define RBA_REG_PSI5_1_CHx_SFR6_DATA_POS                                   RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_SFR6_DATA_LEN                                   RBA_REG_PSI5_UL(12)

/* RBA_REG_PSI5_1_CHx_SFR6_IDDATA (RO) */
#define RBA_REG_PSI5_1_CHx_SFR6_IDDATA_POS                                 RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_1_CHx_SFR6_IDDATA_LEN                                 RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_1_CHx_SFR6_ID (RO) */
#define RBA_REG_PSI5_1_CHx_SFR6_ID_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_1_CHx_SFR6_ID_LEN                                     RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_1_CHx_SFR6_C (RO) */
#define RBA_REG_PSI5_1_CHx_SFR6_C_POS                                      RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_1_CHx_SFR6_C_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFR6_CRC (RO) */
#define RBA_REG_PSI5_1_CHx_SFR6_CRC_POS                                    RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_1_CHx_SFR6_CRC_LEN                                    RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_1_CHx_SFR6_OW (RO) */
#define RBA_REG_PSI5_1_CHx_SFR6_OW_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_1_CHx_SFR6_OW_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFR6_CER (RO) */
#define RBA_REG_PSI5_1_CHx_SFR6_CER_POS                                    RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_1_CHx_SFR6_CER_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFR6_SLOT_NO (RO) */
#define RBA_REG_PSI5_1_CHx_SFR6_SLOT_NO_POS                                RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_1_CHx_SFR6_SLOT_NO_LEN                                RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_1_CHx_NDSR_NDS (RW) */
#define RBA_REG_PSI5_1_CHx_NDSR_NDS_POS                                    RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_NDSR_NDS_LEN                                    RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_1_CHx_OWSR_OWS (RW) */
#define RBA_REG_PSI5_1_CHx_OWSR_OWS_POS                                    RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_OWSR_OWS_LEN                                    RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_1_CHx_EISR_ERROR (RW) */
#define RBA_REG_PSI5_1_CHx_EISR_ERROR_POS                                  RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_EISR_ERROR_LEN                                  RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_1_CHx_SNDSR_SNDS (RW) */
#define RBA_REG_PSI5_1_CHx_SNDSR_SNDS_POS                                  RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_SNDSR_SNDS_LEN                                  RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_1_CHx_SOWSR_SOWS (RW) */
#define RBA_REG_PSI5_1_CHx_SOWSR_SOWS_POS                                  RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_SOWSR_SOWS_LEN                                  RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_1_CHx_SEISR_SERROR (RW) */
#define RBA_REG_PSI5_1_CHx_SEISR_SERROR_POS                                RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_SEISR_SERROR_LEN                                RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_1_CHx_SSESR_SNVSM (RW) */
#define RBA_REG_PSI5_1_CHx_SSESR_SNVSM_POS                                 RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_SSESR_SNVSM_LEN                                 RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_1_CHx_SSESR_SOWSM (RW) */
#define RBA_REG_PSI5_1_CHx_SSESR_SOWSM_POS                                 RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_1_CHx_SSESR_SOWSM_LEN                                 RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_1_CHx_SSESR_SCESM (RW) */
#define RBA_REG_PSI5_1_CHx_SSESR_SCESM_POS                                 RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_1_CHx_SSESR_SCESM_LEN                                 RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_1_CHx_STSRR_STSV (RO) */
#define RBA_REG_PSI5_1_CHx_STSRR_STSV_POS                                  RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_STSRR_STSV_LEN                                  RBA_REG_PSI5_UL(24)

/* RBA_REG_PSI5_1_CHx_DTSRR_DTSV (RO) */
#define RBA_REG_PSI5_1_CHx_DTSRR_DTSV_POS                                  RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_DTSRR_DTSV_LEN                                  RBA_REG_PSI5_UL(24)

/* RBA_REG_PSI5_1_CHx_DTSRR_SLOT_COUNTER (RO) */
#define RBA_REG_PSI5_1_CHx_DTSRR_SLOT_COUNTER_POS                          RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_1_CHx_DTSRR_SLOT_COUNTER_LEN                          RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_1_CHx_SFCR1_CRCP (RO) */
#define RBA_REG_PSI5_1_CHx_SFCR1_CRCP_POS                                  RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_SFCR1_CRCP_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFCR1_DRL (RO) */
#define RBA_REG_PSI5_1_CHx_SFCR1_DRL_POS                                   RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_1_CHx_SFCR1_DRL_LEN                                   RBA_REG_PSI5_UL(5)

/* RBA_REG_PSI5_1_CHx_SFCR1_SMCL (RO) */
#define RBA_REG_PSI5_1_CHx_SFCR1_SMCL_POS                                  RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_1_CHx_SFCR1_SMCL_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFCR1_TS_CAPT (RO) */
#define RBA_REG_PSI5_1_CHx_SFCR1_TS_CAPT_POS                               RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_1_CHx_SFCR1_TS_CAPT_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFCR1_SLOT_EN (RO) */
#define RBA_REG_PSI5_1_CHx_SFCR1_SLOT_EN_POS                               RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_1_CHx_SFCR1_SLOT_EN_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFCR2_CRCP (RO) */
#define RBA_REG_PSI5_1_CHx_SFCR2_CRCP_POS                                  RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_SFCR2_CRCP_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFCR2_DRL (RO) */
#define RBA_REG_PSI5_1_CHx_SFCR2_DRL_POS                                   RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_1_CHx_SFCR2_DRL_LEN                                   RBA_REG_PSI5_UL(5)

/* RBA_REG_PSI5_1_CHx_SFCR2_SMCL (RO) */
#define RBA_REG_PSI5_1_CHx_SFCR2_SMCL_POS                                  RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_1_CHx_SFCR2_SMCL_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFCR2_TS_CAPT (RO) */
#define RBA_REG_PSI5_1_CHx_SFCR2_TS_CAPT_POS                               RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_1_CHx_SFCR2_TS_CAPT_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFCR2_SLOT_EN (RO) */
#define RBA_REG_PSI5_1_CHx_SFCR2_SLOT_EN_POS                               RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_1_CHx_SFCR2_SLOT_EN_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFCR3_CRCP (RO) */
#define RBA_REG_PSI5_1_CHx_SFCR3_CRCP_POS                                  RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_SFCR3_CRCP_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFCR3_DRL (RO) */
#define RBA_REG_PSI5_1_CHx_SFCR3_DRL_POS                                   RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_1_CHx_SFCR3_DRL_LEN                                   RBA_REG_PSI5_UL(5)

/* RBA_REG_PSI5_1_CHx_SFCR3_SMCL (RO) */
#define RBA_REG_PSI5_1_CHx_SFCR3_SMCL_POS                                  RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_1_CHx_SFCR3_SMCL_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFCR3_TS_CAPT (RO) */
#define RBA_REG_PSI5_1_CHx_SFCR3_TS_CAPT_POS                               RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_1_CHx_SFCR3_TS_CAPT_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFCR3_SLOT_EN (RO) */
#define RBA_REG_PSI5_1_CHx_SFCR3_SLOT_EN_POS                               RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_1_CHx_SFCR3_SLOT_EN_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFCR4_CRCP (RO) */
#define RBA_REG_PSI5_1_CHx_SFCR4_CRCP_POS                                  RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_SFCR4_CRCP_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFCR4_DRL (RO) */
#define RBA_REG_PSI5_1_CHx_SFCR4_DRL_POS                                   RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_1_CHx_SFCR4_DRL_LEN                                   RBA_REG_PSI5_UL(5)

/* RBA_REG_PSI5_1_CHx_SFCR4_SMCL (RO) */
#define RBA_REG_PSI5_1_CHx_SFCR4_SMCL_POS                                  RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_1_CHx_SFCR4_SMCL_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFCR4_TS_CAPT (RO) */
#define RBA_REG_PSI5_1_CHx_SFCR4_TS_CAPT_POS                               RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_1_CHx_SFCR4_TS_CAPT_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFCR4_SLOT_EN (RO) */
#define RBA_REG_PSI5_1_CHx_SFCR4_SLOT_EN_POS                               RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_1_CHx_SFCR4_SLOT_EN_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFCR5_CRCP (RO) */
#define RBA_REG_PSI5_1_CHx_SFCR5_CRCP_POS                                  RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_SFCR5_CRCP_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFCR5_DRL (RO) */
#define RBA_REG_PSI5_1_CHx_SFCR5_DRL_POS                                   RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_1_CHx_SFCR5_DRL_LEN                                   RBA_REG_PSI5_UL(5)

/* RBA_REG_PSI5_1_CHx_SFCR5_SMCL (RO) */
#define RBA_REG_PSI5_1_CHx_SFCR5_SMCL_POS                                  RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_1_CHx_SFCR5_SMCL_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFCR5_TS_CAPT (RO) */
#define RBA_REG_PSI5_1_CHx_SFCR5_TS_CAPT_POS                               RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_1_CHx_SFCR5_TS_CAPT_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFCR5_SLOT_EN (RO) */
#define RBA_REG_PSI5_1_CHx_SFCR5_SLOT_EN_POS                               RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_1_CHx_SFCR5_SLOT_EN_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFCR6_CRCP (RO) */
#define RBA_REG_PSI5_1_CHx_SFCR6_CRCP_POS                                  RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_SFCR6_CRCP_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFCR6_DRL (RO) */
#define RBA_REG_PSI5_1_CHx_SFCR6_DRL_POS                                   RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_1_CHx_SFCR6_DRL_LEN                                   RBA_REG_PSI5_UL(5)

/* RBA_REG_PSI5_1_CHx_SFCR6_SMCL (RO) */
#define RBA_REG_PSI5_1_CHx_SFCR6_SMCL_POS                                  RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_1_CHx_SFCR6_SMCL_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFCR6_TS_CAPT (RO) */
#define RBA_REG_PSI5_1_CHx_SFCR6_TS_CAPT_POS                               RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_1_CHx_SFCR6_TS_CAPT_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFCR6_SLOT_EN (RO) */
#define RBA_REG_PSI5_1_CHx_SFCR6_SLOT_EN_POS                               RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_1_CHx_SFCR6_SLOT_EN_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_S1SBR_S1SBT (RO) */
#define RBA_REG_PSI5_1_CHx_S1SBR_S1SBT_POS                                 RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_S1SBR_S1SBT_LEN                                 RBA_REG_PSI5_UL(15)

/* RBA_REG_PSI5_1_CHx_S2SBR_S2SBT (RO) */
#define RBA_REG_PSI5_1_CHx_S2SBR_S2SBT_POS                                 RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_S2SBR_S2SBT_LEN                                 RBA_REG_PSI5_UL(15)

/* RBA_REG_PSI5_1_CHx_S3SBR_S3SBT (RO) */
#define RBA_REG_PSI5_1_CHx_S3SBR_S3SBT_POS                                 RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_S3SBR_S3SBT_LEN                                 RBA_REG_PSI5_UL(15)

/* RBA_REG_PSI5_1_CHx_S4SBR_S4SBT (RO) */
#define RBA_REG_PSI5_1_CHx_S4SBR_S4SBT_POS                                 RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_S4SBR_S4SBT_LEN                                 RBA_REG_PSI5_UL(15)

/* RBA_REG_PSI5_1_CHx_S5SBR_S5SBT (RO) */
#define RBA_REG_PSI5_1_CHx_S5SBR_S5SBT_POS                                 RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_S5SBR_S5SBT_LEN                                 RBA_REG_PSI5_UL(15)

/* RBA_REG_PSI5_1_CHx_S6SBR_S6SBT (RO) */
#define RBA_REG_PSI5_1_CHx_S6SBR_S6SBT_POS                                 RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_S6SBR_S6SBT_LEN                                 RBA_REG_PSI5_UL(15)

/* RBA_REG_PSI5_1_CHx_SNEBR_SNEBT (RW) */
#define RBA_REG_PSI5_1_CHx_SNEBR_SNEBT_POS                                 RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_SNEBR_SNEBT_LEN                                 RBA_REG_PSI5_UL(15)

/* RBA_REG_PSI5_1_CHx_SNEBR_SLOT_NO (RO) */
#define RBA_REG_PSI5_1_CHx_SNEBR_SLOT_NO_POS                               RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_1_CHx_SNEBR_SLOT_NO_LEN                               RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_1_CHx_DOBCR_OP_SEL (RW) */
#define RBA_REG_PSI5_1_CHx_DOBCR_OP_SEL_POS                                RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_1_CHx_DOBCR_OP_SEL_LEN                                RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_DOBCR_SP_PULSE_SEL (RW) */
#define RBA_REG_PSI5_1_CHx_DOBCR_SP_PULSE_SEL_POS                          RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_1_CHx_DOBCR_SP_PULSE_SEL_LEN                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_DOBCR_GTM_TRIG_SEL (RW) */
#define RBA_REG_PSI5_1_CHx_DOBCR_GTM_TRIG_SEL_POS                          RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_1_CHx_DOBCR_GTM_TRIG_SEL_LEN                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_DOBCR_V13_EN (RW) */
#define RBA_REG_PSI5_1_CHx_DOBCR_V13_EN_POS                                RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_1_CHx_DOBCR_V13_EN_LEN                                RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_DOBCR_DSR_RST (RW) */
#define RBA_REG_PSI5_1_CHx_DOBCR_DSR_RST_POS                               RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_1_CHx_DOBCR_DSR_RST_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_DOBCR_DBR_RST (RW) */
#define RBA_REG_PSI5_1_CHx_DOBCR_DBR_RST_POS                               RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_1_CHx_DOBCR_DBR_RST_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_MDDIS_OFF_MDDIS_OFF (RO) */
#define RBA_REG_PSI5_1_CHx_MDDIS_OFF_MDDIS_OFF_POS                         RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_MDDIS_OFF_MDDIS_OFF_LEN                         RBA_REG_PSI5_UL(7)

/* RBA_REG_PSI5_1_CHx_PW0D_PULSE_WIDTH0 (RO) */
#define RBA_REG_PSI5_1_CHx_PW0D_PULSE_WIDTH0_POS                           RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_PW0D_PULSE_WIDTH0_LEN                           RBA_REG_PSI5_UL(7)

/* RBA_REG_PSI5_1_CHx_PW1D_PULSE_WIDTH1 (RO) */
#define RBA_REG_PSI5_1_CHx_PW1D_PULSE_WIDTH1_POS                           RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_PW1D_PULSE_WIDTH1_LEN                           RBA_REG_PSI5_UL(7)

/* RBA_REG_PSI5_1_CHx_CTPR_CTPR (RO) */
#define RBA_REG_PSI5_1_CHx_CTPR_CTPR_POS                                   RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_CTPR_CTPR_LEN                                   RBA_REG_PSI5_UL(16)

/* RBA_REG_PSI5_1_CHx_CIPR_CIPR (RO) */
#define RBA_REG_PSI5_1_CHx_CIPR_CIPR_POS                                   RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_CIPR_CIPR_LEN                                   RBA_REG_PSI5_UL(16)

/* RBA_REG_PSI5_1_CHx_DPRL_A (RW) */
#define RBA_REG_PSI5_1_CHx_DPRL_A_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_DPRL_A_LEN                                      RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_1_CHx_DPRL_D (RW) */
#define RBA_REG_PSI5_1_CHx_DPRL_D_POS                                      RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_1_CHx_DPRL_D_LEN                                      RBA_REG_PSI5_UL(20)

/* RBA_REG_PSI5_1_CHx_DPRH_DPRH (RO) */
#define RBA_REG_PSI5_1_CHx_DPRH_DPRH_POS                                   RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_DPRH_DPRH_LEN                                   RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_1_CHx_DBRL_STARTSEQ (RW) */
#define RBA_REG_PSI5_1_CHx_DBRL_STARTSEQ_POS                               RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_DBRL_STARTSEQ_LEN                               RBA_REG_PSI5_UL(9)

/* RBA_REG_PSI5_1_CHx_DBRL_SNRADRCTL (RW) */
#define RBA_REG_PSI5_1_CHx_DBRL_SNRADRCTL_POS                              RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_1_CHx_DBRL_SNRADRCTL_LEN                              RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_1_CHx_DBRL_CMDPAYLD3 (RW) */
#define RBA_REG_PSI5_1_CHx_DBRL_CMDPAYLD3_POS                              RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_1_CHx_DBRL_CMDPAYLD3_LEN                              RBA_REG_PSI5_UL(2)

/* RBA_REG_PSI5_1_CHx_DBRL_STUFF2 (RW) */
#define RBA_REG_PSI5_1_CHx_DBRL_STUFF2_POS                                 RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_1_CHx_DBRL_STUFF2_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_DBRL_CMDPAYLD2 (RW) */
#define RBA_REG_PSI5_1_CHx_DBRL_CMDPAYLD2_POS                              RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_1_CHx_DBRL_CMDPAYLD2_LEN                              RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_1_CHx_DBRL_STUFF1 (RW) */
#define RBA_REG_PSI5_1_CHx_DBRL_STUFF1_POS                                 RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_1_CHx_DBRL_STUFF1_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_DBRL_CMDPAYLD1 (RW) */
#define RBA_REG_PSI5_1_CHx_DBRL_CMDPAYLD1_POS                              RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_1_CHx_DBRL_CMDPAYLD1_LEN                              RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_1_CHx_DBRL_STUFF0 (RW) */
#define RBA_REG_PSI5_1_CHx_DBRL_STUFF0_POS                                 RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_1_CHx_DBRL_STUFF0_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_DBRL_CMDPAYLD0 (RW) */
#define RBA_REG_PSI5_1_CHx_DBRL_CMDPAYLD0_POS                              RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_1_CHx_DBRL_CMDPAYLD0_LEN                              RBA_REG_PSI5_UL(2)

/* RBA_REG_PSI5_1_CHx_DBRH_CMDPAYLD0 (RW) */
#define RBA_REG_PSI5_1_CHx_DBRH_CMDPAYLD0_POS                              RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_DBRH_CMDPAYLD0_LEN                              RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_1_CHx_DBRH_STUFF (RW) */
#define RBA_REG_PSI5_1_CHx_DBRH_STUFF_POS                                  RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_1_CHx_DBRH_STUFF_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_DBRH_CRC (RW) */
#define RBA_REG_PSI5_1_CHx_DBRH_CRC_POS                                    RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_1_CHx_DBRH_CRC_LEN                                    RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_1_CHx_DSRL_STARTSEQ (RW) */
#define RBA_REG_PSI5_1_CHx_DSRL_STARTSEQ_POS                               RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_DSRL_STARTSEQ_LEN                               RBA_REG_PSI5_UL(9)

/* RBA_REG_PSI5_1_CHx_DSRL_SNRADRCTL (RW) */
#define RBA_REG_PSI5_1_CHx_DSRL_SNRADRCTL_POS                              RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_1_CHx_DSRL_SNRADRCTL_LEN                              RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_1_CHx_DSRL_CMDPAYLD3 (RW) */
#define RBA_REG_PSI5_1_CHx_DSRL_CMDPAYLD3_POS                              RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_1_CHx_DSRL_CMDPAYLD3_LEN                              RBA_REG_PSI5_UL(2)

/* RBA_REG_PSI5_1_CHx_DSRL_STUFF2 (RW) */
#define RBA_REG_PSI5_1_CHx_DSRL_STUFF2_POS                                 RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_1_CHx_DSRL_STUFF2_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_DSRL_CMDPAYLD2 (RW) */
#define RBA_REG_PSI5_1_CHx_DSRL_CMDPAYLD2_POS                              RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_1_CHx_DSRL_CMDPAYLD2_LEN                              RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_1_CHx_DSRL_STUFF1 (RW) */
#define RBA_REG_PSI5_1_CHx_DSRL_STUFF1_POS                                 RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_1_CHx_DSRL_STUFF1_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_DSRL_CMDPAYLD1 (RW) */
#define RBA_REG_PSI5_1_CHx_DSRL_CMDPAYLD1_POS                              RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_1_CHx_DSRL_CMDPAYLD1_LEN                              RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_1_CHx_DSRL_STUFF0 (RW) */
#define RBA_REG_PSI5_1_CHx_DSRL_STUFF0_POS                                 RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_1_CHx_DSRL_STUFF0_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_DSRL_CMDPAYLD0 (RW) */
#define RBA_REG_PSI5_1_CHx_DSRL_CMDPAYLD0_POS                              RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_1_CHx_DSRL_CMDPAYLD0_LEN                              RBA_REG_PSI5_UL(2)

/* RBA_REG_PSI5_1_CHx_DSRH_D (RW) */
#define RBA_REG_PSI5_1_CHx_DSRH_D_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_DSRH_D_LEN                                      RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_1_CHx_DSRH_STUFF (RW) */
#define RBA_REG_PSI5_1_CHx_DSRH_STUFF_POS                                  RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_1_CHx_DSRH_STUFF_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_DSRH_CRC (RW) */
#define RBA_REG_PSI5_1_CHx_DSRH_CRC_POS                                    RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_1_CHx_DSRH_CRC_LEN                                    RBA_REG_PSI5_UL(6)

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
