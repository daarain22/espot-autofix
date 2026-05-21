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

#include "rba_IoExtCj950_Prv.h"
#if (RBA_IOEXTCJ950_CFG_MODULE_ACTIVE == STD_ON)
#if (RBA_IOEXTCJ950_CFG_PWM_API == STD_ON)

//---------------------------------------------------------------------------------------------------------------------
// Function prototypes
//---------------------------------------------------------------------------------------------------------------------
#define  RBA_IOEXTCJ950_START_SEC_CODE
#include RBA_IOEXTCJ950_MEMMAP_H

static Std_ReturnType rba_IoExtCj950_GetOutPutState(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                     rba_IoSigPwm_stSignal_tu8 *stSignal_pu8);

static Std_ReturnType rba_IoExtCj950_SetPeriodAndDuty(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                       rba_IoSigPwm_tiPeriod_tu32 tiPeriod_u32,
                                                        rba_IoSigPwm_ratDuty_tu16 ratDuty_u16);

static Std_ReturnType rba_IoExtCj950_SetPeriodAndDutyImmediate(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                                rba_IoSigPwm_tiPeriod_tu32 tiPeriod_u32,
                                                                rba_IoSigPwm_ratDuty_tu16 ratDuty_u16);

static Std_ReturnType rba_IoExtCj950_PwmSwitchOff(rba_IoSigPwm_idSignal_tu16 idSignal_u16);

static Std_ReturnType rba_IoExtCj950_SetDutyCycle(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                   rba_IoSigPwm_ratDuty_tu16 ratDuty_u16);

static Std_ReturnType rba_IoExtCj950_SetDutyCycleImmediate(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                            rba_IoSigPwm_ratDuty_tu16 ratDuty_u16);

static Std_ReturnType rba_IoExtCj950_EnableNotification (rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                   Pwm_EdgeNotificationType Notification_en);

static Std_ReturnType rba_IoExtCj950_DisableNotification (rba_IoSigPwm_idSignal_tu16 idSignal_u16);

#define  RBA_IOEXTCJ950_STOP_SEC_CODE
#include RBA_IOEXTCJ950_MEMMAP_H

#define  RBA_IOEXTCJ950_START_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTCJ950_MEMMAP_H

const rba_IoSigPwm_DeviceInterface_tst rba_IoExtCj950_PwmInterface_cst =
{
    &rba_IoExtCj950_GetOutPutState,
    &rba_IoExtCj950_SetPeriodAndDuty,
    &rba_IoExtCj950_SetPeriodAndDutyImmediate,
    &rba_IoExtCj950_SetDutyCycle,
    &rba_IoExtCj950_SetDutyCycleImmediate,
    &rba_IoExtCj950_PwmSwitchOff,
    &rba_IoExtCj950_EnableNotification,
    &rba_IoExtCj950_DisableNotification

};

#define  RBA_IOEXTCJ950_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTCJ950_MEMMAP_H

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTCJ950_START_SEC_CODE
#include RBA_IOEXTCJ950_MEMMAP_H
/**
 ******************************************************************************************************************
 *    rba_IoExtCj950_GetOutPutState
 *
 *    Function does nothing. always returns E_NOT_OK to caller .
 *
 *    Parameters :
 *    rba_IoSigPwm_idSignal_tu16 idxSignal_u16 : Signal Idx as defined in rba_IoExtCj950_Cfg.h
 *    rba_IoSigPwm_stSignal_tu8 *stSignal_pu8  : pointer to store the state of power stage
 *
 *    Return Value : Std_ReturnType : E_NOT_OK
 *
 *
 *******************************************************************************************************************
 */
static Std_ReturnType rba_IoExtCj950_GetOutPutState(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                     rba_IoSigPwm_stSignal_tu8 *stSignal_pu8)
{
    (void)idSignal_u16;
    *stSignal_pu8 = STD_LOW; // Parameter unused
    return E_NOT_OK;

}
/**
 * *****************************************************************************************************************
 * rba_IoExtCj950_SetPeriodAndDuty
 *
 *The function is used to the set the Period and DutyCycle of the Signal Specified
 *
 * @param idxSignal_u16     : Signal Id as defined in rba_IoExtCj950_cfg.h
 * @param tiPeriod_u32      : Period
 * @param dutyCycle_u16     : Duty Cycle 0 - 0% and 0x8000 - 100%
 * @ Return Value : Std_ReturnType
 *                  E_OK : SUCCESS
 *                  E_NOT_OK : Failure
 *
* *****************************************************************************************************************
 **/
