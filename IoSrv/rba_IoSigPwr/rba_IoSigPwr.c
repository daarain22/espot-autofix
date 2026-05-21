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
//! \rba_comp rba_IoSigPwr
//! @{
//---------------------------------------------------------------------------------------------------------------------

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoSigPwr_Prv.h"

#if (RBA_IOSIGPWR_CFG_MODULE_ACTIVE == STD_ON)

//---------------------------------------------------------------------------------------------------------------------
// Variables
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGPWR_START_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IOSIGPWR_CFG_MEMMAP_H

const rba_IoSigPwr_ConfigType *rba_IoSigPwr_Prv_PbConfig_pcst;

#define  RBA_IOSIGPWR_STOP_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IOSIGPWR_CFG_MEMMAP_H

#define  RBA_IOSIGPWR_START_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IOSIGPWR_CFG_MEMMAP_H

rba_IoSigPwr_PrvVar_tst rba_IoSigPwr_PrvVar_st;

#define  RBA_IOSIGPWR_STOP_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IOSIGPWR_CFG_MEMMAP_H
//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGPWR_START_SEC_CODE
#include RBA_IOSIGPWR_CFG_MEMMAP_H

//---------------------------------------------------------------------------------------------------------------------
//! \brief Opens the main relay
//
//! \rba_service_id NONE
//! \rba_notreentrant
//! \rba_sync
//
//! \retval rba_IoSigPwr_stFailed_e    Invalid parameters or call of device driver function failed
//! \retval rba_IoSigPwr_stPending_e   Opening the main relay pending. Please call API again later.
//! \retval rba_IoSigPwr_stComplete_e  Opening the main relay finished successful
//---------------------------------------------------------------------------------------------------------------------
rba_IoSigPwr_ReturnType_ten rba_IoSigPwr_OpenMrly(void)
{
    // Call the device driver function
    return ( (*rba_IoSigPwr_Prv_PwrDeviceInterface_cpcst->OpenMrly_pfct)() );
}

//---------------------------------------------------------------------------------------------------------------------
//! \brief Closes the main relay
//
//! \rba_service_id NONE
//! \rba_notreentrant
//! \rba_sync
//
//! \retval rba_IoSigPwr_stFailed_e    Invalid parameters or call of device driver function failed
//! \retval rba_IoSigPwr_stPending_e   Closing the main relay pending. Please call API again later.
//! \retval rba_IoSigPwr_stComplete_e  Closing the main relay finished successful
//---------------------------------------------------------------------------------------------------------------------
rba_IoSigPwr_ReturnType_ten rba_IoSigPwr_CloseMrly(void)
{
    // Call the device driver function
    return ( (*rba_IoSigPwr_Prv_PwrDeviceInterface_cpcst->CloseMrly_pfct)() );
}

//---------------------------------------------------------------------------------------------------------------------
//! \brief Switches the internal power supply ON
//
//! \rba_service_id NONE
//! \rba_notreentrant
//! \rba_sync
//
//! \retval rba_IoSigPwr_stFailed_e    Invalid parameters or call of device driver function failed
//! \retval rba_IoSigPwr_stPending_e   Switching-on the power supply pending. Please call API again later.
//! \retval rba_IoSigPwr_stComplete_e  Switching-on the power supply finished successful
//---------------------------------------------------------------------------------------------------------------------
rba_IoSigPwr_ReturnType_ten rba_IoSigPwr_SwitchOnPwrSply(void)
{
    // Call the device driver function
    return ( (*rba_IoSigPwr_Prv_PwrDeviceInterface_cpcst->SwitchOnPwrSply_pfct)() );
}

