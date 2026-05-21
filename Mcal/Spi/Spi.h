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

/*!
 ***********************************************************************************************************************
 * \file Spi.h
 * \brief Public interface of the AUTOSAR SPI driver
 *
 * \par Module Description
 * SPI Description
 ***********************************************************************************************************************
 */


#ifndef SPI_H
#define SPI_H


/*
 ***********************************************************************************************************************
 * Includes
 ***********************************************************************************************************************
*/

#include "Std_Types.h"

#include "Spi_Types.h"
#include "Spi_Cfg.h"


/*
 ***********************************************************************************************************************
 * Defines/Macros
 ***********************************************************************************************************************
*/

// error codes defined by AUTOSAR
#define SPI_E_PARAM_CHANNEL                     (10u)   //!< Invalid channel parameter.
#define SPI_E_PARAM_JOB                         (11u)   //!< Invalid job parameter.
#define SPI_E_PARAM_SEQ                         (12u)   //!< Invalid sequence parameter.
#define SPI_E_PARAM_LENGTH                      (13u)   //!< Invalid length parameter.
#define SPI_E_PARAM_UNIT                        (14u)   //!< Invalid hardware unit parameter.
#define SPI_E_UNINIT                            (26u)   //!< Driver not initialized.
#define SPI_E_SEQ_PENDING                       (42u)   //!< Sequence already pending.
#define SPI_E_SEQ_IN_PROCESS                    (58u)   //!< Sequence already in process.
#define SPI_E_ALREADY_INITIALIZED               (74u)   //!< Driver already initialized.

// additional implementation specific error codes
#define SPI_E_RB_PARAM_PB_CFG_IDX               (80u)   //!< Invalid PB configuration index parameter.
#define SPI_E_RB_PARAM_IS_NULL                  (81u)   //!< Parameter is ::NULL_PTR.
#define SPI_E_RB_CH_BUF_SIZE                    (90u)   //!< Invalid channel buffer size.
#define SPI_E_RB_NO_SEQ_SDLD                    (91u)   //!< No sequence is scheduled.
#define SPI_E_RB_DMA_INVALID                    (92u)   //!< Invalid DMA configuration.
#define SPI_E_RB_HNDLR_ST_UNINIT                (100u)  //!< Handler is called but with state uninit.
#define SPI_E_RB_HNDLR_ST_IDLE                  (101u)  //!< Handler is called but with state idle.
#define SPI_E_RB_HNDLR_ST_SYNC_BUSY             (102u)  //!< Handler is called but with state synchronous busy.
#define SPI_E_RB_HNDLR_ST_INVALID               (103u)  //!< Handler is called with an invalid state.
#define SPI_E_RB_INTRPT_SRC_UKWN                (104u)  //!< Interrupt source unknown.

// AUTOSAR release version
#define SPI_AR_RELEASE_MAJOR_VERSION            (4u)    //!< AUTOSAR major version number.
#define SPI_AR_RELEASE_MINOR_VERSION            (0u)    //!< AUTOSAR minor version number.
#define SPI_AR_RELEASE_REVISION_VERSION         (2u)    //!< AUTOSAR patch version number.

// SW version
#define SPI_SW_MAJOR_VERSION                    (4u)    //!< SPI handler/driver major version number.
#define SPI_SW_MINOR_VERSION                    (22u)   //!< SPI handler/driver minor version number.
#define SPI_SW_PATCH_VERSION                    (0u)    //!< SPI handler/driver patch version number.

// API IDs defined by AUTOSAR
#define SPI_APIID_INIT                          (0u)    //!< Spi_Init() API identifier.
#define SPI_APIID_DE_INIT                       (1u)    //!< Spi_DeInit() API identifier.
#define SPI_APIID_WRITE_IB                      (2u)    //!< Spi_WriteIB() API identifier.
#define SPI_APIID_ASYNC_TRANSMIT                (3u)    //!< Spi_AsyncTransmit() API identifier.
#define SPI_APIID_READ_IB                       (4u)    //!< Spi_ReadIB() API identifier.
#define SPI_APIID_SETUP_EB                      (5u)    //!< Spi_SetupEB() API identifier.
#define SPI_APIID_GET_STATUS                    (6u)    //!< Spi_GetStatus() API identifier.
#define SPI_APIID_GET_JOB_RESULT                (7u)    //!< Spi_GetJobResult() API identifier.
#define SPI_APIID_GET_SEQUENCE_RESULT           (8u)    //!< Spi_GetSequenceResult() API identifier.
#define SPI_APIID_GET_VERSION_INFO              (9u)    //!< Spi_GetVersionInfo() API identifier.
#define SPI_APIID_SYNC_TRANSMIT                 (10u)   //!< Spi_SyncTransmit() API identifier.
#define SPI_APIID_GET_HW_UNIT_STATUS            (11u)   //!< Spi_GetHWUnitStatus() API identifier.
#define SPI_APIID_CANCEL                        (12u)   //!< Spi_Cancel() API identifier.
#define SPI_APIID_SET_ASYNC_MODE                (13u)   //!< Spi_SetAsyncMode() API identifier.
#define SPI_APIID_MAIN_FUNCTION_HANDLING        (16u)   //!< Spi_MainFunction_Handling() API identifier.

