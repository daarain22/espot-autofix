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
//! \rba_comp rba_IoSigPwr_SensSply
//! @{
//---------------------------------------------------------------------------------------------------------------------

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoSigPwr.h"

#if (RBA_IOSIGPWR_CFG_MODULE_ACTIVE == STD_ON)

#if (RBA_IOSIGPWR_CFG_SENS_SPLY_API == STD_ON)

//---------------------------------------------------------------------------------------------------------------------
// Defines/Macros
//---------------------------------------------------------------------------------------------------------------------
// The following macro was created to get rid of annoying compiler warnings.
// In case no signal is configured the signal id will not be checked as it is always out of range
#if ( RBA_IOSIGPWR_MAX_NUM_VLTSPLY == 0 )
# define RBA_IOSIGPWR_VLTSPLY_SIG_ID_OUT_OF_RANGE ( TRUE )
#else
# define RBA_IOSIGPWR_VLTSPLY_SIG_ID_OUT_OF_RANGE ( RBA_IOSIGPWR_MAX_NUM_VLTSPLY <= idSignal_u16 )
#endif

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGPWR_START_SEC_CODE
#include RBA_IOSIGPWR_CFG_MEMMAP_H

//---------------------------------------------------------------------------------------------------------------------
//! \brief Either switches the sensor supply 5V output on or off.
//
//! \rba_service_id RBA_IOSIGPWR_SERVICE_ID_SET_SENS_SPLY
//! \rba_non_reentrant
//! \rba_non_sync
//
//! \param [in] idSignal_u16  Specifies the signal of the sensor supply
//! \param [in] stSensSplyState_en   Specifies the state to set the sensor supply.
//!             Either ON "rba_IoSigPwr_stSensSplyOn_e" or OFF "rba_IoSigPwr_stSensSplyOff_e".
//
//! \retval E_OK      Setting the sensor supply output finished successfully
//! \retval E_NOT_OK  Invalid parameters or at least one call of a device driver function failed
//---------------------------------------------------------------------------------------------------------------------
Std_ReturnType rba_IoSigPwr_SetSensSply( rba_IoSigPwr_idSignal_tu16     idSignal_u16,
                                         rba_IoSigPwr_SensSplyState_ten stSensSplyState_en )
{
    const rba_IoSigPwr_SensSplySignalConfig_tst *SignalSensSply_pacst;
    const rba_IoSigPwr_SensSplyInterface_tst    *SensSplyInterface_pcst;

    rba_IoSigPwr_idSignal_tu16  idSensSplySignal_u16;
    uint8                       idDeviceIndx_u8;

    Std_ReturnType retVal_uo = E_OK;

    if (rba_IoSigPwr_Prv_PbConfig_pcst == NULL_PTR)
    {
        // Null pointer.
        RBA_IOSIGPWR_DET_REPORTERROR( RBA_IOSIGPWR_SERVICE_ID_SET_SENS_SPLY, RBA_IOSIGPWR_E_SEQ_NO_INIT )

        retVal_uo = E_NOT_OK;
    }
    if( RBA_IOSIGPWR_VLTSPLY_SIG_ID_OUT_OF_RANGE )
    {
        // Signal ID is out of range.
        RBA_IOSIGPWR_DET_REPORTERROR( RBA_IOSIGPWR_SERVICE_ID_SET_SENS_SPLY, RBA_IOSIGPWR_E_PARAM_RANGE )

        retVal_uo = E_NOT_OK;
    }

    if ( E_OK == retVal_uo )
    {
        //Get the array of Sensor Supply signals for this post-build configuration
        SignalSensSply_pacst = rba_IoSigPwr_Prv_PbConfig_pcst->SensSply_acst;
        //Get the sensor supply signal for this post-build configuration
        idSensSplySignal_u16 = SignalSensSply_pacst[idSignal_u16].idSensSplySignal_u16;
        //Get the sensor supply device index for this post-build configuration
        idDeviceIndx_u8 = SignalSensSply_pacst[idSignal_u16].idxDeviceType_u8;

        //Get the device interface for the Sensor Supply signal
        SensSplyInterface_pcst = rba_IoSigPwr_Cfg_SensSplyInterfaces_acpcst[idDeviceIndx_u8];

        // Now check if there is a null pointer.
        if (SensSplyInterface_pcst->SetSensSply_pfct != NULL_PTR)
        {
            //Sensor Supply signal is not a NULL_PTR, so call the set function.
            retVal_uo = (SensSplyInterface_pcst->SetSensSply_pfct)(idSensSplySignal_u16, stSensSplyState_en);
        }
        else
        {
            // Null pointer.
            RBA_IOSIGPWR_DET_REPORTERROR( RBA_IOSIGPWR_SERVICE_ID_SET_SENS_SPLY, RBA_IOSIGPWR_E_PARAM_NULL )

            retVal_uo = E_NOT_OK;
        }
    }
    return (retVal_uo);
}

