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
 * $Namespace_:\Misc\rba_McalAdapt$
 * $Class_____:H$
 * $Name______:cpu$
 * $Variant___:AR40.3.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

#ifndef CPU_H
#define CPU_H

#include "Mcu.h"
#include "rba_BswSrv.h"

#if (MCU_RB_LEGACY_GETECUTYPE == MCU_RB_LEGACY_GETECUTYPE_INTEGRATION_CODE)
#include "rba_McalAdapt_Cpu_GetECUTypeConf.h"
#endif

/* shorter names for TIM0 */
#define CPU_US_TO_TICKS             MCU_RB_US_TO_TICKS
#define CPU_MS_TO_TICKS             MCU_RB_MS_TO_TICKS
#define CPU_S_TO_TICKS              MCU_RB_S_TO_TICKS
#define CPU_TICKS_TO_US             MCU_RB_TICKS_TO_US
#define CPU_TICKS_TO_MS             MCU_RB_TICKS_TO_MS
#define CPU_TICKS_TO_S              MCU_RB_TICKS_TO_S

/* universal conversion macros */
/* conversion macros us -> ticks */
#define CPU_US_TO_TIM0TICKS         MCU_RB_US_TO_TIM0TICKS
#define CPU_US_TO_TIM1TICKS         MCU_RB_US_TO_TIM1TICKS
#define CPU_US_TO_TIM2TICKS         MCU_RB_US_TO_TIM2TICKS
#define CPU_US_TO_TIM3TICKS         MCU_RB_US_TO_TIM3TICKS
#define CPU_US_TO_TIM4TICKS         MCU_RB_US_TO_TIM4TICKS
#define CPU_US_TO_TIM5TICKS         MCU_RB_US_TO_TIM5TICKS
#define CPU_US_TO_TIM6TICKS         MCU_RB_US_TO_TIM6TICKS

/* conversion macros ms -> ticks */
#define CPU_MS_TO_TIM0TICKS         MCU_RB_MS_TO_TIM0TICKS
#define CPU_MS_TO_TIM1TICKS         MCU_RB_MS_TO_TIM1TICKS
#define CPU_MS_TO_TIM2TICKS         MCU_RB_MS_TO_TIM2TICKS
#define CPU_MS_TO_TIM3TICKS         MCU_RB_MS_TO_TIM3TICKS
#define CPU_MS_TO_TIM4TICKS         MCU_RB_MS_TO_TIM4TICKS
#define CPU_MS_TO_TIM5TICKS         MCU_RB_MS_TO_TIM5TICKS
#define CPU_MS_TO_TIM6TICKS         MCU_RB_MS_TO_TIM6TICKS

/* conversion macros s -> ticks */
#define CPU_S_TO_TIM0TICKS          MCU_RB_S_TO_TIM0TICKS
#define CPU_S_TO_TIM1TICKS          MCU_RB_S_TO_TIM1TICKS
#define CPU_S_TO_TIM2TICKS          MCU_RB_S_TO_TIM2TICKS
#define CPU_S_TO_TIM3TICKS          MCU_RB_S_TO_TIM3TICKS
#define CPU_S_TO_TIM4TICKS          MCU_RB_S_TO_TIM4TICKS
#define CPU_S_TO_TIM5TICKS          MCU_RB_S_TO_TIM5TICKS
#define CPU_S_TO_TIM6TICKS          MCU_RB_S_TO_TIM6TICKS

/* conversion macros ticks -> us */
#define CPU_TIM0TICKS_TO_US         MCU_RB_TIM0TICKS_TO_US
#define CPU_TIM1TICKS_TO_US         MCU_RB_TIM1TICKS_TO_US
#define CPU_TIM2TICKS_TO_US         MCU_RB_TIM2TICKS_TO_US
#define CPU_TIM3TICKS_TO_US         MCU_RB_TIM3TICKS_TO_US
#define CPU_TIM4TICKS_TO_US         MCU_RB_TIM4TICKS_TO_US
#define CPU_TIM5TICKS_TO_US         MCU_RB_TIM5TICKS_TO_US
#define CPU_TIM6TICKS_TO_US         MCU_RB_TIM6TICKS_TO_US