//---------------------------------------------------------------------------------------------------------------------
//! \brief Switches the internal power supply OFF
//
//! \rba_service_id NONE
//! \rba_notreentrant
//! \rba_sync
//
//! \retval rba_IoSigPwr_stFailed_e    Invalid parameters or call of device driver function failed
//! \retval rba_IoSigPwr_stPending_e   Switching-off the power supply pending. Please call API again later.
//! \retval rba_IoSigPwr_stComplete_e  Switching-off the power supply finished successful
//---------------------------------------------------------------------------------------------------------------------
rba_IoSigPwr_ReturnType_ten rba_IoSigPwr_SwitchOffPwrSply(void)
{
    // Call the device driver function
    return ( (*rba_IoSigPwr_Prv_PwrDeviceInterface_cpcst->SwitchOffPwrSply_pfct)() );
}

//---------------------------------------------------------------------------------------------------------------------
//! \brief Returns the status bitfield of the wake-up sources
//
//! \rba_service_id #RBA_IOSIGPWR_SERVICE_ID_READ_WAKEUP_SOURCES
//! \rba_notreentrant
//! \rba_sync
//
//! \param [out] stSources_pu8  Pointer to the variable which receives the state of the wake-up sources
//
//! \retval E_OK      Querying the status of the wake-up sources finished successful
//! \retval E_NOT_OK  Invalid parameters or call of device driver function failed
//---------------------------------------------------------------------------------------------------------------------
Std_ReturnType rba_IoSigPwr_ReadWakeUpSources(rba_IoSigPwr_stWakeUpSources_tu8 *stSources_pu8)
{
    Std_ReturnType retVal = E_OK;

    if ( NULL_PTR == stSources_pu8 )
    {
        // Null pointer.
        RBA_IOSIGPWR_DET_REPORTERROR( RBA_IOSIGPWR_SERVICE_ID_READ_WAKEUP_SOURCES, RBA_IOSIGPWR_E_PARAM_NULL )

        retVal = E_NOT_OK;
    }

    if( retVal == E_OK )
    {
        // Call the status retrieval function
        retVal = (*rba_IoSigPwr_Prv_PwrDeviceInterface_cpcst->ReadWakeUpSources_pfct)( stSources_pu8 );
    }

    return retVal;
}

//---------------------------------------------------------------------------------------------------------------------
//! \brief Enables handling of wake up events
//
//! \rba_service_id NONE
//! \rba_notreentrant
//! \rba_sync
//
//! \retval rba_IoSigPwr_stFailed_e    Invalid parameters or call of device driver function failed
//! \retval rba_IoSigPwr_stPending_e   Enabling wake up event handling pending. Please call API again later.
//! \retval rba_IoSigPwr_stComplete_e  Enabling wake up event handling finished successful
//---------------------------------------------------------------------------------------------------------------------
rba_IoSigPwr_ReturnType_ten rba_IoSigPwr_EnableWakeUp(void)
{
    // Call the device driver function
    return ( (*rba_IoSigPwr_Prv_PwrDeviceInterface_cpcst->EnableWakeUp_pfct)() );
}

//---------------------------------------------------------------------------------------------------------------------
//! \brief Finishes handling of wake up events
//
//! \rba_service_id NONE
//! \rba_notreentrant
//! \rba_sync
//
//! \retval rba_IoSigPwr_stFailed_e    Invalid parameters or call of device driver function failed
//! \retval rba_IoSigPwr_stPending_e   Finishing wake up event handling pending. Please call API again later.
//! \retval rba_IoSigPwr_stComplete_e  Finishing wake up event handling finished successful
//---------------------------------------------------------------------------------------------------------------------
rba_IoSigPwr_ReturnType_ten rba_IoSigPwr_FinishWakeUp(void)
{
    // Call the device driver function
    return ( (*rba_IoSigPwr_Prv_PwrDeviceInterface_cpcst->FinishWakeUp_pfct)() );
}

