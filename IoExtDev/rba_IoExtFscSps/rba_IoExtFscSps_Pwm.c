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
 ***********************************************************************************************************************
 * Includes
 ***********************************************************************************************************************
 */
#include "rba_IoExtFscSps_Prv.h"

#ifdef RBA_IOEXTFSCSPS_GENERAL_PWM_STD_ON

#if ( (defined RBA_IOEXTFSCSPS_ACTIVE) &&(  RBA_IOEXTFSCSPS_NUMIDX_PWM > 0 ) )

/*
 ***********************************************************************************************************************
 * local Function prototypes
 ***********************************************************************************************************************
 */
#define  RBA_IOEXTFSCSPS_START_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"

static Std_ReturnType rba_IoExtFscSps_PwmGet                       (rba_IoSigPwm_idSignal_tu16   idSignal_u16,
                                                                    rba_IoSigPwm_stSignal_tu8  * stSignal_pu8);
static Std_ReturnType rba_IoExtFscSps_PwmSetPeriodAndDuty          (rba_IoSigPwm_idSignal_tu16   idSignal_u16,
                                                                    rba_IoSigPwm_tiPeriod_tu32   tiPeriod_u32,
                                                                    rba_IoSigPwm_ratDuty_tu16    ratDuty_u16);
static Std_ReturnType rba_IoExtFscSps_PwmSetPeriodAndDutyImmediate (rba_IoSigPwm_idSignal_tu16   idSignal_u16,
                                                                    rba_IoSigPwm_tiPeriod_tu32   tiPeriod_u32,
                                                                    rba_IoSigPwm_ratDuty_tu16    ratDuty_u16);
static Std_ReturnType rba_IoExtFscSps_PwmSetDuty                   (rba_IoSigPwm_idSignal_tu16   idSignal_u16,
                                                                    rba_IoSigPwm_ratDuty_tu16    ratDuty_u16);
static Std_ReturnType rba_IoExtFscSps_PwmSetDutyImmediate          (rba_IoSigPwm_idSignal_tu16   idSignal_u16,
                                                                    rba_IoSigPwm_ratDuty_tu16    ratDuty_u16);
static Std_ReturnType rba_IoExtFscSps_PwmSwitchOff                 (rba_IoSigPwm_idSignal_tu16   idSignal_u16);
static Std_ReturnType rba_IoExtFscSps_PwmDisableNotification       (rba_IoSigPwm_idSignal_tu16   idSignal_u16);
static Std_ReturnType rba_IoExtFscSps_PwmEnableNotification        (rba_IoSigPwm_idSignal_tu16   idSignal_u16,
                                                                    Pwm_EdgeNotificationType     Notification_en);
#define  RBA_IOEXTFSCSPS_STOP_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"


#define  RBA_IOEXTFSCSPS_START_SEC_CONST_UNSPECIFIED
#include "rba_IoExtFscSps_MemMap.h"

const rba_IoSigPwm_DeviceInterface_tst rba_IoExtFscSps_PwmInterface_cst =
{
    &rba_IoExtFscSps_PwmGet,
    &rba_IoExtFscSps_PwmSetPeriodAndDuty,
    &rba_IoExtFscSps_PwmSetPeriodAndDutyImmediate,
    &rba_IoExtFscSps_PwmSetDuty,
    &rba_IoExtFscSps_PwmSetDutyImmediate,
    &rba_IoExtFscSps_PwmSwitchOff,
    &rba_IoExtFscSps_PwmEnableNotification,
    &rba_IoExtFscSps_PwmDisableNotification
};
#define  RBA_IOEXTFSCSPS_STOP_SEC_CONST_UNSPECIFIED
#include "rba_IoExtFscSps_MemMap.h"

/*
 ***********************************************************************************************************************
 * Code
 ***********************************************************************************************************************
 */

/**
 *******************************************************************************************************************
 * \brief   rba_IoExtFscSps_PwmGet - interface not supported for this device
 *
 *          There is no usage for this interface inside the device driver.
 *          Therefore the routing do lower level is not done
 *
 * \param   rba_IoSigPwm_idSignal_tu16   idSignal_u16
 * \param   rba_IoSigPwm_stSignal_tu8   *stSignal_pu8
 *
 * \return  Std_ReturnType
 *******************************************************************************************************************
 */
