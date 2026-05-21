/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\rba_Trcv$
 * $Class_____:H$
 * $Name______:rba_Trcv$
 * $Variant___:AR40.18.0.1$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

#ifndef RBA_TRCV_H_
# define RBA_TRCV_H_

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "ComStack_Types.h"
#include "rba_Trcv_Cfg.h"
#include "rba_Trcv_Cfg_Time.h"

#ifdef RBA_TRCV_CFG_CONFIGURED

#if RBA_TRCV_CFG_DEM_ENABLED == STD_ON
# include "dem.h"
#endif

#if (RBA_TRCV_CFG_DET_ENABLE == STD_ON )
# include "Det.h"
#endif

#if RBA_TRCV_CFG_DIO_USED == STD_ON
# include "Dio.h"
# include "Port.h"
#endif

#if RBA_TRCV_CFG_SPI_USED == STD_ON
# include "Spi.h"
#endif

#if (RBA_TRCV_FR_USED == STD_ON)
# include "Fr_GeneralTypes.h"
# include "FrTrcv_Cfg_SchM.h"
#endif
#if (RBA_TRCV_CAN_USED == STD_ON)
# include "Can_GeneralTypes.h"
# include "CanTrcv_Cfg_SchM.h"
#endif
#if (RBA_TRCV_LIN_USED == STD_ON)
# include "Lin_GeneralTypes.h"
# include "LinTrcv_Cfg_SchM.h"
#endif


/*
 ***************************************************************************************************
 * defines
 ***************************************************************************************************
 */

#define RBA_TRCV_SW_MAJOR_VERSION   18
#define RBA_TRCV_SW_MINOR_VERSION   0
#define RBA_TRCV_SW_PATCH_VERSION   1

/* Expeted version of rba_Trcv generated files */
#define RBA_TRCV_PRV_EXPECTED_GEN_MAJOR_VERSION 18
#define RBA_TRCV_PRV_EXPECTED_GEN_MINOR_VERSION 0

/* suitable interface version to upper Trcv */
#define RBA_TRCV_PRV_SUITABLE_FRTRCV_MAJOR_VERSION  18
#define RBA_TRCV_PRV_SUITABLE_FRTRCV_MINOR_VERSION  0
#define RBA_TRCV_PRV_SUITABLE_CANTRCV_MAJOR_VERSION 18
#define RBA_TRCV_PRV_SUITABLE_CANTRCV_MINOR_VERSION 0
#define RBA_TRCV_PRV_SUITABLE_LINTRCV_MAJOR_VERSION 18
#define RBA_TRCV_PRV_SUITABLE_LINTRCV_MINOR_VERSION 0

#define RBA_TRCV_VENDOR_ID          6
#define RBA_TRCV_MODULE_ID          249                 /* no autosar req. High random value used */

#define RBA_TRCV_FUNCTION_NR0 0u
#define RBA_TRCV_FUNCTION_NR1 1u
#define RBA_TRCV_FUNCTION_NR2 2u
#define RBA_TRCV_FUNCTION_NR3 3u
#define RBA_TRCV_FUNCTION_NR4 4u
#define RBA_TRCV_FUNCTION_NR5 5u

#define RBA_TRCV_CONNECTIONTYPE_UNUSED      0
#define RBA_TRCV_CONNECTIONTYPE_NOCONFIG    1
#define RBA_TRCV_CONNECTIONTYPE_DIO         2
#define RBA_TRCV_CONNECTIONTYPE_SPI         3

#define RBA_TRCV_VARIANT_PRECOMPILE     1
#define RBA_TRCV_VARIANT_LINKTIME       2
#define RBA_TRCV_VARIANT_POSTBUILD      3

#define RBA_TRCV_DIO_CLK_POS             0  /* Check if new transceiver are implemented */


// Autosar FrTrcv_BusErrorState:
// See also FRTRCV_ERRORBITPOS_E0 in FrTrcv.h
#define RBA_TRCV_ERRORBITPOS_E0 0   /* BitE0: Global error. Any of the mandatory errors defined in this table,
                                    please see FrTrcv457, FrTrcv458 */