//---------------------------------------------------------------------------------------------------------------------
//! \brief Returns the power-fail status
//
//! \rba_service_id #RBA_IOSIGPWR_SERVICE_ID_READ_PWR_FAIL
//! \rba_notreentrant
//! \rba_sync
//
//! \param [out] hasFailed_pb  Pointer to the variable which receives the power-fail status
//
//! \retval rba_IoSigPwr_stFailed_e    Invalid parameters or call of device driver function failed
//! \retval rba_IoSigPwr_stPending_e   Querying the the power-fail status pending. Please call API again later.
//! \retval rba_IoSigPwr_stComplete_e  Querying the the power-fail status finished successful
//---------------------------------------------------------------------------------------------------------------------
rba_IoSigPwr_ReturnType_ten rba_IoSigPwr_ReadPwrFailStatus( boolean *hasFailed_pb )
{
    rba_IoSigPwr_ReturnType_ten retVal = rba_IoSigPwr_stPending_e;

    if ( NULL_PTR == hasFailed_pb )
    {
        // Null pointer.
        RBA_IOSIGPWR_DET_REPORTERROR( RBA_IOSIGPWR_SERVICE_ID_READ_PWR_FAIL, RBA_IOSIGPWR_E_PARAM_NULL )

        retVal = rba_IoSigPwr_stFailed_e;
    }

    if( rba_IoSigPwr_stPending_e == retVal )
    {
        // Call the status retrieval function
        retVal = (*rba_IoSigPwr_Prv_PwrDeviceInterface_cpcst->ReadPwrFailStatus_pfct)( hasFailed_pb );
    }

    return retVal;
}

//---------------------------------------------------------------------------------------------------------------------
//! \brief Informs power supply code about the beginning of the ECU shutdown
//
//! \rba_service_id NONE
//! \rba_notreentrant
//! \rba_sync
//---------------------------------------------------------------------------------------------------------------------
void rba_IoSigPwr_ShDwn(void)
{
    // Tell the device driver to switch into polling mode
    rba_IoSigPwr_Prv_PwrDeviceInterface_cpcst->SwitchToPollingMode_pfct();
}

//---------------------------------------------------------------------------------------------------------------------
//! \brief Sets the CAN wakeup condition in the underlying hardware unit
//
//! \rba_service_id #RBA_IOSIGPWR_SERVICE_ID_READ_WAKEUP_SOURCES
//! \rba_notreentrant
//! \rba_sync
//
//! \param [in] stSignal_en  CAN wakeup condition enumerator.
//
//! \retval E_OK      Querying the status of the wake-up sources finished successful
//! \retval E_NOT_OK  Invalid parameters or call of device driver function failed
//---------------------------------------------------------------------------------------------------------------------
Std_ReturnType rba_IoSigPwr_SetCanWakCond(rba_IoSigPwr_CanWakeCond_ten stSignal_en)
{
    Std_ReturnType retVal = E_NOT_OK;

    // Call the status retrieval function
    retVal = (*rba_IoSigPwr_Prv_PwrDeviceInterface_cpcst->SetCanWakeCond_pfct)( stSignal_en );

    return retVal;
}

