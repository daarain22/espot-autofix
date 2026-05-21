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
// Includes
//---------------------------------------------------------------------------------------------------------------------
#include "rba_IoSigHlfBr.h"
#include "rba_IoSigHlfBr_Prv.h"

#if (RBA_IOSIGHLFBR_CFG_MODULE_ACTIVE == STD_ON)

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------
# define  RBA_IOSIGHLFBR_START_SEC_CODE
# include RBA_IOSIGHLFBR_MEMMAP_H

/*****************************************************************
 * \brief User interface for switch off the state of the HLFBR signal.
 *
 * Parameter 'signal' is equivalent to the signal name
 *
 * \param [in] idSignal_u16 Identifies for the correct routing
 *
 * \retval E_OK      Valid signal index provided
 * \retval E_NOT_OK  Signal index out of range or
 *                   Module not initialized yet or
 *                   Request rejected
 *****************************************************************/
Std_ReturnType rba_IoSigHlfBr_SwitchOff(rba_IoSigHlfBr_idSignal_tu16 idSignal_u16)
{
    const rba_IoSigHlfBr_SignalConfig_tst *SignalConfig_pcst;
    const rba_IoSigHlfBr_DeviceInterface_tst *DeviceInterface_pcst;
    Std_ReturnType retval_uo = E_NOT_OK;

    if (idSignal_u16 >= RBA_IOSIGHLFBR_NUMMAX_SIGNALS)
    {
        RBA_IOSIGHLFBR_DET_REPORTERROR( RBA_IOSIGHLFBR_SERVICE_ID_SETSTATE, RBA_IOSIGHLFBR_E_PARAM_SIGNAL)
    }
    else if (rba_IoSigHlfBr_Prv_PbConfig_pcst == NULL_PTR)
    {
        RBA_IOSIGHLFBR_DET_REPORTERROR( RBA_IOSIGHLFBR_SERVICE_ID_SETSTATE, RBA_IOSIGHLFBR_E_NO_INIT)
    }
    else
    {
        SignalConfig_pcst = &(rba_IoSigHlfBr_Prv_PbConfig_pcst->SignalConfig_acst[idSignal_u16]);
        DeviceInterface_pcst = rba_IoSigHlfBr_Cfg_DeviceInterfaces_acpcst[SignalConfig_pcst->idxDeviceType_u8];
        retval_uo = (*DeviceInterface_pcst->SwtOff_pfct)(SignalConfig_pcst->idHlfBrSignal_u16);
    }
    return retval_uo;
}

/***************************************************************************************
 * \brief User interface to get the status of the HLFBR signal.
 *
 * Parameter 'signal' is equivalent to the signal name
 *
 * \param [in] idSignal_u16  Identifies for the correct routing
 * \param [in,out] stSignal_pu8  result pointer
 * \value STD_ON/STD_OFF
 *
 * \retval E_OK      Valid signal index provided
 * \retval E_NOT_OK  Signal index out of range or module not initialized yet
 ***************************************************************************************/
Std_ReturnType rba_IoSigHlfBr_GetState(rba_IoSigHlfBr_idSignal_tu16 idSignal_u16, uint8 *stSignal_pu8)
{
    const rba_IoSigHlfBr_SignalConfig_tst *SignalConfig_pcst;
    const rba_IoSigHlfBr_DeviceInterface_tst *DeviceInterface_pcst;
    Std_ReturnType retval_uo = E_NOT_OK;

    if (idSignal_u16 >= RBA_IOSIGHLFBR_NUMMAX_SIGNALS)
    {
        RBA_IOSIGHLFBR_DET_REPORTERROR(RBA_IOSIGHLFBR_SERVICE_ID_GETSTATE, RBA_IOSIGHLFBR_E_PARAM_SIGNAL)
    }
    else if (rba_IoSigHlfBr_Prv_PbConfig_pcst == NULL_PTR)
    {
        RBA_IOSIGHLFBR_DET_REPORTERROR(RBA_IOSIGHLFBR_SERVICE_ID_GETSTATE, RBA_IOSIGHLFBR_E_NO_INIT)
    }
    else
    {
        SignalConfig_pcst = &(rba_IoSigHlfBr_Prv_PbConfig_pcst->SignalConfig_acst[idSignal_u16]);
        DeviceInterface_pcst = rba_IoSigHlfBr_Cfg_DeviceInterfaces_acpcst[SignalConfig_pcst->idxDeviceType_u8];
        retval_uo = (*DeviceInterface_pcst->GetSt_pfct)(SignalConfig_pcst->idHlfBrSignal_u16, stSignal_pu8);
    }
    return retval_uo;
}

