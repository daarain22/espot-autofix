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

#if (MCU_PERFORM_RESET_API == STD_ON)

#define MCU_START_SEC_NORMAL_CODE
#include "Mcu_Cfg_MemMap.h"

/*!
 ***************************************************************************************************
 * \brief The service performs a microcontroller reset.
 *
 * \return                      void
 *
 * \rba_example
 * \code
 * #include "Mcu.h"
 * void main(void)
 * {
 *      Mcu_PerformReset();
 * }
 * \endcode
 *
 * \attention In DGS environment do not use this function directly please call rba_Reset_Request
 * which will save some additional information about the reset type.
 *
 * \note Will only be available if the configuration parameter McuPerformResetApi is set to true
 ***************************************************************************************************
 */
void Mcu_PerformReset(void)
{
    rba_Reset_Request(
        MCU_RB_MCU_PERFORM_RESET,
        MCU_RESET_ILLEGAL_CALL_OF_MCU_PERFORM_RESET,
        0
    );
}

#define MCU_STOP_SEC_NORMAL_CODE
#include "Mcu_Cfg_MemMap.h"

#endif

/*! @} */
/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
