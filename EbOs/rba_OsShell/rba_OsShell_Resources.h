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

#ifndef RBA_OSSHELL_RESOURCES_H
#define RBA_OSSHELL_RESOURCES_H

#include "Os.h"
#include "memlay.h"
#include "rba_OsShell_Cfg.h"

/***********************************************************************************************************************
* Defines/Macros
***********************************************************************************************************************/
#ifdef OS_CORE_ID_0
#define RBA_OSSHELL_CORE_ID_0  OS_CORE_ID_0   /* number of cores > 1  */
#else
#define RBA_OSSHELL_CORE_ID_0  (0U)           /* number of cores == 1 */
#endif

#ifdef OS_CORE_ID_1
#define RBA_OSSHELL_CORE_ID_1  OS_CORE_ID_1   /* number of cores > 1  */
#endif

#ifdef OS_CORE_ID_2
#define RBA_OSSHELL_CORE_ID_2  OS_CORE_ID_2   /* number of cores > 2  */
#endif

#ifdef OS_NUM_CORES
  #define RBA_OSSHELL_NUMBEROFCORES OS_NUM_CORES
#else
  #define RBA_OSSHELL_NUMBEROFCORES 1u
#endif

#define RBA_OSSHELL_RESOURCESRESOLUTION 100u

/********** Stack Limit Configuration **********/
/* Stacks aligned to 32 bytes to avoid collision with first word of the context saving area in the CSA stack for IFX*/
#ifdef RBA_MULTISTACKTRACE_LIMIT2_CONFIGURATION
    #define RBA_MULTISTACTRACE_LIMIT2_PERCENTAGE            RBA_MULTISTACKTRACE_LIMIT2_CONFIGURATION
    #define RBA_MULTISTACTRACE_LIMIT2_STACK_ADDRESS(X)      ((uint32*)(((uint32)(Stack##X##_Start+1) -(((Stack##X##_Size*RBA_MULTISTACTRACE_LIMIT2_PERCENTAGE)/6400)*64))+32))
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
   #define RBA_MULTISTACTRACE_LIMIT2_CSASTACK_ADDRESS(X)    ((uint32*)(((uint32)(CsaStack##X##_Start+1) -(((CsaStack##X##_Size*RBA_MULTISTACTRACE_LIMIT2_PERCENTAGE)/6400)*64))+32))
#endif
#else
    #define RBA_MULTISTACTRACE_LIMIT2_PERCENTAGE            0xFFFF
    #define RBA_MULTISTACTRACE_LIMIT2_STACK_ADDRESS(X)      RBA_MULTISTACKTRACE_LIMIT_NOTUSED
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
   #define RBA_MULTISTACTRACE_LIMIT2_CSASTACK_ADDRESS(X)    RBA_MULTISTACKTRACE_LIMIT_NOTUSED
#endif
#endif

#ifdef RBA_MULTISTACKTRACE_LIMIT3_CONFIGURATION
    #define RBA_MULTISTACTRACE_LIMIT3_PERCENTAGE            RBA_MULTISTACKTRACE_LIMIT3_CONFIGURATION
    #define RBA_MULTISTACTRACE_LIMIT3_STACK_ADDRESS(X)      ((uint32*)(((uint32)(Stack##X##_Start+1) -(((Stack##X##_Size*RBA_MULTISTACTRACE_LIMIT3_PERCENTAGE)/6400)*64))+32))
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
   #define RBA_MULTISTACTRACE_LIMIT3_CSASTACK_ADDRESS(X)    ((uint32*)(((uint32)(CsaStack##X##_Start+1) -(((CsaStack##X##_Size*RBA_MULTISTACTRACE_LIMIT3_PERCENTAGE)/6400)*64))+32))
#endif
#else
    #define RBA_MULTISTACTRACE_LIMIT3_PERCENTAGE            0xFFFF
    #define RBA_MULTISTACTRACE_LIMIT3_STACK_ADDRESS(X)      RBA_MULTISTACKTRACE_LIMIT_NOTUSED
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
   #define RBA_MULTISTACTRACE_LIMIT3_CSASTACK_ADDRESS(X)    RBA_MULTISTACKTRACE_LIMIT_NOTUSED
#endif
#endif

