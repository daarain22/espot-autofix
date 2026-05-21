/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, 2012 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\CanTrcv$
 * $Class_____:H$
 * $Name______:CanTrcv$
 * $Variant___:AR40.18.0.3$
 * $Revision__:1$
 **********************************************************************************************************************
</BASDKey>*/


#ifndef CANTRCV_H_
# define CANTRCV_H_
/*
***************************************************************************************************
* Includes
***************************************************************************************************
*/
#include "ComStack_Types.h"
#include "Can_GeneralTypes.h"
#include "CanTrcv_Cfg.h"

#ifdef CANTRCV_CFG_CONFIGURED

#if (CANTRCV_CFG_SPI_USED   == STD_ON)
# include "Spi.h"
#endif
#if CANTRCV_ECUM_USED == STD_ON
# include "EcuM.h"
#endif

/*
***************************************************************************************************
* defines
***************************************************************************************************
*/
# define CANTRCV_AR_RELEASE_MAJOR_VERSION    4
# define CANTRCV_AR_RELEASE_MINOR_VERSION    0
# define CANTRCV_AR_RELEASE_PATCH_VERSION    2

# define CANTRCV_SW_MAJOR_VERSION    18
# define CANTRCV_SW_MINOR_VERSION    0
# define CANTRCV_SW_PATCH_VERSION    3


# define CANTRCV_VENDOR_ID           6
# define CANTRCV_MODULE_ID           70

# define CANTRCV_TRUE_B             (1==1)
# define CANTRCV_FALSE_B            (1==2)


enum
{
    CANTRCV_E_INVALID_TRANSCEIVER        =0x01,
    CANTRCV_E_PARAM_POINTER              =0x02,
    CANTRCV_E_UNINIT                     =0x11,
    CANTRCV_E_TRCV_NOT_STANDBY           =0x21,
    CANTRCV_E_TRCV_NOT_NORMAL            =0x22,
    CANTRCV_E_PARAM_TRCV_WAKEUP_MODE     =0x23,
    CANTRCV_E_PARAM_TRCV_OPMODE          =0x24,
    CANTRCV_E_PARAM_TRCV_WRONG_CONF      =0x30,
    CANTRCV_E_SPI                        =0x31
};

/* The following identifiers should not be use by the user of this component, it is listed here for information only */
enum
{
    CANTRCV_SID_INIT                     = 0x00,
    CANTRCV_SID_SETOPMODE                = 0x01,
    CANTRCV_SID_GETOPMODE                = 0x02,
    CANTRCV_SID_GETBUSWUREASON           = 0x03,
    CANTRCV_SID_GETVERSIONINFO           = 0x04,
    CANTRCV_SID_SETWAKEUPMODE            = 0x05,
    CANTRCV_SID_MAINFUNCTION             = 0x06,
    CANTRCV_SID_CHECKWAKEUP              = 0x07,
    CANTRCV_SID_MAINFUNCTIONDIAGNOSTICS  = 0x08,
    CANTRCV_SID_GETTRCVSYSTEMDATA        = 0x09,
    CANTRCV_SID_CLEARTRCVWUFFLAG         = 0x0a,
    CANTRCV_SID_READTRCVTIMEOUTFLAG      = 0x0b,
    CANTRCV_SID_CLEARTRCVTIMEOUTFLAG     = 0x0c,
    CANTRCV_SID_READTRCVSILENCEFLAG      = 0x0d,
    CANTRCV_SID_CHECKWAKEFLAG            = 0x0e,
    CANTRCV_SID_SETPNACTIVATIONSTATE     = 0x0f,
    CANTRCV_SID_RB_GETERROR              = 0x20
};


typedef enum
{
    CANTRCV_PN_ENABLED  = 0,
    CANTRCV_PN_DISABLED = 1
}CanTrcv_PNActivationType;

typedef enum
{
    CANTRCV_FLAG_SET        = 0,
    CANTRCV_FLAG_CLEARED    = 1
}CanTrcv_TrcvFlagStateType;


#if (CANTRCV_CFG_WAKEUP_BY_NODE_USED == STD_ON)
extern boolean CanTrcv_WakeupModeState_ab[];
#endif
#if ( CANTRCV_CFG_SPI_TJA1145_USED == STD_ON )
extern VAR(uint16, CANTRCV_VAR)                  CanTrcv_Prv_TJA1145_SpiState[];
extern VAR(CanTrcv_TrcvModeType, CANTRCV_VAR)   CanTrcv_Prv_TJA1145_State[];
extern VAR(CanTrcv_TrcvModeType, CANTRCV_VAR)   CanTrcv_Prv_TJA1145_ReqState[];
extern VAR(Spi_DataType, CANTRCV_VAR)           CanTrcv_Prv_TJA1145_SpiInitRxBuf_ao[CANTRCV_CFG_TJA1145_MAX][CANTRCV_CFG_TJA1145_SPI_INIT_MAX];
extern VAR(Spi_DataType, CANTRCV_VAR)           CanTrcv_Prv_TJA1145_SpiCtrlRxBuf_ao[CANTRCV_CFG_TJA1145_MAX][CANTRCV_CFG_TJA1145_SPI_CTRL_MAX];
extern VAR(Spi_DataType, CANTRCV_VAR)           CanTrcv_Prv_TJA1145_SpiCtrlTxBuf_ao[CANTRCV_CFG_TJA1145_MAX][CANTRCV_CFG_TJA1145_SPI_CTRL_MAX];
extern VAR(uint8, CANTRCV_VAR)                  CanTrcv_Prv_TJA1145_Wakeup_au8[];   /* 0=no wakeup; 1=wakeup detected */
#endif