#define RBA_TRCV_ERRORBITPOS_E1 1u   /* BitE1: Short circuit between bus lines */
#define RBA_TRCV_ERRORBITPOS_E2 2u   /* BitE2: Short circuit between positive bus line and ground */
#define RBA_TRCV_ERRORBITPOS_E3 3u   /* BitE3: Short circuit between positive bus line and power supply */
#define RBA_TRCV_ERRORBITPOS_E4 4u   /* BitE4: Short circuit between negative  bus line and power supply */
#define RBA_TRCV_ERRORBITPOS_E5 5u   /* BitE5: Short circuit between negative bus line and ground */
#define RBA_TRCV_ERRORBITPOS_E6 6u   /* BitE6: Any bus fault, which cannot be resolved according to the description of
                                            bit 1...5 */
#define RBA_TRCV_ERRORBITPOS_E7 7u   /* BitE7: Under voltage of transceiver power supply */
#define RBA_TRCV_ERRORBITPOS_E8 8u   /* BitE8: FlexRay transceiver is permanently enabled */
#define RBA_TRCV_ERRORBITPOS_E9 9u   /* BitE9: Over temperature of transceiver */
// Vendor FrTrcv_BusErrorState:
#define RBA_TRCV_ERRORBITPOS_E10 10u   /* BitE10: TXEN_BGE CLAMPED / TXEN CLAMPED */
#define RBA_TRCV_ERRORBITPOS_E11 11u   /* BitE11: permanent Bit wrong -> No access */
#define RBA_TRCV_ERRORBITPOS_E12 12u   /* BitE12: TRXD Collition */
#define RBA_TRCV_ERRORBITPOS_E13 13u   /* BitE13: BGE CLAMPED */
#define RBA_TRCV_ERRORBITPOS_E14 14u   /* BitE14: BUS ERROR status bit */

// Vendor specific extension of statusbits
#define RBA_TRCV_STATUSBITPOS_S0  16u  /* S0(16) : 5PWON status bit set means PWON flag has been set previously
                                                (wakeup by PWN on) */
#define RBA_TRCV_STATUSBITPOS_S1  17u  /* S1(17) : LOCAL WAKEUP local wake-up source flag is redirected to this bit
                                                (wakeup by pin) */
#define RBA_TRCV_STATUSBITPOS_S2  18u  /* S2(18) : REMOTE WAKEUP remote wake-up source flag is redirected to this bit
                                                 (wakeup by bus) */
#define RBA_TRCV_STATUSBITPOS_S3  19u  /* S3(19) : Wakeup by reset */
#define RBA_TRCV_STATUSBITPOS_S4  20u  /* S4(20) : Wakeup internally (by functioncall goto normal) */
#define RBA_TRCV_STATUSBITPOS_S5  21u  /* S5(21) : NODE CONFIG node configuration flag is redirected to this bit */
#define RBA_TRCV_STATUSBITPOS_S6  22u  /* S6(22) : STAR LOCKED status bit is set if Star-locked mode has been entered
                                                previously */
#define RBA_TRCV_STATUSBITPOS_S7  23u  /* S7(23) : Normal Mode */
#define RBA_TRCV_STATUSBITPOS_S8  24u  /* S8(24) : TransmitterEnabledFlag */
#define RBA_TRCV_STATUSBITPOS_S15 31u  /* S15(31): Non relevant */

/* MISRA RULE 19.7 VIOLATION: This macro makes code easier readable  and avoids compiler warnings */
// #define RBA_TRCV_PRV_PARAM_UNUSED(param)  ((void)(param))

#if (RBA_TRCV_CFG_DEM_ENABLED == STD_ON)
# define rba_Trcv_DemReportErrorStatus(ERROR_CODE, EvId) do{if((ERROR_CODE)!=0) \
                                                            {(void)Dem_ReportErrorStatus((ERROR_CODE),(EvId))};}while(0)
#else
# define rba_Trcv_DemReportErrorStatus(ERROR_CODE, EvId) do{}while(0)
#endif

#define RBA_TRCV_E_FR_UNINIT 0
#define RBA_TRCV_E_FR_INVALID_TRCVIDX 1

