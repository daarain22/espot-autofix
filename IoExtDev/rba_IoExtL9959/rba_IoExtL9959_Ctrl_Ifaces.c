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

/*
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/
#include "rba_IoExtL9959.h"

#if (RBA_IOEXTL9959_CFG_MODULE_ACTIVE == STD_ON)

# include "rba_IoExtL9959_Prv.h"
# include "rba_IoExtL9959_Cfg_SchM.h"

/*
**********************************************************************************************************************
* Constants
**********************************************************************************************************************
*/
# define  RBA_IOEXTL9959_START_SEC_CONST_UNSPECIFIED
# include RBA_IOEXTL9959_MEMMAP_H

const rba_IoSigHbr_DeviceInterface_tst rba_IoExtL9959_HbrInterface_cst =
{
    &rba_IoExtL9959_SwitchOn,
    &rba_IoExtL9959_SwitchOff,
    &rba_IoExtL9959_SetDutyCycle,
    &rba_IoExtL9959_SetPeriod,
    &rba_IoExtL9959_GetStatus,
    &rba_IoExtL9959_GetHbrDisDirStatus
};

# define  RBA_IOEXTL9959_STOP_SEC_CONST_UNSPECIFIED
# include RBA_IOEXTL9959_MEMMAP_H

/*
**********************************************************************************************************************
* Code
**********************************************************************************************************************
*/
# define  RBA_IOEXTL9959_START_SEC_CODE
# include RBA_IOEXTL9959_MEMMAP_H
/*
 ***************************************************************************************************
 * \rba_IoExtL9959_SwitchOn
 * \brief This function is used to switch-on the H-Bridge.
 *
 * It adds the request to enable the device via the DIS line to the state machine queue.
 * It should be accessed only via HBR layer
 *
 * \param[in]       idSignal_u16    Signal identifier on the device driver layer.
 * \param[in]       stMode_u8       Mode of the caller. Possible modes:
 *                                  RBA_IOEXTL9959_MONMODE  to be used by     monitoring API
 *                                  RBA_IOEXTL9959_NORMMODE to be used by non monitoring API
 *
 * \retval E_OK     Succeed adding of request "switch-on the H-bridge" to the state machine queue.
 * \retval E_NOT_OK Failed  adding.
 ***************************************************************************************************
 */
Std_ReturnType rba_IoExtL9959_SwitchOn(rba_IoSigHbr_idSignal_tu16 idSignal_u16, uint8 stMode_u8)
{
    Std_ReturnType            retval_uo = E_NOT_OK;
    rba_IoExtL9959_States_ten state_en;
    uint8_least               idxDevice_qu8;
    uint16                    idExtLibSignal_u16;

    if (NULL_PTR == rba_IoExtL9959_Prv_PbConfig_pcst)
    {/* PbConfig struct not initialized                                                                             */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_SWITCH_ON,
                               RBA_IOEXTL9959_E_NO_INIT);
# endif
    }
    else if ( RBA_IOEXTL9959_MAXNUM_HBRSIGS <= idSignal_u16)
    {/* Wrong 1st parameter "signal ID" out of range */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_SWITCH_ON,
                               RBA_IOEXTL9959_E_1ST_PARAM);
# endif
    }
    else if ( rba_IoExtL9959_DummyDevice == rba_IoExtL9959_Prv_PbConfig_pcst->SignalTable_cpcu8[idSignal_u16])
    {/* Wrong 1st parameter "signal ID" */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_SWITCH_ON,
                               RBA_IOEXTL9959_E_1ST_PARAM);
# endif
    }
    else if (    (RBA_IOEXTL9959_NORMMODE != stMode_u8)
              && (RBA_IOEXTL9959_MONMODE  != stMode_u8))
    {/* Wrong 2nd parameter "caller mode" */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_SWITCH_ON,
                               RBA_IOEXTL9959_E_2ND_PARAM);
