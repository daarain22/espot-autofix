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

//---------------------------------------------------------------------------------------------------------------------
//! \rba_comp rba_IoExtSmp480
//! @{
//---------------------------------------------------------------------------------------------------------------------

#ifndef RBA_IOEXTSMP480_PRV_H
#define RBA_IOEXTSMP480_PRV_H

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoExtSmp480.h"

#if (RBA_IOEXTSMP480_CFG_MODULE_ACTIVE == STD_ON)

#include "rba_IoExtSmp480_Cfg_SchM.h"

#include "Spi.h"
#if ((!defined(SPI_AR_RELEASE_MAJOR_VERSION)) ||                                                                      \
              (SPI_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTSMP480_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if ((!defined(SPI_AR_RELEASE_MINOR_VERSION)) ||                                                                      \
              (SPI_AR_RELEASE_MINOR_VERSION != RBA_IOEXTSMP480_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

#include "Bfx.h"
#if ((!defined(BFX_AR_RELEASE_MAJOR_VERSION)) ||                                                                      \
              (BFX_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTSMP480_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if ((!defined(BFX_AR_RELEASE_MINOR_VERSION)) ||                                                                      \
              (BFX_AR_RELEASE_MINOR_VERSION != RBA_IOEXTSMP480_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

#if (RBA_IOEXTSMP480_CFG_DEV_ERROR_DETECT == STD_ON)
# include "Det.h"
# if ((!defined(DET_AR_RELEASE_MAJOR_VERSION)) ||                                                                     \
               (DET_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTSMP480_AR_RELEASE_MAJOR_VERSION))
#  error "AUTOSAR major version undefined or mismatched"
# endif
# if ((!defined(DET_AR_RELEASE_MINOR_VERSION)) ||                                                                     \
               (DET_AR_RELEASE_MINOR_VERSION != RBA_IOEXTSMP480_AR_RELEASE_MINOR_VERSION))
#  error "AUTOSAR minor version undefined or mismatched"
# endif
#endif

#include "rba_MemLay.h"
// No version check since rba_MemLay doesn't provide version info.

//---------------------------------------------------------------------------------------------------------------------
// Defines/Macros
//---------------------------------------------------------------------------------------------------------------------

// Service IDs
# define RBA_IOEXTSMP480_SERVICE_ID_GET_VERSION_INFO    0x01u // Service ID of the rba_IoExtSmp480_GetVersionInfo API
# define RBA_IOEXTSMP480_SERVICE_ID_INIT                0x02u // Service ID of the rba_IoExtSmp480_Init API
# define RBA_IOEXTSMP480_SERVICE_ID_INI                 0x03u // Service ID of the rba_IoExtSmp480_Ini API
# define RBA_IOEXTSMP480_SERVICE_ID_PROC                0x04u // Service ID of the rba_IoExtSmp480_Proc
# define RBA_IOEXTSMP480_SERVICE_ID_GET                 0x05u // Service ID of the rba_IoExtSmp480_Get API
# define RBA_IOEXTSMP480_SERVICE_ID_GET_RAW             0x06u // Service ID of the rba_IoExtSmp480_GetRaw API
# define RBA_IOEXTSMP480_SERVICE_ID_GET_ERROR_INFO      0x07u // Service ID of the rba_IoExtSmp480_GetErrorInfo API
# define RBA_IOEXTSMP480_SERVICE_ID_RESET               0x08u // Service ID of the rba_IoExtSmp480_Reset API
# define RBA_IOEXTSMP480_SERVICE_ID_KEEPALIVE_INI       0x09u // Service ID of the rba_IoExtSmp480_KeepAliveErrorIni API
# define RBA_IOEXTSMP480_SERVICE_ID_KEEPALIVE_RUN       0x0Au // Service ID of the rba_IoExtSmp480_KeepAliveErrorRun API

// Error codes
# define RBA_IOEXTSMP480_E_CONFIG_SIGNAL    0x00u // Configuration error: there are no signals configured
# define RBA_IOEXTSMP480_E_PARAM_CONFIG     0x01u // Parameter error: invalid pointer to configuration data
# define RBA_IOEXTSMP480_E_PARAM_NULL       0x02u // Parameter error: null pointer
# define RBA_IOEXTSMP480_E_PARAM_RANGE      0x03u // Parameter error: out of range
# define RBA_IOEXTSMP480_E_PARAM_SIGNAL     0x04u // Parameter error: invalid signal ID (out of range)
# define RBA_IOEXTSMP480_E_PARAM_SIGNAL_PB  0x05u // Parameter error: invalid signal ID (in this post-build config)
# define RBA_IOEXTSMP480_E_SPI_BUFFER_SETUP 0x10u // SPI error: setup of RAM buffer failed
# define RBA_IOEXTSMP480_E_SPI_TX           0x11u // SPI error: transmission failed
# define RBA_IOEXTSMP480_E_SEQ_NO_INIT      0x20u // Sequence error: module not initialized yet
# define RBA_IOEXTSMP480_E_SEQ_REINIT       0x21u // Sequence error: init API invoked more than once
# define RBA_IOEXTSMP480_E_SEQ_REINI        0x22u // Sequence error: ini API invoked illegaly
# define RBA_IOEXTSMP480_E_CHIP_ID_UNSUP    0x30u // Received unsupported chip ID during Ini

#define RBA_IOEXTSMP480_CHIP_ID 0x64u
#define RBA_IOEXTSMP580_CHIP_ID 0x65u  // Smp580 is the redesigned, cost optimized version of Smp480 with
                                       //        no functional changes

// Diagnostic bits in the Diag section of the received SPI data frame
//                                                               4 3 2 1 0; Priority
#define RBA_IOEXTSMP480_DIAG_GENERAL_ERROR              0x00u // 0 0 0 0 0;        1
#define RBA_IOEXTSMP480_DIAG_BOOT_ERROR                 0x03u // 0 0 0 1 1;        2
#define RBA_IOEXTSMP480_DIAG_SENSOR_MEMORY_ERROR        0x0Fu // 0 1 1 1 1;        3
#define RBA_IOEXTSMP480_DIAG_ACQUISITION_CHAIN_FAILURE  0x17u // 1 0 1 1 1;        4
#define RBA_IOEXTSMP480_DIAG_SENSOR_ELEMENT_FAILURE     0x15u // 1 0 1 0 1;        5
#define RBA_IOEXTSMP480_DIAG_PRESSURE_TOO_HIGH          0x1Du // 1 1 1 0 1;        6
#define RBA_IOEXTSMP480_DIAG_PRESSURE_TOO_LOW           0x1Eu // 1 1 1 1 0;        7
#define RBA_IOEXTSMP480_DIAG_SIGNAL_INPUT_TOO_HIGH      0x1Bu // 1 1 0 1 1;        8
#define RBA_IOEXTSMP480_DIAG_SIGNAL_INPUT_TOO_LOW       0x13u // 1 0 0 1 1;        9
#define RBA_IOEXTSMP480_DIAG_NO_ERROR                   0x0Au // 0 1 0 1 0;       10 => lowest priority

// Status bits in the SMP480's status register
#define RBA_IOXTSMP480_STATUS_REG_P_CM_ERROR          0x0040u // bit 6: Bond break detected

// Min and max values for the raw pressure/temperature data received via SPI
#define RBA_IOEXTSMP480_SPI_RAW_DATA_MIN 0u
#define RBA_IOEXTSMP480_SPI_RAW_DATA_MAX 4095u

// Number of retries for sending/receiving SPI-sequences inside Ini-function
#define RBA_IOEXTSMP480_SPI_RETRIES_IN_INI 10u

// Number of 10ms slices to wait in IniEnd after Ini
#define RBA_IOEXTSMP480_CFG_INIEND_WAIT_CNT 4u

// Number of 10ms slices to wait before the device is ready after a reset (value gotten from Gencol/AE)
#define RBA_IOEXTSMP480_CFG_RESET_WAIT_CNT 4u

// Device number for dummy signals in post-build configuration
#define RBA_IOEXTSMP480_CFG_DUMMY_DEV 0xFFu

//---------------------------------------------------------------------------------------------------------------------
// Typedefs
//---------------------------------------------------------------------------------------------------------------------

//! \brief Structure holding configuration data for one SPI channel in the Flash memory
typedef struct
{
    const Spi_ChannelType            idxChannel_cu16;  //!< Channel index
    const Spi_DataType*        const dataTx_cpcu16;    //!< Pointer to the Tx command in the Flash memory
          Spi_DataType*        const dataRx_cpu16;     //!< Pointer to the Rx buffer in the RAM
          Spi_NumberOfDataType       nrData_u16;       //!< Buffer size in bytes
}rba_IoExtSmp480_RomSpiCha_tst;

//! \brief Structure holding configuration data for one SPI channel in the RAM
typedef struct
{
    const Spi_ChannelType            idxChannel_cu16;  //!< Channel index
          Spi_DataType*        const dataTx_cpu16;     //!< Pointer to the Tx buffer in the RAM
          Spi_DataType*        const dataRx_cpu16;     //!< Pointer to the Rx buffer in the RAM
          Spi_NumberOfDataType       nrData_u16;       //!< Buffer size in bytes
}rba_IoExtSmp480_RamSpiCha_tst;

//! \brief Structure holding configuration data for one SPI sequence
typedef struct
{
    const Spi_SequenceType           idxSeq_cu16; // Sequence Index
}rba_IoExtSmp480_SpiSeq_tst;

//! \brief Enumeration of the state machine states in the cyclic process
typedef enum
{
    rba_IoExtSmp480_stIni_e = 0,
    rba_IoExtSmp480_stIniEnd_e,
    rba_IoExtSmp480_stBondBreak_e,
    rba_IoExtSmp480_stNormalOperation_e,
    rba_IoExtSmp480_stResetStart_e,
    rba_IoExtSmp480_stResetPending_e,
    rba_IoExtSmp480_stResetEnd_e
}rba_IoExtSmp480_stOperation_ten;

//! \brief Structure collecting device specific variables in the RAM
typedef struct
{
    rba_IoSigObs_stErrResult_tu32   stErrPres_u32;    //!< error status bitfield of pressure signal
    rba_IoSigObs_stErrResult_tu32   stErrTemp_u32;    //!< error status bitfield of temperature signal
    uint16                          rawPres_u16;      //!< raw pressure sensor value
    uint16                          rawTemp_u16;      //!< raw temperature sensor value
    boolean                         isPresValOk_b;    //!< summary OK state of the current pressure sensor value
    boolean                         isTempValOk_b;    //!< summary OK state of the current temperature sensor value
    rba_IoExtSmp480_stOperation_ten stOperation_en;   //!< Operation status of the SMP480 device
    boolean                         stResetRequest_b; //!< reset request variable
    uint8                           cntr_u8;          //!< counter variable for wait durations
    boolean                         spiTimeoutIni_b;  //!< spi communication timeout during ini
    uint8                           chipId_u8;        //!< chip-id of Smp480(0x64) / Smp580(0x65)
    uint8                           devRevision_u8;   //!< device-revision
}rba_IoExtSmp480_DeviceInfo_tst;

//---------------------------------------------------------------------------------------------------------------------
// Variables
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTSMP480_START_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IOEXTSMP480_CFG_MEMMAP_H

// Pointer to the selected post-build configuration data set
extern const rba_IoExtSmp480_PbConfig_tst *rba_IoExtSmp480_Prv_PbConfig_pcst;

#define  RBA_IOEXTSMP480_STOP_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IOEXTSMP480_CFG_MEMMAP_H

#define  RBA_IOEXTSMP480_START_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTSMP480_CFG_MEMMAP_H

// Device information structure
#if (RBA_IOEXTSMP480_CFG_NUM_DEVICES > 0)
extern rba_IoExtSmp480_DeviceInfo_tst rba_IoExtSmp480_Device_ast[RBA_IOEXTSMP480_CFG_NUM_DEVICES];
#endif

#define  RBA_IOEXTSMP480_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTSMP480_CFG_MEMMAP_H

//---------------------------------------------------------------------------------------------------------------------
// Constants
//---------------------------------------------------------------------------------------------------------------------

// This generated header provides the private declarations which are based on configuration
#include "rba_IoExtSmp480_Cfg_Prv.h"

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTSMP480_START_SEC_CODE
#include RBA_IOEXTSMP480_CFG_MEMMAP_H

//! @name internal functions
//! @{

// Function prototypes for the Obs API
extern Std_ReturnType rba_IoExtSmp480_Get(rba_IoSigObs_idSignal_tu8 idSignal_u8,
                                          rba_IoSigObs_xPhysResult_ts32 *result_ps32);

extern Std_ReturnType rba_IoExtSmp480_GetRaw(rba_IoSigObs_idSignal_tu8 idSignal_u8,
                                             rba_IoSigObs_xRawResult_tu32 *result_pu32);

extern Std_ReturnType rba_IoExtSmp480_GetErrorInfo(rba_IoSigObs_idSignal_tu8 idSignal_u8,
                                                   rba_IoSigObs_stErrResult_tu32 *result_pu32);

extern Std_ReturnType rba_IoExtSmp480_Reset(rba_IoSigObs_idSignal_tu8 idSignal_u8);

// Function prototypes for internal use
extern boolean                       rba_IoExtSmp480_IniSetupEB(uint8 idxDevPreComp_u8);
extern boolean                       rba_IoExtSmp480_ReadSensorValues( uint8   idxDevPb_u8,
                                                                       uint8   idxDevPreComp_u8,
                                                                       boolean evalDiag_b,
                                                                       boolean isBondBroken_b );
extern boolean                       rba_IoExtSmp480_ProcRxHandler(Spi_SequenceType    idxSeq_u16,
                                                                   const Spi_DataType* dataRx_pau16,
                                                                   uint32*             dataRx_pu32);
extern rba_IoSigObs_stErrResult_tu32 rba_IoExtSmp480_CheckRxData(uint32   xRxData_u32,
                                                                 boolean  evalDiag_b,
                                                                 boolean  isBondBroken_b,
                                                                 boolean *triggerRetest_pb,
                                                                 boolean *isSensValOk_b);
extern boolean                       rba_IoExtSmp480_CheckCrc4(uint32 xRxData_u32);
extern boolean                       rba_IoExtSmp480_CheckRange(uint32 xRxData_u32);
extern boolean                       rba_IoExtSmp480_CheckChipId(uint8 xChipId_u8);
extern boolean                       rba_IoExtSmp480_CheckBondBreak(uint32 xRxData_u32);

//! @}

#define  RBA_IOEXTSMP480_STOP_SEC_CODE
#include RBA_IOEXTSMP480_CFG_MEMMAP_H

//! @name internal functions
//! @{

// Inline function prototypes for internal use
LOCAL_INLINE uint32 rba_IoExtSmp480_GetSpiFrame(const Spi_DataType* dataRx_pau16);
LOCAL_INLINE uint16 rba_IoExtSmp480_GetRawData(uint32 xRxData_u32);
LOCAL_INLINE uint8 rba_IoExtSmp480_GetDataLowByte(uint32 xRxData_u32);
LOCAL_INLINE uint8 rba_IoExtSmp480_GetDataHighByte(uint32 xRxData_u32);
LOCAL_INLINE uint8  rba_IoExtSmp480_GetDiagData(uint32 xRxData_u32);

//---------------------------------------------------------------------------------------------------------------------
//! \brief Returns the complete 32 bits of a single SMP480 SPI frame
//
//! \rba_service_id none
//! \rba_reentrant
//! \rba_sync
//
//! \param [in]  dataRx_pau16 Pointer to the external SPI buffer for the particular SPI channel
//
//! \return      32 bits of a single SMP480 SPI frame
//---------------------------------------------------------------------------------------------------------------------
LOCAL_INLINE uint32 rba_IoExtSmp480_GetSpiFrame(const Spi_DataType* dataRx_pau16)
{
    return (((uint32)dataRx_pau16[0]) << 16u) + ((uint32)dataRx_pau16[1]);
}

//---------------------------------------------------------------------------------------------------------------------
//! \brief Returns the 16 bits payload data (D0 - D15) of a single SMP480 SPI frame
//
//! \rba_service_id none
//! \rba_reentrant
//! \rba_sync
//
//! \param [in]  xRxData_u32 32 bits of a single SMP480 SPI frame
//
//! \return      16 bits payload data of a single SMP480 SPI frame
//---------------------------------------------------------------------------------------------------------------------
LOCAL_INLINE uint16 rba_IoExtSmp480_GetRawData(uint32 xRxData_u32)
{
    return (uint16)Bfx_GetBits_u32u8u8_u32(xRxData_u32, 4, 16);
}

LOCAL_INLINE uint8 rba_IoExtSmp480_GetDataLowByte(uint32 xRxData_u32)
{
    return (uint8)Bfx_GetBits_u32u8u8_u32(xRxData_u32, 4, 8);
}

LOCAL_INLINE uint8 rba_IoExtSmp480_GetDataHighByte(uint32 xRxData_u32)
{
    return (uint8)Bfx_GetBits_u32u8u8_u32(xRxData_u32, 12, 8);
}

//---------------------------------------------------------------------------------------------------------------------
//! \brief Returns the 5 bits DIAG data of a single SMP480 SPI frame
//
//! \rba_service_id none
//! \rba_reentrant
//! \rba_sync
//
//! \param [in]  xRxData_u32 32 bits of a single SMP480 SPI frame
//
//! \return      5 bits DIAG data of a single SMP480 SPI frame
//---------------------------------------------------------------------------------------------------------------------
LOCAL_INLINE uint8  rba_IoExtSmp480_GetDiagData(uint32 xRxData_u32)
{
    return (uint8)Bfx_GetBits_u32u8u8_u32(xRxData_u32, 25, 5);
}

//! @}

#endif

#endif

//! @}

