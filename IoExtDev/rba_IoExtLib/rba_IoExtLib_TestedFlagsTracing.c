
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

//=====================================================================================================================
/*
***********************************************************************************************************************
* Includes
***********************************************************************************************************************
*/
#include "rba_IoExtLib.h"

#ifdef RBA_IOEXTLIB_CFG_MODULE_ACTIVE
#ifdef RBA_IOEXTLIB_TESTEDFLAGS_ACTIVE
#ifdef RBA_IOEXTLIB_TESTEDFLAGS_TRACING

/* MR12 RULE 20.13 VIOLATION: Okay here warning is intentionally not activated, TestedFlags tracing is not active  */
#warning "ATTENTION: tracing utility for debugging TestedFlags is activated --> additional RAM and runtime consumption"

#include "Mcu.h"
#if (!defined(MCU_AR_RELEASE_MAJOR_VERSION) || (MCU_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTLIB_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(MCU_AR_RELEASE_MINOR_VERSION) || (MCU_AR_RELEASE_MINOR_VERSION != RBA_IOEXTLIB_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_IoExtLib_Cfg_SchM.h"
#include "rba_IoExtLib_Prv.h"

#if( defined(RBA_IOEXTLIB_TESTEDFLAGS_PWM) || defined(RBA_IOEXTLIB_TESTEDFLAGS_HBR) )
#include "rba_IoMcuPwm.h" // needed for tracing PwmSnapshot-Function
#endif

//=====================================================================================================================
//---------------------------------------------------------------------------------------------------------------------
// usage of free bits inside Diag-Frame for tracing-purposes
#define IOEXTLIB_TRC_HBR_DIRECTION          (0x10<<22)
#define IOEXTLIB_TRC_HBR_DISABLE            (0x20<<22)

#define IOEXTLIB_TRC_MEASUREMENT_END           (1<<22)
#define IOEXTLIB_TRC_MEASUREMENT_START         (2<<22)
#define IOEXTLIB_TRC_EDGE_NOTIFICATION         (3<<22)
#define IOEXTLIB_TRC_HBR_DIR_CHNG_NOTIFIC      (3<<22)
#define IOEXTLIB_TRC_HBR_DIS_CHNG_NOTIFIC      (3<<22)
#define IOEXTLIB_TRC_GET_DIAG_INFO             (4<<22)
#define IOEXTLIB_TRC_TRACE_TYPE_HBR            (5<<22)
#define IOEXTLIB_TRC_SIG_MEASUREMENT_BEGIN     (6<<22)
#define IOEXTLIB_TRC_READ_FLAGS                (7<<22)
#define IOEXTLIB_TRC_FREE_00000000             (8<<22)
#define IOEXTLIB_TRC_BUFFER_OVERFLOW           (9<<22)
#define IOEXTLIB_TRC_END_OF_TRACE             (10<<22)
#define IOEXTLIB_TRC_TEST_FAILED              (11<<22)
#define IOEXTLIB_TRC_PWM_SNAPSHOT             (12<<22)
#define IOEXTLIB_TRC_EDGE_NOTIFIC_SIG_ERROR   (13<<22)
#define IOEXTLIB_TRC_HBR_DIR_CHNG_NOTIFIC_ERR (13<<22)
#define IOEXTLIB_TRC_HBR_DIS_CHNG_NOTIFIC_ERR (13<<22)
#define IOEXTLIB_TRC_MEASUREMENT_END_ERROR    (14<<22)
#define IOEXTLIB_TRC_MEASUREMENT_END_SIGNAL   (15<<22)

#define IOEXTLIB_TRC_SIGNAL_STATE_MASK       (0xF<<12)
#define IOEXTLIB_TRC_SIGNAL_STATE_OFF        (0xA<<12)
#define IOEXTLIB_TRC_SIGNAL_STATE_ON         (0xE<<12)

#define IOEXTLIB_TRC_PWM_SNAPSHOT_OVERFL_DT1   (1<<18)
#define IOEXTLIB_TRC_PWM_SNAPSHOT_OVERFL_DT2   (1<<19)
#define IOEXTLIB_TRC_PWM_SNAPSHOT_OVERFL_DT3   (1<<20)

//---------------------------------------------------------------------------------------------------------------------
// module local variables
#define  RBA_IOEXTLIB_START_SEC_VAR_UNSPECIFIED
#include RBA_IOEXTLIB_MEMMAP_H
       uint32 TstdFlgsTrc_traceId_u32            = 0;