/* SID of rba have a continous number to access Bus-specific SID by table  rba_Trcv_DetSid */
enum
{
    RBA_TRCV_SID_INIT                     = 0x00,
    RBA_TRCV_SID_SETTRANSCEIVERMODE       = 0x01,
    RBA_TRCV_SID_GETTRANSCEIVERMODE       = 0x02,
    RBA_TRCV_SID_GETTRANSCEIVERWUREASON   = 0x03,
    RBA_TRCV_SID_VERSIONINFO              = 0x04,
    RBA_TRCV_SID_DISABLETRANCEIVERWAKEUP  = 0x05,
    RBA_TRCV_SID_ENABLETRANCEIVERWAKEUP   = 0x06,
    RBA_TRCV_SID_CLEARTRANCEIVERWAKEUP    = 0x07,
    RBA_TRCV_SID_CHECKWAKEUPBYTRANSCEIVER = 0x09,
    RBA_TRCV_SID_GETTRANSCEIVERERROR      = 0x0A,
    RBA_TRCV_SID_WAITUS                   = 0x10
};

enum
{
    RBA_TRCV_E_INVALID_TRANSCEIVER        =0x01,
    RBA_TRCV_E_PARAM_POINTER              =0x02,
    RBA_TRCV_E_UNINIT                     =0x11,
    RBA_TRCV_E_TRCV_NOT_STANDBY           =0x21,
    RBA_TRCV_E_TRCV_NOT_NORMAL            =0x22,
    RBA_TRCV_E_PARAM_TRCV_WAKEUP_MODE     =0x23,
    RBA_TRCV_E_PARAM_TRCV_OPMODE          =0x24,
    RBA_TRCV_E_PARAM_TIMEOUT              =0x30
};

/*
 ***************************************************************************************************
 * typedefs
 ***************************************************************************************************
 */

typedef P2FUNC(Std_ReturnType, RBA_TRCV_APPL_CODE, rba_Trcv_CallbackFctPtrType) (void);
typedef P2FUNC(void,           RBA_TRCV_APPL_CODE, rba_Trcv_IsrFctPtrType)      (void);
typedef P2FUNC(void,           RBA_TRCV_APPL_CODE, rba_Trcv_InitFctPtrType)     (uint8 rba_Trcv_TrcvIdx);
typedef P2FUNC(void,           RBA_TRCV_APPL_CODE, rba_Trcv_ChangeModeFunctionType)(uint8 rba_Trcv_TrcvIdx);
#if RBA_TRCV_CFG_DEM_ENABLED == STD_ON
typedef P2FUNC(void,           RBA_TRCV_APPL_CODE, rba_Trcv_Dem_ReportErrorStatusFunctionType)( Dem_EventIdType EventId, Dem_EventStatusType EventStatus );
#endif

typedef struct
{
    rba_Trcv_ChangeModeFunctionType ChangeModeFunction;
    uint8           IoNr;   /* DioPinNr  */
    Dio_LevelType   Value;  /* DioValue */
    uint16          WaitTime;
}rba_Trcv_ModeStructChain_tst;

typedef enum
{
    RBA_TRCV_TRCVMODE_NORMAL       = 0,     /*Transceiver is in state NORMAL  */
    RBA_TRCV_TRCVMODE_RECEIVEONLY  = 1,     /*Transceiver is in state RECEIVEONLY*/
    RBA_TRCV_TRCVMODE_STANDBY      = 2,     /*Transceiver is in state STANDBY */
    RBA_TRCV_TRCVMODE_SLEEP        = 3,     /*Transceiver is in state SLEEP Range*/
    RBA_TRCV_TRCVMODE_UNDEF        = 4      /*Transceiver state is undefined */
}rba_Trcv_TrcvModeType_ten;

#if RBA_TRCV_CFG_SPI_USED == STD_ON
typedef struct
{
    uint8                NumberOfErrorBits;
    uint8                StartPosGetErrorBitPos;
    Spi_DataType         *TxBuf;
    Spi_NumberOfDataType NumOfData;
    rba_Trcv_TrcvModeType_ten  TrcvState;               /* Transceiver state, in which the error bits can be read */
    Spi_ChannelType      Channel;
    Spi_SequenceType     Sequence;
}rba_Trcv_Spi_tst;
#endif