typedef P2FUNC(void,           RBA_TRCV_APPL_CODE, CanTrcv_Init_t)(uint8 Transceiver);
typedef P2FUNC(Std_ReturnType, RBA_TRCV_APPL_CODE, CanTrcv_SetOpMode_t)(uint8 Transceiver, CanTrcv_TrcvModeType OpMode);
typedef P2FUNC(Std_ReturnType, RBA_TRCV_APPL_CODE, CanTrcv_GetOpMode_t)(uint8 Transceiver, P2VAR(CanTrcv_TrcvModeType, AUTOMATIC, CANTRCV_APPL_DATA) OpMode);
typedef P2FUNC(Std_ReturnType, RBA_TRCV_APPL_CODE, CanTrcv_GetBusWuReason_t)(uint8 Transceiver, P2VAR(CanTrcv_TrcvWakeupReasonType, AUTOMATIC, CANTRCV_APPL_DATA) reason);
typedef P2FUNC(Std_ReturnType, RBA_TRCV_APPL_CODE, CanTrcv_SetWakeupMode_t)(uint8 Transceiver, CanTrcv_TrcvWakeupModeType TrcvWakeupMode);
typedef P2FUNC(Std_ReturnType, RBA_TRCV_APPL_CODE, CanTrcv_CheckWakeup_t)(uint8 Transceiver);


#if CANTRCV_CFG_SPI_USED == STD_ON
# if CANTRCV_ECUM_USED == STD_OFF
// It is not possible to filter out WakeupSourceRef in CanTrcv_Spi_tst because struct is generated and generator
// does not know if integrator reconfigured ECUM availability. So EcuM_WakeupSourceType is defined in CanTrcv
typedef uint32      EcuM_WakeupSourceType;
# endif
typedef struct
{
    uint8                 No;         // 0-based Number specific for each Spi-Trcv-Type
    Spi_ChannelType       Channel;
    Spi_SequenceType      Sequence;
    EcuM_WakeupSourceType WakeupSourceRef;
    uint16                InitStartPos;
    uint16                ControlStartPos;
    uint16                ControlEndPos;
}CanTrcv_Spi_tst;
#endif

/* Data Structure for PN information */
typedef struct
{
    boolean BusErrFlag;         // CANTRCV_CFG_BUS_ERR_FLAG
    boolean PnEnabled;          // CanTrcvPnEnabled
    boolean PowerOnFlag;        // CanTrcvPowerOnFlag
}CanTrcv_PnTrcv_tst;



/* Structure to pointer of functions */
typedef struct
{
    CanTrcv_Init_t              Init;
    CanTrcv_SetOpMode_t         SetOpMode;
    CanTrcv_GetOpMode_t         GetOpMode;
    CanTrcv_GetBusWuReason_t    GetBusWuReason;
    CanTrcv_SetWakeupMode_t     SetWakeupMode;
    CanTrcv_CheckWakeup_t       CheckWakeup;
}CanTrcv_FctP_tst;


typedef struct
{
    CONST(uint8, CANTRCV_CFG)             *CanTrcv_TrcvType;
#if (CANTRCV_CFG_CS9XX_USED == STD_ON)
    CONST(uint8, CANTRCV_CFG)             *CanTrcv_CddIdMapping_au8;
#endif
    CONST(CanTrcv_FctP_tst, RBA_TRCV_CFG) *CanTrcv_FctP_st;
#if CANTRCV_CFG_SPI_USED == STD_ON
    CONST(uint8, CANTRCV_CFG)             *CanTrcv_Cfg_SpiPos_au8;
    CONST(CanTrcv_Spi_tst, CANTRCV_CFG)   *CanTrcv_SpiArray_ast;
    CONST(Spi_DataType,CANTRCV_CFG)       *CanTrcv_CfgSpiChannel_ao;
    CONST (CanTrcv_PnTrcv_tst, CANTRCV_CFG)  *CanTrcv_PnTrcv_st;
#endif
}CanTrcv_ConfigType;

// local variables made public for debugging (CanTrcv151 - CanTrcv155)

#if (CANTRCV_CFG_DET_ENABLE == STD_ON)
extern VAR(boolean, CANTRCV_VAR) CanTrcv_Prv_InitState_b;    /* 0:=FALSE not init, TRUE: init */
#endif