/* conversion macros ticks -> ms */
#define CPU_TIM0TICKS_TO_MS         MCU_RB_TIM0TICKS_TO_MS
#define CPU_TIM1TICKS_TO_MS         MCU_RB_TIM1TICKS_TO_MS
#define CPU_TIM2TICKS_TO_MS         MCU_RB_TIM2TICKS_TO_MS
#define CPU_TIM3TICKS_TO_MS         MCU_RB_TIM3TICKS_TO_MS
#define CPU_TIM4TICKS_TO_MS         MCU_RB_TIM4TICKS_TO_MS
#define CPU_TIM5TICKS_TO_MS         MCU_RB_TIM5TICKS_TO_MS
#define CPU_TIM6TICKS_TO_MS         MCU_RB_TIM6TICKS_TO_MS

/* conversion macros ticks -> s */
#define CPU_TIM0TICKS_TO_S          MCU_RB_TIM0TICKS_TO_S
#define CPU_TIM1TICKS_TO_S          MCU_RB_TIM1TICKS_TO_S
#define CPU_TIM2TICKS_TO_S          MCU_RB_TIM2TICKS_TO_S
#define CPU_TIM3TICKS_TO_S          MCU_RB_TIM3TICKS_TO_S
#define CPU_TIM4TICKS_TO_S          MCU_RB_TIM4TICKS_TO_S
#define CPU_TIM5TICKS_TO_S          MCU_RB_TIM5TICKS_TO_S
#define CPU_TIM6TICKS_TO_S          MCU_RB_TIM6TICKS_TO_S

/* legacy functions */
#define Cpu_GetSysTime              Mcu_Rb_GetSysTime
#define Cpu_GetSysTimePart          Mcu_Rb_GetSysTimePart
#define Cpu_GetSysTicks()           Mcu_Rb_GetSysTimePart(TIM0)

#define Cpu_MemCopy8                rba_BswSrv_MemCopy8
#define Cpu_MemCopy16               rba_BswSrv_MemCopy16
#define Cpu_MemCopy32               rba_BswSrv_MemCopy32
#define Cpu_MemCopy64               rba_BswSrv_MemCopy64

#define Cpu_MemSet8                 rba_BswSrv_MemSet8
#define Cpu_MemSet16                rba_BswSrv_MemSet16
#define Cpu_MemSet32                rba_BswSrv_MemSet32
#define Cpu_MemSet64                rba_BswSrv_MemSet64

#define Cpu_MemCompare8             rba_BswSrv_MemCompare8
#define Cpu_MemCompare16            rba_BswSrv_MemCompare16
#define Cpu_MemCompare32            rba_BswSrv_MemCompare32
#define Cpu_MemCompare64            rba_BswSrv_MemCompare64


#ifndef _RBPTCEL_LOCKING_H
#define Cpu_ResumeInt               RBA_BSWSRV_RELEASE_LOCK_COMMON
#define Cpu_SuspendInt              RBA_BSWSRV_GET_LOCK_COMMON
#define STD_RESUME_INTERRUPTS       Cpu_ResumeInt();
#define STD_SUSPEND_INTERRUPTS      Cpu_SuspendInt();
#define Cpu_DisableInt()            Cpu_SuspendInt()
#define Cpu_EnableInt()             Cpu_ResumeInt()
#endif /* _RBPTCEL_LOCKING_H */



#define CPU_SET_SEQUENCE_POINT()    RBA_BSWSRV_SET_SEQUENCE_POINT()

#if (MCU_RB_LEGACY_GETECUTYPE == MCU_RB_LEGACY_GETECUTYPE_INTERNAL)
#define CPU_SINGLE_ECU              0xFF  /* single ECU                          */
#define CPU_MASTER_ECU              0x00  /* master ECU in a master/slave system */
#define CPU_SLAVE_ECU               0x01  /* slave ECU in a master/slave system  */

static inline __attribute__ ((always_inline)) uint8 Cpu_GetECUType(void)
{
    return CPU_SINGLE_ECU;
}

#endif

#endif
/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.3.0.0; 0     07.07.2014 AHT2FE
 *   Update for AR40.3.0.0
 * 
 * AR40.2.1.0; 0     16.04.2014 WIP2FE
 *   DGS request
 * 
 * AR40.1.0.0; 0     11.07.2013 WIP2FE
 *   release
 * 
 * AR40.0.7.0; 0     26.03.2013 AHT2FE
 *   
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:cpu$
 **********************************************************************************************************************
</BASDKey>*/

