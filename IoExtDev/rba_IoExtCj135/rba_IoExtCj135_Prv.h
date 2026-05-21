/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
 *************************************************************************
 *    Administrative Information (automatically filled in by eASEE)      *
 *************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 *************************************************************************
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *
 *************************************************************************
</RBHead>*/

/*!
 * \rba_comp rba_IoExtCj135
 *  @{
 */

#ifndef RBA_IOEXTCJ135_PRV_H
#define RBA_IOEXTCJ135_PRV_H

#include "rba_IoExtCj135_Cfg.h"

#if (RBA_IOEXTCJ135_MAX_NUM_DEV > 0)

/* include heater power stage diagnostic function header */
#include "rba_IoExtCj135_HtrStgDiag.h"

#if (RBA_IOEXTCJ135_CFG_DEV_ERROR_DETECT == STD_ON)

# include "Det.h"
# if (!defined(DET_AR_RELEASE_MAJOR_VERSION) ||                                  \
      (DET_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTCJ135_AR_RELEASE_MAJOR_VERSION))
#  error "AUTOSAR major version undefined or mismatched"
# endif
# if (!defined(DET_AR_RELEASE_MINOR_VERSION) ||                                  \
      (DET_AR_RELEASE_MINOR_VERSION != RBA_IOEXTCJ135_AR_RELEASE_MINOR_VERSION))
#  error "AUTOSAR minor version undefined or mismatched"
# endif

#endif

#include "rba_IoMcuDio.h"

#if (   (!defined(RBA_IOMCUDIO_AR_RELEASE_MAJOR_VERSION))                                       \
     || (RBA_IOMCUDIO_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTCJ135_AR_RELEASE_MAJOR_VERSION)      \
    )
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (   (!defined(RBA_IOMCUDIO_AR_RELEASE_MINOR_VERSION))                                       \
     || (RBA_IOMCUDIO_AR_RELEASE_MINOR_VERSION != RBA_IOEXTCJ135_AR_RELEASE_MINOR_VERSION)      \
    )
# error "AUTOSAR minor version undefined or mismatched"
#endif

#include "Mfx.h"

#if (   (!defined(MFX_AR_RELEASE_MAJOR_VERSION))                                                \
     || (MFX_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTCJ135_AR_RELEASE_MAJOR_VERSION)               \
    )
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (   (!defined(MFX_AR_RELEASE_MINOR_VERSION))                                                \
     || (MFX_AR_RELEASE_MINOR_VERSION != RBA_IOEXTCJ135_AR_RELEASE_MINOR_VERSION)               \
    )
# error "AUTOSAR minor version undefined or mismatched"
#endif

#include "Efx.h"

#if (   (!defined(EFX_AR_RELEASE_MAJOR_VERSION))                                                \
     || (EFX_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTCJ135_AR_RELEASE_MAJOR_VERSION)               \
    )
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (   (!defined(EFX_AR_RELEASE_MINOR_VERSION))                                                \
     || (EFX_AR_RELEASE_MINOR_VERSION != RBA_IOEXTCJ135_AR_RELEASE_MINOR_VERSION)               \
    )
# error "AUTOSAR minor version undefined or mismatched"
#endif

/*
 **************************************************************************************************************************
 * DET entry error information
 **************************************************************************************************************************
 */
#if (RBA_IOEXTCJ135_CFG_DEV_ERROR_DETECT == STD_ON)

/* ID for Post Build Init */
# define RBA_IOEXTCJ135_APP_ID_INIT                      (uint8) 0x01 /* (01) ID of the rba_IoExtCj135_Init API */
/* ID ini function */
# define RBA_IOEXTCJ135_APP_ID_INI                       (uint8) 0x02 /* (02) ID of the rba_IoExtCj135_Ini */
/* ID Group IDs for IRQ Monitoring functions */
# define RBA_IOEXTCJ135_APP_ID_IRQMON                    (uint8) 0x03 /* (03) ID of the IRQ monitoring functions function */
/* ID for Diag functions */
# define RBA_IOEXTCJ135_APP_ID_DIAG                      (uint8) 0x04 /* (04) ID of the rba_IoExtCj135_Diag functions */
/* ID for RegBank functions */
# define RBA_IOEXTCJ135_APP_ID_REGBNK                    (uint8) 0x05 /* (05) ID of the rba_IoExtCj135_RegBnk functions */
/* ID for RamBank functions */
# define RBA_IOEXTCJ135_APP_ID_RAMBNK                    (uint8) 0x06 /* (06) ID of the rba_IoExtCj135_RamBnk functions */
/* ID for RamFail function */
# define RBA_IOEXTCJ135_APP_ID_RAMFAIL                   (uint8) 0x07 /* (07) ID of the rba_IoExtCj135_RamFail function */
/* ID for Ram Search function */
# define RBA_IOEXTCJ135_APP_ID_RAMFAILPOS                (uint8) 0x08 /* (08) ID of the rba_IoExtCj135_RamSearch function */
/* ID for soft reset function */
# define RBA_IOEXTCJ135_APP_ID_SOFTRESET                 (uint8) 0x09 /* (09) ID of the rba_IoExtCj135_SoftReset function */

/* ID Group IDs for Service API functions */
# define RBA_IOEXTCJ135_APP_ID_GET_VERSION_INFO          (uint8) 0x0A /* (10) Service ID of the rba_IoExtCj135_GetVersionInfo API */
# define RBA_IOEXTCJ135_APP_ID_GET_REV                   (uint8) 0x0B /* (11) Service ID of rba_IoExtCj135_GetRev API */
# define RBA_IOEXTCJ135_APP_ID_GET_ERRSTAT_INFO          (uint8) 0x0C /* (12) Service ID of rba_IoExtCj135_GetErrStat_Info API */
# define RBA_IOEXTCJ135_APP_ID_GET_REGVAL                (uint8) 0x0D /* (13) Service ID of rba_IoExtCj135_Get_RegVal API */
# define RBA_IOEXTCJ135_APP_ID_GET_RAMMEAS               (uint8) 0x0E /* (14) Service ID of rba_IoExtCj135_Get_RamMeas API */
# define RBA_IOEXTCJ135_APP_ID_SET                       (uint8) 0x0F /* (15) Service ID of rba_IoExtCj135_Set API */
# define RBA_IOEXTCJ135_APP_ID_SET_HTRDTY                (uint8) 0x10 /* (16) Service ID of rba_IoExtCj135_SetHtrDty API */

/* ID Group IDs for Call Back functions */
# define RBA_IOEXTCJ135_APP_ID_CALLBACK_GETDIAGINFO      (uint8) 0x14 /* (20) ID of the rba_IoExtCj135_GetDiagInfo function */
# define RBA_IOEXTCJ135_APP_ID_CALLBACK_TSTIMPDIAG       (uint8) 0x15 /* (21) ID of the rba_IoExtCj135_TstImpDiag function */

/* ID Group IDs for KeepAlive Call Back functions */
# define RBA_IOEXTCJ135_APP_ID_CALLBACK_KEEPALIVE_INI    (uint8) 0x16 /* (22) ID of the rba_IoExtCj135_KeepAliveErrorIni function */
# define RBA_IOEXTCJ135_APP_ID_CALLBACK_KEEPALIVE_RUN    (uint8) 0x17 /* (23) ID of the rba_IoExtCj135_KeepAliveErrorRun function */

/* ID Group IDs for Driver Internal functions */
# define RBA_IOEXTCJ135_APP_ID_CJ135_DRIVER              (uint8) 0xFF /* (255) ID of the rba_IoExtCj135 internal functions */
/*
 **************************************************************************************************************************
 * The Error code is built from the defined value here and the device index is added.
 * Therefore there needs to be a gap between the different Error types.
 * For display (Simulated IO) the numbers first digit (0-9) is used for device index, the
 * Next digits are used for the Error code. There are only 4 devices (0-3) at this time but the numbers have been reserved
 * for the device index 0-9 already.
 **************************************************************************************************************************
 */
/* Error codes INIT */
# define RBA_IOEXTCJ135_E_REINIT                         (uint8) 0x28 /* 40 multiple call of post build init failure */
/* Error codes INI */
# define RBA_IOEXTCJ135_E_DEVICE_NOT_SUPPORTED           (uint8) 0x00 /* 00 - 03 (04 - 09 reserved) not supported ASIC step detected */
/* Error codes Driver Internal */
# define RBA_IOEXTCJ135_E_DEFAULT_PATH_INI               (uint8) 0x0A /* 10 - 13 (14 - 19 reserved) Default path reached in rba_IoExtCj135_Spi_Ini */
/* Error codes Driver Internal */
# define RBA_IOEXTCJ135_E_DEFAULT_PATH_SET_RAMBANK       (uint8) 0x0A /* 10 - 13 (14 - 19 reserved) Default path reached in rba_IoExtCj135_Set_RamBank */
/* Error codes Driver Internal */
# define RBA_IOEXTCJ135_E_DEFAULT_PATH_EVAL_IDLE         (uint8) 0x14 /* 20 - 23 (24 - 29 reserved) Default path reached in Set (sync function) (ctrl) */
/* Error codes Driver Internal */
# define RBA_IOEXTCJ135_E_DEFAULT_PATH_REG_BNK_EVAL      (uint8) 0x1E /* 30 - 33 (34 - 39 reserved) Default path reached in Eval Idle (ctrl) */
/* Error codes Driver Internal */
# define RBA_IOEXTCJ135_E_DEFAULT_PATH_RAM_READ          (uint8) 0x28 /* 40 - 43 (44 - 49 reserved) Default path reached in Eval Reg Bank (ctrl) */
/* Error codes Parameter */
# define RBA_IOEXTCJ135_E_PARAM_NULL                     (uint8) 0x14 /* 20 - 23 (24 - 29 reserved) Parameter error: null pointer */
# define RBA_IOEXTCJ135_E_PARAM_RANGE                    (uint8) 0x1E /* 30 - 33 (34 - 39 reserved) Parameter error: out of range */
# define RBA_IOEXTCJ135_E_PARAM_SIGNAL                   (uint8) 0x28 /* 40 - 43 (44 - 49 reserved) Parameter error: invalid signal ID (out of range) */
# define RBA_IOEXTCJ135_E_INIT_FAILED                    (uint8) 0x32 /* 50 - 53 (54 - 59 reserved) Parameter INIT failed for the selected Device */
/* Error codes Set Interface */
# define RBA_IOEXTCJ135_E_BUSY                           (uint8) 0x32 /* 50 - 53 (54 - 59 reserved) Set function busy (Take Data already set) */
# define RBA_IOEXTCJ135_E_NOT_READY                      (uint8) 0x3C /* 60 - 63 (64 - 69 reserved) Set function not ready */
# define RBA_IOEXTCJ135_E_MODE                           (uint8) 0x46 /* 70 - 73 (74 - 79 reserved) Set function mode failure */
# define RBA_IOEXTCJ135_E_WRONG_MODE                     (uint8) 0x50 /* 80 - 83 (84 - 89 reserved) Set function wrong Mode request */
# define RBA_IOEXTCJ135_E_REJECTED                       (uint8) 0x5A /* 90 - 93 (94 - 99 reserved) Set function request rejected */
/* Error codes IRQ monitoring (not chip index dependent) */
# define RBA_IOEXTCJ135_E_MISSING                        (uint8) 0x32 /* (50) IRQ Monitoring error: IRQ Missing */
# define RBA_IOEXTCJ135_E_FAST                           (uint8) 0x33 /* (51) IRQ Monitoring error: IRQ Frequency to fast */
# define RBA_IOEXTCJ135_E_SLOW                           (uint8) 0x34 /* (52) IRQ Monitoring error: IRQ Frequency to slow  */
/* Error codes Bank switch monitoring */
# define RBA_IOEXTCJ135_E_BNKSWT                         (uint8) 0x3C /* 60 - 63 (64 - 69 reserved) Bank switch monitoring error */
/* Error codes Chip monitoring */
# define RBA_IOEXTCJ135_E_REG_MODE_FAIL                  (uint8) 0x46 /* 70 - 73 (74 - 79 reserved) Chip Monitoring error: Diag Register Mode Failure indicated */
# define RBA_IOEXTCJ135_E_DSP_MODE_FAIL                  (uint8) 0x50 /* 80 - 83 (84 - 89 reserved) Chip Monitoring error: DSP Mode Failure indicated */
# define RBA_IOEXTCJ135_E_ACT_MODE_FAIL                  (uint8) 0xAA /* 170 - 173 (174 - 179 reserved) Chip Monitoring error: Mode has changed during SPI transmission */
/* Error codes SPI */
# define RBA_IOEXTCJ135_E_SPI_TRANSMIT                   (uint8) 0x64 /* 100 - 103 (104 - 109 reserved) SPI Spi_RbTransmit failure */
# define RBA_IOEXTCJ135_E_SPI_CHECKBYTE                  (uint8) 0x96 /* 150 - 153 (154 - 159 reserved) SPI check byte failure */
# define RBA_IOEXTCJ135_E_SPI_CHECKPARITY                (uint8) 0xAA /* 170 - 173 (174 - 179 reserved) SPI received value has a PARITY failure */
# define RBA_IOEXTCJ135_E_SPI_SEQUENCERESULT             (uint8) 0xC8 /* 200 - 203 (204 - 209 reserved) SPI Spi_GetSequenceResult failure */