#ifdef RBA_MULTISTACKTRACE_LIMIT4_CONFIGURATION
    #define RBA_MULTISTACTRACE_LIMIT4_PERCENTAGE            RBA_MULTISTACKTRACE_LIMIT4_CONFIGURATION
    #define RBA_MULTISTACTRACE_LIMIT4_STACK_ADDRESS(X)      ((uint32*)(((uint32)(Stack##X##_Start+1) -(((Stack##X##_Size*RBA_MULTISTACTRACE_LIMIT4_PERCENTAGE)/6400)*64))+32))
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
   #define RBA_MULTISTACTRACE_LIMIT4_CSASTACK_ADDRESS(X)    ((uint32*)(((uint32)(CsaStack##X##_Start+1) -(((CsaStack##X##_Size*RBA_MULTISTACTRACE_LIMIT4_PERCENTAGE)/6400)*64))+32))
#endif
#else
    #define RBA_MULTISTACTRACE_LIMIT4_PERCENTAGE            0xFFFF
    #define RBA_MULTISTACTRACE_LIMIT4_STACK_ADDRESS(X)      RBA_MULTISTACKTRACE_LIMIT_NOTUSED
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
   #define RBA_MULTISTACTRACE_LIMIT4_CSASTACK_ADDRESS(X)    RBA_MULTISTACKTRACE_LIMIT_NOTUSED
#endif
#endif

#ifdef RBA_MULTISTACKTRACE_LIMIT5_CONFIGURATION
    #define RBA_MULTISTACTRACE_LIMIT5_PERCENTAGE            RBA_MULTISTACKTRACE_LIMIT5_CONFIGURATION
    #define RBA_MULTISTACTRACE_LIMIT5_STACK_ADDRESS(X)      ((uint32*)(((uint32)(Stack##X##_Start+1) -(((Stack##X##_Size*RBA_MULTISTACTRACE_LIMIT5_PERCENTAGE)/6400)*64))+32))
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
   #define RBA_MULTISTACTRACE_LIMIT5_CSASTACK_ADDRESS(X)    ((uint32*)(((uint32)(CsaStack##X##_Start+2) -(((CsaStack##X##_Size*RBA_MULTISTACTRACE_LIMIT5_PERCENTAGE)/6400)*64))+32))
#endif
#else
    #define RBA_MULTISTACTRACE_LIMIT5_PERCENTAGE            0xFFFF
    #define RBA_MULTISTACTRACE_LIMIT5_STACK_ADDRESS(X)      RBA_MULTISTACKTRACE_LIMIT_NOTUSED
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
   #define RBA_MULTISTACTRACE_LIMIT5_CSASTACK_ADDRESS(X)    RBA_MULTISTACKTRACE_LIMIT_NOTUSED
#endif
#endif

#ifdef RBA_MULTISTACKTRACE_LIMIT6_CONFIGURATION
    #define RBA_MULTISTACTRACE_LIMIT6_PERCENTAGE            RBA_MULTISTACKTRACE_LIMIT6_CONFIGURATION
    #define RBA_MULTISTACTRACE_LIMIT6_STACK_ADDRESS(X)      ((uint32*)(((uint32)(Stack##X##_Start+1) -(((Stack##X##_Size*RBA_MULTISTACTRACE_LIMIT6_PERCENTAGE)/6400)*64))+32))
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
   #define RBA_MULTISTACTRACE_LIMIT6_CSASTACK_ADDRESS(X)    ((uint32*)(((uint32)(CsaStack##X##_Start+1) -(((CsaStack##X##_Size*RBA_MULTISTACTRACE_LIMIT6_PERCENTAGE)/6400)*64))+32))
#endif
#else
    #define RBA_MULTISTACTRACE_LIMIT6_PERCENTAGE            0xFFFF
    #define RBA_MULTISTACTRACE_LIMIT6_STACK_ADDRESS(X)      RBA_MULTISTACKTRACE_LIMIT_NOTUSED
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
   #define RBA_MULTISTACTRACE_LIMIT6_CSASTACK_ADDRESS(X)    RBA_MULTISTACKTRACE_LIMIT_NOTUSED
#endif
#endif

#ifdef RBA_MULTISTACKTRACE_LIMIT7_CONFIGURATION
    #define RBA_MULTISTACTRACE_LIMIT7_PERCENTAGE            RBA_MULTISTACKTRACE_LIMIT7_CONFIGURATION
    #define RBA_MULTISTACTRACE_LIMIT7_STACK_ADDRESS(X)      ((uint32*)(((uint32)(Stack##X##_Start+1) -(((Stack##X##_Size*RBA_MULTISTACTRACE_LIMIT7_PERCENTAGE)/6400)*64))+32))
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
   #define RBA_MULTISTACTRACE_LIMIT7_CSASTACK_ADDRESS(X)    ((uint32*)(((uint32)(CsaStack##X##_Start+1) -(((CsaStack##X##_Size*RBA_MULTISTACTRACE_LIMIT7_PERCENTAGE)/6400)*64))+32))