#define  RBA_IOEXTFSCSPS_START_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"
/* MR12 RULE 8.13 VIOLATION: interface is defined and must not be changed */
static Std_ReturnType rba_IoExtFscSps_PwmGet (rba_IoSigPwm_idSignal_tu16   idSignal_u16,
                                              rba_IoSigPwm_stSignal_tu8  * stSignal_pu8
                                             )
{
    /*------------------------------------------------------------------------------------------- */
    rba_IoExtFscSps_SetCommonError( RBA_IOEXTFSCSPS_SERVICE_ID_PWMGET,
                                    RBA_IOEXTFSCSPS_ERROR_PWMGET_POS);

    (void) idSignal_u16;
    (void) stSignal_pu8;
    return(E_NOT_OK);
}
#define  RBA_IOEXTFSCSPS_STOP_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"

/**
 ************************************************************************************************************
 * \brief   rba_IoExtFscSps_PwmSetPeriodAndDuty
 *
 * \param   rba_IoSigPwm_idSignal_tu16   idSignal_u16,
 * \param   rba_IoSigPwm_tiPeriod_tu32   tiPeriod_u32,  ( us )
 * \param   rba_IoSigPwm_ratDuty_tu16    ratDuty_u16,   ( 0..0x8000 = 0%..100% )
 *
 * \return  Std_ReturnType
 *************************************************************************************************************
 */
#define  RBA_IOEXTFSCSPS_START_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"
static Std_ReturnType rba_IoExtFscSps_PwmSetPeriodAndDuty (rba_IoSigPwm_idSignal_tu16  idSignal_u16,
                                                           rba_IoSigPwm_tiPeriod_tu32  tiPeriod_u32,
                                                           rba_IoSigPwm_ratDuty_tu16   ratDuty_u16
                                                          )
{
    const rba_IoExtFscSps_PwmFix_tst  * Pwm_pcst;
    Std_ReturnType                      staExec_en = E_NOT_OK;
    /*------------------------------------------------------------------------------------------- */

    /* Make sure we are initialized */
    if( RBA_IOEXTFSCSPS_STATE_INIEND <= rba_IoExtFscSps_State_en )
    {
        /* Make sure we get valid input parameter */
        if(    ( rba_IoExtFscSps_PbPtr_pcst->Pwm_cpcast    != NULL_PTR )
            && ( rba_IoExtFscSps_PbPtr_pcst->maxidxPwm_u16 >= idSignal_u16 )
          )
        {
            /* setup pointer to pwm control structures */
            Pwm_pcst = &rba_IoExtFscSps_PbPtr_pcst->Pwm_cpcast[idSignal_u16];

            /* Make sure the pwm index is valid for this config set */
            if( NULL_PTR != Pwm_pcst->pwmSetPeriodAndDuty_cfp )
            {
                /* update signal depending on the configured control type (MCU or later SPI) */
                staExec_en = Pwm_pcst->pwmSetPeriodAndDuty_cfp(idSignal_u16, tiPeriod_u32, ratDuty_u16);
            }
        }
    }
    /* -------------------------------------------------------------------------------------------------- */
    /* error during interface execution - set internal error bit                                          */
    /* - pwm cannot be set                                                                                */
    /* - input parameter id is not supported in this config set                                           */
    /* - input parameter id is out of range                                                               */
    /* - interface called before driver is ready                                                          */
    /* -------------------------------------------------------------------------------------------------- */
    if ( E_OK != staExec_en )
    {
        rba_IoExtFscSps_SetCommonError( RBA_IOEXTFSCSPS_SERVICE_ID_PWMSETPERIODANDDUTY,
                                        RBA_IOEXTFSCSPS_ERROR_PWMSETPD_POS);
    }

    return(staExec_en);
}
#define  RBA_IOEXTFSCSPS_STOP_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"

/**
 **********************************************************************************************************
 * \brief   rba_IoExtFscSps_PwmSetPeriodAndDutyImmediate
 *
 * \param   rba_IoSigPwm_idSignal_tu16   idSignal_u16,
 * \param   rba_IoSigPwm_tiPeriod_tu32   tiPeriod_u32,  ( us )
 * \param   rba_IoSigPwm_ratDuty_tu16    ratDuty_u16,   ( 0..0x8000 = 0%..100% )
 *
 * \return  Std_ReturnType
 ***********************************************************************************************************
 */
