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
//! \brief rba_IoSigPwr Implementation of the peripheral voltage monitoring (PVMT) API
//! \note The following PVMT API functions are intentionally implemented as inline functions.
//!       This ensures that the PVMT API functions are located in the same memory area as the monitoring code.
//!       Thus this PVMT API code will be subject to all online memory checks which the monitoring team implements.
//! @{
//---------------------------------------------------------------------------------------------------------------------

#ifndef RBA_IOSIGPWR_PVMT_H
#define RBA_IOSIGPWR_PVMT_H

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoSigPwr.h"

#if (RBA_IOSIGPWR_CFG_MODULE_ACTIVE == STD_ON)

#if (RBA_IOSIGPWR_CFG_PVMT_API == STD_ON)

//---------------------------------------------------------------------------------------------------------------------
// Constants
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGPWR_START_SEC_CONFIG_DATA_UNSPECIFIED
#include RBA_IOSIGPWR_CFG_MEMMAP_H

// Array of pointers to the PVMT device interfaces
extern const rba_IoSigPwr_PvmtInterface_tst * const rba_IoSigPwr_Cfg_PvmtInterfaces_acpcst[];
// Array of support info for the SetAbeImpact feature
extern const boolean rba_IoSigPwr_Cfg_Pvmt_SetAbeImpact_cab[];
// Array of support info for the DevicePvmtSupport feature
extern const boolean rba_IoSigPwr_Cfg_Pvmt_DevPvmtSupport_cab[];

#define  RBA_IOSIGPWR_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include RBA_IOSIGPWR_CFG_MEMMAP_H

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

LOCAL_INLINE Std_ReturnType rba_IoSigPwr_GetPvmtStatus(rba_IoSigPwr_PvmtScope_ten stScope_en,
                                                       rba_IoSigPwr_PvmtSigStatus_ten *stPvmtSignal_pen);
LOCAL_INLINE Std_ReturnType rba_IoSigPwr_GetPvmtOperMode(rba_IoSigPwr_PvmtScope_ten stScope_en,
                                                         rba_IoSigPwr_PvmtOperMode_ten *stOperMode_pen);
LOCAL_INLINE Std_ReturnType rba_IoSigPwr_SetPvmtOperMode(rba_IoSigPwr_PvmtScope_ten stScope_en,
                                                         rba_IoSigPwr_PvmtOperMode_ten stOperMode_en);
LOCAL_INLINE Std_ReturnType rba_IoSigPwr_StartMonMode(void);
LOCAL_INLINE Std_ReturnType rba_IoSigPwr_StopMonMode(void);
LOCAL_INLINE Std_ReturnType rba_IoSigPwr_ReqUpdate(void);
LOCAL_INLINE Std_ReturnType rba_IoSigPwr_GetAbeStatus(rba_IoSigPwr_PvmtScope_ten stScope_en,
                                                      boolean *isActive_pb);
LOCAL_INLINE Std_ReturnType rba_IoSigPwr_SetAbeImpact(boolean isAbeDelayed_b);