#endif
#else
    #define RBA_MULTISTACTRACE_LIMIT7_PERCENTAGE            0xFFFF
    #define RBA_MULTISTACTRACE_LIMIT7_STACK_ADDRESS(X)      RBA_MULTISTACKTRACE_LIMIT_NOTUSED
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
   #define RBA_MULTISTACTRACE_LIMIT7_CSASTACK_ADDRESS(X)    RBA_MULTISTACKTRACE_LIMIT_NOTUSED
#endif
#endif

/********** Stack0 parameters **********/
RBA_MEMLAY_USE_LABEL (extern uint32, __ASW_STACK0_START[]);
RBA_MEMLAY_USE_LABEL (extern uint32, __ASW_STACK0_INIT[]);
RBA_MEMLAY_USE_LABEL (extern uint32, __RBA_MULTISTACKTRACE_UNDERFLOW0[]);
#define Stack0_StackId     (0u)
#define Stack0_CoreId      ((uint32)RBA_OSSHELL_CORE_ID_0)
#define Stack0_Start       ((uint32*)__ASW_STACK0_INIT-1) // 1 = 4 byte word
#define Stack0_End         ((uint32*)__ASW_STACK0_START)
#define Stack0_Size        (RBA_MEMLAY_STACK_CPU0)
#define Stack0_Limit0      ((uint32*)__ASW_STACK0_START)  // Overflow
#define Stack0_Limit1      ((uint32*)__RBA_MULTISTACKTRACE_UNDERFLOW0)   // Underflow
#define Stack0_Limit2      RBA_MULTISTACTRACE_LIMIT2_STACK_ADDRESS(0)
#define Stack0_Limit3      RBA_MULTISTACTRACE_LIMIT3_STACK_ADDRESS(0)
#define Stack0_Limit4      RBA_MULTISTACTRACE_LIMIT4_STACK_ADDRESS(0)
#define Stack0_Limit5      RBA_MULTISTACTRACE_LIMIT5_STACK_ADDRESS(0)
#define Stack0_Limit6      RBA_MULTISTACTRACE_LIMIT6_STACK_ADDRESS(0)
#define Stack0_Limit7      RBA_MULTISTACTRACE_LIMIT7_STACK_ADDRESS(0)

/********** Stack1 parameters **********/
#ifdef RBA_OSSHELL_CORE_ID_1
  RBA_MEMLAY_USE_LABEL (extern uint32, __ASW_STACK1_START[]);
  RBA_MEMLAY_USE_LABEL (extern uint32, __ASW_STACK1_INIT[]);
  RBA_MEMLAY_USE_LABEL (extern uint32, __RBA_MULTISTACKTRACE_UNDERFLOW1[]);
  #define Stack1_StackId     (1u)
  #define Stack1_CoreId      ((uint32)RBA_OSSHELL_CORE_ID_1)
  #define Stack1_Start       ((uint32*)__ASW_STACK1_INIT-1) // 1 = 4 byte word
  #define Stack1_End         ((uint32*)__ASW_STACK1_START)
  #define Stack1_Size        (RBA_MEMLAY_STACK_CPU1)
  #define Stack1_Limit0      ((uint32*)__ASW_STACK1_START)  // Overflow
  #define Stack1_Limit1      ((uint32*)__RBA_MULTISTACKTRACE_UNDERFLOW1)   // Underflow
  #define Stack1_Limit2      RBA_MULTISTACTRACE_LIMIT2_STACK_ADDRESS(1)
  #define Stack1_Limit3      RBA_MULTISTACTRACE_LIMIT3_STACK_ADDRESS(1)
  #define Stack1_Limit4      RBA_MULTISTACTRACE_LIMIT4_STACK_ADDRESS(1)
  #define Stack1_Limit5      RBA_MULTISTACTRACE_LIMIT5_STACK_ADDRESS(1)
  #define Stack1_Limit6      RBA_MULTISTACTRACE_LIMIT6_STACK_ADDRESS(1)
  #define Stack1_Limit7      RBA_MULTISTACTRACE_LIMIT7_STACK_ADDRESS(1)