static uint8  TstdFlgsTrc_traceActive_u8         = 0;
static uint8  TstdFlgsTrc_traceTypeHbr_u8        = 0;
static uint32 TstdFlgsTrc_traceStartTime_u32     = 0;
       uint32 TstdFlgsTrc_extLibDevType_u16      = 0;
       uint32 TstdFlgsTrc_extLibDevNumb_u16      = 0;
       uint32 TstdFlgsTrc_extLibSigId_u16        = 0;

       uint32 TstdFlgsTrc_ticsPerMicroSecs_u32   = 0;

#if (MCU_RB_MACHINE_TYPE == MCU_RB_JDP_UC1_DEV1)
#define IOEXTLIB_TRC_BUF_LEN     10
#elif (MCU_RB_MACHINE_TYPE == MCU_RB_JDP_UC1_DEV2)
#define IOEXTLIB_TRC_BUF_LEN    100
#else
#define IOEXTLIB_TRC_BUF_LEN   2000
#endif
static uint32 TstdFlgsTrc_TraceTimeStmp_au32[IOEXTLIB_TRC_BUF_LEN];
static uint32 TstdFlgsTrc_TraceBuffer_au32[IOEXTLIB_TRC_BUF_LEN];

#define  RBA_IOEXTLIB_STOP_SEC_VAR_UNSPECIFIED
#include RBA_IOEXTLIB_MEMMAP_H

//---------------------------------------------------------------------------------------------------------------------
//#define RBA_IOEXTLIB_TESTEDFLAGS_TRACING_WO_TESTCD
#ifdef RBA_IOEXTLIB_TESTEDFLAGS_TRACING_WO_TESTCD
#define PREPARE_TRC \
    if( TstdFlgsTrc_traceId_u32 == 0 ) \
    { \
        TstdFlgsTrc_traceStartTime_u32   = Mcu_Rb_GetSysTicks(); \
    } \

#else
#define PREPARE_TRC
#endif

//---------------------------------------------------------------------------------------------------------------------
#define INCREMENT_TRC_COUNTER \
    TstdFlgsTrc_traceId_u32++; \
    if( IOEXTLIB_TRC_BUF_LEN <= TstdFlgsTrc_traceId_u32 ) \
    { \
        TstdFlgsTrc_TraceBuffer_au32[IOEXTLIB_TRC_BUF_LEN-1] = IOEXTLIB_TRC_BUFFER_OVERFLOW; \
        TstdFlgsTrc_traceId_u32 = IOEXTLIB_TRC_BUF_LEN; \
        TstdFlgsTrc_traceActive_u8 = 0; \
    }\

/*
***********************************************************************************************************************
* Code
***********************************************************************************************************************
*/
#define  RBA_IOEXTLIB_START_SEC_CODE
#include RBA_IOEXTLIB_MEMMAP_H


//---------------------------------------------------------------------------------------------------------------------
FUNC(void, RBA_IOEXTLIB_CODE)  trcInitialize( void )
{
    TstdFlgsTrc_ticsPerMicroSecs_u32 = MCU_RB_US_TO_TICKS( 1 );
}

//---------------------------------------------------------------------------------------------------------------------
FUNC(void, RBA_IOEXTLIB_CODE)  trcCallOfMeasurementEnd( uint16 deviceType_u16, uint16 deviceNumber_u16 )
{
    if( TstdFlgsTrc_traceActive_u8 )
        {
        if( ( TstdFlgsTrc_extLibDevType_u16 == deviceType_u16 ) &&
            ( TstdFlgsTrc_extLibDevNumb_u16 == deviceNumber_u16 ) )
        {
            SchM_Enter_rba_IoExtLib_GlobalVariables();
            if( TstdFlgsTrc_traceActive_u8 )
            {
                PREPARE_TRC; // prepare tracing if necessary
                TstdFlgsTrc_TraceTimeStmp_au32[TstdFlgsTrc_traceId_u32] = Mcu_Rb_GetSysTicks() - TstdFlgsTrc_traceStartTime_u32;
                TstdFlgsTrc_TraceBuffer_au32[TstdFlgsTrc_traceId_u32]   = IOEXTLIB_TRC_MEASUREMENT_END;
                INCREMENT_TRC_COUNTER;
            }
            SchM_Exit_rba_IoExtLib_GlobalVariables();
        }
    }
}

