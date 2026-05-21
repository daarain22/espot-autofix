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

#ifndef SPI_PRV_H
#define SPI_PRV_H

/*
 ***********************************************************************************************************************
 * Includes
 ***********************************************************************************************************************
*/

#include "Mcu.h"

#if (SPI_DEV_ERROR_DETECT == STD_ON)
#include "Det.h"
#endif

#include "rba_Reg.h"

#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)

#include RBA_REG_QSPI_H
#include RBA_REG_SRC_H

#elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

#include RBA_REG_DSPI_H
#if ((SPI_LEVEL_DELIVERED == 1u) || (SPI_LEVEL_DELIVERED == 2u))
#include RBA_REG_INTC_H
#endif

#else
#error "Machine family not supported"
#endif

// rba_Dma and rba_MemLay are only used if asynchronous mode is enabled
#if ((SPI_LEVEL_DELIVERED == 1u) || (SPI_LEVEL_DELIVERED == 2u))
#include RBA_REG_DMA_H
#include "rba_Dma.h"
#include "rba_MemLay.h"
#endif

#ifdef SPI_CFG_ENA_CS_EMULN
#include "Dio.h"
#endif

#include "Spi_Cfg_Prv.h"


/*
 ***********************************************************************************************************************
 * Defines/Macros
 ***********************************************************************************************************************
*/

#define SPI_CFG_NR_PRIO                 4u      //!< Define the number of priority levels - AUTOSAR specifies 4 levels.

// states of SPI handler/driver
#define SPI_PRV_ST_UNINIT               0u
#define SPI_PRV_ST_IDLE                 1u
#define SPI_PRV_ST_SYNC_BUSY            2u
#define SPI_PRV_ST_ASYNC_CHK_QUE        3u
#define SPI_PRV_ST_ASYNC_STRT_JOB       4u
#define SPI_PRV_ST_ASYNC_STRT_CH        5u
#define SPI_PRV_ST_ASYNC_FIN_CH         6u
#define SPI_PRV_ST_ASYNC_FIN_JOB_SEQ    7u
#define SPI_PRV_ST_ASYNC_PROC_CS_EMU    8u


#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)

// transfer type macros
// -> value is directly used to program the DMA channel data width (bit field CHDW of DMA register CHCFGR)
#define SPI_PRV_TRF_TYP_UINT8           0u      // DMA channel data width = 8bit
#define SPI_PRV_TRF_TYP_UINT16          1u      // DMA channel data width = 16bit
#define SPI_PRV_TRF_TYP_UINT32          2u      // DMA channel data width = 32bit

#define SPI_PRV_IDX_PHY_HWUNIT_INVLD    0xFFu

#elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

// size of buffer used to prepare the transmit data for data width > 16bit
// ToDo make it configurable?
#define SPI_CFG_SIZE_PREP_BUF           20u

// transfer type macros
// -> value is used for the destination address offset (DOFF) for DMA Rx channel
// -> the most significant bit indicates that the data width is 32 bit (requires special treatment)
#define SPI_PRV_TRF_TYP_UINT8           0x01u   // 1 byte offset
#define SPI_PRV_TRF_TYP_UINT16          0x02u   // 2 byte offset
#define SPI_PRV_TRF_TYP_UINT32          0x04u   // 4 byte offset
#define SPI_PRV_TRF_TYP_UINT32_DW32     0x84u   // data width is 32 bit
#define SPI_PRV_TRF_TYP_DOFF_MSK        0x07u   // mask to get the DOFF value
#define SPI_PRV_TRF_TYP_INVLD           0xFFu   // invalid marker to initialize previous transfer type

#else
#error "Machine family not supported"
#endif


/*
 ***********************************************************************************************************************
 * Type definitions
 ***********************************************************************************************************************
*/