//---------------------------------------------------------------------------------------------------------------------
//! \brief Returns the state of the specified PVMT signal(s).
//
//! This function synchronously reads the state of the specified PVMT signal(s). It encapsulates all HW dependencies,
//! i.e. which peripheral chip provides the PVMT information for the signal.
//
//! The caller must specify whether the status of the main PVMT signal or the combined status of all configured PVMT
//! signals shall be returned. Other than that no individual signal can be addressed.
//
//! \rba_service_id RBA_IOSIGPWR_SERVICE_ID_GET_PVMT
//! \rba_notreentrant
//! \rba_sync
//
//! \param [in]  stScope_en       Specifies the scope of the function call (all PVMT signals/main PVMT signal)
//! \param [out] stPvmtSignal_pen Pointer to the variable which receives the PVMT state
//!                               Possible values:
//!                               rba_IoSigPwr_stVltgOk_e    -> All PVMT signals report "voltage ok"
//!                               rba_IoSigPwr_stUnderVltg_e -> At least one PVMT signals reports "undervoltage"
//!                               rba_IoSigPwr_stOverVltg_e  -> At least one PVMT signals reports "overvoltage"
//
//! \retval E_OK      Querying the status finished successful
//! \retval E_NOT_OK  Invalid parameters or all device driver function calls failed
//---------------------------------------------------------------------------------------------------------------------
LOCAL_INLINE Std_ReturnType rba_IoSigPwr_GetPvmtStatus(rba_IoSigPwr_PvmtScope_ten stScope_en,
                                                       rba_IoSigPwr_PvmtSigStatus_ten *stPvmtSignal_pen)
{
    const rba_IoSigPwr_PvmtSignalConfig_tst *SignalConfig_pacst;
    const rba_IoSigPwr_PvmtInterface_tst    *DeviceInterface_pcst;

    Std_ReturnType                 retVal = E_OK;
    Std_ReturnType                 retValTemp;
    rba_IoSigPwr_idPvmtSignal_tu8  cntrPvmtSignal_u8;
    rba_IoSigPwr_idPvmtSignal_tu8  nrPvmtSignals_u8;
    rba_IoSigPwr_idPvmtSignal_tu8  idPvmtSignal_u8;
    rba_IoSigPwr_PvmtSigStatus_ten stPvmtSignalTemp_en;

    if (rba_IoSigPwr_Prv_PbConfig_pcst == NULL_PTR)
    {
        // Null pointer.
        RBA_IOSIGPWR_DET_REPORTERROR( RBA_IOSIGPWR_SERVICE_ID_GET_PVMT, RBA_IOSIGPWR_E_SEQ_NO_INIT )

        retVal = E_NOT_OK;
    }

    if (stPvmtSignal_pen == NULL_PTR)
    {
        // Null pointer.
        RBA_IOSIGPWR_DET_REPORTERROR( RBA_IOSIGPWR_SERVICE_ID_GET_PVMT, RBA_IOSIGPWR_E_PARAM_NULL )

        retVal = E_NOT_OK;
    }

    if (retVal == E_OK)
    {
        switch(stScope_en)
        {
            case rba_IoSigPwr_stMainPvmtSignal_e:
            {
                //Get the array of PVMT signals for this post-build configuration
                SignalConfig_pacst = rba_IoSigPwr_Prv_PbConfig_pcst->PvmtSignals_acst;
                //Get the device driver specific ID of the main PVMT signal
                idPvmtSignal_u8 = SignalConfig_pacst[0].idPvmtSignal_u8;
                //Get the device interface for the main PVMT signal
                DeviceInterface_pcst = rba_IoSigPwr_Cfg_PvmtInterfaces_acpcst[SignalConfig_pacst[0].idxDeviceType_u8];
                // Now check if there is a null pointer.
                if (DeviceInterface_pcst->GetPvmtStatus_pfct != NULL_PTR)
                { //PVMT signal supports Pvmt Status feature so call it, if supoorted
                    if(TRUE == rba_IoSigPwr_Cfg_Pvmt_DevPvmtSupport_cab[idPvmtSignal_u8])
                    { // specific device supports API, call it
                        //Call the status retrieval function
                        retVal = (*DeviceInterface_pcst->GetPvmtStatus_pfct)(idPvmtSignal_u8, stPvmtSignal_pen);
                    }
                }
                else
                {
                    // Null pointer.
                    RBA_IOSIGPWR_DET_REPORTERROR( RBA_IOSIGPWR_SERVICE_ID_GET_PVMT, RBA_IOSIGPWR_E_PARAM_NULL )

                    retVal = E_NOT_OK;
                }
            }
            break;

            case rba_IoSigPwr_stAllPvmtSignals_e:
            {
                *stPvmtSignal_pen = rba_IoSigPwr_stVltgOk_e;

                //Get the array of PVMT signals for this post-build configuration
                SignalConfig_pacst = rba_IoSigPwr_Prv_PbConfig_pcst->PvmtSignals_acst;
                //Get the number of configured PVMT signals in this post-build configuration
                nrPvmtSignals_u8 = rba_IoSigPwr_Prv_PbConfig_pcst->nrPvmtSignals_u8;

                for (cntrPvmtSignal_u8 = 0; cntrPvmtSignal_u8 < nrPvmtSignals_u8; cntrPvmtSignal_u8++)
                {
                    //Get the device driver specific ID of this PVMT signal
                    idPvmtSignal_u8 = SignalConfig_pacst[cntrPvmtSignal_u8].idPvmtSignal_u8;
                    //Get the device interface for this PVMT signal
                    DeviceInterface_pcst = rba_IoSigPwr_Cfg_PvmtInterfaces_acpcst[SignalConfig_pacst[cntrPvmtSignal_u8].idxDeviceType_u8];
                    // Now check if there is a null pointer.
                    if (DeviceInterface_pcst->GetPvmtStatus_pfct != NULL_PTR)
                    { //PVMT signal supports Pvmt Status feature so call it, if supoorted
                        if(TRUE == rba_IoSigPwr_Cfg_Pvmt_DevPvmtSupport_cab[idPvmtSignal_u8])
                        { // specific device supports API, call it
                            //Call the status retrieval function
                            retValTemp = (*DeviceInterface_pcst->GetPvmtStatus_pfct)(idPvmtSignal_u8, &stPvmtSignalTemp_en);

                            //Check if the status retrieval was successful
                            if (retValTemp == E_OK)
                            {
                                retVal = E_OK;

                                //Check if under voltage or over voltage was detected
                                if (   (stPvmtSignalTemp_en == rba_IoSigPwr_stUnderVltg_e)
                                    || (stPvmtSignalTemp_en == rba_IoSigPwr_stOverVltg_e ))
                                {
                                    *stPvmtSignal_pen = stPvmtSignalTemp_en;
                                    break; //Quit the for loop. There is no need for further queries.
                                }
                            }
							else
							{
							    retVal = E_NOT_OK;
							}
                        }
                    }
                    else
                    {
                        // Null pointer.
                        RBA_IOSIGPWR_DET_REPORTERROR( RBA_IOSIGPWR_SERVICE_ID_GET_PVMT, RBA_IOSIGPWR_E_PARAM_NULL )

                        retVal = E_NOT_OK;
                    }
                }
            }
            break;

            default:
            {
                // Null pointer.
                RBA_IOSIGPWR_DET_REPORTERROR( RBA_IOSIGPWR_SERVICE_ID_GET_PVMT, RBA_IOSIGPWR_E_PARAM_RANGE )

                retVal = E_NOT_OK;
            }
            break;
        }
    }

    return retVal;
}