# endif
    }
    else
    { /* PbConfig struct initialized                                                                                */
      /* Parameter ok => Lets go!                                                                                   */
        idxDevice_qu8 = rba_IoExtL9959_Prv_PbConfig_pcst->SignalTable_cpcu8[idSignal_u16];
        state_en = rba_IoExtL9959_Device_ast[idxDevice_qu8].state_en;
        if (RBA_IOEXTL9959_NORMMODE == stMode_u8)
        {
            if (    (rba_IoExtL9959_Switch_On_e               == state_en)
                 || (rba_IoExtL9959_Switch_Off_ActDeb_e       == state_en)
                 || (rba_IoExtL9959_Switch_Off_ActDeb_Rest_e  == state_en)
                 || (rba_IoExtL9959_Switch_Off_e              == state_en)
                 || (rba_IoExtL9959_Switch_Off_OL_e           == state_en)
                 || (rba_IoExtL9959_Endisr_Req_e              == state_en)
                 || (rba_IoExtL9959_Endisr_Run_e              == state_en)
                 || (rba_IoExtL9959_Endisr_End_e              == state_en))
            {
                idExtLibSignal_u16 = rba_IoExtL9959_Prv_PbConfig_pcst->Device_cpcst[idxDevice_qu8].idExtLibSignal_cu16;
                /* Disable line change notification */
                (void)rba_IoExtLib_tstdFlg_HbrDisableChangeNotification( rba_IoExtLib_Dev_L9959,
                                                                   idExtLibSignal_u16,
                                                                   rba_IoSigHbr_stHbrEnabled_e );
                retval_uo = rba_IoExtL9959_SetQueueEntry((uint32)idxDevice_qu8, rba_IoExtL9959_QueueEntry_Switch_On_e);
                rba_IoExtL9959_StateMachine((uint32)idxDevice_qu8);
            }
        }
        if (RBA_IOEXTL9959_MONMODE == stMode_u8)
        {
            if (    (rba_IoExtL9959_Mon_Switch_Off_e == state_en)
                 || (rba_IoExtL9959_Mon_Switch_On_e  == state_en))
            {
                retval_uo = rba_IoExtL9959_SetQueueEntry((uint32)idxDevice_qu8,
                                                         rba_IoExtL9959_QueueEntry_Mon_Switch_On_e);
                rba_IoExtL9959_StateMachine((uint32)idxDevice_qu8);
            }
        }
    }
    return retval_uo;
}

/*
 ***************************************************************************************************
 * \rba_IoExtL9959_SwitchOff
 * \brief This function is used to switch-off the H-Bridge.
 *
 * It adds the request to disable the device via the DIS line to the state machine queue.
 * It should be accessed only via HBR layer
 *
 * \param[in]       idSignal_u16    Signal identifier on the device driver layer.
 * \param[in]       stMode_u8       Mode of the caller. Poissible modes:
 *                                  RBA_IOEXTL9959_MONMODE  to be used by     monitoring API
 *                                  RBA_IOEXTL9959_NORMMODE to be used by non monitoring API
 *
 * \retval E_OK     Succeed adding of request "switch-on the H-bridge" to the state machine queue.
 * \retval E_NOT_OK Failed  adding.
 ***************************************************************************************************
 */
Std_ReturnType rba_IoExtL9959_SwitchOff(rba_IoSigHbr_idSignal_tu16 idSignal_u16, uint8 stMode_u8)
{
    Std_ReturnType            retval_uo = E_NOT_OK;
    rba_IoExtL9959_States_ten state_en;
    uint8_least               idxDevice_qu8;
    uint16                    idExtLibSignal_u16;

    if (NULL_PTR == rba_IoExtL9959_Prv_PbConfig_pcst)
    {/* PbConfig struct not initialized */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_SWITCH_OFF,
                               RBA_IOEXTL9959_E_NO_INIT);
# endif
    }
    else if ( RBA_IOEXTL9959_MAXNUM_HBRSIGS <= idSignal_u16)
    {/* Wrong 1st parameter "signal ID" out of range */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_SWITCH_OFF,
                               RBA_IOEXTL9959_E_1ST_PARAM);
# endif
    }
    else if ( rba_IoExtL9959_DummyDevice == rba_IoExtL9959_Prv_PbConfig_pcst->SignalTable_cpcu8[idSignal_u16])
    {/* Wrong 1st parameter "signal ID" */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_SWITCH_OFF,
                               RBA_IOEXTL9959_E_1ST_PARAM);
# endif
    }
    else if (    (RBA_IOEXTL9959_NORMMODE != stMode_u8)
              && (RBA_IOEXTL9959_MONMODE  != stMode_u8))
    {/* Wrong 2nd parameter "caller mode" */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_SWITCH_OFF,
                               RBA_IOEXTL9959_E_2ND_PARAM);
