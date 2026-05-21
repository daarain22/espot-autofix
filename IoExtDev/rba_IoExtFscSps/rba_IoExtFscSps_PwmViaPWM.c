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

#if ( (defined RBA_IOEXTFSCSPS_ACTIVE) && (RBA_IOEXTFSCSPS_NUMIDX_PWM > 0 ) )
/*
 ***********************************************************************************************************************
 * local Function prototypes
 ***********************************************************************************************************************
 */

/*
 ***********************************************************************************************************************
 * Code
 ***********************************************************************************************************************
 */

/**
 ************************************************************************************************************
 * \brief   rba_IoExtFscSps_PwmSetPeriodAndDuty_ViaPWM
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
Std_ReturnType rba_IoExtFscSps_PwmSetPeriodAndDuty_ViaPWM (rba_IoSigPwm_idSignal_tu16  idSignal_u16,
                                                           rba_IoSigPwm_tiPeriod_tu32  tiPeriod_u32,
                                                           rba_IoSigPwm_ratDuty_tu16   ratDuty_u16
                                                          )
{
    const rba_IoExtFscSps_PwmFix_tst * const Pwm_pcst = &rba_IoExtFscSps_PbPtr_pcst->Pwm_cpcast[idSignal_u16];

    return( rba_IoMcuPwm_SetPeriodAndDuty(Pwm_pcst->idMcuPwm_cu16, tiPeriod_u32, ratDuty_u16) );
}
#define  RBA_IOEXTFSCSPS_STOP_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"

/**
 **********************************************************************************************************
 * \brief   rba_IoExtFscSps_PwmSetPeriodAndDutyImmediate_ViaPWM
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
Std_ReturnType rba_IoExtFscSps_PwmSetPeriodAndDutyImmediate_ViaPWM (rba_IoSigPwm_idSignal_tu16  idSignal_u16,
                                                                    rba_IoSigPwm_tiPeriod_tu32  tiPeriod_u32,
                                                                    rba_IoSigPwm_ratDuty_tu16   ratDuty_u16
                                                                   )
{
    const rba_IoExtFscSps_PwmFix_tst * const Pwm_pcst = &rba_IoExtFscSps_PbPtr_pcst->Pwm_cpcast[idSignal_u16];

    return( rba_IoMcuPwm_SetPeriodAndDutyImmediate(Pwm_pcst->idMcuPwm_cu16, tiPeriod_u32, ratDuty_u16) );
}
#define  RBA_IOEXTFSCSPS_STOP_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"

/**
 *******************************************************************************************************
 * \brief   rba_IoExtFscSps_PwmSetDuty_ViaPWM
 *
 * \param   rba_IoSigPwm_idSignal_tu16   idSignal_u16,
 * \param   rba_IoSigPwm_ratDuty_tu16    ratDuty_u16,   ( 0..0x8000 = 0%..100% )
 *
 * \return  Std_ReturnType
 *******************************************************************************************************
 */
#define  RBA_IOEXTFSCSPS_START_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"
Std_ReturnType rba_IoExtFscSps_PwmSetDuty_ViaPWM (rba_IoSigPwm_idSignal_tu16  idSignal_u16,
                                                                    rba_IoSigPwm_ratDuty_tu16   ratDuty_u16
                                                                   )
{
    const rba_IoExtFscSps_PwmFix_tst * const Pwm_pcst = &rba_IoExtFscSps_PbPtr_pcst->Pwm_cpcast[idSignal_u16];

    return( rba_IoMcuPwm_SetDutyCycle(Pwm_pcst->idMcuPwm_cu16,  ratDuty_u16) );
}
#define  RBA_IOEXTFSCSPS_STOP_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"

/**
 *****************************************************************************************************
 * \brief   rba_IoExtFscSps_PwmSetDutyImmediate_ViaPWM
 *
 * \param   rba_IoSigPwm_idSignal_tu16   idSignal_u16,
 * \param   rba_IoSigPwm_ratDuty_tu16    ratDuty_u16,   ( 0..0x8000 = 0%..100% )
 *
 * \return  Std_ReturnType
 *******************************************************************************************************
 */
#define  RBA_IOEXTFSCSPS_START_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"
Std_ReturnType rba_IoExtFscSps_PwmSetDutyImmediate_ViaPWM (rba_IoSigPwm_idSignal_tu16  idSignal_u16,
                                                                    rba_IoSigPwm_ratDuty_tu16   ratDuty_u16
                                                                   )
{
    const rba_IoExtFscSps_PwmFix_tst * const Pwm_pcst = &rba_IoExtFscSps_PbPtr_pcst->Pwm_cpcast[idSignal_u16];

    return( rba_IoMcuPwm_SetDutyCycleImmediate(Pwm_pcst->idMcuPwm_cu16,  ratDuty_u16) );
}
#define  RBA_IOEXTFSCSPS_STOP_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"

/**
 *******************************************************************************************************************
 * \brief   rba_IoExtFscSps_PwmDisableNotification_ViaPWM - disable edge notification for the user
 *
 *          For the FscSps the falling edge is always the transition from
 *          PWM_HIGH->PWM_LOW  == Stage switched on -> stage switched off.
 *
 * \param   rba_IoSigPwm_idSignal_tu16   idSignal_u16,
 *
 * \return  Std_ReturnType
 *******************************************************************************************************************
 */
#define  RBA_IOEXTFSCSPS_START_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"
Std_ReturnType rba_IoExtFscSps_PwmDisableNotification_ViaPWM (rba_IoSigPwm_idSignal_tu16    idSignal_u16)
{
    const rba_IoExtFscSps_PwmFix_tst * const Pwm_pcst = &rba_IoExtFscSps_PbPtr_pcst->Pwm_cpcast[idSignal_u16];

    return( rba_IoMcuPwm_DisableNotification(Pwm_pcst->idMcuPwm_cu16) );
}
#define  RBA_IOEXTFSCSPS_STOP_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"

/**
 *******************************************************************************************************
 * \brief   rba_IoExtFscSps_PwmEnableNotification_ViaPWM - disable edge notification for the user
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
Std_ReturnType rba_IoExtFscSps_PwmEnableNotification_ViaPWM (rba_IoSigPwm_idSignal_tu16  idSignal_u16,
                                                             Pwm_EdgeNotificationType    Notification_en
                                                            )
{
    const rba_IoExtFscSps_PwmFix_tst * const Pwm_pcst = &rba_IoExtFscSps_PbPtr_pcst->Pwm_cpcast[idSignal_u16];

    return( rba_IoMcuPwm_EnableNotification(Pwm_pcst->idMcuPwm_cu16,  Notification_en) );
}
#define  RBA_IOEXTFSCSPS_STOP_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"


//#if ( (defined RBA_IOEXTFSCSPS_ACTIVE) && ( RBA_IOEXTFSCSPS_NUMIDX_PWM > 0 ) )
#endif

//#ifdef RBA_IOEXTFSCSPS_GENERAL_PWM_STD_ON
#endif
