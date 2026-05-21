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

/*
 **********************************************************************************************************************
 *! \rba_comp rba_IoDiagPwr
 *! @{
 **********************************************************************************************************************
*/
#ifndef RBA_IODIAGPWR_PRV_H
#define RBA_IODIAGPWR_PRV_H

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
#include "rba_IoDiagPwr.h"

#if( RBA_IODIAGPWR_CFG_MODULE_ACTIVE == STD_ON )

#include "rba_IoDiagPwr_Det.h"

/*
 **********************************************************************************************************************
 * Defines/Macros
 **********************************************************************************************************************
*/
/** Diagnosis return value of dummy device driver */
#define RBA_IODIAGPWR_DUMMY_DIAG_INFORMATION   0x00000000uL

/** Special DEM event id for no configured DEM event */
#define RBA_IODIAGPWR_CONF_NO_DEM_EVENT        0xFFFFu

/** Do DET message after waiting for this amout of rasters for test pulse finished flag */
#define RBA_IODIAGPWR_TSTPLS_TIMEOUT_MAX       10

/** Defines for special bit masks for GetErrorInfo */
#define RBA_IODIAGPWR_ERRINF_MRLY              ( RBA_IODIAGPWR_RB_ERR_SCB_MSK \
                                                 | RBA_IODIAGPWR_RB_ERR_SCG_MSK \
                                                 | RBA_IODIAGPWR_RB_ERR_OL_MSK \
                                                 | RBA_IODIAGPWR_RB_TF_SCB_MSK \
                                                 | RBA_IODIAGPWR_RB_TF_SCG_MSK \
                                                 | RBA_IODIAGPWR_RB_TF_OL_MSK )

/** Defines for bit masks for fixed signal configuration */
#define RBA_IODIAGPWR_CONF_RTE_PORT            0x01u

/*
 * The following macros were created to get rid of annoying compiler warnings.
 * In case no signal is configured the signal id will not be checked as it is always out of range
 */
#if ( RBA_IODIAGPWR_NUM_SIGNALS_MRLY == 0 )
# define RBA_IODIAGPWR_MRLY_SIG_ID_IS_IN_RANGE( x ) ( FALSE )
#else
# define RBA_IODIAGPWR_MRLY_SIG_ID_IS_IN_RANGE( x ) (( x ) < RBA_IODIAGPWR_NUM_SIGNALS_MRLY )
#endif
#if ( RBA_IODIAGPWR_NUM_SIGNALS_VLTSPLY == 0 )
# define RBA_IODIAGPWR_VLTSPLY_SIG_ID_IS_IN_RANGE( x ) ( FALSE )
#else
# define RBA_IODIAGPWR_VLTSPLY_SIG_ID_IS_IN_RANGE( x ) (( x ) < RBA_IODIAGPWR_NUM_SIGNALS_VLTSPLY )
#endif

/*
 **********************************************************************************************************************
 * Type definitions
 **********************************************************************************************************************
*/
/** Typedef for pointer to function returning Std_ReturnType */
typedef Std_ReturnType (*rba_IoDiagPwr_xExeElecDiag_tpfct)( uint16 idSignal_u16, uint32 * pLstPwrInfo_cpu32 );

/*
 **********************************************************************************************************************
 * Extern declarations
 **********************************************************************************************************************
*/
#define  RBA_IODIAGPWR_START_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IODIAGPWR_MEMMAP_H
/* Pointer to the selected post-build configuration data set */
extern P2CONST(rba_IoDiagPwr_xPbConfig_tst, AUTOMATIC, RBA_IODIAGPWR_APPL_CONST) rba_IoDiagPwr_Prv_PbConfig_pcst;
#define  RBA_IODIAGPWR_STOP_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IODIAGPWR_MEMMAP_H

#define RBA_IODIAGPWR_START_SEC_CONST_UNSPECIFIED
#include RBA_IODIAGPWR_MEMMAP_H
extern CONST(rba_IoDiagPwr_DeviceInterfaceMrly_tst, RBA_IODIAGPWR_CONST_UNSPECIFIED) \
        rba_IoDiagPwr_DummyDeviceInterfaceMrly_cst;

extern CONST(rba_IoDiagPwr_DeviceInterfaceVltSply_tst, RBA_IODIAGPWR_CONST_UNSPECIFIED) \
        rba_IoDiagPwr_DummyDeviceInterfaceVltSply_cst;
#define RBA_IODIAGPWR_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IODIAGPWR_MEMMAP_H

#define  RBA_IODIAGPWR_START_SEC_CODE
#include RBA_IODIAGPWR_MEMMAP_H
extern FUNC( Std_ReturnType, RBA_IODIAGPWR_CODE ) rba_IoDiagPwr_Prv_ExeElecDiagMrly(
    uint16 idSignal_u16,
    CONSTP2VAR(uint32, AUTOMATIC, RBA_IODIAGPWR_APPL_DATA) pLstPwrInfo_cpu32
    );

extern FUNC( Std_ReturnType, RBA_IODIAGPWR_CODE ) rba_IoDiagPwr_Prv_ExeElecDiagVltSply(
    uint16 idSignal_u16,
    CONSTP2VAR(uint32, AUTOMATIC, RBA_IODIAGPWR_APPL_DATA) pLstPwrInfo_cpu32
    );

extern FUNC( Std_ReturnType, RBA_IODIAGPWR_CODE ) rba_IoDiagPwr_ExeTstPls(
        uint16 idSignal_u16,
        uint8 xSigType_u8
    );