static Std_ReturnType rba_IoExtCj950_SetPeriodAndDuty(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                               rba_IoSigPwm_tiPeriod_tu32 tiPeriod_u32,
                                               rba_IoSigPwm_ratDuty_tu16 ratDuty_u16)
{
    rba_IoSigPwm_idSignal_tu16 xIdxMcuPwmSignal_u16;
    /* Index of power stage in Global structure */
    uint8 xIdxPwrStage_u8;
    /* Power stage number */
    uint8 xPwrStgNumber_u8;
    uint8 xChipNumber_u8;
    Std_ReturnType retValue_uo = E_NOT_OK;

#if (RBA_IOEXTCJ950_MAXPWM_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO)
    /* check whether driver is initialized */
    if(NULL_PTR != rba_IoExtCj950_Prv_PbConfig_pcst )
    {
        if((idSignal_u16 >= RBA_IOEXTCJ950_MAXDIO_SIGNALS) &&
           (idSignal_u16 < (RBA_IOEXTCJ950_MAXDIO_SIGNALS + RBA_IOEXTCJ950_MAXPWM_SIGNALS)))
        {
            // Get the power stage index of the requested power stage
            xPwrStgNumber_u8 = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[idSignal_u16].pwrStgNum_u8;
            /*Check for upperlayer is called with signal which is configured on another post build but not on current
                working post build*/
            if(xPwrStgNumber_u8!=RBA_IOEXTCJ950_NOT_VALID_POWERSTAGE)
            {
                /* Get the Mcu Pwm Signal ID corresponding to the mcu pwm*/
                xIdxMcuPwmSignal_u16 = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[idSignal_u16].idSignal_u16;
                /* Update the Global variables, If test pulse is running new time period and duty cycle will be updated
                  after the test pulse */
                rba_IoExtCj950_Prv_PbConfig_pcst->Pwm_past[(idSignal_u16 - RBA_IOEXTCJ950_MAXDIO_SIGNALS)].tiPeriod_tu32
                                                                                                         = tiPeriod_u32;
                rba_IoExtCj950_Prv_PbConfig_pcst->Pwm_past[(idSignal_u16 - RBA_IOEXTCJ950_MAXDIO_SIGNALS)].ratDuty_tu16
                                                                                                          = ratDuty_u16;
                xChipNumber_u8   = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[idSignal_u16].chipNum_u8;
                /*Decrement the chip and power stage number by one to access the correct signal structure */
                xPwrStgNumber_u8--;
                xChipNumber_u8 --;

                /* Check If test pulse is running for the requested power stage */
#if (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON)
                xIdxPwrStage_u8 = ((xChipNumber_u8 * RBA_IOEXTCJ950_NUMPWRSTG)+ xPwrStgNumber_u8);
                if ((rba_IoExtCj950_Prv_DiagStage_ast[xIdxPwrStage_u8].xStageFlags_u8 &
                                                     RBA_IOEXTCJ950_STAGEFLAG_RUN)!= RBA_IOEXTCJ950_STAGEFLAG_RUN)
#else
    (void)xIdxPwrStage_u8;
    (void)xChipNumber_u8;
#endif
                {
                    /* Set the requested period and duty */
                    retValue_uo = rba_IoMcuPwm_SetPeriodAndDuty(xIdxMcuPwmSignal_u16,tiPeriod_u32,ratDuty_u16);
                    if(retValue_uo == E_OK)
                    {
                        /* Set Duty period changed flag */
                        rba_IoExtCj950_Prv_PbConfig_pcst->
                            Pwm_past[(idSignal_u16 - RBA_IOEXTCJ950_MAXDIO_SIGNALS)].isDutyPeriodChanged_b = TRUE;
                    }
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
                    else
                    {
                        (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                             RBA_IOEXTCJ950_INSTANCE_ID,
                                             RBA_IOEXTCJ950_SERVICE_ID_PWM_SET_PERIOD_DUTY,
                                             RBA_IOEXTCJ950_E_PWM_SET_PRD_DTY );
                    }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON ) */
                }
#if (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON)
                // Test pulse are running
                else
                {
                    retValue_uo = E_OK;
                    (void)xIdxMcuPwmSignal_u16;
                }
#endif
            }/*Check for upperlayer is called with signal which is configured on another post build but not on current
             working post build*/
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
            else
            {
                (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                     RBA_IOEXTCJ950_INSTANCE_ID,
                                     RBA_IOEXTCJ950_SERVICE_ID_PWM_SET_PERIOD_DUTY,
                                     RBA_IOEXTCJ950_E_SIGNALS_NOT_CONFIGURED_IN_CURRENT_POSTBUILD );
            }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON ) */
        }
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
        else
        {
            (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                 RBA_IOEXTCJ950_INSTANCE_ID,
                                 RBA_IOEXTCJ950_SERVICE_ID_PWM_SET_PERIOD_DUTY,
                                 RBA_IOEXTCJ950_E_SIG_OUT_OF_RANGE );
        }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON ) */
    }
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
    else
    {
        (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                             RBA_IOEXTCJ950_INSTANCE_ID,
                             RBA_IOEXTCJ950_SERVICE_ID_PWM_SET_PERIOD_DUTY,
                             RBA_IOEXTCJ950_E_NO_INIT );
    }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON ) */
#else /* else part of #if ( RBA_IOEXTCJ950_MAXPWM_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO) */
    (void)idSignal_u16;
    (void)tiPeriod_u32;
    (void)ratDuty_u16;
    (void)xIdxMcuPwmSignal_u16;
    (void)xIdxPwrStage_u8;
    (void)xPwrStgNumber_u8;
    (void)xChipNumber_u8;
#endif /* end of #if ( RBA_IOEXTCJ950_MAXPWM_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO) */
    return retValue_uo;
}
/**
* *****************************************************************************************************************
 * rba_IoExtCj950_SetPeriodAndDutyImmediate
 *
 *The function is used to the set the Period and DutyCycle of the Signal Specified incoherently
 *
 * @param idxSignal_u16     : Signal Id as defined in rba_IoExtCj950_cfg.h
 * @param tiPeriod_u32      : Period
 * @param dutyCycle_u16     : Duty Cycle 0 - 0% and 0x8000 - 100%
 * @ Return Value : Std_ReturnType
 *                  E_OK : Requested duty and period are set
 *                  E_NOT_OK : Requested duty and period are not set  (Failed due .. wrong pwm index etc)
 *
* *****************************************************************************************************************
 **/