//---------------------------------------------------------------------------------------------------------------------
//! \brief This function is called by the Stabi driver to notify EcuM that a wakeup has occured
//
//! \rba_service_id NONE
//! \rba_notreentrant
//! \rba_sync
//
//! \retval E_OK      Querying the status of the wake-up sources finished successfully
//! \retval E_NOT_OK  Invalid parameters or call of device driver function failed
//---------------------------------------------------------------------------------------------------------------------
Std_ReturnType rba_IoSigPwr_WakNotify( uint8 stWakSources_u8 )
{
    Std_ReturnType retVal_u8 = E_OK;

#if( RBA_IOSIGPWR_CFG_WAKEUP_API == STD_ON )
    EcuM_WakeupSourceType  stWakeSources_u32 = 0;

#if(RBA_IOSIGPWR_CFG_WAKEUP_EVENT_WAKCAN)
    // Check with internal structure if there was a Can wakeup.
    if ( TRUE == Bfx_TstBitMask_u8u8_u8( stWakSources_u8, RBA_IOSIGPWR_MSK_WAKEUPSOURCE_CAN ))
    {
        stWakeSources_u32 |= EcuMConf_EcuMWakeupSource_RBAIOSIGPWRWAKCAN;
        rba_IoSigPwr_PrvVar_st.stWakeupSource_en = rba_IoSigPwr_WakeupSource_Can_e;
    }
#endif
#if(RBA_IOSIGPWR_CFG_WAKEUP_EVENT_WAK1)
    // Check with internal structure if there was a Wak Pin1 wakeup.
    if ( TRUE == Bfx_TstBitMask_u8u8_u8( stWakSources_u8, RBA_IOSIGPWR_MSK_WAKEUPSOURCE_PIN1 ))
    {
        stWakeSources_u32 |= EcuMConf_EcuMWakeupSource_RBAIOSIGPWRWAK1;
        rba_IoSigPwr_PrvVar_st.stWakeupSource_en = rba_IoSigPwr_WakeupSource_Pin1_e;
    }
#endif
#if(RBA_IOSIGPWR_CFG_WAKEUP_EVENT_WAK2)
    // Check with internal structure if there was a Wak Pin2 wakeup.
    if ( TRUE == Bfx_TstBitMask_u8u8_u8( stWakSources_u8, RBA_IOSIGPWR_MSK_WAKEUPSOURCE_PIN2 ))
    {
        stWakeSources_u32 |= EcuMConf_EcuMWakeupSource_RBAIOSIGPWRWAK2;
        rba_IoSigPwr_PrvVar_st.stWakeupSource_en = rba_IoSigPwr_WakeupSource_Pin2_e;
    }
#endif
#if(RBA_IOSIGPWR_CFG_WAKEUP_EVENT_WAK3)
    // Check with internal structure if there was a Wak Pin3 wakeup.
    if ( TRUE == Bfx_TstBitMask_u8u8_u8( stWakSources_u8, RBA_IOSIGPWR_MSK_WAKEUPSOURCE_PIN3 ))
    {
        stWakeSources_u32 |= EcuMConf_EcuMWakeupSource_RBAIOSIGPWRWAK3;
        rba_IoSigPwr_PrvVar_st.stWakeupSource_en = rba_IoSigPwr_WakeupSource_Pin3_e;
    }
#endif
#if(RBA_IOSIGPWR_CFG_WAKEUP_EVENT_WAKSTC)
    // Check with internal structure if there was a Stc wakeup.
    if ( TRUE == Bfx_TstBitMask_u8u8_u8( stWakSources_u8, RBA_IOSIGPWR_MSK_WAKEUPSOURCE_TIMER ))
    {
        stWakeSources_u32 |= EcuMConf_EcuMWakeupSource_RBAIOSIGPWRWAKSTC;
        rba_IoSigPwr_PrvVar_st.stWakeupSource_en = rba_IoSigPwr_WakeupSource_Timer_e;
    }
#endif
    // This should never be called as rba_IoSigPwr_WakNotify should only be called if there is a wakeup event.
    if ( RBA_IOSIGPWR_MSK_WAKEUPSOURCE_NONE == stWakSources_u8 )
    {
        rba_IoSigPwr_PrvVar_st.stWakeupSource_en = rba_IoSigPwr_WakeupSource_None_e;
        retVal_u8 = E_NOT_OK;
    }
    else
    {
        EcuM_SetWakeupEvent( stWakeSources_u32 );
        rba_IoSigPwr_PrvVar_st.stWakeupSources_u32 = stWakeSources_u32;
    }
#else
    // Void the unused parameter.
    (void) stWakSources_u8;
#endif
    return retVal_u8;
}

#define  RBA_IOSIGPWR_STOP_SEC_CODE
#include RBA_IOSIGPWR_CFG_MEMMAP_H

#endif

//! @}
