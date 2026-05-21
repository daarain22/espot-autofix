/*<RBHead>
 ***********************************************************************************************************************
 *                                                                                                                     *
 *                                                  ROBERT BOSCH GMBH                                                  *
 *                                                      STUTTGART                                                      *
 *                                                                                                                     *
 *                                    Alle Rechte vorbehalten - All rights reserved                                    *
 *                                                                                                                     *
 ***********************************************************************************************************************

 ***********************************************************************************************************************
 * Administrative information (automatically filled in by eASEE)
 ***********************************************************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 ***********************************************************************************************************************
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
 ***********************************************************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 ***********************************************************************************************************************
</RBHead>*/


#ifndef RBA_SYC_POWERUNDERVOLTAGE_H
#define RBA_SYC_POWERUNDERVOLTAGE_H



/**
 * \file rba_SyC_PowerUnderVoltage.h
 * \addtogroup rba_SyC_Power
 * \brief System Control Power Supply Device Handling Header
 *
 * @{
 */


/**
 * \brief Datatype for states of a 5V undervoltage event.
 *
 * \warning Do not rely on the numerical values. They may change in future.
 * They are only given here to help you debugging.
 */
typedef enum
{
    RBA_SYC_POWERUNDERVOLTAGE_STATE_UNKNOWN                   = 0, //!< state after Power-On or if pin could not be read
    RBA_SYC_POWERUNDERVOLTAGE_STATE_NO_5VUNDERVOLTAGE         = 1, //!< No 5V undervoltage
    RBA_SYC_POWERUNDERVOLTAGE_STATE_5VUNDERVOLTAGE_OCCOURED   = 2  //!< 5V undervoltage
} rba_SyC_PowerUnderVoltage_state_ten;


/**
 * \brief Datatype for states of a recovery from a 5V undervoltage event.
 *
 * \warning Do not rely on the numerical values. They may change in future.
 * They are only given here to help you debugging.
 */
typedef enum
{
    RBA_SYC_POWERUNDERVOLTAGE_RECOVERY_UNKNOWN   = 0, //!< state after Power-On or if recovery could not be calculated
    RBA_SYC_POWERUNDERVOLTAGE_RECOVERY_OK        = 1, //!< Voltage recovery within 200ms
    RBA_SYC_POWERUNDERVOLTAGE_RECOVERY_NOT_OK    = 2  //!< Voltage recovery after 200ms
} rba_SyC_PowerUnderVoltage_recovery_ten;


/* service ids */
#define RBA_SYC_POWERUNDERVOLTAGE_INIT_SERVICE_ID                   (90)
#define RBA_SYC_POWERUNVERVOLTAGE_MAINFUNCTION_SERVICE_ID           (91)



#define RBA_SYC_START_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"

FUNC(void, AUTOMATIC) rba_SyC_PowerUnderVoltage_Init(void);
FUNC(void, AUTOMATIC) rba_SyC_PowerUnderVoltage_MainFunction(void);
FUNC(void, AUTOMATIC) rba_SyC_PowerUnderVoltage_Isr(void);

/* APIs */
FUNC(Std_ReturnType, AUTOMATIC) rba_SyC_PowerUnderVoltage_GetLastRecovery(rba_SyC_PowerUnderVoltage_recovery_ten* const recovery_cpen);
FUNC(Std_ReturnType, AUTOMATIC) rba_SyC_PowerUnderVoltage_GetLastTime(uint32* const time_cpu32);

#define RBA_SYC_STOP_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"


/** @} */

/* RBA_SYC_POWERUNDERVOLTAGE_H */
#endif

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/

/*<RBHead>
 ***********************************************************************************************************************
 * End of header file: $Name______:$
 ***********************************************************************************************************************
</RBHead>*/
