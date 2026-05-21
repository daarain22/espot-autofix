/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2014. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Development\Dev_MVC_B$
 * $Class_____:H$
 * $Name______:Rte_UserCfg$
 * $Variant___:14.09.00_COMMON$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

#ifndef RTE_USERCFG_H
#define RTE_USERCFG_H

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
#include "rba_BswSrv.h"  /* to get RB common lock */
#include "ComStack_Types.h" /*sde4kor, 14.2.14, MicroPf update: to get PduIdType definition*/


/*
 **********************************************************************************************************************
 * Defines/Macros
 **********************************************************************************************************************
*/
/* Bosch specific switch "RTE_RESOURCE_IMPL":
   Provides replacement of RTE resource with pure OS interrupt blocking or RB API SuspendCoreLocalInts or GetLockCommon (MultiCore)
   for the cases where no OS ActivateTask or OS SetEvent is called while RTE resource held. These cases can be handled more runtime efficiently by this.

   Following settings are supported: For further information and background on how to set it, see notes below
   RTE_RESOURCE_IMPL_RESOURCE                                      Usage of the OS resource "RTE_RESOURCE" using OS priority ceiling protocol with corelocal resource in all cases (even if no task activation or event happens in lock)
   RTE_RESOURCE_IMPL_INTLOCK_OS                                    Usage of OS service "SuspendOSInterrupts() / "ResumeOSInterrupts()"
   RTE_RESOURCE_IMPL_INTLOCK_ALL                                   Usage of OS service "SuspendAllInterrupts() / "ResumeAllInterrupts()"
   RTE_RESOURCE_IMPL_RB_CORELOCAL_INTLOCK                          Usage of service "rba_BswSrv_SuspendCoreLocalInt() / "rba_BswSrv_ResumeCoreLocalInt()"
   RTE_RESOURCE_IMPL_RB_COMMONLOCK                                 Usage of service "rba_BswSrv_GetLockCommon() / "rba_BswSrv_ReleaseLockCommon()"

   Notes and background:
   According to ETAS, RTE_RES is only used core locally. This means a core local locking mechanism is sufficient. An intlock is sufficient in many cases.
   But there are cases where a real OS task activation and setting of OS events under RTE resource is needed.
   These cases are restricted to certain subcases in RTE_WriteQueue in rte_lib i.e. only in certain cases of queued communication. These are separated with Rte_RealGetResource APIs.
   In these cases a real OS RESOURCE is needed and taken independent of RTE_RESOURCE_IMPL_ setting to provide correct semantics (i.e. a proper reschedule when resource is released)
   and distinguished per core (multicore). An interrupt lock would not be sufficient because a release of an intlock is no proper scheduling point and a combination with Schedule()
   OS API does not provide correct semantics in systems with cooperative scheduling.

   In systems that do not use these mechanism of OS task activation or setting of OS event under RTE resource at all, real OS resource(s) for RTE resource can even be omitted completely.

   Further note, that in migration projects to multicore, the OS Intlock APIs are mapped to COMMON Lock (i.e. Intlock + Spinlock)
   i.e. in that case RTE_RESOURCE_IMPL_INTLOCK_OS, RTE_RESOURCE_IMPL_INTLOCK_ALL setting below map to COMMON LOCK indirectly and include a spinlock which would not be required, but cost runtime.
   Therefore the setting to RTE_RESOURCE_IMPL_RB_CORELOCAL_INTLOCK is provided which is really only a corelocal lock.

   The setting RTE_RESOURCE_IMPL_RB_COMMONLOCK is provided for completeness but note that there is currently no usecase seen to use a strong COMMON lock. (All calls to RTE_RES are core local.)

   Recommendation: Please confirm with the dynamic view responsible of the platform:
   In migration projects a mapping to RTE_RESOURCE_IMPL_RB_CORELOCAL_INTLOCK is strongly recommended due to lowest runtime impact.
   If the OS internal intlock are not changed in the platform, a mapping to RTE_RESOURCE_IMPL_INTLOCK_ALL, RTE_RESOURCE_IMPL_INTLOCK_OS is also ok and of course efficient.
   The setting RTE_RESOURCE_IMPL_RESOURCE is only required if you do not want the RTE to use different mechanisms (i.e. intlocks and resources) or restrict this RTE res lock mechanism
   to a certain task priority level.
   In the cases where you need the OS task activation or setting of OS events under resource, the RTE will take a (corelocal) OS resource independent of this RTE_RESOURCE_IMPL_ setting here
   (using Rte_RealGetResource in RTE lib) and you need to ensure that OS Cfg is properly aware of the resource(s).
 */