//---------------------------------------------------------------------------------------------------------------------
FUNC(void, RBA_IOEXTLIB_CODE)  trcCallOfMeasurementEndError( uint16 deviceType_u16, uint16 deviceNumber_u16, uint8 sigState_u8 )
{
    if( TstdFlgsTrc_traceActive_u8 )
        {
        if( ( TstdFlgsTrc_extLibDevType_u16 == deviceType_u16 ) &&
            ( TstdFlgsTrc_extLibDevNumb_u16 == deviceNumber_u16 ) )
        {
            SchM_Enter_rba_IoExtLib_GlobalVariables();
            if( TstdFlgsTrc_traceActive_u8 )
            {
                PREPARE_TRC; // prepare tracing if necessary
                TstdFlgsTrc_TraceTimeStmp_au32[TstdFlgsTrc_traceId_u32] = Mcu_Rb_GetSysTicks() - TstdFlgsTrc_traceStartTime_u32;
                TstdFlgsTrc_TraceBuffer_au32[TstdFlgsTrc_traceId_u32]   = (uint32) sigState_u8 |
                                                                          IOEXTLIB_TRC_MEASUREMENT_END_ERROR;
                INCREMENT_TRC_COUNTER;
            }
            SchM_Exit_rba_IoExtLib_GlobalVariables();
        }
    }
}

//---------------------------------------------------------------------------------------------------------------------
FUNC(void, RBA_IOEXTLIB_CODE)   trcCallOfMeasurementEndSignal( uint16 deviceType_u16, uint16 sigId_u16, uint8 tstdFlgsResult_u8 )
{
    if( TstdFlgsTrc_traceActive_u8 )
    {
        if( ( TstdFlgsTrc_extLibDevType_u16 == deviceType_u16 ) &&
            ( TstdFlgsTrc_extLibSigId_u16 == sigId_u16 ) )
        {
            SchM_Enter_rba_IoExtLib_GlobalVariables();
            if( TstdFlgsTrc_traceActive_u8 )
            {
                PREPARE_TRC; // prepare tracing if necessary
                TstdFlgsTrc_TraceTimeStmp_au32[TstdFlgsTrc_traceId_u32] = Mcu_Rb_GetSysTicks() - TstdFlgsTrc_traceStartTime_u32;
                TstdFlgsTrc_TraceBuffer_au32[TstdFlgsTrc_traceId_u32]   = (uint32) tstdFlgsResult_u8 |
                                                                          IOEXTLIB_TRC_MEASUREMENT_END_SIGNAL;
                INCREMENT_TRC_COUNTER;
            }
            SchM_Exit_rba_IoExtLib_GlobalVariables();
        }
    }
}

//---------------------------------------------------------------------------------------------------------------------
FUNC(void, RBA_IOEXTLIB_CODE)   trcCallOfReadFlags( uint16 deviceType_u16, uint16 sigId_u16, uint8 tstdFlgs_u8 )
{
    if( TstdFlgsTrc_traceActive_u8 )
    {
        if( ( TstdFlgsTrc_extLibDevType_u16 == deviceType_u16 ) &&
            ( TstdFlgsTrc_extLibSigId_u16 == sigId_u16 ) )
        {
            SchM_Enter_rba_IoExtLib_GlobalVariables();
            if( TstdFlgsTrc_traceActive_u8 )
            {
                PREPARE_TRC; // prepare tracing if necessary
                TstdFlgsTrc_TraceTimeStmp_au32[TstdFlgsTrc_traceId_u32] = Mcu_Rb_GetSysTicks() - TstdFlgsTrc_traceStartTime_u32;
                TstdFlgsTrc_TraceBuffer_au32[TstdFlgsTrc_traceId_u32]   = (uint32) tstdFlgs_u8 |
                                                                          IOEXTLIB_TRC_READ_FLAGS;
                INCREMENT_TRC_COUNTER;
            }
            SchM_Exit_rba_IoExtLib_GlobalVariables();
        }
    }
}