//! \brief This data type is used to store a job configuration.
typedef struct
{
    void (* xJobEndNotif_pfct)(void);           //!< Pointer to job end notification function.
    Spi_DftDataType         xDftData_uo;        //!< Job specific default data.
    uint16                  idxChList_u16;      //!< Reference to the channel list for this job.
    uint8                   nrChs_u8;           //!< Number of entries in the channel list.
    uint8                   idxPrio_u8;         //!< Job priority (from 0:low to 3:high).
    Spi_HWUnitType          idxHwUnit_u8;       //!< Hardware unit this job is executed on.
    uint8                   idxDevCfg_u8;       //!< Device configuration used for this job.
} Spi_Prv_xJobCfg_tst;


//! \brief This data type is used to store a sequence configuration.
typedef struct
{
    void (* xSeqEndNotif_pfct)(void);           //!< Pointer to sequence end notification function.
    uint16                  idxDpdtSeqList_u16; //!< Reference to the dependent sequence list for this sequence.
    uint16                  idxJobList_u16;     //!< Reference to the job list for this sequence.
    uint8                   nrJobs_u8;          //!< Number of entries in the job list.
    boolean                 stIntrptSeq_b;      //!< Sequence can be interrupted between two jobs.
} Spi_Prv_xSeqCfg_tst;


//! \brief This data type is used to store sequence state information.
typedef struct
{
#ifdef SPI_CFG_MON_MAX_SEQ_LTCY
    uint32                  tiEntry_u32;        //!< Timestamp when sequence is entered into queue.
#endif
#if ((SPI_LEVEL_DELIVERED == 1u) || (SPI_LEVEL_DELIVERED == 2u))
    Spi_SequenceType        idxNextSeq_uo;      //!< Reference to next sequence in list.
#endif
    uint8                   idxJobList_u8;      //!< Current job list index.
    uint8                   xSeqRes_u8;         //!< Current result of this sequence.
} Spi_Prv_xSeqSt_tst;


#if ((SPI_LEVEL_DELIVERED == 1u) || (SPI_LEVEL_DELIVERED == 2u))
//! \brief This data type is used to store the start and end anchors of the queues
typedef struct
{
    Spi_SequenceType        idxStrt_uo;         //!< Reference to the start of the queue.
    Spi_SequenceType        idxEnd_uo;          //!< Reference to the end of the queue.
} Spi_Prv_xSeqAnchr_tst;
#endif


//! \brief This data type is used to store channels state information.
typedef struct
{
    const void *            dataTx_pcv;         //!< Pointer to an external transmit data buffer.
    void *                  dataRx_pv;          //!< Pointer to an external receive data buffer.
    Spi_NumberOfDataType    nrData_u16;         //!< Size of the transfer buffers in number of words.
} Spi_Prv_xExtBuf_tst;

//----------------------------------------------------------------------------------------------------------------------
// HW dependent types for IFX

#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)

//! \brief This data type is used to store hardware unit state information.
typedef struct
{
    uint32                  regBacon_u32;       //!< BACON register value used for the current job.
    Spi_SequenceType        idxSeq_uo;          //!< Current sequence number.
    Spi_JobType             idxJob_uo;          //!< Current job number.
    uint8                   idxChList_u8;       //!< Current channel list index.
    volatile uint8          stHwUnit_vu8;       //!< Current state of the HW unit (including handler).
#if ((SPI_LEVEL_DELIVERED == 1u) || (SPI_LEVEL_DELIVERED == 2u))
#ifdef SPI_CFG_ENA_CS_EMULN
    const void *            dataTx_pcv;
    Spi_DftDataType         xDftData_uo;
    Spi_NumberOfDataType    nrData_u16;
    uint16                  idxTxBuf_u16;
#endif
    uint8                   idxDmaUnitRx_u8;
    uint8                   idxDmaChRx_u8;
    uint8                   idxDmaUnitTx1_u8;
    uint8                   idxDmaChTx1_u8;
    uint8                   idxDmaUnitTx2_u8;
    uint8                   idxDmaChTx2_u8;
    boolean                 stLstCh_b;
#endif
#ifdef SPI_CFG_ENA_CS_EMULN
    uint16                  tiInactDlyTicks_u16;
    Dio_ChannelType         idDio_u16;
    Dio_LevelType           xDioSelLvl_u8;
    Dio_LevelType           xDioDeSelLvl_u8;
    boolean                 stSngTrf_b;
    boolean                 stCsEmuln_b;
#endif
    uint8                   idxPhyHwUnit_u8;
    uint8                   xTrfTyp_u8;
} Spi_Prv_xHwUnit_tst;