//---------------------------------------------------------------------------------------------------------------------
//! \brief Returns the operation mode of the specified PVMT signal(s).
//
//! This function synchronously reads the operation mode of the specified PVMT signal(s).
//! It encapsulates all HW dependencies, i.e. which peripheral chip provides the PVMT information for the signal.
//
//! The caller must specify whether the operation mode of the main PVMT signal or the combined status of all configured
//! PVMT signals shall be returned. Other than that no individual signal can be addressed.
//
//! \rba_service_id RBA_IOSIGPWR_SERVICE_ID_GET_PVMT_OPER_MODE
//! \rba_notreentrant
//! \rba_sync
//
//! \param [in]  stScope_en     Specifies the scope of the function call (all PVMT signals/main PVMT signal)
//! \param [out] stOperMode_pen Pointer to the variable which receives the PVMT operation mode
//!              Possible values:
//!              - rba_IoSigPwr_numPvmtOperModes_e -> At least one PVMT signal had a different operation mode
//!                                                   than the others
//!              - rba_IoSigPwr_stPvmtNoLatch_e    -> All signals have the operation mode Normal/No Latching
//!              - rba_IoSigPwr_stPvmtLatch_e      -> All signals have the operation mode Normal/Active Latching
//!              - rba_IoSigPwr_stPvmtLoLimActv_e  -> All signals have the operation mode Lower Limits/Active Latching
//!              - rba_IoSigPwr_stPvmtUpLimActv_e  -> All signals have the operation mode Upper Limits/Active Latching
//
//! \retval E_OK      Querying the operation mode finished successful
//! \retval E_NOT_OK  Invalid parameters or at least one call of a device driver function failed
//---------------------------------------------------------------------------------------------------------------------
LOCAL_INLINE Std_ReturnType rba_IoSigPwr_GetPvmtOperMode(rba_IoSigPwr_PvmtScope_ten stScope_en,
                                                         rba_IoSigPwr_PvmtOperMode_ten *stOperMode_pen)
{
    const rba_IoSigPwr_PvmtSignalConfig_tst *SignalConfig_pacst;
    const rba_IoSigPwr_PvmtInterface_tst    *DeviceInterface_pcst;

    Std_ReturnType                 retVal = E_OK;
    Std_ReturnType                 retValTemp;
    rba_IoSigPwr_idPvmtSignal_tu8  cntrPvmtSignal_u8;
    rba_IoSigPwr_idPvmtSignal_tu8  nrPvmtSignals_u8;
    rba_IoSigPwr_idPvmtSignal_tu8  idPvmtSignal_u8;
    rba_IoSigPwr_PvmtOperMode_ten  stOperModeTemp_en;
    rba_IoSigPwr_PvmtOperMode_ten  stOperModeTempOld_en;

    if (rba_IoSigPwr_Prv_PbConfig_pcst == NULL_PTR)
    {
        // Null pointer.
        RBA_IOSIGPWR_DET_REPORTERROR( RBA_IOSIGPWR_SERVICE_ID_GET_PVMT_OPER_MODE, RBA_IOSIGPWR_E_SEQ_NO_INIT )

        retVal = E_NOT_OK;
    }

    if (stOperMode_pen == NULL_PTR)
    {
        // Null pointer.
        RBA_IOSIGPWR_DET_REPORTERROR( RBA_IOSIGPWR_SERVICE_ID_GET_PVMT_OPER_MODE, RBA_IOSIGPWR_E_PARAM_NULL )

        retVal = E_NOT_OK;
    }

    if (retVal == E_OK)
    {
        switch(stScope_en)
        {
            case rba_IoSigPwr_stMainPvmtSignal_e:
            {
                //Get the array of PVMT signals for this post-build configuration
                SignalConfig_pacst = rba_IoSigPwr_Prv_PbConfig_pcst->PvmtSignals_acst;
                //Get the device driver specific ID of the main PVMT signal
                idPvmtSignal_u8 = SignalConfig_pacst[0].idPvmtSignal_u8;
                //Get the device interface for the main PVMT signal
                DeviceInterface_pcst = rba_IoSigPwr_Cfg_PvmtInterfaces_acpcst[SignalConfig_pacst[0].idxDeviceType_u8];
                // Now check if there is a null pointer.
                if (DeviceInterface_pcst->GetPvmtOperMode_pfct != NULL_PTR)
                { //PVMT signal supports Pvmt Status feature so call it, if supoorted
                    if(TRUE == rba_IoSigPwr_Cfg_Pvmt_DevPvmtSupport_cab[idPvmtSignal_u8])
                    { // specific device supports API, call it
                        //Call the operation mode retrieval function
                        retVal = (*DeviceInterface_pcst->GetPvmtOperMode_pfct)(idPvmtSignal_u8, stOperMode_pen);
                    }
                }
				else
				{
			        // Null pointer.
			        RBA_IOSIGPWR_DET_REPORTERROR( RBA_IOSIGPWR_SERVICE_ID_GET_PVMT_OPER_MODE, RBA_IOSIGPWR_E_PARAM_NULL )

					retVal = E_NOT_OK;
				}
            }
            break;

            case rba_IoSigPwr_stAllPvmtSignals_e:
            {
                retVal               = E_OK;
                stOperModeTempOld_en = rba_IoSigPwr_numPvmtOperModes_e;

                //Get the array of PVMT signals for this post-build configuration
                SignalConfig_pacst = rba_IoSigPwr_Prv_PbConfig_pcst->PvmtSignals_acst;
                //Get the number of configured PVMT signals in this post-build configuration
                nrPvmtSignals_u8 = rba_IoSigPwr_Prv_PbConfig_pcst->nrPvmtSignals_u8;

                for (cntrPvmtSignal_u8 = 0; cntrPvmtSignal_u8 < nrPvmtSignals_u8; cntrPvmtSignal_u8++)
                {
                    //Get the device driver specific ID of this PVMT signal
                    idPvmtSignal_u8 = SignalConfig_pacst[cntrPvmtSignal_u8].idPvmtSignal_u8;
                    //Get the device interface for this PVMT signal
                    DeviceInterface_pcst = rba_IoSigPwr_Cfg_PvmtInterfaces_acpcst[SignalConfig_pacst[cntrPvmtSignal_u8].idxDeviceType_u8];
                    // Now check if there is a null pointer.
                    if (DeviceInterface_pcst->GetPvmtOperMode_pfct != NULL_PTR)
                    { //PVMT signal supports Pvmt Status feature so call it, if supoorted
                        if(TRUE == rba_IoSigPwr_Cfg_Pvmt_DevPvmtSupport_cab[idPvmtSignal_u8])
                        { // specific device supports API, call it
                            //Call the operation mode retrieval function
                            retValTemp = (*DeviceInterface_pcst->GetPvmtOperMode_pfct)(idPvmtSignal_u8, &stOperModeTemp_en);
                            //Check if the operation mode retrieval was successful
                            if (retValTemp == E_NOT_OK)
                            {
                                retVal = E_NOT_OK;
                            }
                            else
                            {
                                //Check if the old operation mode variable is still having its initialisation value
                                if (rba_IoSigPwr_numPvmtOperModes_e == stOperModeTempOld_en)
                                {
                                    *stOperMode_pen = stOperModeTemp_en;
                                }
                                else
                                {
                                    //Check if the operation mode is a different one than the one of the previous signal
                                    if (stOperModeTemp_en != stOperModeTempOld_en)
                                    {
                                        /* MR12 RULE 10.3 VIOLATION: It is ensured that the enum's range
                                           does not exceed uint8 range */
                                        retVal = rba_IoSigPwr_numPvmtOperModes_e;
                                        break; //Quit the for loop. There is no need for further queries.
                                    }
                                }
                                //Store the operation mode of the current signal for the next round
                                stOperModeTempOld_en = stOperModeTemp_en;
                            }
                        }
                    }
					else
                    {
	                    // Null pointer.
	                    RBA_IOSIGPWR_DET_REPORTERROR( RBA_IOSIGPWR_SERVICE_ID_GET_PVMT_OPER_MODE, RBA_IOSIGPWR_E_PARAM_NULL )

                        retVal = E_NOT_OK;
                    }
                }
            }
            break;

            default:
            {
                // Null pointer.
                RBA_IOSIGPWR_DET_REPORTERROR( RBA_IOSIGPWR_SERVICE_ID_GET_PVMT_OPER_MODE, RBA_IOSIGPWR_E_PARAM_RANGE )

                retVal = E_NOT_OK;
            }
            break;
        }
    }

    return retVal;
}

