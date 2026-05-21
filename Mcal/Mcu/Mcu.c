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

#if (MCU_DEV_ERROR_DETECT == STD_ON)
#   include "Det.h"
#   if (!defined(DET_AR_RELEASE_MAJOR_VERSION) || (DET_AR_RELEASE_MAJOR_VERSION != MCU_AR_RELEASE_MAJOR_VERSION))
#       error "AUTOSAR major version undefined or mismatched"
#   endif
#   if (!defined(DET_AR_RELEASE_MINOR_VERSION) || (DET_AR_RELEASE_MINOR_VERSION != MCU_AR_RELEASE_MINOR_VERSION))
#       error "AUTOSAR minor version undefined or mismatched"
#   endif
#endif

#include "Mcu_Prv.h"

#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
#   include "rba_Reg.h"
#   include RBA_REG_SBCU_H
#endif

/*-------------------------------------------------------------------------------------------------------------------*
 * Code
 *-------------------------------------------------------------------------------------------------------------------*/

#define MCU_START_SEC_SLOW_CODE
#include "Mcu_Cfg_MemMap.h"

/*!
 ***************************************************************************************************
 * \brief This service initializes the MCU driver.
 *
 * \param[in] ConfigPtr   Pointer to MCU driver configuration set.
 *
 * \return    void
 ***************************************************************************************************
 */
void Mcu_Init(const Mcu_ConfigType* ConfigPtr)
{
    if (ConfigPtr == NULL_PTR)
    {
#       if (MCU_DEV_ERROR_DETECT == STD_ON)
            // This Mcu implementation only supports post-build configuration
            (void)Det_ReportError(MCU_MODULE_ID, MCU_INSTANCE_ID, MCU_SERVICE_ID_INIT, MCU_E_PARAM_CONFIG);
#       endif
    }

    /* Error interrupts are only available for IFX */
#   if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)

        /* Init the ErrorInterrupts if they are enabled in configuration */
#       if (MCU_RB_ERROR_INTERRUPTS == STD_ON)

            /* ErrorInterrupts Init */
            Mcu_Rb_ErrorInt_Init();
#       else

            /* Disable SBCU Error since the Reset value is enabled */
            rba_Reg_ClrBit(SBCU, CON, CON_DBG);
#       endif
#   endif

}

#define MCU_STOP_SEC_SLOW_CODE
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