// device configuration structure
typedef struct
{
    uint32                  regBacon_u32;
    uint16                  regEcon_u16;
#ifdef SPI_CFG_ENA_CS_EMULN
    uint16                  tiInactDly_u16;
    Dio_ChannelType         idDio_u16;
    Dio_LevelType           xDioSelLvl_u8;
    Dio_LevelType           xDioDeSelLvl_u8;
    boolean                 stCsEmuln_b;
#endif
    uint8                   xTrfTyp_u8;
} Spi_Prv_xDevCfg_tst;


// HW unit configuration structure
typedef struct
{
    uint32                  regGlobalcon_u32;
    uint32                  regSsoc_u32;
    uint8                   regPiselMris_u8;
    uint8                   idxPhyHwUnit_u8;
} Spi_Prv_xHwUnitCfg_tst;


#if ((SPI_LEVEL_DELIVERED == 1u) || (SPI_LEVEL_DELIVERED == 2u))
// global HW unit configuration independent of PB variant
typedef struct
{
    rba_Dma_Id_ten          idxRx_en;
    rba_Dma_Id_ten          idxTx1_en;
    rba_Dma_Id_ten          idxTx2_en;
} Spi_Prv_xGlbHwUnitCfg_tst;
#endif

//----------------------------------------------------------------------------------------------------------------------
// HW dependent types for JPD

#elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

//! \brief This data type is used to store hardware unit state information.
typedef struct
{
    rba_Reg_DSPI_tst *      adrPhyHwUnit_pst;   //!< Base address of the physical HW unit.
    Spi_SequenceType        idxSeq_uo;          //!< Current sequence number.
    Spi_JobType             idxJob_uo;          //!< Current job number.
    uint8                   idxChList_u8;       //!< Current channel list index.
    volatile uint8          stHwUnit_vu8;       //!< Current state of the HW unit (including handler).
    uint16                  regPushrCfg_u16;
#if ((SPI_LEVEL_DELIVERED == 1u) || (SPI_LEVEL_DELIVERED == 2u))
    uint32                  dataPrepBuf_au32[SPI_CFG_SIZE_PREP_BUF];
    const void *            dataTx_pcv;
    Spi_DftDataType         xDftData_uo;
    Spi_NumberOfDataType    nrData_u16;
    uint16                  idxTxBuf_u16;
    uint8                   idxDmaUnitRx_u8;
    uint8                   idxDmaChRx_u8;
    uint8                   idxDmaUnitTx_u8;
    uint8                   idxDmaChTx_u8;
    boolean                 stLstCh_b;
#if (SPI_CFG_ENA_32_BIT == STD_ON)
    boolean                 stPrepBufRld_b;
#endif
#endif
#ifdef SPI_CFG_ENA_CS_EMULN
    uint16                  tiTrailDlyTicks_u16;
    uint16                  tiInactDlyTicks_u16;
    Dio_ChannelType         idDio_u16;
    Dio_LevelType           xDioSelLvl_u8;
    Dio_LevelType           xDioDeSelLvl_u8;
    boolean                 stCsEmuln_b;
#endif
    boolean                 stSngTrf_b;
    uint8                   xTrfTyp_u8;
    uint8                   xTrfTypDoffPrev_u8;
} Spi_Prv_xHwUnit_tst;


// device configuration structure
typedef struct
{
    uint32                  regCtar_u32;
    uint16                  regPushrCfg_u16;
#ifdef SPI_CFG_ENA_CS_EMULN
    uint16                  tiTrailDly_u16;
    uint16                  tiInactDly_u16;
    Dio_ChannelType         idDio_u16;
    Dio_LevelType           xDioSelLvl_u8;
    Dio_LevelType           xDioDeSelLvl_u8;
    boolean                 stCsEmuln_b;
#endif
    uint8                   xTrfTyp_u8;
} Spi_Prv_xDevCfg_tst;