//---------------------------------------------------------------------------------------------------------------------
//! \brief Sets the operation mode of the specified PVMT signal(s).
//
//! This function sets the operation mode of the specified PVMT signal(s). It encapsulates all HW dependencies,
//! i.e. which peripheral chip handles the PVMT signal.
//
//! The caller must specify whether the operation mode shall be set only for the main PVMT signal or for all configured
//! PVMT signals. Other than that no individual signal can be addressed.
//
//! \rba_service_id RBA_IOSIGPWR_SERVICE_ID_SET_PVMT_OPER_MODE
//! \rba_notreentrant
//! \rba_sync
//
//! \param [in]  stScope_en    Specifies the scope of the function call (all PVMT signals/main PVMT signal)
//! \param [out] stOperMode_en Specifies the new desired PVMT operation mode
//
//! \retval E_OK      Setting the operation mode finished successful
//! \retval E_NOT_OK  Invalid parameters or at least one call of a device driver function failed
//---------------------------------------------------------------------------------------------------------------------
LOCAL_INLINE Std_ReturnType rba_IoSigPwr_SetPvmtOperMode(rba_IoSigPwr_PvmtScope_ten stScope_en,
                                                         rba_IoSigPwr_PvmtOperMode_ten stOperMode_en)
{
    const rba_IoSigPwr_PvmtSignalConfig_tst *SignalConfig_pacst;
    const rba_IoSigPwr_PvmtInterface_tst    *DeviceInterface_pcst;

    Std_ReturnType                 retVal = E_OK;
    Std_ReturnType                 retValTemp;
    rba_IoSigPwr_idPvmtSignal_tu8  cntrPvmtSignal_u8;
    rba_IoSigPwr_idPvmtSignal_tu8  nrPvmtSignals_u8;
    rba_IoSigPwr_idPvmtSignal_tu8  idPvmtSignal_u8;

    if (rba_IoSigPwr_Prv_PbConfig_pcst == NULL_PTR)
    {
        // Null pointer.
        RBA_IOSIGPWR_DET_REPORTERROR( RBA_IOSIGPWR_SERVICE_ID_SET_PVMT_OPER_MODE, RBA_IOSIGPWR_E_SEQ_NO_INIT )

        retVal = E_NOT_OK;
    }

    if ((stOperMode_en <= rba_IoSigPwr_stPvmtMinOperMode_e) || (stOperMode_en >= rba_IoSigPwr_numPvmtOperModes_e))
    {
        // Null pointer.
        RBA_IOSIGPWR_DET_REPORTERROR( RBA_IOSIGPWR_SERVICE_ID_SET_PVMT_OPER_MODE, RBA_IOSIGPWR_E_PARAM_RANGE )

        retVal = E_NOT_OK;
    }

    if (retVal == E_OK)
    {
        switch(stScope_en)
        {
            case rba_IoSigPwr_stMainPvmtSignal_e:
            {
                //Get the array of PVMT signals for this post-build configuration
                SignalConfig_pacst = rba_IoSigPwr_Prv_PbConfig_pcst->PvmtSignals_acst;
                //Get the device driver specific ID of the main PVMT signal
                idPvmtSignal_u8 = SignalConfig_pacst[0].idPvmtSignal_u8;
                //Get the device interface for the main PVMT signal
                DeviceInterface_pcst = rba_IoSigPwr_Cfg_PvmtInterfaces_acpcst[SignalConfig_pacst[0].idxDeviceType_u8];
                // Now check if there is a null pointer.
                if (DeviceInterface_pcst->SetPvmtOperMode_pfct != NULL_PTR)
                { //PVMT signal supports Pvmt Status feature so call it, if supoorted
                    if(TRUE == rba_IoSigPwr_Cfg_Pvmt_DevPvmtSupport_cab[idPvmtSignal_u8])
                    { // specific device supports API, call it
                        //Call the operation mode setter function
                        retVal = (*DeviceInterface_pcst->SetPvmtOperMode_pfct)(idPvmtSignal_u8, stOperMode_en);
                    }
                }
				else
				{
			        // Null pointer.
			        RBA_IOSIGPWR_DET_REPORTERROR( RBA_IOSIGPWR_SERVICE_ID_SET_PVMT_OPER_MODE, RBA_IOSIGPWR_E_PARAM_NULL )

					retVal = E_NOT_OK;
				}
            }
            break;

            case rba_IoSigPwr_stAllPvmtSignals_e:
            {
                //Get the array of PVMT signals for this post-build configuration
                SignalConfig_pacst = rba_IoSigPwr_Prv_PbConfig_pcst->PvmtSignals_acst;
                //Get the number of configured PVMT signals in this post-build configuration
                nrPvmtSignals_u8 = rba_IoSigPwr_Prv_PbConfig_pcst->nrPvmtSignals_u8;

                for (cntrPvmtSignal_u8 = 0; cntrPvmtSignal_u8 < nrPvmtSignals_u8; cntrPvmtSignal_u8++)
                {
                    //Get the device driver specific ID of this PVMT signal
                    idPvmtSignal_u8 = SignalConfig_pacst[cntrPvmtSignal_u8].idPvmtSignal_u8;
                    //Get the device interface for this PVMT signal
                    DeviceInterface_pcst = rba_IoSigPwr_Cfg_PvmtInterfaces_acpcst[SignalConfig_pacst[cntrPvmtSignal_u8].idxDeviceType_u8];
                    // Now check if there is a null pointer.
                    if (DeviceInterface_pcst->SetPvmtOperMode_pfct != NULL_PTR)
                    { //PVMT signal supports Pvmt Status feature so call it, if supoorted
                        if(TRUE == rba_IoSigPwr_Cfg_Pvmt_DevPvmtSupport_cab[idPvmtSignal_u8])
                        { // specific device supports API, call it
                            //Call the operation mode setter function
                            retValTemp = (*DeviceInterface_pcst->SetPvmtOperMode_pfct)(idPvmtSignal_u8, stOperMode_en);
                            //Check if the operation mode set was unsuccessful
                            if (retValTemp == E_NOT_OK)
                            {
                                retVal = E_NOT_OK;
                            }
                        }
                    }
					else
                    {
	                    // Null pointer.
	                    RBA_IOSIGPWR_DET_REPORTERROR( RBA_IOSIGPWR_SERVICE_ID_SET_PVMT_OPER_MODE, RBA_IOSIGPWR_E_PARAM_NULL )

                        retVal = E_NOT_OK;
                    }
                }
            }
            break;

            default:
            {
                // Null pointer.
                RBA_IOSIGPWR_DET_REPORTERROR( RBA_IOSIGPWR_SERVICE_ID_SET_PVMT_OPER_MODE, RBA_IOSIGPWR_E_PARAM_RANGE )

                retVal = E_NOT_OK;
            }
            break;
        }
    }

    return retVal;
}

