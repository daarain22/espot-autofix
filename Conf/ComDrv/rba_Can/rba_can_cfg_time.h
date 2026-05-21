/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\rba_Can$
* $Class_____:H_TPL$
* $Name______:rba_Can_Cfg_Time$
* $Variant___:AR40_MPC57.3.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/


#ifndef RBA_CAN_TIMECFG_H
#define RBA_CAN_TIMECFG_H

/* Project teams can use Os.h inclusion if they are writing wrapper with OS */
#include "Os.h"
#include "Mcu.h"

/**
	Integration hint:
	This file is an interface to platform specific timer access functions.
	The integrator must route them to correct timing access functions already defined in the system.

	Typical usage of such functions in the CAN driver:
	function F()
	{
		Can_TickType timeCpuMicroseconds;
        ...
        Can_Cfg_TimerStartusec(&timeCpuMicroseconds); //get start timestamp

		...do something

		if (Can_Cfg_TimerElapsend(timeCpuMicroseconds, 10000)) //check if timeout occured
		{
			Dem Error(CAN timeout blabla);
		}
	}
*/

/** this typename must be defined to something that can save a timestamp in microsecond.
	typically uint32
*/
typedef uint32 Can_TickType;

/* this type is only for backwards compatibility. feel free to delete if not relevant on your platform
*/
//typedef Can_TickType TickType;

/* This is in micro seconds */
#define CAN_TIMESPAN             250UL  /* Wait time is used to check if change in the INIT bit of CCCR register
                                           is reflected. Due to the synchronization mechanism between the two clock
                                           domains, there may be a delay until the value written to INIT can be read back.*/

/* TimeOut Value for PANCTR at Normal. This value 10000 (in decimal)in ticks was derived after discussion with Infineon */
/* If project team is using os functions to get current time and using time difference to provide the input for Can_Cfg_TimerElapsend()
*  then PANCTR TIMEOUT value as calculated below should be used:
*  Clock frequency = 80MHz
*  1 tick time = 1/80MHz
*  Time for 10000 ticks = 10000*(1/80MHz) = 125 microseconds
**/
#define CAN_PANCTR_TIMEOUT_NORMAL               0x2710ul


/**
*This function returns a real time timer timestamp in MICROSECONDS.
* map to this define an OS Function, that copies Free running counter Tick in us value of local defined timer e.g. OsTime_StartUsecTimer(&timeCpu)
**/
// #define Can_Cfg_TimerStartusec(T)
#define Can_Cfg_TimerStartusec(x) (*(x)=Mcu_Rb_GetTIM0)


/**
	This function returns TRUE if the time difference
		time NOW (from real time timer)  -  timeCpuMicroseconds > maxTimeDiffInMicroseconds

	FALSE if the time diff has not yet reached the max value specified in maxTimeDiffInMicroseconds. (no timeout)

	Warning: on most systems the uint32 microsecond timer may run over uint32 limit (over 0xFFFF FFFF).
	The integration must account for a possible wraparound!!
*/

/* map to this define an OS Function,that compares given in Can_Cfg_TimerStartusec(*TickType)timer value + TIMESPAN
 * with current timer value, e.g. OsTime_IsUsecTimerElapsed(&timeCpu,CAN_TIMESPAN)*/
#define Can_Cfg_TimerElapsed(timeCpuMicroseconds,  maxTimeDiffInMicroseconds)  (Mcu_Rb_GetTIM0 - (*(timeCpuMicroseconds))>MCU_RB_US_TO_TIM0TICKS(maxTimeDiffInMicroseconds))


#endif /* RBA_CAN_CFG_TIME_H_ */

/*<BASDKey>
*********************************************************************************************************
* $History___:
*
* AR40_MPC57.3.0.0; 0     20.06.2013 HMA2KOR
*   Postbuild support.
*
* $
*********************************************************************************************************
</BASDKey>*/