# define RBA_IOEXTCJ135_DET_REPORTERROR(rba_IoExtCj135_AppId, rba_IoExtCj135_ErrId, rba_IoExtCj135_idxDev_u8)            \
                           (void) Det_ReportError(  (uint16) (RBA_IOEXTCJ135_MODULE_ID)                                  \
                                                  , (uint8)  (RBA_IOEXTCJ135_INSTANCE_ID)                                \
                                                  , (uint8)  (rba_IoExtCj135_AppId)                                      \
                                                  , (uint8)  ((  (rba_IoExtCj135_ErrId)                                  \
                                                               + (Mfx_Limit_u8((uint8)(rba_IoExtCj135_idxDev_u8),0,9)))) \
                                                 );
# define RBA_IOEXTCJ135_CFG_DEBUG

#else
# define RBA_IOEXTCJ135_DET_REPORTERROR(rba_IoExtCj135_AppId, rba_IoExtCj135_ErrId, rba_IoExtCj135_idxDev_u8)
#endif
/*
 **************************************************************************************************************************
 * End of DET entry error information
 **************************************************************************************************************************
 */

/* defines for data bank handling */
#define RBA_IOEXTCJ135_EVAL_BUF                     0u
#define RBA_IOEXTCJ135_AVL_BUF                      1u
#define RBA_IOEXTCJ135_ACT_BUF                      2u

#define RBA_IOEXTCJ135_HIGHBYTE                     0u
#define RBA_IOEXTCJ135_LOWBYTE                      1u

#define rba_IoExtCj135_ClrBit_u8(bvar,bits)         (bvar) &= (uint8) (~((uint8) (bits)))
#define rba_IoExtCj135_ClrBit_u16(bvar,bits)        (bvar) &= (uint16)(~((uint16)(bits)))
#define rba_IoExtCj135_ClrBit_u32(bvar,bits)        (bvar) &= (uint32)(~((uint32)(bits)))

#define rba_IoExtCj135_SetBit_u8(bvar,bits)         (bvar) |= (uint8) (bits)
#define rba_IoExtCj135_SetBit_u16(bvar,bits)        (bvar) |= (uint16)(bits)
#define rba_IoExtCj135_SetBit_u32(bvar,bits)        (bvar) |= (uint32)(bits)

#define rba_IoExtCj135_GetBit_u8(bvar,bits)         (((uint8)(bvar))  & ((uint8) (bits)))
#define rba_IoExtCj135_GetBit_u16(bvar,bits)        (((uint16)(bvar)) & ((uint16)(bits)))
#define rba_IoExtCj135_GetBit_u32(bvar,bits)        (((uint32)(bvar)) & ((uint32)(bits)))

#define rba_IoExtCj135_GetBitWc_u8(bvar,bits,cast)  (cast)(((uint8)(bvar))  & ((uint8) (bits)))
#define rba_IoExtCj135_GetBitWc_u16(bvar,bits,cast) (cast)(((uint16)(bvar)) & ((uint16)(bits)))
#define rba_IoExtCj135_GetBitWc_u32(bvar,bits,cast) (cast)(((uint32)(bvar)) & ((uint32)(bits)))

#define rba_IoExtCj135_TstBitSet_u8(bvar,bits)      ((uint8)0  != (((uint8)(bvar))  & ((uint8) (bits))))
#define rba_IoExtCj135_TstBitClr_u8(bvar,bits)      ((uint8)0  == (((uint8)(bvar))  & ((uint8) (bits))))
#define rba_IoExtCj135_TstBitSet_u16(bvar,bits)     ((uint16)0 != (((uint16)(bvar)) & ((uint16)(bits))))
#define rba_IoExtCj135_TstBitClr_u16(bvar,bits)     ((uint16)0 == (((uint16)(bvar)) & ((uint16)(bits))))
#define rba_IoExtCj135_TstBitSet_u32(bvar,bits)     ((uint32)0 != (((uint32)(bvar)) & ((uint32)(bits))))
#define rba_IoExtCj135_TstBitClr_u32(bvar,bits)     ((uint32)0 == (((uint32)(bvar)) & ((uint32)(bits))))

#define rba_IoExtCj135_MskMatch_u8(bvar,mask)       (((uint8)(mask))  == (((uint8)(bvar))  & ((uint8) (mask))))
#define rba_IoExtCj135_MskMatch_u16(bvar,mask)      (((uint16)(mask)) == (((uint16)(bvar)) & ((uint16)(mask))))
#define rba_IoExtCj135_MskMatch_u32(bvar,mask)      (((uint32)(mask)) == (((uint32)(bvar)) & ((uint32)(mask))))

#define rba_IoExtCj135_MskNoMatch_u8(bvar,mask)     (((uint8)(mask))  != (((uint8)(bvar))  & ((uint8) (mask))))
#define rba_IoExtCj135_MskNoMatch_u16(bvar,mask)    (((uint16)(mask)) != (((uint16)(bvar)) & ((uint16)(mask))))
#define rba_IoExtCj135_MskNoMatch_u32(bvar,mask)    (((uint32)(mask)) != (((uint32)(bvar)) & ((uint32)(mask))))

/* evaluate check byte */
#define rba_IoExtCj135_TstCheckByte(bvar)           (   ((bvar)& RBA_IOEXTCJ135_CHECK_BYTE_MSK)                      \
                                                     == (RBA_IOEXTCJ135_CHECK_BYTE_VAL))
/* read mode */
#define rba_IoExtCj135_GetMode(bvar)                (rba_IoExtCj135_Mode_ten)(   ((bvar) & RBA_IOEXTCJ135_MODE_MSK)  \
                                                                              >> (RBA_IOEXTCJ135_MODE_REG_POS))

/*********************************************************************************************************************/
/* bank macros                                                                                                       */
/*********************************************************************************************************************/

/* read evaluated buffer index */
#define rba_IoExtCj135_GetEvalBuf(buf,idx) (uint8)( (buf)[(idx)][RBA_IOEXTCJ135_EVAL_BUF].buf_u8 )
/* read RX buffer index */
#define rba_IoExtCj135_GetActBuf(buf,idx)  (uint8)( (buf)[(idx)][RBA_IOEXTCJ135_ACT_BUF].buf_u8  )
/* read new buffer index */
#define rba_IoExtCj135_GetAvlBuf(buf,idx)  (uint8)( (buf)[(idx)][RBA_IOEXTCJ135_AVL_BUF].buf_u8  )

/* copy new buffer information to evaluated buffer information */
#define rba_IoExtCj135_SetEvalBuf(buf,idx) ( (buf)[(idx)][RBA_IOEXTCJ135_EVAL_BUF].buf_u8                             \
                                            =(buf)[(idx)][RBA_IOEXTCJ135_AVL_BUF].buf_u8                              \
                                           )

/* copy act buffer information to new buffer information */
#define rba_IoExtCj135_SetAvlBuf(buf,idx)  ( (buf)[(idx)][RBA_IOEXTCJ135_AVL_BUF].buf_u8                              \
                                            =(buf)[(idx)][RBA_IOEXTCJ135_ACT_BUF].buf_u8                              \
                                           )
/* set the next buffer */
#define rba_IoExtCj135_SetActBuf(buf,idx)  ( (buf)[(idx)][RBA_IOEXTCJ135_ACT_BUF].buf_u8                              \
                                            =(((uint8)rba_IoExtCj135_GetActBuf((buf),(idx))+1)%RBA_IOEXTCJ135_NUMBUF )\
                                           )

/*********************************************************************************************************************/
/* BA/CA Step switch macro                                                                                           */
/*********************************************************************************************************************/

/* Identifier at the ID register of supported device                                                                 */
#define RBA_IOEXTCJ135_CJ135_DEVICE_ID               0x69u
#define RBA_IOEXTCJ135_CJ136_DEVICE_ID               0x7Fu

/* Identifier at the Rev register of supported device                                                                */
#define RBA_IOEXTCJ135_CJ135_BA_REV                  0x02u
#define RBA_IOEXTCJ135_CJ135_CA_REV                  0x03u
#define RBA_IOEXTCJ135_CJ135_DA_REV                  0x04u
#define RBA_IOEXTCJ135_CJ135_EA_REV                  0x05u
#define RBA_IOEXTCJ135_CJ136_REV                     0x00u

/* Identifier at the HW-Rev register of supported device                                                             */
#define RBA_IOEXTCJ135_CJ135_BA_HWREV                0x00u
#define RBA_IOEXTCJ135_CJ135_CA_HWREV                0x00u
#define RBA_IOEXTCJ135_CJ135_DA_HWREV                0x00u
#define RBA_IOEXTCJ135_CJ135_EA_HWREV                0x00u
#define RBA_IOEXTCJ135_CJ136_HWREV                   0x01u

#define rba_IoExtCj135_IsCAStep(idx)       ( rba_IoExtCj135_ChipStep_aen[(idx)] > RBA_IOEXTCJ135_CJ135_BA_E )

#define rba_IoExtCj135_IsBAStep(idx)       ( rba_IoExtCj135_ChipStep_aen[(idx)] == RBA_IOEXTCJ135_CJ135_BA_E )

/*********************************************************************************************************************/
/* Virtual Register macros                                                                                           */
/*********************************************************************************************************************/

/* This macro checks if a sec bit is set in virtual register */
#define rba_IoExtCj135_Vreg_IsSet(idx,buf,msk) (rba_IoExtCj135_MskMatch_u16(rba_IoExtCj135_DspMirror_aun[(idx)][(buf)].reg_st.virtual_u16,(msk)))

/*********************************************************************************************************************/
/* Defines for Peripheral monitoring function                                                                        */
/*********************************************************************************************************************/

#define RBA_IOEXTCJ135_COM_ERRCTR_LIMIT              10u   /* Debounce counter for communication error               */
#define RBA_IOEXTCJ135_CHIPSTAT_POWRST_MSK           0x10  /* Bit position of POWRST                                 */
#define RBA_IOEXTCJ135_CHIPSTAT_POWRST_VAL           0x10  /* Value of POWRST bit when there is a power on reset.    */

/*********************************************************************************************************************/
/* Defines for heater PWM function                                                                                   */
/*********************************************************************************************************************/

/* number of table entries for shift table */
#define RBA_IOEXTCJ135_HTRTBL_SIZE_SWTON_BA          6u

/* number of table entries for shift table */
#define RBA_IOEXTCJ135_HTRTBL_SIZE_SWTON_RCOFF_BA    4u

/* number of table entries for shift table */
#define RBA_IOEXTCJ135_HTRTBL_SIZE_SWTON_CA          8u

/* number of table entries for shift table */
#define RBA_IOEXTCJ135_HTRTBL_SIZE_SWTON_RCOFF_CA    6u

/* number of table entries for shift table */
#define RBA_IOEXTCJ135_HTRTBL_SIZE_WARMUP            30u

/* number of table entries for shift table */
#define RBA_IOEXTCJ135_HTRTBL_SIZE_NORM1             30u

/* number of table entries for shift table */
#define RBA_IOEXTCJ135_HTRTBL_SIZE_NORM2             8u

/* number of table entries for shift table */
#define RBA_IOEXTCJ135_HTRTBL_SIZE_NORM3             24u

/* Shift value in case of Switch on mode selected */
#define RBA_IOEXTCJ135_10_DLY_US                     10u

/* Shift value in case of other active modes selected */
#define RBA_IOEXTCJ135_268_DLY_US                    268u

/* default time in us for heater period and interrupt time of CJ135 */
#define RBA_IOEXTCJ135_IRQDIST_US                    9990u

/* default time in us for heater period in internal sync mode */
#define RBA_IOEXTCJ135_GTM_SYNCINT_PER_US            10000u

/* Bit value for 100 percent duty cycle conversion  */
#define RBA_IOEXTCJ135_100PERC                       0x7FFFu

/*********************************************************************************************************************/
/* Defines for IRQ function monitoring                                                                               */
/*********************************************************************************************************************/

/* maximum number of IRQ missing before a failure is detected  */
#define RBA_IOEXTCJ135_MAXNUM_IRQ_MISSED             5u
#define RBA_IOEXTCJ135_MAXNUM_INT_IRQ_MISSED         3u

/*********************************************************************************************************************/
/* Defines for re-transmit state                                                                                     */
/*********************************************************************************************************************/

/* maximum number of retransmit trials */
#define RBA_IOEXTCJ135_MAXNUM_RETX                  100u

/*********************************************************************************************************************/
/* Defines for modes of RBA_IOEXTCJ135 prototype test board V3                                                       */
/* - used by Lsm_Set when only a part of a register should be changed                                                */
/*   (e.g. RBA_IOEXTCJ135_REGPART_MODE_E)                                                                            */
/*   also used for evaluation of MODE contents                                                                       */
/*********************************************************************************************************************/