# endif
    }
    else
    { /* PbConfig struct initialized                                                                                */
      /* Parameter ok => Lets go!                                                                                   */
        idxDevice_qu8 = rba_IoExtL9959_Prv_PbConfig_pcst->SignalTable_cpcu8[idSignal_u16];
        state_en = rba_IoExtL9959_Device_ast[idxDevice_qu8].state_en;
        if (RBA_IOEXTL9959_NORMMODE == stMode_u8)
        {
            if (    (rba_IoExtL9959_Switch_On_e               == state_en)
                 || (rba_IoExtL9959_Switch_Off_ActDeb_e       == state_en)
                 || (rba_IoExtL9959_Switch_Off_ActDeb_Rest_e  == state_en)
                 || (rba_IoExtL9959_Switch_Off_e              == state_en)
                 || (rba_IoExtL9959_Switch_Off_OL_e           == state_en)
                 || (rba_IoExtL9959_Endisr_Req_e              == state_en)
                 || (rba_IoExtL9959_Endisr_Run_e              == state_en)
                 || (rba_IoExtL9959_Endisr_End_e              == state_en))
            {
                idExtLibSignal_u16 = rba_IoExtL9959_Prv_PbConfig_pcst->Device_cpcst[idxDevice_qu8].idExtLibSignal_cu16;
                /* Disable line change notification */
                (void)rba_IoExtLib_tstdFlg_HbrDisableChangeNotification( rba_IoExtLib_Dev_L9959,
                                                                   idExtLibSignal_u16,
                                                                   rba_IoSigHbr_stHbrDisabled_e );
                retval_uo = rba_IoExtL9959_SetQueueEntry((uint32)idxDevice_qu8, rba_IoExtL9959_QueueEntry_Switch_Off_e);
                rba_IoExtL9959_StateMachine((uint32)idxDevice_qu8);
            }
        }
        if (RBA_IOEXTL9959_MONMODE == stMode_u8)
        {
            if (    (rba_IoExtL9959_Mon_Switch_Off_e == state_en)
                 || (rba_IoExtL9959_Mon_Switch_On_e  == state_en))
            {
                retval_uo = rba_IoExtL9959_SetQueueEntry((uint32)idxDevice_qu8,
                                                         rba_IoExtL9959_QueueEntry_Mon_Switch_Off_e);
                rba_IoExtL9959_StateMachine((uint32)idxDevice_qu8);
            }
        }
    }
    return retval_uo;
}

/*
 *********************************************************************************************************************
 * \rba_IoExtL9959_SetDutyCycle
 * \brief This function sets the duty cycle of the H-Bridge pwm output.
 *
 * The direction signal is set based on the signed duty cycle. The range is -100% to 100%.
 *
 * \param[in]   idSignal_u16    Signal identifier on the device driver layer.
 * \param[in]   ratDuty_s16     Requested duty cycle
 *                              0x0000 .. 0x7FFF: 0..100%  Forward direction. Current flows from HS1 to LS2
 *                              0xFFFF .. 0x8000: 0..-100% Reverse direction. Current flows from HS2 to LS1
 *
 * \retval E_OK     Successful setting of duty cycle.
 * \retval E_NOT_OK Failed setting.
 *********************************************************************************************************************
 */
Std_ReturnType rba_IoExtL9959_SetDutyCycle(rba_IoSigHbr_idSignal_tu16 idSignal_u16,
                                                               sint16 ratDuty_s16,
                                                              boolean isImmediate_b)
{
    Std_ReturnType            retval_uo         = E_NOT_OK;
    boolean                   isSetDutyNeeded_b = FALSE;
    boolean                   isPptyNeeded_b    = FALSE;
    boolean                   isSetDutyBusy_b   = FALSE;

    rba_IoExtL9959_States_ten state_en;
    sint16                    ratDutyOld_s16;
    uint16                    ratAbsDuty_u16;
    uint8_least               idxDevice_qu8;

    const rba_IoExtL9959_DeviceConfig_tst* Device_acst;

    if (NULL_PTR == rba_IoExtL9959_Prv_PbConfig_pcst)
    {/* PbConfig struct not initialized                                                                             */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_SET_DUTY_CYCLE,
                               RBA_IOEXTL9959_E_NO_INIT);
# endif
    }
    else if ( RBA_IOEXTL9959_MAXNUM_HBRSIGS <= idSignal_u16)
    {/* Wrong 1st parameter "signal ID" out of range */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_SET_DUTY_CYCLE,
                               RBA_IOEXTL9959_E_1ST_PARAM);
# endif
    }
    else if ( rba_IoExtL9959_DummyDevice == rba_IoExtL9959_Prv_PbConfig_pcst->SignalTable_cpcu8[idSignal_u16])
    {/* Wrong 1st parameter "signal ID" */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_SET_DUTY_CYCLE,
                               RBA_IOEXTL9959_E_1ST_PARAM);