//---------------------------------------------------------------------------------------------------------------------
//! \brief Informs all device drivers to switch into monitoring mode.
//
//! This function informs all device drivers to switch into monitoring mode. It encapsulates all HW dependencies,
//! i.e. which peripheral chip handles the PVMT signal.
//
//! \attention
//! The monitoring mode is an operation condition where the device drivers serve the monitoring requests with highest
//! priority. This can have negative side effects on all other functionalities the device drivers provide.
//! The caller of this function is responsible for the safety of this mode switch!
//! The caller also is responsible to signal the end of the monitoring mode (via rba_IoSigPwr_StopMonMode).
//
//! \rba_service_id RBA_IOSIGPWR_SERVICE_ID_START_MON_MODE
//! \rba_notreentrant
//! \rba_sync
//
//! \retval E_OK      Setting the monitoring mode finished successful
//! \retval E_NOT_OK  Invalid parameters or at least one call of a device driver function failed
//---------------------------------------------------------------------------------------------------------------------
LOCAL_INLINE Std_ReturnType rba_IoSigPwr_StartMonMode(void)
{
    const rba_IoSigPwr_PvmtSignalConfig_tst *SignalConfig_pacst;
    const rba_IoSigPwr_PvmtInterface_tst    *DeviceInterface_pcst;

    Std_ReturnType                 retVal = E_OK;
    Std_ReturnType                 retValTemp;
    rba_IoSigPwr_idPvmtSignal_tu8  cntrPvmtSignal_u8;
    rba_IoSigPwr_idPvmtSignal_tu8  nrPvmtSignals_u8;
    rba_IoSigPwr_idPvmtSignal_tu8  idPvmtSignal_u8;

    if (rba_IoSigPwr_Prv_PbConfig_pcst == NULL_PTR)
    {
        // Null pointer.
        RBA_IOSIGPWR_DET_REPORTERROR( RBA_IOSIGPWR_SERVICE_ID_START_MON_MODE, RBA_IOSIGPWR_E_SEQ_NO_INIT )

        retVal = E_NOT_OK;
    }

    if (retVal == E_OK)
    {
        //Get the array of PVMT signals for this post-build configuration
        SignalConfig_pacst = rba_IoSigPwr_Prv_PbConfig_pcst->PvmtSignals_acst;
        //Get the number of configured PVMT signals in this post-build configuration
        nrPvmtSignals_u8 = rba_IoSigPwr_Prv_PbConfig_pcst->nrPvmtSignals_u8;

        for (cntrPvmtSignal_u8 = 0; cntrPvmtSignal_u8 < nrPvmtSignals_u8; cntrPvmtSignal_u8++)
        {
            //Get the device driver specific ID of this PVMT signal
            idPvmtSignal_u8 = SignalConfig_pacst[cntrPvmtSignal_u8].idPvmtSignal_u8;
            //Get the device interface for this PVMT signal
            DeviceInterface_pcst = rba_IoSigPwr_Cfg_PvmtInterfaces_acpcst[SignalConfig_pacst[cntrPvmtSignal_u8].idxDeviceType_u8];
            //Call the clearing function
            retValTemp = (*DeviceInterface_pcst->StartMonMode_pfct)(idPvmtSignal_u8);
            //Check if the status retrieval was unsuccessful
            if (retValTemp == E_NOT_OK)
            {
                retVal = E_NOT_OK;
            }
        }
    }

    return retVal;
}