#define  RBA_IOEXTFSCSPS_START_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"
static Std_ReturnType rba_IoExtFscSps_PwmSetPeriodAndDutyImmediate (rba_IoSigPwm_idSignal_tu16  idSignal_u16,
                                                                    rba_IoSigPwm_tiPeriod_tu32  tiPeriod_u32,
                                                                    rba_IoSigPwm_ratDuty_tu16   ratDuty_u16
                                                                   )
{
    const rba_IoExtFscSps_PwmFix_tst  * Pwm_pcst;
    Std_ReturnType                      staExec_en = E_NOT_OK;
    /*------------------------------------------------------------------------------------------- */

    /* Make sure we are initialized */
    if( RBA_IOEXTFSCSPS_STATE_INIEND <= rba_IoExtFscSps_State_en )
    {
        /* Make sure we get valid input parameter */
        if(    ( rba_IoExtFscSps_PbPtr_pcst->Pwm_cpcast    != NULL_PTR )
            && ( rba_IoExtFscSps_PbPtr_pcst->maxidxPwm_u16 >= idSignal_u16 )
          )
        {
            /* setup pointer to pwm control structures */
            Pwm_pcst = &rba_IoExtFscSps_PbPtr_pcst->Pwm_cpcast[idSignal_u16];

            /* Make sure the pwm index is valid for this config set */
            if( NULL_PTR != Pwm_pcst->pwmSetPeriodAndDutyImmediate_cfp )
            {
                /* update signal depending on the configured control type (MCU or later SPI) */
                staExec_en = Pwm_pcst->pwmSetPeriodAndDutyImmediate_cfp(idSignal_u16, tiPeriod_u32, ratDuty_u16);
            }
        }
    }
    /* -------------------------------------------------------------------------------------------------- */
    /* error during interface execution - set internal error bit                                          */
    /* - pwm cannot be set                                                                                */
    /* - input parameter id is not supported in this config set                                           */
    /* - input parameter id is out of range                                                               */
    /* - interface called before driver is ready                                                          */
    /* -------------------------------------------------------------------------------------------------- */
    if ( E_OK != staExec_en )
    {
        rba_IoExtFscSps_SetCommonError( RBA_IOEXTFSCSPS_SERVICE_ID_PWMSETPERIODANDDUTYIMMEDIATE,
                                        RBA_IOEXTFSCSPS_ERROR_PWMSETPDI_POS);
    }

    return(staExec_en);
}
#define  RBA_IOEXTFSCSPS_STOP_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"

/**
 *******************************************************************************************************
 * \brief   rba_IoExtFscSps_PwmSetDuty
 *
 * \param   rba_IoSigPwm_idSignal_tu16   idSignal_u16,
 * \param   rba_IoSigPwm_ratDuty_tu16    ratDuty_u16,   ( 0..0x8000 = 0%..100% )
 *
 * \return  Std_ReturnType
 *******************************************************************************************************
 */
#define  RBA_IOEXTFSCSPS_START_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"
static Std_ReturnType rba_IoExtFscSps_PwmSetDuty (rba_IoSigPwm_idSignal_tu16  idSignal_u16,
                                                  rba_IoSigPwm_ratDuty_tu16   ratDuty_u16
                                                 )
{
    const rba_IoExtFscSps_PwmFix_tst  * Pwm_pcst;
    Std_ReturnType                      staExec_en = E_NOT_OK;
    /*------------------------------------------------------------------------------------------- */

    /* Make sure we are initialized */
    if( RBA_IOEXTFSCSPS_STATE_INIEND <= rba_IoExtFscSps_State_en )
    {
        /* Make sure we get valid input parameter */
        if(    ( rba_IoExtFscSps_PbPtr_pcst->Pwm_cpcast    != NULL_PTR )
            && ( rba_IoExtFscSps_PbPtr_pcst->maxidxPwm_u16 >= idSignal_u16 )
          )
        {
            /* setup pointer to pwm control structures */
            Pwm_pcst = &rba_IoExtFscSps_PbPtr_pcst->Pwm_cpcast[idSignal_u16];

            /* Make sure the pwm index is valid for this config set */
            if( NULL_PTR != Pwm_pcst->pwmSetDuty_cfp )
            {
                /* update signal depending on the configured control type (MCU or later SPI) */
                staExec_en = Pwm_pcst->pwmSetDuty_cfp(idSignal_u16, ratDuty_u16);
            }
        }
    }
    /* -------------------------------------------------------------------------------------------------- */
    /* error during interface execution - set internal error bit                                          */
    /* - pwm cannot be set                                                                                */
    /* - input parameter id is not supported in this config set                                           */
    /* - input parameter id is out of range                                                               */
    /* - interface called before driver is ready                                                          */
    /* -------------------------------------------------------------------------------------------------- */
    if ( E_OK != staExec_en )
    {
        rba_IoExtFscSps_SetCommonError( RBA_IOEXTFSCSPS_SERVICE_ID_PWMSETDUTY,
                                        RBA_IOEXTFSCSPS_ERROR_PWMSETD_POS);
    }

    return(staExec_en);
}
#define  RBA_IOEXTFSCSPS_STOP_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"