typedef struct
{
    uint8  NumberOfErrorBits;
    uint8  StartPosGetErrorBitPos;
    rba_Trcv_TrcvModeType_ten  TrcvState;               /* Transceiver state, in which the error bits can be read */
    uint8  ClockInitValue;          /* Only Dio: ClockPin initial value (to save one Cycle) */
    Dio_LevelType ClockActiveValue; /* Only Dio: ClockPin active value */
    uint8  WaitBeforeRead;          /* Only Dio: */
    uint8  WaitAfterRead;           /* Only Dio: How long initial state should be applied before clocking */
    uint16 TimeoutInner;            /* Only Dio: Timout to read one bit */
    uint16 TimeoutOuter;            /* Only Dio: Timout to read whole sequence */
}rba_Trcv_ErrorBitStruct_tst;

typedef enum
{
/* ! Do not change value of 1,2,4,8,16 as it map to Bits in rba_Trcv_GetErrorBitPos_au8(result of GetError) !*/
    RBA_TRCV_WU_NOT_SUPPORTED               = 0,  /* Trcv does not support any information for the wake up reason. */
                                                /* is set when Trcv goes to sleep by function call */
    RBA_TRCV_WU_POWER_ON                    = 1,  /* Trcv has detected that the "wake up" is due to an ECU reset after power on.*/
                                                /* is set by default in rba_Init */
    RBA_TRCV_WU_BY_PIN                      = 2,  /* Trcv has detected that the wake up pin  has caused the wake up of the ECU. */
    RBA_TRCV_WU_BY_PIN_AND_POWER_ON         = 3,
    RBA_TRCV_WU_BY_BUS                      = 4,  /* Trcv has detected that the bus has caused the wake up of the ECU. */
    RBA_TRCV_WU_BY_BUS_AND_POWER_ON         = 5,
    RBA_TRCV_WU_BY_BUS_AND_PIN              = 6,
    RBA_TRCV_WU_BY_BUS_AND_PIN_AND_POWER_ON = 7,
    RBA_TRCV_WU_RESET                       = 8,  /* Trcv has detected that the "wake up" is due to an ECU reset. */
    RBA_TRCV_WU_POWER_ON_AND_RESET                      = 9,
    RBA_TRCV_WU_BY_PIN_AND_RESET                        = 10,
    RBA_TRCV_WU_BY_PIN_AND_POWER_ON_AND_RESET           = 11,
    RBA_TRCV_WU_BY_BUS_AND_RESET                        = 12,
    RBA_TRCV_WU_BY_BUS_AND_POWER_ON_AND_RESET           = 13,
    RBA_TRCV_WU_BY_BUS_AND_PIN_AND_RESET                = 14,
    RBA_TRCV_WU_BY_BUS_AND_PIN_AND_POWER_ON_AND_RESET   = 15,
    RBA_TRCV_WU_INTERNALLY                              = 16, /* Trcv has detected that the bus has woken up by the ECU via */
    RBA_TRCV_WU_POWER_ON_AND_INTERNALLY                       = 17,
    RBA_TRCV_WU_BY_PIN_AND_INTERNALLY                         = 18,
    RBA_TRCV_WU_BY_PIN_AND_POWER_ON_AND_INTERNALLY            = 19,
    RBA_TRCV_WU_BY_BUS_AND_INTERNALLY                         = 20,
    RBA_TRCV_WU_BY_BUS_AND_POWER_ON_AND_INTERNALLY            = 21,
    RBA_TRCV_WU_BY_BUS_AND_PIN_AND_INTERNALLY                 = 22,
    RBA_TRCV_WU_BY_BUS_AND_PIN_AND_POWER_ON_AND_INTERNALLY    = 23,
    RBA_TRCV_WU_RESET_AND_INTERNALLY                          = 24,
    RBA_TRCV_WU_POWER_ON_AND_RESET_AND_INTERNALLY                      = 25,
    RBA_TRCV_WU_BY_PIN_AND_RESET_AND_INTERNALLY                        = 26,
    RBA_TRCV_WU_BY_PIN_AND_POWER_ON_AND_RESET_AND_INTERNALLY           = 27,
    RBA_TRCV_WU_BY_BUS_AND_RESET_AND_INTERNALLY                        = 28,
    RBA_TRCV_WU_BY_BUS_AND_POWER_ON_AND_RESET_AND_INTERNALLY           = 29,
    RBA_TRCV_WU_BY_BUS_AND_PIN_AND_RESET_AND_INTERNALLY                = 30,
    RBA_TRCV_WU_BY_BUS_AND_PIN_AND_POWER_ON_AND_RESET_AND_INTERNALLY   = 31,
                                                  /*  FrTrcv_SetTransceiverMode() API call */
    RBA_TRCV_WU_ERROR                       = 32,
    RBA_TRCV_WU_LAST_E                      = 33
} rba_Trcv_TrcvWUReasonType_ten;