#else
  #define Stack1_StackId     (1u)
  //this core was not configured
  #define Stack1_CoreId      RBA_MULTISTACKTRACE_COREID_NOTUSED
  #define Stack1_Start       ((uint32*)0)
  #define Stack1_End         ((uint32*)0)
  #define Stack1_Limit0      ((uint32*)0)
  #define Stack1_Limit1      ((uint32*)0)
  #define Stack1_Limit2      ((uint32*)0)
  #define Stack1_Limit3      ((uint32*)0)
  #define Stack1_Limit4      ((uint32*)0)
  #define Stack1_Limit5      ((uint32*)0)
  #define Stack1_Limit6      ((uint32*)0)
  #define Stack1_Limit7      ((uint32*)0)

#endif

/********** Stack2 parameters **********/
#ifdef RBA_OSSHELL_CORE_ID_2
  RBA_MEMLAY_USE_LABEL (extern uint32, __ASW_STACK2_START[]);
  RBA_MEMLAY_USE_LABEL (extern uint32, __ASW_STACK2_INIT[]);
  RBA_MEMLAY_USE_LABEL (extern uint32, __RBA_MULTISTACKTRACE_UNDERFLOW2[]);
  #define Stack2_StackId     (2u)
  #define Stack2_CoreId      ((uint32)RBA_OSSHELL_CORE_ID_2)
  #define Stack2_Start       ((uint32*)__ASW_STACK2_INIT-1) // 1 = 4 byte word
  #define Stack2_End         ((uint32*)__ASW_STACK2_START)
  #define Stack2_Size        (RBA_MEMLAY_STACK_CPU2)
  #define Stack2_Limit0      ((uint32*)__ASW_STACK2_START)  // Overflow
  #define Stack2_Limit1      ((uint32*)__RBA_MULTISTACKTRACE_UNDERFLOW2)   // Underflow
  #define Stack2_Limit2      RBA_MULTISTACTRACE_LIMIT2_STACK_ADDRESS(2)
  #define Stack2_Limit3      RBA_MULTISTACTRACE_LIMIT3_STACK_ADDRESS(2)
  #define Stack2_Limit4      RBA_MULTISTACTRACE_LIMIT4_STACK_ADDRESS(2)
  #define Stack2_Limit5      RBA_MULTISTACTRACE_LIMIT5_STACK_ADDRESS(2)
  #define Stack2_Limit6      RBA_MULTISTACTRACE_LIMIT6_STACK_ADDRESS(2)
  #define Stack2_Limit7      RBA_MULTISTACTRACE_LIMIT7_STACK_ADDRESS(2)

#else
  #define Stack2_StackId     (2u)
  //this core was not configured
  #define Stack2_CoreId      RBA_MULTISTACKTRACE_COREID_NOTUSED
  #define Stack2_Start       ((uint32*)0)
  #define Stack2_End         ((uint32*)0)
  #define Stack2_Limit0      ((uint32*)0)
  #define Stack2_Limit1      ((uint32*)0)
  #define Stack2_Limit2      ((uint32*)0)
  #define Stack2_Limit3      ((uint32*)0)
  #define Stack2_Limit4      ((uint32*)0)
  #define Stack2_Limit5      ((uint32*)0)
  #define Stack2_Limit6      ((uint32*)0)
  #define Stack2_Limit7      ((uint32*)0)
#endif

