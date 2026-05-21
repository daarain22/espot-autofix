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

 #ifndef RBA_PSI5_JDP_DEV2_C2_H
 #define RBA_PSI5_JDP_DEV2_C2_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_PSI5_UL(x) x##UL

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
    volatile uint32 PMRL;
    volatile uint32 PMRH;
} rba_Reg_PSI5_DataFrame_tst;

typedef struct
{
    volatile uint32 PCCR;
    volatile uint32 DCR;
    volatile uint32 DSR;
    volatile uint32 GICR;
    volatile uint32 NDICR;
    volatile uint32 OWICR;
    volatile uint32 EICR;
    volatile uint32 GISR;
    volatile uint32 DPMR;
    volatile uint32 DSFR;
    volatile uint32 DDSR;
    volatile uint32 PMRRL;
    volatile uint32 PMRRH;
    rba_Reg_PSI5_DataFrame_tst     MSG[32];
    volatile uint32 SFR1;
    volatile uint32 SFR2;
    volatile uint32 SFR3;
    volatile uint32 SFR4;
    volatile uint32 SFR5;
    volatile uint32 SFR6;
    volatile uint32 NDSR;
    volatile uint32 OWSR;
    volatile uint32 EISR;
    volatile uint32 SNDSR;
    volatile uint32 SOWSR;
    volatile uint32 SEISR;
    volatile uint32 SSESR;
    volatile uint32 STSRR;
    volatile uint32 DTSRR;
    volatile uint32 SF1CR;
    volatile uint32 SF2CR;
    volatile uint32 SF3CR;
    volatile uint32 SF4CR;
    volatile uint32 SF5CR;
    volatile uint32 SF6CR;
    volatile uint16 SS1BR;
    volatile uint16 SS2BR;
    volatile uint16 SS3BR;
    volatile uint16 SS4BR;
    volatile uint16 SS5BR;
    volatile uint16 SS6BR;
    volatile uint32 SNEBR;
    volatile uint16 DOBCR;
    volatile uint16 MDDIS_OFF;
    volatile uint16 PW0D;
    volatile uint16 PW1D;
    volatile uint16 CTPR;
    volatile uint16 CIPR;
    volatile uint32 DPRL;
    volatile uint32 DPRH;
    volatile uint32 DBRL;
    volatile uint32 DBRH;
    volatile uint32 DSRL;
    volatile uint32 DSRH;
} rba_Reg_PSI5_Channel_tst;