#define  RBA_IODIAGPWR_STOP_SEC_CODE
#include RBA_IODIAGPWR_MEMMAP_H
/*
 **********************************************************************************************************************
 * Inline function prototypes
 **********************************************************************************************************************
*/
LOCAL_INLINE rba_IoDiagPwr_stSigState_ten rba_IoDiagPwr_GetDebounceState( boolean xEventFailed_b,
                                                                          boolean xNewError_b );
LOCAL_INLINE Dem_EventStatusType rba_IoDiagPwr_Prv_DemReport( uint32 xGetErrorInfo_u32,
                                                              uint32 xTstBitMsk_u32,
                                                              uint32 xErrBitMsk_u32,
                                                              Dem_EventIdType xDemEvent_st,
                                                              uint8 * xRprtCntr_pu8 );
LOCAL_INLINE boolean rba_IoDiagPwr_IsSignalIdValid( uint16 idxSignalId_u16 );

/*
 **********************************************************************************************************************
 * Inline function Code
 **********************************************************************************************************************
*/
/**
 * @brief Calculate the debouncing state of an error
 * @param xEventFailed_b last DEM event status TRUE=>PASSED, FALSE=>FAILED of a fault
 * @param xNewError_b actual error status TRUE=>error persists, FALSE=>no error
 * @return new debounce state
 *
 * Determine the debouncing state: no error, debouncing, healing, permanent
 *
 * ============     ==============    ================
 * Event Status     New Error Info    Debouncing State
 * ============     ==============    ================
 * Passed (0)       0                 no fault
 * Passed (0)       1                 debouncing
 * Failed (1)       0                 healing
 * Failed (1)       1                 permanent fault
 * ============     ==============    ================
 */
LOCAL_INLINE rba_IoDiagPwr_stSigState_ten rba_IoDiagPwr_GetDebounceState( boolean xEventFailed_b,
                                                                          boolean xNewError_b )
{
    rba_IoDiagPwr_stSigState_ten rsltState_u8;

    /* check for permanent fault */
    if ( FALSE == xEventFailed_b )
    {
        /* event status is PASSED - check error */
        if ( xNewError_b )
        {
            /* last report was error => preliminary fault */
            rsltState_u8 = RBA_IODIAGPWR_SIGSTATE_PREFAULT_E;
        }
        else
        {
            /* last report was NO error => no fault */
            rsltState_u8 = RBA_IODIAGPWR_SIGSTATE_NOFAULT_E;
        }
    }
    else
    {
        /* event status is FAILED - check error */
        if ( xNewError_b )
        {
            /* last report was error => permanent fault */
            rsltState_u8 = RBA_IODIAGPWR_SIGSTATE_FAULT_E;
        }
        else
        {
            /* last report was NO error => healing fault */
            rsltState_u8 = RBA_IODIAGPWR_SIGSTATE_HEALFAULT_E;
        }
    }

    return rsltState_u8;
}

/**
 * @brief Perform error reporting to Dem
 * @param xGetErrorInfo_u32 Plain diagnosis register content of driver
 * @param xTstBitMsk_u32 Tested bit mask
 * @param xErrBitMsk_u32 Error bit mask
 * @param xDemEvent_st Dem event id
 * @param xRprtCtrn_pu8 Pointer to counter value which counts reports to Dem for this error
 * @return Status to report to Dem
 *
 * In case the error is not testable nothing can be reported to Dem. In this case
 * DEM_EVENT_STATUS_FAILED is returned. In other cases either DEM_EVENT_STATUS_PREFAILED (error) or
 * DEM_EVENT_STATUS_PREPASSED (no error) is returned.
 * The actual reporting to Dem is only performed if a proper Dem envent has been configured.
 */
LOCAL_INLINE Dem_EventStatusType rba_IoDiagPwr_Prv_DemReport( uint32 xGetErrorInfo_u32,
                                                              uint32 xTstBitMsk_u32,
                                                              uint32 xErrBitMsk_u32,
                                                              Dem_EventIdType xDemEvent_st,
                                                              uint8 * xRprtCntr_pu8 )
{
    Dem_EventStatusType xDemEventStatus_st = DEM_EVENT_STATUS_FAILED;

    if (( xGetErrorInfo_u32 & xTstBitMsk_u32 ) != 0u )
    {
        /* tested flag is set - evaluate error bit */
        if (( xGetErrorInfo_u32 & xErrBitMsk_u32 ) != 0u )
        {
            xDemEventStatus_st = DEM_EVENT_STATUS_PREFAILED;
        }
        else
        {
            xDemEventStatus_st = DEM_EVENT_STATUS_PREPASSED;
        }

        /* Report error result if DEM event is configured for this error */
        if ( RBA_IODIAGPWR_CONF_NO_DEM_EVENT != xDemEvent_st )
        {
            Dem_ReportErrorStatus( xDemEvent_st, xDemEventStatus_st );
            ( * xRprtCntr_pu8 )++;
        }
    }

    return xDemEventStatus_st;
}

/**
 * @brief Check if signal id is valid
 * @param idxSignalId_u16 the signal id to check
 * @return TURE = signal id is valid, otherwise FALSE
 */
LOCAL_INLINE boolean rba_IoDiagPwr_IsSignalIdValid( uint16 idxSignalId_u16 )
{
    boolean xRet_b = TRUE;

    if ( 0 == idxSignalId_u16 )
    {
        /* not a valid signal id - return FALSE */
        xRet_b = FALSE;
    }

    return xRet_b;
}

#endif /* RBA_IODIAGPWR_CFG_MODULE_ACTIVE */

#endif /* END RBA_IODIAGPWR_PRV_H */

/*
*! @}
*/