# endif
    }
    else
    { /* PbConfig struct initialized                                                                                */
      /* Parameter ok => Lets go!                                                                                   */
        idxDevice_qu8 = rba_IoExtL9959_Prv_PbConfig_pcst->SignalTable_cpcu8[idSignal_u16];
        state_en = rba_IoExtL9959_Device_ast[idxDevice_qu8].state_en;

        Device_acst = rba_IoExtL9959_Prv_PbConfig_pcst->Device_cpcst;

        /* Check for propper state                                                                                  */
        if(    (rba_IoExtL9959_Switch_On_e               == state_en)
            || (rba_IoExtL9959_Switch_Off_ActDeb_e       == state_en)
            || (rba_IoExtL9959_Switch_Off_ActDeb_Rest_e  == state_en)
            || (rba_IoExtL9959_Switch_Off_e              == state_en)
            || (rba_IoExtL9959_Switch_Off_OL_e           == state_en)
            || (rba_IoExtL9959_Endisr_Req_e              == state_en)
            || (rba_IoExtL9959_Endisr_Run_e              == state_en)
            || (rba_IoExtL9959_Endisr_End_e              == state_en))
        {

            SchM_Enter_rba_IoExtL9959_GlobalVariables();
            if( FALSE == rba_IoExtL9959_Device_ast[idxDevice_qu8].SetDutyBusy_b)
            {
                rba_IoExtL9959_Device_ast[idxDevice_qu8].SetDutyBusy_b = TRUE;
                isSetDutyBusy_b = TRUE;
            }
            SchM_Exit_rba_IoExtL9959_GlobalVariables();


            /* Check the signal using the API */
            if (TRUE == isSetDutyBusy_b)
            {
                //If 8-Bit mircocontroller is used enter code SchM_Enter_rba_IoExtL9959_ReadSint16Variable();
                ratDutyOld_s16 = rba_IoExtL9959_PwmData_ast[idxDevice_qu8].ratDuty_s16;
                //If 8-Bit mircocontroller is used enter code SchM_Exit_rba_IoExtL9959_ReadSint16Variable();

                ratAbsDuty_u16 = Mfx_Abs_s16_u16(ratDuty_s16);
                /* Range conversion to match AR definition 0x8000 = 100%
                 * Instead of using Mfx_MulDiv_s16u16u16_u16(ratAbsDuty_u16, 0x8000, MFX_MAXSINT16)
                 * use simple if-clause */
                if((0x3FFFu < ratAbsDuty_u16) && (ratAbsDuty_u16 != 0x8000u))
                {
                    ratAbsDuty_u16++;
                }
                if (ratDuty_s16 != ratDutyOld_s16)
                {   /* Change of duty  */
                    isSetDutyNeeded_b = TRUE;
                    if (    ((ratDuty_s16 >= 0) && (ratDutyOld_s16 <  0))
                         || ((ratDuty_s16 <  0) && (ratDutyOld_s16 >= 0)))
                    {   /* sign change */
                        isImmediate_b = TRUE;
                        if (ratDuty_s16 >= 0)
                        {
                            /* Direction change notification */
                            (void)rba_IoExtLib_tstdFlg_HbrDirChangeNotification( rba_IoExtLib_Dev_L9959,
                                                                        Device_acst[idxDevice_qu8].idExtLibSignal_cu16,
                                                                        rba_IoSigHbr_stHbrSigDirForward_e );
                            /* Positive duty -> DIR set to 0 */
                            retval_uo =
                                   rba_IoMcuDio_Set(Device_acst[idxDevice_qu8].idDirSignal_cu16, rba_IoSigDio_stIdle_e);
                        }
                        else
                       {
                            /* Direction change notification */
                            (void)rba_IoExtLib_tstdFlg_HbrDirChangeNotification( rba_IoExtLib_Dev_L9959,
                                                                        Device_acst[idxDevice_qu8].idExtLibSignal_cu16,
                                                                        rba_IoSigHbr_stHbrSigDirReverse_e );
                           /* Negative duty -> DIR set to 1 */
                           retval_uo =
                                 rba_IoMcuDio_Set(Device_acst[idxDevice_qu8].idDirSignal_cu16, rba_IoSigDio_stActive_e);
                       }
                    }
                }
                else
                {/* no change of duty cycle needed upto now, might be overruled by immediate update */
                    retval_uo = E_OK;
                }
                if(TRUE == isImmediate_b)
                {
                    retval_uo = rba_IoMcuPwm_SetDutyCycleImmediate(Device_acst[idxDevice_qu8].idPwmSignal_cu16,
                                                                   ratAbsDuty_u16);
                    if(E_OK == retval_uo)
                    {   /* Duty updated */
                        isPptyNeeded_b = TRUE;
                    }
                    else
                    {
                        /* Duty not updated => isPptyNeeded_b = FALSE */
                    }
                }
                else if(TRUE == isSetDutyNeeded_b)
                {
                    retval_uo = rba_IoMcuPwm_SetDutyCycle(Device_acst[idxDevice_qu8].idPwmSignal_cu16, ratAbsDuty_u16);
                    if(E_OK == retval_uo)
                    {   /* Duty updated */
                        isPptyNeeded_b = TRUE;
                    }
                    else
                    {
                        /* Duty not updated => isPptyNeeded_b = FALSE */
                    }
                }
                else
                {
                    /* isPptyNeeded_b = FALSE */
                    /* no retval_uo manipulation */
                }
                if(TRUE == isPptyNeeded_b)
                {   /* duty was changed in direction and or value or immediate change requested */
                    /* Store value */
                    /* Multicore handling needed because different caller might use this API asynchronous */
                    //If 8-Bit mircocontroller is used enter code SchM_Enter_rba_IoExtL9959_WriteSint16Variable();
                    rba_IoExtL9959_PwmData_ast[idxDevice_qu8].ratDuty_s16 = ratDuty_s16;
                }
                SchM_Enter_rba_IoExtL9959_GlobalVariables();
                rba_IoExtL9959_Device_ast[idxDevice_qu8].SetDutyBusy_b = FALSE;
                SchM_Exit_rba_IoExtL9959_GlobalVariables();
            }
        }
        if(    (rba_IoExtL9959_Tstpls_Req_e        == state_en)
            || (rba_IoExtL9959_Tstpls_Fwd_Ctrl_1_e == state_en)
            || (rba_IoExtL9959_Tstpls_FW_Low_1_e   == state_en)
            || (rba_IoExtL9959_Tstpls_Rev_Ctrl_e   == state_en)
            || (rba_IoExtL9959_Tstpls_FW_Low_2_e   == state_en)
            || (rba_IoExtL9959_Tstpls_Analysis_e   == state_en))
        { /* Accept changes of duty cycle during test pulse.
             Store new duty cycle, which will be activated at the end
             Ppty is always called at the end of test pulse */
            SchM_Enter_rba_IoExtL9959_GlobalVariables();
            if (ratDuty_s16 != rba_IoExtL9959_PwmData_ast[idxDevice_qu8].ratDuty_s16)
            {
                rba_IoExtL9959_PwmData_ast[idxDevice_qu8].ratDuty_s16 = ratDuty_s16;
            }
            SchM_Exit_rba_IoExtL9959_GlobalVariables();
            retval_uo = E_OK;
        }
    }
    return retval_uo;
}
/*
 *********************************************************************************************************************
 * \rba_IoExtL9959_SetPeriod
 * \brief This function sets the period of the H-Bridge pwm output.
 *
 * \param[in]   idSignal_u16    Signal identifier on the device driver layer.
 * \param[in]   tiPeriod_u32    Requested period in us (micro seconds)
 *
 * \retval E_OK     Successful setting of period.
 * \retval E_NOT_OK Failed setting.
 *********************************************************************************************************************
 */