static Std_ReturnType rba_IoExtCj950_SetPeriodAndDutyImmediate(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                               rba_IoSigPwm_tiPeriod_tu32 tiPeriod_u32,
                                                               rba_IoSigPwm_ratDuty_tu16 ratDuty_u16)
{
    rba_IoSigPwm_idSignal_tu16 xIdxMcuPwmSignal_u16;
    /* To get  Index of power stage in Global structure */
    uint8 xIdxPwrStage_u8;
    /* Power stage number */
    uint8 xPwrStgNumber_u8;
    uint8 xChipNumber_u8;
    Std_ReturnType retValue_uo = E_NOT_OK;
#if (RBA_IOEXTCJ950_MAXPWM_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO)
    /* check whether driver is initialized */
    if(NULL_PTR != rba_IoExtCj950_Prv_PbConfig_pcst )
    {
        // Check for valid Pwm signal
        if((idSignal_u16 >= RBA_IOEXTCJ950_MAXDIO_SIGNALS) &&
           (idSignal_u16 < (RBA_IOEXTCJ950_MAXDIO_SIGNALS + RBA_IOEXTCJ950_MAXPWM_SIGNALS)))
        {
            xPwrStgNumber_u8 = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[idSignal_u16].pwrStgNum_u8;

            /*Check for upperlayer is called with signal which is configured on another post build but not on current
                working post build*/
            if(xPwrStgNumber_u8!=RBA_IOEXTCJ950_NOT_VALID_POWERSTAGE)
            {
                /* Get the Signal ID corresponding to the mcu pwm*/
                xIdxMcuPwmSignal_u16 = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[idSignal_u16].idSignal_u16;
                xChipNumber_u8   = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[idSignal_u16].chipNum_u8;
                /* Update the Global variables, If test pulse is running new time period and duty cycle will be updated
                  after the test pulse */
                rba_IoExtCj950_Prv_PbConfig_pcst->Pwm_past[(idSignal_u16 - RBA_IOEXTCJ950_MAXDIO_SIGNALS)].
                                                                                           tiPeriod_tu32 =tiPeriod_u32;
                rba_IoExtCj950_Prv_PbConfig_pcst->Pwm_past[(idSignal_u16 - RBA_IOEXTCJ950_MAXDIO_SIGNALS)].
                                                                                           ratDuty_tu16  =ratDuty_u16;
                xPwrStgNumber_u8 --;
                xChipNumber_u8 --;
                // Check If test puse is running for the requested signal
#if (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON)
                xIdxPwrStage_u8 = ((xChipNumber_u8 * RBA_IOEXTCJ950_NUMPWRSTG)+ xPwrStgNumber_u8);
                if ((rba_IoExtCj950_Prv_DiagStage_ast[xIdxPwrStage_u8].xStageFlags_u8 &
                                                     RBA_IOEXTCJ950_STAGEFLAG_RUN)!= RBA_IOEXTCJ950_STAGEFLAG_RUN)
#endif
                {
                   // set the new period and duty immediately
                    retValue_uo = rba_IoMcuPwm_SetPeriodAndDutyImmediate(xIdxMcuPwmSignal_u16,tiPeriod_u32,ratDuty_u16);
                    if(retValue_uo == E_OK)
                    {
                        /* Set Duty period changed flag */
                        rba_IoExtCj950_Prv_PbConfig_pcst->
                            Pwm_past[(idSignal_u16 - RBA_IOEXTCJ950_MAXDIO_SIGNALS)].isDutyPeriodChanged_b = TRUE;
                    }
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
                    else
                    {
                        (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                             RBA_IOEXTCJ950_INSTANCE_ID,
                                             RBA_IOEXTCJ950_SERVICE_ID_PWM_SET_PERIOD_DUTY_IMD,
                                             RBA_IOEXTCJ950_E_MCU_PWM_SET_DUTY_IMD );
                    }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON ) */
                }
                //Test pulse is running
#if (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON)
                else
                {
                    retValue_uo = E_OK;
                    (void)xIdxMcuPwmSignal_u16;
                }
#endif
            }
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
            else
           {
                (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                      RBA_IOEXTCJ950_INSTANCE_ID,
                                      RBA_IOEXTCJ950_SERVICE_ID_PWM_SET_PERIOD_DUTY_IMD,
                                      RBA_IOEXTCJ950_E_SIGNALS_NOT_CONFIGURED_IN_CURRENT_POSTBUILD );
           }
#endif
        }
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
        else
        {
            (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                 RBA_IOEXTCJ950_INSTANCE_ID,
                                 RBA_IOEXTCJ950_SERVICE_ID_PWM_SET_PERIOD_DUTY_IMD,
                                 RBA_IOEXTCJ950_E_SIG_OUT_OF_RANGE );
        }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON ) */
    }
    // Driver not initialized
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
    else /* else of if(NULL_PTR != rba_IoExtCj950_Prv_PbConfig_pcst ) */
    {
        (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                             RBA_IOEXTCJ950_INSTANCE_ID,
                             RBA_IOEXTCJ950_SERVICE_ID_PWM_SET_PERIOD_DUTY_IMD,
                             RBA_IOEXTCJ950_E_NO_INIT );
    }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON ) */