//---------------------------------------------------------------------------------------------------------------------
FUNC(void, RBA_IOEXTLIB_CODE)  trcCallOfMeasurementStart( uint16 deviceType_u16, uint16 deviceNumber_u16 )
{
    if( TstdFlgsTrc_traceActive_u8 )
        {
        if( ( TstdFlgsTrc_extLibDevType_u16 == deviceType_u16 ) &&
            ( TstdFlgsTrc_extLibDevNumb_u16 == deviceNumber_u16 ) )
        {
            SchM_Enter_rba_IoExtLib_GlobalVariables();
            if( TstdFlgsTrc_traceActive_u8 )
            {
                PREPARE_TRC; // prepare tracing if necessary
                TstdFlgsTrc_TraceTimeStmp_au32[TstdFlgsTrc_traceId_u32] = Mcu_Rb_GetSysTicks() - TstdFlgsTrc_traceStartTime_u32;
                TstdFlgsTrc_TraceBuffer_au32[TstdFlgsTrc_traceId_u32]   = IOEXTLIB_TRC_MEASUREMENT_START;
                INCREMENT_TRC_COUNTER;
            }
            SchM_Exit_rba_IoExtLib_GlobalVariables();
        }
    }
}

//---------------------------------------------------------------------------------------------------------------------
FUNC(void, RBA_IOEXTLIB_CODE)  trcSignalMeasurementBegin( uint16 deviceType_u16, uint16 sigId_u16, uint8 sigState_u8 )
{
    if( TstdFlgsTrc_traceActive_u8 )
    {
        if( ( TstdFlgsTrc_extLibDevType_u16 == deviceType_u16 ) &&
            ( TstdFlgsTrc_extLibSigId_u16 == sigId_u16 ) )
        {
            SchM_Enter_rba_IoExtLib_GlobalVariables();
            if( TstdFlgsTrc_traceActive_u8 )
            {
                PREPARE_TRC; // prepare tracing if necessary
                TstdFlgsTrc_TraceTimeStmp_au32[TstdFlgsTrc_traceId_u32] = Mcu_Rb_GetSysTicks() - TstdFlgsTrc_traceStartTime_u32;
                TstdFlgsTrc_TraceBuffer_au32[TstdFlgsTrc_traceId_u32]   = (uint32) sigState_u8 | IOEXTLIB_TRC_SIG_MEASUREMENT_BEGIN;
                INCREMENT_TRC_COUNTER;
            }
            SchM_Exit_rba_IoExtLib_GlobalVariables();
        }
    }
}

//---------------------------------------------------------------------------------------------------------------------
FUNC(void, RBA_IOEXTLIB_CODE)  trcCallOfEdgeNotification( uint16 deviceType_u16, uint16 sigId_u16, uint8 sigState_u8, uint8 updatedTstdFlgs_u8 )
{
    if( TstdFlgsTrc_traceActive_u8 )
    {
        if( ( TstdFlgsTrc_extLibDevType_u16 == deviceType_u16 ) &&
            ( TstdFlgsTrc_extLibSigId_u16 == sigId_u16 ) )
        {
            SchM_Enter_rba_IoExtLib_GlobalVariables();
            if( TstdFlgsTrc_traceActive_u8 )
            {
                PREPARE_TRC; // prepare tracing if necessary
                TstdFlgsTrc_TraceTimeStmp_au32[TstdFlgsTrc_traceId_u32] = Mcu_Rb_GetSysTicks() - TstdFlgsTrc_traceStartTime_u32;
                TstdFlgsTrc_TraceBuffer_au32[TstdFlgsTrc_traceId_u32]   = (uint32) sigState_u8 |
                                                                          (uint32) (updatedTstdFlgs_u8<<8) |
                                                                          IOEXTLIB_TRC_EDGE_NOTIFICATION;
                INCREMENT_TRC_COUNTER;
            }
            SchM_Exit_rba_IoExtLib_GlobalVariables();
        }
    }
}

//---------------------------------------------------------------------------------------------------------------------
FUNC(void, RBA_IOEXTLIB_CODE)  trcEdgeNotificationSignalError( uint16 deviceType_u16, uint16 sigId_u16, uint8 sigState_u8, uint8 updatedTstdFlgs_u8 )
{
    if( TstdFlgsTrc_traceActive_u8 )
    {
        if( ( TstdFlgsTrc_extLibDevType_u16 == deviceType_u16 ) &&
            ( TstdFlgsTrc_extLibSigId_u16 == sigId_u16 ) )
        {
            SchM_Enter_rba_IoExtLib_GlobalVariables();
            if( TstdFlgsTrc_traceActive_u8 )
            {
                PREPARE_TRC; // prepare tracing if necessary
                TstdFlgsTrc_TraceTimeStmp_au32[TstdFlgsTrc_traceId_u32] = Mcu_Rb_GetSysTicks() - TstdFlgsTrc_traceStartTime_u32;
                TstdFlgsTrc_TraceBuffer_au32[TstdFlgsTrc_traceId_u32]   = (uint32) sigState_u8 |
                                                                          (uint32) (updatedTstdFlgs_u8<<8) |
                                                                          IOEXTLIB_TRC_EDGE_NOTIFIC_SIG_ERROR;
                INCREMENT_TRC_COUNTER;
            }
            SchM_Exit_rba_IoExtLib_GlobalVariables();
        }
    }
}