typedef struct
{
    uint8 StartPos;
    uint8 FuncNumber;
}rba_Trcv_ModeStruct_tst;

#if RBA_TRCV_CFG_DEM_ENABLED == STD_ON
typedef struct
{
    rba_Trcv_Dem_ReportErrorStatusFunctionType Dem_ReportErrorStatusFunction;
    Dem_EventIdType                            EventId;
}rba_Trcv_DemStruct_tst;
#endif

typedef struct
{
    uint8                       BusType;                  /* 0=CAN, 1=LIN, 2=Fr */
    uint8                       ConnectionType;           /* 0=not used, 1=no Config, 2=DIO, 3=SPI, */
    uint8                       WakeupPossibility;        /* 0=No WakeupPossibility; >0:Wakeupfunction */
    rba_Trcv_TrcvModeType_ten   InitState;                /* see defines */
    uint8                       GetModeArray;             /* calculation from Pins/values to states */
    uint8                       RetryCountInInit;         /* TrcvRetryCountInInit */
    uint8                       WaitCount;                /* TrcvWaitCount */
    uint16                      WaitInit;
#if (RBA_TRCV_CFG_DIO_USED==STD_ON)
    uint8 StartDio;                 /* StartPosition in rba_Trcv_DioArray */
    uint8 ErrorPinPos;              /* Position of ErrorPin in rba_Trcv_DioArray */
    uint8 WakePinPos;               /* Position of wakekup indication pin in rba_Trcv_DioArray */
#endif
#if (RBA_TRCV_CFG_DEM_ENABLED == STD_ON)
    uint16 DemPos;                    /* position in rba_Trcv_DemStruct */
#endif
    rba_Trcv_ModeStruct_tst SetMode;  /* Mode 1=normal, 2=standby, 2=sleep, 3=receiveonly /  */
    rba_Trcv_ModeStruct_tst GetMode;
    rba_Trcv_ModeStruct_tst GetError;   // Startpos: Dio: rba_Trcv_ErrorBitStruct; Spi:rba_Trcv_SpiArray_ast; FuncNumber
}rba_Trcv_ConfigData_tst;


typedef struct
{
        CONST(Dio_ChannelType,RBA_TRCV_CFG)                 *rba_Trcv_DioArray;
        CONST(rba_Trcv_ModeStructChain_tst,RBA_TRCV_CFG)    *rba_Trcv_SetModeStructChain;
        CONST(uint8,RBA_TRCV_CFG)                           *rba_Trcv_SetModeStructChainPos_au8;
        CONST(uint8,RBA_TRCV_CFG)   *rba_Trcv_GetModePinChain_au8;
        CONST(uint8,RBA_TRCV_CFG)   *rba_Trcv_GetModeArray;
#if (RBA_TRCV_GETTRANSCEIVERERROR_USED == STD_ON)
        CONST(uint8,RBA_TRCV_CFG)   *rba_Trcv_GetErrorBitPos_au8;
#endif
#if (RBA_TRCV_CFG_SPI_USED == STD_ON)
        CONST(rba_Trcv_Spi_tst,RBA_TRCV_CFG)        *rba_Trcv_SpiArray_ast;
#endif
#if (RBA_TRCV_ERRORBITSTRUCT_USED == STD_ON)
        CONST(rba_Trcv_ErrorBitStruct_tst,RBA_TRCV_CFG)  *rba_Trcv_ErrorBitStruct;
#endif
        CONST(rba_Trcv_IsrFctPtrType,RBA_TRCV_CFG)  *rba_Trcv_Entercritical;
        CONST(rba_Trcv_IsrFctPtrType,RBA_TRCV_CFG)  *rba_Trcv_Leavecritical;
        CONST(rba_Trcv_ConfigData_tst,RBA_TRCV_CFG) *rba_Trcv_ConfigData;
#if (RBA_TRCV_CFG_DET_ENABLE == STD_ON)
        CONST(uint8,RBA_TRCV_CFG)   *rba_Trcv_Index;
#endif
        CONST(uint8,RBA_TRCV_CFG)   *rba_Trcv_ModuleId;
}rba_Trcv_ConfigType;