// HW unit configuration structure
typedef struct
{
    rba_Reg_DSPI_tst *      adrPhyHwUnit_pst;
    uint32                  regMcr_u32;
} Spi_Prv_xHwUnitCfg_tst;


#if ((SPI_LEVEL_DELIVERED == 1u) || (SPI_LEVEL_DELIVERED == 2u))
// global HW unit configuration independent of PB variant
typedef struct
{
    rba_Dma_Id_ten          idxRx_en;
    rba_Dma_Id_ten          idxTx_en;
    uint8                   nrSwIntrpt_u8;
#if (MCU_RB_MACHINE_TYPE == MCU_RB_ST_UC1_DEV3PLUS_C1)
    uint8                   idOsCore_u8;
#endif
} Spi_Prv_xGlbHwUnitCfg_tst;
#endif

#else
#error "Machine family not supported"
#endif

//----------------------------------------------------------------------------------------------------------------------
// type definitions for monitoring

//! \brief Data type for end notification runtime measurement
typedef struct
{
    Spi_JobType             idxJob_uo;          //!< Job index of last measured job end notification runtime.
    uint32                  tiJobEndNotif_u32;  //!< Runtime of last job end notification.
    Spi_SequenceType        idxSeq_uo;          //!< Sequence index of last measured sequence end notification runtime.
    uint32                  tiSeqEndNotif_u32;  //!< Runtime of last sequence end notification.
} Spi_Prv_xEndNotifRunTime_tst;


//! \brief Data type for trace of SPI bus
typedef struct
{
    Spi_JobType             idxJobStrt_uo;      //!< Job index of job written at start of job.
    Spi_JobType             idxJobStop_uo;      //!< Job index of job written at stop of job.
    uint32                  tiJobStrt_u32;      //!< Timestamp written at start of job.
    uint32                  tiJobStop_u32;      //!< Timestamp written at stop of job.
    Spi_ChannelType         idxChStrt_uo;       //!< Channel index of channel written at start of channel.
    Spi_ChannelType         idxChStop_uo;       //!< Channel index of channel written at stop of channel.
    uint32                  tiChStrt_u32;       //!< Timestamp written at start of channel.
    uint32                  tiChStop_u32;       //!< Timestamp written at stop of channel.
    Spi_NumberOfDataType    nrData_u16;         //!< Number of data send by the current channel
} Spi_Prv_xTraceBus_tst;


//! \brief Data type for trace of SPI sequences
typedef struct
{
    Spi_SequenceType        idxSeqPnd_uo;       //!< Sequence index of sequence written at start of sequence.
    Spi_SequenceType        idxSeqFin_uo;       //!< Sequence index of sequence written at stop of sequence.
    uint32                  tiSeqPnd_u32;       //!< Timestamp written at start of sequence.
    uint32                  tiSeqFin_u32;       //!< Timestamp written at stop of sequence.
} Spi_Prv_xTraceSeq_tst;


//! \brief Data type for monitoring of sequence latency
typedef struct
{
    uint32                  tiMaxLtcy_u32;      //!< Maximum latency found for queue associated to the array element.
    uint16                  tiMaxLtcyUs_u16;    //!< Maximum latency in microseconds.
    Spi_SequenceType        idxSeq_uo;          //!< Sequence index for which maximum latency is found.
} Spi_Prv_xMonSeqLtcy_tst;


/*
 ***********************************************************************************************************************
 * Extern declarations
 ***********************************************************************************************************************
*/

#if ((SPI_LEVEL_DELIVERED == 1u) || (SPI_LEVEL_DELIVERED == 2u))
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern Spi_DftDataType, Spi_Prv_xRxDummy_uo);
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern uint32, Spi_Prv_xTxInterBuf_au32[SPI_ABS_MAX_HWUNIT][2]);
#endif
#endif

