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
#include "rba_IoSigHbr.h"

#if (RBA_IOSIGHBR_CFG_MODULE_ACTIVE == STD_ON)

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------
# define  RBA_IOSIGHBR_START_SEC_CODE
# include RBA_IOSIGHBR_MEMMAP_H
/***************************************************************
 * \brief User interface for switch on HBR powerstage.
 *
 * Parameter 'signal' is equivalent to the signal name
 *
 * \param [in] idSignal_u16 Identifies for the correct routing
 *
 * \retval E_OK      Valid signal index provided
 * \retval E_NOT_OK  Signal index out of range or
 *                   Module not initialized yet or
 *                   Request rejected
 ***************************************************************/

Std_ReturnType rba_IoSigHbr_SwitchOn(rba_IoSigHbr_idSignal_tu16 idSignal_u16)
{
    const rba_IoSigHbr_SignalConfig_tst *SignalConfig_pcst;
    const rba_IoSigHbr_DeviceInterface_tst *DeviceInterface_pcst;
    Std_ReturnType retval_uo = E_NOT_OK;

    if (idSignal_u16 >= RBA_IOSIGHBR_NUMMAX_SIGNALS)
    {
        RBA_IOSIGHBR_DET_REPORTERROR( RBA_IOSIGHBR_SERVICE_ID_SWITCH_ON,
                                      RBA_IOSIGHBR_E_PARAM_SIGNAL)
    }
    else if (rba_IoSigHbr_Prv_PbConfig_pcst == NULL_PTR)
    {
        RBA_IOSIGHBR_DET_REPORTERROR( RBA_IOSIGHBR_SERVICE_ID_SWITCH_ON,
                                      RBA_IOSIGHBR_E_NO_INIT)
    }
    else
    {
        SignalConfig_pcst = &(rba_IoSigHbr_Prv_PbConfig_pcst->SignalConfig_acst[idSignal_u16]);
        DeviceInterface_pcst = rba_IoSigHbr_Cfg_DeviceInterfaces_acpcst[SignalConfig_pcst->idxDeviceType_u8];
        retval_uo = (*DeviceInterface_pcst->SwOn_pfct)(SignalConfig_pcst->idHbrSignal_u16, RBA_IOSIGHBR_NORMMODE);
    }
    return retval_uo;
}

/************************************************************************
 * \brief User interface for switch off HBR powerstage.
 *
 * Parameter 'signal' is equivalent to the signal name
 *
 * \param [in] idSignal_u16 Identifies for the correct routing
 *
 * \retval E_OK      Valid signal index provided
 * \retval E_NOT_OK  Signal index out of range or
 *                   Module not initialized yet or
 *                   Request rejected
 *
 ************************************************************************/

Std_ReturnType rba_IoSigHbr_SwitchOff(rba_IoSigHbr_idSignal_tu16 idSignal_u16)
{
    const rba_IoSigHbr_SignalConfig_tst    *SignalConfig_pcst;
    const rba_IoSigHbr_DeviceInterface_tst *DeviceInterface_pcst;
    Std_ReturnType retval_uo = E_NOT_OK;

    if (idSignal_u16 >= RBA_IOSIGHBR_NUMMAX_SIGNALS)
    {
        RBA_IOSIGHBR_DET_REPORTERROR( RBA_IOSIGHBR_SERVICE_ID_SWITCH_OFF,
                                      RBA_IOSIGHBR_E_PARAM_SIGNAL)
    }
    else if (rba_IoSigHbr_Prv_PbConfig_pcst == NULL_PTR)
    {
        RBA_IOSIGHBR_DET_REPORTERROR( RBA_IOSIGHBR_SERVICE_ID_SWITCH_OFF,
                                      RBA_IOSIGHBR_E_NO_INIT)
    }
    else
    {
        SignalConfig_pcst = &(rba_IoSigHbr_Prv_PbConfig_pcst->SignalConfig_acst[idSignal_u16]);
        DeviceInterface_pcst = rba_IoSigHbr_Cfg_DeviceInterfaces_acpcst[SignalConfig_pcst->idxDeviceType_u8];
        retval_uo = (*DeviceInterface_pcst->SwOff_pfct)(SignalConfig_pcst->idHbrSignal_u16, RBA_IOSIGHBR_NORMMODE);
    }
    return retval_uo;
}

