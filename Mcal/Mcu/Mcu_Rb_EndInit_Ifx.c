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
#include "Mcu_Prv.h"

#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
#include "rba_BootCtrl.h"
#include "rba_BswSrv.h"

/*-------------------------------------------------------------------------------------------------------------------*
 * Macros
 *-------------------------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------------------------------------*
 * Globals
 *-------------------------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------------------------------------*
 * Code
 *-------------------------------------------------------------------------------------------------------------------*/

/* Calculate WDT prewaring timeout according to F_SPB and assume that the WDT divider is set to f_SPB/256 which is the worst case */
/* 2 us are substracted form the prewarning timeout to be on the safe side                                                        */
#define MCU_RB_WDT_WARN_LIMIT_US  (uint32)((((65536uL - 0xFFFCuL) * 256uL * (1uL << ((1uL - 1uL) * 6uL))) / (RBA_BootCtrl_GetFreq(F_SPB) / 1000uL)) - 2uL)

/* Locate var in all local DMI RAMs of all cores so there is no need to read the coreid since each core */
/* sees his own var at the same address as all the other cores                                           */
#if (__GNUC__ >= 4)
static uint32 Mcu_Rb_tiEndInitLck_u32        __attribute__ ((asection(".zbss.ram_all.a4","f=awBz")));
static uint32 Mcu_Rb_tiSftyEndInitLck_u32    __attribute__ ((asection(".zbss.ram_all.a4","f=awBz")));
#else
static uint32 Mcu_Rb_tiEndInitLck_u32        __attribute__ ((asection(".zbss.ram_all.a4","f=awz")));
static uint32 Mcu_Rb_tiSftyEndInitLck_u32    __attribute__ ((asection(".zbss.ram_all.a4","f=awz")));
#endif

#define MCU_START_SEC_NORMAL_CODE
#include "Mcu_Cfg_MemMap.h"

/*!
 ***************************************************************************************************
 * \brief Resets ENDINIT protection of the safety watchdog
 *
 * This function resets the ENDINIT protection mechanism of the TriCore safety watchdog.
 *
 * \return      void
 *
 * \rba_example
 * \code
 * void main(void)
 * {
 *      // disable ENDINIT protection
 *      Mcu_Rb_ResetEndInitSfty();
 *
 *      // modify protected register here
 *
 *      // re-enable ENDINIT protection as soon as possible
 *      Mcu_Rb_SetEndInitSfty();
 * }
 * \endcode
 *
 * \attention Do not call any C-functions between Mcu_Rb_ResetEndInitSfty() and Mcu_Rb_SetEndInitSfty() since there is
 * nothing implemented that ensures that nesting this function calls will work.
 *
 * \attention Mcu_Rb_ResetEndInitSfty() must be followed by a call to Mcu_Rb_SetEndInitSfty() after modifying the protected registers!
 * Keep the time while EndInit is open as short as possible since in worst case you have 10 us until the watchdog triggers a reset.
 * As a Rule of thumb writing one or two registers takes about 2 us at IFX_DEV3
 ***************************************************************************************************
 */
void Mcu_Rb_ResetEndInitSfty(void)
{
    /* Lock all cores can be replaced by rba_BswSrv_GetLockNonest in the future */
    rba_BswSrv_GetLockCommon();

    /* unlock WDT_CON0 register */
    Mcu_Rb_UnlockWDTCON0(MCU_RB_SAFETY_WDT);

    Mcu_Rb_tiSftyEndInitLck_u32 = Mcu_Rb_GetSysTicks();

    /* reset ENDINIT protection  */
    Mcu_Rb_ModifyWDTCON0(0x0, 0x1UL, MCU_RB_SAFETY_WDT);
}

/*!
 ***************************************************************************************************
 * \brief Sets ENDINIT protection of the safety watchdog
 *
 * This function enables the ENDINIT protection mechanism of the TriCore safety watchdog.
 *
 * \return      void
 *
 * \rba_example
 * \code
 * void main(void)
 * {
 *      // disable ENDINIT protection
 *      Mcu_Rb_ResetEndInitSfty();
 *
 *      // modify protected register here
 *
 *      // re-enable ENDINIT protection as soon as possible
 *      Mcu_Rb_SetEndInitSfty();
 * }
 * \endcode
 ***************************************************************************************************
 */