#define  SPI_START_SEC_CONST_FAST_UNSPECIFIED
#include "Spi_Cfg_MemMap.h"

extern const Spi_NumberOfDataType Spi_Prv_xChCfg_aacou[Spi_Cfg_nrPbCfg_e][SPI_ABS_MAX_CHANNEL];
extern const Spi_Prv_xJobCfg_tst Spi_Prv_xJobCfg_aacst[Spi_Cfg_nrPbCfg_e][SPI_ABS_MAX_JOB];
extern const Spi_Prv_xSeqCfg_tst Spi_Prv_xSeqCfg_aacst[Spi_Cfg_nrPbCfg_e][SPI_ABS_MAX_SEQUENCE];
extern const Spi_ChannelType Spi_Prv_xChList_acuo[];
extern const Spi_JobType Spi_Prv_xJobList_acuo[];
extern const Spi_SequenceType Spi_Prv_xDpdtSeqList_acuo[];

#define  SPI_STOP_SEC_CONST_FAST_UNSPECIFIED
#include "Spi_Cfg_MemMap.h"

//----------------------------------------------------------------------------------------------------------------------

#define  SPI_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
#include "Spi_Cfg_MemMap.h"

extern const Spi_NumberOfDataType * Spi_Prv_xChCfg_pcou;
extern const Spi_Prv_xJobCfg_tst * Spi_Prv_xJobCfg_pcst;
extern const Spi_Prv_xSeqCfg_tst * Spi_Prv_xSeqCfg_pcst;
extern const Spi_Prv_xHwUnitCfg_tst * Spi_Prv_xHwUnitCfg_pcst;

extern Spi_Prv_xSeqSt_tst Spi_Prv_xSeqSt_ast[SPI_ABS_MAX_SEQUENCE];
extern Spi_Prv_xExtBuf_tst Spi_Prv_xExtBuf_ast[SPI_ABS_MAX_CHANNEL];
extern Spi_Prv_xHwUnit_tst Spi_Prv_xHwUnit_ast[SPI_ABS_MAX_HWUNIT];
#if ((SPI_LEVEL_DELIVERED == 1u) || (SPI_LEVEL_DELIVERED == 2u))
extern Spi_Prv_xSeqAnchr_tst Spi_Prv_xSeqAnchr_aast[SPI_ABS_MAX_HWUNIT][SPI_CFG_NR_PRIO];
#endif

extern Spi_Prv_xEndNotifRunTime_tst Spi_Prv_xEndNotifRunTime_ast[SPI_ABS_MAX_HWUNIT];
extern Spi_Prv_xMonSeqLtcy_tst Spi_Prv_xMonSeqLtcy_aast[SPI_ABS_MAX_HWUNIT][SPI_CFG_NR_PRIO];
extern Spi_Prv_xTraceBus_tst Spi_Prv_xTraceBus_ast[SPI_ABS_MAX_HWUNIT];
extern Spi_Prv_xTraceSeq_tst Spi_Prv_xTraceSeq_st;

#define  SPI_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED
#include "Spi_Cfg_MemMap.h"

//----------------------------------------------------------------------------------------------------------------------

#define  SPI_START_SEC_VAR_FAST_CLEARED_8
#include "Spi_Cfg_MemMap.h"

extern uint8 Spi_Prv_xJobRes_au8[SPI_ABS_MAX_JOB];
extern boolean Spi_Prv_stInitialized_b;
extern boolean Spi_Prv_stIntrptMode_b;

#define  SPI_STOP_SEC_VAR_FAST_CLEARED_8
#include "Spi_Cfg_MemMap.h"

//----------------------------------------------------------------------------------------------------------------------

#define  SPI_START_SEC_CONST_FAST_UNSPECIFIED
#include "Spi_Cfg_MemMap.h"