#else /* else part of #if ( RBA_IOEXTCJ950_MAXPWM_SIGNALS > 0) */
    (void)idSignal_u16;
    (void)tiPeriod_u32;
    (void)ratDuty_u16;
    (void)xIdxMcuPwmSignal_u16;
    (void)xIdxPwrStage_u8;
    (void)xPwrStgNumber_u8;
    (void)xChipNumber_u8;
#endif /* end of #if ( RBA_IOEXTCJ950_MAXPWM_SIGNALS > 0) */
    return retValue_uo;
}

/**
* *****************************************************************************************************************
 * rba_IoExtCj950_SetDutyCycle
 *
 * Interface function to set the DutyCycle of the Signal Specified.
 *
 * @param idxSignal_u16   : Id of the Signal as defined in rba_IoExtCj950_Cfg.h
 * @param dutyCycle_u16   : DutyCycle to be set 0-0% and 0x8000-100%
 * @ Return Value : Std_ReturnType
 *                  E_OK : requested duty cycle is set to pwm signal
 *                  E_NOT_OK : Requested duty is not set  (Failed due .. wrong pwm index etc)
* *****************************************************************************************************************
*/
static Std_ReturnType rba_IoExtCj950_SetDutyCycle(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                  rba_IoSigPwm_ratDuty_tu16 ratDuty_u16)
{
    rba_IoSigPwm_idSignal_tu16 xIdxMcuPwmSignal_u16;
    /* Index of power stage in Global structure */
    uint8 xIdxPwrStage_u8;
    /* Power stage number */
    uint8 xPwrStgNumber_u8;
    uint8 xChipNumber_u8;
    Std_ReturnType retValue_uo = E_NOT_OK;
#if (RBA_IOEXTCJ950_MAXPWM_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO)
    /* check whether driver is initialized */
    if(NULL_PTR != rba_IoExtCj950_Prv_PbConfig_pcst )
    {
        // Check for valid Pwm signal
        if((idSignal_u16 >= RBA_IOEXTCJ950_MAXDIO_SIGNALS) &&
           (idSignal_u16 < (RBA_IOEXTCJ950_MAXDIO_SIGNALS + RBA_IOEXTCJ950_MAXPWM_SIGNALS)))
        {
            // Get the power stage number
            xPwrStgNumber_u8 = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[idSignal_u16].pwrStgNum_u8;
            if(xPwrStgNumber_u8!=RBA_IOEXTCJ950_NOT_VALID_POWERSTAGE)
            {
                /* Get the Signal ID corresponding to the mcu pwm*/
                xIdxMcuPwmSignal_u16 = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[idSignal_u16].idSignal_u16;
                xChipNumber_u8   = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[idSignal_u16].chipNum_u8;
                /* Update the Global variables, If test pulse is running new time period and duty cycle will be updated
                after the test pulse */
                rba_IoExtCj950_Prv_PbConfig_pcst->Pwm_past[(idSignal_u16 - RBA_IOEXTCJ950_MAXDIO_SIGNALS)].ratDuty_tu16  =
                                                                                                        ratDuty_u16;
                xPwrStgNumber_u8 --;
                xChipNumber_u8 --;
                // Check if test pulse is running for the signal
#if (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON)
                xIdxPwrStage_u8 = ((xChipNumber_u8 * RBA_IOEXTCJ950_NUMPWRSTG)+ xPwrStgNumber_u8);
                if ((rba_IoExtCj950_Prv_DiagStage_ast[xIdxPwrStage_u8].xStageFlags_u8 &
                                                     RBA_IOEXTCJ950_STAGEFLAG_RUN)!= RBA_IOEXTCJ950_STAGEFLAG_RUN)
#endif
                {
                    /* Update SIGNAL dutycycle using specific subfunction  */
                    retValue_uo = rba_IoMcuPwm_SetDutyCycle(xIdxMcuPwmSignal_u16,ratDuty_u16);
                    if(retValue_uo == E_OK)
                    {
                        /* Set Duty period changed flag */
                        rba_IoExtCj950_Prv_PbConfig_pcst->
                            Pwm_past[(idSignal_u16 - RBA_IOEXTCJ950_MAXDIO_SIGNALS)].isDutyPeriodChanged_b = TRUE;
                    }
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
                    else
                    {
                        (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                             RBA_IOEXTCJ950_INSTANCE_ID,
                                             RBA_IOEXTCJ950_SERVICE_ID_PWM_SET_DUTY,
                                             RBA_IOEXTCJ950_E_MCU_PWM_SET_DUTY );
                    }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON ) */
                }
#if (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON)
                else
                {
                    retValue_uo = E_OK;
                    (void)xIdxMcuPwmSignal_u16;
                    (void)ratDuty_u16;
                }
#endif
            }
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
            else
            {
                (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                     RBA_IOEXTCJ950_INSTANCE_ID,
                                     RBA_IOEXTCJ950_SERVICE_ID_PWM_SET_DUTY,
                                     RBA_IOEXTCJ950_E_SIGNALS_NOT_CONFIGURED_IN_CURRENT_POSTBUILD );
            }
#endif
        }
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
        else
        {
            (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                 RBA_IOEXTCJ950_INSTANCE_ID,
                                 RBA_IOEXTCJ950_SERVICE_ID_PWM_SET_DUTY,
                                 RBA_IOEXTCJ950_E_SIG_OUT_OF_RANGE );
        }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON ) */
    }
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
    else /* else part of if(NULL_PTR != rba_IoExtCj950_Prv_PbConfig_pcst ) */
    {
        (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                             RBA_IOEXTCJ950_INSTANCE_ID,
                             RBA_IOEXTCJ950_SERVICE_ID_PWM_SET_DUTY,
                             RBA_IOEXTCJ950_E_NO_INIT );
    }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON ) */