//---------------------------------------------------------------------------------------------------------------------
FUNC(void, RBA_IOEXTLIB_CODE)  trcHbrDirectionChangeNotification( uint16 deviceType_u16, uint16 sigId_u16, uint8 sigDirection_u8, uint8 updatedTstdFlgs_u8 )
{
    if( TstdFlgsTrc_traceActive_u8 )
    {
        if( ( TstdFlgsTrc_extLibDevType_u16 == deviceType_u16 ) &&
            ( TstdFlgsTrc_extLibSigId_u16 == sigId_u16 ) )
        {
            SchM_Enter_rba_IoExtLib_GlobalVariables();
            if( TstdFlgsTrc_traceActive_u8 )
            {
                PREPARE_TRC; // prepare tracing if necessary
                TstdFlgsTrc_TraceTimeStmp_au32[TstdFlgsTrc_traceId_u32] = Mcu_Rb_GetSysTicks() - TstdFlgsTrc_traceStartTime_u32;
                TstdFlgsTrc_TraceBuffer_au32[TstdFlgsTrc_traceId_u32]   = (uint32) sigDirection_u8 |
                                                                          (uint32) (updatedTstdFlgs_u8<<8) |
                                                                          IOEXTLIB_TRC_HBR_DIR_CHNG_NOTIFIC |
                                                                          IOEXTLIB_TRC_HBR_DIRECTION;
                INCREMENT_TRC_COUNTER;
            }
            SchM_Exit_rba_IoExtLib_GlobalVariables();
        }
    }
}

//---------------------------------------------------------------------------------------------------------------------
FUNC(void, RBA_IOEXTLIB_CODE)  trcHbrDirectionChangeNotificationError( uint16 deviceType_u16, uint16 sigId_u16, uint8 sigDirection_u8, uint8 updatedTstdFlgs_u8 )
{
    if( TstdFlgsTrc_traceActive_u8 )
    {
        if( ( TstdFlgsTrc_extLibDevType_u16 == deviceType_u16 ) &&
            ( TstdFlgsTrc_extLibSigId_u16 == sigId_u16 ) )
        {
            SchM_Enter_rba_IoExtLib_GlobalVariables();
            if( TstdFlgsTrc_traceActive_u8 )
            {
                PREPARE_TRC; // prepare tracing if necessary
                TstdFlgsTrc_TraceTimeStmp_au32[TstdFlgsTrc_traceId_u32] = Mcu_Rb_GetSysTicks() - TstdFlgsTrc_traceStartTime_u32;
                TstdFlgsTrc_TraceBuffer_au32[TstdFlgsTrc_traceId_u32]   = (uint32) sigDirection_u8 |
                                                                          (uint32) (updatedTstdFlgs_u8<<8) |
                                                                          IOEXTLIB_TRC_HBR_DIR_CHNG_NOTIFIC_ERR |
                                                                          IOEXTLIB_TRC_HBR_DIRECTION;
                INCREMENT_TRC_COUNTER;
            }
            SchM_Exit_rba_IoExtLib_GlobalVariables();
        }
    }
}

//---------------------------------------------------------------------------------------------------------------------
FUNC(void, RBA_IOEXTLIB_CODE)  trcHbrDisableChangeNotification( uint16 deviceType_u16, uint16 sigId_u16, uint8 sigDisableSt_u8, uint8 updatedTstdFlgs_u8 )
{
    if( TstdFlgsTrc_traceActive_u8 )
    {
        if( ( TstdFlgsTrc_extLibDevType_u16 == deviceType_u16 ) &&
            ( TstdFlgsTrc_extLibSigId_u16 == sigId_u16 ) )
        {
            SchM_Enter_rba_IoExtLib_GlobalVariables();
            if( TstdFlgsTrc_traceActive_u8 )
            {
                PREPARE_TRC; // prepare tracing if necessary
                TstdFlgsTrc_TraceTimeStmp_au32[TstdFlgsTrc_traceId_u32] = Mcu_Rb_GetSysTicks() - TstdFlgsTrc_traceStartTime_u32;
                TstdFlgsTrc_TraceBuffer_au32[TstdFlgsTrc_traceId_u32]   = (uint32) sigDisableSt_u8 |
                                                                          (uint32) (updatedTstdFlgs_u8<<8) |
                                                                          IOEXTLIB_TRC_HBR_DIS_CHNG_NOTIFIC |
                                                                          IOEXTLIB_TRC_HBR_DISABLE;
                INCREMENT_TRC_COUNTER;
            }
            SchM_Exit_rba_IoExtLib_GlobalVariables();
        }
    }
}