Std_ReturnType rba_IoExtL9959_SetPeriod(rba_IoSigHbr_idSignal_tu16 idSignal_u16,
                                                            uint32 tiPeriod_u32,
                                                           boolean isImmediate_b)
{
    Std_ReturnType            retval_uo         = E_NOT_OK;

    rba_IoExtL9959_States_ten state_en;
    sint16                    ratDuty_s16;
    uint16                    ratAbsDuty_u16;
    uint8_least               idxDevice_qu8;
    boolean                   isSetPeriodBusy_b   = FALSE;

    const rba_IoExtL9959_DeviceConfig_tst* Device_acst;

    if (NULL_PTR == rba_IoExtL9959_Prv_PbConfig_pcst)
    {/* PbConfig struct not initialized                                                                             */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_SET_PERIOD,
                               RBA_IOEXTL9959_E_NO_INIT);
# endif
    }
    else if ( RBA_IOEXTL9959_MAXNUM_HBRSIGS <= idSignal_u16)
    {/* Wrong 1st parameter "signal ID" out of range */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_SET_PERIOD,
                               RBA_IOEXTL9959_E_1ST_PARAM);
# endif
    }
    else if ( rba_IoExtL9959_DummyDevice == rba_IoExtL9959_Prv_PbConfig_pcst->SignalTable_cpcu8[idSignal_u16])
    {/* Wrong 1st parameter "signal ID" */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_SET_PERIOD,
                               RBA_IOEXTL9959_E_1ST_PARAM);
# endif
    }
    else if (0 == tiPeriod_u32)
    {/* Wrong 2nd parameter */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_SET_PERIOD,
                               RBA_IOEXTL9959_E_2ND_PARAM);