#else /* else part of #if ( RBA_IOEXTCJ950_MAXPWM_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO) */
    (void)idSignal_u16;
    (void)ratDuty_u16;
    (void)xIdxMcuPwmSignal_u16;
    (void)xIdxPwrStage_u8;
    (void)xChipNumber_u8;
#endif /* end of #if ( RBA_IOEXTCJ950_MAXPWM_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO) */
    return retValue_uo;

}
/**
 * *****************************************************************************************************************
 * rba_IoExtCj950_SetDutyCycleImmediate
 *
 * Interface function to set the DutyCycle of the Signal Specified incoherently
 *
 * @param idxSignal_u16   : Id of the Signal as defined in rba_IoExtCj950_Cfg.h
 * @param dutyCycle_u16   : DutyCycle to be set 0-0% and 0x8000-100%
 * @return Std_ReturnType
 *                  E_OK : requested duty cycle is set to pwm signal
 *                  E_NOT_OK : Requested duty is not set  (Failed due .. wrong pwm index etc)
 * *****************************************************************************************************************
*/

static Std_ReturnType rba_IoExtCj950_SetDutyCycleImmediate(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                            rba_IoSigPwm_ratDuty_tu16 ratDuty_u16)
{
    rba_IoSigPwm_idSignal_tu16 xIdxMcuPwmSignal_u16;
    uint8 xIdxPwrStage_u8;
    /* Power stage number */
    uint8 xPwrStgNumber_u8;
    uint8 xChipNumber_u8;
    Std_ReturnType retValue_uo = E_NOT_OK;
#if (RBA_IOEXTCJ950_MAXPWM_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO)
    /* check whether driver is initialized */
    if(NULL_PTR != rba_IoExtCj950_Prv_PbConfig_pcst )
    {
        if((idSignal_u16 >= RBA_IOEXTCJ950_MAXDIO_SIGNALS) &&
           (idSignal_u16 < (RBA_IOEXTCJ950_MAXDIO_SIGNALS + RBA_IOEXTCJ950_MAXPWM_SIGNALS)))
        {
            // Get the power stage number
            xPwrStgNumber_u8 = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[idSignal_u16].pwrStgNum_u8;
            /* Get the power stage array index */
            if(xPwrStgNumber_u8!=RBA_IOEXTCJ950_NOT_VALID_POWERSTAGE)
            {
                /* Get the Signal ID corresponding to the mcu pwm*/
                xIdxMcuPwmSignal_u16 = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[idSignal_u16].idSignal_u16;
                xChipNumber_u8   = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[idSignal_u16].chipNum_u8;
                /* Update the Global variables, If test pulse is running new time period and duty cycle will be updated
                   after the test pulse */
                rba_IoExtCj950_Prv_PbConfig_pcst->Pwm_past[(idSignal_u16 - RBA_IOEXTCJ950_MAXDIO_SIGNALS)].ratDuty_tu16
                                                                                     =  ratDuty_u16;
                xPwrStgNumber_u8 --;
                xChipNumber_u8 --;
#if (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON)
                xIdxPwrStage_u8 = ((xChipNumber_u8 * RBA_IOEXTCJ950_NUMPWRSTG)+ xPwrStgNumber_u8);
                if ((rba_IoExtCj950_Prv_DiagStage_ast[xIdxPwrStage_u8].xStageFlags_u8 &
                                                     RBA_IOEXTCJ950_STAGEFLAG_RUN)!= RBA_IOEXTCJ950_STAGEFLAG_RUN)
#endif
                {
                    /* Update SIGNAL dutycycle using specific subfunction  */
                    retValue_uo = rba_IoMcuPwm_SetDutyCycleImmediate(xIdxMcuPwmSignal_u16,ratDuty_u16);
                    if(retValue_uo == E_OK)
                    {
                        /* Set Duty period changed flag */
                        rba_IoExtCj950_Prv_PbConfig_pcst->
                            Pwm_past[(idSignal_u16 - RBA_IOEXTCJ950_MAXDIO_SIGNALS)].isDutyPeriodChanged_b = TRUE;
                    }
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
                    else
                    {
                        (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                             RBA_IOEXTCJ950_INSTANCE_ID,
                                             RBA_IOEXTCJ950_SERVICE_ID_PWM_SET_DUTY_IMD,
                                             RBA_IOEXTCJ950_E_MCU_PWM_SET_DUTY_IMD );
                    }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON ) */
                }
#if (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON)
                else
                {
                    retValue_uo = E_OK;
                    (void)xIdxMcuPwmSignal_u16;
                    (void)ratDuty_u16;
                }
#endif
            }
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
            else
            {
                (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                       RBA_IOEXTCJ950_INSTANCE_ID,
                                       RBA_IOEXTCJ950_SERVICE_ID_PWM_SET_DUTY_IMD,
                                       RBA_IOEXTCJ950_E_SIGNALS_NOT_CONFIGURED_IN_CURRENT_POSTBUILD );
            }
#endif
        }
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
        else
        {
            (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                 RBA_IOEXTCJ950_INSTANCE_ID,
                                 RBA_IOEXTCJ950_SERVICE_ID_PWM_SET_DUTY_IMD,
                                 RBA_IOEXTCJ950_E_SIG_OUT_OF_RANGE );
        }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON ) */
    }
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
    else
    {
        (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                             RBA_IOEXTCJ950_INSTANCE_ID,
                             RBA_IOEXTCJ950_SERVICE_ID_PWM_SET_DUTY_IMD,
                             RBA_IOEXTCJ950_E_NO_INIT );
    }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON ) */
