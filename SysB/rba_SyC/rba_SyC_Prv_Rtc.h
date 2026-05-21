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


#ifndef RBA_SYC_RTC_H_
#define RBA_SYC_RTC_H_

#include "rba_SyC_Cfg.h"



/**
 * \brief Enumeration for bit index of EcuOffTime .
 *
 * Bit index of EcuOffTime
 * \internal bit index starts with 0
 */
typedef enum
{
    RBA_SYC_ECUOFFTIME_START_NORMAL_OPERATION    = 0,  //!< Bit-index of start of real-time clock when Drive is left
    RBA_SYC_ECUOFFTIME_START_SHUTDOWN            = 1,  //!< Bit-index of start of real-time clock in shutdown
    RBA_SYC_ECUOFFTIME_ERROR_ACCESS              = 2   //!< Bit-index of error access of real-time clock

} rba_SyC_EcuOffTime_ten;

/**
 * \brief Enumeration for bit index of WakeupTimer .
 *
 * Bit index of WakeupTimer
 * \internal bit index starts with 0
 */
typedef enum
{
    RBA_SYC_WAKEUPTIMER_START_ECUWAKEUP    = 0,  //!< Bit-index of start of real-time clock in shutdown for Wakeup
    RBA_SYC_WAKEUPTIMER_START_ECUOFFTIME   = 1,  //!< Bit-index of start of real-time clock in shutdown for EcuOffTime measurement
    RBA_SYC_WAKEUPTIMER_ERROR_ACCESS       = 2   //!< Bit-index of error access of real-time clock

} rba_SyC_WakeupTimer_ten;

#define RBA_SYC_START_SEC_VAR_SUPPLY_MEM
#include "rba_SyC_Cfg_MemMap.h"
#if ((RBA_SYC_ECUOFFTIME_MODE == RBA_SYC_ECUOFFTIME_MODE_ACTIVE) || (RBA_SYC_WAKEUPTIMER_MODE == RBA_SYC_WAKEUPTIMER_MODE_ENABLED))
extern VAR(uint32, AUTOMATIC) rba_SyC_Rtc_Prv_RamBuf_u32;                 //real-time clock value in ram buffer
#endif
#if (RBA_SYC_ECUOFFTIME_MODE == RBA_SYC_ECUOFFTIME_MODE_ACTIVE)
extern VAR(uint8, AUTOMATIC) rba_SyC_EcuOffTime_Prv_Bits_u8;              //bitfield for EcuOffTime
#endif
#if (RBA_SYC_WAKEUPTIMER_MODE == RBA_SYC_WAKEUPTIMER_MODE_ENABLED)
extern VAR(uint8, AUTOMATIC) rba_SyC_WakeupTimer_Prv_Bits_u8;             //bitfield for WakeupTimer
#endif
#define RBA_SYC_STOP_SEC_VAR_SUPPLY_MEM
#include "rba_SyC_Cfg_MemMap.h"

/* RBA_SYC_RTC_H_ */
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