/************************************************************************
* \brief User interface for moniotring specific switch on HBR powerstage.
 *
 * Parameter 'signal' is equivalent to the signal name
 *
 * \param [in] idSignal_u16 Identifies for the correct routing
 *
 * \retval E_OK      Valid signal index provided
 * \retval E_NOT_OK  Signal index out of range or
 *                   Module not initialized yet or
 *                   Request rejected
 ************************************************************************/

Std_ReturnType rba_IoSigHbr_MonSwitchOn(rba_IoSigHbr_idSignal_tu16 idSignal_u16)
{
    const rba_IoSigHbr_SignalConfig_tst *SignalConfig_pcst;
    const rba_IoSigHbr_DeviceInterface_tst *DeviceInterface_pcst;
    Std_ReturnType retval_uo = E_NOT_OK;

    if (idSignal_u16 >= RBA_IOSIGHBR_NUMMAX_SIGNALS)
    {
        RBA_IOSIGHBR_DET_REPORTERROR( RBA_IOSIGHBR_SERVICE_ID_MON_SWITCH_ON,
                                      RBA_IOSIGHBR_E_PARAM_SIGNAL)
    }
    else if (rba_IoSigHbr_Prv_PbConfig_pcst == NULL_PTR)
    {
        RBA_IOSIGHBR_DET_REPORTERROR( RBA_IOSIGHBR_SERVICE_ID_MON_SWITCH_ON,
                                      RBA_IOSIGHBR_E_NO_INIT)
    }
    else
    {
        SignalConfig_pcst = &(rba_IoSigHbr_Prv_PbConfig_pcst->SignalConfig_acst[idSignal_u16]);
        DeviceInterface_pcst = rba_IoSigHbr_Cfg_DeviceInterfaces_acpcst[SignalConfig_pcst->idxDeviceType_u8];
        retval_uo = (*DeviceInterface_pcst->SwOn_pfct)(SignalConfig_pcst->idHbrSignal_u16, RBA_IOSIGHBR_MONMODE);
    }
    return retval_uo;
}

/************************************************************************
 * \brief User interface for monitoring specific switch off HBR powerstage.
 *
 * Parameter 'signal' is equivalent to the signal name
 *
 * \param [in] idSignal_u16 Identifies for the correct routing
 *
 * \retval E_OK      Valid signal index provided
 * \retval E_NOT_OK  Signal index out of range or
 *                   Module not initialized yet or
 *                   Request rejected
 *
 ************************************************************************/

Std_ReturnType rba_IoSigHbr_MonSwitchOff(rba_IoSigHbr_idSignal_tu16 idSignal_u16)
{
    const rba_IoSigHbr_SignalConfig_tst    *SignalConfig_pcst;
    const rba_IoSigHbr_DeviceInterface_tst *DeviceInterface_pcst;
    Std_ReturnType retval_uo = E_NOT_OK;

    if (idSignal_u16 >= RBA_IOSIGHBR_NUMMAX_SIGNALS)
    {
        RBA_IOSIGHBR_DET_REPORTERROR( RBA_IOSIGHBR_SERVICE_ID_MON_SWITCH_OFF,
                                      RBA_IOSIGHBR_E_PARAM_SIGNAL)
    }
    else if (rba_IoSigHbr_Prv_PbConfig_pcst == NULL_PTR)
    {
        RBA_IOSIGHBR_DET_REPORTERROR( RBA_IOSIGHBR_SERVICE_ID_MON_SWITCH_OFF,
                                      RBA_IOSIGHBR_E_NO_INIT)
    }
    else
    {
        SignalConfig_pcst = &(rba_IoSigHbr_Prv_PbConfig_pcst->SignalConfig_acst[idSignal_u16]);
        DeviceInterface_pcst = rba_IoSigHbr_Cfg_DeviceInterfaces_acpcst[SignalConfig_pcst->idxDeviceType_u8];
        retval_uo = (*DeviceInterface_pcst->SwOff_pfct)(SignalConfig_pcst->idHbrSignal_u16, RBA_IOSIGHBR_MONMODE);
    }
    return retval_uo;
}