/* defines for ChipStat Reg */
#define RBA_IOEXTCJ135_CHIPSTAT_BNKINDX_BP           (uint16)0x0000
#define RBA_IOEXTCJ135_CHIPSTAT_BNKINDX_MSK          (uint16)((uint16)1 << RBA_IOEXTCJ135_CHIPSTAT_BNKINDX_BP)

/* defines for Status word 3 Measurement Value */
#define RBA_IOEXTCJ135_STATWRD3_BNKINDX_BP           (uint16)0x0006
#define RBA_IOEXTCJ135_STATWRD3_BNKINDX_MSK          (uint16)((uint16)1 << RBA_IOEXTCJ135_STATWRD3_BNKINDX_BP)

/* defines for check byte at SPI transmissions of device driver RBA_IOEXTCJ135 */
#define RBA_IOEXTCJ135_CHECK_BYTE_MSK                (uint16) 0x3D00
#define RBA_IOEXTCJ135_CHECK_BYTE_VAL                (uint16) 0x2800

#define RBA_IOEXTCJ135_SPI_CHKBYTE_MSK               RBA_IOEXTCJ135_CHECK_BYTE_MSK
#define RBA_IOEXTCJ135_SPI_CHKBYTE_VAL               RBA_IOEXTCJ135_CHECK_BYTE_VAL

/*********************************************************************************************************************/
/* Defines of SPI commands for RBA_IOEXTCJ135 device driver                                                          */
/*********************************************************************************************************************/

/* Values for parity bits */
#define RBA_IOEXTCJ135_PAR_BIT_0                     (uint16) 0x0000
#define RBA_IOEXTCJ135_PAR_BIT_1                     (uint16) 0x0001

/* Address commands for reading value from a register from register bank (00 - 63)                                   */
/* The address bits are 6 ... 1, bit 0 is the parity bit                                                             */
/* even parity -> even number of 1s                                                                                  */
#define RBA_IOEXTCJ135_RAM_ADR_00                    (uint16) 0x0000
#define RBA_IOEXTCJ135_RAM_ADR_01                    (uint16) 0x0001
#define RBA_IOEXTCJ135_RAM_ADR_02                    (uint16) 0x0002
#define RBA_IOEXTCJ135_RAM_ADR_03                    (uint16) 0x0003
#define RBA_IOEXTCJ135_RAM_ADR_04                    (uint16) 0x0004
#define RBA_IOEXTCJ135_RAM_ADR_05                    (uint16) 0x0005
#define RBA_IOEXTCJ135_RAM_ADR_06                    (uint16) 0x0006
#define RBA_IOEXTCJ135_RAM_ADR_07                    (uint16) 0x0007
#define RBA_IOEXTCJ135_RAM_ADR_08                    (uint16) 0x0008
#define RBA_IOEXTCJ135_RAM_ADR_09                    (uint16) 0x0009
#define RBA_IOEXTCJ135_RAM_ADR_10                    (uint16) 0x000A
#define RBA_IOEXTCJ135_RAM_ADR_11                    (uint16) 0x000B
#define RBA_IOEXTCJ135_RAM_ADR_12                    (uint16) 0x000C
#define RBA_IOEXTCJ135_RAM_ADR_13                    (uint16) 0x000D
#define RBA_IOEXTCJ135_RAM_ADR_14                    (uint16) 0x000E
#define RBA_IOEXTCJ135_RAM_ADR_15                    (uint16) 0x000F
#define RBA_IOEXTCJ135_RAM_ADR_16                    (uint16) 0x0010
#define RBA_IOEXTCJ135_RAM_ADR_17                    (uint16) 0x0011
#define RBA_IOEXTCJ135_RAM_ADR_18                    (uint16) 0x0012
#define RBA_IOEXTCJ135_RAM_ADR_19                    (uint16) 0x0013
#define RBA_IOEXTCJ135_RAM_ADR_20                    (uint16) 0x0014
#define RBA_IOEXTCJ135_RAM_ADR_21                    (uint16) 0x0015
#define RBA_IOEXTCJ135_RAM_ADR_22                    (uint16) 0x0016
#define RBA_IOEXTCJ135_RAM_ADR_23                    (uint16) 0x0017
#define RBA_IOEXTCJ135_RAM_ADR_24                    (uint16) 0x0018
#define RBA_IOEXTCJ135_RAM_ADR_25                    (uint16) 0x0019
#define RBA_IOEXTCJ135_RAM_ADR_26                    (uint16) 0x001A
#define RBA_IOEXTCJ135_RAM_ADR_27                    (uint16) 0x001B
#define RBA_IOEXTCJ135_RAM_ADR_28                    (uint16) 0x001C
#define RBA_IOEXTCJ135_RAM_ADR_29                    (uint16) 0x001D
#define RBA_IOEXTCJ135_RAM_ADR_30                    (uint16) 0x001E
#define RBA_IOEXTCJ135_RAM_ADR_31                    (uint16) 0x001F
#define RBA_IOEXTCJ135_RAM_ADR_32                    (uint16) 0x0020
#define RBA_IOEXTCJ135_RAM_ADR_33                    (uint16) 0x0021
#define RBA_IOEXTCJ135_RAM_ADR_34                    (uint16) 0x0022
#define RBA_IOEXTCJ135_RAM_ADR_35                    (uint16) 0x0023
#define RBA_IOEXTCJ135_RAM_ADR_36                    (uint16) 0x0024
#define RBA_IOEXTCJ135_RAM_ADR_37                    (uint16) 0x0025
#define RBA_IOEXTCJ135_RAM_ADR_38                    (uint16) 0x0026
#define RBA_IOEXTCJ135_RAM_ADR_39                    (uint16) 0x0027
#define RBA_IOEXTCJ135_RAM_ADR_40                    (uint16) 0x0028
#define RBA_IOEXTCJ135_RAM_ADR_41                    (uint16) 0x0029
#define RBA_IOEXTCJ135_RAM_ADR_42                    (uint16) 0x002A
#define RBA_IOEXTCJ135_RAM_ADR_43                    (uint16) 0x002B
#define RBA_IOEXTCJ135_RAM_ADR_44                    (uint16) 0x002C
#define RBA_IOEXTCJ135_RAM_ADR_45                    (uint16) 0x002D
#define RBA_IOEXTCJ135_RAM_ADR_46                    (uint16) 0x002E
#define RBA_IOEXTCJ135_RAM_ADR_47                    (uint16) 0x002F
#define RBA_IOEXTCJ135_RAM_ADR_48                    (uint16) 0x0030
#define RBA_IOEXTCJ135_RAM_ADR_49                    (uint16) 0x0031
#define RBA_IOEXTCJ135_RAM_ADR_50                    (uint16) 0x0032
#define RBA_IOEXTCJ135_RAM_ADR_51                    (uint16) 0x0033
#define RBA_IOEXTCJ135_RAM_ADR_52                    (uint16) 0x0034
#define RBA_IOEXTCJ135_RAM_ADR_53                    (uint16) 0x0035
#define RBA_IOEXTCJ135_RAM_ADR_54                    (uint16) 0x0036
#define RBA_IOEXTCJ135_RAM_ADR_55                    (uint16) 0x0037
#define RBA_IOEXTCJ135_RAM_ADR_56                    (uint16) 0x0038
#define RBA_IOEXTCJ135_RAM_ADR_57                    (uint16) 0x0039
#define RBA_IOEXTCJ135_RAM_ADR_58                    (uint16) 0x003A
#define RBA_IOEXTCJ135_RAM_ADR_59                    (uint16) 0x003B
#define RBA_IOEXTCJ135_RAM_ADR_60                    (uint16) 0x003C
#define RBA_IOEXTCJ135_RAM_ADR_61                    (uint16) 0x003D
#define RBA_IOEXTCJ135_RAM_ADR_62                    (uint16) 0x003E
#define RBA_IOEXTCJ135_RAM_ADR_63                    (uint16) 0x003F

/* Address commands for different registers of register bank */
#define RBA_IOEXTCJ135_MODE_REGBNK_ADR               (uint16) ((uint16)(RBA_IOEXTCJ135_RAM_ADR_00 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_0)
#define RBA_IOEXTCJ135_UNSET_REGBNK_ADR              (uint16) ((uint16)(RBA_IOEXTCJ135_RAM_ADR_01 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_1)
#define RBA_IOEXTCJ135_UNRGL_B0_REGBNK_ADR           (uint16) ((uint16)(RBA_IOEXTCJ135_RAM_ADR_02 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_1)
#define RBA_IOEXTCJ135_UNRGL_B1_REGBNK_ADR           (uint16) ((uint16)(RBA_IOEXTCJ135_RAM_ADR_03 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_0)
#define RBA_IOEXTCJ135_UNRGL_B2_REGBNK_ADR           (uint16) ((uint16)(RBA_IOEXTCJ135_RAM_ADR_04 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_1)
#define RBA_IOEXTCJ135_UP0LN_REGBNK_ADR              (uint16) ((uint16)(RBA_IOEXTCJ135_RAM_ADR_05 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_0)
#define RBA_IOEXTCJ135_UP0RCH_REGBNK_ADR             (uint16) ((uint16)(RBA_IOEXTCJ135_RAM_ADR_06 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_0)
#define RBA_IOEXTCJ135_UPRGL_B0_REGBNK_ADR           (uint16) ((uint16)(RBA_IOEXTCJ135_RAM_ADR_07 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_1)
#define RBA_IOEXTCJ135_UPRGL_B1_REGBNK_ADR           (uint16) ((uint16)(RBA_IOEXTCJ135_RAM_ADR_08 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_1)
#define RBA_IOEXTCJ135_UPRGL_B2_REGBNK_ADR           (uint16) ((uint16)(RBA_IOEXTCJ135_RAM_ADR_09 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_0)
#define RBA_IOEXTCJ135_IPOFF_REGBNK_ADR              (uint16) ((uint16)(RBA_IOEXTCJ135_RAM_ADR_10 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_0)
#define RBA_IOEXTCJ135_STEERPAT_REGBNK_ADR           (uint16) ((uint16)(RBA_IOEXTCJ135_RAM_ADR_11 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_1)
#define RBA_IOEXTCJ135_CONFIGDSP_REGBNK_ADR          (uint16) ((uint16)(RBA_IOEXTCJ135_RAM_ADR_12 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_0)
#define RBA_IOEXTCJ135_TRIM_REGBNK_ADR               (uint16) ((uint16)(RBA_IOEXTCJ135_RAM_ADR_13 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_1)
#define RBA_IOEXTCJ135_REFPAT_REGBNK_ADR             (uint16) ((uint16)(RBA_IOEXTCJ135_RAM_ADR_14 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_1)
#define RBA_IOEXTCJ135_FREE_REGBNK_ADR               (uint16) ((uint16)(RBA_IOEXTCJ135_RAM_ADR_15 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_0)
#define RBA_IOEXTCJ135_ACTMODE_REGBNK_ADR            (uint16) ((uint16)(RBA_IOEXTCJ135_RAM_ADR_16 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_1)

/* SPI commands for reading measurement data from RBA_IOEXTCJ135 RAM */
#define RBA_IOEXTCJ135_RD_RAM_DATA                   (uint16) 0x6100

/* SPI commands for reading 8 bit register contents from RBA_IOEXTCJ135 */
#define RBA_IOEXTCJ135_RD_ID                         (uint16) 0x4000
#define RBA_IOEXTCJ135_RD_REV                        (uint16) 0x4500
#define RBA_IOEXTCJ135_RD_HWREV                      (uint16) 0x4900
#define RBA_IOEXTCJ135_RD_CHIPST                     (uint16) 0x4C00
#define RBA_IOEXTCJ135_RD_DIAG0                      (uint16) 0x5100
#define RBA_IOEXTCJ135_RD_DSPST                      (uint16) 0x5400
#define RBA_IOEXTCJ135_RD_DIAG1                      (uint16) 0x6400

/* SPI commands for writing 16 bit register contents at RBA_IOEXTCJ135 (at register bank) */
#define RBA_IOEXTCJ135_WR_HB_REGBNK                  (uint16) 0x5200
#define RBA_IOEXTCJ135_WR_LB_REGBNK                  (uint16) 0x5700
#define RBA_IOEXTCJ135_WR_REGBNK                     (uint16) 0x5B00

/* SPI commands for soft reset of CJ135 device */
#define RBA_IOEXTCJ135_WR_LOCK                       (uint16) 0x4F55
#define RBA_IOEXTCJ135_SW_RST                        (uint16) 0x4AA5

/* SPI commands for reading 16 bit register contents from RBA_IOEXTCJ135 PTB V3 (from register bank) */
#define RBA_IOEXTCJ135_RD_REGBNK                     (uint16) 0x5D00