//---------------------------------------------------------------------------------------------------------------------
//! \brief Get the sensor supply state of the 5V output, "rba_IoSigPwr_stSensSplyOn_e" or "rba_IoSigPwr_stSensSplyOff_e"
//
//! \rba_service_id RBA_IOSIGPWR_SERVICE_ID_GET_SENS_SPLY
//! \rba_non_reentrant
//! \rba_non_sync
//
//! \param [in] idSignal_u16  Specifies the signal of the sensor supply.
//! \param [out] stSensSplyState_en   Specifies the state to set the sensor supply.
//!             Either ON "rba_IoSigPwr_stSensSplyOn_e" or OFF "rba_IoSigPwr_stSensSplyOff_e".
//
//! \retval E_OK      Getting the sensor supply output finished successfully
//! \retval E_NOT_OK  Invalid parameters or at least one call of a device driver function failed
//---------------------------------------------------------------------------------------------------------------------
Std_ReturnType rba_IoSigPwr_GetSensSply( rba_IoSigPwr_idSignal_tu16     idSignal_u16,
                                         rba_IoSigPwr_SensSplyState_ten * stSensSplyState_pen )
{
    const rba_IoSigPwr_SensSplySignalConfig_tst *SignalSensSply_pacst;
    const rba_IoSigPwr_SensSplyInterface_tst    *SensSplyInterface_pcst;

    rba_IoSigPwr_idSignal_tu16  idSensSplySignal_u16;
    uint8                       idDeviceIndx_u8;

    Std_ReturnType retVal_uo = E_OK;

    if (rba_IoSigPwr_Prv_PbConfig_pcst == NULL_PTR)
    {
        // Null pointer.
        RBA_IOSIGPWR_DET_REPORTERROR( RBA_IOSIGPWR_SERVICE_ID_GET_SENS_SPLY, RBA_IOSIGPWR_E_SEQ_NO_INIT )

        retVal_uo = E_NOT_OK;
    }
    if( RBA_IOSIGPWR_VLTSPLY_SIG_ID_OUT_OF_RANGE )
    {
        // Signal ID is out of range.
        RBA_IOSIGPWR_DET_REPORTERROR( RBA_IOSIGPWR_SERVICE_ID_GET_SENS_SPLY, RBA_IOSIGPWR_E_PARAM_RANGE )

        retVal_uo = E_NOT_OK;
    }
    if (stSensSplyState_pen == NULL_PTR)
    {
        // Null pointer.
        RBA_IOSIGPWR_DET_REPORTERROR( RBA_IOSIGPWR_SERVICE_ID_GET_SENS_SPLY, RBA_IOSIGPWR_E_PARAM_NULL )

        retVal_uo = E_NOT_OK;
    }

    if ( E_OK == retVal_uo )
    {
        //Get the array of Sensor Supply signals for this post-build configuration
        SignalSensSply_pacst = rba_IoSigPwr_Prv_PbConfig_pcst->SensSply_acst;
        //Get the array of sensor supply signals for this post-build configuration
        idSensSplySignal_u16 = SignalSensSply_pacst[idSignal_u16].idSensSplySignal_u16;
        //Get the sensor supply device index for this post-build configuration
        idDeviceIndx_u8 = SignalSensSply_pacst[idSignal_u16].idxDeviceType_u8;

        //Get the device interface for the Sensor Supply signal
        SensSplyInterface_pcst = rba_IoSigPwr_Cfg_SensSplyInterfaces_acpcst[idDeviceIndx_u8];

        // Now check if there is a null pointer.
        if (SensSplyInterface_pcst->GetSensSplyStatus_pfct != NULL_PTR)
        {
            //Sensor Supply signal is not a NULL_PTR, so call the get function.
            retVal_uo = (SensSplyInterface_pcst->GetSensSplyStatus_pfct)(idSensSplySignal_u16, stSensSplyState_pen);
        }
        else
        {
            // Null pointer.
            RBA_IOSIGPWR_DET_REPORTERROR( RBA_IOSIGPWR_SERVICE_ID_GET_SENS_SPLY, RBA_IOSIGPWR_E_PARAM_NULL )

            retVal_uo = E_NOT_OK;
        }
    }
    return (retVal_uo);
}

#define  RBA_IOSIGPWR_STOP_SEC_CODE
#include RBA_IOSIGPWR_CFG_MEMMAP_H

#endif

#endif

//! @}