// additional implementation specific API IDs of public APIs
#define SPI_APIID_RB_SWT_TO_INTRPT              (66u)   //!< Spi_RbSwtToIntrpt_Proc() API identifier.
#define SPI_APIID_RB_SH_DWN                     (67u)   //!< Spi_RbShDwn() API identifier.
#define SPI_APIID_RB_SETUP_EB                   (68u)   //!< Spi_RbSetupEB() API identifier.
#define SPI_APIID_RB_SWT_TO_POLLING             (69u)   //!< Spi_RbSwtToPolling() API identifier.

// additional implementation specific API IDs of private APIs
#define SPI_APIID_PRV_RMV_SEQ                   (97u)   //!< Spi_PrvRmvSeq() API identifier.
#define SPI_APIID_PRV_HNDLR                     (98u)   //!< Spi_PrvHndlrq() API identifier.

// additional implementation specific API IDs of private HW dependent APIs
#define SPI_APIID_PRV_HW_DPDT_INIT              (128u)  //!< Spi_PrvHwDpdtInit() API identifier.
#define SPI_APIID_PRV_HW_DPDT_PREP_JOB          (129u)  //!< Spi_PrvHwDpdtPrepJob() API identifier.
#define SPI_APIID_PRV_HW_DPDT_TRANSMIT_CH_SYNC  (130u)  //!< Spi_PrvHwDpdtTransmitChSync() API identifier.
#define SPI_APIID_PRV_HW_DPDT_TRANSMIT_CH_ASYNC (131u)  //!< Spi_PrvHwDpdtTransmitChAsync() API identifier.
#define SPI_APIID_PRV_HW_DPDT_PREP_TX           (132u)  //!< Spi_PrvHwDpdtPrepTx() API identifier.
#define SPI_APIID_PRV_HW_DPDT_CHK_HW_UNIT_ST    (133u)  //!< Spi_PrvHwDpdtChkHwUnitSt() API identifier.
#define SPI_APIID_PRV_HW_DPDT_CHK_ASYNC_ERR     (134u)  //!< Spi_PrvHwDpdtChkAsyncErr() API identifier.
#define SPI_APIID_PRV_HW_DPDT_SH_DWN_TRANSMIT   (135u)  //!< Spi_PrvHwDpdtShDwnTransmit() API identifier.
#define SPI_APIID_PRV_HW_DPDT_TRIG_HNDLR        (136u)  //!< Spi_PrvHwDpdtTrigHndlr() API identifier.
#define SPI_APIID_PRV_HW_DPDT_ACK_INTRPTS       (137u)  //!< Spi_PrvHwDpdtAckIntrpts() API identifier.
#define SPI_APIID_PRV_HW_DPDT_CS_EMULN_PROC_CH  (138u)  //!< Spi_PrvHwDpdtCsEmulnProcCh() API identifier.
#define SPI_APIID_PRV_HW_DPDT_CS_EMULN_END_CH   (139u)  //!< Spi_PrvHwDpdtCsEmulnEndCh() API identifier.


// IDs for identification of the SPI handler/driver
#define SPI_VENDOR_ID                           (6u)    //!< Bosch vendor identifier.
#define SPI_MODULE_ID                           (83u)   //!< SPI handler/driver module identifier.
#define SPI_INSTANCE_ID                         (0u)    //!< SPI handler/driver instance identifier.


/*
 ***********************************************************************************************************************
 * Extern declarations
 ***********************************************************************************************************************
*/

// extern declarations are only present if SPI is configured
#ifdef SPI_CFG_RB_SPI_IS_CONFIGURED