#define RBA_IOEXTCJ135_RD_REG_MODE                   (uint16) (RBA_IOEXTCJ135_RD_REGBNK | RBA_IOEXTCJ135_MODE_REGBNK_ADR      )
#define RBA_IOEXTCJ135_RD_REG_UNSET                  (uint16) (RBA_IOEXTCJ135_RD_REGBNK | RBA_IOEXTCJ135_UNSET_REGBNK_ADR     )
#define RBA_IOEXTCJ135_RD_REG_UNRGL_B0               (uint16) (RBA_IOEXTCJ135_RD_REGBNK | RBA_IOEXTCJ135_UNRGL_B0_REGBNK_ADR  )
#define RBA_IOEXTCJ135_RD_REG_UNRGL_B1               (uint16) (RBA_IOEXTCJ135_RD_REGBNK | RBA_IOEXTCJ135_UNRGL_B1_REGBNK_ADR  )
#define RBA_IOEXTCJ135_RD_REG_UNRGL_B2               (uint16) (RBA_IOEXTCJ135_RD_REGBNK | RBA_IOEXTCJ135_UNRGL_B2_REGBNK_ADR  )
#define RBA_IOEXTCJ135_RD_REG_UP0LN                  (uint16) (RBA_IOEXTCJ135_RD_REGBNK | RBA_IOEXTCJ135_UP0LN_REGBNK_ADR     )
#define RBA_IOEXTCJ135_RD_REG_UP0RCH                 (uint16) (RBA_IOEXTCJ135_RD_REGBNK | RBA_IOEXTCJ135_UP0RCH_REGBNK_ADR    )
#define RBA_IOEXTCJ135_RD_REG_UPRGL_B0               (uint16) (RBA_IOEXTCJ135_RD_REGBNK | RBA_IOEXTCJ135_UPRGL_B0_REGBNK_ADR  )
#define RBA_IOEXTCJ135_RD_REG_UPRGL_B1               (uint16) (RBA_IOEXTCJ135_RD_REGBNK | RBA_IOEXTCJ135_UPRGL_B1_REGBNK_ADR  )
#define RBA_IOEXTCJ135_RD_REG_UPRGL_B2               (uint16) (RBA_IOEXTCJ135_RD_REGBNK | RBA_IOEXTCJ135_UPRGL_B2_REGBNK_ADR  )
#define RBA_IOEXTCJ135_RD_REG_IPOFF                  (uint16) (RBA_IOEXTCJ135_RD_REGBNK | RBA_IOEXTCJ135_IPOFF_REGBNK_ADR     )
#define RBA_IOEXTCJ135_RD_REG_STEERPAT               (uint16) (RBA_IOEXTCJ135_RD_REGBNK | RBA_IOEXTCJ135_STEERPAT_REGBNK_ADR  )
#define RBA_IOEXTCJ135_RD_REG_CONFIGDSP              (uint16) (RBA_IOEXTCJ135_RD_REGBNK | RBA_IOEXTCJ135_CONFIGDSP_REGBNK_ADR )
#define RBA_IOEXTCJ135_RD_REG_TRIM                   (uint16) (RBA_IOEXTCJ135_RD_REGBNK | RBA_IOEXTCJ135_TRIM_REGBNK_ADR      )
#define RBA_IOEXTCJ135_RD_REG_REFPAT                 (uint16) (RBA_IOEXTCJ135_RD_REGBNK | RBA_IOEXTCJ135_REFPAT_REGBNK_ADR    )
#define RBA_IOEXTCJ135_RD_REG_FREE                   (uint16) (RBA_IOEXTCJ135_RD_REGBNK | RBA_IOEXTCJ135_FREE_REGBNK_ADR      )
#define RBA_IOEXTCJ135_RD_REG_ACTMODE                (uint16) (RBA_IOEXTCJ135_RD_REGBNK | RBA_IOEXTCJ135_ACTMODE_REGBNK_ADR   )

/*********************************************************************************************************************/
/* Defines of TX-buffer contents for RBA_IOEXTCJ135 SPI channels                                                     */
/*********************************************************************************************************************/

/* channel length for evaluation of initialization channel */
#define RBA_IOEXTCJ135_INI_SEQ_RDID_ANSWER_POS        1u
#define RBA_IOEXTCJ135_INI_SEQ_RDREV_ANSWER_POS       2u
#define RBA_IOEXTCJ135_INI_SEQ_RDHWREV_ANSWER_POS     3u
#define RBA_IOEXTCJ135_INI_SEQ_CHIPST_ANSWER_POS      4u
#define RBA_IOEXTCJ135_INI_SEQ_ANSWER_POS_HB_IDLEREQ  5u
#define RBA_IOEXTCJ135_INI_SEQ_ANSWER_POS_LB_IDLEREQ  6u
#define RBA_IOEXTCJ135_INI_SEQ_ANSWER_POS_ADR_MODE    7u

/* initialization channel for RBA_IOEXTCJ135 */
#define RBA_IOEXTCJ135_INI_CHA                                                                                                                                       \
        RBA_IOEXTCJ135_RD_ID,                                                                                                                                        \
        RBA_IOEXTCJ135_RD_REV,                                                                                                                                       \
        RBA_IOEXTCJ135_RD_HWREV,                                                                                                                                     \
        RBA_IOEXTCJ135_RD_CHIPST,                                                                                                                                    \
        (RBA_IOEXTCJ135_WR_HB_REGBNK  | (uint16) 0x00C0),                                                                                                            \
        (RBA_IOEXTCJ135_WR_LB_REGBNK  | (uint16) 0x00DE),                                                                                                            \
        (RBA_IOEXTCJ135_WR_REGBNK     | RBA_IOEXTCJ135_FREE_REGBNK_ADR),                                                                                             \
        (RBA_IOEXTCJ135_WR_HB_REGBNK  | (uint16) 0x0000),                                                                                                            \
        ((RBA_IOEXTCJ135_WR_LB_REGBNK | (uint16)((uint16)RBA_IOEXTCJ135_MODE_IDLE_E << (uint16)RBA_IOEXTCJ135_MODE_REG_POS)) | (uint16)RBA_IOEXTCJ135_TAKEDATA_SET), \
        (RBA_IOEXTCJ135_WR_REGBNK     | RBA_IOEXTCJ135_MODE_REGBNK_ADR),                                                                                             \
        RBA_IOEXTCJ135_RD_ID

/* positions of answers for read commands at diagnostic channel */
#define RBA_IOEXTCJ135_DIASEQ_RDDIA0_ANSWER_POS      1u
#define RBA_IOEXTCJ135_DIASEQ_RDDIA1_ANSWER_POS      2u
#define RBA_IOEXTCJ135_DIASEQ_RDCHIPST_ANSWER_POS    3u
#define RBA_IOEXTCJ135_DIASEQ_RDDSPST_ANSWER_POS     4u
#define RBA_IOEXTCJ135_DIASEQ_KEEPALIVE_ANSWER_POS   5u
#define RBA_IOEXTCJ135_DIASEQ_RDACTMODE_ANSWER_POS0  6u
#define RBA_IOEXTCJ135_DIASEQ_RDACTMODE_ANSWER_POS1  7u

/* diagnostic channel for RBA_IOEXTCJ135 */
#define RBA_IOEXTCJ135_DIAG_CHA                                              \
        RBA_IOEXTCJ135_RD_DIAG0,                                             \
        RBA_IOEXTCJ135_RD_DIAG1,                                             \
        RBA_IOEXTCJ135_RD_CHIPST,                                            \
        RBA_IOEXTCJ135_RD_DSPST,                                             \
        RBA_IOEXTCJ135_RD_REG_FREE,                                          \
        RBA_IOEXTCJ135_RD_REG_ACTMODE,                                       \
        RBA_IOEXTCJ135_RD_REG_ACTMODE,                                       \
        RBA_IOEXTCJ135_RD_ID

/* content for soft reset of CJ135 device */
#define RBA_IOEXTCJ135_SOFTRST_CHA                                           \
        RBA_IOEXTCJ135_WR_LOCK,                                              \
        RBA_IOEXTCJ135_SW_RST,                                               \
        RBA_IOEXTCJ135_RD_ID

/* initial content of channel for writing MODE register at register bank of RBA_IOEXTCJ135 */
#define RBA_IOEXTCJ135_MODE_CHA                                              \
        (RBA_IOEXTCJ135_WR_HB_REGBNK | (uint16) 0x0000),                     \
        (RBA_IOEXTCJ135_WR_LB_REGBNK | (uint16) 0x0000),                     \
        (RBA_IOEXTCJ135_WR_REGBNK    | RBA_IOEXTCJ135_MODE_REGBNK_ADR),      \
        RBA_IOEXTCJ135_RD_ID

/* initial content of channel for writing UNSET register at register bank of RBA_IOEXTCJ135 */
#define RBA_IOEXTCJ135_UNSET_CHA                                             \
        (RBA_IOEXTCJ135_WR_HB_REGBNK | (uint16) 0x0000),                     \
        (RBA_IOEXTCJ135_WR_LB_REGBNK | (uint16) 0x0000),                     \
        (RBA_IOEXTCJ135_WR_REGBNK    | RBA_IOEXTCJ135_UNSET_REGBNK_ADR),     \
        RBA_IOEXTCJ135_RD_ID

/* initial content of channel for writing BO,B1 and B2 coefficient of UP regulator at register bank of RBA_IOEXTCJ135*/
#define RBA_IOEXTCJ135_UNB0_CHA                                              \
        (RBA_IOEXTCJ135_WR_HB_REGBNK | (uint16) 0x0000),                     \
        (RBA_IOEXTCJ135_WR_LB_REGBNK | (uint16) 0x0000),                     \
        (RBA_IOEXTCJ135_WR_REGBNK    | RBA_IOEXTCJ135_UNRGL_B0_REGBNK_ADR)

#define RBA_IOEXTCJ135_UNB1_CHA                                              \
        (RBA_IOEXTCJ135_WR_HB_REGBNK | (uint16) 0x0000),                     \
        (RBA_IOEXTCJ135_WR_LB_REGBNK | (uint16) 0x0000),                     \
        (RBA_IOEXTCJ135_WR_REGBNK    | RBA_IOEXTCJ135_UNRGL_B1_REGBNK_ADR)

#define RBA_IOEXTCJ135_UNB2_CHA                                              \
        (RBA_IOEXTCJ135_WR_HB_REGBNK | (uint16) 0x0000),                     \
        (RBA_IOEXTCJ135_WR_LB_REGBNK | (uint16) 0x0000),                     \
        (RBA_IOEXTCJ135_WR_REGBNK    | RBA_IOEXTCJ135_UNRGL_B2_REGBNK_ADR),  \
        RBA_IOEXTCJ135_RD_ID

/* initial content of channel for writing UP0LEAN and UP0RICH register at register bank of RBA_IOEXTCJ135 */
#define RBA_IOEXTCJ135_UP0LN_CHA                                             \
        (RBA_IOEXTCJ135_WR_HB_REGBNK | (uint16) 0x0000),                     \
        (RBA_IOEXTCJ135_WR_LB_REGBNK | (uint16) 0x0000),                     \
        (RBA_IOEXTCJ135_WR_REGBNK    | RBA_IOEXTCJ135_UP0LN_REGBNK_ADR)

#define RBA_IOEXTCJ135_UP0RCH_CHA                                            \
        (RBA_IOEXTCJ135_WR_HB_REGBNK | (uint16) 0x0000),                     \
        (RBA_IOEXTCJ135_WR_LB_REGBNK | (uint16) 0x0000),                     \
        (RBA_IOEXTCJ135_WR_REGBNK    | RBA_IOEXTCJ135_UP0RCH_REGBNK_ADR),    \
        RBA_IOEXTCJ135_RD_ID

/* initial content of channel for writing BO coefficient of UP regulator at register bank of RBA_IOEXTCJ135 */
#define RBA_IOEXTCJ135_UPB0_CHA                                              \
        (RBA_IOEXTCJ135_WR_HB_REGBNK | (uint16) 0x0000),                     \
        (RBA_IOEXTCJ135_WR_LB_REGBNK | (uint16) 0x0000),                     \
        (RBA_IOEXTCJ135_WR_REGBNK    | RBA_IOEXTCJ135_UPRGL_B0_REGBNK_ADR)

#define RBA_IOEXTCJ135_UPB1_CHA                                              \
        (RBA_IOEXTCJ135_WR_HB_REGBNK | (uint16) 0x0000),                     \
        (RBA_IOEXTCJ135_WR_LB_REGBNK | (uint16) 0x0000),                     \
        (RBA_IOEXTCJ135_WR_REGBNK    | RBA_IOEXTCJ135_UPRGL_B1_REGBNK_ADR)

#define RBA_IOEXTCJ135_UPB2_CHA                                              \
        (RBA_IOEXTCJ135_WR_HB_REGBNK | (uint16) 0x0000),                     \
        (RBA_IOEXTCJ135_WR_LB_REGBNK | (uint16) 0x0000),                     \
        (RBA_IOEXTCJ135_WR_REGBNK    | RBA_IOEXTCJ135_UPRGL_B2_REGBNK_ADR),  \
        RBA_IOEXTCJ135_RD_ID

/* initial content of channel for writing IPOFF register at register bank of RBA_IOEXTCJ135 */
#define RBA_IOEXTCJ135_IPOFF_CHA                                             \
        (RBA_IOEXTCJ135_WR_HB_REGBNK | (uint16) 0x0000),                     \
        (RBA_IOEXTCJ135_WR_LB_REGBNK | (uint16) 0x0000),                     \
        (RBA_IOEXTCJ135_WR_REGBNK    | RBA_IOEXTCJ135_IPOFF_REGBNK_ADR),     \
        RBA_IOEXTCJ135_RD_ID