/**
 *****************************************************************************************************
 * \brief   rba_IoExtFscSps_PwmSetDutyImmediate
 *
 * \param   rba_IoSigPwm_idSignal_tu16   idSignal_u16,
 * \param   rba_IoSigPwm_ratDuty_tu16    ratDuty_u16,   ( 0..0x8000 = 0%..100% )
 *
 * \return  Std_ReturnType
 *******************************************************************************************************
 */
#define  RBA_IOEXTFSCSPS_START_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"
static Std_ReturnType rba_IoExtFscSps_PwmSetDutyImmediate (rba_IoSigPwm_idSignal_tu16  idSignal_u16,
                                                           rba_IoSigPwm_ratDuty_tu16   ratDuty_u16
                                                          )
{
    const rba_IoExtFscSps_PwmFix_tst  * Pwm_pcst;
    Std_ReturnType                      staExec_en = E_NOT_OK;
    /*------------------------------------------------------------------------------------------- */

    /* Make sure we are initialized */
    if( RBA_IOEXTFSCSPS_STATE_INIEND <= rba_IoExtFscSps_State_en )
    {
        /* Make sure we get valid input parameter */
        if(    ( rba_IoExtFscSps_PbPtr_pcst->Pwm_cpcast    != NULL_PTR )
            && ( rba_IoExtFscSps_PbPtr_pcst->maxidxPwm_u16 >= idSignal_u16 )
          )
        {
            /* setup pointer to pwm control structures */
            Pwm_pcst = &rba_IoExtFscSps_PbPtr_pcst->Pwm_cpcast[idSignal_u16];

            /* Make sure the pwm index is valid for this config set */
            if( NULL_PTR != Pwm_pcst->pwmSetDutyImmediate_cfp )
            {
                /* update signal depending on the configured control type (MCU or later SPI) */
                staExec_en = Pwm_pcst->pwmSetDutyImmediate_cfp(idSignal_u16, ratDuty_u16);
            }
        }
    }
    /* -------------------------------------------------------------------------------------------------- */
    /* error during interface execution - set internal error bit                                          */
    /* - pwm cannot be set                                                                                */
    /* - input parameter id is not supported in this config set                                           */
    /* - input parameter id is out of range                                                               */
    /* - interface called before driver is ready                                                          */
    /* -------------------------------------------------------------------------------------------------- */
    if ( E_OK != staExec_en )
    {
        rba_IoExtFscSps_SetCommonError( RBA_IOEXTFSCSPS_SERVICE_ID_PWMSETDUTYIMMEDIATE,
                                        RBA_IOEXTFSCSPS_ERROR_PWMSETDI_POS);
    }

    return(staExec_en);
}
#define  RBA_IOEXTFSCSPS_STOP_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"

/**
 *********************************************************************************************************
 * \brief   rba_IoExtFscSps_PwmSwitchOff - bring the stage in a secure state
 *                                         by set them to the idle state (no current at the output)
 *
 *          The output state of the Stage will be changed to idle state ( 0% )
 *          In case of a running testpulse the switch off will overrule the testpulse and abort them
 *          - assumtion 0% =idle
 *
 * \param   rba_IoSigPwm_idSignal_tu16   idSignal_u16,
 *
 * \return  Std_ReturnType
 **********************************************************************************************************
 */