/************************************************************************
 * \brief User interface to set the duty cycle of HLFBR signal.
 *
 * Parameter 'signal' is equivalent to the signal name
 *
 * \param [in] idSignal_u16     Identifies for the correct routing
 * \param [in] ratDuty_au16     Duty cycle of the 3 HLFBR phases in %
 * \param [in] ratDis_au16      Duty cycle of the 3 DisHlfBr line in %
 * \param [in] isImmediate_b    Immediately forces the output port to new
 *                              values.
 *
 * \retval E_OK                 Valid signal index provided
 * \retval E_NOT_OK             Signal index out of range or
 *                              Module not initialized yet or
 *                              Request rejected
 ************************************************************************/
Std_ReturnType rba_IoSigHlfBr_SetDutyCycle(rba_IoSigHlfBr_idSignal_tu16 idSignal_u16,
                                                   const uint16 * const ratDuty_cpcau16,
                                                   const uint16 * const ratDis_cpcau16,
                                                                boolean isImmediate_b)
{
    const   rba_IoSigHlfBr_SignalConfig_tst *SignalConfig_pcst;
    const   rba_IoSigHlfBr_DeviceInterface_tst *DeviceInterface_pcst;

    Std_ReturnType retval_uo = E_NOT_OK;

    if (idSignal_u16 >= RBA_IOSIGHLFBR_NUMMAX_SIGNALS)
    {
        RBA_IOSIGHLFBR_DET_REPORTERROR(RBA_IOSIGHLFBR_SERVICE_ID_SETDUTYCYCLE, RBA_IOSIGHLFBR_E_PARAM_SIGNAL)
    }
    else if (rba_IoSigHlfBr_Prv_PbConfig_pcst == NULL_PTR)
    {
        RBA_IOSIGHLFBR_DET_REPORTERROR(RBA_IOSIGHLFBR_SERVICE_ID_SETDUTYCYCLE, RBA_IOSIGHLFBR_E_NO_INIT)
    }
    else
    {
        SignalConfig_pcst = &(rba_IoSigHlfBr_Prv_PbConfig_pcst->SignalConfig_acst[idSignal_u16]);
        DeviceInterface_pcst = rba_IoSigHlfBr_Cfg_DeviceInterfaces_acpcst[SignalConfig_pcst->idxDeviceType_u8];
        retval_uo = (*DeviceInterface_pcst->SetDty_pfct)(SignalConfig_pcst->idHlfBrSignal_u16,
                                                         ratDuty_cpcau16,
                                                         ratDis_cpcau16,
                                                         isImmediate_b);
    }
    return retval_uo;
}

/************************************************************************
 * \brief User interface to set the period of HLFBR signal.
 *
 * Parameter 'signal' is equivalent to the signal name
 *
 * \param [in] idSignal_u16     Identifies for the correct routing
 * \param [in] tiPeriode_u32    Output period in us
 * \param [in] ratDuty_au16     Duty cycle of the 3 HLFBR phases in %
 * \param [in] ratDis_au16      Duty cycle of the 3 DisHlfBr line in %
 * \param [in] isImmediate_b    Immediately forces the output port to new
 *                              values.
 *
 * \retval E_OK                 Valid signal index provided
 * \retval E_NOT_OK             Signal index out of range or
 *                              Module not initialized yet or
 *                              Request rejected
 ************************************************************************/