/* initial content of channel for writing STEERPAT register at register bank of RBA_IOEXTCJ135 */
#define RBA_IOEXTCJ135_STEERPAT_CHA                                          \
        (RBA_IOEXTCJ135_WR_HB_REGBNK | (uint16) 0x0000),                     \
        (RBA_IOEXTCJ135_WR_LB_REGBNK | (uint16) 0x0000),                     \
        (RBA_IOEXTCJ135_WR_REGBNK    | RBA_IOEXTCJ135_STEERPAT_REGBNK_ADR),  \
        RBA_IOEXTCJ135_RD_ID

/* initial content of channel for writing CONFIGDSP register at register bank of RBA_IOEXTCJ135 */
#define RBA_IOEXTCJ135_CONFDSP_CHA                                           \
        (RBA_IOEXTCJ135_WR_HB_REGBNK | (uint16) 0x0000),                     \
        (RBA_IOEXTCJ135_WR_LB_REGBNK | (uint16) 0x0000),                     \
        (RBA_IOEXTCJ135_WR_REGBNK    | RBA_IOEXTCJ135_CONFIGDSP_REGBNK_ADR), \
        RBA_IOEXTCJ135_RD_ID

/* initial content of channel for writing TRIM register at register bank of RBA_IOEXTCJ135 */
#define RBA_IOEXTCJ135_TRIM_CHA                                              \
        (RBA_IOEXTCJ135_WR_HB_REGBNK | (uint16) 0x0000),                     \
        (RBA_IOEXTCJ135_WR_LB_REGBNK | (uint16) 0x0000),                     \
        (RBA_IOEXTCJ135_WR_REGBNK    | RBA_IOEXTCJ135_TRIM_REGBNK_ADR),      \
        RBA_IOEXTCJ135_RD_ID

/* initial content of channel for writing REFPAT register at register bank of RBA_IOEXTCJ135 */
#define RBA_IOEXTCJ135_REFPAT_CHA                                            \
        (RBA_IOEXTCJ135_WR_HB_REGBNK | (uint16) 0x0000),                     \
        (RBA_IOEXTCJ135_WR_LB_REGBNK | (uint16) 0x0000),                     \
        (RBA_IOEXTCJ135_WR_REGBNK    | RBA_IOEXTCJ135_REFPAT_REGBNK_ADR),    \
        RBA_IOEXTCJ135_RD_ID

/* read RAM channels 1 - 4, for complete reading */
/* channel read RAM 1 - TX buffer [0] to [16], 17 values */
#define RBA_IOEXTCJ135_RDRAM1_CHA                                                                             \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_00 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_0)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_01 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_1)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_02 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_1)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_03 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_0)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_04 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_1)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_05 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_0)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_06 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_0)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_07 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_1)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_08 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_1)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_09 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_0)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_10 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_0)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_11 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_1)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_12 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_0)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_13 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_1)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_14 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_1)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_15 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_0)), \
        RBA_IOEXTCJ135_RD_ID

/* channel read RAM 2 - TX buffer [17] to [33], 17 values */
#define RBA_IOEXTCJ135_RDRAM2_CHA                                                                             \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_17 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_0)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_18 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_0)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_19 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_1)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_20 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_0)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_21 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_1)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_22 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_1)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_23 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_0)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_24 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_0)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_25 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_1)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_26 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_1)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_27 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_0)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_28 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_1)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_29 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_0)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_30 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_0)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_31 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_1)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_32 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_1)), \
        RBA_IOEXTCJ135_RD_ID

/* channel read RAM 3 - TX buffer [34] to [50], 17 values */
#define RBA_IOEXTCJ135_RDRAM3_CHA                                                                             \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_34 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_0)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_35 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_1)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_36 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_0)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_37 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_1)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_38 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_1)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_39 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_0)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_40 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_0)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_41 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_1)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_42 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_1)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_43 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_0)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_44 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_1)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_45 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_0)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_46 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_0)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_47 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_1)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_48 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_0)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_49 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_1)), \
        RBA_IOEXTCJ135_RD_ID

/* the fourth read RAM channel has an additional dummy read command after reading address 63 !!! */
/* channel read RAM 4 - TX buffer [51] to [67], 17 values */
#define RBA_IOEXTCJ135_RDRAM4_CHA                                                                             \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_51 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_0)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_52 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_1)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_53 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_0)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_54 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_0)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_55 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_1)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_56 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_1)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_57 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_0)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_58 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_0)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_59 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_1)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_60 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_0)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_61 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_1)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_62 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_1)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_63 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_0)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_50 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_1)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_33 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_0)), \
        (RBA_IOEXTCJ135_RD_RAM_DATA | ((uint16)(RBA_IOEXTCJ135_RAM_ADR_16 << (uint16)1) | RBA_IOEXTCJ135_PAR_BIT_1)), \
        RBA_IOEXTCJ135_RD_ID

/* the bit positions are valid in Warm up mode only */
#define RBA_IOEXTCJ135_WRMUP_UG0IAI_POS 16
#define RBA_IOEXTCJ135_WRMUP_UG0IEI_POS 13
#define RBA_IOEXTCJ135_WRMUP_UG0A_POS   10
#define RBA_IOEXTCJ135_WRMUP_UG0E_POS   7
#define RBA_IOEXTCJ135_WRMUP_UG0I_POS   4

/*
 **********************************************************************************************************************
 * RAM copy positions for reconstruction of RAM values in SPI Receive Buffer (necessary for 16 Bit RAM read)
 **********************************************************************************************************************
 */
#define RBA_IOEXTCJ135_RAM_ADR_16_RDNT_VAL_IDX   66u
#define RBA_IOEXTCJ135_RAM_ADR_33_RDNT_VAL_IDX   65u
#define RBA_IOEXTCJ135_RAM_ADR_50_RDNT_VAL_IDX   64u

/*         Replace         Replace         Replace
            Chip            Chip            Chip
             ID              ID              ID
   [0..15]  (16)  [17..32]  (33)  [34..49]  (50)  [51..64] [64=RAM 50] [65=RAM 33] [66=RAM 16]
             |               |               |                  |           |           |
             |               |                ------------------            |           |
             |                ----------------------------------------------            |
              --------------------------------------------------------------------------
                              <----- COPY RAM Values from redundant location
*/

/*
 **********************************************************************************************************************
 * Type definitions
 **********************************************************************************************************************
 */

/* System State */
typedef enum
{
    RBA_IOEXTCJ135_SYS_PBINITFAIL_E = 0,
    RBA_IOEXTCJ135_SYS_PWR_ON_E,
    RBA_IOEXTCJ135_SYS_RESET_E,
    RBA_IOEXTCJ135_SYS_IDLE_E,
    RBA_IOEXTCJ135_SYS_ACTIVE_E,
    RBA_IOEXTCJ135_SYS_TX_SYNC_E
} rba_IoExtCj135_SysState_ten;

/* bank switch evaluation control */
typedef enum
{
    RBA_IOEXTCJ135_EVAL_OFF_E = 0,
    RBA_IOEXTCJ135_EVAL_ACTIVE_E
} rba_IoExtCj135_BnkSwtSt_ten;

/* !!! DO NOT CHANGE THIS ORDER !!! */
/* state of IRQ Pin toggle request  */
typedef enum
{
    RBA_IOEXTCJ135_TOGGLE_NONE_E = 0,
    RBA_IOEXTCJ135_TOGGLE_REQUEST_E,
    RBA_IOEXTCJ135_TOGGLE_BY_ISR_E,
    RBA_IOEXTCJ135_TOGGLE_DONE_E
} rba_IoExtCj135_ToggleSt_ten;

/* State machine */
typedef enum
{
    RBA_IOEXTCJ135_INI_E                    =    (uint8) 0x00,  /* 0x00 */
    RBA_IOEXTCJ135_ACPTREQ_IDLE_E           =    (uint8) 0x01,  /* 0x01 */
    RBA_IOEXTCJ135_TXREQ_IDLE_E             =    (uint8) 0x02,  /* 0x02 */
    RBA_IOEXTCJ135_RETX_IDLE_E              =    (uint8) 0x03,  /* 0x03 */
    RBA_IOEXTCJ135_EVALRX_IDLE_E            =    (uint8) 0x04,  /* 0x04 */
    RBA_IOEXTCJ135_ACPTREQ_ACTV_E           =    (uint8) 0x05,  /* 0x05 */
    RBA_IOEXTCJ135_TXREQ_ACTV_E             =    (uint8) 0x06,  /* 0x06 */
    RBA_IOEXTCJ135_RETX_ACTV_E              =    (uint8) 0x07,  /* 0x07 */
    RBA_IOEXTCJ135_EVALRX_ACTV_E            =    (uint8) 0x08,  /* 0x08 */
    RBA_IOEXTCJ135_RAM_FAILURE_E            =    (uint8) 0x09,  /* 0x09 */
    RBA_IOEXTCJ135_TX_ERROR_ACTV_E          =    (uint8) 0x0A,  /* 0x0A */
    RBA_IOEXTCJ135_TX_ERROR_IDLE_E          =    (uint8) 0x0B   /* 0x0B */
} rba_IoExtCj135_ChipSt_ten;

/* register write control */
typedef enum
{
    RBA_IOEXTCJ135_SET_REJECTED_E           = (uint8) 0x00,                              /* 0x00  0000 0000b */
    RBA_IOEXTCJ135_SET_ACPT_WRREQ_E         = (uint8) 0x01,                              /* 0x02  0000 0001b */
    RBA_IOEXTCJ135_SET_TXREQ_IDLE_E         = (uint8) 0x02,                              /* 0x03  0000 0010b */
    RBA_IOEXTCJ135_SET_TXREQ_ACTV_E         = (uint8) 0x04,                              /* 0x04  0000 0100b */
    RBA_IOEXTCJ135_SET_TXREQ_PENDING_E      = (uint8) 0x08,                              /* 0x08  0000 1000b */
    RBA_IOEXTCJ135_SET_TXREQ_IDLE_PENDING_E = (uint8) 0x0A,                              /* 0x0A  0000 1010b */
                                               /*  RBA_IOEXTCJ135_SET_TXREQ_PENDING_E
                                                 | RBA_IOEXTCJ135_SET_TXREQ_IDLE_E                           */
    RBA_IOEXTCJ135_SET_TXREQ_ACTV_PENDING_E = (uint8) 0x0C,                              /* 0x0C  0000 1100b */
                                               /*  RBA_IOEXTCJ135_SET_TXREQ_PENDING_E
                                                 | RBA_IOEXTCJ135_SET_TXREQ_ACTV_E                           */
    RBA_IOEXTCJ135_SET_TRANSMITTED_E        = (uint8) 0x11,                              /* 0x11  0001 0001b */
                                               /* 0x10 | RBA_IOEXTCJ135_SET_ACPT_WRREQ_E                     */
    RBA_IOEXTCJ135_SET_IDLE_TRANSMITTED_E   = (uint8) 0x13,                              /* 0x13  0001 0011b */
                                               /*  RBA_IOEXTCJ135_SET_TRANSMITTED_E
                                                 | RBA_IOEXTCJ135_SET_TXREQ_IDLE_E                           */
    RBA_IOEXTCJ135_SET_ACTV_TRANSMITTED_E   = (uint8) 0x15,                              /* 0x15  0001 0101b */
                                               /*  RBA_IOEXTCJ135_SET_TRANSMITTED_E
                                                 | RBA_IOEXTCJ135_SET_TXREQ_ACTV_E                           */
    RBA_IOEXTCJ135_SET_SOFT_RESET_E         = (uint8) 0x20,                              /* 0x20  0010 0000b */
    RBA_IOEXTCJ135_SET_BUSY_E               = (uint8) 0x21,                              /* 0x21  0010 0001b */
                                               /* 0x20 | RBA_IOEXTCJ135_SET_ACPT_WRREQ_E                     */
    RBA_IOEXTCJ135_SET_NOT_READY_E          = (uint8) 0x41,                              /* 0x41  0100 0001b */
                                               /* 0x40 | RBA_IOEXTCJ135_SET_ACPT_WRREQ_E                     */
    RBA_IOEXTCJ135_SET_MODE_ERROR_E         = (uint8) 0x81                               /* 0x81  1000 0001b */
                                               /* 0x80 | RBA_IOEXTCJ135_SET_ACPT_WRREQ_E                     */
} rba_IoExtCj135_SetReq_ten;

/* diagnostic control */
typedef enum
{
    RBA_IOEXTCJ135_DIA_READ_E               = (uint8) 0x00,    /* !!! 0x00 DO NOT CHANGE THIS VALUE !!! */
    RBA_IOEXTCJ135_DIA_NEWDATA_E            = (uint8) 0x01     /* !!! 0x01 DO NOT CHANGE THIS VALUE !!! */
} rba_IoExtCj135_DiaReq_ten;

