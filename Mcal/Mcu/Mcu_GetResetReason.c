/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************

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
 * $Generated_:$
 *************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 *
 *************************************************************************
</RBHead>*/

/*-------------------------------------------------------------------------------------------------------------------*
 * Includes
 *-------------------------------------------------------------------------------------------------------------------*/
/*!
 * \rba_comp Mcu
 *  @{
 */
#include "Mcu.h"

#define MCU_START_SEC_NORMAL_CODE
#include "Mcu_Cfg_MemMap.h"

/*!
 ***************************************************************************************************
 * \brief The service reads the reset type from the hardware
 *
 * \return                      Mcu_ResetType
 *
 * \rba_example
 * \code
 * #include "Mcu.h"
 * void main(void)
 * {
 *      Mcu_ResetType ResetReason_e;
 *      ResetReason_e = Mcu_GetResetReason();
 * }
 * \endcode
 *
 * \attention In DGS environment do not use this function. Read the reset reason from rba_Reset.
 * This is only implemented for Autosar compatiblity.
 ***************************************************************************************************
 */
Mcu_ResetType Mcu_GetResetReason(void)
{
    return rba_Reset_GetResetReason();
}

#define MCU_STOP_SEC_NORMAL_CODE
#include "Mcu_Cfg_MemMap.h"

/*! @} */
/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