Std_ReturnType rba_IoSigHlfBr_SetPeriodAndDuty(rba_IoSigHlfBr_idSignal_tu16 idSignal_u16,
                                                                    uint32  tiPeriod_u32,
                                                       const uint16 * const ratDuty_cpcau16,
                                                       const uint16 * const ratDis_cpcau16,
                                                                   boolean  isImmediate_b)
{
    const rba_IoSigHlfBr_SignalConfig_tst *SignalConfig_pcst;
    const rba_IoSigHlfBr_DeviceInterface_tst *DeviceInterface_pcst;
    Std_ReturnType retval_uo = E_NOT_OK;

    if (idSignal_u16 >= RBA_IOSIGHLFBR_NUMMAX_SIGNALS)
    {
        RBA_IOSIGHLFBR_DET_REPORTERROR(RBA_IOSIGHLFBR_SERVICE_ID_SETPERIODANDDUTY, RBA_IOSIGHLFBR_E_PARAM_SIGNAL)
    }
    else if (rba_IoSigHlfBr_Prv_PbConfig_pcst == NULL_PTR)
    {
        RBA_IOSIGHLFBR_DET_REPORTERROR(RBA_IOSIGHLFBR_SERVICE_ID_SETPERIODANDDUTY, RBA_IOSIGHLFBR_E_NO_INIT)
    }
    else
    {
        SignalConfig_pcst = &(rba_IoSigHlfBr_Prv_PbConfig_pcst->SignalConfig_acst[idSignal_u16]);
        DeviceInterface_pcst = rba_IoSigHlfBr_Cfg_DeviceInterfaces_acpcst[SignalConfig_pcst->idxDeviceType_u8];
        retval_uo = (*DeviceInterface_pcst->SetPerAndDty_pfct)(SignalConfig_pcst->idHlfBrSignal_u16,
                                                               tiPeriod_u32,
                                                               ratDuty_cpcau16,
                                                               ratDis_cpcau16,
                                                               isImmediate_b);
    }
    return retval_uo;
}

/***************************************************************************************
 * \brief User interface to set the slew rate of the HLFBR signal.
 *
 * Parameter 'signal' is equivalent to the signal name
 *
 * \param [in] idSignal_u16   Identifies for the correct routing
 * \param [in] stSlewRate_ten required slew rate slow or fast
 *
 * \retval E_OK      Valid parameter provided
 * \retval E_NOT_OK  Signal index out of range or module not initialized yet
 ***************************************************************************************/
Std_ReturnType rba_IoSigHlfBr_SetSlewRate(rba_IoSigHlfBr_idSignal_tu16 idSignal_u16,
                                           rba_IoSigHlfBr_SlewRate_ten stSlewRate_en)
{
    const rba_IoSigHlfBr_SignalConfig_tst *SignalConfig_pcst;
    const rba_IoSigHlfBr_DeviceInterface_tst *DeviceInterface_pcst;
    Std_ReturnType retval_uo = E_NOT_OK;

    if (idSignal_u16 >= RBA_IOSIGHLFBR_NUMMAX_SIGNALS)
    {
        RBA_IOSIGHLFBR_DET_REPORTERROR(RBA_IOSIGHLFBR_SERVICE_ID_SETSLEWRATE, RBA_IOSIGHLFBR_E_PARAM_SIGNAL)
    }
    else if (rba_IoSigHlfBr_Prv_PbConfig_pcst == NULL_PTR)
    {
        RBA_IOSIGHLFBR_DET_REPORTERROR(RBA_IOSIGHLFBR_SERVICE_ID_SETSLEWRATE, RBA_IOSIGHLFBR_E_NO_INIT)
    }
    else
    {
        SignalConfig_pcst = &(rba_IoSigHlfBr_Prv_PbConfig_pcst->SignalConfig_acst[idSignal_u16]);
        DeviceInterface_pcst = rba_IoSigHlfBr_Cfg_DeviceInterfaces_acpcst[SignalConfig_pcst->idxDeviceType_u8];
        retval_uo = (*DeviceInterface_pcst->SetSlew_pfct)(SignalConfig_pcst->idHlfBrSignal_u16, stSlewRate_en);
    }
    return retval_uo;
}

# define  RBA_IOSIGHLFBR_STOP_SEC_CODE
# include RBA_IOSIGHLFBR_MEMMAP_H

# endif