//---------------------------------------------------------------------------------------------------------------------
FUNC(void, RBA_IOEXTLIB_CODE)  trcHbrDisableChangeNotificationError( uint16 deviceType_u16, uint16 sigId_u16, uint8 sigDisableSt_u8, uint8 updatedTstdFlgs_u8 )
{
    if( TstdFlgsTrc_traceActive_u8 )
    {
        if( ( TstdFlgsTrc_extLibDevType_u16 == deviceType_u16 ) &&
            ( TstdFlgsTrc_extLibSigId_u16 == sigId_u16 ) )
        {
            SchM_Enter_rba_IoExtLib_GlobalVariables();
            if( TstdFlgsTrc_traceActive_u8 )
            {
                PREPARE_TRC; // prepare tracing if necessary
                TstdFlgsTrc_TraceTimeStmp_au32[TstdFlgsTrc_traceId_u32] = Mcu_Rb_GetSysTicks() - TstdFlgsTrc_traceStartTime_u32;
                TstdFlgsTrc_TraceBuffer_au32[TstdFlgsTrc_traceId_u32]   = (uint32) sigDisableSt_u8 |
                                                                          (uint32) (updatedTstdFlgs_u8<<8) |
                                                                          IOEXTLIB_TRC_HBR_DIS_CHNG_NOTIFIC_ERR |
                                                                          IOEXTLIB_TRC_HBR_DISABLE;
                INCREMENT_TRC_COUNTER;
            }
            SchM_Exit_rba_IoExtLib_GlobalVariables();
        }
    }
}

//---------------------------------------------------------------------------------------------------------------------
FUNC(void, RBA_IOEXTLIB_CODE)  trcCallOfGetDiagInfo( uint32 diagInfo_u32, uint8 sigState_u8 )
{
    if( TstdFlgsTrc_traceActive_u8 )
    {
        if( TstdFlgsTrc_traceTypeHbr_u8 == 0 )
        {
            // handle info about current status of the signal (only relevant for DIO-Signals)
            diagInfo_u32  &= ~IOEXTLIB_TRC_SIGNAL_STATE_MASK;
            if( sigState_u8 == 0 )
            {
                diagInfo_u32 |=  IOEXTLIB_TRC_SIGNAL_STATE_OFF;
            }
            else
            {
                diagInfo_u32 |=  IOEXTLIB_TRC_SIGNAL_STATE_ON;
            }
        }
        else
        {
            // H-Bridge stuff
            uint32 tstdFlgs_u32;
            tstdFlgs_u32 = (diagInfo_u32 >> 16) & 0x3FF;     // get tested flags  and  switch off mode diag info
            tstdFlgs_u32 = (tstdFlgs_u32 << 12);             // move into to free bits
            diagInfo_u32 = diagInfo_u32 & ( ~(0x3FFF<<12) ); // remove bits
            diagInfo_u32 = diagInfo_u32 | tstdFlgs_u32;      // add tested-flags at new position
        }

        SchM_Enter_rba_IoExtLib_GlobalVariables();
        if( TstdFlgsTrc_traceActive_u8 )
        {
            PREPARE_TRC; // prepare tracing if necessary
            TstdFlgsTrc_TraceTimeStmp_au32[TstdFlgsTrc_traceId_u32] = Mcu_Rb_GetSysTicks() - TstdFlgsTrc_traceStartTime_u32;
            TstdFlgsTrc_TraceBuffer_au32[TstdFlgsTrc_traceId_u32]   = diagInfo_u32 | IOEXTLIB_TRC_GET_DIAG_INFO;
            INCREMENT_TRC_COUNTER;
        }
        SchM_Exit_rba_IoExtLib_GlobalVariables();
    }
}