//----------------------------------------------------------------------------------------------------------------------

#define  SPI_START_SEC_CODE_SLOW
#include "Spi_Cfg_MemMap.h"

extern void Spi_Init(const Spi_ConfigType * xCfg_pcen);
extern Std_ReturnType Spi_DeInit(void);

#if ((SPI_LEVEL_DELIVERED == 1u) || (SPI_LEVEL_DELIVERED == 2u))
extern void Spi_RbSwtToIntrpt_Proc(void);
extern void Spi_RbSwtToPolling(void);
#endif

#define  SPI_STOP_SEC_CODE_SLOW
#include "Spi_Cfg_MemMap.h"

//----------------------------------------------------------------------------------------------------------------------

#define  SPI_START_SEC_CODE
#include "Spi_Cfg_MemMap.h"

extern Spi_StatusType Spi_GetStatus(void);
extern Spi_JobResultType Spi_GetJobResult(Spi_JobType idxJob_uo);
extern Spi_SeqResultType Spi_GetSequenceResult(Spi_SequenceType idxSeq_uo);
extern Std_ReturnType Spi_RbTransmit(Spi_SequenceType idxSeq_uo);

#ifdef SPI_CFG_RB_SHDWN_TRANSMIT_API
extern Spi_DataType Spi_RbShDwnTransmit(Spi_DataType dataTx_uo);
#endif

#if ((SPI_LEVEL_DELIVERED == 1u) || (SPI_LEVEL_DELIVERED == 2u))
extern Std_ReturnType Spi_AsyncTransmit(Spi_SequenceType idxSeq_uo);
extern Std_ReturnType Spi_SetAsyncMode(Spi_AsyncModeType xMode_en);
extern void Spi_MainFunction_Handling(void);
extern void Spi_RbShDwn(void);
#endif

#if ((SPI_LEVEL_DELIVERED == 0u) || (SPI_LEVEL_DELIVERED == 2u))
extern Std_ReturnType Spi_SyncTransmit(Spi_SequenceType idxSeq_uo);
#endif

#if ((SPI_CHANNEL_BUFFERS_ALLOWED == 0u) || (SPI_CHANNEL_BUFFERS_ALLOWED == 2u))
extern Std_ReturnType Spi_WriteIB(Spi_ChannelType idxCh_uo, const Spi_DataType * dataBuffer_pcuo);
extern Std_ReturnType Spi_ReadIB(Spi_ChannelType idxCh_uo, Spi_DataType * dataBuffer_puo);
#endif

#if ((SPI_CHANNEL_BUFFERS_ALLOWED == 1u) || (SPI_CHANNEL_BUFFERS_ALLOWED == 2u))
extern Std_ReturnType Spi_SetupEB(Spi_ChannelType idxCh_uo,
                                  const Spi_DataType * dataTx_pcuo,
                                  Spi_DataType * dataRx_puo,
                                  Spi_NumberOfDataType nrData_u16);
#endif

#if (((SPI_CHANNEL_BUFFERS_ALLOWED == 1u) || (SPI_CHANNEL_BUFFERS_ALLOWED == 2u)) && (SPI_CFG_AR41_BUF_TYP == STD_ON))
extern Std_ReturnType Spi_RbSetupEB(Spi_ChannelType idxCh_uo,
                                    const Spi_DataBufferType * dataTx_pcuo,
                                    Spi_DataBufferType * dataRx_puo,
                                    Spi_NumberOfDataType nrData_u16);
#endif

#if (SPI_VERSION_INFO_API == STD_ON)
extern void Spi_GetVersionInfo(Std_VersionInfoType * xInfo_pst);
#endif

#if (SPI_HW_STATUS_API == STD_ON)
extern Spi_StatusType Spi_GetHWUnitStatus(Spi_HWUnitType idxHwUnit_u8);
#endif

#if ((SPI_CANCEL_API == STD_ON) && ((SPI_LEVEL_DELIVERED == 1u) || (SPI_LEVEL_DELIVERED == 2u)))
extern void Spi_Cancel(Spi_SequenceType idxSeq_uo);
#endif

#define  SPI_STOP_SEC_CODE
#include "Spi_Cfg_MemMap.h"

//----------------------------------------------------------------------------------------------------------------------

// #ifdef SPI_CFG_RB_SPI_IS_CONFIGURED
#endif

// #ifndef SPI_H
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