/************************************************************************
 * \brief User interface to set the duty cycle of HBR signal.
 *
 * Parameter 'signal' is equivalent to the signal name
 *
 * \param [in] idSignal_u16 Identifies for the correct routing
 * \param [in] ratDuty_s16  0x0000-0x7FFF -> 0%-  100%
 *                          0x8000-0xFFFF -> 0%- -100%
 *                          Negative means reverse direction
 *
 * \retval E_OK      Valid signal index provided
 * \retval E_NOT_OK  Signal index out of range or
 *                   Module not initialized yet or
 *                   Request rejected
 ************************************************************************/

Std_ReturnType rba_IoSigHbr_SetDutyCycle(rba_IoSigHbr_idSignal_tu16 idSignal_u16,
                                                             sint16 ratDuty_s16,
                                                            boolean isImmediate_b)
{
    uint16 ratAbsDuty_u16;
    sint16 ratOldDuty_s16;

    const   rba_IoSigHbr_SignalConfig_tst *SignalConfig_pcst;
    const   rba_IoSigHbr_DeviceInterface_tst *DeviceInterface_pcst;
    boolean isInvertionNeeded_b = FALSE;

    Std_ReturnType retval_uo = E_NOT_OK;

    if (idSignal_u16 >= RBA_IOSIGHBR_NUMMAX_SIGNALS)
    {
        RBA_IOSIGHBR_DET_REPORTERROR( RBA_IOSIGHBR_SERVICE_ID_SET_DUTY_CYCLE,
                                      RBA_IOSIGHBR_E_PARAM_SIGNAL)
    }
    else if (rba_IoSigHbr_Prv_PbConfig_pcst == NULL_PTR)
    {
        RBA_IOSIGHBR_DET_REPORTERROR( RBA_IOSIGHBR_SERVICE_ID_SET_DUTY_CYCLE,
                                      RBA_IOSIGHBR_E_NO_INIT)
    }
    else
    {
        SignalConfig_pcst = &(rba_IoSigHbr_Prv_PbConfig_pcst->SignalConfig_acst[idSignal_u16]);
        DeviceInterface_pcst = rba_IoSigHbr_Cfg_DeviceInterfaces_acpcst[SignalConfig_pcst->idxDeviceType_u8];
        isInvertionNeeded_b = SignalConfig_pcst->isDirectionInverted_b;

        if( TRUE == SignalConfig_pcst->isDutyCycleInverted_b )
        {
            ratOldDuty_s16 = ratDuty_s16;
            ratAbsDuty_u16 = Mfx_Abs_s16_u16(ratDuty_s16);
            ratDuty_s16    = Mfx_Sub_s16s16_s16(MFX_MAXSINT16, (sint16)ratAbsDuty_u16);
            if( ratOldDuty_s16 < 0 )
            { /* duty was negativ before change */
                if( FALSE == SignalConfig_pcst->isDirectionInverted_b )
                { /* external direction invertion not requested =>
                     so raise internal request for negation */
                    isInvertionNeeded_b = TRUE;
                }
                else
                { /* external direction invertion requested but new duty already pos. =>
                     so skip invertion */
                    isInvertionNeeded_b = FALSE;
                }
            }
        }
        if( TRUE == isInvertionNeeded_b )
        {/* Invertion requested external or internal */
            ratDuty_s16 = Mfx_Mul_s16s16_s16( ratDuty_s16, (sint16)(-1) );
        }

        retval_uo = (*DeviceInterface_pcst->SetDty_pfct)(SignalConfig_pcst->idHbrSignal_u16,
                                                         ratDuty_s16,
                                                         isImmediate_b);
    }
    return retval_uo;
}

/************************************************************************
 * \brief User interface to set the periode of HBR signal.
 *
 * Parameter 'signal' is equivalent to the signal name
 *
 * \param [in] idSignal_u16  Identifies for the correct routing
 * \param [in] tiPeriode_u32 Output period
 *
 * \retval E_OK      Valid signal index provided
 * \retval E_NOT_OK  Signal index out of range or
 *                   Module not initialized yet or
 *                   Request rejected
 ************************************************************************/