/* values for ChipError Information array */
typedef enum
{
    RBA_IOEXTCJ135_CHIPERR_DIAG_E           = (uint8) 0x00,    /* !!! 0x00 DO NOT CHANGE THIS VALUE !!! */
    RBA_IOEXTCJ135_CHIPERR_DIATX_E          = (uint8) 0x01,    /* !!! 0x01 DO NOT CHANGE THIS VALUE !!! */
    RBA_IOEXTCJ135_CHIPERR_NUMVAL_E         = (uint8) 0x02     /* !!! 0x02 DO NOT CHANGE THIS VALUE !!! */
} rba_IoExtCj135_ChipErr_ten;

typedef enum
{
    RBA_IOEXTCJ135_REG_OK_E                 = (uint8) 0x00,                          /* 0x00  0000 0000b */
    RBA_IOEXTCJ135_REGFAIL_INIT_E           = RBA_IOEXTCJ135_CHIPERR_INITFAIL_VAL,   /* 0x01  0000 0001b */
    RBA_IOEXTCJ135_REGFAIL_MODE_E           = RBA_IOEXTCJ135_CHIPERR_MODEFAIL_VAL,   /* 0x02  0000 0010b */
    RBA_IOEXTCJ135_REGFAIL_BNKSWT_E         = RBA_IOEXTCJ135_CHIPERR_BNKSWT_VAL,     /* 0x04  0000 0100b */
    RBA_IOEXTCJ135_REGFAIL_SPI_E            = RBA_IOEXTCJ135_CHIPERR_SPIERR_VAL,     /* 0x08  0000 1000b */
    RBA_IOEXTCJ135_REGFAIL_WRONGCHIP_E      = RBA_IOEXTCJ135_CHIPERR_WRONGCHIP_VAL,  /* 0x10  0001 0000b */
    RBA_IOEXTCJ135_REGFAIL_UNKNOWNCHIP_E    = (uint8) 0x11,                          /* 0x11  0001 0001b */
                                              /*   RBA_IOEXTCJ135_REGFAIL_INIT_E
                                                 | RBA_IOEXTCJ135_REGFAIL_WRONGCHIP_E                    */
    RBA_IOEXTCJ135_REGFAIL_CPYMSK_E         = (uint8) 0x17                           /* 0x17  0001 0111b */
                                              /*   RBA_IOEXTCJ135_REGFAIL_INIT_E
                                                 | RBA_IOEXTCJ135_REGFAIL_MODE_E
                                                 | RBA_IOEXTCJ135_REGFAIL_BNKSWT_E
                                                 | RBA_IOEXTCJ135_REGFAIL_WRONGCHIP_E                    */
} rba_IoExtCj135_RegFail_ten;

/* for Debugger display purpose */
typedef enum
{
    RBA_IOEXTCJ135_IRQ_OK_E                 = (uint8) 0x00,                       /* 0x00  0000 0000b */
    RBA_IOEXTCJ135_IRQ_ACT_E                = (uint8) 0x01,                       /* 0x01  0000 0001b */
                                              /* RBA_IOEXTCJ135_IRQErr_STSYS_VAL                      */
    RBA_IOEXTCJ135_IRQ_SLOW_E               = (uint8) 0x03,                       /* 0x03  0000 0011b */
                                              /*  RBA_IOEXTCJ135_IRQErr_INTSLOW_VAL
                                               | RBA_IOEXTCJ135_IRQErr_STSYS_VAL                      */
    RBA_IOEXTCJ135_IRQ_FAST_E               = (uint8) 0x05,                       /* 0x05  0000 0101b */
                                              /* RBA_IOEXTCJ135_IRQErr_INTFAST_VAL
                                               | RBA_IOEXTCJ135_IRQErr_STSYS_VAL                      */
    RBA_IOEXTCJ135_IRQ_MISSING_E            = (uint8) 0x09                        /* 0x09  0000 1001b */
                                              /* RBA_IOEXTCJ135_IRQErr_NOINT_VAL
                                               | RBA_IOEXTCJ135_IRQErr_STSYS_VAL                      */
} rba_IoExtCj135_IrqMon_ten;

/* values for Reset control (Debugger display)
   (debug values only for some possible values but not the combination of values) */
typedef enum
{
    RBA_IOEXTCJ135_RST_NONE_E               = (uint16) 0x0000,                    /* 0x0000  0000 0000 0000 0000b */
    RBA_IOEXTCJ135_RST_REQ_0_E              = (uint16) 0x0001,                    /* 0x0001  0000 0000 0000 0001b */
    RBA_IOEXTCJ135_RST_REQ_1_E              = (uint16) 0x0002,                    /* 0x0002  0000 0000 0000 0010b */
    RBA_IOEXTCJ135_RST_REQ_2_E              = (uint16) 0x0004,                    /* 0x0004  0000 0000 0000 0100b */
    RBA_IOEXTCJ135_RST_REQ_3_E              = (uint16) 0x0008,                    /* 0x0008  0000 0000 0000 1000b */
    RBA_IOEXTCJ135_RST_REQ_0_1_2_3_E        = (uint16) 0x000F,                    /* 0x000F  0000 0000 0000 1111b */
                                               /*  RBA_IOEXTCJ135_RST_REQ_0_E
                                                 | RBA_IOEXTCJ135_RST_REQ_1_E
                                                 | RBA_IOEXTCJ135_RST_REQ_2_E
                                                 | RBA_IOEXTCJ135_RST_REQ_3_E                                     */
    RBA_IOEXTCJ135_RST_INI_0_E              = (uint16) 0x0100,                    /* 0x0100  0000 0001 0000 0000b */
    RBA_IOEXTCJ135_RST_INI_1_E              = (uint16) 0x0200,                    /* 0x0200  0000 0010 0000 0000b */
    RBA_IOEXTCJ135_RST_INI_2_E              = (uint16) 0x0400,                    /* 0x0400  0000 0100 0000 0000b */
    RBA_IOEXTCJ135_RST_INI_3_E              = (uint16) 0x0800,                    /* 0x0800  0000 1000 0000 0000b */
    RBA_IOEXTCJ135_RST_INI_0_1_2_3_E        = (uint16) 0x0F00                     /* 0x0F00  0000 1111 0000 0000b */
                                               /*  RBA_IOEXTCJ135_RST_INI_0_E
                                                 | RBA_IOEXTCJ135_RST_INI_1_E
                                                 | RBA_IOEXTCJ135_RST_INI_2_E
                                                 | RBA_IOEXTCJ135_RST_INI_3_E                                     */
} rba_IoExtCj135_Rst_ten;

/* Structure for storing the timestamps of the interrupts from CJ135 */
typedef struct
{
    uint32 tiEvalBegin_u32;         /* time stamp begin of last evaluation (IRQ)        (gross runtime)          */
    uint32 tiEvalEnd_u32;           /* time stamp end of last evaluation (IRQ)          (gross runtime)          */
    uint32 tiEvalDur_u32;           /* duration of evaluation (IRQ)                     (gross runtime)          */
    uint32 tiEvalDif_u32;           /* time distance between two evaluations (IRQs)     (gross runtime)          */
    uint32 tiEvalEnd2Proc10_u32;    /* time distance between evaluation and 10 ms Proc  (gross runtime)          */
    uint32 tiIrq_u32;               /* time stamp of last interrupt                     (hardware measured time) */
    uint32 tiIrqDif_u32;            /* time distance between two interrupts             (hardware measured time) */
    uint32 phiLastTStmp_u32;        /* engine position timer value at CJ135 interrupt   (hardware measured time) */
} rba_IoExtCj135_TStmp_tst;

/* Structure for storing the timestamps for debug of CJ135 driver execution */
typedef struct
{
    uint32 tiEvalMaxDur_u32;        /* maximum duration of evaluation                   (gross runtime)            */
    uint32 tiEvalMinDur_u32;        /* minimum duration of evaluation                   (gross runtime)            */
    uint32 tiEvalMaxDif_u32;        /* maximum time distance between two evaluations    (gross runtime)            */
    uint32 tiEvalMinDif_u32;        /* minimum time distance between two evaluations    (gross runtime)            */
    uint32 tiIrqMaxDif_u32;         /* maximum time distance between two interrupts     (hardware measured time)   */
    uint32 tiIrqMinDif_u32;         /* minimum time distance between two interrupts     (hardware measured time)   */
    uint32 cntActModeDiff_u32;      /* counted number of not plausible differences in act mode register read result*/
} rba_IoExtCj135_DebugTStmp_tst;

/* Structure for storing diagnosis registers */
typedef struct
{
    uint8 diag0_u8;              /* content of ASIC DIAG register 0                      */
    uint8 diag1_u8;              /* content of ASIC DIAG register 1                      */
    uint8 chipstat_u8;           /* content of ASIC chip status register                 */
    uint8 dspstat_u8;            /* content of ASIC DSP status register                  */
    uint8 buf_u8;                /* actual buffer index for data access calculation      */
} rba_IoExtCj135_DiagStReg_tst;

/* Structure for RAM access informations */
typedef struct
{
    uint32  tiEvalTStmp_u32;     /* time stamp when reading RAM information              */
    uint32  phiEvalTStmp_u32;    /* current engine position time stamp when reading RAM  */
    uint8   stTStmpRead_u8;      /* read indicator for interrupt time stamp              */
    uint8   stPhiTStmpRead_u8;   /* read indicator for engine position time stamp        */
    uint8   failpos_u8;          /* ram failure position in case a failure exists        */
    uint8   stflags_u8;          /* ram measurement status information                   */
    uint8   buf_u8;              /* actual buffer index for data access calculation      */
} rba_IoExtCj135_RamMeasInf_tst;

/* Structure for Reg access informations */
typedef struct
{
    uint32 chValidity_u32;       /* validity information for DSP mirror content          */
    uint32 seqSpiErr_u32;        /* SPI Error indicator                                  */
    uint8  buf_u8;               /* actual buffer index for data access calculation      */
} rba_IoExtCj135_RegBankInf_tst;


/* values for MODE bit field (DSP Mirror) at register MODE for debugger purpose only */
typedef enum
{
    RBA_IOEXTCJ135_DSPMODE_RESET_E  = (uint8) 0x00,  /* !!! 0x00 DO NOT CHANGE THIS VALUE !!! */
    RBA_IOEXTCJ135_DSPMODE_IDLE_E   = (uint8) 0x02,  /* !!! 0x02 DO NOT CHANGE THIS VALUE !!! */
    RBA_IOEXTCJ135_DSPMODE_SWTON_E  = (uint8) 0x04,  /* !!! 0x04 DO NOT CHANGE THIS VALUE !!! */
    RBA_IOEXTCJ135_DSPMODE_NORM1_E  = (uint8) 0x06,  /* !!! 0x06 DO NOT CHANGE THIS VALUE !!! */
    RBA_IOEXTCJ135_DSPMODE_NORM2_E  = (uint8) 0x08,  /* !!! 0x08 DO NOT CHANGE THIS VALUE !!! */
    RBA_IOEXTCJ135_DSPMODE_WRMUP_E  = (uint8) 0x0A,  /* !!! 0x0A DO NOT CHANGE THIS VALUE !!! */
    RBA_IOEXTCJ135_DSPMODE_NORM3_E  = (uint8) 0x0C,  /* !!! 0x0C DO NOT CHANGE THIS VALUE !!! */
    RBA_IOEXTCJ135_DSPMODE_FAIL_E   = (uint8) 0x0E,  /* !!! 0x0E DO NOT CHANGE THIS VALUE !!! */
    RBA_IOEXTCJ135_DSPMODE_UNUSED_E = (uint8) 0x10   /* !!! 0x10 DO NOT CHANGE THIS VALUE !!! */
} rba_IoExtCj135_DspMode_ten;

/* union definition for debug purposes (a structure would be sufficient for normal operation */
typedef union
{
    struct
    {
        uint16 reg_au16[RBA_IOEXTCJ135_NUM_REG_CHS];
        uint16 actmode_u16;
        uint16 virtual_u16;
    } reg_st;
    struct
    {
        RBA_IOEXTCJ135_DSP_MIRROR
        uint16 actmode_u16;
        uint16 virtual_u16;
    } dsp_st;
} rba_IoExtCj135_RegBank_tun;                /* union for DSP mirror data */


#ifdef RBA_IOEXTCJ135_DISCRETE_DIAG

/* heal counter start value */
#define RBA_IOEXTCJ135_CT_HEAL           10u

/* maximum number of diagnosis Timeout Interrupts */
#define RBA_IOEXTCJ135_CT_DIAIRQ_TIMEOUT 3u

/* since the correct bit position ICU_PINSTATE_POS 0 is located to private header of ICU
   the define BIT0 (1 << 0) is used here for extracting the Pin state/level */
#define RBA_IOEXTCJ135_ICU_PINSTATE_POS (uint8) 0
#define RBA_IOEXTCJ135_ICU_PINSTATE_MSK (uint8)((uint8)1 << RBA_IOEXTCJ135_ICU_PINSTATE_POS)