extern const Spi_Prv_xHwUnitCfg_tst Spi_Prv_xHwUnitCfg_aacst[Spi_Cfg_nrPbCfg_e][SPI_ABS_MAX_HWUNIT];
extern const Spi_Prv_xDevCfg_tst Spi_Prv_xDevCfg_acst[SPI_CFG_NUM_DEV_CFG];

#if ((SPI_LEVEL_DELIVERED == 1u) || (SPI_LEVEL_DELIVERED == 2u))
extern const Spi_Prv_xGlbHwUnitCfg_tst Spi_Prv_xGlbHwUnitCfg_acst[SPI_ABS_MAX_HWUNIT];
#endif

#define  SPI_STOP_SEC_CONST_FAST_UNSPECIFIED
#include "Spi_Cfg_MemMap.h"

//----------------------------------------------------------------------------------------------------------------------

#define  SPI_START_SEC_CODE_SLOW
#include "Spi_Cfg_MemMap.h"

extern Std_ReturnType Spi_PrvHwDpdtInit(void);

#define  SPI_STOP_SEC_CODE_SLOW
#include "Spi_Cfg_MemMap.h"

//----------------------------------------------------------------------------------------------------------------------

#define  SPI_START_SEC_CODE
#include "Spi_Cfg_MemMap.h"

#if ((SPI_LEVEL_DELIVERED == 0u) || (SPI_LEVEL_DELIVERED == 2u))
extern Std_ReturnType Spi_PrvHwDpdtTransmitChSync(Spi_HWUnitType idxHwUnit_u8,
                                                  const void * dataTx_pcv,
                                                  void * dataRx_pv,
                                                  Spi_NumberOfDataType nrData_u16,
                                                  Spi_DftDataType xDftData_uo,
                                                  boolean stLstCh_b);
#endif

extern Spi_DataType Spi_PrvHwDpdtShDwnTransmit(Spi_DataType dataTx_uo);

#if ((SPI_LEVEL_DELIVERED == 1u) || (SPI_LEVEL_DELIVERED == 2u))
extern void Spi_PrvHwDpdtChkHwUnitSt(Spi_HWUnitType idxHwUnit_u8);
#endif

#define  SPI_STOP_SEC_CODE
#include "Spi_Cfg_MemMap.h"

//----------------------------------------------------------------------------------------------------------------------

#define  SPI_START_SEC_CODE_FAST
#include "Spi_Cfg_MemMap.h"

extern void Spi_PrvHwDpdtPrepJob(Spi_HWUnitType idxHwUnit_u8,
                                 Spi_JobType idxJob_uo,
                                 boolean stSyncTrf_b);

#if ((SPI_LEVEL_DELIVERED == 1u) || (SPI_LEVEL_DELIVERED == 2u))
extern void Spi_PrvHndlr(Spi_HWUnitType idxHwUnit_u8);
extern void Spi_PrvHwDpdtTransmitChAsync(Spi_HWUnitType idxHwUnit_u8,
                                         const void * dataTx_pcv,
                                         void * dataRx_pv,
                                         Spi_NumberOfDataType nrData_u16,
                                         Spi_DftDataType xDftData_uo);
extern Std_ReturnType Spi_PrvHwDpdtChkAsyncErr(Spi_HWUnitType idxHwUnit_u8);
extern void Spi_PrvHwDpdtTrigHndlr(Spi_HWUnitType idxHwUnit_u8);
extern void Spi_PrvHwDpdtAckIntrpts(Spi_HWUnitType idxHwUnit_u8);
extern void Spi_PrvHwDpdtCsEmulnProcCh(Spi_HWUnitType idxHwUnit_u8);
extern void Spi_PrvHwDpdtCsEmulnEndCh(Spi_HWUnitType idxHwUnit_u8);
extern void Spi_PrvHwDpdtPrepTx(Spi_HWUnitType idxHwUnit_u8);
#endif

#define  SPI_STOP_SEC_CODE_FAST
#include "Spi_Cfg_MemMap.h"

//----------------------------------------------------------------------------------------------------------------------

// #ifndef SPI_PRV_H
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
