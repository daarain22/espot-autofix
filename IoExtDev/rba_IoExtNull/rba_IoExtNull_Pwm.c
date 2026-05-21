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

//---------------------------------------------------------------------------------------------------------------------
//! \rba_comp rba_IoExtNull_Pwm
//! \ingroup  rba_IoExtNull
//! \brief    Implementation of PWM API
//! @{
//---------------------------------------------------------------------------------------------------------------------

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoExtNull_Pwm.h"

#if (RBA_IOEXTNULL_CFG_MODULE_ACTIVE == STD_ON)

//---------------------------------------------------------------------------------------------------------------------
// Function prototypes
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTNULL_START_SEC_CODE
#include RBA_IOEXTNULL_MEMMAP_H

#if (RBA_IOEXTNULL_CFG_PWM_API == STD_ON)
static Std_ReturnType rba_IoExtNull_PwmGetOutPutState(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                      uint8 *stSignal_pu8);
static Std_ReturnType rba_IoExtNull_PwmSetPeriodAndDuty(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                        rba_IoSigPwm_tiPeriod_tu32 tiPeriod_u32,
                                                        rba_IoSigPwm_ratDuty_tu16 ratDuty_u16);
static Std_ReturnType rba_IoExtNull_PwmSetPeriodAndDutyImmediate(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                                 rba_IoSigPwm_tiPeriod_tu32 tiPeriod_u32,
                                                                 rba_IoSigPwm_ratDuty_tu16 ratDuty_u16);
static Std_ReturnType rba_IoExtNull_PwmSetDutyCycle(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                    rba_IoSigPwm_ratDuty_tu16 ratDuty_u16);
static Std_ReturnType rba_IoExtNull_PwmSetDutyCycleImmediate(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                             rba_IoSigPwm_ratDuty_tu16 ratDuty_u16);
static Std_ReturnType rba_IoExtNull_PwmSwitchOff(rba_IoSigPwm_idSignal_tu16 idSignal_u16);
static Std_ReturnType rba_IoExtNull_PwmEnableNotification(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                          Pwm_EdgeNotificationType Notification_en);
static Std_ReturnType rba_IoExtNull_PwmDisableNotification(rba_IoSigPwm_idSignal_tu16 idSignal_u16);
#endif

#define  RBA_IOEXTNULL_STOP_SEC_CODE
#include RBA_IOEXTNULL_MEMMAP_H

//---------------------------------------------------------------------------------------------------------------------
// Constants
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTNULL_START_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTNULL_MEMMAP_H

#if (RBA_IOEXTNULL_CFG_PWM_API == STD_ON)
//! \brief Structure contains the set of function pointers for the PWM API.
//! These function pointers must be used by foreign modules (e.g. rba_IoSigPwm).
const rba_IoSigPwm_DeviceInterface_tst rba_IoExtNull_PwmInterface_cst =
{
    &rba_IoExtNull_PwmGetOutPutState,
    &rba_IoExtNull_PwmSetPeriodAndDuty,
    &rba_IoExtNull_PwmSetPeriodAndDutyImmediate,
    &rba_IoExtNull_PwmSetDutyCycle,
    &rba_IoExtNull_PwmSetDutyCycleImmediate,
    &rba_IoExtNull_PwmSwitchOff,
    &rba_IoExtNull_PwmEnableNotification,
    &rba_IoExtNull_PwmDisableNotification
};
#endif

#define  RBA_IOEXTNULL_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTNULL_MEMMAP_H

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTNULL_START_SEC_CODE
#include RBA_IOEXTNULL_MEMMAP_H