/* do not change the order of any of the enumerators */
typedef enum
{
    RBA_IOEXTCJ135_DIA_IRQ_NONE_E   = (uint8) 0x00, /* IRQ not triggered (INIT condition)        0x00 */
    RBA_IOEXTCJ135_DIA_IRQ_FAIL_E   = (uint8) 0x01, /* IRQ time out detected failure             0x01 */
    RBA_IOEXTCJ135_DIA_IRQ_RDY_E    = (uint8) 0x02, /* IRQ ready for new measurement             0x02 */
    RBA_IOEXTCJ135_DIA_IRQ_PROC_E   = (uint8) 0x04, /* IRQ result proceeded                      0x04 */
    RBA_IOEXTCJ135_DIA_IRQ_DONE_E   = (uint8) 0x08, /* IRQ evaluation done                       0x08 */
    RBA_IOEXTCJ135_DIA_IRQ_OL_E     = (uint8) 0x10, /* IRG request for OL detection              0x10 */
    RBA_IOEXTCJ135_DIA_IRQ_SCG_E    = (uint8) 0x20, /* IRG request for SCG detection             0x20 */
    RBA_IOEXTCJ135_DIA_IRQ_SCB_E    = (uint8) 0x40, /* IRG request for SCB detection             0x40 */
    RBA_IOEXTCJ135_DIA_IRQ_DIAREQ_E = (uint8) 0x80  /* IRG Diag request                          0x80 */
} rba_IoExtCj135_stDiaIrq_ten;

typedef enum
{
    RBA_IOEXTCJ135_DIA_SIG_INIT_E    = (uint8) 0x00, /* DIAG signal INIT state                   0x00 */
    RBA_IOEXTCJ135_DIA_SIG_UNKN_E    = (uint8) 0x01, /* DIAG signal unknown                      0x01 */
    RBA_IOEXTCJ135_DIA_SIG_OK_E      = (uint8) 0x02, /* DIAG signal in range                     0x02 */
    RBA_IOEXTCJ135_DIA_SIG_0_E       = (uint8) 0x04, /* DIAG signal 0% duty                      0x04 */
    RBA_IOEXTCJ135_DIA_SIG_100_E     = (uint8) 0x08, /* DIAG signal 100% duty                    0x08 */
    RBA_IOEXTCJ135_DIA_SIG_OUT_MIN_E = (uint8) 0x10, /* DIAG signal out of range minimum pulse   0x10 */
    RBA_IOEXTCJ135_DIA_SIG_OUT_MAX_E = (uint8) 0x20  /* DIAG signal out of range maximum pulse   0x20 */

} rba_IoExtCj135_stDiaSig_ten;

typedef enum
{
    RBA_IOEXTCJ135_DIA_OK_E         = (uint8) 0x00, /* No Error           0x00              0000 0000b */
    RBA_IOEXTCJ135_DIA_SCB_E        = (uint8) 0x01, /* Error SCB detected 0x01              0000 0001b */
    RBA_IOEXTCJ135_DIA_SCG_E        = (uint8) 0x02, /* Error SCG detected 0x02              0000 0010b */
    RBA_IOEXTCJ135_DIA_SCB_SCG_E    = (uint8) 0x03, /* Error suspecting SCB or SCG 0x03     0000 0011b */
                                      /*    RBA_IOEXTCJ135_DIA_SCB_E
                                          | RBA_IOEXTCJ135_DIA_SCG_E                                   */
    RBA_IOEXTCJ135_DIA_OL_E         = (uint8) 0x08, /* Error OL  detected 0x08              0000 1000b */
    RBA_IOEXTCJ135_DIA_SCB_OL_E     = (uint8) 0x09, /* Error suspecting SCB or OL 0x09      0000 1001b */
                                      /*    RBA_IOEXTCJ135_DIA_SCB_E
                                          | RBA_IOEXTCJ135_DIA_OL_E                                    */
    RBA_IOEXTCJ135_DIA_SCG_OL_E     = (uint8) 0x0A, /* Error suspecting SCG or OL 0x0A      0000 1010b */
                                      /*    RBA_IOEXTCJ135_DIA_SCG_E
                                          | RBA_IOEXTCJ135_DIA_OL_E                                    */
    RBA_IOEXTCJ135_DIA_SCB_SCG_OL_E = (uint8) 0x0B  /* Error suspecting All 0x0B            0000 1011b */
                                      /*    RBA_IOEXTCJ135_DIA_SCB_E
                                          | RBA_IOEXTCJ135_DIA_SCG_E
                                          | RBA_IOEXTCJ135_DIA_OL_E */
} rba_IoExtCj135_typeDiag_ten;

typedef struct
{
    uint32                       tiIcuPls_u32;        /* measured pulse length of diagnosis signal        */
    uint32                       tiTstPlsAct_u32;     /* read test pulse duration active                  */
    uint32                       tiTstPlsIdle_u32;    /* read test pulse duration idle                    */
    rba_IoSigDio_stSignal_tu8    st_RdPin_Scb_Irq_u8; /* pin state at IRQ 1 (SCB Test)                    */
    rba_IoSigDio_stSignal_tu8    st_RdPin_Scg_Irq_u8; /* pin state at IRQ 2 (SCG Test used for Test pulse)*/
    rba_IoSigDio_stSignal_tu8    st_RdPin_Ol_Irq_u8;  /* pin state at IRQ 3 (OL Test)                     */
    rba_IoExtCj135_typeDiag_ten  stDiaResult_en;      /* diagnosis result                                 */
    rba_IoExtCj135_typeDiag_ten  stDiaResultLast_en;  /* last diagnosis result                            */
    rba_IoExtCj135_stDiaIrq_ten  stDiagIrq_en;        /* state of diagnosis IRQ                           */
    rba_IoExtCj135_stDiaSig_ten  stSigScbScgIrq_en;   /* diagnosis signal type at SCB or SCG detection    */
    rba_IoExtCj135_stDiaSig_ten  stSigOlIrq_en;       /* diagnosis signal type at OL detection            */
    rba_IoExtCj135_stDiaSig_ten  stSigPpty_en;        /* signal property for last executed signal         */
    rba_IoExtCj135_stDiaSig_ten  stSigPptyLast_en;    /* cpy signal property for prev. programmed signal  */
    uint16                       ctOutSigIvl_u16;     /* sig out of range measurement trigger interval    */
    uint8                        ctHeal_u8;           /* heal counter                                     */
    uint8                        ctIcuPer_u8;         /* measured period length                           */
    boolean                      st2NdTestPulse_b;    /* Second test-pulse request triggered              */
    boolean                      stStgOutProtEn_b;    /* Power stage protection enabled                   */
    boolean                      stStgOff_b;          /* Power stage switched off indicator               */
    boolean                      stOutSigTst_b;       /* sig out of range measurement trigger interval    */
} rba_IoExtCj135_diaBuffStore_tst;

#endif

/* typedef for runtime structure */
typedef struct
{
    uint32 tiHighUs_u32;                     /* High pulse time in us                          */
    uint32 tiLowUs_u32;                      /* Low pulse time in us                           */
    uint32 tiPeriodUs_u32;                   /* Period duration in us                          */
#ifdef RBA_IOEXTCJ135_ADC_CFG
    uint32 tiAdcTrigMinUs_u32;               /* ADC Trigger minimum duration                   */
    uint32 tiAdcTrigOfsUs_u32;               /* ADC Trigger offset from end of pulse           */
#endif
    uint32 tiLastHighUs_u32;                 /* Last High pulse time in us                     */
    uint32 tiLastLowUs_u32;                  /* Last Low pulse time in us                      */
    sint32 tiDevPlsLenUs_s32;                /* deviation between des. pulse and limited pulse */
    uint16 rDtyDesired_u16;                  /* duty cycle desired by DE                       */
    uint16 tiSftOfsEnterUs_u16;              /* slope shift offset when enter forbidden area   */
    uint16 tiSftOfsLeaveUs_u16;              /* slope shift offset when leave forbidden area   */
    uint16 tiTstPlsActUs_u16;                /* test pulse duration active                     */
    uint16 tiTstPlsIdleUs_u16;               /* test pulse duration idle                       */
    uint16 tiDlyUs_u16;                      /* desired delay for sync PWM                     */
    uint8  slpSftIdx_u8;                     /* slope shift data table index (store last val)  */
    rba_IoExtCj135_Mode_ten  currMode_en;    /* current mode of CJ135                          */
    rba_Gtm_SyncPwm_Mode_ten htrMode_en;     /* current heater mode (async or sync)            */
} rba_IoExtCj135_HtrPwm_tst;

typedef struct
{
    uint32 tiPlsDesiredUs_u32;               /* desired pulse length                           */
    uint32 tiPlsAveragedUs_u32;              /* averaged plus duration                         */
    uint16 tiPlsModuloUs_u16;                /* heater signal modulo pulse duration            */
    uint16 tiMaxUs_u16;                      /* maximum pulse length of one interval           */
    uint8  ctInterval_u8;                    /* number of cj135 measurement intervals / duty   */
    uint8  ctSpan_u8;                        /* sync PWM span counter                          */
} rba_IoExtCj135_HtrPwmDbg_tst;

typedef struct
{
    const uint16 swtOnBa_cau16[RBA_IOEXTCJ135_HTRTBL_SIZE_SWTON_BA];
    const uint16 swtOnRcOffBa_cau16[RBA_IOEXTCJ135_HTRTBL_SIZE_SWTON_RCOFF_BA];
    const uint16 swtOnCa_cau16[RBA_IOEXTCJ135_HTRTBL_SIZE_SWTON_CA];
    const uint16 swtOnRcOffCa_cau16[RBA_IOEXTCJ135_HTRTBL_SIZE_SWTON_RCOFF_CA];
    const uint16 warmUp_cau16[RBA_IOEXTCJ135_HTRTBL_SIZE_WARMUP];
    const uint16 norm1_cau16[RBA_IOEXTCJ135_HTRTBL_SIZE_NORM1];
    const uint16 norm2_cau16[RBA_IOEXTCJ135_HTRTBL_SIZE_NORM2];
    const uint16 norm3_cau16[RBA_IOEXTCJ135_HTRTBL_SIZE_NORM3];
} rba_IoExtCj135_HtrTbl_tst;

/* !!! DO NOT CHANGE THIS ORDER !!! */
/* states for test pulse generation */
typedef enum
{
    RBA_IOEXTCJ135_TSTPLS_NONE_E  = 0x00,  /* !!! 0x00 DO NOT CHANGE THIS VALUE !!! */
    RBA_IOEXTCJ135_TSTPLS_DONE_E  = 0x01,  /* !!! 0x01 DO NOT CHANGE THIS VALUE !!! */
    RBA_IOEXTCJ135_TSTPLS_DIAG_E  = 0x02,  /* !!! 0x02 DO NOT CHANGE THIS VALUE !!! */
    RBA_IOEXTCJ135_TSTPLS_EXEC_E  = 0x03,  /* !!! 0x03 DO NOT CHANGE THIS VALUE !!! */
    RBA_IOEXTCJ135_TSTPLS_RUN_E   = 0x04,  /* !!! 0x04 DO NOT CHANGE THIS VALUE !!! */
    RBA_IOEXTCJ135_TSTPLS_SET_E   = 0x05,  /* !!! 0x05 DO NOT CHANGE THIS VALUE !!! */
    RBA_IOEXTCJ135_TSTPLS_REQ_E   = 0x06   /* !!! 0x06 DO NOT CHANGE THIS VALUE !!! */
} rba_IoExtCj135_TstPlsState_ten;

typedef enum
{
    RBA_IOEXTCJ135_UNKNOWN_E      = 0x00,  /* !!! 0x00 DO NOT CHANGE THIS VALUE !!! */
    RBA_IOEXTCJ135_CJ135_BA_E     = 0x01,  /* !!! 0x01 DO NOT CHANGE THIS VALUE !!! */
    RBA_IOEXTCJ135_CJ135_CA_E     = 0x02,  /* !!! 0x02 DO NOT CHANGE THIS VALUE !!! */
    RBA_IOEXTCJ135_CJ135_DA_E     = 0x03,  /* !!! 0x03 DO NOT CHANGE THIS VALUE !!! */
    RBA_IOEXTCJ135_CJ135_EA_E     = 0x04,  /* !!! 0x04 DO NOT CHANGE THIS VALUE !!! */
    RBA_IOEXTCJ135_CJ136_DEVICE_E = 0x05,  /* !!! 0x05 DO NOT CHANGE THIS VALUE !!! */
    RBA_IOEXTCJ135_NUM_ICSTEPS_E  = 0x06   /* Number of supported ASIC's            */
} rba_IoExtCj135_IcSteps_ten;

#define  RBA_IOEXTCJ135_START_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H