//---------------------------------------------------------------------------------------------------------------------
//! \brief Informs all device drivers to leave the monitoring mode.
//
//! This function informs all device drivers to leave the monitoring mode (back to normal operation mode).
//! It encapsulates all HW dependencies, i.e. which peripheral chip handles the PVMT signal.
//
//! \attention
//! The monitoring mode is an operation condition where the device drivers serve the monitoring requests with highest
//! priority. This can have negative side effects on all other functionalities the device drivers provide.
//! The caller of this function is responsible for the safety of this mode switch!
//
//! \rba_service_id RBA_IOSIGPWR_SERVICE_ID_STOP_MON_MODE
//! \rba_notreentrant
//! \rba_sync
//
//! \retval E_OK      Stoping the monitoring mode finished successful
//! \retval E_NOT_OK  Invalid parameters or at least one call of a device driver function failed
//---------------------------------------------------------------------------------------------------------------------
LOCAL_INLINE Std_ReturnType rba_IoSigPwr_StopMonMode(void)
{
    const rba_IoSigPwr_PvmtSignalConfig_tst *SignalConfig_pacst;
    const rba_IoSigPwr_PvmtInterface_tst    *DeviceInterface_pcst;

    Std_ReturnType                 retVal = E_OK;
    Std_ReturnType                 retValTemp;
    rba_IoSigPwr_idPvmtSignal_tu8  cntrPvmtSignal_u8;
    rba_IoSigPwr_idPvmtSignal_tu8  nrPvmtSignals_u8;
    rba_IoSigPwr_idPvmtSignal_tu8  idPvmtSignal_u8;

    if (rba_IoSigPwr_Prv_PbConfig_pcst == NULL_PTR)
    {
        // Null pointer.
        RBA_IOSIGPWR_DET_REPORTERROR( RBA_IOSIGPWR_SERVICE_ID_STOP_MON_MODE, RBA_IOSIGPWR_E_SEQ_NO_INIT )

        retVal = E_NOT_OK;
    }

    if (retVal == E_OK)
    {
        //Get the array of PVMT signals for this post-build configuration
        SignalConfig_pacst = rba_IoSigPwr_Prv_PbConfig_pcst->PvmtSignals_acst;
        //Get the number of configured PVMT signals in this post-build configuration
        nrPvmtSignals_u8 = rba_IoSigPwr_Prv_PbConfig_pcst->nrPvmtSignals_u8;

        for (cntrPvmtSignal_u8 = 0; cntrPvmtSignal_u8 < nrPvmtSignals_u8; cntrPvmtSignal_u8++)
        {
            //Get the device driver specific ID of this PVMT signal
            idPvmtSignal_u8 = SignalConfig_pacst[cntrPvmtSignal_u8].idPvmtSignal_u8;
            //Get the device interface for this PVMT signal
            DeviceInterface_pcst = rba_IoSigPwr_Cfg_PvmtInterfaces_acpcst[SignalConfig_pacst[cntrPvmtSignal_u8].idxDeviceType_u8];
            //Call the clearing function
            retValTemp = (*DeviceInterface_pcst->StopMonMode_pfct)(idPvmtSignal_u8);
            //Check if the status retrieval was unsuccessful
            if (retValTemp == E_NOT_OK)
            {
                retVal = E_NOT_OK;
            }
        }
    }

    return retVal;
}

//---------------------------------------------------------------------------------------------------------------------
//! \brief Informs all device drivers to update their buffered monitoring data.
//
//! This function informs all device drivers to update their buffered monitoring data.
//! It encapsulates all HW dependencies, i.e. which peripheral chip handles the PVMT signal.
//
//! \note Some device drivers need to rely on data buffering because their communication link with the chip is slow or
//!  must be shared with others (e.g. SPI).
//
//! \pre This function may only be called when monitoring mode is active!
//
//! \attention
//! -# The caller must wait at least 2,5 milliseconds before querying the monitoring data.
//! -# The device drivers might still use data buffering even after this function call.
//
//! \rba_service_id RBA_IOSIGPWR_SERVICE_ID_REQ_UPDATE
//! \rba_notreentrant
//! \rba_sync
//
//! \retval E_OK      Requesting the update finished successful
//! \retval E_NOT_OK  Invalid parameters or at least one call of a device driver function failed
//---------------------------------------------------------------------------------------------------------------------
LOCAL_INLINE Std_ReturnType rba_IoSigPwr_ReqUpdate(void)
{
    const rba_IoSigPwr_PvmtSignalConfig_tst *SignalConfig_pacst;
    const rba_IoSigPwr_PvmtInterface_tst    *DeviceInterface_pcst;

    Std_ReturnType                 retVal = E_OK;
    Std_ReturnType                 retValTemp;
    rba_IoSigPwr_idPvmtSignal_tu8  cntrPvmtSignal_u8;
    rba_IoSigPwr_idPvmtSignal_tu8  nrPvmtSignals_u8;
    rba_IoSigPwr_idPvmtSignal_tu8  idPvmtSignal_u8;

    if (rba_IoSigPwr_Prv_PbConfig_pcst == NULL_PTR)
    {
        // Null pointer.
        RBA_IOSIGPWR_DET_REPORTERROR( RBA_IOSIGPWR_SERVICE_ID_REQ_UPDATE, RBA_IOSIGPWR_E_SEQ_NO_INIT )

        retVal = E_NOT_OK;
    }

    if (retVal == E_OK)
    {
        //Get the array of PVMT signals for this post-build configuration
        SignalConfig_pacst = rba_IoSigPwr_Prv_PbConfig_pcst->PvmtSignals_acst;
        //Get the number of configured PVMT signals in this post-build configuration
        nrPvmtSignals_u8 = rba_IoSigPwr_Prv_PbConfig_pcst->nrPvmtSignals_u8;

        for (cntrPvmtSignal_u8 = 0; cntrPvmtSignal_u8 < nrPvmtSignals_u8; cntrPvmtSignal_u8++)
        {
            //Get the device driver specific ID of this PVMT signal
            idPvmtSignal_u8 = SignalConfig_pacst[cntrPvmtSignal_u8].idPvmtSignal_u8;
            //Get the device interface for this PVMT signal
            DeviceInterface_pcst = rba_IoSigPwr_Cfg_PvmtInterfaces_acpcst[SignalConfig_pacst[cntrPvmtSignal_u8].idxDeviceType_u8];
            //Call the update request function
            retValTemp = (*DeviceInterface_pcst->ReqUpdate_pfct)(idPvmtSignal_u8);
            //Check if the status retrieval was unsuccessful
            if (retValTemp == E_NOT_OK)
            {
                retVal = E_NOT_OK;
            }
        }
    }

    return retVal;
}