#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)

    /********** CsaStack0 parameters **********/
    RBA_MEMLAY_USE_LABEL (extern uint32, __RBA_MULTISTACKTRACE_CSA0_END[]);
    RBA_MEMLAY_USE_LABEL (extern uint32, __RBA_MULTISTACKTRACE_CSA0_START[]);
    #define CsaStack0_StackId     (3u)
    #define CsaStack0_CoreId      ((uint32)RBA_OSSHELL_CORE_ID_0)
    #define CsaStack0_Start       ((uint32*)__RBA_MULTISTACKTRACE_CSA0_START-1)
    #define CsaStack0_End         ((uint32*)__RBA_MULTISTACKTRACE_CSA0_END)
    #define CsaStack0_Size        (RBA_MEMLAY_NUM_CSA_CPU0*64u)
    #define CsaStack0_Limit0      RBA_MULTISTACKTRACE_LIMIT_NOTUSED
    #define CsaStack0_Limit1      RBA_MULTISTACKTRACE_LIMIT_NOTUSED
    #define CsaStack0_Limit2      RBA_MULTISTACTRACE_LIMIT2_CSASTACK_ADDRESS(0)
    #define CsaStack0_Limit3      RBA_MULTISTACTRACE_LIMIT3_CSASTACK_ADDRESS(0)
    #define CsaStack0_Limit4      RBA_MULTISTACTRACE_LIMIT4_CSASTACK_ADDRESS(0)
    #define CsaStack0_Limit5      RBA_MULTISTACTRACE_LIMIT5_CSASTACK_ADDRESS(0)
    #define CsaStack0_Limit6      RBA_MULTISTACTRACE_LIMIT6_CSASTACK_ADDRESS(0)
    #define CsaStack0_Limit7      RBA_MULTISTACTRACE_LIMIT7_CSASTACK_ADDRESS(0)

    #define CsaStack0_SkipAddressScan &rba_OsShell_SkipAddressScan

    /********** CsaStack1 parameters **********/
    #ifdef RBA_OSSHELL_CORE_ID_1
      RBA_MEMLAY_USE_LABEL (extern uint32, __RBA_MULTISTACKTRACE_CSA1_END[]);
      RBA_MEMLAY_USE_LABEL (extern uint32, __RBA_MULTISTACKTRACE_CSA1_START[]);
      #define CsaStack1_StackId     (4u)
      #define CsaStack1_CoreId      ((uint32)RBA_OSSHELL_CORE_ID_1)
      #define CsaStack1_Start       ((uint32*)__RBA_MULTISTACKTRACE_CSA1_START-1)
      #define CsaStack1_End         ((uint32*)__RBA_MULTISTACKTRACE_CSA1_END)
      #define CsaStack1_Size        (RBA_MEMLAY_NUM_CSA_CPU1*64u)
      #define CsaStack1_Limit0      RBA_MULTISTACKTRACE_LIMIT_NOTUSED
      #define CsaStack1_Limit1      RBA_MULTISTACKTRACE_LIMIT_NOTUSED
      #define CsaStack1_Limit2      RBA_MULTISTACTRACE_LIMIT2_CSASTACK_ADDRESS(1)
      #define CsaStack1_Limit3      RBA_MULTISTACTRACE_LIMIT3_CSASTACK_ADDRESS(1)
      #define CsaStack1_Limit4      RBA_MULTISTACTRACE_LIMIT4_CSASTACK_ADDRESS(1)
      #define CsaStack1_Limit5      RBA_MULTISTACTRACE_LIMIT5_CSASTACK_ADDRESS(1)
      #define CsaStack1_Limit6      RBA_MULTISTACTRACE_LIMIT6_CSASTACK_ADDRESS(1)
      #define CsaStack1_Limit7      RBA_MULTISTACTRACE_LIMIT7_CSASTACK_ADDRESS(1)

      #define CsaStack1_SkipAddressScan &rba_OsShell_SkipAddressScan
    #else
      #define CsaStack1_StackId     (4u)
	  //this core was not configured
      #define CsaStack1_CoreId      RBA_MULTISTACKTRACE_COREID_NOTUSED
      #define CsaStack1_Start       ((uint32*)0)
      #define CsaStack1_End         ((uint32*)0)
      #define CsaStack1_Limit0      ((uint32*)0)
      #define CsaStack1_Limit1      ((uint32*)0)
      #define CsaStack1_Limit2      ((uint32*)0)
      #define CsaStack1_Limit3      ((uint32*)0)
      #define CsaStack1_Limit4      ((uint32*)0)
      #define CsaStack1_Limit5      ((uint32*)0)
      #define CsaStack1_Limit6      ((uint32*)0)
      #define CsaStack1_Limit7      ((uint32*)0)

      #define CsaStack1_SkipAddressScan RBA_MULTISTACKTRACE_CBK_NOTUSED
    #endif

    /********** CsaStack2 parameters **********/
    #ifdef RBA_OSSHELL_CORE_ID_2
      RBA_MEMLAY_USE_LABEL (extern uint32, __RBA_MULTISTACKTRACE_CSA2_END[]);
      RBA_MEMLAY_USE_LABEL (extern uint32, __RBA_MULTISTACKTRACE_CSA2_START[]);
      #define CsaStack2_StackId     (5u)
      #define CsaStack2_CoreId      ((uint32)RBA_OSSHELL_CORE_ID_2)
      #define CsaStack2_Start       ((uint32*)__RBA_MULTISTACKTRACE_CSA2_START-1)
      #define CsaStack2_End         ((uint32*)__RBA_MULTISTACKTRACE_CSA2_END)
      #define CsaStack2_Size        (RBA_MEMLAY_NUM_CSA_CPU2*64u)
      #define CsaStack2_Limit0      RBA_MULTISTACKTRACE_LIMIT_NOTUSED
      #define CsaStack2_Limit1      RBA_MULTISTACKTRACE_LIMIT_NOTUSED
      #define CsaStack2_Limit2      RBA_MULTISTACTRACE_LIMIT2_CSASTACK_ADDRESS(2)
      #define CsaStack2_Limit3      RBA_MULTISTACTRACE_LIMIT3_CSASTACK_ADDRESS(2)
      #define CsaStack2_Limit4      RBA_MULTISTACTRACE_LIMIT4_CSASTACK_ADDRESS(2)
      #define CsaStack2_Limit5      RBA_MULTISTACTRACE_LIMIT5_CSASTACK_ADDRESS(2)
      #define CsaStack2_Limit6      RBA_MULTISTACTRACE_LIMIT6_CSASTACK_ADDRESS(2)
      #define CsaStack2_Limit7      RBA_MULTISTACTRACE_LIMIT7_CSASTACK_ADDRESS(2)

      #define CsaStack2_SkipAddressScan &rba_OsShell_SkipAddressScan
    #else
      #define CsaStack2_StackId     (5u)
	  //this core was not configured
      #define CsaStack2_CoreId      RBA_MULTISTACKTRACE_COREID_NOTUSED
      #define CsaStack2_Start       ((uint32*)0)
      #define CsaStack2_End         ((uint32*)0)
      #define CsaStack2_Limit0      ((uint32*)0)
      #define CsaStack2_Limit1      ((uint32*)0)
      #define CsaStack2_Limit2      ((uint32*)0)
      #define CsaStack2_Limit3      ((uint32*)0)
      #define CsaStack2_Limit4      ((uint32*)0)
      #define CsaStack2_Limit5      ((uint32*)0)
      #define CsaStack2_Limit6      ((uint32*)0)
      #define CsaStack2_Limit7      ((uint32*)0)
      #define CsaStack2_SkipAddressScan RBA_MULTISTACKTRACE_CBK_NOTUSED
    #endif

