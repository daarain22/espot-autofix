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
 * $Namespace_:\Comp\rba_Trcv$
 * $Class_____:H_TPL$
 * $Name______:rba_Trcv_Cfg_Time$
 * $Variant___:AR40.15.2.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

#ifndef RBA_TRCV_CFG_TIME_H_
#define RBA_TRCV_CFG_TIME_H_

#include "ComStack_Types.h"
#include "mcu.h"
/* additional files can be includes which contains timing functions*/


// RTRT_ON is a parameter for testing. It should not be defined.
// #define RTRT_ON



// For ASR3 SPI
//#define RBA_TRCV_SPI_TRANSMIT(seq) Spi_SyncTransmit(seq)
// For ASR4 ESA-SPI
#define RBA_TRCV_SPI_TRANSMIT(seq) Spi_RbTransmit(seq)

// Typedef of time-variable of type rba_Trcv_Cfg_Tick_to inside of the rba_Trcv component.
// This type is used as return value of function RBA_TRCV_GETTIME(p) and is used to compare and store time.
// Currently only uint32 is tested. Timings of 1us to 1000us are needed in component
// Usage of uint32 is recommended as the time of a Trcv-statechange is stored internally. Before new statechange is
// called a minimum state-change time is waited. At 16-Bit time a wrap around could lead to unnecceary wait times
// possible interrupts should also be considered
typedef uint32  rba_Trcv_Cfg_Tick_to;


// Value to calculate from tick time to micro seconds to adjusted timer-ticks
// To reduce rounding jitter a smaller hardware ticktime than 1us can be adjustd in hardware-timer-ticks and this
// factor can be used to have micro seconds again.   (E.g. a HW-timer of 100ns needs a RBA_TRCV_CFG_TIME_FACTOR = 10)
#define RBA_TRCV_CFG_TIME_FACTOR    MCU_RB_TICKS_PER_US_U32

// Additonal Timeoutvalue. It is a loop-counter whow often the result of RBA_TRCV_GETTIME can be same until the loop is left and a DET is called.
// This define is used in function rba_Trcv_WaitUs.
// The intention of this value is to have a DET call and an exit of the loop inside of rba_Trcv_WaitUs if timer does not work (e.g. if not configured correctly at integration time)
// This value is not used to measure a time. No exact value can be suggested.
// The given value (1000) in this template is based on previous experiences in projects.
// The Timeoutvalue depends on the processor speed, the execution time of rba_Trcv_GetTime, compiler options, ....
// The value can be evaluated by calling the function rba_Trcv_WaitUs with a huge value of TimePeriod_o. If so, timeout
// will expire and the time until the return of function can be measured.
#define RBA_TRCV_TIMEMEASUREMENT_TIMEOUT 10000

// The integrator can add a function where Timer are initialized
// this function is be called in rba_Trcv_Init
#define rba_Trcv_TimeInit()

// The integrator should add a function to get time value (from a free running counter).
// !!! The counter schall be a freerunning counter which shall not be stoppt at any time !!!
// Some Timings of trcv needs a resulution of 1micro seconds.
// !!! Please be sure, that at this timer no timing for FlexRay Snychron OS is derived which manipulates its timer !!!
// Resolution see hints to rba_Trcv_Cfg_Tick_to and  RBA_TRCV_CFG_TIME_FACTOR
// The value is used to store some timeout times and some long-value times as state-change times
// The returned value is used in function rba_Trcv_TimeElapsedUs to evaluate micro second timer values
// Possible other implementations could be:
#define RBA_TRCV_GETTIME(p) (*p = Mcu_Rb_GetTIM0);
//#ifdef RTRT_ON
//# define RBA_TRCV_GETTIME(p) do{rba_Trcv_GetCounterValue((uint32*)(p));}while(0)
//#else
//# define RBA_TRCV_GETTIME(p) do{((void)GetCounterValue((CounterType)&(Os_const_counters[1]),(TickRefType)(p)));}while(0)
//#endif


#endif //R BA_TRCV_TIME_H_

/*<BASDKey>
 **********************************************************************************************************************
* $History___:
*
* AR40.15.2.0; 0     30.10.2014 SUJ1SI
*
*
* $
**********************************************************************************************************************
</BASDKey>*/