/*
 ***************************************************************************************************
 * Variable declaration
 ***************************************************************************************************
 */
#if (RBA_TRCV_VARIANT == RBA_TRCV_VARIANT_POSTBUILD)
extern CONST (rba_Trcv_ConfigType, RBA_TRCV_CFG) rba_Trcv_ConfigData_st[];
#endif
# if (RBA_TRCV_CFG_DEM_ENABLED == STD_ON)
extern CONST(rba_Trcv_DemStruct_tst,RBA_TRCV_CFG) rba_Trcv_DemStruct[];
#endif
extern CONST(rba_Trcv_ConfigData_tst,RBA_TRCV_PBCFG) rba_Trcv_ConfigData[RBA_TRCV_CFG_NUMBER_OF_TRCV];
extern CONST(rba_Trcv_ModeStructChain_tst,RBA_TRCV_PBCFG) rba_Trcv_SetModeStructChain[];
extern CONST(uint8,RBA_TRCV_PBCFG) rba_Trcv_GetModePinChain_au8[];
#if (RBA_TRCV_GETTRANSCEIVERERROR_USED == STD_ON)
extern CONST(rba_Trcv_ErrorBitStruct_tst,RBA_TRCV_PBCFG) rba_Trcv_ErrorBitStruct[];
extern CONST(uint8,RBA_TRCV_PBCFG) rba_Trcv_GetErrorBitPos_au8[];
#endif
#if RBA_TRCV_CFG_DIO_USED == STD_ON
extern CONST(Dio_ChannelType,RBA_TRCV_PBCFG) rba_Trcv_DioArray[];
extern CONST(Dio_LevelType,RBA_TRCV_PBCFG) rba_Trcv_DioValueArry[];
#endif
#if RBA_TRCV_CFG_SPI_USED == STD_ON
extern CONST(rba_Trcv_Spi_tst, RBA_TRCV_PBCFG) rba_Trcv_SpiArray_ast[];
#endif

extern CONST(rba_Trcv_TrcvModeType_ten,RBA_TRCV_CFG)    rba_Trcv_GetModeArray[];
extern CONST(uint8,RBA_TRCV_CFG)    rba_Trcv_SetModeStructChainPos_au8[];
extern CONST(rba_Trcv_IsrFctPtrType,RBA_TRCV_PBCFG) rba_Trcv_Entercritical[];
extern CONST(rba_Trcv_IsrFctPtrType,RBA_TRCV_PBCFG) rba_Trcv_Leavecritical[];
extern CONST(uint8,RBA_TRCV_CFG)    rba_Trcv_Index[];
extern CONST(uint8,RBA_TRCV_CFG)    rba_Trcv_ModuleId[];


/* BSW_SWS_AR4_0_R2_FlexRayTransceiverDriver-4786, FrTrcv405      The mode (FrTrcv_TrcvModeType) of the FlexRay
   Transceiver shall be available for debugging.    */
extern VAR(rba_Trcv_TrcvModeType_ten, RBA_TRCV_VAR)  rba_Trcv_Prv_Mode_au8[];
extern VAR(boolean, RBA_TRCV_VAR)  rba_Trcv_Prv_InitState_b;
/* BSW_SWS_AR4_0_R2_FlexRayTransceiverDriver-4787, FrTrcv406        The wake up reason (FrTrcv_TrcvWUReasonType) of
    the FlexRay Transceiver shall be available for debugging */
