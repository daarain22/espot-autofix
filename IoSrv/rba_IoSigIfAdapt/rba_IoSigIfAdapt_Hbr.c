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
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/

#include "rba_IoSigIfAdapt.h"
#include "rba_IoSigIfAdapt_Cfg_Hbr.h"

#if (RBA_IOSIGIFADAPT_CFG_HBR_ACTIVE == STD_ON)

#include "rba_IoSigHbr.h"
#if (!defined(RBA_IOSIGHBR_AR_RELEASE_MAJOR_VERSION) ||                                                               \
             (RBA_IOSIGHBR_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGIFADAPT_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOSIGHBR_AR_RELEASE_MINOR_VERSION) ||                                                               \
             (RBA_IOSIGHBR_AR_RELEASE_MINOR_VERSION != RBA_IOSIGIFADAPT_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

#include "hbr.h"

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGIFADAPT_START_SEC_CODE
#include RBA_IOSIGIFADAPT_MEMMAP_H

/*!
 * \brief MEDC17 legacy API for switching on the specific device of the signal.
 *
 * \param [in] Identifies for the correct routing
 *
 * \retval TRUE     H-Bridge switched-on successfully
 * \retval FALSE    H-Bridge switch-on not possible
 */
boolean Hbr_SwitchOn(rba_IoSigHbr_idSignal_tu16 idSignal_u16)
{
    return((E_OK == rba_IoSigHbr_SwitchOn(idSignal_u16)) ? TRUE : FALSE);
}

/*!
 * \brief MEDC17 legacy API for switching off the specific device of the signal.
 *
 * \param [in] Identifies for the correct routing
 *
 * \retval TRUE     H-Bridge switched-off successfully
 * \retval FALSE    H-Bridge switch-off not possible
 */
boolean Hbr_SwitchOff(rba_IoSigHbr_idSignal_tu16 idSignal_u16)
{
    return((E_OK == rba_IoSigHbr_SwitchOff(idSignal_u16)) ? TRUE : FALSE);
}

/*!
 * \brief MEDC17 legacy API for monitoring specific switching on the device of the signal.
 *
 * \param [in] Identifies for the correct routing
 *
 * \retval TRUE     H-Bridge switched-off successfully
 * \retval FALSE    H-Bridge switch-off not possible
 */
boolean Hbr_Mon_SwitchOn(rba_IoSigHbr_idSignal_tu16 idSignal_u16)
{
    return((E_OK == rba_IoSigHbr_MonSwitchOn(idSignal_u16)) ? TRUE : FALSE);
}

/*!
 * \brief MEDC17 legacy API for monitoring specific switching off the device of the signal.
 *
 * \param [in] Identifies for the correct routing
 *
 * \retval TRUE     H-Bridge switched-off successfully
 * \retval FALSE    H-Bridge switch-off not possible
 */
boolean Hbr_Mon_SwitchOff(rba_IoSigHbr_idSignal_tu16 idSignal_u16)
{
    return((E_OK == rba_IoSigHbr_MonSwitchOff(idSignal_u16)) ? TRUE : FALSE);
}

/*!
 * \brief MEDC17 legacy API to set the duty cycle of HBR signal.
 *
 * \param [in] idSignal_u16 Identifies for the correct routing
 * \param [in] duty_s16     0x0000-0x7FFF -> 0%-100%
 *                          0x8000-0xFFFF -> 0%- -100%
 *                          Negative means reverse direction
 *
 * \retval TRUE     Requested duty-cycle applied
 * \retval FALSE    Requested duty-cycle not set
 */

boolean Hbr_SetOutDtyCyc(rba_IoSigHbr_idSignal_tu16 idSignal_u16, sint16 ratDuty_s16)
{
    return((E_OK == rba_IoSigHbr_SetDutyCycle(idSignal_u16, ratDuty_s16, FALSE)) ? TRUE : FALSE);
}
/*!
 * \brief MEDC17 legacy API to set the duty cycle of HBR signal.
 *
 * \param [in] idSignal_u16 Identifies for the correct routing
 * \param [in] duty_s16     0x0000-0x7FFF -> 0%-100%
 *                          0x8000-0xFFFF -> 0%- -100%
 *                          Negative means reverse direction
 *
 * \retval TRUE     Requested duty-cycle applied
 * \retval FALSE    Requested duty-cycle not set
 */
boolean Hbr_SetOutDtyCycImmediate(rba_IoSigHbr_idSignal_tu16 idSignal_u16, sint16 ratDuty_s16)
{
    return((E_OK == rba_IoSigHbr_SetDutyCycle(idSignal_u16, ratDuty_s16, TRUE)) ? TRUE : FALSE);
}

/*!
 * \brief MEDC17 legacy API to set the periode of HBR signal.
 *
 * \param [in] idSignal_u16  Identifies for the correct routing
 * \param [in] tiPeriode_u32 Output period
 *
 * \retval TRUE      period set     successfully
 * \retval FALSE     period set not succeeefully
 */
boolean Hbr_SetOutPeriod(rba_IoSigHbr_idSignal_tu16 idSignal_u16, uint32 tiPeriod_u32)
{
    return((E_OK == rba_IoSigHbr_SetPeriod(idSignal_u16, tiPeriod_u32, FALSE)) ? TRUE : FALSE);
}

/*!
 * \brief MEDC17 legacy API to set the periode of HBR signal.
 *
 * \param [in] idSignal_u16  Identifies for the correct routing
 * \param [in] tiPeriode_u32 Output period
 *
 * \retval TRUE      period set     successfully
 * \retval FALSE     period set not succeeefully
 */
boolean Hbr_SetOutPeriodImmediate(rba_IoSigHbr_idSignal_tu16 idSignal_u16, uint32 tiPeriod_u32)
{
    return((E_OK == rba_IoSigHbr_SetPeriod(idSignal_u16, tiPeriod_u32, TRUE)) ? TRUE : FALSE);
}

/*!
 * \brief User interface to get the powerstage status of the signal (ENabled/DISabled).
 *
 * Parameter 'signal' is equivalent to the signal name
 *
 * \param [in] idSignal_u16  Identifies for the correct routing
 *
 * \retval 0x00 - H-Bridge switched-off
 * \retval 0x01 - H-Bridge switched-on
 * \retval 0xFF - Error SPI com failed or call rejected
 */
uint8 Hbr_GetStatus(rba_IoSigHbr_idSignal_tu16 idSignal_u16)
{
    uint8 stSignal_u8 = 0xFF;
    Std_ReturnType retval_uo = rba_IoSigHbr_GetStatus(idSignal_u16, &stSignal_u8);
    return((E_OK == retval_uo) ? stSignal_u8 : (uint8)0xFF);
}

#define  RBA_IOSIGIFADAPT_STOP_SEC_CODE
#include RBA_IOSIGIFADAPT_MEMMAP_H

#endif
