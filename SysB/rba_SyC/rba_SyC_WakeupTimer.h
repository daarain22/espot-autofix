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


#ifndef RBA_SYC_WAKEUPTIMER_H
#define RBA_SYC_WAKEUPTIMER_H


/**
 * \file rba_SyC_WakeupTimer.h
 * \addtogroup rba_SyC_WakeupTimer
 * \brief System Control header for Wakeup Timer.
 *
 * @{
 */

#include "rba_SyC_Cfg.h"

/* check configuration */
#ifndef RBA_SYC_WAKEUPTIMER_MODE
    #error rba_SyC: configuration of RBA_SYC_WAKEUPTIMER_MODE is not available
#endif

#if (RBA_SYC_WAKEUPTIMER_MODE != RBA_SYC_WAKEUPTIMER_MODE_DISABLED)

#include "Std_Types.h"




/* service ids */
#define RBA_SYC_WAKEUPTIMER_INIT_SERVICE_ID                 (160)
#define RBA_SYC_WAKEUPTIMER_MAINFUNCTION_SERVICE_ID         (162)
#define RBA_SYC_WAKEUPTIMER_SHUTDOWN_SERVICE_ID             (161)



#define RBA_SYC_START_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"

FUNC(void, AUTOMATIC) rba_SyC_WakeupTimer_Init(void);
FUNC(void, AUTOMATIC) rba_SyC_WakeupTimer_MainFunction(void);
FUNC(void, AUTOMATIC) rba_SyC_WakeupTimer_Shutdown(void);

/* APIs */
FUNC(Std_ReturnType, AUTOMATIC) rba_SyC_WakeupTimer_On(void);
FUNC(Std_ReturnType, AUTOMATIC) rba_SyC_WakeupTimer_Off(void);
FUNC(Std_ReturnType, AUTOMATIC) rba_SyC_WakeupTimer_isOn(boolean* status_b);

FUNC(Std_ReturnType, AUTOMATIC) rba_SyC_WakeupTimer_SetTime(uint32 time_u32);
FUNC(Std_ReturnType, AUTOMATIC) rba_SyC_WakeupTimer_GetTime(uint32* time_pu32);
FUNC(Std_ReturnType, AUTOMATIC) rba_SyC_WakeupTimer_GetLastTime(uint32* time_pu32);


#define RBA_SYC_STOP_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"

#endif

/*! @} */

/* RBA_SYC_WAKEUPTIMER_H */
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