# endif
    }
    else
    { /* PbConfig struct initialized                                                                                */
      /* Parameter ok => Lets go!                                                                                   */
        idxDevice_qu8 = rba_IoExtL9959_Prv_PbConfig_pcst->SignalTable_cpcu8[idSignal_u16];
        state_en = rba_IoExtL9959_Device_ast[idxDevice_qu8].state_en;
        Device_acst = rba_IoExtL9959_Prv_PbConfig_pcst->Device_cpcst;

        if(    (rba_IoExtL9959_Switch_On_e               == state_en)
            || (rba_IoExtL9959_Switch_Off_ActDeb_e       == state_en)
            || (rba_IoExtL9959_Switch_Off_ActDeb_Rest_e  == state_en)
            || (rba_IoExtL9959_Switch_Off_e              == state_en)
            || (rba_IoExtL9959_Switch_Off_OL_e           == state_en)
            || (rba_IoExtL9959_Endisr_Req_e              == state_en)
            || (rba_IoExtL9959_Endisr_Run_e              == state_en)
            || (rba_IoExtL9959_Endisr_End_e              == state_en))
        {
            SchM_Enter_rba_IoExtL9959_GlobalVariables();
            if( FALSE == rba_IoExtL9959_Device_ast[idxDevice_qu8].SetPeriodBusy_b)
            {
                rba_IoExtL9959_Device_ast[idxDevice_qu8].SetPeriodBusy_b = TRUE;
                isSetPeriodBusy_b = TRUE;
            }
            SchM_Exit_rba_IoExtL9959_GlobalVariables();

            /* Check the signal using the API */
            if (TRUE == isSetPeriodBusy_b )
            {
                //If 8-Bit mircocontroller is used enter code SchM_Enter_rba_IoExtL9959_ReadSint16Variable();
                ratDuty_s16 = rba_IoExtL9959_PwmData_ast[idxDevice_qu8].ratDuty_s16;
                //If 8-Bit mircocontroller is used enter code SchM_Exit_rba_IoExtL9959_ReadSint16Variable();

                ratAbsDuty_u16 = Mfx_Abs_s32_u16((sint32)ratDuty_s16);
                /* Range convertion to match AR definition 0x8000 = 100%
                 * Instead of using Mfx_MulDiv_s16u16u16_u16(ratAbsDuty_u16, 0x8000, MFX_MAXSINT16)
                 * use simple if-clause */
                if((0x3FFFu < ratAbsDuty_u16) && (ratAbsDuty_u16 != 0x8000u))
                {
                    ratAbsDuty_u16++;
                }
                if(tiPeriod_u32 != rba_IoExtL9959_PwmData_ast[idxDevice_qu8].tiPeriod_u32)
                {
                  if(TRUE == isImmediate_b)
                  {
                      retval_uo = rba_IoMcuPwm_SetPeriodAndDutyImmediate(Device_acst[idxDevice_qu8].idPwmSignal_cu16,
                                                                         tiPeriod_u32,
                                                                         ratAbsDuty_u16);
                  }
                  else
                  {
                      retval_uo = rba_IoMcuPwm_SetPeriodAndDuty(Device_acst[idxDevice_qu8].idPwmSignal_cu16,
                                                                tiPeriod_u32,
                                                                ratAbsDuty_u16);
                  }
                  if(E_OK == retval_uo)
                  {
                     /*Muticore handling needed because different caller might use this API asynchronous             */
                     //If 16-Bit mircocontroller is used enter code SchM_Enter_rba_IoExtL9959_WriteUint32Variable();
                     /* update the period                                                                            */
                     rba_IoExtL9959_PwmData_ast[idxDevice_qu8].tiPeriod_u32 = tiPeriod_u32;
                  }
                }
                else
                {
                  retval_uo = E_OK;
                }

                SchM_Enter_rba_IoExtL9959_GlobalVariables();
                rba_IoExtL9959_Device_ast[idxDevice_qu8].SetPeriodBusy_b = FALSE;
                SchM_Exit_rba_IoExtL9959_GlobalVariables();
            }
        }
        if(    (rba_IoExtL9959_Tstpls_Req_e        == state_en)
            || (rba_IoExtL9959_Tstpls_Fwd_Ctrl_1_e == state_en)
            || (rba_IoExtL9959_Tstpls_FW_Low_1_e   == state_en)
            || (rba_IoExtL9959_Tstpls_Rev_Ctrl_e   == state_en)
            || (rba_IoExtL9959_Tstpls_FW_Low_2_e   == state_en)
            || (rba_IoExtL9959_Tstpls_Analysis_e   == state_en))
        { /* Accept changes of period during test pulse.
             Store new value, which will be activated at the end
             Ppty is always called at the end of test pulse */
            SchM_Enter_rba_IoExtL9959_GlobalVariables();
            if( tiPeriod_u32 != rba_IoExtL9959_PwmData_ast[idxDevice_qu8].tiPeriod_u32 )
            {
                rba_IoExtL9959_PwmData_ast[idxDevice_qu8].tiPeriod_u32 = tiPeriod_u32;
            }
            SchM_Exit_rba_IoExtL9959_GlobalVariables();
            retval_uo = E_OK;
        }
    }
    return retval_uo;
}

/*
 *********************************************************************************************************************
 * \rba_IoExtL9959_GetStatus
 * \brief This function returns state of the ABEDIS line.
 *
 * \param[in]       idSignal_u16    Signal identifier on the device driver layer.
 * \param[in,out]   stSignal_pu8    result pointer contains
 *                                  0x00 - H-Bridge switched-off
 *                                  0x01 - H-Bridge switched-on
 *
 * \retval E_OK     Result pointer   valid.
 * \retval E_NOT_OK Result pointer invalid.
 *********************************************************************************************************************
 */
Std_ReturnType rba_IoExtL9959_GetStatus(rba_IoSigHbr_idSignal_tu16 idSignal_u16, uint8 *stSignal_pu8)
{
    Std_ReturnType            retval_uo = E_NOT_OK;
    rba_IoExtL9959_States_ten state_en;
    uint8_least               idxDevice_qu8;
    uint8_least               idxDevPreComp_qu8;          // unique Precompile device idx for SPI buffer

    boolean                   isDia1MirrorValid_b;
    uint8                     regDia1_u8;

    const rba_IoExtL9959_Spi_tst* xSpi_pcst;

    if (NULL_PTR == rba_IoExtL9959_Prv_PbConfig_pcst)
    {/* PbConfig struct not initialized */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_GET_STATE,
                               RBA_IOEXTL9959_E_NO_INIT);
# endif
    }
    else if ( RBA_IOEXTL9959_MAXNUM_HBRSIGS <= idSignal_u16)
    {/* Wrong 1st parameter "signal ID" out of range */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_GET_STATE,
                               RBA_IOEXTL9959_E_1ST_PARAM);