//---------------------------------------------------------------------------------------------------------------------
#ifdef RBA_IOEXTLIB_TESTEDFLAGS_PWM
FUNC(void, RBA_IOEXTLIB_CODE)  trcCallOfPwmSnapShot(  uint16 deviceType_u16, uint16 sigId_u16, Pwm_SnapshotType pwmSnapshot_st )
{
    uint32 timeStamp_u32;
    uint32 dt1_u32 = pwmSnapshot_st.tiEdge_u32[0];
    uint32 dt2_u32 = pwmSnapshot_st.tiEdge_u32[1];
    uint32 dt3_u32 = pwmSnapshot_st.tiEdge_u32[2];
    if( TstdFlgsTrc_traceActive_u8 )
    {
        if( ( TstdFlgsTrc_extLibDevType_u16 == deviceType_u16 ) &&
            ( TstdFlgsTrc_extLibSigId_u16 == sigId_u16 ) )
        {
            SchM_Enter_rba_IoExtLib_GlobalVariables();
            PREPARE_TRC; // prepare tracing if necessary
            timeStamp_u32 = Mcu_Rb_GetSysTicks() - TstdFlgsTrc_traceStartTime_u32;

            if( TstdFlgsTrc_traceActive_u8 )
            {
                if( IOEXTLIB_TRC_BUF_LEN  > TstdFlgsTrc_traceId_u32+1 )
                {

                    // limitation to delta-times up to ~ 65 ms !!!!!
                    TstdFlgsTrc_TraceTimeStmp_au32[TstdFlgsTrc_traceId_u32] = timeStamp_u32;
                    TstdFlgsTrc_TraceBuffer_au32[TstdFlgsTrc_traceId_u32]   = 0; // initialize buffer-entry
                    if( dt1_u32 > 0xFFFF )
                    {
                        TstdFlgsTrc_TraceBuffer_au32[TstdFlgsTrc_traceId_u32] |= IOEXTLIB_TRC_PWM_SNAPSHOT_OVERFL_DT1;
                        dt1_u32 = 0;
                    }
                    if( dt2_u32 > 0xFFFF )
                    {
                        TstdFlgsTrc_TraceBuffer_au32[TstdFlgsTrc_traceId_u32] |= IOEXTLIB_TRC_PWM_SNAPSHOT_OVERFL_DT2;
                        dt2_u32 = 0;
                    }
                    if( dt3_u32 > 0xFFFF )
                    {
                        TstdFlgsTrc_TraceBuffer_au32[TstdFlgsTrc_traceId_u32] |= IOEXTLIB_TRC_PWM_SNAPSHOT_OVERFL_DT3;
                        dt3_u32 = 0;
                    }
                    TstdFlgsTrc_TraceBuffer_au32[TstdFlgsTrc_traceId_u32]     |= ((uint32) (pwmSnapshot_st.stLevel_u8<<16)) |
                                                                                           (dt1_u32&0xFFFF) |
                                                                                           IOEXTLIB_TRC_PWM_SNAPSHOT;

                    TstdFlgsTrc_traceId_u32++; // put dt2 and dt3 into the next tracebuffer-entry
                    TstdFlgsTrc_TraceTimeStmp_au32[TstdFlgsTrc_traceId_u32]    = timeStamp_u32;
                    TstdFlgsTrc_TraceBuffer_au32[TstdFlgsTrc_traceId_u32]      = ((uint32) ((dt2_u32&0xFFFF)<<16)) |
                                                                                            (dt3_u32&0xFFFF);
                    INCREMENT_TRC_COUNTER;
                }
                else
                {
                    /* not enough spcae for both entries of this item */
                    TstdFlgsTrc_TraceTimeStmp_au32[TstdFlgsTrc_traceId_u32]    = timeStamp_u32;
                    TstdFlgsTrc_TraceBuffer_au32[TstdFlgsTrc_traceId_u32]      = IOEXTLIB_TRC_BUFFER_OVERFLOW;
                    TstdFlgsTrc_traceId_u32++;
                    TstdFlgsTrc_traceActive_u8 = 0;
                }
            }
            SchM_Exit_rba_IoExtLib_GlobalVariables();
        }
    }
}
#endif

