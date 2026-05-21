

/*<BASDKey>
 **********************************************************************************************************************
*
* COPYRIGHT RESERVED, 2011 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\rba_Trcv$
* $Class_____:XPT$
* $Name______:rba_Trcv_comment$
* $Variant___:AR40.18.0.1$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

/*<VersionHead>
 * This Configuration File is generated using versions (automatically filled in) as listed below.
 *
 * $Generator__: B_BSW_AR40.18.0.0           Module Package Version
 * $Editor_____: ECU.WorX_2015.1.1             Tool Version
 * $Model______: 2.3.0.4              ECU Parameter Definition Version
 *

 </VersionHead>*/

/*
 ***************************************************************************************************
 * Protected  Includes
 ***************************************************************************************************
 */
# include "rba_Trcv.h"


CONST(Dio_ChannelType,RBA_TRCV_CFG) rba_Trcv_DioArray[]=
{
     DioConf_DioChannel_PBCFG_0_1_Port1Pin0_Port1Pin1, /*  0 CY327 WakeupSignalisation, CanTrcv_CY327  */
     DioConf_DioChannel_PBCFG_0_1_Port1Pin0_Port1Pin1, /*  1 CY327 WakeupSignalisation, CanTrcv_CY327  */
     DioConf_DioChannel_PBCFG_0_1_Port1Pin0_Port1Pin1  /*  2 TJA1042 Standby, CanTrcv_TJA1042  */
};


CONST(rba_Trcv_ModeStructChain_tst,RBA_TRCV_CFG) rba_Trcv_SetModeStructChain[]=
{                           /* {prtFuc, IoNr, Value, WaitTime} !Ordering according bustype mode because of direct access!*/
    {&rba_Trcv_ChangeModeFunction1, 2, STD_LOW, 0},     /* 0 TJA1042 1  NormalMode */
    {NULL_PTR, 2, STD_HIGH, 0},     /* 1 TJA1042 1  ReceiveOnlyMode */
    {NULL_PTR, 2, STD_HIGH, 0},     /* 2 TJA1042 1  StandbyMode */
    {NULL_PTR, 2, STD_HIGH, 0}     /* 3 TJA1042 1  SleepMode */
};

CONST(uint8,RBA_TRCV_CFG) rba_Trcv_SetModeStructChainPos_au8[]=
{
      0    // 0 CanTrcv_TJA1042  NormalMode
    , 1    // 1 CanTrcv_TJA1042  ReceiveOnlyMode
    , 2    // 2 CanTrcv_TJA1042  StandbyMode
    , 3    // 3 CanTrcv_TJA1042  SleepMode
    , 4    // 4 End
};

/* Pins in rba_Trcv_DioArray which has to be read to calcualted mode*/
CONST(uint8,RBA_TRCV_CFG) rba_Trcv_GetModePinChain_au8[]=
{
    2, 2   /* 0 TJA1042 (Trcv1) */
};

CONST(rba_Trcv_TrcvModeType_ten,RBA_TRCV_CFG) rba_Trcv_GetModeArray[]= /* ListNr (see), Table From PinState to Mode */
{




    /*  TJA1042, Bit0=STB, See table rba_Trcv_GetModePinChain_au8  */
    RBA_TRCV_TRCVMODE_NORMAL,RBA_TRCV_TRCVMODE_STANDBY, RBA_TRCV_TRCVMODE_STANDBY, RBA_TRCV_TRCVMODE_STANDBY
};





CONST(rba_Trcv_IsrFctPtrType,RBA_TRCV_CFG) rba_Trcv_Entercritical[]=
{
  &rba_Trcv_SchM_Enter_CanTrcv_Resource
};

CONST(rba_Trcv_IsrFctPtrType,RBA_TRCV_CFG) rba_Trcv_Leavecritical[]=
{
  &rba_Trcv_SchM_Exit_CanTrcv_Resource
};


CONST(rba_Trcv_ConfigData_tst,RBA_TRCV_CFG) rba_Trcv_ConfigData[RBA_TRCV_CFG_NUMBER_OF_TRCV]=
{
    {                                   /* Transceiver:0  CY327  CanTrcv_CY327 */
        RBA_TRCV_BUSTYPE_CAN ,           /* BusType:0=CAN, 1=LIN, 2=Fr */
        RBA_TRCV_CONNECTIONTYPE_UNUSED,    /* 0=unused, 1=no Config, 2=DIO, 3=SPI */
        0,                              /* WakeupPossibility: 0=No WakeupPossibility; >0:Wakeupfunction */
        RBA_TRCV_TRCVMODE_NORMAL,       /* Init state */
        0,                              /* GetModeArray: Startpos in array rba_Trcv_GetModeArray*/
        0,                              /* RetryCountInInit not used for CAN*/
        0,                              /* WaitCount */
        0,                              /* WaitInit Accumulated time for WaitAfterRead   */
        0,                              /* StartDio: StartPosition in rba_Trcv_DioArray */
        0,                              /* ErrorPinPos: Position of ErrorPin in rba_Trcv_DioArray */
        0,                              /* WakePinPos: Position of wakekup indication pin in rba_Trcv_DioArray */
        {0,1},                          /* SetMode: startpos in array rba_Trcv_SetModeStructChain, function number*/
        {0,1},                          /* GetMode: startpos in array rba_Trcv_GetModePinChain_au8, function number*/
        {0,2},                          /* Struct GetError {Dio: startpos in ErrorBitStruct; SPI: rba_Trcv_SpiArray_ast }{funcNo}*/
    },
    {                                   /* Transceiver:1  TJA1042  CanTrcv_TJA1042 */
        RBA_TRCV_BUSTYPE_CAN ,           /* BusType:0=CAN, 1=LIN, 2=Fr */
        RBA_TRCV_CONNECTIONTYPE_DIO,    /* 0=unused, 1=no Config, 2=DIO, 3=SPI */
        0,                              /* WakeupPossibility: 0=No WakeupPossibility; >0:Wakeupfunction */
        RBA_TRCV_TRCVMODE_NORMAL,       /* Init state */
        0,                              /* GetModeArray: Startpos in array rba_Trcv_GetModeArray*/
        0,                              /* RetryCountInInit not used for CAN*/
        0,                              /* WaitCount */
        50,                              /* WaitInit Accumulated time for WaitAfterRead   */
        2,                              /* StartDio: StartPosition in rba_Trcv_DioArray */
        3,                              /* ErrorPinPos: Position of ErrorPin in rba_Trcv_DioArray */
        3,                              /* WakePinPos: Position of wakekup indication pin in rba_Trcv_DioArray */
        {0,0},                          /* SetMode: startpos in array rba_Trcv_SetModeStructChain, function number*/
        {0,0},                          /* GetMode: startpos in array rba_Trcv_GetModePinChain_au8, function number*/
        {0,2},                          /* Struct GetError {Dio: startpos in ErrorBitStruct; SPI: rba_Trcv_SpiArray_ast }{funcNo}*/
    }
};

/* Start/End of trcv-index of each bus type. Generated only if DET is enabled */
CONST(uint8,RBA_TRCV_CFG) rba_Trcv_Index[]=
{
    0                                                                 /* to use same table for start and End-Index */
    ,RBA_TRCV_CFG_NUMBER_OF_FRTRCV + RBA_TRCV_CFG_NUMBER_OF_CANTRCV   /* last index of CanTrcv */
};


CONST(uint8,RBA_TRCV_CFG) rba_Trcv_ModuleId[RBA_TRCV_CFG_NUMBER_OF_BUSTYPES]=
{
    70,         /* CANTRCV_MODULE_ID */
};

