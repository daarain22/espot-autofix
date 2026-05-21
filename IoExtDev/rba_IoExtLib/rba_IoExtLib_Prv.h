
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
 ***************************************************************************************************
</RBHead>*/

/*!
 * \rba_comp rba_IoExtLib
 *  @{
 */

#ifndef RBA_IOEXTLIB_PRV_H
#define RBA_IOEXTLIB_PRV_H


#ifdef RBA_IOEXTLIB_CFG_MODULE_ACTIVE

/*
**********************************************************************************************************************
* Variables
**********************************************************************************************************************
*/


#define  RBA_IOEXTLIB_START_SEC_VAR_UNSPECIFIED
#include RBA_IOEXTLIB_MEMMAP_H

extern VAR(rba_IoExtLib_KeepAliveState_ten, RBA_IOEXTLIB_VAR) rba_IoExtLibKeepAlive_State_en;
extern VAR(rba_IoExtLib_KeepAliveNvmState_ten, RBA_IOEXTLIB_VAR) rba_IoExtLibKeepAlive_NvmReadStateIni_en;
extern VAR(rba_IoExtLib_KeepAliveNvmState_ten, RBA_IOEXTLIB_VAR) rba_IoExtLibKeepAlive_NvmReadStateDrv_en;
extern VAR(rba_IoExtLib_KeepAliveNvmState_ten, RBA_IOEXTLIB_VAR) rba_IoExtLibKeepAlive_NvmWriteStateIni_en;
extern VAR(rba_IoExtLib_KeepAliveNvmState_ten, RBA_IOEXTLIB_VAR) rba_IoExtLibKeepAlive_NvmWriteStateDrv_en;

#define  RBA_IOEXTLIB_STOP_SEC_VAR_UNSPECIFIED
#include RBA_IOEXTLIB_MEMMAP_H


#define  RBA_IOEXTLIB_START_SEC_VAR_UNSPECIFIED
#include RBA_IOEXTLIB_MEMMAP_H

extern VAR(rba_IoExtLib_KeepAliveStatus_tst, RBA_IOEXTLIB_VAR) rba_IoExtLibKeepAliveDrvStatus_st;
extern VAR(rba_IoExtLib_KeepAliveStatus_tst, RBA_IOEXTLIB_VAR) rba_IoExtLibKeepAliveIniStatus_st;

#define  RBA_IOEXTLIB_STOP_SEC_VAR_UNSPECIFIED
#include RBA_IOEXTLIB_MEMMAP_H


#define  RBA_IOEXTLIB_START_POWER_ON_INIT_32BIT
#include RBA_IOEXTLIB_MEMMAP_H

extern VAR(uint32, RBA_IOEXTLIB_VAR) rba_IoExtLib_KeepAliveDrvErrCyc_u32;
extern VAR(uint32, RBA_IOEXTLIB_VAR) rba_IoExtLib_KeepAliveIniErrCyc_u32;

#define  RBA_IOEXTLIB_STOP_POWER_ON_INIT_32BIT
#include RBA_IOEXTLIB_MEMMAP_H


#define  RBA_IOEXTLIB_START_SEC_VAR_32BIT
#include RBA_IOEXTLIB_MEMMAP_H

extern VAR(uint32, RBA_IOEXTLIB_VAR) rba_IoExtLib_KeepAliveDrvErrPerm_u32;
extern VAR(uint32, RBA_IOEXTLIB_VAR) rba_IoExtLib_KeepAliveIniErrPerm_u32;

#define  RBA_IOEXTLIB_STOP_SEC_VAR_32BIT
#include RBA_IOEXTLIB_MEMMAP_H


#define  RBA_IOEXTLIB_START_SEC_VAR_INIT_32
#include RBA_IOEXTLIB_MEMMAP_H

extern P2FUNC(void, AUTOMATIC, rba_IoExtLib_Timer_IntHandler_pfct)  (void);

#define  RBA_IOEXTLIB_STOP_SEC_VAR_INIT_32
#include RBA_IOEXTLIB_MEMMAP_H

#define  RBA_IOEXTLIB_START_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IOEXTLIB_MEMMAP_H

extern P2CONST(rba_IoExtLib_Pb_tst, AUTOMATIC, RBA_IOEXTLIB_VAR) rba_IoExtLib_Pb_pcst;
extern P2CONST(rba_IoExtLib_TstdFlg_Pb_tst, AUTOMATIC, RBA_IOEXTLIB_VAR) rba_IoExtLib_TstdFlg_Pb_pcst;