//---------------------------------------------------------------------------------------------------------------------
//! \brief Returns the ABE status of the specified PVMT signal(s).
//
//! This function synchronously reads the ABE status of the specified PVMT signal(s).
//! It encapsulates all HW dependencies, i.e. which peripheral chip provides the PVMT information for the signal.
//
//! The caller must specify whether the ABE status of the main PVMT signal or the combined status of all configured PVMT
//! signals shall be returned. Other than that no individual signal can be addressed.
//
//! \rba_service_id RBA_IOSIGPWR_SERVICE_ID_GET_ABE
//! \rba_notreentrant
//! \rba_sync
//
//! \param [in]  stScope_en  Specifies the scope of the function call (all, strict all PVMT signals or main PVMT signal)
//! \param [out] isActive_pb Pointer to the variable which receives the ABE status
//!              Possible values:
//!              TRUE:  atleast one device reports ABE "active"   (scope: main/all)
//!                     all devices report ABE "active"           (scope: strictly all)
//!              FALSE: all devices report "inactive"             (scope: main/all)
//!                     atleast one device reports ABE "inactive" (scope: strictly all)
//
//! \retval E_OK      Querying the ABE status of at least one PVMT signal finished successful (scope: main/all)
//!                   Querying the ABE status of all          PVMT signal finished successful (scope: strictly all)
//! \retval E_NOT_OK  Invalid parameters
//!                   All device driver function calls failed (scope: main/all)
//!                   Querying the ABE status of at least one PVMT signal failed (scope: strictly all)
//---------------------------------------------------------------------------------------------------------------------
LOCAL_INLINE Std_ReturnType rba_IoSigPwr_GetAbeStatus(rba_IoSigPwr_PvmtScope_ten stScope_en, boolean *isActive_pb)
{
    const rba_IoSigPwr_PvmtSignalConfig_tst *SignalConfig_pacst;
    const rba_IoSigPwr_PvmtInterface_tst    *DeviceInterface_pcst;

    Std_ReturnType                 retVal = E_OK;
    Std_ReturnType                 retValTemp;
    rba_IoSigPwr_idPvmtSignal_tu8  cntrPvmtSignal_u8;
    rba_IoSigPwr_idPvmtSignal_tu8  nrPvmtSignals_u8;
    rba_IoSigPwr_idPvmtSignal_tu8  idPvmtSignal_u8;
    boolean                        isActiveTemp_b = FALSE;

    if (rba_IoSigPwr_Prv_PbConfig_pcst == NULL_PTR)
    {
        // Null pointer.
        RBA_IOSIGPWR_DET_REPORTERROR( RBA_IOSIGPWR_SERVICE_ID_GET_ABE, RBA_IOSIGPWR_E_SEQ_NO_INIT )

        retVal = E_NOT_OK;
    }

    if (isActive_pb == NULL_PTR)
    {
        // Null pointer.
        RBA_IOSIGPWR_DET_REPORTERROR( RBA_IOSIGPWR_SERVICE_ID_GET_ABE, RBA_IOSIGPWR_E_PARAM_NULL )

        retVal = E_NOT_OK;
    }

    if (retVal == E_OK)
    {
        switch(stScope_en)
        {
            case rba_IoSigPwr_stMainPvmtSignal_e:
            {
                //Get the array of PVMT signals for this post-build configuration
                SignalConfig_pacst = rba_IoSigPwr_Prv_PbConfig_pcst->PvmtSignals_acst;
                //Get the device driver specific ID of the main PVMT signal
                idPvmtSignal_u8 = SignalConfig_pacst[0].idPvmtSignal_u8;
                //Get the device interface for the main PVMT signal
                DeviceInterface_pcst = rba_IoSigPwr_Cfg_PvmtInterfaces_acpcst[SignalConfig_pacst[0].idxDeviceType_u8];
                //Call the status retrieval function
                retVal = (*DeviceInterface_pcst->GetAbeStatus_pfct)(idPvmtSignal_u8, isActive_pb);
            }
            break;

            case rba_IoSigPwr_stAllPvmtSignals_e:
            {
                retVal       = E_NOT_OK;
                *isActive_pb = FALSE;

                //Get the array of PVMT signals for this post-build configuration
                SignalConfig_pacst = rba_IoSigPwr_Prv_PbConfig_pcst->PvmtSignals_acst;
                //Get the number of configured PVMT signals in this post-build configuration
                nrPvmtSignals_u8 = rba_IoSigPwr_Prv_PbConfig_pcst->nrPvmtSignals_u8;

                for (cntrPvmtSignal_u8 = 0; cntrPvmtSignal_u8 < nrPvmtSignals_u8; cntrPvmtSignal_u8++)
                {
                    //Get the device driver specific ID of this PVMT signal
                    idPvmtSignal_u8 = SignalConfig_pacst[cntrPvmtSignal_u8].idPvmtSignal_u8;
                    //Get the device interface for this PVMT signal
                    DeviceInterface_pcst = rba_IoSigPwr_Cfg_PvmtInterfaces_acpcst[SignalConfig_pacst[cntrPvmtSignal_u8].idxDeviceType_u8];
                    //Call the status retrieval function
                    retValTemp = (*DeviceInterface_pcst->GetAbeStatus_pfct)(idPvmtSignal_u8, &isActiveTemp_b);
                    //Check if the status retrieval was successful
                    if (retValTemp == E_OK)
                    {
                        retVal = E_OK;
                        //Check if the status was detected as active
                        if (isActiveTemp_b)
                        {
                            *isActive_pb = isActiveTemp_b;
                            break; //Quit the for loop. There is no need for further queries.
                        }
                    }
                }
            }
            break;

            case rba_IoSigPwr_stStrictAllPvmtSignals_e:
            {
                retVal       = E_OK;
                *isActive_pb = TRUE;

                //Get the array of PVMT signals for this post-build configuration
                SignalConfig_pacst = rba_IoSigPwr_Prv_PbConfig_pcst->PvmtSignals_acst;
                //Get the number of configured PVMT signals in this post-build configuration
                nrPvmtSignals_u8 = rba_IoSigPwr_Prv_PbConfig_pcst->nrPvmtSignals_u8;

                for (cntrPvmtSignal_u8 = 0; cntrPvmtSignal_u8 < nrPvmtSignals_u8; cntrPvmtSignal_u8++)
                {
                    //Get the device driver specific ID of this PVMT signal
                    idPvmtSignal_u8 = SignalConfig_pacst[cntrPvmtSignal_u8].idPvmtSignal_u8;
                    //Get the device interface for this PVMT signal
                    DeviceInterface_pcst = rba_IoSigPwr_Cfg_PvmtInterfaces_acpcst[SignalConfig_pacst[cntrPvmtSignal_u8].idxDeviceType_u8];
                    //Call the status retrieval function
                    retValTemp = (*DeviceInterface_pcst->GetAbeStatus_pfct)(idPvmtSignal_u8, &isActiveTemp_b);
                    //Check if the status retrieval was successful
                    if (retValTemp == E_OK)
                    {
                        //Check if the status was detected as inactive
                        if (!isActiveTemp_b)
                        {    //Set result point to dominant "inactive"
                            *isActive_pb = isActiveTemp_b;
                        }
                    }
                    else
                    {
                        //Call failed. Don't trust result pointer, at least one device didn't respond correctly.
                        retVal = E_NOT_OK;
                    }
                }
            }
            break;

            default:
            {
                // Null pointer.
                RBA_IOSIGPWR_DET_REPORTERROR( RBA_IOSIGPWR_SERVICE_ID_GET_ABE, RBA_IOSIGPWR_E_PARAM_RANGE )

                retVal = E_NOT_OK;
            }
            break;
        }
    }

    return retVal;
}

