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

#ifdef MCU_RB_ENABLE_GETLOCKSTEPSTATUS

#if (MCU_DEV_ERROR_DETECT == STD_ON)
#   include "Det.h"
#   if (!defined(DET_AR_RELEASE_MAJOR_VERSION) || (DET_AR_RELEASE_MAJOR_VERSION != MCU_AR_RELEASE_MAJOR_VERSION))
#       error "AUTOSAR major version undefined or mismatched"
#   endif
#   if (!defined(DET_AR_RELEASE_MINOR_VERSION) || (DET_AR_RELEASE_MINOR_VERSION != MCU_AR_RELEASE_MINOR_VERSION))
#       error "AUTOSAR minor version undefined or mismatched"
#   endif
#endif

#include "rba_Reg.h"

#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
#   include RBA_REG_SCU_H
#elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
#   include RBA_REG_MC_ME_H
#else
#   error "Machine family not supported"
#endif

// If the following #defines are changed the corresponding vars in Mcu_Process.pm must also be changed !!!
#if(MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
#   define MCU_RB_INVALID_CORE_NUMBER   NULL_PTR
#   define MCU_RB_CORE_WITHOUT_LOCKSTEP (uint32*)0x00000004UL
#elif(MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
#   define MCU_RB_INVALID_CORE_NUMBER   255
#   define MCU_RB_CORE_WITHOUT_LOCKSTEP 254
#else
#   error "Machine family not supported"
#endif

#define MCU_START_SEC_NORMAL_CODE
#include "Mcu_Cfg_MemMap.h"

/*!
 ***************************************************************************************************
 * \brief Returns the Lock Step Status
 *
 * \param[in] CoreId_u8         The physical Core Number (can be read from the following registers)
 *                              JDP: PIR register
 *                              IFX: CORE_ID (in Debugger SFR View CPUx_CORE_ID) register
 *                              or is returned by rba_BswSrv_GetPhysCore()
 *
 * \retval Mcu_Rb_InvalidCoreNumber_e  The CoreId_u8 which is passed to Mcu_Rb_GetLockStepStatus is invalid
 * \retval Mcu_Rb_NotAvailable_e       The core does not have a LockStep Core
 * \retval Mcu_Rb_Active_e             LockStep Core is active
 * \retval Mcu_Rb_Inactive_e           LockStep Core is NOT active
 *
 * \rba_example
 * \code
 * #include "Mcu.h"
 * #include "rba_BswSrv.h"
 *
 * void main(void)
 * {
 *      Mcu_Rb_LockStepSt_ten LockStepSt_en;
 *      // Check lock step status of current core
 *      LockStepSt_en = Mcu_Rb_GetLockStepStatus(rba_BswSrv_GetPhysCore());
 * }
 * \endcode
 ***************************************************************************************************
 */
Mcu_Rb_LockStepSt_ten Mcu_Rb_GetLockStepStatus(uint8 CoreId_u8)
{

#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)

    // Check for INVALID_CORE_NUMBER
    if((CoreId_u8 >= (sizeof(Mcu_Rb_LockStep_acpvu32) / sizeof(uint32*))) || (Mcu_Rb_LockStep_acpvu32[CoreId_u8] == MCU_RB_INVALID_CORE_NUMBER))
    {
#if (MCU_DEV_ERROR_DETECT == STD_ON)
        Det_ReportError(MCU_MODULE_ID, MCU_INSTANCE_ID, MCU_SERVICE_ID_GET_LOCKSTEP_STATUS, MCU_E_INVALID_CORE_NUMBER);
#endif

        return Mcu_Rb_InvalidCoreNumber_e;
    }

    /* MISRA RULE 11.3 VIOLATION: Cast between a pointer to object and an integral type. Is needed for invalid marker */
    if(Mcu_Rb_LockStep_acpvu32[CoreId_u8] == MCU_RB_CORE_WITHOUT_LOCKSTEP)
    {
        return Mcu_Rb_NotAvailable_e;
    }
    else
    {
        if((*Mcu_Rb_LockStep_acpvu32[CoreId_u8] & rba_Reg_MSK(SCU_LCLCON0, LS)) > 0)
        {
            return Mcu_Rb_Active_e;
        }
        else
        {
            return Mcu_Rb_Inactive_e;
        }
    }

#elif ( (MCU_RB_MACHINE_DEV == MCU_RB_JDP_UC1_DEV1_ALL) || \
        (MCU_RB_MACHINE_DEV == MCU_RB_JDP_UC1_DEV2_ALL) || \
        (MCU_RB_MACHINE_DEV == MCU_RB_JDP_UC1_DEV3_ALL) || \
        (MCU_RB_MACHINE_DEV == MCU_RB_JDP_UC1_DEV4_ALL)    )

    // Check for INVALID_CORE_NUMBER
    if((CoreId_u8 >= (sizeof(Mcu_Rb_LockStep_acu8) / sizeof(uint8))) || (Mcu_Rb_LockStep_acu8[CoreId_u8] == MCU_RB_INVALID_CORE_NUMBER))
    {
#if (MCU_DEV_ERROR_DETECT == STD_ON)
        Det_ReportError(MCU_MODULE_ID, MCU_INSTANCE_ID, MCU_SERVICE_ID_GET_LOCKSTEP_STATUS, MCU_E_INVALID_CORE_NUMBER);
#endif

        return Mcu_Rb_InvalidCoreNumber_e;
    }

    if(Mcu_Rb_LockStep_acu8[CoreId_u8] == MCU_RB_CORE_WITHOUT_LOCKSTEP)
    {
        return Mcu_Rb_NotAvailable_e;
    }
    else
    {
        if((MC_ME.CS & (1UL << Mcu_Rb_LockStep_acu8[CoreId_u8])) > 0)
        {
            return Mcu_Rb_Active_e;
        }
        else
        {
            return Mcu_Rb_Inactive_e;
        }
    }

#elif (MCU_RB_MACHINE_DEV == MCU_RB_ST_UC1_DEV3PLUS_ALL)
    (void)CoreId_u8;

    return Mcu_Rb_Inactive_e;
#else
#   error "Machine family not supported"
#endif
}

#define MCU_STOP_SEC_NORMAL_CODE
#include "Mcu_Cfg_MemMap.h"

/* MCU_RB_ENABLE_GETLOCKSTEPSTATUS */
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