#define  RBA_IOEXTLIB_STOP_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IOEXTLIB_MEMMAP_H

#define RBA_IOEXTLIB_START_SEC_VAR_BOOLEAN
#include RBA_IOEXTLIB_MEMMAP_H

extern VAR(boolean, RBA_IOEXTLIB_VAR) rba_IoExtLib_KeepAliveStatus_b;

#define RBA_IOEXTLIB_STOP_SEC_VAR_BOOLEAN
#include RBA_IOEXTLIB_MEMMAP_H


#define  RBA_IOEXTLIB_START_SEC_VAR_8BIT
#include RBA_IOEXTLIB_MEMMAP_H

extern VAR(uint8, RBA_IOEXTLIB_VAR) rba_IoExtLib_NvmWriteCounter_u8;

#define  RBA_IOEXTLIB_STOP_SEC_VAR_8BIT
#include RBA_IOEXTLIB_MEMMAP_H

/*
**********************************************************************************************************************
* Private interface methods
**********************************************************************************************************************
*/
#define  RBA_IOEXTLIB_START_SEC_CODE
#include RBA_IOEXTLIB_MEMMAP_H

extern FUNC(void, RBA_IOEXTLIB_CODE)  rba_IoExtLib_Start_Gtm_Timer(uint32 tiValueUs_u32);

/* KeepAlive functions only needed if KeepAlive is active */
#if RBA_IOEXTLIB_KEEPALIVE_ACTIVE == STD_ON

#if RBA_IOEXTLIB_KEEPALIVE_GENERATE_RESET == STD_ON
extern FUNC(void, RBA_IOEXTLIB_APPL_CONST)  rba_IoExtLib_KeepAlive_Prv_PerformReset(
        rba_IoExtLib_KeepAliveVariant_ten KeepAliveVariant_en);
#endif

extern FUNC(rba_IoExtLib_KeepAliveNvmState_ten, RBA_IOEXTLIB_CODE)  rba_IoExtLib_Prv_KeepAlive_ReadNvmValue(
        P2VAR(rba_IoExtLib_KeepAliveNvmState_ten, AUTOMATIC, RBA_IOEXTLIB_APPL_DATA) NvmState_en,
        NvM_BlockIdType BlockId,
        P2VAR(uint32, AUTOMATIC, RBA_IOEXTLIB_APPL_DATA) NvmReadValue);

extern FUNC(boolean, RBA_IOEXTLIB_CODE)  rba_IoExtLib_Prv_KeepAlive_CheckDevices(
        rba_IoExtLib_KeepAliveVariant_ten KeepAliveVariant_en);

extern FUNC(rba_IoExtLib_KeepAliveNvmState_ten, RBA_IOEXTLIB_CODE)  rba_IoExtLib_Prv_KeepAlive_WriteNvmValue(
        P2VAR(rba_IoExtLib_KeepAliveNvmState_ten, AUTOMATIC, RBA_IOEXTLIB_APPL_DATA) NvmState_en,
        NvM_BlockIdType BlockId,
        P2VAR(uint32, AUTOMATIC, RBA_IOEXTLIB_APPL_DATA) NvmWriteValue);

#endif /* #if RBA_IOEXTLIB_KEEPALIVE_ACTIVE == STD_ON */

#define  RBA_IOEXTLIB_STOP_SEC_CODE
#include RBA_IOEXTLIB_MEMMAP_H


#ifdef RBA_IOEXTLIB_TESTEDFLAGS_ACTIVE
#ifdef RBA_IOEXTLIB_TESTEDFLAGS_TRACING
//---------------------------------------------------------------------------------------------------------------------
// tracing functions for tested-flags-debugging. functions are defined inside rba_IoExtLib_TestedFlagsTracing.c
//---------------------------------------------------------------------------------------------------------------------
// following include is needed for tracing of PwmSnapShot-Function
#if( defined(RBA_IOEXTLIB_TESTEDFLAGS_PWM) || defined(RBA_IOEXTLIB_TESTEDFLAGS_HBR) )
#include "rba_IoMcuPwm.h"
#endif

#define  RBA_IOEXTLIB_START_SEC_CODE
#include RBA_IOEXTLIB_MEMMAP_H