#else /* else part of #if ( RBA_IOEXTCJ950_MAXPWM_SIGNALS > 0) */
    (void)idSignal_u16;
    (void)ratDuty_u16;
    (void)xIdxMcuPwmSignal_u16;
    (void)xIdxPwrStage_u8;
    (void)xChipNumber_u8;
    (void)xPwrStgNumber_u8;
#endif /* end of #if ( RBA_IOEXTCJ950_MAXPWM_SIGNALS > 0) */
    return retValue_uo;
}
/**
* *****************************************************************************************************************
 *
 * rba_IoExtCj950_PwmSwitchOff
 *
 * Function to set the Signal to it's Idle state. Since all the Powerstages in IoExtCj950 are low side stages,
 * PWM_HIGH is the Idle state.
 *
 * @param idxSignal_u16 : Id of the Signal
 * @ Return Value : Std_ReturnType
 *                  E_OK : switch OFF of requested signal is successful
 *                  E_NOT_OK : switch OFF of requested signal is failed
* *****************************************************************************************************************
 **/
static Std_ReturnType rba_IoExtCj950_PwmSwitchOff(rba_IoSigPwm_idSignal_tu16 idSignal_u16)
{
    rba_IoSigPwm_idSignal_tu16 xIdxMcuPwmSignal_u16;
    uint8 xPwrStgNumber_u8;
    uint8 xIdxPwrStage_u8;
    uint8 xChipNumber_u8;
    Std_ReturnType retValue_uo = E_NOT_OK;
#if (RBA_IOEXTCJ950_MAXPWM_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO)
    /* check whether driver is initialized */
    if(NULL_PTR != rba_IoExtCj950_Prv_PbConfig_pcst )
    {
        // Check for valid Pwm signal
        if((idSignal_u16 >= RBA_IOEXTCJ950_MAXDIO_SIGNALS) &&
           (idSignal_u16 < (RBA_IOEXTCJ950_MAXDIO_SIGNALS + RBA_IOEXTCJ950_MAXPWM_SIGNALS)))
        {
            // Get the power stage number
            xPwrStgNumber_u8 = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[idSignal_u16].pwrStgNum_u8;
            if(xPwrStgNumber_u8!=RBA_IOEXTCJ950_NOT_VALID_POWERSTAGE)
            {
                /* Get the Signal ID corresponding to the mcu pwm*/
                xIdxMcuPwmSignal_u16 = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[idSignal_u16].idSignal_u16;
                xChipNumber_u8   = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[idSignal_u16].chipNum_u8;
                // Update the duty cycle ratio
                if (rba_IoExtCj950_Prv_PbConfig_pcst->
                    SignalConfig_pcast[idSignal_u16].xPolarity_u8 == RBA_IOEXTCJ950_PWM_HIGH)
                {
                    rba_IoExtCj950_Prv_PbConfig_pcst->Pwm_past[(idSignal_u16 - RBA_IOEXTCJ950_MAXDIO_SIGNALS)].ratDuty_tu16
                                                                                          = RBA_IOEXTCJ950_PWM_ZEROPERC_DUTY;
                }
                else
                {
                    rba_IoExtCj950_Prv_PbConfig_pcst->Pwm_past[(idSignal_u16 - RBA_IOEXTCJ950_MAXDIO_SIGNALS)].ratDuty_tu16
                                                                                       = RBA_IOEXTCJ950_PWM_HUNDREDPERC_DUTY;
                }
                xPwrStgNumber_u8 --;
                xChipNumber_u8 --;
#if (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON)
                xIdxPwrStage_u8 = ((xChipNumber_u8 * RBA_IOEXTCJ950_NUMPWRSTG)+ xPwrStgNumber_u8);
                if ((rba_IoExtCj950_Prv_DiagStage_ast[xIdxPwrStage_u8].xStageFlags_u8 &
                                                     RBA_IOEXTCJ950_STAGEFLAG_RUN)!= RBA_IOEXTCJ950_STAGEFLAG_RUN)
#endif
                {
                    retValue_uo = rba_IoMcuPwm_SwitchOff(xIdxMcuPwmSignal_u16);
                    if(retValue_uo == E_OK)
                    {
                        /* Set Duty period changed flag */
                        rba_IoExtCj950_Prv_PbConfig_pcst->
                            Pwm_past[(idSignal_u16 - RBA_IOEXTCJ950_MAXDIO_SIGNALS)].isDutyPeriodChanged_b = TRUE;
                    }
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
                    else
                    {
                        (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                             RBA_IOEXTCJ950_INSTANCE_ID,
                                             RBA_IOEXTCJ950_SERVICE_ID_PWM_SWITCH_OFF,
                                             RBA_IOEXTCJ950_E_MCU_PWM_SWITCH_OFF );
                    }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON ) */
                }
                //Test pulse is running, power stage will be switched OFF after the test pulse
#if (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON)
                else
                {
                    retValue_uo = E_OK;
                    (void)xIdxMcuPwmSignal_u16;
                }
#endif
            }
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
            else
            {
                (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                     RBA_IOEXTCJ950_INSTANCE_ID,
                                     RBA_IOEXTCJ950_SERVICE_ID_PWM_SWITCH_OFF,
                                     RBA_IOEXTCJ950_E_SIGNALS_NOT_CONFIGURED_IN_CURRENT_POSTBUILD );
            }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON ) */
        }
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
        else
        {
            (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                 RBA_IOEXTCJ950_INSTANCE_ID,
                                 RBA_IOEXTCJ950_SERVICE_ID_PWM_SWITCH_OFF,
                                 RBA_IOEXTCJ950_E_SIG_OUT_OF_RANGE );
        }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON ) */
    }
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
    else /* else condition if(NULL_PTR != rba_IoExtCj950_Prv_PbConfig_pcst ) */
    {
        (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                             RBA_IOEXTCJ950_INSTANCE_ID,
                             RBA_IOEXTCJ950_SERVICE_ID_PWM_SWITCH_OFF,
                             RBA_IOEXTCJ950_E_NO_INIT );
    }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON ) */