#endif

#define RBA_OSSHELL_START_SEC_CODE
#include "rba_OsShell_MemMap.h"

/*********************************************************************/
/**                      rba_OsShell_StartupResources               **/
/** Must be called before StartOs()                                 **/
/*********************************************************************/
void rba_OsShell_StartupResources(void);

#if (RBA_OSSHELL_RESOURCESWITCH == RBA_OSSHELL_RESOURCESWITCH_ON)

/*********************************************************************/
/** rba_OsShell_ScanCoreLocalStacks_Proc                            **/
/** This function must be called periodically on each core.         **/
/** Period recommendation: 10ms to 20ms                             **/
/** Reason: At each function call, one word of the stack will be    **/
/** checked (see also documentation of rba_MultiStackTrace). To     **/
/** reach a first valid result, a "fast" period should be chosen.   **/
/*********************************************************************/
void rba_OsShell_ScanCoreLocalStacks_Proc(void);

/*********************************************************************/
/**                rba_OsShell_GetStackInfo_Proc                    **/
/** Must be called periodically on one core                         **/
/** Period recommendation: 10ms to 20ms                             **/
/** Reason: This process must be scheduled in a fast period because **/
/** it checks the configured checkwords on the stack                **/
/** (quick error reaction).                                         **/
/*********************************************************************/
void rba_OsShell_GetStackInfo_Proc(void);

/*********************************************************************/
/** rba_OsShell_GetRuntimeInfo_Proc                                 **/
/** Must be called periodically on one core                         **/
/** Period recommendation: slowest                                  **/
/** Reason:This process monitors the CPU load. As it is calculated  **/
/** based on the slowest period, it makes more sense to schedule it **/
/** in this period.                                                 **/
/*********************************************************************/
void rba_OsShell_GetRuntimeInfo_Proc(void);

/*********************************************************************/
/**                   rba_OsShell_SkipAddressScan                   **/
/** Only for IFX                                                    **/
/** Hide the addresses which are multiple of 64 (CSA stack)         **/
/*********************************************************************/
boolean rba_OsShell_SkipAddressScan(const uint32* addr);

/*********************************************************************/
/**                rba_Runtime_GetCurrentCycleMaxLoad               **/
/** DGS specific function to get the maximum load in current cycle  **/
/** Valid CoreId values: RBA_OSSHELL_CORE_ID_0,                     **/
/**                      RBA_OSSHELL_CORE_ID_1,                     **/
/**                      RBA_OSSHELL_CORE_ID_2                      **/
/*********************************************************************/
uint16 rba_Runtime_GetCurrentCycleMaxLoad(uint32 CoreId);