/*  Extern Function Definations */
/***************************************************************************************************
*
*               CAN TRANSCEIVER DRIVER SPECIFIC FUNCTIONS
*
****************************************************************************************************
*/
FUNC (void,           CANTRCV_CODE) CanTrcv_Init( void);
FUNC (Std_ReturnType, CANTRCV_CODE) CanTrcv_SetOpMode( uint8 Transceiver,
                                        CanTrcv_TrcvModeType OpMode);
FUNC (Std_ReturnType, CANTRCV_CODE) CanTrcv_GetOpMode( uint8 Transceiver,
                                        P2VAR(CanTrcv_TrcvModeType, AUTOMATIC, CANTRCV_APPL_DATA) OpMode );
FUNC (Std_ReturnType, CANTRCV_CODE) CanTrcv_GetBusWuReason( uint8 Transceiver,
                                        P2VAR(CanTrcv_TrcvWakeupReasonType, AUTOMATIC, CANTRCV_APPL_DATA) reason);
#if (CANTRCV_GET_VERSION_INFO == STD_ON)
FUNC (void,           CANTRCV_CODE) CanTrcv_GetVersionInfo(
                                        P2VAR(Std_VersionInfoType, AUTOMATIC, CANTRCV_APPL_DATA) versioninfo);
#endif
FUNC (Std_ReturnType, CANTRCV_CODE) CanTrcv_SetWakeupMode( uint8 Transceiver,
                                        CanTrcv_TrcvWakeupModeType TrcvWakeupMode);
FUNC (Std_ReturnType, CANTRCV_CODE) CanTrcv_CheckWakeup( uint8 Transceiver);
FUNC (Std_ReturnType, CANTRCV_CODE) CanTrcv_CheckWakeFlag(uint8 Transceiver);
FUNC (Std_ReturnType, CANTRCV_CODE) CanTrcv_SetPNActivationState(CanTrcv_PNActivationType ActivationState);




# if (CANTRCV_HW_PN_SUPPORT == STD_ON)
FUNC (Std_ReturnType, CANTRCV_CODE) CanTrcv_ClearTrcvWufFlag(uint8 Transceiver);
FUNC(Std_ReturnType, CANTRCV_CODE) CanTrcv_ReadTrcvTimeoutFlag( uint8 Transceiver, CanTrcv_TrcvFlagStateType* FlagState );
FUNC(Std_ReturnType, CANTRCV_CODE) CanTrcv_ClearTrcvTimeoutFlag( uint8 Transceiver );
FUNC(Std_ReturnType, CANTRCV_CODE) CanTrcv_ReadTrcvSilenceFlag( uint8 Transceiver, CanTrcv_TrcvFlagStateType* FlagState );
FUNC (Std_ReturnType, CANTRCV_CODE) CanTrcv_GetTrcvSystemData(uint8 Transceiver, const uint32* TrcvSysData );
FUNC (void, CANTRCV_CODE) CanTrcv_MainFunctionDiagnostics( void );
# endif

# if ((CANTRCV_CFG_WAKEUP_BY_NODE_USED == STD_ON) || ( CANTRCV_CFG_SPI_TJA1145_USED == STD_ON ))
FUNC (void,           CANTRCV_CODE) CanTrcv_MainFunction( void );
# endif
# if CANTRCV_CFG_CY327_USED == STD_ON
FUNC(Std_ReturnType, CANTRCV_CODE) CanTrcv_Rb_GetError(P2VAR(uint32, AUTOMATIC, CANTRCV_APPL_DATA) Error_pu32);
# endif
#endif  // CANTRCV_CFG_CONFIGURED
#endif  /* CAN_TRCV_H_ */

/*<BASDKey>
 **********************************************************************************************************************
* $History___:
* 
* AR40.18.0.3; 1     25.09.2015 SUJ1SI
*   update
* 
* AR40.18.0.3; 0     18.09.2015 SUJ1SI
*   CSCRM00983749 [ComStd][CanTrcv] TJA1145 startup may not work correct
*   CSCRM00983727 [ComStd][CanTrcv][FrTrcv] Forwarding Errors due to SPI 
*   dependency by usage of NON-SPI Transceiver
* 
* AR40.18.0.1; 1     11.08.2015 SUJ1SI
*   update version
* 
* AR40.18.0.1; 0     11.08.2015 SUJ1SI
*   update version
* 
* AR40.18.0.0; 0     06.07.2015 SUJ1SI
*   update according CSCRM and review
* 
* AR40.17.1.2; 0     27.05.2015 SUJ1SI
*   -
* 
* AR40.17.1.1; 0     06.05.2015 SUJ1SI
*   update Version
* 
* AR40.17.1.0; 2     04.05.2015 SUJ1SI
*   update no
* 
* AR40.17.1.0; 1     30.04.2015 SUJ1SI
*   update
* 
* AR40.17.1.0; 0     24.04.2015 SUJ1SI
*   see CSCRM
* 
* $
**********************************************************************************************************************
</BASDKey>*/