#else /* else part of #if ( RBA_IOEXTCJ950_MAXPWM_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO) */
    (void)idSignal_u16;
    (void)xIdxMcuPwmSignal_u16;
    (void)xPwrStgNumber_u8;
    (void)xIdxPwrStage_u8;
    (void)xChipNumber_u8;
#endif /* end of #if ( RBA_IOEXTCJ950_MAXPWM_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO) */
    return retValue_uo;
}
/**
 ******************************************************************************************************************
 *    rba_IoExtCj950_EnableNotification
 *
 *    This Interface function is used to enable the IoMcuNotification for the requested PWM signal
 *
 *    Parameters :
 *    rba_IoSigPwm_idSignal_tu16 idSignal_u16 : Signal Idx as defined in rba_IoExtCj950_Cfg.h
 *    Pwm_EdgeNotificationType Notification_en  :
 *    PWM_RISING_EDGE :IoMcuNotification is set for rising edge of the PWM signal
 *    PWM_FALLING_EDGE:IoMcuNotification is set for falling edge of the PWM signal
 *    PWM_BOTH_EDGES  :IoMcuNotification is set for both edge of the PWM signal
 *
 *    Return Value : Std_ReturnType  E_OK : IoMcuNotification is set to requested pwm signal
 *                  E_NOT_OK : IoMcuNotification is not set to requested pwm signal
 *
 *
 *******************************************************************************************************************
 */
static Std_ReturnType rba_IoExtCj950_EnableNotification (rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                         Pwm_EdgeNotificationType Notification_en)
{
    rba_IoSigPwm_idSignal_tu16 xIdxMcuPwmSignal_u16;
    uint8 xPwrStgNumber_u8=0u;
    Std_ReturnType retValue_uo = E_NOT_OK;
#if (RBA_IOEXTCJ950_MAXPWM_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO)
    /* check whether driver is initialized */
    if(NULL_PTR != rba_IoExtCj950_Prv_PbConfig_pcst )
    {
        // Check for valid Pwm signal
        if((idSignal_u16 >= RBA_IOEXTCJ950_MAXDIO_SIGNALS) &&
           (idSignal_u16 < (RBA_IOEXTCJ950_MAXDIO_SIGNALS + RBA_IOEXTCJ950_MAXPWM_SIGNALS)))
        {   /* Get the power stage number*/
            xPwrStgNumber_u8 = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[idSignal_u16].pwrStgNum_u8;
            if(xPwrStgNumber_u8!=RBA_IOEXTCJ950_NOT_VALID_POWERSTAGE)
            {
                /* Get the Signal ID corresponding to the mcu pwm*/
                xIdxMcuPwmSignal_u16 = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[idSignal_u16].idSignal_u16;
                /*------------------------------------------------------------------------------------------- */
                /* check if notifaction still enabled */
                if ((Notification_en== PWM_RISING_EDGE) ||
                     (Notification_en== PWM_FALLING_EDGE)||
                     ( Notification_en==PWM_BOTH_EDGES)
                   )
                {
                    /* call McuPwm to enable edge notification - always to both eges because we need them in case of slow PWM */
                    retValue_uo = rba_IoMcuPwm_EnableNotification( xIdxMcuPwmSignal_u16, Notification_en);
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
                    if(E_NOT_OK == retValue_uo)
                    {
                        (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                             RBA_IOEXTCJ950_INSTANCE_ID,
                                             RBA_IOEXTCJ950_SERVICE_ID_PWM_ENA_NOTIFY,
                                             RBA_IOEXTCJ950_E_MCU_PWM_ENABLE_NOTIFY );
                    }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON ) */
                }
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
                else
                {
                    (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                         RBA_IOEXTCJ950_INSTANCE_ID,
                                         RBA_IOEXTCJ950_SERVICE_ID_PWM_ENA_NOTIFY,
                                         RBA_IOEXTCJ950_E_ILLEGAL_NOTIFICATION );
                }

#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON ) */
            }
#if( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
            else
            {
                (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                     RBA_IOEXTCJ950_INSTANCE_ID,
                                     RBA_IOEXTCJ950_SERVICE_ID_PWM_ENA_NOTIFY,
                                     RBA_IOEXTCJ950_E_SIGNALS_NOT_CONFIGURED_IN_CURRENT_POSTBUILD );
            }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON ) */
        }