/*********************************************************************/
/**                rba_Runtime_GetLifeTimeMaxLoad                   **/
/** DGS specific function to get the maximum load (lifetime)        **/
/** Valid CoreId values: RBA_OSSHELL_CORE_ID_0,                     **/
/**                      RBA_OSSHELL_CORE_ID_1,                     **/
/**                      RBA_OSSHELL_CORE_ID_2                      **/
/*********************************************************************/
uint16 rba_Runtime_GetLifeTimeMaxLoad(uint32 CoreId);

/*********************************************************************/
/**                rba_Runtime_ResetLifeTimeMaxLoad                 **/
/** DGS specific function to reset the maximum load(lifetime)       **/
/*********************************************************************/
void rba_Runtime_ResetLifeTimeMaxLoad(void);

/*********************************************************************/
/**               rba_Runtime_ResetCurrentCycleMaxLoad              **/
/** DGS specific function to reset the maximum load in curr. cycle  **/
/*********************************************************************/
void rba_Runtime_ResetCurrentCycleMaxLoad(void);

/*********************************************************************/
/**                rba_MultiStackTrace_GetCurrentCycleMaxUsage      **/
/** DGS specific function to get the maximum usage in current cycle **/
/** Valid StackId values: Stack0_StackId,                           **/
/**                       Stack1_StackId,                           **/
/**                       Stack2_StackId                            **/
/**                       CsaStack0_StackId (IFX only),             **/
/**                       CsaStack1_StackId (IFX only),             **/
/**                       CsaStack2_StackId (IFX only),             **/
/*********************************************************************/
uint16 rba_MultiStackTrace_GetCurrentCycleMaxUsage(uint32 StackId);

/*********************************************************************/
/**                rba_MultiStackTrace_GetLifeTimeMaxUsage          **/
/** DGS specific function to get the maximum usage (lifetime)       **/
/** Valid StackId values: Stack0_StackId,                           **/
/**                       Stack1_StackId,                           **/
/**                       Stack2_StackId                            **/
/**                       CsaStack0_StackId (IFX only),             **/
/**                       CsaStack1_StackId (IFX only),             **/
/**                       CsaStack2_StackId (IFX only),             **/
/*********************************************************************/
uint16 rba_MultiStackTrace_GetLifeTimeMaxUsage(uint32 StackId);

/*********************************************************************/
/**                rba_MultiStackTrace_ResetLifeTimeMaxUsage        **/
/** DGS specific function to reset the maximum usage (lifetime)     **/
/*********************************************************************/
void rba_MultiStackTrace_ResetLifeTimeMaxUsage(void);
#endif

/*********************************************************************/
/**               rba_OsShell_SysLoadCat1CorrStart                  **/
/** DGS specific function                                           **/
/*********************************************************************/
void rba_OsShell_RuntimeCat1CorrStart(boolean ActiveCat1Corr);

/*********************************************************************/
/**                rba_OsShell_SysLoadCat1CorrEnd                   **/
/** DGS specific function                                           **/
/*********************************************************************/
void rba_OsShell_RuntimeCat1CorrEnd(boolean ActiveCat1Corr);

/*********************************************************************/
/**                rba_OsShell_SysLoadCat1Corr_Init                 **/
/** Init proc for the DGS ISR cat1 Correction of the SystemLoad     **/
/*********************************************************************/
void rba_OsShell_RuntimeCat1Corr_Init(void);

/*********************************************************************/
/**                   rba_OsShell_Runtime_Init                      **/
/** DGS specific capsule for rba_Runtime_Init()                     **/
/*********************************************************************/
void rba_OsShell_Runtime_Init(void);

/*********************************************************************/
/**                   rba_OsShell_Runtime_MainFunc                  **/
/** DGS specific capsule for rba_Runtime_MainFunction()             **/
/*********************************************************************/
void rba_OsShell_Runtime_MainFunc(void);

/*********************************************************************/
/**                   rba_OsShell_SwTrace_MainFunc                  **/
/** DGS specific capsule for rba_SwTrace_MainFunction()             **/
/*********************************************************************/
void rba_OsShell_SwTrace_MainFunc(void);

/*********************************************************************/
/**                   rba_OsShell_SwTrace_BgFunc                    **/
/** DGS specific capsule for rba_SwTrace_BgFunction()               **/
/*********************************************************************/
void rba_OsShell_SwTrace_BgFunc(void);

#define RBA_OSSHELL_STOP_SEC_CODE
#include "rba_OsShell_MemMap.h"