extern VAR( rba_Trcv_TrcvWUReasonType_ten, RBA_TRCV_VAR) rba_Trcv_WakeupReason_au8[RBA_TRCV_CFG_NUMBER_OF_TRCV];
/* BSW_SWS_AR4_0_R2_FlexRayTransceiverDriver-4788, FrTrcv407:       The wake up state of the FlexRay Transceiver shall
   be available for debugging */
extern VAR( uint8, RBA_TRCV_VAR) rba_Trcv_WakeupState_au8[RBA_TRCV_CFG_NUMBER_OF_TRCV];
extern VAR( uint16, RBA_TRCV_VAR) rba_Trcv_GetTransceiverError_Reentrantflag;
extern VAR( uint16, RBA_TRCV_VAR) rba_Trcv_GetTransceiverError_Reentrantflag_Count;

/*
 ***************************************************************************************************
 * Function declaration
 ***************************************************************************************************
 */
FUNC (void, RBA_TRCV_CODE) rba_Trcv_Init( uint8 rba_Trcv_TrcvIdx );
FUNC (Std_ReturnType, RBA_TRCV_CODE) rba_Trcv_SetTransceiverMode( uint8 rba_Trcv_TrcvIdx,
                                                rba_Trcv_TrcvModeType_ten rba_Trcv_TrcvMode);
FUNC (Std_ReturnType, RBA_TRCV_CODE) rba_Trcv_GetTransceiverMode( uint8 rba_Trcv_TrcvIdx,
                                                rba_Trcv_TrcvModeType_ten* rba_Trcv_TrcvModePtr );
FUNC (Std_ReturnType, RBA_TRCV_CODE) rba_Trcv_GetTransceiverWUReason( uint8 rba_Trcv_TrcvIdx,
                                                rba_Trcv_TrcvWUReasonType_ten* rba_Trcv_TrcvWUReasonPtr );
FUNC (void, RBA_TRCV_CODE) rba_Trcv_GetVersionInfo( Std_VersionInfoType* versioninfo );
FUNC (Std_ReturnType, RBA_TRCV_CODE) rba_Trcv_ClearTransceiverWakeup(uint8 rba_Trcv_TrcvIdx );
#if (RBA_TRCV_CFG_CLEAR_WUPREASON_API_USED == STD_ON)
FUNC (void, RBA_TRCV_CODE) rba_Trcv_ClearTransceiverWuReason(uint8 rba_Trcv_TrcvIdx );
#endif
#if (RBA_TRCV_CFG_WAKEUP_BY_NODE_USED == STD_ON)
FUNC (Std_ReturnType, RBA_TRCV_CODE) rba_Trcv_CheckWakeupByTransceiver( uint8 rba_Trcv_TrcvIdx );
#endif
#if (RBA_TRCV_FR_USED == STD_ON)
FUNC (Std_ReturnType, RBA_TRCV_CODE) rba_Trcv_GetTransceiverError( uint8 rba_Trcv_TrcvIdx,
                 uint8 rba_Trcv_BranchIdx, uint32* rba_Trcv_BusErrorState );
#endif
FUNC (Std_ReturnType, RBA_TRCV_CODE) rba_Trcv_DisableTransceiverBranch( uint8 rba_Trcv_TrcvIdx,
                                                                    uint8 rba_Trcv_BranchIdx );
FUNC (Std_ReturnType, RBA_TRCV_CODE) rba_Trcv_EnableTransceiverBranch( uint8 rba_Trcv_TrcvIdx,
                                                                   uint8 rba_Trcv_BranchIdx );