extern VAR(rba_IoExtCj135_IcSteps_ten, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_ChipStep_aen[RBA_IOEXTCJ135_MAX_NUM_DEV];

#define  RBA_IOEXTCJ135_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H

#define  RBA_IOEXTCJ135_START_SEC_VAR_CLEARED_8
#include RBA_IOEXTCJ135_MEMMAP_H

extern VAR(uint8, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_Rev_au8[RBA_IOEXTCJ135_MAX_NUM_DEV];
extern VAR(uint8, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_HWRev_au8[RBA_IOEXTCJ135_MAX_NUM_DEV];
extern VAR(uint8, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_ChipId_au8[RBA_IOEXTCJ135_MAX_NUM_DEV];
extern VAR(uint8, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_CntIrqMon_u8;
extern VAR(uint8, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_CntIntIrqMon_u8;
extern VAR(rba_IoExtCj135_DiagStReg_tst,  RBA_IOEXTCJ135_VAR) rba_IoExtCj135_DiagStatus_Reg_ast[RBA_IOEXTCJ135_MAX_NUM_DEV][RBA_IOEXTCJ135_NUMBUF];

#define  RBA_IOEXTCJ135_STOP_SEC_VAR_CLEARED_8
#include RBA_IOEXTCJ135_MEMMAP_H

#define  RBA_IOEXTCJ135_START_SEC_VAR_CLEARED_16
#include RBA_IOEXTCJ135_MEMMAP_H

extern VAR(uint16, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_Req_Virtual_au16[RBA_IOEXTCJ135_MAX_NUM_DEV];
extern VAR(uint16, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_Reg_KeepAlive_au16[RBA_IOEXTCJ135_MAX_NUM_DEV];

#define  RBA_IOEXTCJ135_STOP_SEC_VAR_CLEARED_16
#include RBA_IOEXTCJ135_MEMMAP_H

#define  RBA_IOEXTCJ135_START_SEC_VAR_CLEARED_32
#include RBA_IOEXTCJ135_MEMMAP_H

extern VAR(uint32, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_RegBnkSeq_Req_au32[RBA_IOEXTCJ135_MAX_NUM_DEV];

#define  RBA_IOEXTCJ135_STOP_SEC_VAR_CLEARED_32
#include RBA_IOEXTCJ135_MEMMAP_H

#define  RBA_IOEXTCJ135_START_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H

extern VAR(rba_IoExtCj135_Rst_ten,        RBA_IOEXTCJ135_VAR) rba_IoExtCj135_RstCtrl_en;
extern VAR(rba_IoExtCj135_IrqMon_ten,     RBA_IOEXTCJ135_VAR) rba_IoExtCj135_IrqErr_en;
extern VAR(rba_IoExtCj135_BnkSwtSt_ten,   RBA_IOEXTCJ135_VAR) rba_IoExtCj135_EvalBankSwErr_aen[RBA_IOEXTCJ135_MAX_NUM_DEV];
extern VAR(rba_IoExtCj135_SysState_ten,   RBA_IOEXTCJ135_VAR) rba_IoExtCj135_SysState_en;
extern VAR(rba_IoExtCj135_RegFail_ten,    RBA_IOEXTCJ135_VAR) rba_IoExtCj135_ChipError_aen[RBA_IOEXTCJ135_MAX_NUM_DEV][RBA_IOEXTCJ135_CHIPERR_NUMVAL_E];
extern VAR(rba_IoExtCj135_DiaReq_ten,     RBA_IOEXTCJ135_VAR) rba_IoExtCj135_DiaReq_aen[RBA_IOEXTCJ135_MAX_NUM_DEV];
extern VAR(rba_IoExtCj135_ChipSt_ten,     RBA_IOEXTCJ135_VAR) rba_IoExtCj135_ChipState_aen[RBA_IOEXTCJ135_MAX_NUM_DEV];
extern VAR(rba_IoExtCj135_SetReq_ten,     RBA_IOEXTCJ135_VAR) rba_IoExtCj135_SetReq_aen[RBA_IOEXTCJ135_MAX_NUM_DEV];
extern VAR(rba_IoExtCj135_RegBank_tun,    RBA_IOEXTCJ135_VAR) rba_IoExtCj135_DspMirror_aun[RBA_IOEXTCJ135_MAX_NUM_DEV][RBA_IOEXTCJ135_NUMBUF];
extern VAR(rba_IoExtCj135_TStmp_tst,      RBA_IOEXTCJ135_VAR) rba_IoExtCj135_TiTStmp_st;
extern VAR(rba_IoExtCj135_RegBankInf_tst, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_RegBnk_ast[RBA_IOEXTCJ135_MAX_NUM_DEV][RBA_IOEXTCJ135_NUMBUF];
extern VAR(rba_IoExtCj135_RamMeasInf_tst, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_RamMeas_Info_ast[RBA_IOEXTCJ135_MAX_NUM_DEV][RBA_IOEXTCJ135_NUMBUF];

#define  RBA_IOEXTCJ135_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H


#ifdef RBA_IOEXTCJ135_CFG_DEBUG

#define  RBA_IOEXTCJ135_START_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H

extern VAR(rba_IoExtCj135_DebugTStmp_tst, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_Debug_st;

#define  RBA_IOEXTCJ135_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H

#endif

/*********************************************************************************************************************/

#define  RBA_IOEXTCJ135_START_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H

extern CONST(rba_IoExtCj135_Pb_tst, RBA_IOEXTCJ135_CONST) rba_IoExtCj135_Pb_cast[RBA_IOEXTCJ135_NUM_PB];

#define  RBA_IOEXTCJ135_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H


#define  RBA_IOEXTCJ135_START_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H

extern P2CONST(rba_IoExtCj135_Pb_tst, AUTOMATIC, RBA_IOEXTCJ135_APPL_CONST) rba_IoExtCj135_Pb_pcst;

#define  RBA_IOEXTCJ135_STOP_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H

#define  RBA_IOEXTCJ135_START_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H

#ifdef RBA_IOEXTCJ135_CFG_DEBUG
extern VAR(rba_IoExtCj135_HtrPwmDbg_tst,    RBA_IOEXTCJ135_VAR) rba_IoExtCj135_CfgHtrDbg_ast[RBA_IOEXTCJ135_MAX_NUM_DEV];
#endif

extern VAR(rba_IoExtCj135_HtrPwm_tst,       RBA_IOEXTCJ135_VAR) rba_IoExtCj135_CfgHtr_ast[RBA_IOEXTCJ135_MAX_NUM_DEV];
extern VAR(rba_IoExtCj135_TstPlsState_ten,  RBA_IOEXTCJ135_VAR) rba_IoExtCj135_TstPlsReq_aen[RBA_IOEXTCJ135_MAX_NUM_DEV];

#ifdef RBA_IOEXTCJ135_DISCRETE_DIAG
extern VAR(rba_IoExtCj135_diaBuffStore_tst, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_stDiaBuf_ast[RBA_IOEXTCJ135_MAX_NUM_DEV];
#endif

#define  RBA_IOEXTCJ135_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H

#define  RBA_IOEXTCJ135_START_SEC_VAR_CLEARED_BOOLEAN
#include RBA_IOEXTCJ135_MEMMAP_H

extern VAR(boolean, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_CfgHtrAvgOn_b;
extern VAR(boolean, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_IntSyncIrqOn_b;

#ifdef RBA_IOEXTCJ135_DISCRETE_DIAG
extern VAR(boolean, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_stQueueEmpty_b;
#endif

#define  RBA_IOEXTCJ135_STOP_SEC_VAR_CLEARED_BOOLEAN
#include RBA_IOEXTCJ135_MEMMAP_H

#define  RBA_IOEXTCJ135_START_SEC_VAR_CLEARED_8
#include RBA_IOEXTCJ135_MEMMAP_H

extern VAR(uint8, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_numSpan_u8;

#ifdef RBA_IOEXTCJ135_DISCRETE_DIAG
extern VAR(volatile uint8, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_ctQueueIdx_vu8;
#endif

#define  RBA_IOEXTCJ135_STOP_SEC_VAR_CLEARED_8
#include RBA_IOEXTCJ135_MEMMAP_H

/*********************************************************************************************************************/
/* internal functions                                                                                                */
/*********************************************************************************************************************/

#define  RBA_IOEXTCJ135_START_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H

extern FUNC(boolean, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_EvalIni(const uint8 idxDev_cu8);
extern FUNC(void,    RBA_IOEXTCJ135_CODE) rba_IoExtCj135_ProcInternal(void);
extern FUNC(void,    RBA_IOEXTCJ135_CODE) rba_IoExtCj135_SoftReset(void);
extern FUNC(void,    RBA_IOEXTCJ135_CODE) rba_IoExtCj135_ToggleIntPin4Sync(void);
extern FUNC(void,    RBA_IOEXTCJ135_CODE) rba_IoExtCj135_RamBnk_Rx(const uint8 idxDev_cu8);
extern FUNC(void,    RBA_IOEXTCJ135_CODE) rba_IoExtCj135_RamBnk_Tx(const uint8 idxDev_cu8);
extern FUNC(void,    RBA_IOEXTCJ135_CODE) rba_IoExtCj135_RamBnk_Eval(const uint8 idxDev_cu8);
extern FUNC(void,    RBA_IOEXTCJ135_CODE) rba_IoExtCj135_ChipState_RamFail(const uint8 idxDev_cu8);
extern FUNC(void,    RBA_IOEXTCJ135_CODE) rba_IoExtCj135_RamSearch(const uint8 idxDev_cu8);

extern FUNC(uint8, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_GetRamMeas_SwtOn( CONSTP2VAR(uint16, AUTOMATIC, RBA_IOEXTCJ135_APPL_DATA) addr_cpu16
                                                                        ,const rba_IoExtCj135_MeasVal_ten ramIdx_en
                                                                        ,const uint8 idxEvalRamBuf_cu8
                                                                        ,const uint8 idxDev_cu8
                                                                       );

extern FUNC(uint8, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_GetRamMeas_WrmUp( CONSTP2VAR(uint16, AUTOMATIC, RBA_IOEXTCJ135_APPL_DATA) addr_cpu16
                                                                        ,const rba_IoExtCj135_MeasVal_ten ramIdx_en
                                                                        ,const uint8 idxEvalRamBuf_cu8
                                                                        ,const uint8 idxDev_cu8
                                                                       );

extern FUNC(uint8, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_GetRamMeas_Normal1( CONSTP2VAR(uint16, AUTOMATIC, RBA_IOEXTCJ135_APPL_DATA) addr_cpu16
                                                                          ,const rba_IoExtCj135_MeasVal_ten ramIdx_en
                                                                          ,const uint8 idxEvalRamBuf_cu8
                                                                          ,const uint8 idxDev_cu8
                                                                         );

extern FUNC(uint8, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_GetRamMeas_Normal2( CONSTP2VAR(uint16, AUTOMATIC, RBA_IOEXTCJ135_APPL_DATA) addr_cpu16
                                                                          ,const rba_IoExtCj135_MeasVal_ten ramIdx_en
                                                                          ,const uint8 idxEvalRamBuf_cu8
                                                                          ,const uint8 idxDev_cu8
                                                                         );

extern FUNC(uint8, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_GetRamMeas_Normal3( CONSTP2VAR(uint16, AUTOMATIC, RBA_IOEXTCJ135_APPL_DATA) addr_cpu16
                                                                          ,const rba_IoExtCj135_MeasVal_ten ramIdx_en
                                                                          ,const uint8 idxEvalRamBuf_cu8
                                                                          ,const uint8 idxDev_cu8
                                                                         );

extern FUNC(void, RBA_IOEXTCJ135_CODE)  rba_IoExtCj135_RegBnk_Tx(const uint8 idxDev_cu8);
extern FUNC(void, RBA_IOEXTCJ135_CODE)  rba_IoExtCj135_RegBnk_EvalRx(const uint8 idxDev_cu8);
extern FUNC(void, RBA_IOEXTCJ135_CODE)  rba_IoExtCj135_EvalTStmp(const uint32 tiTimeStamp_cu32);
extern FUNC(rba_IoExtCj135_SysState_ten, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_DiagStatusReg_Eval(rba_IoExtCj135_SysState_ten stActSysState_en);
extern FUNC(void, RBA_IOEXTCJ135_CODE)  rba_IoExtCj135_DiagStatusReg_Tx(void);
extern FUNC(void, RBA_IOEXTCJ135_CODE)  rba_IoExtCj135_InterruptMon(void);

extern FUNC(void, RBA_IOEXTCJ135_CODE)  rba_IoExtCj135_Htr_TstPulse( const uint8  idxDev_cu8 );

extern FUNC(void, RBA_IOEXTCJ135_CODE)  rba_IoExtCj135_Htr_SetMode ( const rba_IoExtCj135_Mode_ten newMode_cen
                                                                    ,const uint8 idxDev_cu8
                                                                   );

extern FUNC(void, RBA_IOEXTCJ135_CODE)  rba_IoExtCj135_Htr_SetDuty ( const uint8 idxDev_cu8 );

#ifdef RBA_IOEXTCJ135_DISCRETE_DIAG

extern FUNC(void, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_DiagHtrStg( const uint8 idxDev_cu8
                                                                 ,uint32 *    tiPlsUs_pu32
                                                                );

extern FUNC(void, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_DiagHtrExecQueue(void);

extern FUNC(Std_ReturnType, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_CdrvGetDiagInfo( rba_IoExtCj135_cdrv_idSignal_u16 idSignal_u16
                                                                                ,uint32 *DiagInfo_pu32
                                                                               );
#endif

#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H

/* #endif #if (RBA_IOEXTCJ135_MAX_NUM_DEV > 0) */
#endif

/* #endif #ifndef RBA_IOEXTCJ135_PRV_H */
#endif

/*! @} */