#if (RBA_OSSHELL_RESOURCESWITCH == RBA_OSSHELL_RESOURCESWITCH_ON)
// rba_MultiStackTrace_LifeTimeMaxUsage_User<x>     : max stack usage over life time for a given stack by User<0,1,...>
// rba_MultiStackTrace_CurrentCycleMaxUsage_User<x> : max stack usage over current cycle for a given stack by User<0,1,...>
// rba_Runtime_LifeTimeMax_Core<x>                  : max runtime over life time for a given core<0,1,...>
// rba_Runtime_CurrentCycleMax_Core<x>              : max runtime over current cycle for a given core<0,1,...>

#define RBA_OSSHELL_START_SEC_NVMVAR_16
#include "rba_OsShell_MemMap.h"
// Core0 data
extern uint16 rba_MultiStackTrace_LifeTimeMaxUsage_User0;
extern uint16 rba_Runtime_LifeTimeMax_Core0;

#if (RBA_OSSHELL_NUMBEROFCORES > 1)
// Core1 data
extern uint16 rba_MultiStackTrace_LifeTimeMaxUsage_User1;
extern uint16 rba_Runtime_LifeTimeMax_Core1;

#if (RBA_OSSHELL_NUMBEROFCORES > 2)
// Core2 data
extern uint16 rba_MultiStackTrace_LifeTimeMaxUsage_User2;
extern uint16 rba_Runtime_LifeTimeMax_Core2;
#endif
#endif

// if IFX is used, the CSA stack must be also monitored
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
// Csa0 stack data
extern uint16 rba_MultiStackTrace_LifeTimeMaxUsage_CSA0;

#if (RBA_OSSHELL_NUMBEROFCORES > 1)
// Csa1 stack data
extern uint16 rba_MultiStackTrace_LifeTimeMaxUsage_CSA1;

#if (RBA_OSSHELL_NUMBEROFCORES > 2)
// Csa2 stack data
extern uint16 rba_MultiStackTrace_LifeTimeMaxUsage_CSA2;
#endif
#endif
#endif
#define RBA_OSSHELL_STOP_SEC_NVMVAR_16
#include "rba_OsShell_MemMap.h"

#define RBA_OSSHELL_START_SEC_VAR_CLEARED_16
#include "rba_OsShell_MemMap.h"
// Core0 data
extern uint16 rba_MultiStackTrace_CurrentCycleMaxUsage_User0;
extern uint16 rba_Runtime_CurrentCycleMax_Core0;

#if (RBA_OSSHELL_NUMBEROFCORES > 1)
// Core1 data
extern uint16 rba_MultiStackTrace_CurrentCycleMaxUsage_User1;
extern uint16 rba_Runtime_CurrentCycleMax_Core1;

#if (RBA_OSSHELL_NUMBEROFCORES > 2)
// Core2 data
extern uint16 rba_MultiStackTrace_CurrentCycleMaxUsage_User2;
extern uint16 rba_Runtime_CurrentCycleMax_Core2;
#endif
#endif

// if IFX is used, the CSA stack must be also monitored
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
// Csa0 stack data
extern uint16 rba_MultiStackTrace_CurrentCycleMaxUsage_CSA0;

#if (RBA_OSSHELL_NUMBEROFCORES > 1)
// Csa1 stack data
extern uint16 rba_MultiStackTrace_CurrentCycleMaxUsage_CSA1;

#if (RBA_OSSHELL_NUMBEROFCORES > 2)
// Csa2 stack data
extern uint16 rba_MultiStackTrace_CurrentCycleMaxUsage_CSA2;
#endif
#endif
#endif
#define RBA_OSSHELL_STOP_SEC_VAR_CLEARED_16
#include "rba_OsShell_MemMap.h"
#endif //if (RBA_OSSHELL_RESOURCESWITCH == RBA_OSSHELL_RESOURCESWITCH_ON)

#define RBA_OSSHELL_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_OsShell_MemMap.h"
// Interruption counter for each core
extern uint16 rba_OsShell_RuntimeCat1CorrInterruptionCtr_au16[RBA_OSSHELL_NUMBEROFCORES];
#define RBA_OSSHELL_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_OsShell_MemMap.h"

#define RBA_OSSHELL_START_SEC_CLEARED_BOOLEAN
#include "rba_OsShell_MemMap.h"
// global flag for activation of the runtime category 1 correction feature
extern volatile boolean rba_OsShell_RuntimeCat1CorrActivate_b;
#define RBA_OSSHELL_STOP_SEC_CLEARED_BOOLEAN
#include "rba_OsShell_MemMap.h"

#endif
/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