# endif
    }
    else if ( rba_IoExtL9959_DummyDevice == rba_IoExtL9959_Prv_PbConfig_pcst->SignalTable_cpcu8[idSignal_u16])
    {/* Wrong 1st parameter "signal ID" */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_GET_STATE,
                               RBA_IOEXTL9959_E_1ST_PARAM);
# endif
    }
    else if (NULL_PTR == stSignal_pu8)
    {/* Wrong 2nd parameter */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_GET_STATE,
                               RBA_IOEXTL9959_E_2ND_PARAM);
# endif
    }
    else
    { /* PbConfig struct initialized                                                                                */
      /* Parameter ok => Lets go!                                                                                   */
        xSpi_pcst = rba_IoExtL9959_Prv_PbConfig_pcst->Spi_cpcst;
        idxDevice_qu8 = rba_IoExtL9959_Prv_PbConfig_pcst->SignalTable_cpcu8[idSignal_u16];
        idxDevPreComp_qu8 = rba_IoExtL9959_Prv_PbConfig_pcst->Device_cpcst[idxDevice_qu8].idxDevPreComp_cu8;
        state_en = rba_IoExtL9959_Device_ast[idxDevice_qu8].state_en;

        /* Device in monitoring mode extract info out of fast SPI communication                                     */
        if(    (rba_IoExtL9959_Mon_Switch_On_e  != state_en)
            && (rba_IoExtL9959_Mon_Switch_Off_e != state_en))
        {   /* Device in non-monitoring mode extract info out of normal SPI communication                           */
            /* Multicore handling needed because of asychronous read and write of SPI mirror and                    */
            /* validator in SPI callback and this API                                                               */
            SchM_Enter_rba_IoExtL9959_SpiValidation();
            isDia1MirrorValid_b = rba_IoExtL9959_SpiMirror_ast[idxDevice_qu8].isDia1MirrorValid_b;
            regDia1_u8 = rba_IoExtL9959_SpiMirror_ast[idxDevice_qu8].regDia1_u8;
            SchM_Exit_rba_IoExtL9959_SpiValidation();
            if(TRUE == isDia1MirrorValid_b)
            {
                if(Bfx_GetBit_u8u8_u8(regDia1_u8,RBA_IOEXTL9959_DIAREG1_DIS_BP))
                {
                    *stSignal_pu8 = RBA_IOSIGHBR_GETSTATE_ON;
                }
                else
                {
                    *stSignal_pu8 = RBA_IOSIGHBR_GETSTATE_OFF;
                }
                retval_uo = E_OK;
            }
        }
        else
        {
            /* No multicore handling because monitoring takes care that
             * SPI Tx request: rba_IoExtL9959_ReqUpdate
             * SPI Rx fetch  : rba_IoExtL9959_GetStatus
             * are called consitent */
            if(    (SPI_SEQ_OK ==
                    Spi_GetSequenceResult(xSpi_pcst->MonReadDiaSeq_cacst[idxDevPreComp_qu8].idSequence_cuo))
                && (    RBA_IOEXTL9959_CHECK_BYTE_VALUE
                     == (xSpi_pcst->MonReadDiaSeq_cacst[idxDevPreComp_qu8].dataRx_pauo[0] &
                             (Spi_DataType)RBA_IOEXTL9959_CHECK_BYTE_MASK)
                   )
              )
            {
                /* Extract /ABE/DIS bit */
                if(Bfx_GetBit_u16u8_u8(xSpi_pcst->MonReadDiaSeq_cacst[idxDevPreComp_qu8].dataRx_pauo[0],
                                       RBA_IOEXTL9959_DIAREG1_DIS_BP))
                {
                    *stSignal_pu8 = RBA_IOSIGHBR_GETSTATE_ON;
                }
                else
                {
                    *stSignal_pu8 = RBA_IOSIGHBR_GETSTATE_OFF;
                }
                retval_uo = E_OK;
            }
        }
    }
    return retval_uo;
}

/*
 *********************************************************************************************************************
 * \rba_IoExtL9959_GetHbrDisDirStatus
 * \brief This function returns state of the ABEDIS line.
 *
 * \param[in]       idSignal_u16        Signal identifier on the device driver layer.
 * \param[in,out]   rba_IoSigHbr_stHbrDisable_ten  result pointer contains disable state of the H-Bridge
 *                                  rba_IoSigHbr_stHbrEnabled_e
 *                                  rba_IoSigHbr_stHbrDisabled_e
 * \param[in,out]   rba_IoSigHbr_stHbrSigDir_ten   result pointer contains direction state of the H-Bridge
 *                                  rba_IoSigHbr_stHbrSigDirForward_e or
 *                                  rba_IoSigHbr_stHbrSigDirReverse_e
 *
 * \retval E_OK     Result pointer   valid.
 * \retval E_NOT_OK Result pointer invalid.
 *********************************************************************************************************************
 */