Std_ReturnType rba_IoSigHbr_SetPeriod(rba_IoSigHbr_idSignal_tu16 idSignal_u16,
                                                          uint32 tiPeriod_u32,
                                                         boolean isImmediate_b)
{
    const rba_IoSigHbr_SignalConfig_tst *SignalConfig_pcst;
    const rba_IoSigHbr_DeviceInterface_tst *DeviceInterface_pcst;
    Std_ReturnType retval_uo = E_NOT_OK;

    if (idSignal_u16 >= RBA_IOSIGHBR_NUMMAX_SIGNALS)
    {
        RBA_IOSIGHBR_DET_REPORTERROR( RBA_IOSIGHBR_SERVICE_ID_SET_PERIOD,
                                      RBA_IOSIGHBR_E_PARAM_SIGNAL)
    }
    else if (rba_IoSigHbr_Prv_PbConfig_pcst == NULL_PTR)
    {
        RBA_IOSIGHBR_DET_REPORTERROR( RBA_IOSIGHBR_SERVICE_ID_SET_PERIOD,
                                      RBA_IOSIGHBR_E_NO_INIT)
    }
    else if (tiPeriod_u32 == 0u)
    {
        RBA_IOSIGHBR_DET_REPORTERROR( RBA_IOSIGHBR_SERVICE_ID_SET_PERIOD,
                                      RBA_IOSIGHBR_E_PARAM_PERIOD)
    }
    else
    {
        SignalConfig_pcst = &(rba_IoSigHbr_Prv_PbConfig_pcst->SignalConfig_acst[idSignal_u16]);
        DeviceInterface_pcst = rba_IoSigHbr_Cfg_DeviceInterfaces_acpcst[SignalConfig_pcst->idxDeviceType_u8];
        retval_uo = (*DeviceInterface_pcst->SetPer_pfct)(SignalConfig_pcst->idHbrSignal_u16,
                                                         tiPeriod_u32,
                                                         isImmediate_b);
    }
    return retval_uo;
}

/***************************************************************************************
 * \brief User interface to get the powerstage status of the signal (ENabled/DISabled).
 *
 * Parameter 'signal' is equivalent to the signal name
 *
 * \param [in] idSignal_u16  Identifies for the correct routing
 * \param [in] stSignal_pu8  result pointer
 *
 * \retval E_OK      Valid signal index provided
 * \retval E_NOT_OK  Signal index out of range or module not initialized yet
 ***************************************************************************************/

Std_ReturnType rba_IoSigHbr_GetStatus(rba_IoSigHbr_idSignal_tu16 idSignal_u16, uint8 *stSignal_pu8)
{
    const rba_IoSigHbr_SignalConfig_tst *SignalConfig_pcst;
    const rba_IoSigHbr_DeviceInterface_tst *DeviceInterface_pcst;
    Std_ReturnType retval_uo = E_NOT_OK;

    if (idSignal_u16 >= RBA_IOSIGHBR_NUMMAX_SIGNALS)
    {
        RBA_IOSIGHBR_DET_REPORTERROR( RBA_IOSIGHBR_SERVICE_ID_GET_STATUS,
                                      RBA_IOSIGHBR_E_PARAM_SIGNAL)
    }
    else if (rba_IoSigHbr_Prv_PbConfig_pcst == NULL_PTR)
    {
        RBA_IOSIGHBR_DET_REPORTERROR( RBA_IOSIGHBR_SERVICE_ID_GET_STATUS,
                                      RBA_IOSIGHBR_E_NO_INIT)
    }
    else if (stSignal_pu8 == NULL_PTR)
    {
# if (RBA_IOSIGHBR_CFG_DEV_ERROR_DETECT == STD_ON)
        RBA_IOSIGHBR_DET_REPORTERROR( RBA_IOSIGHBR_SERVICE_ID_GET_STATUS,
                                      RBA_IOSIGHBR_E_PARAM_RESULTPOINTER)
# endif
    }
    else
    {
        SignalConfig_pcst = &(rba_IoSigHbr_Prv_PbConfig_pcst->SignalConfig_acst[idSignal_u16]);
        DeviceInterface_pcst = rba_IoSigHbr_Cfg_DeviceInterfaces_acpcst[SignalConfig_pcst->idxDeviceType_u8];
        retval_uo = (*DeviceInterface_pcst->GetSt_pfct)(SignalConfig_pcst->idHbrSignal_u16, stSignal_pu8);
    }
    return retval_uo;
}

# define  RBA_IOSIGHBR_STOP_SEC_CODE
# include RBA_IOSIGHBR_MEMMAP_H

# endif