//---------------------------------------------------------------------------------------------------------------------
FUNC(void, RBA_IOEXTLIB_CODE)  trcStart( uint16 extLibDevType_u16, uint16 extLibDevNumb_u16, uint16 extLibSigId_u16 )
{
    SchM_Enter_rba_IoExtLib_GlobalVariables();
    TstdFlgsTrc_traceActive_u8 = 0; // only to be sure that tracing is not running

    TstdFlgsTrc_extLibDevType_u16  = extLibDevType_u16;
    TstdFlgsTrc_extLibDevNumb_u16  = extLibDevNumb_u16;
    TstdFlgsTrc_extLibSigId_u16    = extLibSigId_u16;
    TstdFlgsTrc_traceTypeHbr_u8    = 0;

    TstdFlgsTrc_traceStartTime_u32 = Mcu_Rb_GetSysTicks();
    TstdFlgsTrc_traceId_u32        = 0;
    TstdFlgsTrc_traceActive_u8     = 1;

    SchM_Exit_rba_IoExtLib_GlobalVariables();
}

//---------------------------------------------------------------------------------------------------------------------
FUNC(void, RBA_IOEXTLIB_CODE)  trcStartHbr( uint16 extLibDevType_u16, uint16 extLibDevNumb_u16, uint16 extLibSigId_u16 )
{
    SchM_Enter_rba_IoExtLib_GlobalVariables();

    TstdFlgsTrc_traceActive_u8 = 0; // only to be sure that tracing is not running

    TstdFlgsTrc_extLibDevType_u16  = extLibDevType_u16;
    TstdFlgsTrc_extLibDevNumb_u16  = extLibDevNumb_u16;
    TstdFlgsTrc_extLibSigId_u16    = extLibSigId_u16;
    TstdFlgsTrc_traceTypeHbr_u8    = 1;

    TstdFlgsTrc_traceStartTime_u32 = Mcu_Rb_GetSysTicks();
    TstdFlgsTrc_traceId_u32        = 0;

    TstdFlgsTrc_TraceTimeStmp_au32[TstdFlgsTrc_traceId_u32] = Mcu_Rb_GetSysTicks() - TstdFlgsTrc_traceStartTime_u32;
    TstdFlgsTrc_TraceBuffer_au32[TstdFlgsTrc_traceId_u32]   = IOEXTLIB_TRC_TRACE_TYPE_HBR;
    INCREMENT_TRC_COUNTER;

    TstdFlgsTrc_traceActive_u8     = 1;
    SchM_Exit_rba_IoExtLib_GlobalVariables();
}

//---------------------------------------------------------------------------------------------------------------------
FUNC(void, RBA_IOEXTLIB_CODE)  trcStop( void )
{
    if( TstdFlgsTrc_traceActive_u8 )
    {
        SchM_Enter_rba_IoExtLib_GlobalVariables();
        TstdFlgsTrc_TraceTimeStmp_au32[TstdFlgsTrc_traceId_u32] = Mcu_Rb_GetSysTicks() - TstdFlgsTrc_traceStartTime_u32;
        TstdFlgsTrc_TraceBuffer_au32[TstdFlgsTrc_traceId_u32]   = IOEXTLIB_TRC_END_OF_TRACE;
        TstdFlgsTrc_traceId_u32++;
        TstdFlgsTrc_traceActive_u8 = 0;
        SchM_Exit_rba_IoExtLib_GlobalVariables();
    }
}

//---------------------------------------------------------------------------------------------------------------------
FUNC(void, RBA_IOEXTLIB_CODE)  trcErrStop( void )
{
    if( TstdFlgsTrc_traceActive_u8 )
    {
        SchM_Enter_rba_IoExtLib_GlobalVariables();
        TstdFlgsTrc_TraceTimeStmp_au32[TstdFlgsTrc_traceId_u32] = Mcu_Rb_GetSysTicks() - TstdFlgsTrc_traceStartTime_u32;
        TstdFlgsTrc_TraceBuffer_au32[TstdFlgsTrc_traceId_u32]   = IOEXTLIB_TRC_TEST_FAILED;
        TstdFlgsTrc_traceId_u32++;
        TstdFlgsTrc_traceActive_u8 = 0;
        SchM_Exit_rba_IoExtLib_GlobalVariables();
    }
}

//---------------------------------------------------------------------------------------------------------------------
FUNC(uint8, RBA_IOEXTLIB_CODE) trcState( void )
{
    return( TstdFlgsTrc_traceActive_u8 );
}

#define  RBA_IOEXTLIB_STOP_SEC_CODE
#include RBA_IOEXTLIB_MEMMAP_H

#endif /* RBA_IOEXTLIB_TESTEDFLAGS_TRACING */
#endif /* RBA_IOEXTLIB_TESTEDFLAGS_ACTIVE */
#endif /* RBA_IOEXTLIB_CFG_MODULE_ACTIVE */