extern FUNC(void,  RBA_IOEXTLIB_CODE) trcInitialize( void );
extern FUNC(void,  RBA_IOEXTLIB_CODE) trcStart( uint16 extLibDevType_u16, uint16 extLibDevNumb_u16, uint16 extLibSigId_u16 );
extern FUNC(void,  RBA_IOEXTLIB_CODE) trcStartHbr( uint16 extLibDevType_u16, uint16 extLibDevNumb_u16, uint16 extLibSigId_u16 );
extern FUNC(void,  RBA_IOEXTLIB_CODE) trcStop( void );
extern FUNC(void,  RBA_IOEXTLIB_CODE) trcErrStop( void );
extern FUNC(uint8, RBA_IOEXTLIB_CODE) trcState( void );
extern FUNC(void,  RBA_IOEXTLIB_CODE) trcCallOfMeasurementEnd( uint16 deviceType_u16, uint16 deviceNumber_u16 );
extern FUNC(void,  RBA_IOEXTLIB_CODE) trcCallOfMeasurementEndError( uint16 deviceType_u16, uint16 deviceNumber_u16, uint8 sigState_u8 );
extern FUNC(void,  RBA_IOEXTLIB_CODE) trcCallOfMeasurementEndSignal( uint16 deviceType_u16, uint16 sigId_u16, uint8 tstdFlgsResult_u8 );
extern FUNC(void,  RBA_IOEXTLIB_CODE) trcCallOfReadFlags( uint16 deviceType_u16, uint16 sigId_u16, uint8 tstdFlgs_u8 );
extern FUNC(void,  RBA_IOEXTLIB_CODE) trcCallOfMeasurementStart( uint16 deviceType_u16,  uint16 deviceNumber_u16 );
extern FUNC(void,  RBA_IOEXTLIB_CODE) trcSignalMeasurementBegin( uint16 deviceType_u16, uint16 sigId_u16, uint8 sigState_u8 );
extern FUNC(void,  RBA_IOEXTLIB_CODE) trcCallOfEdgeNotification( uint16 deviceType_u16, uint16 sigId_u16, uint8 sigState_u8, uint8 updatedTstdFlgs_u8 );
extern FUNC(void,  RBA_IOEXTLIB_CODE) trcEdgeNotificationSignalError( uint16 deviceType_u16, uint16 sigId_u16, uint8 sigState_u8, uint8 updatedTstdFlgs_u8 );
extern FUNC(void,  RBA_IOEXTLIB_CODE) trcHbrDirectionChangeNotification( uint16 deviceType_u16, uint16 sigId_u16, uint8 sigDirection_u8, uint8 updatedTstdFlgs_u8 );
extern FUNC(void,  RBA_IOEXTLIB_CODE) trcHbrDirectionChangeNotificationError( uint16 deviceType_u16, uint16 sigId_u16, uint8 sigDirection_u8, uint8 updatedTstdFlgs_u8 );
extern FUNC(void,  RBA_IOEXTLIB_CODE) trcHbrDisableChangeNotification( uint16 deviceType_u16, uint16 sigId_u16, uint8 sigDisableSt_u8, uint8 updatedTstdFlgs_u8 );
extern FUNC(void,  RBA_IOEXTLIB_CODE) trcHbrDisableChangeNotificationError( uint16 deviceType_u16, uint16 sigId_u16, uint8 sigDisableSt_u8, uint8 updatedTstdFlgs_u8 );
extern FUNC(void,  RBA_IOEXTLIB_CODE) trcCallOfGetDiagInfo( uint32 diagInfo_u32, uint8 sigState_u8 );
#ifdef RBA_IOEXTLIB_TESTEDFLAGS_PWM
extern FUNC(void,  RBA_IOEXTLIB_CODE) trcCallOfPwmSnapShot(  uint16 deviceType_u16, uint16 sigId_u16, Pwm_SnapshotType pwmSnapshot_st );
#endif

#define  RBA_IOEXTLIB_STOP_SEC_CODE
#include RBA_IOEXTLIB_MEMMAP_H

#endif /* RBA_IOEXTLIB_TESTEDFLAGS_TRACING */
#endif /* RBA_IOEXTLIB_TESTEDFLAGS_ACTIVE */

#endif /* RBA_IOEXTLIB_CFG_MODULE_ACTIVE */

#endif /* RBA_IOEXTLIB_PRV_H */