#if (RBA_TRCV_CHANGE_MODE_FUNCTION1_USED == STD_ON)
FUNC(void,RBA_TRCV_APPL_CODE) rba_Trcv_ChangeModeFunction1(uint8 rba_Trcv_TrcvIdx);
#endif
#if (RBA_TRCV_CHANGE_MODE_FUNCTION2_USED == STD_ON)
FUNC(void,RBA_TRCV_APPL_CODE) rba_Trcv_ChangeModeFunction2(uint8 rba_Trcv_TrcvIdx);
#endif
#if (RBA_TRCV_CHANGE_MODE_FUNCTION3_USED == STD_ON)
FUNC(void,RBA_TRCV_APPL_CODE) rba_Trcv_ChangeModeFunction3(uint8 rba_Trcv_TrcvIdx);
#endif
#if (RBA_TRCV_CHANGE_MODE_FUNCTION4_USED == STD_ON)
FUNC(void,RBA_TRCV_APPL_CODE) rba_Trcv_ChangeModeFunction4(uint8 rba_Trcv_TrcvIdx);
#endif
FUNC(Std_ReturnType, RBA_TRCV_APPL_CODE) rba_Trcv_TestTiming(uint8 rba_Trcv_TrcvIdx );

#endif // RBA_TRCV_CFG_CONFIGURED
#endif  /* RBA_TRCV_H */

/*<BASDKey>
 **********************************************************************************************************************
* $History___:
* 
* AR40.18.0.1; 0     04.08.2015 SUJ1SI
*   CSCRM00964238
* 
* AR40.18.0.0; 0     06.07.2015 SUJ1SI
*   update according CSCRM and review
* 
* AR40.17.1.2; 0     27.05.2015 SUJ1SI
*   -
* 
* AR40.17.1.1; 0     06.05.2015 SUJ1SI
*   CSCRM00875150 [ComStd][CanTrcv][rba_Trcv] Update check and generation for 
*   TJA1145 that Dio Pin is required only for wakeup
* 
* AR40.17.1.0; 0     24.04.2015 SUJ1SI
*   update version no
* 
* AR40.17.0.0; 0     05.04.2015 SUJ1SI
*   -
* 
* AR40.16.2.0; 0     23.02.2015 SUJ1SI
*   -
* 
* AR40.16.0.0; 0     18.12.2014 SUJ1SI
*   update
* 
* AR40.15.2.0; 0     30.10.2014 SUJ1SI
*   CSCRM00740531 [ComStd][CanTrcv][LinTrcv][FrTrcv][rba_Trcv] Update Bamf to 
*   ensure correct action order
*   CSCRM00504922 [TRCV_AR40]Update OAW scripts for BswMd generation to use 
*   rba_ArxmlGen
*   CSCRM00740500 [ComStd][CanTrcv][LinTrcv][FrTrcv][rba_Trcv] remove 
*   "getchildbyName"  exchange with Autosar.getProperty("ecuM")
*   CSCRM00740555 [ComStd][CanTrcv][LinTrcv][FrTrcv][rba_Trcv] Remove "genpath" 
*   out of mwe/oaw file
*   CSCRM00718998 [ComStd][CanTrcv] Provide CanTrcv for CC-AS Asic transceiver
*   CSCRM00740951 [ComStd][rba_Trcv]rename rba_Trcv_Time.h  to  
*   rba_Trcv_Cfg_Time.h  according coding guideline
*   CSCRM00736933 [ComStd][CanTrcv][LinTrcv][FrTrcv][EthTrcv] Rename Integrator 
*   template according coding guideline
*   CSCRM00740956 [ComStd][rba_Trcv] Rename rba_Trcv_Mode_au8 to 
*   rba_Trcv_Prv_Mode_au8 according coding guideline
*   CSCRM00740962 [ComStd][rba_Trcv] make rba_Trcv_Prv_InitState_b global 
*   visible
*   CSCRM00740964 [ComStd][rba_Trcv][CanTrcv] update WakeupPossibility for 
*   TJA1042
*   CSCRM00729803 [ComStd][rba_Trcv] Update that rba_Trcv configdata are 
*   generated if only FrTrcv Tja1080 is configured
*   CSCRM00739778 [ComStd][rba_Trcv][CanTrcv][FrTrcv][LinTrcv] Optimisation of 
*   oAW performance
*   
* 
* AR40.14.0.0; 0     30.04.2014 SUJ1SI
*   update version
* 
* $
**********************************************************************************************************************
</BASDKey>*/