void Mcu_Rb_SetEndInitSfty(void)
{
    /* unlock WDT_CON0 register */
    Mcu_Rb_UnlockWDTCON0(MCU_RB_SAFETY_WDT);

    /* set ENDINIT bit */
    Mcu_Rb_ModifyWDTCON0(0x1UL, 0x1UL, MCU_RB_SAFETY_WDT);

    if ((Mcu_Rb_GetSysTicks()-Mcu_Rb_tiSftyEndInitLck_u32) > MCU_RB_US_TO_TICKS(MCU_RB_WDT_WARN_LIMIT_US))
    {
        /* EndInit protection was disabled to long. There are only 2us left until a watchdog reset */
        /* is triggerd by hardware. --> Reduce the time for which EndInit is disabled !            */
        RBA_BSWSRV_DEBUG_HALT();
    }

    /* Unlock all cores */
    rba_BswSrv_ReleaseLockCommon();
}

/*!
 ***************************************************************************************************
 * \brief Resets ENDINIT protection of the CPUx watchdog
 *
 * This function resets the ENDINIT protection mechanism of the TriCore CPUx watchdog.
 * The x in CPUx is determined internally. So always the EndiInit protection of the watchdog
 * of the current CPU (on which the code is running) is reset.
 *
 * \return      void
 *
 * \rba_example
 * \code
 * void main(void)
 * {
 *      // disable ENDINIT protection
 *      Mcu_Rb_ResetEndInit();
 *
 *      // modify protected register here
 *
 *      // re-enable ENDINIT protection as soon as possible
 *      Mcu_Rb_SetEndInit();
 * }
 * \endcode
 *
 * \attention Do not call any C-functions between Mcu_Rb_ResetEndInit() and Mcu_Rb_SetEndInit() since there is
 * nothing implemented that ensures that nesting this function calls will work.
 *
 * \attention Mcu_Rb_ResetEndInit() must be followed by a call to Mcu_Rb_SetEndInit() after modifying the protected registers!
 * Keep the time while EndInit is open as short as possible since in worst case you have 10 us until the watchdog triggers a reset.
 * As a Rule of thumb writing one or two registers takes about 2 us at IFX_DEV3
 ***************************************************************************************************
 */
void Mcu_Rb_ResetEndInit(void)
{
    /* Lock current core can be replaced by rba_BswSrv_GetLockNonest in the future */
    rba_BswSrv_SuspendCoreLocalInt();

    /* unlock WDT_CON0 register */
    Mcu_Rb_UnlockWDTCON0(MCU_RB_NORMAL_WDT);

    Mcu_Rb_tiEndInitLck_u32 = Mcu_Rb_GetSysTicks();

    /* reset ENDINIT protection  */
    Mcu_Rb_ModifyWDTCON0(0x0, 0x1UL, MCU_RB_NORMAL_WDT);
}

/*!
 ***************************************************************************************************
 * \brief Sets ENDINIT protection of the CPUx watchdog
 *
 * This function sets the ENDINIT protection mechanism of the TriCore CPUx watchdog.
 * The x in CPUx is determined internally. So always the EndiInit protection of the watchdog
 * of the current CPU (on which the code is running) is set.
 *
 * \return      void
 *
 * \rba_example
 * \code
 * void main(void)
 * {
 *      // disable ENDINIT protection
 *      Mcu_Rb_ResetEndInit();
 *
 *      // modify protected register here
 *
 *      // re-enable ENDINIT protection as soon as possible
 *      Mcu_Rb_SetEndInit();
 * }
 * \endcode
 ***************************************************************************************************
 */
void Mcu_Rb_SetEndInit(void)
{
    /* unlock WDT_CON0 register */
    Mcu_Rb_UnlockWDTCON0(MCU_RB_NORMAL_WDT);

    /* set ENDINIT bit */
    Mcu_Rb_ModifyWDTCON0(0x1UL, 0x1UL, MCU_RB_NORMAL_WDT);

    if ((Mcu_Rb_GetSysTicks()-Mcu_Rb_tiEndInitLck_u32) > MCU_RB_US_TO_TICKS(MCU_RB_WDT_WARN_LIMIT_US))
    {
        /* EndInit protection was disabled to long. There are only 2us left until a watchdog reset */
        /* is triggerd by hardware. --> Reduce the time for which EndInit is disabled !            */
        RBA_BSWSRV_DEBUG_HALT();
    }

    /* Unlock current core */
    rba_BswSrv_ResumeCoreLocalInt();
}

#define MCU_STOP_SEC_NORMAL_CODE
#include "Mcu_Cfg_MemMap.h"

/* MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1 */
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