#if (RBA_IOEXTNULL_CFG_PWM_API == STD_ON)
/*!
 * \brief This function emulates the GetOutPutState function of the PWM API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u16  Identifies the PWM signal
 * \param [out] *stSignal_pu8 Pointer to the variable which receives the output state (always STD_LOW)
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_PwmGetOutPutState(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                      uint8 *stSignal_pu8)
{
    if ( stSignal_pu8 == NULL_PTR )
    {
         // Do not access NULL_PTR's. By definition rba_IoExtNull still returns E_OK.
    }
    else
    {
        *stSignal_pu8 = STD_LOW;        // Parameter unused
    }
    (void) idSignal_u16;            // Parameter unused
    return E_OK;
}

/*!
 * \brief This function emulates the SetPeriodAndDuty function of the PWM API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u16  Identifies the PWM signal
 * \param [in]  tiPeriod_u32  Desired period value
 * \param [in]  ratDuty_u16   Desired duty cycle value
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_PwmSetPeriodAndDuty(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                        rba_IoSigPwm_tiPeriod_tu32 tiPeriod_u32,
                                                        rba_IoSigPwm_ratDuty_tu16 ratDuty_u16)
{
    (void) idSignal_u16;     // Parameter unused
    (void) tiPeriod_u32;     // Parameter unused
    (void) ratDuty_u16;      // Parameter unused
    // Do exactly nothing
    return E_OK;
}

/*!
 * \brief This function emulates the SetPeriodAndDutyImmediate function of the PWM API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u16  Identifies the PWM signal
 * \param [in]  tiPeriod_u32  Desired period value
 * \param [in]  ratDuty_u16   Desired duty cycle value
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_PwmSetPeriodAndDutyImmediate(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                                 rba_IoSigPwm_tiPeriod_tu32 tiPeriod_u32,
                                                                 rba_IoSigPwm_ratDuty_tu16 ratDuty_u16)
{
    (void) idSignal_u16;     // Parameter unused
    (void) tiPeriod_u32;     // Parameter unused
    (void) ratDuty_u16;      // Parameter unused
    // Do exactly nothing
    return E_OK;
}

/*!
 * \brief This function emulates the SetPeriodAndDuty function of the PWM API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u16  Identifies the PWM signal
 * \param [in]  ratDuty_u16   Desired duty cycle value
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_PwmSetDutyCycle(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                    rba_IoSigPwm_ratDuty_tu16  ratDuty_u16)
{
    (void) idSignal_u16;     // Parameter unused
    (void) ratDuty_u16;      // Parameter unused
    // Do exactly nothing
    return E_OK;
}

/*!
 * \brief This function emulates the SetPeriodAndDutyImmediate function of the PWM API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u16  Identifies the PWM signal
 * \param [in]  ratDuty_u16   Desired duty cycle value
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_PwmSetDutyCycleImmediate(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                             rba_IoSigPwm_ratDuty_tu16  ratDuty_u16)
{
    (void) idSignal_u16;     // Parameter unused
    (void) ratDuty_u16;      // Parameter unused
    // Do exactly nothing
    return E_OK;
}

/*!
 * \brief This function emulates the SwitchOff function of the PWM API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u16  Identifies the PWM signal
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_PwmSwitchOff(rba_IoSigPwm_idSignal_tu16 idSignal_u16)
{
    (void) idSignal_u16;     // Parameter unused
    // Do exactly nothing
    return E_OK;
}

/*!
 * \brief This function emulates the EnableNotification function of the PWM API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u16       Identifies the PWM signal
 * \param [in]  Notification_en    Desired notification type
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_PwmEnableNotification(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                          Pwm_EdgeNotificationType Notification_en)
{
    (void) idSignal_u16;     // Parameter unused
    (void) Notification_en;  // Parameter unused
    // Do exactly nothing
    return E_OK;
}

/*!
 * \brief This function emulates the DisableNotification function of the PWM API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u16  Identifies the PWM signal
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_PwmDisableNotification(rba_IoSigPwm_idSignal_tu16 idSignal_u16)
{
    (void) idSignal_u16;     // Parameter unused
    // Do exactly nothing
    return E_OK;
}

#endif

#define  RBA_IOEXTNULL_STOP_SEC_CODE
#include RBA_IOEXTNULL_MEMMAP_H

#endif

//! @}