typedef struct
{
    volatile uint16 GCR;                                             //[0xFBE40000] : Global Control Register
    volatile uint16 RESERVED0[3];                                    //[0xFBE40002...0xFBE40007] : reserved space
    rba_Reg_PSI5_Channel_tst       CH[2];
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

/* RBA_REG_PSI5_CHx_PCCR_FAST_CLR_SMC (RW) */
#define RBA_REG_PSI5_CHx_PCCR_FAST_CLR_SMC_POS                             RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_CHx_PCCR_FAST_CLR_SMC_LEN                             RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_PCCR_SP_TS_CLK_SEL (RW) */
#define RBA_REG_PSI5_CHx_PCCR_SP_TS_CLK_SEL_POS                            RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_CHx_PCCR_SP_TS_CLK_SEL_LEN                            RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_PCCR_DEBUG_FREEZE_CTRL (RW) */
#define RBA_REG_PSI5_CHx_PCCR_DEBUG_FREEZE_CTRL_POS                        RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_CHx_PCCR_DEBUG_FREEZE_CTRL_LEN                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_PCCR_DEBUG_EN (RW) */
#define RBA_REG_PSI5_CHx_PCCR_DEBUG_EN_POS                                 RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_CHx_PCCR_DEBUG_EN_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_PCCR_GTM_RESET_ASYNC_EN (RW) */
#define RBA_REG_PSI5_CHx_PCCR_GTM_RESET_ASYNC_EN_POS                       RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_CHx_PCCR_GTM_RESET_ASYNC_EN_LEN                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_PCCR_ERROR_SELECT0 (RW) */
#define RBA_REG_PSI5_CHx_PCCR_ERROR_SELECT0_POS                            RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_CHx_PCCR_ERROR_SELECT0_LEN                            RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_PCCR_ERROR_SELECT1 (RW) */
#define RBA_REG_PSI5_CHx_PCCR_ERROR_SELECT1_POS                            RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_CHx_PCCR_ERROR_SELECT1_LEN                            RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_PCCR_ERROR_SELECT2 (RW) */
#define RBA_REG_PSI5_CHx_PCCR_ERROR_SELECT2_POS                            RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_CHx_PCCR_ERROR_SELECT2_LEN                            RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_PCCR_ERROR_SELECT3 (RW) */
#define RBA_REG_PSI5_CHx_PCCR_ERROR_SELECT3_POS                            RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_CHx_PCCR_ERROR_SELECT3_LEN                            RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_PCCR_ERROR_SELECT4 (RW) */
#define RBA_REG_PSI5_CHx_PCCR_ERROR_SELECT4_POS                            RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_CHx_PCCR_ERROR_SELECT4_LEN                            RBA_REG_PSI5_UL(1)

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

/* RBA_REG_PSI5_CHx_DSR_IS_DMA_PM_DS_UF (W1C) */
#define RBA_REG_PSI5_CHx_DSR_IS_DMA_PM_DS_UF_POS                           RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_CHx_DSR_IS_DMA_PM_DS_UF_LEN                           RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_DSR_IS_DMA_SFUF (W1C) */
#define RBA_REG_PSI5_CHx_DSR_IS_DMA_SFUF_POS                               RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_CHx_DSR_IS_DMA_SFUF_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_DSR_IS_DMA_PM_DS_FIFO_FULL (W1C) */
#define RBA_REG_PSI5_CHx_DSR_IS_DMA_PM_DS_FIFO_FULL_POS                    RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_CHx_DSR_IS_DMA_PM_DS_FIFO_FULL_LEN                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_DSR_IS_DMA_TF_PM_DS (W1C) */
#define RBA_REG_PSI5_CHx_DSR_IS_DMA_TF_PM_DS_POS                           RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_CHx_DSR_IS_DMA_TF_PM_DS_LEN                           RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_DSR_IS_DMA_TF_SF (W1C) */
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

/* RBA_REG_PSI5_CHx_GISR_IS_NVSM (W1C) */
#define RBA_REG_PSI5_CHx_GISR_IS_NVSM_POS                                  RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_GISR_IS_NVSM_LEN                                  RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_CHx_GISR_IS_OWSM (W1C) */
#define RBA_REG_PSI5_CHx_GISR_IS_OWSM_POS                                  RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_CHx_GISR_IS_OWSM_LEN                                  RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_CHx_GISR_DPR_RDY (W1C) */
#define RBA_REG_PSI5_CHx_GISR_DPR_RDY_POS                                  RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_CHx_GISR_DPR_RDY_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_GISR_DBR_RDY (W1C) */
#define RBA_REG_PSI5_CHx_GISR_DBR_RDY_POS                                  RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_CHx_GISR_DBR_RDY_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_GISR_DSR_RDY (W1C) */
#define RBA_REG_PSI5_CHx_GISR_DSR_RDY_POS                                  RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_CHx_GISR_DSR_RDY_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_GISR_IS_PROW (W1C) */
#define RBA_REG_PSI5_CHx_GISR_IS_PROW_POS                                  RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_CHx_GISR_IS_PROW_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_GISR_IS_BROW (W1C) */
#define RBA_REG_PSI5_CHx_GISR_IS_BROW_POS                                  RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_CHx_GISR_IS_BROW_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_GISR_IS_DSROW (W1C) */
#define RBA_REG_PSI5_CHx_GISR_IS_DSROW_POS                                 RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_CHx_GISR_IS_DSROW_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_GISR_IS_DTS (W1C) */
#define RBA_REG_PSI5_CHx_GISR_IS_DTS_POS                                   RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_CHx_GISR_IS_DTS_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_GISR_IS_STS (W1C) */
#define RBA_REG_PSI5_CHx_GISR_IS_STS_POS                                   RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_CHx_GISR_IS_STS_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_GISR_IS_CESM (W1C) */
#define RBA_REG_PSI5_CHx_GISR_IS_CESM_POS                                  RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_CHx_GISR_IS_CESM_LEN                                  RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_CHx_GISR_IS_DEBUG_FREEZE (RO) */
#define RBA_REG_PSI5_CHx_GISR_IS_DEBUG_FREEZE_POS                          RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_CHx_GISR_IS_DEBUG_FREEZE_LEN                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_DPMR_PSI5_RXDATA (RO) */
#define RBA_REG_PSI5_CHx_DPMR_PSI5_RXDATA_POS                              RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_DPMR_PSI5_RXDATA_LEN                              RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_CHx_DSFR_SMC_RXDATA (RO) */
#define RBA_REG_PSI5_CHx_DSFR_SMC_RXDATA_POS                               RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_DSFR_SMC_RXDATA_LEN                               RBA_REG_PSI5_UL(32)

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

/* RBA_REG_PSI5_CHx_PMRHy_TIMESTAMPVALUE (RW) */
#define RBA_REG_PSI5_CHx_PMRHy_TIMESTAMPVALUE_POS                          RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_PMRHy_TIMESTAMPVALUE_LEN                          RBA_REG_PSI5_UL(24)

/* RBA_REG_PSI5_CHx_PMRHy_SLOT_COUNTER (RW) */
#define RBA_REG_PSI5_CHx_PMRHy_SLOT_COUNTER_POS                            RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_CHx_PMRHy_SLOT_COUNTER_LEN                            RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_CHx_PMRHy_T (RW) */
#define RBA_REG_PSI5_CHx_PMRHy_T_POS                                       RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_CHx_PMRHy_T_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_PMRHy_E (RW) */
#define RBA_REG_PSI5_CHx_PMRHy_E_POS                                       RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_CHx_PMRHy_E_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_PMRHy_EM (RW) */
#define RBA_REG_PSI5_CHx_PMRHy_EM_POS                                      RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_CHx_PMRHy_EM_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_PMRHy_F (RW) */
#define RBA_REG_PSI5_CHx_PMRHy_F_POS                                       RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_CHx_PMRHy_F_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_PMRHy_O (RO) */
#define RBA_REG_PSI5_CHx_PMRHy_O_POS                                       RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_CHx_PMRHy_O_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFR1_DATA (RW) */
#define RBA_REG_PSI5_CHx_SFR1_DATA_POS                                     RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_SFR1_DATA_LEN                                     RBA_REG_PSI5_UL(12)

/* RBA_REG_PSI5_CHx_SFR1_IDDATA (RW) */
#define RBA_REG_PSI5_CHx_SFR1_IDDATA_POS                                   RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_CHx_SFR1_IDDATA_LEN                                   RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_CHx_SFR1_ID (RW) */
#define RBA_REG_PSI5_CHx_SFR1_ID_POS                                       RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_CHx_SFR1_ID_LEN                                       RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_CHx_SFR1_C (RW) */
#define RBA_REG_PSI5_CHx_SFR1_C_POS                                        RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_CHx_SFR1_C_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFR1_CRC (RW) */
#define RBA_REG_PSI5_CHx_SFR1_CRC_POS                                      RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_CHx_SFR1_CRC_LEN                                      RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_CHx_SFR1_OW (RO) */
#define RBA_REG_PSI5_CHx_SFR1_OW_POS                                       RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_CHx_SFR1_OW_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFR1_CER (RW) */
#define RBA_REG_PSI5_CHx_SFR1_CER_POS                                      RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_CHx_SFR1_CER_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFR1_SLOT_NO (RW) */
#define RBA_REG_PSI5_CHx_SFR1_SLOT_NO_POS                                  RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_CHx_SFR1_SLOT_NO_LEN                                  RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_CHx_SFR2_DATA (RW) */
#define RBA_REG_PSI5_CHx_SFR2_DATA_POS                                     RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_SFR2_DATA_LEN                                     RBA_REG_PSI5_UL(12)

/* RBA_REG_PSI5_CHx_SFR2_IDDATA (RW) */
#define RBA_REG_PSI5_CHx_SFR2_IDDATA_POS                                   RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_CHx_SFR2_IDDATA_LEN                                   RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_CHx_SFR2_ID (RW) */
#define RBA_REG_PSI5_CHx_SFR2_ID_POS                                       RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_CHx_SFR2_ID_LEN                                       RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_CHx_SFR2_C (RW) */
#define RBA_REG_PSI5_CHx_SFR2_C_POS                                        RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_CHx_SFR2_C_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFR2_CRC (RW) */
#define RBA_REG_PSI5_CHx_SFR2_CRC_POS                                      RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_CHx_SFR2_CRC_LEN                                      RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_CHx_SFR2_OW (RO) */
#define RBA_REG_PSI5_CHx_SFR2_OW_POS                                       RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_CHx_SFR2_OW_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFR2_CER (RW) */
#define RBA_REG_PSI5_CHx_SFR2_CER_POS                                      RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_CHx_SFR2_CER_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFR2_SLOT_NO (RW) */
#define RBA_REG_PSI5_CHx_SFR2_SLOT_NO_POS                                  RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_CHx_SFR2_SLOT_NO_LEN                                  RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_CHx_SFR3_DATA (RW) */
#define RBA_REG_PSI5_CHx_SFR3_DATA_POS                                     RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_SFR3_DATA_LEN                                     RBA_REG_PSI5_UL(12)

/* RBA_REG_PSI5_CHx_SFR3_IDDATA (RW) */
#define RBA_REG_PSI5_CHx_SFR3_IDDATA_POS                                   RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_CHx_SFR3_IDDATA_LEN                                   RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_CHx_SFR3_ID (RW) */
#define RBA_REG_PSI5_CHx_SFR3_ID_POS                                       RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_CHx_SFR3_ID_LEN                                       RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_CHx_SFR3_C (RW) */
#define RBA_REG_PSI5_CHx_SFR3_C_POS                                        RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_CHx_SFR3_C_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFR3_CRC (RW) */
#define RBA_REG_PSI5_CHx_SFR3_CRC_POS                                      RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_CHx_SFR3_CRC_LEN                                      RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_CHx_SFR3_OW (RO) */
#define RBA_REG_PSI5_CHx_SFR3_OW_POS                                       RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_CHx_SFR3_OW_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFR3_CER (RW) */
#define RBA_REG_PSI5_CHx_SFR3_CER_POS                                      RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_CHx_SFR3_CER_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFR3_SLOT_NO (RW) */
#define RBA_REG_PSI5_CHx_SFR3_SLOT_NO_POS                                  RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_CHx_SFR3_SLOT_NO_LEN                                  RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_CHx_SFR4_DATA (RW) */
#define RBA_REG_PSI5_CHx_SFR4_DATA_POS                                     RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_SFR4_DATA_LEN                                     RBA_REG_PSI5_UL(12)

/* RBA_REG_PSI5_CHx_SFR4_IDDATA (RW) */
#define RBA_REG_PSI5_CHx_SFR4_IDDATA_POS                                   RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_CHx_SFR4_IDDATA_LEN                                   RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_CHx_SFR4_ID (RW) */
#define RBA_REG_PSI5_CHx_SFR4_ID_POS                                       RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_CHx_SFR4_ID_LEN                                       RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_CHx_SFR4_C (RW) */
#define RBA_REG_PSI5_CHx_SFR4_C_POS                                        RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_CHx_SFR4_C_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFR4_CRC (RW) */
#define RBA_REG_PSI5_CHx_SFR4_CRC_POS                                      RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_CHx_SFR4_CRC_LEN                                      RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_CHx_SFR4_OW (RO) */
#define RBA_REG_PSI5_CHx_SFR4_OW_POS                                       RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_CHx_SFR4_OW_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFR4_CER (RW) */
#define RBA_REG_PSI5_CHx_SFR4_CER_POS                                      RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_CHx_SFR4_CER_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFR4_SLOT_NO (RW) */
#define RBA_REG_PSI5_CHx_SFR4_SLOT_NO_POS                                  RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_CHx_SFR4_SLOT_NO_LEN                                  RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_CHx_SFR5_DATA (RW) */
#define RBA_REG_PSI5_CHx_SFR5_DATA_POS                                     RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_SFR5_DATA_LEN                                     RBA_REG_PSI5_UL(12)

/* RBA_REG_PSI5_CHx_SFR5_IDDATA (RW) */
#define RBA_REG_PSI5_CHx_SFR5_IDDATA_POS                                   RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_CHx_SFR5_IDDATA_LEN                                   RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_CHx_SFR5_ID (RW) */
#define RBA_REG_PSI5_CHx_SFR5_ID_POS                                       RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_CHx_SFR5_ID_LEN                                       RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_CHx_SFR5_C (RW) */
#define RBA_REG_PSI5_CHx_SFR5_C_POS                                        RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_CHx_SFR5_C_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFR5_CRC (RW) */
#define RBA_REG_PSI5_CHx_SFR5_CRC_POS                                      RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_CHx_SFR5_CRC_LEN                                      RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_CHx_SFR5_OW (RO) */
#define RBA_REG_PSI5_CHx_SFR5_OW_POS                                       RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_CHx_SFR5_OW_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFR5_CER (RW) */
#define RBA_REG_PSI5_CHx_SFR5_CER_POS                                      RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_CHx_SFR5_CER_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFR5_SLOT_NO (RW) */
#define RBA_REG_PSI5_CHx_SFR5_SLOT_NO_POS                                  RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_CHx_SFR5_SLOT_NO_LEN                                  RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_CHx_SFR6_DATA (RW) */
#define RBA_REG_PSI5_CHx_SFR6_DATA_POS                                     RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_SFR6_DATA_LEN                                     RBA_REG_PSI5_UL(12)

/* RBA_REG_PSI5_CHx_SFR6_IDDATA (RW) */
#define RBA_REG_PSI5_CHx_SFR6_IDDATA_POS                                   RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_CHx_SFR6_IDDATA_LEN                                   RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_CHx_SFR6_ID (RW) */
#define RBA_REG_PSI5_CHx_SFR6_ID_POS                                       RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_CHx_SFR6_ID_LEN                                       RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_CHx_SFR6_C (RW) */
#define RBA_REG_PSI5_CHx_SFR6_C_POS                                        RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_CHx_SFR6_C_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFR6_CRC (RW) */
#define RBA_REG_PSI5_CHx_SFR6_CRC_POS                                      RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_CHx_SFR6_CRC_LEN                                      RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_CHx_SFR6_OW (RO) */
#define RBA_REG_PSI5_CHx_SFR6_OW_POS                                       RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_CHx_SFR6_OW_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFR6_CER (RW) */
#define RBA_REG_PSI5_CHx_SFR6_CER_POS                                      RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_CHx_SFR6_CER_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFR6_SLOT_NO (RW) */
#define RBA_REG_PSI5_CHx_SFR6_SLOT_NO_POS                                  RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_CHx_SFR6_SLOT_NO_LEN                                  RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_CHx_NDSR_NDS (W1C) */
#define RBA_REG_PSI5_CHx_NDSR_NDS_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_NDSR_NDS_LEN                                      RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_CHx_OWSR_OWS (W1C) */
#define RBA_REG_PSI5_CHx_OWSR_OWS_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_OWSR_OWS_LEN                                      RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_CHx_EISR_ERROR (W1C) */
#define RBA_REG_PSI5_CHx_EISR_ERROR_POS                                    RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_EISR_ERROR_LEN                                    RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_CHx_SNDSR_SNDS (WO) */
#define RBA_REG_PSI5_CHx_SNDSR_SNDS_POS                                    RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_SNDSR_SNDS_LEN                                    RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_CHx_SOWSR_SOWS (WO) */
#define RBA_REG_PSI5_CHx_SOWSR_SOWS_POS                                    RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_SOWSR_SOWS_LEN                                    RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_CHx_SEISR_SERROR (WO) */
#define RBA_REG_PSI5_CHx_SEISR_SERROR_POS                                  RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_SEISR_SERROR_LEN                                  RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_CHx_SSESR_SNVSM (WORZ) */
#define RBA_REG_PSI5_CHx_SSESR_SNVSM_POS                                   RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_SSESR_SNVSM_LEN                                   RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_CHx_SSESR_SOWSM (WORZ) */
#define RBA_REG_PSI5_CHx_SSESR_SOWSM_POS                                   RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_CHx_SSESR_SOWSM_LEN                                   RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_CHx_SSESR_SCESM (WORZ) */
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

/* RBA_REG_PSI5_CHx_SFCR1_CRCP (RW) */
#define RBA_REG_PSI5_CHx_SFCR1_CRCP_POS                                    RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_SFCR1_CRCP_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFCR1_DRL (RW) */
#define RBA_REG_PSI5_CHx_SFCR1_DRL_POS                                     RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_CHx_SFCR1_DRL_LEN                                     RBA_REG_PSI5_UL(5)

/* RBA_REG_PSI5_CHx_SFCR1_SMCL (RW) */
#define RBA_REG_PSI5_CHx_SFCR1_SMCL_POS                                    RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_CHx_SFCR1_SMCL_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFCR1_TS_CAPT (RW) */
#define RBA_REG_PSI5_CHx_SFCR1_TS_CAPT_POS                                 RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_CHx_SFCR1_TS_CAPT_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFCR1_SLOT_EN (RW) */
#define RBA_REG_PSI5_CHx_SFCR1_SLOT_EN_POS                                 RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_CHx_SFCR1_SLOT_EN_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFCR2_CRCP (RW) */
#define RBA_REG_PSI5_CHx_SFCR2_CRCP_POS                                    RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_SFCR2_CRCP_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFCR2_DRL (RW) */
#define RBA_REG_PSI5_CHx_SFCR2_DRL_POS                                     RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_CHx_SFCR2_DRL_LEN                                     RBA_REG_PSI5_UL(5)

/* RBA_REG_PSI5_CHx_SFCR2_SMCL (RW) */
#define RBA_REG_PSI5_CHx_SFCR2_SMCL_POS                                    RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_CHx_SFCR2_SMCL_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFCR2_TS_CAPT (RW) */
#define RBA_REG_PSI5_CHx_SFCR2_TS_CAPT_POS                                 RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_CHx_SFCR2_TS_CAPT_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFCR2_SLOT_EN (RW) */
#define RBA_REG_PSI5_CHx_SFCR2_SLOT_EN_POS                                 RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_CHx_SFCR2_SLOT_EN_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFCR3_CRCP (RW) */
#define RBA_REG_PSI5_CHx_SFCR3_CRCP_POS                                    RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_SFCR3_CRCP_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFCR3_DRL (RW) */
#define RBA_REG_PSI5_CHx_SFCR3_DRL_POS                                     RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_CHx_SFCR3_DRL_LEN                                     RBA_REG_PSI5_UL(5)

/* RBA_REG_PSI5_CHx_SFCR3_SMCL (RW) */
#define RBA_REG_PSI5_CHx_SFCR3_SMCL_POS                                    RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_CHx_SFCR3_SMCL_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFCR3_TS_CAPT (RW) */
#define RBA_REG_PSI5_CHx_SFCR3_TS_CAPT_POS                                 RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_CHx_SFCR3_TS_CAPT_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFCR3_SLOT_EN (RW) */
#define RBA_REG_PSI5_CHx_SFCR3_SLOT_EN_POS                                 RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_CHx_SFCR3_SLOT_EN_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFCR4_CRCP (RW) */
#define RBA_REG_PSI5_CHx_SFCR4_CRCP_POS                                    RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_SFCR4_CRCP_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFCR4_DRL (RW) */
#define RBA_REG_PSI5_CHx_SFCR4_DRL_POS                                     RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_CHx_SFCR4_DRL_LEN                                     RBA_REG_PSI5_UL(5)

/* RBA_REG_PSI5_CHx_SFCR4_SMCL (RW) */
#define RBA_REG_PSI5_CHx_SFCR4_SMCL_POS                                    RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_CHx_SFCR4_SMCL_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFCR4_TS_CAPT (RW) */
#define RBA_REG_PSI5_CHx_SFCR4_TS_CAPT_POS                                 RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_CHx_SFCR4_TS_CAPT_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFCR4_SLOT_EN (RW) */
#define RBA_REG_PSI5_CHx_SFCR4_SLOT_EN_POS                                 RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_CHx_SFCR4_SLOT_EN_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFCR5_CRCP (RW) */
#define RBA_REG_PSI5_CHx_SFCR5_CRCP_POS                                    RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_SFCR5_CRCP_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFCR5_DRL (RW) */
#define RBA_REG_PSI5_CHx_SFCR5_DRL_POS                                     RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_CHx_SFCR5_DRL_LEN                                     RBA_REG_PSI5_UL(5)

/* RBA_REG_PSI5_CHx_SFCR5_SMCL (RW) */
#define RBA_REG_PSI5_CHx_SFCR5_SMCL_POS                                    RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_CHx_SFCR5_SMCL_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFCR5_TS_CAPT (RW) */
#define RBA_REG_PSI5_CHx_SFCR5_TS_CAPT_POS                                 RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_CHx_SFCR5_TS_CAPT_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFCR5_SLOT_EN (RW) */
#define RBA_REG_PSI5_CHx_SFCR5_SLOT_EN_POS                                 RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_CHx_SFCR5_SLOT_EN_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFCR6_CRCP (RW) */
#define RBA_REG_PSI5_CHx_SFCR6_CRCP_POS                                    RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_SFCR6_CRCP_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFCR6_DRL (RW) */
#define RBA_REG_PSI5_CHx_SFCR6_DRL_POS                                     RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_CHx_SFCR6_DRL_LEN                                     RBA_REG_PSI5_UL(5)

/* RBA_REG_PSI5_CHx_SFCR6_SMCL (RW) */
#define RBA_REG_PSI5_CHx_SFCR6_SMCL_POS                                    RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_CHx_SFCR6_SMCL_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFCR6_TS_CAPT (RW) */
#define RBA_REG_PSI5_CHx_SFCR6_TS_CAPT_POS                                 RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_CHx_SFCR6_TS_CAPT_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_SFCR6_SLOT_EN (RW) */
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

/* RBA_REG_PSI5_CHx_SNEBR_SLOT_NO (RW) */
#define RBA_REG_PSI5_CHx_SNEBR_SLOT_NO_POS                                 RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_CHx_SNEBR_SLOT_NO_LEN                                 RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_CHx_DOBCR_SW_READY (RW) */
#define RBA_REG_PSI5_CHx_DOBCR_SW_READY_POS                                RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_DOBCR_SW_READY_LEN                                RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_DOBCR_OP_SEL (RW) */
#define RBA_REG_PSI5_CHx_DOBCR_OP_SEL_POS                                  RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_CHx_DOBCR_OP_SEL_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_DOBCR_SP_PULSE_SEL (RW) */
#define RBA_REG_PSI5_CHx_DOBCR_SP_PULSE_SEL_POS                            RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_CHx_DOBCR_SP_PULSE_SEL_LEN                            RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_DOBCR_GTM_TRIG_SEL (RW) */
#define RBA_REG_PSI5_CHx_DOBCR_GTM_TRIG_SEL_POS                            RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_CHx_DOBCR_GTM_TRIG_SEL_LEN                            RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_DOBCR_DEFAULT_SYNC (RW) */
#define RBA_REG_PSI5_CHx_DOBCR_DEFAULT_SYNC_POS                            RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_CHx_DOBCR_DEFAULT_SYNC_LEN                            RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_DOBCR_CMD_TYPE (RW) */
#define RBA_REG_PSI5_CHx_DOBCR_CMD_TYPE_POS                                RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_CHx_DOBCR_CMD_TYPE_LEN                                RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_CHx_DOBCR_DSR_RST (RW) */
#define RBA_REG_PSI5_CHx_DOBCR_DSR_RST_POS                                 RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_CHx_DOBCR_DSR_RST_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_DOBCR_DBR_RST (RW) */
#define RBA_REG_PSI5_CHx_DOBCR_DBR_RST_POS                                 RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_CHx_DOBCR_DBR_RST_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CHx_DOBCR_DATA_LENGTH (RW) */
#define RBA_REG_PSI5_CHx_DOBCR_DATA_LENGTH_POS                             RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_CHx_DOBCR_DATA_LENGTH_LEN                             RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_CHx_MDDIS_OFF_MDDIS_OFF (RW) */
#define RBA_REG_PSI5_CHx_MDDIS_OFF_MDDIS_OFF_POS                           RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_MDDIS_OFF_MDDIS_OFF_LEN                           RBA_REG_PSI5_UL(7)

/* RBA_REG_PSI5_CHx_PW0D_PULSE_WIDTH0 (RW) */
#define RBA_REG_PSI5_CHx_PW0D_PULSE_WIDTH0_POS                             RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_PW0D_PULSE_WIDTH0_LEN                             RBA_REG_PSI5_UL(7)

/* RBA_REG_PSI5_CHx_PW1D_PULSE_WIDTH1 (RW) */
#define RBA_REG_PSI5_CHx_PW1D_PULSE_WIDTH1_POS                             RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_PW1D_PULSE_WIDTH1_LEN                             RBA_REG_PSI5_UL(7)

/* RBA_REG_PSI5_CHx_CTPR_CTPR (RW) */
#define RBA_REG_PSI5_CHx_CTPR_CTPR_POS                                     RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_CTPR_CTPR_LEN                                     RBA_REG_PSI5_UL(16)

/* RBA_REG_PSI5_CHx_CIPR_CIPR (RW) */
#define RBA_REG_PSI5_CHx_CIPR_CIPR_POS                                     RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_CIPR_CIPR_LEN                                     RBA_REG_PSI5_UL(16)

/* RBA_REG_PSI5_CHx_DPRL_DPR (RW) */
#define RBA_REG_PSI5_CHx_DPRL_DPR_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_DPRL_DPR_LEN                                      RBA_REG_PSI5_UL(24)

/* RBA_REG_PSI5_CHx_DBRL_DBR (RW) */
#define RBA_REG_PSI5_CHx_DBRL_DBR_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_DBRL_DBR_LEN                                      RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_CHx_DBRH_DBR (RW) */
#define RBA_REG_PSI5_CHx_DBRH_DBR_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_DBRH_DBR_LEN                                      RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_CHx_DSRL_DSR (RW) */
#define RBA_REG_PSI5_CHx_DSRL_DSR_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_DSRL_DSR_LEN                                      RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_CHx_DSRH_DSR (RW) */
#define RBA_REG_PSI5_CHx_DSRH_DSR_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CHx_DSRH_DSR_LEN                                      RBA_REG_PSI5_UL(32)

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

/* RBA_REG_PSI5_1_CHx_PCCR_FAST_CLR_SMC (RW) */
#define RBA_REG_PSI5_1_CHx_PCCR_FAST_CLR_SMC_POS                           RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_1_CHx_PCCR_FAST_CLR_SMC_LEN                           RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_PCCR_SP_TS_CLK_SEL (RW) */
#define RBA_REG_PSI5_1_CHx_PCCR_SP_TS_CLK_SEL_POS                          RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_1_CHx_PCCR_SP_TS_CLK_SEL_LEN                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_PCCR_DEBUG_FREEZE_CTRL (RW) */
#define RBA_REG_PSI5_1_CHx_PCCR_DEBUG_FREEZE_CTRL_POS                      RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_1_CHx_PCCR_DEBUG_FREEZE_CTRL_LEN                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_PCCR_DEBUG_EN (RW) */
#define RBA_REG_PSI5_1_CHx_PCCR_DEBUG_EN_POS                               RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_1_CHx_PCCR_DEBUG_EN_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_PCCR_GTM_RESET_ASYNC_EN (RW) */
#define RBA_REG_PSI5_1_CHx_PCCR_GTM_RESET_ASYNC_EN_POS                     RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_1_CHx_PCCR_GTM_RESET_ASYNC_EN_LEN                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_PCCR_ERROR_SELECT0 (RW) */
#define RBA_REG_PSI5_1_CHx_PCCR_ERROR_SELECT0_POS                          RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_1_CHx_PCCR_ERROR_SELECT0_LEN                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_PCCR_ERROR_SELECT1 (RW) */
#define RBA_REG_PSI5_1_CHx_PCCR_ERROR_SELECT1_POS                          RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_1_CHx_PCCR_ERROR_SELECT1_LEN                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_PCCR_ERROR_SELECT2 (RW) */
#define RBA_REG_PSI5_1_CHx_PCCR_ERROR_SELECT2_POS                          RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_1_CHx_PCCR_ERROR_SELECT2_LEN                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_PCCR_ERROR_SELECT3 (RW) */
#define RBA_REG_PSI5_1_CHx_PCCR_ERROR_SELECT3_POS                          RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_1_CHx_PCCR_ERROR_SELECT3_LEN                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_PCCR_ERROR_SELECT4 (RW) */
#define RBA_REG_PSI5_1_CHx_PCCR_ERROR_SELECT4_POS                          RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_1_CHx_PCCR_ERROR_SELECT4_LEN                          RBA_REG_PSI5_UL(1)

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

/* RBA_REG_PSI5_1_CHx_DSR_IS_DMA_PM_DS_UF (W1C) */
#define RBA_REG_PSI5_1_CHx_DSR_IS_DMA_PM_DS_UF_POS                         RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_1_CHx_DSR_IS_DMA_PM_DS_UF_LEN                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_DSR_IS_DMA_SFUF (W1C) */
#define RBA_REG_PSI5_1_CHx_DSR_IS_DMA_SFUF_POS                             RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_1_CHx_DSR_IS_DMA_SFUF_LEN                             RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_DSR_IS_DMA_PM_DS_FIFO_FULL (W1C) */
#define RBA_REG_PSI5_1_CHx_DSR_IS_DMA_PM_DS_FIFO_FULL_POS                  RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_1_CHx_DSR_IS_DMA_PM_DS_FIFO_FULL_LEN                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_DSR_IS_DMA_TF_PM_DS (W1C) */
#define RBA_REG_PSI5_1_CHx_DSR_IS_DMA_TF_PM_DS_POS                         RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_1_CHx_DSR_IS_DMA_TF_PM_DS_LEN                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_DSR_IS_DMA_TF_SF (W1C) */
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

/* RBA_REG_PSI5_1_CHx_GISR_IS_NVSM (W1C) */
#define RBA_REG_PSI5_1_CHx_GISR_IS_NVSM_POS                                RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_GISR_IS_NVSM_LEN                                RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_1_CHx_GISR_IS_OWSM (W1C) */
#define RBA_REG_PSI5_1_CHx_GISR_IS_OWSM_POS                                RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_1_CHx_GISR_IS_OWSM_LEN                                RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_1_CHx_GISR_DPR_RDY (W1C) */
#define RBA_REG_PSI5_1_CHx_GISR_DPR_RDY_POS                                RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_1_CHx_GISR_DPR_RDY_LEN                                RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_GISR_DBR_RDY (W1C) */
#define RBA_REG_PSI5_1_CHx_GISR_DBR_RDY_POS                                RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_1_CHx_GISR_DBR_RDY_LEN                                RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_GISR_DSR_RDY (W1C) */
#define RBA_REG_PSI5_1_CHx_GISR_DSR_RDY_POS                                RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_1_CHx_GISR_DSR_RDY_LEN                                RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_GISR_IS_PROW (W1C) */
#define RBA_REG_PSI5_1_CHx_GISR_IS_PROW_POS                                RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_1_CHx_GISR_IS_PROW_LEN                                RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_GISR_IS_BROW (W1C) */
#define RBA_REG_PSI5_1_CHx_GISR_IS_BROW_POS                                RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_1_CHx_GISR_IS_BROW_LEN                                RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_GISR_IS_DSROW (W1C) */
#define RBA_REG_PSI5_1_CHx_GISR_IS_DSROW_POS                               RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_1_CHx_GISR_IS_DSROW_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_GISR_IS_DTS (W1C) */
#define RBA_REG_PSI5_1_CHx_GISR_IS_DTS_POS                                 RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_1_CHx_GISR_IS_DTS_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_GISR_IS_STS (W1C) */
#define RBA_REG_PSI5_1_CHx_GISR_IS_STS_POS                                 RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_1_CHx_GISR_IS_STS_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_GISR_IS_CESM (W1C) */
#define RBA_REG_PSI5_1_CHx_GISR_IS_CESM_POS                                RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_1_CHx_GISR_IS_CESM_LEN                                RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_1_CHx_GISR_IS_DEBUG_FREEZE (RO) */
#define RBA_REG_PSI5_1_CHx_GISR_IS_DEBUG_FREEZE_POS                        RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_1_CHx_GISR_IS_DEBUG_FREEZE_LEN                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_DPMR_PSI5_RXDATA (RO) */
#define RBA_REG_PSI5_1_CHx_DPMR_PSI5_RXDATA_POS                            RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_DPMR_PSI5_RXDATA_LEN                            RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_1_CHx_DSFR_SMC_RXDATA (RO) */
#define RBA_REG_PSI5_1_CHx_DSFR_SMC_RXDATA_POS                             RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_DSFR_SMC_RXDATA_LEN                             RBA_REG_PSI5_UL(32)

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

/* RBA_REG_PSI5_1_CHx_PMRHy_TIMESTAMPVALUE (RW) */
#define RBA_REG_PSI5_1_CHx_PMRHy_TIMESTAMPVALUE_POS                        RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_PMRHy_TIMESTAMPVALUE_LEN                        RBA_REG_PSI5_UL(24)

/* RBA_REG_PSI5_1_CHx_PMRHy_SLOT_COUNTER (RW) */
#define RBA_REG_PSI5_1_CHx_PMRHy_SLOT_COUNTER_POS                          RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_1_CHx_PMRHy_SLOT_COUNTER_LEN                          RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_1_CHx_PMRHy_T (RW) */
#define RBA_REG_PSI5_1_CHx_PMRHy_T_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_1_CHx_PMRHy_T_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_PMRHy_E (RW) */
#define RBA_REG_PSI5_1_CHx_PMRHy_E_POS                                     RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_1_CHx_PMRHy_E_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_PMRHy_EM (RW) */
#define RBA_REG_PSI5_1_CHx_PMRHy_EM_POS                                    RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_1_CHx_PMRHy_EM_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_PMRHy_F (RW) */
#define RBA_REG_PSI5_1_CHx_PMRHy_F_POS                                     RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_1_CHx_PMRHy_F_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_PMRHy_O (RO) */
#define RBA_REG_PSI5_1_CHx_PMRHy_O_POS                                     RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_1_CHx_PMRHy_O_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFR1_DATA (RW) */
#define RBA_REG_PSI5_1_CHx_SFR1_DATA_POS                                   RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_SFR1_DATA_LEN                                   RBA_REG_PSI5_UL(12)

/* RBA_REG_PSI5_1_CHx_SFR1_IDDATA (RW) */
#define RBA_REG_PSI5_1_CHx_SFR1_IDDATA_POS                                 RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_1_CHx_SFR1_IDDATA_LEN                                 RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_1_CHx_SFR1_ID (RW) */
#define RBA_REG_PSI5_1_CHx_SFR1_ID_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_1_CHx_SFR1_ID_LEN                                     RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_1_CHx_SFR1_C (RW) */
#define RBA_REG_PSI5_1_CHx_SFR1_C_POS                                      RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_1_CHx_SFR1_C_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFR1_CRC (RW) */
#define RBA_REG_PSI5_1_CHx_SFR1_CRC_POS                                    RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_1_CHx_SFR1_CRC_LEN                                    RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_1_CHx_SFR1_OW (RO) */
#define RBA_REG_PSI5_1_CHx_SFR1_OW_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_1_CHx_SFR1_OW_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFR1_CER (RW) */
#define RBA_REG_PSI5_1_CHx_SFR1_CER_POS                                    RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_1_CHx_SFR1_CER_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFR1_SLOT_NO (RW) */
#define RBA_REG_PSI5_1_CHx_SFR1_SLOT_NO_POS                                RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_1_CHx_SFR1_SLOT_NO_LEN                                RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_1_CHx_SFR2_DATA (RW) */
#define RBA_REG_PSI5_1_CHx_SFR2_DATA_POS                                   RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_SFR2_DATA_LEN                                   RBA_REG_PSI5_UL(12)

/* RBA_REG_PSI5_1_CHx_SFR2_IDDATA (RW) */
#define RBA_REG_PSI5_1_CHx_SFR2_IDDATA_POS                                 RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_1_CHx_SFR2_IDDATA_LEN                                 RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_1_CHx_SFR2_ID (RW) */
#define RBA_REG_PSI5_1_CHx_SFR2_ID_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_1_CHx_SFR2_ID_LEN                                     RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_1_CHx_SFR2_C (RW) */
#define RBA_REG_PSI5_1_CHx_SFR2_C_POS                                      RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_1_CHx_SFR2_C_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFR2_CRC (RW) */
#define RBA_REG_PSI5_1_CHx_SFR2_CRC_POS                                    RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_1_CHx_SFR2_CRC_LEN                                    RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_1_CHx_SFR2_OW (RO) */
#define RBA_REG_PSI5_1_CHx_SFR2_OW_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_1_CHx_SFR2_OW_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFR2_CER (RW) */
#define RBA_REG_PSI5_1_CHx_SFR2_CER_POS                                    RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_1_CHx_SFR2_CER_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFR2_SLOT_NO (RW) */
#define RBA_REG_PSI5_1_CHx_SFR2_SLOT_NO_POS                                RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_1_CHx_SFR2_SLOT_NO_LEN                                RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_1_CHx_SFR3_DATA (RW) */
#define RBA_REG_PSI5_1_CHx_SFR3_DATA_POS                                   RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_SFR3_DATA_LEN                                   RBA_REG_PSI5_UL(12)

/* RBA_REG_PSI5_1_CHx_SFR3_IDDATA (RW) */
#define RBA_REG_PSI5_1_CHx_SFR3_IDDATA_POS                                 RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_1_CHx_SFR3_IDDATA_LEN                                 RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_1_CHx_SFR3_ID (RW) */
#define RBA_REG_PSI5_1_CHx_SFR3_ID_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_1_CHx_SFR3_ID_LEN                                     RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_1_CHx_SFR3_C (RW) */
#define RBA_REG_PSI5_1_CHx_SFR3_C_POS                                      RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_1_CHx_SFR3_C_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFR3_CRC (RW) */
#define RBA_REG_PSI5_1_CHx_SFR3_CRC_POS                                    RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_1_CHx_SFR3_CRC_LEN                                    RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_1_CHx_SFR3_OW (RO) */
#define RBA_REG_PSI5_1_CHx_SFR3_OW_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_1_CHx_SFR3_OW_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFR3_CER (RW) */
#define RBA_REG_PSI5_1_CHx_SFR3_CER_POS                                    RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_1_CHx_SFR3_CER_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFR3_SLOT_NO (RW) */
#define RBA_REG_PSI5_1_CHx_SFR3_SLOT_NO_POS                                RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_1_CHx_SFR3_SLOT_NO_LEN                                RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_1_CHx_SFR4_DATA (RW) */
#define RBA_REG_PSI5_1_CHx_SFR4_DATA_POS                                   RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_SFR4_DATA_LEN                                   RBA_REG_PSI5_UL(12)

/* RBA_REG_PSI5_1_CHx_SFR4_IDDATA (RW) */
#define RBA_REG_PSI5_1_CHx_SFR4_IDDATA_POS                                 RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_1_CHx_SFR4_IDDATA_LEN                                 RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_1_CHx_SFR4_ID (RW) */
#define RBA_REG_PSI5_1_CHx_SFR4_ID_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_1_CHx_SFR4_ID_LEN                                     RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_1_CHx_SFR4_C (RW) */
#define RBA_REG_PSI5_1_CHx_SFR4_C_POS                                      RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_1_CHx_SFR4_C_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFR4_CRC (RW) */
#define RBA_REG_PSI5_1_CHx_SFR4_CRC_POS                                    RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_1_CHx_SFR4_CRC_LEN                                    RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_1_CHx_SFR4_OW (RO) */
#define RBA_REG_PSI5_1_CHx_SFR4_OW_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_1_CHx_SFR4_OW_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFR4_CER (RW) */
#define RBA_REG_PSI5_1_CHx_SFR4_CER_POS                                    RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_1_CHx_SFR4_CER_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFR4_SLOT_NO (RW) */
#define RBA_REG_PSI5_1_CHx_SFR4_SLOT_NO_POS                                RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_1_CHx_SFR4_SLOT_NO_LEN                                RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_1_CHx_SFR5_DATA (RW) */
#define RBA_REG_PSI5_1_CHx_SFR5_DATA_POS                                   RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_SFR5_DATA_LEN                                   RBA_REG_PSI5_UL(12)

/* RBA_REG_PSI5_1_CHx_SFR5_IDDATA (RW) */
#define RBA_REG_PSI5_1_CHx_SFR5_IDDATA_POS                                 RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_1_CHx_SFR5_IDDATA_LEN                                 RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_1_CHx_SFR5_ID (RW) */
#define RBA_REG_PSI5_1_CHx_SFR5_ID_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_1_CHx_SFR5_ID_LEN                                     RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_1_CHx_SFR5_C (RW) */
#define RBA_REG_PSI5_1_CHx_SFR5_C_POS                                      RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_1_CHx_SFR5_C_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFR5_CRC (RW) */
#define RBA_REG_PSI5_1_CHx_SFR5_CRC_POS                                    RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_1_CHx_SFR5_CRC_LEN                                    RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_1_CHx_SFR5_OW (RO) */
#define RBA_REG_PSI5_1_CHx_SFR5_OW_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_1_CHx_SFR5_OW_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFR5_CER (RW) */
#define RBA_REG_PSI5_1_CHx_SFR5_CER_POS                                    RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_1_CHx_SFR5_CER_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFR5_SLOT_NO (RW) */
#define RBA_REG_PSI5_1_CHx_SFR5_SLOT_NO_POS                                RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_1_CHx_SFR5_SLOT_NO_LEN                                RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_1_CHx_SFR6_DATA (RW) */
#define RBA_REG_PSI5_1_CHx_SFR6_DATA_POS                                   RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_SFR6_DATA_LEN                                   RBA_REG_PSI5_UL(12)

/* RBA_REG_PSI5_1_CHx_SFR6_IDDATA (RW) */
#define RBA_REG_PSI5_1_CHx_SFR6_IDDATA_POS                                 RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_1_CHx_SFR6_IDDATA_LEN                                 RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_1_CHx_SFR6_ID (RW) */
#define RBA_REG_PSI5_1_CHx_SFR6_ID_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_1_CHx_SFR6_ID_LEN                                     RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_1_CHx_SFR6_C (RW) */
#define RBA_REG_PSI5_1_CHx_SFR6_C_POS                                      RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_1_CHx_SFR6_C_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFR6_CRC (RW) */
#define RBA_REG_PSI5_1_CHx_SFR6_CRC_POS                                    RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_1_CHx_SFR6_CRC_LEN                                    RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_1_CHx_SFR6_OW (RO) */
#define RBA_REG_PSI5_1_CHx_SFR6_OW_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_1_CHx_SFR6_OW_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFR6_CER (RW) */
#define RBA_REG_PSI5_1_CHx_SFR6_CER_POS                                    RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_1_CHx_SFR6_CER_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFR6_SLOT_NO (RW) */
#define RBA_REG_PSI5_1_CHx_SFR6_SLOT_NO_POS                                RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_1_CHx_SFR6_SLOT_NO_LEN                                RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_1_CHx_NDSR_NDS (W1C) */
#define RBA_REG_PSI5_1_CHx_NDSR_NDS_POS                                    RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_NDSR_NDS_LEN                                    RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_1_CHx_OWSR_OWS (W1C) */
#define RBA_REG_PSI5_1_CHx_OWSR_OWS_POS                                    RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_OWSR_OWS_LEN                                    RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_1_CHx_EISR_ERROR (W1C) */
#define RBA_REG_PSI5_1_CHx_EISR_ERROR_POS                                  RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_EISR_ERROR_LEN                                  RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_1_CHx_SNDSR_SNDS (WO) */
#define RBA_REG_PSI5_1_CHx_SNDSR_SNDS_POS                                  RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_SNDSR_SNDS_LEN                                  RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_1_CHx_SOWSR_SOWS (WO) */
#define RBA_REG_PSI5_1_CHx_SOWSR_SOWS_POS                                  RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_SOWSR_SOWS_LEN                                  RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_1_CHx_SEISR_SERROR (WO) */
#define RBA_REG_PSI5_1_CHx_SEISR_SERROR_POS                                RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_SEISR_SERROR_LEN                                RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_1_CHx_SSESR_SNVSM (WORZ) */
#define RBA_REG_PSI5_1_CHx_SSESR_SNVSM_POS                                 RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_SSESR_SNVSM_LEN                                 RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_1_CHx_SSESR_SOWSM (WORZ) */
#define RBA_REG_PSI5_1_CHx_SSESR_SOWSM_POS                                 RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_1_CHx_SSESR_SOWSM_LEN                                 RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_1_CHx_SSESR_SCESM (WORZ) */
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

/* RBA_REG_PSI5_1_CHx_SFCR1_CRCP (RW) */
#define RBA_REG_PSI5_1_CHx_SFCR1_CRCP_POS                                  RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_SFCR1_CRCP_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFCR1_DRL (RW) */
#define RBA_REG_PSI5_1_CHx_SFCR1_DRL_POS                                   RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_1_CHx_SFCR1_DRL_LEN                                   RBA_REG_PSI5_UL(5)

/* RBA_REG_PSI5_1_CHx_SFCR1_SMCL (RW) */
#define RBA_REG_PSI5_1_CHx_SFCR1_SMCL_POS                                  RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_1_CHx_SFCR1_SMCL_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFCR1_TS_CAPT (RW) */
#define RBA_REG_PSI5_1_CHx_SFCR1_TS_CAPT_POS                               RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_1_CHx_SFCR1_TS_CAPT_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFCR1_SLOT_EN (RW) */
#define RBA_REG_PSI5_1_CHx_SFCR1_SLOT_EN_POS                               RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_1_CHx_SFCR1_SLOT_EN_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFCR2_CRCP (RW) */
#define RBA_REG_PSI5_1_CHx_SFCR2_CRCP_POS                                  RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_SFCR2_CRCP_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFCR2_DRL (RW) */
#define RBA_REG_PSI5_1_CHx_SFCR2_DRL_POS                                   RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_1_CHx_SFCR2_DRL_LEN                                   RBA_REG_PSI5_UL(5)

/* RBA_REG_PSI5_1_CHx_SFCR2_SMCL (RW) */
#define RBA_REG_PSI5_1_CHx_SFCR2_SMCL_POS                                  RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_1_CHx_SFCR2_SMCL_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFCR2_TS_CAPT (RW) */
#define RBA_REG_PSI5_1_CHx_SFCR2_TS_CAPT_POS                               RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_1_CHx_SFCR2_TS_CAPT_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFCR2_SLOT_EN (RW) */
#define RBA_REG_PSI5_1_CHx_SFCR2_SLOT_EN_POS                               RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_1_CHx_SFCR2_SLOT_EN_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFCR3_CRCP (RW) */
#define RBA_REG_PSI5_1_CHx_SFCR3_CRCP_POS                                  RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_SFCR3_CRCP_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFCR3_DRL (RW) */
#define RBA_REG_PSI5_1_CHx_SFCR3_DRL_POS                                   RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_1_CHx_SFCR3_DRL_LEN                                   RBA_REG_PSI5_UL(5)

/* RBA_REG_PSI5_1_CHx_SFCR3_SMCL (RW) */
#define RBA_REG_PSI5_1_CHx_SFCR3_SMCL_POS                                  RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_1_CHx_SFCR3_SMCL_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFCR3_TS_CAPT (RW) */
#define RBA_REG_PSI5_1_CHx_SFCR3_TS_CAPT_POS                               RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_1_CHx_SFCR3_TS_CAPT_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFCR3_SLOT_EN (RW) */
#define RBA_REG_PSI5_1_CHx_SFCR3_SLOT_EN_POS                               RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_1_CHx_SFCR3_SLOT_EN_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFCR4_CRCP (RW) */
#define RBA_REG_PSI5_1_CHx_SFCR4_CRCP_POS                                  RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_SFCR4_CRCP_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFCR4_DRL (RW) */
#define RBA_REG_PSI5_1_CHx_SFCR4_DRL_POS                                   RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_1_CHx_SFCR4_DRL_LEN                                   RBA_REG_PSI5_UL(5)

/* RBA_REG_PSI5_1_CHx_SFCR4_SMCL (RW) */
#define RBA_REG_PSI5_1_CHx_SFCR4_SMCL_POS                                  RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_1_CHx_SFCR4_SMCL_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFCR4_TS_CAPT (RW) */
#define RBA_REG_PSI5_1_CHx_SFCR4_TS_CAPT_POS                               RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_1_CHx_SFCR4_TS_CAPT_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFCR4_SLOT_EN (RW) */
#define RBA_REG_PSI5_1_CHx_SFCR4_SLOT_EN_POS                               RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_1_CHx_SFCR4_SLOT_EN_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFCR5_CRCP (RW) */
#define RBA_REG_PSI5_1_CHx_SFCR5_CRCP_POS                                  RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_SFCR5_CRCP_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFCR5_DRL (RW) */
#define RBA_REG_PSI5_1_CHx_SFCR5_DRL_POS                                   RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_1_CHx_SFCR5_DRL_LEN                                   RBA_REG_PSI5_UL(5)

/* RBA_REG_PSI5_1_CHx_SFCR5_SMCL (RW) */
#define RBA_REG_PSI5_1_CHx_SFCR5_SMCL_POS                                  RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_1_CHx_SFCR5_SMCL_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFCR5_TS_CAPT (RW) */
#define RBA_REG_PSI5_1_CHx_SFCR5_TS_CAPT_POS                               RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_1_CHx_SFCR5_TS_CAPT_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFCR5_SLOT_EN (RW) */
#define RBA_REG_PSI5_1_CHx_SFCR5_SLOT_EN_POS                               RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_1_CHx_SFCR5_SLOT_EN_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFCR6_CRCP (RW) */
#define RBA_REG_PSI5_1_CHx_SFCR6_CRCP_POS                                  RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_SFCR6_CRCP_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFCR6_DRL (RW) */
#define RBA_REG_PSI5_1_CHx_SFCR6_DRL_POS                                   RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_1_CHx_SFCR6_DRL_LEN                                   RBA_REG_PSI5_UL(5)

/* RBA_REG_PSI5_1_CHx_SFCR6_SMCL (RW) */
#define RBA_REG_PSI5_1_CHx_SFCR6_SMCL_POS                                  RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_1_CHx_SFCR6_SMCL_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFCR6_TS_CAPT (RW) */
#define RBA_REG_PSI5_1_CHx_SFCR6_TS_CAPT_POS                               RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_1_CHx_SFCR6_TS_CAPT_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_SFCR6_SLOT_EN (RW) */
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

/* RBA_REG_PSI5_1_CHx_SNEBR_SLOT_NO (RW) */
#define RBA_REG_PSI5_1_CHx_SNEBR_SLOT_NO_POS                               RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_1_CHx_SNEBR_SLOT_NO_LEN                               RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_1_CHx_DOBCR_SW_READY (RW) */
#define RBA_REG_PSI5_1_CHx_DOBCR_SW_READY_POS                              RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_DOBCR_SW_READY_LEN                              RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_DOBCR_OP_SEL (RW) */
#define RBA_REG_PSI5_1_CHx_DOBCR_OP_SEL_POS                                RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_1_CHx_DOBCR_OP_SEL_LEN                                RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_DOBCR_SP_PULSE_SEL (RW) */
#define RBA_REG_PSI5_1_CHx_DOBCR_SP_PULSE_SEL_POS                          RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_1_CHx_DOBCR_SP_PULSE_SEL_LEN                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_DOBCR_GTM_TRIG_SEL (RW) */
#define RBA_REG_PSI5_1_CHx_DOBCR_GTM_TRIG_SEL_POS                          RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_1_CHx_DOBCR_GTM_TRIG_SEL_LEN                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_DOBCR_DEFAULT_SYNC (RW) */
#define RBA_REG_PSI5_1_CHx_DOBCR_DEFAULT_SYNC_POS                          RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_1_CHx_DOBCR_DEFAULT_SYNC_LEN                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_DOBCR_CMD_TYPE (RW) */
#define RBA_REG_PSI5_1_CHx_DOBCR_CMD_TYPE_POS                              RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_1_CHx_DOBCR_CMD_TYPE_LEN                              RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_1_CHx_DOBCR_DSR_RST (RW) */
#define RBA_REG_PSI5_1_CHx_DOBCR_DSR_RST_POS                               RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_1_CHx_DOBCR_DSR_RST_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_DOBCR_DBR_RST (RW) */
#define RBA_REG_PSI5_1_CHx_DOBCR_DBR_RST_POS                               RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_1_CHx_DOBCR_DBR_RST_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_DOBCR_DATA_LENGTH (RW) */
#define RBA_REG_PSI5_1_CHx_DOBCR_DATA_LENGTH_POS                           RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_1_CHx_DOBCR_DATA_LENGTH_LEN                           RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_1_CHx_MDDIS_OFF_MDDIS_OFF (RW) */
#define RBA_REG_PSI5_1_CHx_MDDIS_OFF_MDDIS_OFF_POS                         RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_MDDIS_OFF_MDDIS_OFF_LEN                         RBA_REG_PSI5_UL(7)

/* RBA_REG_PSI5_1_CHx_PW0D_PULSE_WIDTH0 (RW) */
#define RBA_REG_PSI5_1_CHx_PW0D_PULSE_WIDTH0_POS                           RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_PW0D_PULSE_WIDTH0_LEN                           RBA_REG_PSI5_UL(7)

/* RBA_REG_PSI5_1_CHx_PW1D_PULSE_WIDTH1 (RW) */
#define RBA_REG_PSI5_1_CHx_PW1D_PULSE_WIDTH1_POS                           RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_PW1D_PULSE_WIDTH1_LEN                           RBA_REG_PSI5_UL(7)

/* RBA_REG_PSI5_1_CHx_CTPR_CTPR (RW) */
#define RBA_REG_PSI5_1_CHx_CTPR_CTPR_POS                                   RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_CTPR_CTPR_LEN                                   RBA_REG_PSI5_UL(16)

/* RBA_REG_PSI5_1_CHx_CIPR_CIPR (RW) */
#define RBA_REG_PSI5_1_CHx_CIPR_CIPR_POS                                   RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_CIPR_CIPR_LEN                                   RBA_REG_PSI5_UL(16)

/* RBA_REG_PSI5_1_CHx_DPRL_DPR (RW) */
#define RBA_REG_PSI5_1_CHx_DPRL_DPR_POS                                    RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_DPRL_DPR_LEN                                    RBA_REG_PSI5_UL(24)

/* RBA_REG_PSI5_1_CHx_DBRL_DBR (RW) */
#define RBA_REG_PSI5_1_CHx_DBRL_DBR_POS                                    RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_DBRL_DBR_LEN                                    RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_1_CHx_DBRH_DBR (RW) */
#define RBA_REG_PSI5_1_CHx_DBRH_DBR_POS                                    RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_DBRH_DBR_LEN                                    RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_1_CHx_DSRL_DSR (RW) */
#define RBA_REG_PSI5_1_CHx_DSRL_DSR_POS                                    RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_DSRL_DSR_LEN                                    RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_1_CHx_DSRH_DSR (RW) */
#define RBA_REG_PSI5_1_CHx_DSRH_DSR_POS                                    RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_1_CHx_DSRH_DSR_LEN                                    RBA_REG_PSI5_UL(32)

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

/* RBA_REG_PSI5_0_CHx_PCCR_FAST_CLR_SMC (RW) */
#define RBA_REG_PSI5_0_CHx_PCCR_FAST_CLR_SMC_POS                           RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_0_CHx_PCCR_FAST_CLR_SMC_LEN                           RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_PCCR_SP_TS_CLK_SEL (RW) */
#define RBA_REG_PSI5_0_CHx_PCCR_SP_TS_CLK_SEL_POS                          RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_0_CHx_PCCR_SP_TS_CLK_SEL_LEN                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_PCCR_DEBUG_FREEZE_CTRL (RW) */
#define RBA_REG_PSI5_0_CHx_PCCR_DEBUG_FREEZE_CTRL_POS                      RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_0_CHx_PCCR_DEBUG_FREEZE_CTRL_LEN                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_PCCR_DEBUG_EN (RW) */
#define RBA_REG_PSI5_0_CHx_PCCR_DEBUG_EN_POS                               RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_0_CHx_PCCR_DEBUG_EN_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_PCCR_GTM_RESET_ASYNC_EN (RW) */
#define RBA_REG_PSI5_0_CHx_PCCR_GTM_RESET_ASYNC_EN_POS                     RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_0_CHx_PCCR_GTM_RESET_ASYNC_EN_LEN                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_PCCR_ERROR_SELECT0 (RW) */
#define RBA_REG_PSI5_0_CHx_PCCR_ERROR_SELECT0_POS                          RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_0_CHx_PCCR_ERROR_SELECT0_LEN                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_PCCR_ERROR_SELECT1 (RW) */
#define RBA_REG_PSI5_0_CHx_PCCR_ERROR_SELECT1_POS                          RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_0_CHx_PCCR_ERROR_SELECT1_LEN                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_PCCR_ERROR_SELECT2 (RW) */
#define RBA_REG_PSI5_0_CHx_PCCR_ERROR_SELECT2_POS                          RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_0_CHx_PCCR_ERROR_SELECT2_LEN                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_PCCR_ERROR_SELECT3 (RW) */
#define RBA_REG_PSI5_0_CHx_PCCR_ERROR_SELECT3_POS                          RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_0_CHx_PCCR_ERROR_SELECT3_LEN                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_PCCR_ERROR_SELECT4 (RW) */
#define RBA_REG_PSI5_0_CHx_PCCR_ERROR_SELECT4_POS                          RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_0_CHx_PCCR_ERROR_SELECT4_LEN                          RBA_REG_PSI5_UL(1)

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

/* RBA_REG_PSI5_0_CHx_DSR_IS_DMA_PM_DS_UF (W1C) */
#define RBA_REG_PSI5_0_CHx_DSR_IS_DMA_PM_DS_UF_POS                         RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_0_CHx_DSR_IS_DMA_PM_DS_UF_LEN                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_DSR_IS_DMA_SFUF (W1C) */
#define RBA_REG_PSI5_0_CHx_DSR_IS_DMA_SFUF_POS                             RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_0_CHx_DSR_IS_DMA_SFUF_LEN                             RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_DSR_IS_DMA_PM_DS_FIFO_FULL (W1C) */
#define RBA_REG_PSI5_0_CHx_DSR_IS_DMA_PM_DS_FIFO_FULL_POS                  RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_0_CHx_DSR_IS_DMA_PM_DS_FIFO_FULL_LEN                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_DSR_IS_DMA_TF_PM_DS (W1C) */
#define RBA_REG_PSI5_0_CHx_DSR_IS_DMA_TF_PM_DS_POS                         RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_0_CHx_DSR_IS_DMA_TF_PM_DS_LEN                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_DSR_IS_DMA_TF_SF (W1C) */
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

/* RBA_REG_PSI5_0_CHx_GISR_IS_NVSM (W1C) */
#define RBA_REG_PSI5_0_CHx_GISR_IS_NVSM_POS                                RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_GISR_IS_NVSM_LEN                                RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_0_CHx_GISR_IS_OWSM (W1C) */
#define RBA_REG_PSI5_0_CHx_GISR_IS_OWSM_POS                                RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_0_CHx_GISR_IS_OWSM_LEN                                RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_0_CHx_GISR_DPR_RDY (W1C) */
#define RBA_REG_PSI5_0_CHx_GISR_DPR_RDY_POS                                RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_0_CHx_GISR_DPR_RDY_LEN                                RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_GISR_DBR_RDY (W1C) */
#define RBA_REG_PSI5_0_CHx_GISR_DBR_RDY_POS                                RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_0_CHx_GISR_DBR_RDY_LEN                                RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_GISR_DSR_RDY (W1C) */
#define RBA_REG_PSI5_0_CHx_GISR_DSR_RDY_POS                                RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_0_CHx_GISR_DSR_RDY_LEN                                RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_GISR_IS_PROW (W1C) */
#define RBA_REG_PSI5_0_CHx_GISR_IS_PROW_POS                                RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_0_CHx_GISR_IS_PROW_LEN                                RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_GISR_IS_BROW (W1C) */
#define RBA_REG_PSI5_0_CHx_GISR_IS_BROW_POS                                RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_0_CHx_GISR_IS_BROW_LEN                                RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_GISR_IS_DSROW (W1C) */
#define RBA_REG_PSI5_0_CHx_GISR_IS_DSROW_POS                               RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_0_CHx_GISR_IS_DSROW_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_GISR_IS_DTS (W1C) */
#define RBA_REG_PSI5_0_CHx_GISR_IS_DTS_POS                                 RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_0_CHx_GISR_IS_DTS_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_GISR_IS_STS (W1C) */
#define RBA_REG_PSI5_0_CHx_GISR_IS_STS_POS                                 RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_0_CHx_GISR_IS_STS_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_GISR_IS_CESM (W1C) */
#define RBA_REG_PSI5_0_CHx_GISR_IS_CESM_POS                                RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_0_CHx_GISR_IS_CESM_LEN                                RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_0_CHx_GISR_IS_DEBUG_FREEZE (RO) */
#define RBA_REG_PSI5_0_CHx_GISR_IS_DEBUG_FREEZE_POS                        RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_0_CHx_GISR_IS_DEBUG_FREEZE_LEN                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_DPMR_PSI5_RXDATA (RO) */
#define RBA_REG_PSI5_0_CHx_DPMR_PSI5_RXDATA_POS                            RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_DPMR_PSI5_RXDATA_LEN                            RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_0_CHx_DSFR_SMC_RXDATA (RO) */
#define RBA_REG_PSI5_0_CHx_DSFR_SMC_RXDATA_POS                             RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_DSFR_SMC_RXDATA_LEN                             RBA_REG_PSI5_UL(32)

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

/* RBA_REG_PSI5_0_CHx_PMRHy_TIMESTAMPVALUE (RW) */
#define RBA_REG_PSI5_0_CHx_PMRHy_TIMESTAMPVALUE_POS                        RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_PMRHy_TIMESTAMPVALUE_LEN                        RBA_REG_PSI5_UL(24)

/* RBA_REG_PSI5_0_CHx_PMRHy_SLOT_COUNTER (RW) */
#define RBA_REG_PSI5_0_CHx_PMRHy_SLOT_COUNTER_POS                          RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_0_CHx_PMRHy_SLOT_COUNTER_LEN                          RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_0_CHx_PMRHy_T (RW) */
#define RBA_REG_PSI5_0_CHx_PMRHy_T_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_0_CHx_PMRHy_T_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_PMRHy_E (RW) */
#define RBA_REG_PSI5_0_CHx_PMRHy_E_POS                                     RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_0_CHx_PMRHy_E_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_PMRHy_EM (RW) */
#define RBA_REG_PSI5_0_CHx_PMRHy_EM_POS                                    RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_0_CHx_PMRHy_EM_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_PMRHy_F (RW) */
#define RBA_REG_PSI5_0_CHx_PMRHy_F_POS                                     RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_0_CHx_PMRHy_F_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_PMRHy_O (RO) */
#define RBA_REG_PSI5_0_CHx_PMRHy_O_POS                                     RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_0_CHx_PMRHy_O_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFR1_DATA (RW) */
#define RBA_REG_PSI5_0_CHx_SFR1_DATA_POS                                   RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_SFR1_DATA_LEN                                   RBA_REG_PSI5_UL(12)

/* RBA_REG_PSI5_0_CHx_SFR1_IDDATA (RW) */
#define RBA_REG_PSI5_0_CHx_SFR1_IDDATA_POS                                 RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_0_CHx_SFR1_IDDATA_LEN                                 RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_0_CHx_SFR1_ID (RW) */
#define RBA_REG_PSI5_0_CHx_SFR1_ID_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_0_CHx_SFR1_ID_LEN                                     RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_0_CHx_SFR1_C (RW) */
#define RBA_REG_PSI5_0_CHx_SFR1_C_POS                                      RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_0_CHx_SFR1_C_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFR1_CRC (RW) */
#define RBA_REG_PSI5_0_CHx_SFR1_CRC_POS                                    RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_0_CHx_SFR1_CRC_LEN                                    RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_0_CHx_SFR1_OW (RO) */
#define RBA_REG_PSI5_0_CHx_SFR1_OW_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_0_CHx_SFR1_OW_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFR1_CER (RW) */
#define RBA_REG_PSI5_0_CHx_SFR1_CER_POS                                    RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_0_CHx_SFR1_CER_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFR1_SLOT_NO (RW) */
#define RBA_REG_PSI5_0_CHx_SFR1_SLOT_NO_POS                                RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_0_CHx_SFR1_SLOT_NO_LEN                                RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_0_CHx_SFR2_DATA (RW) */
#define RBA_REG_PSI5_0_CHx_SFR2_DATA_POS                                   RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_SFR2_DATA_LEN                                   RBA_REG_PSI5_UL(12)

/* RBA_REG_PSI5_0_CHx_SFR2_IDDATA (RW) */
#define RBA_REG_PSI5_0_CHx_SFR2_IDDATA_POS                                 RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_0_CHx_SFR2_IDDATA_LEN                                 RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_0_CHx_SFR2_ID (RW) */
#define RBA_REG_PSI5_0_CHx_SFR2_ID_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_0_CHx_SFR2_ID_LEN                                     RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_0_CHx_SFR2_C (RW) */
#define RBA_REG_PSI5_0_CHx_SFR2_C_POS                                      RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_0_CHx_SFR2_C_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFR2_CRC (RW) */
#define RBA_REG_PSI5_0_CHx_SFR2_CRC_POS                                    RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_0_CHx_SFR2_CRC_LEN                                    RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_0_CHx_SFR2_OW (RO) */
#define RBA_REG_PSI5_0_CHx_SFR2_OW_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_0_CHx_SFR2_OW_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFR2_CER (RW) */
#define RBA_REG_PSI5_0_CHx_SFR2_CER_POS                                    RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_0_CHx_SFR2_CER_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFR2_SLOT_NO (RW) */
#define RBA_REG_PSI5_0_CHx_SFR2_SLOT_NO_POS                                RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_0_CHx_SFR2_SLOT_NO_LEN                                RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_0_CHx_SFR3_DATA (RW) */
#define RBA_REG_PSI5_0_CHx_SFR3_DATA_POS                                   RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_SFR3_DATA_LEN                                   RBA_REG_PSI5_UL(12)

/* RBA_REG_PSI5_0_CHx_SFR3_IDDATA (RW) */
#define RBA_REG_PSI5_0_CHx_SFR3_IDDATA_POS                                 RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_0_CHx_SFR3_IDDATA_LEN                                 RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_0_CHx_SFR3_ID (RW) */
#define RBA_REG_PSI5_0_CHx_SFR3_ID_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_0_CHx_SFR3_ID_LEN                                     RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_0_CHx_SFR3_C (RW) */
#define RBA_REG_PSI5_0_CHx_SFR3_C_POS                                      RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_0_CHx_SFR3_C_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFR3_CRC (RW) */
#define RBA_REG_PSI5_0_CHx_SFR3_CRC_POS                                    RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_0_CHx_SFR3_CRC_LEN                                    RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_0_CHx_SFR3_OW (RO) */
#define RBA_REG_PSI5_0_CHx_SFR3_OW_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_0_CHx_SFR3_OW_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFR3_CER (RW) */
#define RBA_REG_PSI5_0_CHx_SFR3_CER_POS                                    RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_0_CHx_SFR3_CER_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFR3_SLOT_NO (RW) */
#define RBA_REG_PSI5_0_CHx_SFR3_SLOT_NO_POS                                RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_0_CHx_SFR3_SLOT_NO_LEN                                RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_0_CHx_SFR4_DATA (RW) */
#define RBA_REG_PSI5_0_CHx_SFR4_DATA_POS                                   RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_SFR4_DATA_LEN                                   RBA_REG_PSI5_UL(12)

/* RBA_REG_PSI5_0_CHx_SFR4_IDDATA (RW) */
#define RBA_REG_PSI5_0_CHx_SFR4_IDDATA_POS                                 RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_0_CHx_SFR4_IDDATA_LEN                                 RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_0_CHx_SFR4_ID (RW) */
#define RBA_REG_PSI5_0_CHx_SFR4_ID_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_0_CHx_SFR4_ID_LEN                                     RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_0_CHx_SFR4_C (RW) */
#define RBA_REG_PSI5_0_CHx_SFR4_C_POS                                      RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_0_CHx_SFR4_C_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFR4_CRC (RW) */
#define RBA_REG_PSI5_0_CHx_SFR4_CRC_POS                                    RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_0_CHx_SFR4_CRC_LEN                                    RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_0_CHx_SFR4_OW (RO) */
#define RBA_REG_PSI5_0_CHx_SFR4_OW_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_0_CHx_SFR4_OW_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFR4_CER (RW) */
#define RBA_REG_PSI5_0_CHx_SFR4_CER_POS                                    RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_0_CHx_SFR4_CER_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFR4_SLOT_NO (RW) */
#define RBA_REG_PSI5_0_CHx_SFR4_SLOT_NO_POS                                RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_0_CHx_SFR4_SLOT_NO_LEN                                RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_0_CHx_SFR5_DATA (RW) */
#define RBA_REG_PSI5_0_CHx_SFR5_DATA_POS                                   RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_SFR5_DATA_LEN                                   RBA_REG_PSI5_UL(12)

/* RBA_REG_PSI5_0_CHx_SFR5_IDDATA (RW) */
#define RBA_REG_PSI5_0_CHx_SFR5_IDDATA_POS                                 RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_0_CHx_SFR5_IDDATA_LEN                                 RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_0_CHx_SFR5_ID (RW) */
#define RBA_REG_PSI5_0_CHx_SFR5_ID_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_0_CHx_SFR5_ID_LEN                                     RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_0_CHx_SFR5_C (RW) */
#define RBA_REG_PSI5_0_CHx_SFR5_C_POS                                      RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_0_CHx_SFR5_C_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFR5_CRC (RW) */
#define RBA_REG_PSI5_0_CHx_SFR5_CRC_POS                                    RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_0_CHx_SFR5_CRC_LEN                                    RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_0_CHx_SFR5_OW (RO) */
#define RBA_REG_PSI5_0_CHx_SFR5_OW_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_0_CHx_SFR5_OW_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFR5_CER (RW) */
#define RBA_REG_PSI5_0_CHx_SFR5_CER_POS                                    RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_0_CHx_SFR5_CER_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFR5_SLOT_NO (RW) */
#define RBA_REG_PSI5_0_CHx_SFR5_SLOT_NO_POS                                RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_0_CHx_SFR5_SLOT_NO_LEN                                RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_0_CHx_SFR6_DATA (RW) */
#define RBA_REG_PSI5_0_CHx_SFR6_DATA_POS                                   RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_SFR6_DATA_LEN                                   RBA_REG_PSI5_UL(12)

/* RBA_REG_PSI5_0_CHx_SFR6_IDDATA (RW) */
#define RBA_REG_PSI5_0_CHx_SFR6_IDDATA_POS                                 RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_0_CHx_SFR6_IDDATA_LEN                                 RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_0_CHx_SFR6_ID (RW) */
#define RBA_REG_PSI5_0_CHx_SFR6_ID_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_0_CHx_SFR6_ID_LEN                                     RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_0_CHx_SFR6_C (RW) */
#define RBA_REG_PSI5_0_CHx_SFR6_C_POS                                      RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_0_CHx_SFR6_C_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFR6_CRC (RW) */
#define RBA_REG_PSI5_0_CHx_SFR6_CRC_POS                                    RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_0_CHx_SFR6_CRC_LEN                                    RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_0_CHx_SFR6_OW (RO) */
#define RBA_REG_PSI5_0_CHx_SFR6_OW_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_0_CHx_SFR6_OW_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFR6_CER (RW) */
#define RBA_REG_PSI5_0_CHx_SFR6_CER_POS                                    RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_0_CHx_SFR6_CER_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFR6_SLOT_NO (RW) */
#define RBA_REG_PSI5_0_CHx_SFR6_SLOT_NO_POS                                RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_0_CHx_SFR6_SLOT_NO_LEN                                RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_0_CHx_NDSR_NDS (W1C) */
#define RBA_REG_PSI5_0_CHx_NDSR_NDS_POS                                    RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_NDSR_NDS_LEN                                    RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_0_CHx_OWSR_OWS (W1C) */
#define RBA_REG_PSI5_0_CHx_OWSR_OWS_POS                                    RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_OWSR_OWS_LEN                                    RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_0_CHx_EISR_ERROR (W1C) */
#define RBA_REG_PSI5_0_CHx_EISR_ERROR_POS                                  RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_EISR_ERROR_LEN                                  RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_0_CHx_SNDSR_SNDS (WO) */
#define RBA_REG_PSI5_0_CHx_SNDSR_SNDS_POS                                  RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_SNDSR_SNDS_LEN                                  RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_0_CHx_SOWSR_SOWS (WO) */
#define RBA_REG_PSI5_0_CHx_SOWSR_SOWS_POS                                  RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_SOWSR_SOWS_LEN                                  RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_0_CHx_SEISR_SERROR (WO) */
#define RBA_REG_PSI5_0_CHx_SEISR_SERROR_POS                                RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_SEISR_SERROR_LEN                                RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_0_CHx_SSESR_SNVSM (WORZ) */
#define RBA_REG_PSI5_0_CHx_SSESR_SNVSM_POS                                 RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_SSESR_SNVSM_LEN                                 RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_0_CHx_SSESR_SOWSM (WORZ) */
#define RBA_REG_PSI5_0_CHx_SSESR_SOWSM_POS                                 RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_0_CHx_SSESR_SOWSM_LEN                                 RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_0_CHx_SSESR_SCESM (WORZ) */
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

/* RBA_REG_PSI5_0_CHx_SFCR1_CRCP (RW) */
#define RBA_REG_PSI5_0_CHx_SFCR1_CRCP_POS                                  RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_SFCR1_CRCP_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFCR1_DRL (RW) */
#define RBA_REG_PSI5_0_CHx_SFCR1_DRL_POS                                   RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_0_CHx_SFCR1_DRL_LEN                                   RBA_REG_PSI5_UL(5)

/* RBA_REG_PSI5_0_CHx_SFCR1_SMCL (RW) */
#define RBA_REG_PSI5_0_CHx_SFCR1_SMCL_POS                                  RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_0_CHx_SFCR1_SMCL_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFCR1_TS_CAPT (RW) */
#define RBA_REG_PSI5_0_CHx_SFCR1_TS_CAPT_POS                               RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_0_CHx_SFCR1_TS_CAPT_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFCR1_SLOT_EN (RW) */
#define RBA_REG_PSI5_0_CHx_SFCR1_SLOT_EN_POS                               RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_0_CHx_SFCR1_SLOT_EN_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFCR2_CRCP (RW) */
#define RBA_REG_PSI5_0_CHx_SFCR2_CRCP_POS                                  RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_SFCR2_CRCP_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFCR2_DRL (RW) */
#define RBA_REG_PSI5_0_CHx_SFCR2_DRL_POS                                   RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_0_CHx_SFCR2_DRL_LEN                                   RBA_REG_PSI5_UL(5)

/* RBA_REG_PSI5_0_CHx_SFCR2_SMCL (RW) */
#define RBA_REG_PSI5_0_CHx_SFCR2_SMCL_POS                                  RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_0_CHx_SFCR2_SMCL_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFCR2_TS_CAPT (RW) */
#define RBA_REG_PSI5_0_CHx_SFCR2_TS_CAPT_POS                               RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_0_CHx_SFCR2_TS_CAPT_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFCR2_SLOT_EN (RW) */
#define RBA_REG_PSI5_0_CHx_SFCR2_SLOT_EN_POS                               RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_0_CHx_SFCR2_SLOT_EN_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFCR3_CRCP (RW) */
#define RBA_REG_PSI5_0_CHx_SFCR3_CRCP_POS                                  RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_SFCR3_CRCP_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFCR3_DRL (RW) */
#define RBA_REG_PSI5_0_CHx_SFCR3_DRL_POS                                   RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_0_CHx_SFCR3_DRL_LEN                                   RBA_REG_PSI5_UL(5)

/* RBA_REG_PSI5_0_CHx_SFCR3_SMCL (RW) */
#define RBA_REG_PSI5_0_CHx_SFCR3_SMCL_POS                                  RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_0_CHx_SFCR3_SMCL_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFCR3_TS_CAPT (RW) */
#define RBA_REG_PSI5_0_CHx_SFCR3_TS_CAPT_POS                               RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_0_CHx_SFCR3_TS_CAPT_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFCR3_SLOT_EN (RW) */
#define RBA_REG_PSI5_0_CHx_SFCR3_SLOT_EN_POS                               RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_0_CHx_SFCR3_SLOT_EN_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFCR4_CRCP (RW) */
#define RBA_REG_PSI5_0_CHx_SFCR4_CRCP_POS                                  RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_SFCR4_CRCP_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFCR4_DRL (RW) */
#define RBA_REG_PSI5_0_CHx_SFCR4_DRL_POS                                   RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_0_CHx_SFCR4_DRL_LEN                                   RBA_REG_PSI5_UL(5)

/* RBA_REG_PSI5_0_CHx_SFCR4_SMCL (RW) */
#define RBA_REG_PSI5_0_CHx_SFCR4_SMCL_POS                                  RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_0_CHx_SFCR4_SMCL_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFCR4_TS_CAPT (RW) */
#define RBA_REG_PSI5_0_CHx_SFCR4_TS_CAPT_POS                               RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_0_CHx_SFCR4_TS_CAPT_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFCR4_SLOT_EN (RW) */
#define RBA_REG_PSI5_0_CHx_SFCR4_SLOT_EN_POS                               RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_0_CHx_SFCR4_SLOT_EN_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFCR5_CRCP (RW) */
#define RBA_REG_PSI5_0_CHx_SFCR5_CRCP_POS                                  RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_SFCR5_CRCP_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFCR5_DRL (RW) */
#define RBA_REG_PSI5_0_CHx_SFCR5_DRL_POS                                   RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_0_CHx_SFCR5_DRL_LEN                                   RBA_REG_PSI5_UL(5)

/* RBA_REG_PSI5_0_CHx_SFCR5_SMCL (RW) */
#define RBA_REG_PSI5_0_CHx_SFCR5_SMCL_POS                                  RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_0_CHx_SFCR5_SMCL_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFCR5_TS_CAPT (RW) */
#define RBA_REG_PSI5_0_CHx_SFCR5_TS_CAPT_POS                               RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_0_CHx_SFCR5_TS_CAPT_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFCR5_SLOT_EN (RW) */
#define RBA_REG_PSI5_0_CHx_SFCR5_SLOT_EN_POS                               RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_0_CHx_SFCR5_SLOT_EN_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFCR6_CRCP (RW) */
#define RBA_REG_PSI5_0_CHx_SFCR6_CRCP_POS                                  RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_SFCR6_CRCP_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFCR6_DRL (RW) */
#define RBA_REG_PSI5_0_CHx_SFCR6_DRL_POS                                   RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_0_CHx_SFCR6_DRL_LEN                                   RBA_REG_PSI5_UL(5)

/* RBA_REG_PSI5_0_CHx_SFCR6_SMCL (RW) */
#define RBA_REG_PSI5_0_CHx_SFCR6_SMCL_POS                                  RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_0_CHx_SFCR6_SMCL_LEN                                  RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFCR6_TS_CAPT (RW) */
#define RBA_REG_PSI5_0_CHx_SFCR6_TS_CAPT_POS                               RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_0_CHx_SFCR6_TS_CAPT_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_SFCR6_SLOT_EN (RW) */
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

/* RBA_REG_PSI5_0_CHx_SNEBR_SLOT_NO (RW) */
#define RBA_REG_PSI5_0_CHx_SNEBR_SLOT_NO_POS                               RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_0_CHx_SNEBR_SLOT_NO_LEN                               RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_0_CHx_DOBCR_SW_READY (RW) */
#define RBA_REG_PSI5_0_CHx_DOBCR_SW_READY_POS                              RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_DOBCR_SW_READY_LEN                              RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_DOBCR_OP_SEL (RW) */
#define RBA_REG_PSI5_0_CHx_DOBCR_OP_SEL_POS                                RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_0_CHx_DOBCR_OP_SEL_LEN                                RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_DOBCR_SP_PULSE_SEL (RW) */
#define RBA_REG_PSI5_0_CHx_DOBCR_SP_PULSE_SEL_POS                          RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_0_CHx_DOBCR_SP_PULSE_SEL_LEN                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_DOBCR_GTM_TRIG_SEL (RW) */
#define RBA_REG_PSI5_0_CHx_DOBCR_GTM_TRIG_SEL_POS                          RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_0_CHx_DOBCR_GTM_TRIG_SEL_LEN                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_DOBCR_DEFAULT_SYNC (RW) */
#define RBA_REG_PSI5_0_CHx_DOBCR_DEFAULT_SYNC_POS                          RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_0_CHx_DOBCR_DEFAULT_SYNC_LEN                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_DOBCR_CMD_TYPE (RW) */
#define RBA_REG_PSI5_0_CHx_DOBCR_CMD_TYPE_POS                              RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_0_CHx_DOBCR_CMD_TYPE_LEN                              RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_0_CHx_DOBCR_DSR_RST (RW) */
#define RBA_REG_PSI5_0_CHx_DOBCR_DSR_RST_POS                               RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_0_CHx_DOBCR_DSR_RST_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_DOBCR_DBR_RST (RW) */
#define RBA_REG_PSI5_0_CHx_DOBCR_DBR_RST_POS                               RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_0_CHx_DOBCR_DBR_RST_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_DOBCR_DATA_LENGTH (RW) */
#define RBA_REG_PSI5_0_CHx_DOBCR_DATA_LENGTH_POS                           RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_0_CHx_DOBCR_DATA_LENGTH_LEN                           RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_0_CHx_MDDIS_OFF_MDDIS_OFF (RW) */
#define RBA_REG_PSI5_0_CHx_MDDIS_OFF_MDDIS_OFF_POS                         RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_MDDIS_OFF_MDDIS_OFF_LEN                         RBA_REG_PSI5_UL(7)

/* RBA_REG_PSI5_0_CHx_PW0D_PULSE_WIDTH0 (RW) */
#define RBA_REG_PSI5_0_CHx_PW0D_PULSE_WIDTH0_POS                           RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_PW0D_PULSE_WIDTH0_LEN                           RBA_REG_PSI5_UL(7)

/* RBA_REG_PSI5_0_CHx_PW1D_PULSE_WIDTH1 (RW) */
#define RBA_REG_PSI5_0_CHx_PW1D_PULSE_WIDTH1_POS                           RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_PW1D_PULSE_WIDTH1_LEN                           RBA_REG_PSI5_UL(7)

/* RBA_REG_PSI5_0_CHx_CTPR_CTPR (RW) */
#define RBA_REG_PSI5_0_CHx_CTPR_CTPR_POS                                   RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_CTPR_CTPR_LEN                                   RBA_REG_PSI5_UL(16)

/* RBA_REG_PSI5_0_CHx_CIPR_CIPR (RW) */
#define RBA_REG_PSI5_0_CHx_CIPR_CIPR_POS                                   RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_CIPR_CIPR_LEN                                   RBA_REG_PSI5_UL(16)

/* RBA_REG_PSI5_0_CHx_DPRL_DPR (RW) */
#define RBA_REG_PSI5_0_CHx_DPRL_DPR_POS                                    RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_DPRL_DPR_LEN                                    RBA_REG_PSI5_UL(24)

/* RBA_REG_PSI5_0_CHx_DBRL_DBR (RW) */
#define RBA_REG_PSI5_0_CHx_DBRL_DBR_POS                                    RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_DBRL_DBR_LEN                                    RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_0_CHx_DBRH_DBR (RW) */
#define RBA_REG_PSI5_0_CHx_DBRH_DBR_POS                                    RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_DBRH_DBR_LEN                                    RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_0_CHx_DSRL_DSR (RW) */
#define RBA_REG_PSI5_0_CHx_DSRL_DSR_POS                                    RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_DSRL_DSR_LEN                                    RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_0_CHx_DSRH_DSR (RW) */
#define RBA_REG_PSI5_0_CHx_DSRH_DSR_POS                                    RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_0_CHx_DSRH_DSR_LEN                                    RBA_REG_PSI5_UL(32)

/* Compatibility macros */

/* RBA_REG_PSI5_CHx_GISR_IS_DB_FR (RO) */
#define RBA_REG_PSI5_CHx_GISR_IS_DB_FR_POS                                 RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_CHx_GISR_IS_DB_FR_LEN                                 RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_0_CHx_GISR_IS_DB_FR (RO) */
#define RBA_REG_PSI5_0_CHx_GISR_IS_DB_FR_POS                               RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_0_CHx_GISR_IS_DB_FR_LEN                               RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_1_CHx_GISR_IS_DB_FR (RO) */
#define RBA_REG_PSI5_1_CHx_GISR_IS_DB_FR_POS                               RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_1_CHx_GISR_IS_DB_FR_LEN                               RBA_REG_PSI5_UL(1)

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