//---------------------------------------------------------------------------------------------------------------------
//! \brief Set the state of the delayed impact of the ABE for all PVMT signal(s).
//
//! This function synchronously calls the ABE impact function of all PVMT signal(s).
//! It encapsulates all HW dependencies, i.e. calling of all peripheral devices which provide the ABE impact function.
//
//! \rba_service_id RBA_IOSIGPWR_SERVICE_ID_SET_ABEIMPACT
//! \rba_notreentrant
//! \rba_sync
//
//! \param [in]  isAbeDelayed_b turns delayed ABE impact on/off on all device which support this API
//
//! \retval E_OK      All         PVMT devices were    able to set the ABE impact value
//! \retval E_NOT_OK  Atleast one PVMT device  was not able to set the ABE impact value
//---------------------------------------------------------------------------------------------------------------------
LOCAL_INLINE Std_ReturnType rba_IoSigPwr_SetAbeImpact(boolean isAbeDelayed_b)
{
    const rba_IoSigPwr_PvmtSignalConfig_tst *SignalConfig_pacst;
    const rba_IoSigPwr_PvmtInterface_tst    *DeviceInterface_pcst;

    Std_ReturnType                 retVal = E_OK;
    Std_ReturnType                 retValTemp;
    rba_IoSigPwr_idPvmtSignal_tu8  cntrPvmtSignal_u8;
    rba_IoSigPwr_idPvmtSignal_tu8  nrPvmtSignals_u8;
    rba_IoSigPwr_idPvmtSignal_tu8  idPvmtSignal_u8;

    uint8 idxDevType_u8;

    boolean isSupportedByOneDev_b = FALSE;

    if (rba_IoSigPwr_Prv_PbConfig_pcst == NULL_PTR)
    {
        // Null pointer.
        RBA_IOSIGPWR_DET_REPORTERROR( RBA_IOSIGPWR_SERVICE_ID_SET_ABEIMPACT, RBA_IOSIGPWR_E_SEQ_NO_INIT )

        retVal = E_NOT_OK;
    }

    if (retVal == E_OK)
    {
        //Get the array of PVMT signals for this post-build configuration
        SignalConfig_pacst = rba_IoSigPwr_Prv_PbConfig_pcst->PvmtSignals_acst;
        //Get the number of configured PVMT signals in this post-build configuration
        nrPvmtSignals_u8 = rba_IoSigPwr_Prv_PbConfig_pcst->nrPvmtSignals_u8;

        for (cntrPvmtSignal_u8 = 0; cntrPvmtSignal_u8 < nrPvmtSignals_u8; cntrPvmtSignal_u8++)
        {
            //Get the device driver specific ID of this PVMT signal
            idPvmtSignal_u8 = SignalConfig_pacst[cntrPvmtSignal_u8].idPvmtSignal_u8;
            //Get the device interface for this PVMT signal
            idxDevType_u8 = SignalConfig_pacst[cntrPvmtSignal_u8].idxDeviceType_u8;
            DeviceInterface_pcst = rba_IoSigPwr_Cfg_PvmtInterfaces_acpcst[idxDevType_u8];
            if (DeviceInterface_pcst->SetAbeImpact_pfct != NULL_PTR)
            { //PVMT signal supports AbeImpact feature so call it, if supoorted
                if(TRUE == rba_IoSigPwr_Cfg_Pvmt_SetAbeImpact_cab[idxDevType_u8])
                { // specific device supports API, call it
                    isSupportedByOneDev_b = TRUE;
                    retValTemp = (*DeviceInterface_pcst->SetAbeImpact_pfct)(idPvmtSignal_u8, isAbeDelayed_b);
                    if (E_NOT_OK == retValTemp)
                    { // Report failure of supported API
                        retVal = E_NOT_OK;
                    }
                }
            }
            else
            { // At least one device provides only NULL_PTR
                // Null pointer.
                RBA_IOSIGPWR_DET_REPORTERROR( RBA_IOSIGPWR_SERVICE_ID_SET_ABEIMPACT, RBA_IOSIGPWR_E_PARAM_NULL )

                retVal = E_NOT_OK;
            }
        }
        if(FALSE == isSupportedByOneDev_b)
        { // No device driver support Api
            retVal = E_NOT_OK;
        }
    }
    return retVal;
}

#endif

#endif

#endif

//! @}