#define  RBA_IOEXTFSCSPS_START_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"
static Std_ReturnType rba_IoExtFscSps_PwmSwitchOff (rba_IoSigPwm_idSignal_tu16 idSignal_u16)
{
    const rba_IoExtFscSps_PwmFix_tst  * Pwm_pcst;
    Std_ReturnType                      staExec_en = E_NOT_OK;
    /*------------------------------------------------------------------------------------------- */

    /* Make sure we are initialized */
    if( RBA_IOEXTFSCSPS_STATE_INIEND <= rba_IoExtFscSps_State_en )
    {
        /* Make sure we get valid input parameter */
        if(    ( rba_IoExtFscSps_PbPtr_pcst->Pwm_cpcast    != NULL_PTR )
            && ( rba_IoExtFscSps_PbPtr_pcst->maxidxPwm_u16 >= idSignal_u16 )
          )
        {
            /* setup pointer to pwm control structures */
            Pwm_pcst = &rba_IoExtFscSps_PbPtr_pcst->Pwm_cpcast[idSignal_u16];

            /* Make sure the pwm index is valid for this config set */
            if( NULL_PTR != Pwm_pcst->pwmSetDutyImmediate_cfp )
            {
                /* update signal depending on the configured control type (MCU or later SPI) */
                staExec_en = Pwm_pcst->pwmSetDutyImmediate_cfp(idSignal_u16, 0);
            }
        }
    }
    /* -------------------------------------------------------------------------------------------------- */
    /* error during interface execution - set internal error bit                                          */
    /* - pwm cannot be set                                                                                */
    /* - input parameter id is not supported in this config set                                           */
    /* - input parameter id is out of range                                                               */
    /* - interface called before driver is ready                                                          */
    /* -------------------------------------------------------------------------------------------------- */
    if ( E_OK != staExec_en )
    {
        rba_IoExtFscSps_SetCommonError( RBA_IOEXTFSCSPS_SERVICE_ID_PWMSWITCHOFF,
                                        RBA_IOEXTFSCSPS_ERROR_PWMSWITCHOFF_POS);
    }

    return(staExec_en);
}
#define  RBA_IOEXTFSCSPS_STOP_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"

/**
 *******************************************************************************************************************
 * \brief   rba_IoExtFscSps_PwmDisableNotification - disable edge notification for the user
 *
 *          For the FscSps the falling edge is always the transition from
 *          PWM_HIGH->PWM_LOW  == Stage switched on -> stage switched off.
 *
 *          RBA_IOEXTFSCSPS_RISING_EDGE    = 0 (PWM_RISING_EDGE)
 *          RBA_IOEXTFSCSPS_FALLING_EDGE   = 1 (PWM_FALLING_EDGE)
 *          RBA_IOEXTFSCSPS_BOTH_EDGES     = 2 (PWM_BOTH_EDGES)
 *          RBA_IOEXTFSCSPS_NO_NOTIFACTION = 0xFF
 *
 * \param   rba_IoSigPwm_idSignal_tu16   idSignal_u16,
 *
 * \return  Std_ReturnType
 *******************************************************************************************************************
 */
#define  RBA_IOEXTFSCSPS_START_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"
static Std_ReturnType rba_IoExtFscSps_PwmDisableNotification (rba_IoSigPwm_idSignal_tu16  idSignal_u16)
{
    const rba_IoExtFscSps_PwmFix_tst  * Pwm_pcst;
    Std_ReturnType                      staExec_en = E_NOT_OK;
    /*------------------------------------------------------------------------------------------- */

    /* Make sure we are initialized */
    if( RBA_IOEXTFSCSPS_STATE_INIEND <= rba_IoExtFscSps_State_en )
    {
        /* Make sure we get valid input parameter */
        if(    ( rba_IoExtFscSps_PbPtr_pcst->Pwm_cpcast    != NULL_PTR )
            && ( rba_IoExtFscSps_PbPtr_pcst->maxidxPwm_u16 >= idSignal_u16 )
          )
        {
            /* setup pointer to pwm control structures */
            Pwm_pcst = &rba_IoExtFscSps_PbPtr_pcst->Pwm_cpcast[idSignal_u16];

            /* Make sure the pwm index is valid for this config set */
            if( NULL_PTR != Pwm_pcst->pwmDisableNotification_cfp )
            {
                /* update signal depending on the configured control type (MCU or later SPI) */
                staExec_en = Pwm_pcst->pwmDisableNotification_cfp(idSignal_u16);
            }
        }
    }
    /* -------------------------------------------------------------------------------------------------- */
    /* error during interface execution - set internal error bit                                          */
    /* - pwm cannot be set                                                                                */
    /* - input parameter id is not supported in this config set                                           */
    /* - input parameter id is out of range                                                               */
    /* - interface called before driver is ready                                                          */
    /* -------------------------------------------------------------------------------------------------- */
    if ( E_OK != staExec_en )
    {
        rba_IoExtFscSps_SetCommonError( RBA_IOEXTFSCSPS_SERVICE_ID_PWMDISABLENOTIFICATION,
                                        RBA_IOEXTFSCSPS_ERROR_PWMDIS_POS);
    }

    return(staExec_en);
}
#define  RBA_IOEXTFSCSPS_STOP_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"