#define RTE_RESOURCE_IMPL_RESOURCE                              1  /* = Usage of the OS resource "RTE_RESOURCE" using OS priority ceiling protocol with corelocal resource in all cases (Orig. RTA-RTE setting) */
#define RTE_RESOURCE_IMPL_INTLOCK_OS                            2  /* = Usage of OS service "SuspendOSInterrupts() / "ResumeOSInterrupts()" */
#define RTE_RESOURCE_IMPL_INTLOCK_ALL                           3  /* = Usage of OS service "SuspendAllInterrupts() / "ResumeAllInterrupts()" */
#define RTE_RESOURCE_IMPL_RB_CORELOCAL_INTLOCK                  4  /* = Usage of service "rba_BswSrv_SuspendCoreLocalInt() / "rba_BswSrv_ResumeCoreLocalInt()" */
#define RTE_RESOURCE_IMPL_RB_COMMONLOCK                         5  /* = Usage of service "rba_BswSrv_GetLockCommon() / "rba_BswSrv_ReleaseLockCommon()" */

/* Setting for mapping of "RTE_RESOURCE()" functionality (for all cases except real resource required in Rte_Lib) */
#define RTE_RESOURCE_IMPL                                       RTE_RESOURCE_IMPL_RB_CORELOCAL_INTLOCK

/* Bosch specific switch to set the Rte_Suspend/ResumeOS and ALL interrupts locks: 
   Mapping to COMMON lock is strongly recommended in multicore systems */
    
#define RTE_SUSPEND_RESUME_OS_INTERRUPTS_IMPL_INTLOCK           1  /* = Usage of OS service "SuspendOSInterrupts() / "ResumeOSInterrupts()" (Orig. RTA-RTE setting, OK for SingleCore)*/
#define RTE_SUSPEND_RESUME_OS_INTERRUPTS_IMPL_RB_COMMON_LOCK    2  /* = Usage of OS service "rba_BswSrv_GetLockCommon() / "rba_BswSrv_ReleaseLockCommon()". This is an int lock + spin lock */

#define RTE_SUSPEND_RESUME_ALL_INTERRUPTS_IMPL_INTLOCK          1  /* = Usage of OS service "SuspendAllInterrupts() / "ResumeAllInterrupts()" (Orig. RTA-RTE setting, OK for SingleCore)*/
#define RTE_SUSPEND_RESUME_ALL_INTERRUPTS_IMPL_RB_COMMON_LOCK   2  /* = Usage of OS service "rba_BswSrv_GetLockCommon() / "rba_BswSrv_ReleaseLockCommon()". This is an int lock + spin lock */

/* Settings for mapping RTE_SUSPEND/RESUME OS and ALL functionality */
#define RTE_SUSPEND_RESUME_OS_INTERRUPTS_IMPL                   RTE_SUSPEND_RESUME_OS_INTERRUPTS_IMPL_RB_COMMON_LOCK
#define RTE_SUSPEND_RESUME_ALL_INTERRUPTS_IMPL                  RTE_SUSPEND_RESUME_ALL_INTERRUPTS_IMPL_RB_COMMON_LOCK

/*todo: sde4kor, workaround used for event triggered task needed in MicroPF,
Rte doesn't generate task body instead a function Rte_task_Cont_SITF_Task_5ms is generated due to rtarte command line option --os-task-as-function used in mdg1*/
#ifndef SITF_Task_5ms
#define SITF_Task_5ms                                  OS_5ms_Task
#endif /*Cont_SITF_Task_5ms*/

/* mor2abt, 13.01.2014: workaround because RTE generator adds BSW module short name in front of entry name when entry name
 * does not contain an underscore "_"
 * here RSSOEXTRACT is the short name
 */
#define RSSOEXTRACT_intIndicateOsIniHasFinished     intIndicateOsIniHasFinished
#define RSSOEXTRACT_ProcessBswInit                  ProcessBswInit

/*
 **********************************************************************************************************************
 * Type definitions
 **********************************************************************************************************************
*/


/*
 **********************************************************************************************************************
 * Variables
 **********************************************************************************************************************
*/


/*
 **********************************************************************************************************************
 * Extern declarations
 **********************************************************************************************************************
*/

#endif /* RTE_USERCFG_H */



/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * 14.09.00_COMMON; 0     21.08.2014 NNR6KOR
 *   GIT to BASD Transfer:
 *   Tag: BASD_TRANSFER_14.09.00#1
 *   SHA1 Id:5149885dabb89dcf8fd64b2a2b44194e48864615
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:Rte_UserCfg$
 **********************************************************************************************************************
</BASDKey>*/