#if( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
        else
        {
            (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                 RBA_IOEXTCJ950_INSTANCE_ID,
                                 RBA_IOEXTCJ950_SERVICE_ID_PWM_ENA_NOTIFY,
                                 RBA_IOEXTCJ950_E_SIG_OUT_OF_RANGE );
        }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON ) */
    }
#if( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
    else
    {
        (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                             RBA_IOEXTCJ950_INSTANCE_ID,
                             RBA_IOEXTCJ950_SERVICE_ID_PWM_ENA_NOTIFY,
                             RBA_IOEXTCJ950_E_NO_INIT );
    }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON ) */
#else /* else part of #if ( RBA_IOEXTCJ950_MAXPWM_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO) */
    (void)idSignal_u16;
    (void)xIdxMcuPwmSignal_u16;
    (void)xPwrStgNumber_u8;
    (void)Notification_en;
#endif /* end of #if ( RBA_IOEXTCJ950_MAXPWM_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO) */
   return (retValue_uo);
}
/**
 ******************************************************************************************************************
 *    rba_IoExtCj950_DisableNotification
 *
 *    This Interface function is used to Disable the IoMcuNotification for the requested PWM signal
 *
 *    Parameters :
 *    rba_IoSigPwm_idSignal_tu16 idSignal_u16 : Signal Idx as defined in rba_IoExtCj950_Cfg.h
 *
 *    Return Value : Std_ReturnType  E_OK : IoMcuNotification is disabled for requested pwm signal
 *                  E_NOT_OK : IoMcuNotification is not disabled for requested pwm signal
 *
 *
 *******************************************************************************************************************
 */
static Std_ReturnType rba_IoExtCj950_DisableNotification (rba_IoSigPwm_idSignal_tu16 idSignal_u16)
{
    rba_IoSigPwm_idSignal_tu16 xIdxMcuPwmSignal_u16;
    uint8 xPwrStgNumber_u8;
    Std_ReturnType retValue_uo = E_NOT_OK;
#if (RBA_IOEXTCJ950_MAXPWM_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO)
    // Get the power stage number
    /* check whether driver is initialized */
    if(NULL_PTR != rba_IoExtCj950_Prv_PbConfig_pcst )
    {
        // Check for valid Pwm signal
        if((idSignal_u16 >= RBA_IOEXTCJ950_MAXDIO_SIGNALS) &&
           (idSignal_u16 < (RBA_IOEXTCJ950_MAXDIO_SIGNALS + RBA_IOEXTCJ950_MAXPWM_SIGNALS)))
        {
            xPwrStgNumber_u8 = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[idSignal_u16].pwrStgNum_u8;
            if(xPwrStgNumber_u8!=RBA_IOEXTCJ950_NOT_VALID_POWERSTAGE)
            {
                /* Get the Signal ID corresponding to the mcu pwm*/
                xIdxMcuPwmSignal_u16 = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[idSignal_u16].idSignal_u16;
                /* call McuPwm to enablee edge notification - always to both eges because we need them in case of slow PWM */
                retValue_uo = rba_IoMcuPwm_DisableNotification( xIdxMcuPwmSignal_u16);
#if( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
                if(E_NOT_OK == retValue_uo)
                {
                    (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                         RBA_IOEXTCJ950_INSTANCE_ID,
                                         RBA_IOEXTCJ950_SERVICE_ID_PWM_DI_NOTIFY,
                                         RBA_IOEXTCJ950_E_MCU_PWM_DISABLE_NOTIFY );
                }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON ) */
            }
#if( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
            else
            {
                (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                     RBA_IOEXTCJ950_INSTANCE_ID,
                                     RBA_IOEXTCJ950_SERVICE_ID_PWM_DI_NOTIFY,
                                     RBA_IOEXTCJ950_E_SIGNALS_NOT_CONFIGURED_IN_CURRENT_POSTBUILD );
            }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON ) */
        }
#if( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
        else
        {
            (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                 RBA_IOEXTCJ950_INSTANCE_ID,
                                 RBA_IOEXTCJ950_SERVICE_ID_PWM_DI_NOTIFY,
                                 RBA_IOEXTCJ950_E_SIG_OUT_OF_RANGE );
        }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON ) */
    }
#if( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
    else
    {
        (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                             RBA_IOEXTCJ950_INSTANCE_ID,
                             RBA_IOEXTCJ950_SERVICE_ID_PWM_DI_NOTIFY,
                             RBA_IOEXTCJ950_E_NO_INIT );
    }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON ) */
#else /* else part of #if ( RBA_IOEXTCJ950_MAXPWM_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO) */
    (void)idSignal_u16;
    (void)xIdxMcuPwmSignal_u16;
    (void)xPwrStgNumber_u8;
#endif /* end of #if ( RBA_IOEXTCJ950_MAXPWM_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO) */
   return (retValue_uo);
}

#define  RBA_IOEXTCJ950_STOP_SEC_CODE
#include RBA_IOEXTCJ950_MEMMAP_H

#endif /* end of =if (RBA_IOEXTCJ950_CFG_PWM_API == STD_ON)*/
#endif /* end of #if (RBA_IOEXTCJ950_CFG_MODULE_ACTIVE == STD_ON) */