/**
 *******************************************************************************************************
 * \brief   rba_IoExtFscSps_PwmEnableNotification - disable edge notification for the user
 *
 *          For the FscSps the falling edge is always the transition from
 *          PWM_HIGH->PWM_LOW  == Stage switched on -> stage switched off.
 *
 *          RBA_IOEXTFSCSPS_RISING_EDGE    = 0 (PWM_RISING_EDGE)   --> Pwm_Types.h (Pwm_EdgeNotificationType)
 *          RBA_IOEXTFSCSPS_FALLING_EDGE   = 1 (PWM_FALLING_EDGE)
 *          RBA_IOEXTFSCSPS_BOTH_EDGES     = 2 (PWM_BOTH_EDGES)
 *          RBA_IOEXTFSCSPS_NO_NOTIFACTION = 0xFF
 *
 * \param   rba_IoSigPwm_idSignal_tu16   idSignal_u16,
 * \param   uint16                       Notification_en,  --> Pwm_EdgeNotificationType
 *
 * \return  Std_ReturnType
 *******************************************************************************************************
 */
#define  RBA_IOEXTFSCSPS_START_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"
static Std_ReturnType rba_IoExtFscSps_PwmEnableNotification (rba_IoSigPwm_idSignal_tu16  idSignal_u16,
                                                             Pwm_EdgeNotificationType    Notification_en
                                                            )
{
    const rba_IoExtFscSps_PwmFix_tst  * Pwm_pcst;
    Std_ReturnType                      staExec_en = E_NOT_OK;
    /*------------------------------------------------------------------------------------------- */

    /* Make sure we are initialized */
    if( RBA_IOEXTFSCSPS_STATE_INIEND <= rba_IoExtFscSps_State_en )
    {
        /* Make sure we get valid input parameter */
        if(    ( rba_IoExtFscSps_PbPtr_pcst->Pwm_cpcast    != NULL_PTR )
            && ( rba_IoExtFscSps_PbPtr_pcst->maxidxPwm_u16 >= idSignal_u16 )
          )
        {
            /* setup pointer to pwm control structures */
            Pwm_pcst = &rba_IoExtFscSps_PbPtr_pcst->Pwm_cpcast[idSignal_u16];

            /* Make sure the pwm index is valid for this config set */
            if( NULL_PTR != Pwm_pcst->pwmEnableNotification_cfp )
            {
                /* update signal depending on the configured control type (MCU or later SPI) */
                staExec_en = Pwm_pcst->pwmEnableNotification_cfp(idSignal_u16, Notification_en);
            }
        }
    }
    /* -------------------------------------------------------------------------------------------------- */
    /* error during interface execution - set internal error bit                                          */
    /* - pwm cannot be set                                                                                */
    /* - input parameter id is not supported in this config set                                           */
    /* - input parameter id is out of range                                                               */
    /* - interface called before driver is ready                                                          */
    /* -------------------------------------------------------------------------------------------------- */
    if ( E_OK != staExec_en )
    {
        rba_IoExtFscSps_SetCommonError( RBA_IOEXTFSCSPS_SERVICE_ID_PWMENABLENOTIFICATION,
                                        RBA_IOEXTFSCSPS_ERROR_PWMENA_POS);
    }

    return(staExec_en);
}

#define  RBA_IOEXTFSCSPS_STOP_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"

//#if ( (defined RBA_IOEXTFSCSPS_ACTIVE) &&(  RBA_IOEXTFSCSPS_NUMIDX_PWM > 0 ) )
#else

#define  RBA_IOEXTFSCSPS_START_SEC_CONST_UNSPECIFIED
#include "rba_IoExtFscSps_MemMap.h"
const rba_IoSigPwm_DeviceInterface_tst rba_IoExtFscSps_PwmInterface_cst =
{
    NULL_PTR,
    NULL_PTR,
    NULL_PTR,
    NULL_PTR,
    NULL_PTR,
    NULL_PTR,
    NULL_PTR,
    NULL_PTR,
};
#define  RBA_IOEXTFSCSPS_STOP_SEC_CONST_UNSPECIFIED
#include "rba_IoExtFscSps_MemMap.h"

//#if ( (defined RBA_IOEXTFSCSPS_ACTIVE) &&(  RBA_IOEXTFSCSPS_NUMIDX_PWM > 0 ) )
#endif

//#ifdef RBA_IOEXTFSCSPS_GENERAL_PWM_STD_ON
#endif