Std_ReturnType rba_IoExtL9959_GetHbrDisDirStatus(rba_IoSigHbr_idSignal_tu16     idSignal_u16,
                                                 rba_IoSigHbr_stHbrDisable_ten *stHbrDisable_pen,
                                                 rba_IoSigHbr_stHbrSigDir_ten  *stHbrDirection_pen )
{
    Std_ReturnType            retval_uo = E_NOT_OK;
    uint8_least               idxDevice_qu8;
    uint8                     regDia1_u8;
    rba_IoExtL9959_States_ten state_en;
    boolean                   isDia1MirrorValid_b;

    if (NULL_PTR == rba_IoExtL9959_Prv_PbConfig_pcst)
    {/* PbConfig struct not initialized */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_GET_STATE,
                               RBA_IOEXTL9959_E_NO_INIT);
# endif
    }
    else if ( RBA_IOEXTL9959_MAXNUM_HBRSIGS <= idSignal_u16)
    {/* Wrong 1st parameter "signal ID" out of range */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_GET_STATE,
                               RBA_IOEXTL9959_E_1ST_PARAM);
# endif
    }
    else if ( rba_IoExtL9959_DummyDevice == rba_IoExtL9959_Prv_PbConfig_pcst->SignalTable_cpcu8[idSignal_u16])
    {/* Wrong 1st parameter "signal ID" */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_GET_STATE,
                               RBA_IOEXTL9959_E_1ST_PARAM);
# endif
    }
    else if (NULL_PTR == stHbrDisable_pen)
    {/* Wrong 2nd parameter */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_GET_STATE,
                               RBA_IOEXTL9959_E_2ND_PARAM);
# endif
    }
    else if (NULL_PTR == stHbrDirection_pen)
    {/* Wrong 3rd parameter */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_GET_STATE,
                               RBA_IOEXTL9959_E_3RD_PARAM);
# endif
    }
    else
    { /* PbConfig struct initialized                                                                                */
        idxDevice_qu8 = rba_IoExtL9959_Prv_PbConfig_pcst->SignalTable_cpcu8[idSignal_u16];

        state_en = rba_IoExtL9959_Device_ast[idxDevice_qu8].state_en;

        /* Device in monitoring mode extract info out of fast SPI communication                                     */
        if(    (rba_IoExtL9959_Mon_Switch_On_e  != state_en)
            && (rba_IoExtL9959_Mon_Switch_Off_e != state_en))
        {   /* Device in non-monitoring mode extract info out of normal SPI communication                           */
            /* Multi core handling needed because of asynchronous read and write of SPI mirror and                  */
            /* validator in SPI callback and this API                                                               */
            SchM_Enter_rba_IoExtL9959_SpiValidation();
            isDia1MirrorValid_b = rba_IoExtL9959_SpiMirror_ast[idxDevice_qu8].isDia1MirrorValid_b;
            regDia1_u8 = rba_IoExtL9959_SpiMirror_ast[idxDevice_qu8].regDia1_u8;
            SchM_Exit_rba_IoExtL9959_SpiValidation();
            if(TRUE == isDia1MirrorValid_b)
            {
                //--------------------------------------------------------------------------------------Disable State
                /* Check state of device based on the \ABE /DIS line info                                           */
                if(RBA_IOEXTL9959_DIAREG1_DIS_VAL == (regDia1_u8 & RBA_IOEXTL9959_DIAREG1_DIS_MSK))
                {   /* Stage disabled by DIS or ABE => SW-Off diagnosis                                             */
                    *stHbrDisable_pen = rba_IoSigHbr_stHbrDisabled_e; // H-Bridge disabled
                }
                else
                {   /* Stage disabled by DIS or ABE => SW-Off diagnosis                                             */
                    *stHbrDisable_pen = rba_IoSigHbr_stHbrEnabled_e; // H-Bridge enabled
                }
                //------------------------------------------------------------------------------------------Direction
                if( rba_IoExtL9959_PwmData_ast[idxDevice_qu8].ratDuty_s16 >= 0 )
                {
                    *stHbrDirection_pen = rba_IoSigHbr_stHbrSigDirForward_e; // forward direction
                }
                else
                {
                    *stHbrDirection_pen = rba_IoSigHbr_stHbrSigDirReverse_e; // reverse direction
                }
                retval_uo = E_OK;
            }
        }
    }
    return retval_uo;
}

# define  RBA_IOEXTL9959_STOP_SEC_CODE
# include RBA_IOEXTL9959_MEMMAP_H

#endif

