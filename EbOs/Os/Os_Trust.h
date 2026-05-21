/*
 * This is Os_Trust.h Version 1.01 (c) ETAS GbmH 2014
 * It is a file shipped by ETAS independently of RTA-OS, to provide customers
 * with a target-independent way to manage the trust status of running code.
 * It is only applicable when there are untrusted OS Applications in the
 * configuration because RTA-OS will omit trust-support APIs when they are not
 * needed.
 *
 * Usage:
 *   OS_RUNNING_CODE_IS_TRUSTED() returns non-zero (TRUE) if the calling code is trusted.
 *   OS_RUNNING_CODE_IS_UNTRUSTED() returns non-zero (TRUE) if the calling code is untrusted.
 *   OS_SET_UNTRUSTED_MODE() sets the calling code to untrusted mode. Only use this when trusted.
 *   OS_SET_TRUSTED_MODE() sets the calling code to trusted mode.
 *
 */

#include "Os.h"

/* [MISRA 2004 Rule 19.7] */ /*lint -estring(961, OS_RUNNING_CODE_IS_TRUSTED, OS_RUNNING_CODE_IS_UNTRUSTED, OS_SET_UNTRUSTED_MODE, OS_SET_TRUSTED_MODE) */

#if defined(OS_TARGET_TRICOREHIGHTEC) || defined(OS_TARGET_TRICORETASKING)

  /* TriCore */
  #define OS_RUNNING_CODE_IS_TRUSTED()   ((OS_MFCR(0xFE04) & 0x800U) != 0U)
  #define OS_RUNNING_CODE_IS_UNTRUSTED() ((OS_MFCR(0xFE04) & 0x800U) == 0U)
  #define OS_SET_UNTRUSTED_MODE()        OS_DSYNC(); OS_MTCR(0xfe04, OS_TRICORE_UNTRUSTED_MASK | (OS_MFCR(0xfe04) & 0xFFFFF3FFU)); OS_ISYNC()
  #define OS_SET_TRUSTED_MODE()          OS_SYSCALL(0)

#elif defined(__TMS470__)

  /* TMSx70TI */
  extern FUNC(Os_tmaskType, OS_CODE) Os_CPUMode(void);
  extern FUNC(void, OS_CODE) Os_SetTrust(Os_tmaskType mode);
  extern FUNC(void, OS_CODE) Os_SetUntrusted(void);
  extern FUNC(Os_tmaskType, OS_CODE) Os_SetTrusted(void);

  #define OS_RUNNING_CODE_IS_TRUSTED()   ((Os_CPUMode() != 0x10U))
  #define OS_RUNNING_CODE_IS_UNTRUSTED() ((Os_CPUMode() == 0x10U))
  #define OS_SET_UNTRUSTED_MODE()        Os_SetUntrusted()
  #define OS_SET_TRUSTED_MODE()          Os_SetTrusted()

#elif defined(_HIGHTEC_C_PPCE200HIGHTEC_)

  /* PPCe200HighTec */
  #define OS_RUNNING_CODE_IS_TRUSTED()   (!OS_SYSCALL(4U))
  #define OS_RUNNING_CODE_IS_UNTRUSTED() (OS_SYSCALL(4U))
  #define OS_SET_UNTRUSTED_MODE()        OS_MTMSR(OS_MFMSR() | 0x4000U)
  #define OS_SET_TRUSTED_MODE()          (void)OS_SYSCALL(2U)

#elif defined(_DIAB_TOOL) && defined(__ppc)

  /* PPCe200WR */
  #define OS_RUNNING_CODE_IS_TRUSTED()   (!OS_SYSCALL(4U))
  #define OS_RUNNING_CODE_IS_UNTRUSTED() (OS_SYSCALL(4U))
  #define OS_SET_UNTRUSTED_MODE()        OS_MTMSR(OS_MFMSR() | 0x4000U)
  #define OS_SET_TRUSTED_MODE()          (void)OS_SYSCALL(2U)

#elif defined(__ghs__) && defined(__ppc__)

  /* PPCe200GHS */
  #define OS_RUNNING_CODE_IS_TRUSTED()   (!OS_SYSCALL(4U))
  #define OS_RUNNING_CODE_IS_UNTRUSTED() (OS_SYSCALL(4U))
  #define OS_SET_UNTRUSTED_MODE()        OS_MTMSR(OS_MFMSR() | 0x4000U)
  #define OS_SET_TRUSTED_MODE()          (void)OS_SYSCALL(2U)

#elif defined(OS_TARGET_ZYNQRVDS)

  /* ZYNQRVDS */
  #define OS_RUNNING_CODE_IS_TRUSTED()   ((Os_CPSR_val & 0x1FU) != 0x10U)
  #define OS_RUNNING_CODE_IS_UNTRUSTED() ((Os_CPSR_val & 0x1FU) == 0x10U)
  #define OS_SET_UNTRUSTED_MODE()        (Os_CPSR_val &= ~0xFU)
  #define OS_SET_TRUSTED_MODE()          Os_trigger_SVC()

#elif defined(OS_TARGET_STV0991ARM)

  /* STV0991ARM */
  #define OS_RUNNING_CODE_IS_TRUSTED()   ((Os_CPSR_val & 0x1FU) != 0x10U)
  #define OS_RUNNING_CODE_IS_UNTRUSTED() ((Os_CPSR_val & 0x1FU) == 0x10U)
  #define OS_SET_UNTRUSTED_MODE()        (Os_CPSR_val &= ~0xFU)
  #define OS_SET_TRUSTED_MODE()          Os_trigger_SVC()

#elif defined(VRTA_win) || defined(VRTA_ux)

  /* VRTA */
  extern boolean Os_Running_Code_Is_Trusted(void);
  extern boolean Os_Running_Code_Is_Untrusted(void);
  extern void Os_SetUntrusted(void);
  extern void Os_SetTrusted(void);

  #define OS_RUNNING_CODE_IS_TRUSTED()   Os_Running_Code_Is_Trusted()
  #define OS_RUNNING_CODE_IS_UNTRUSTED() Os_Running_Code_Is_Untrusted()
  #define OS_SET_UNTRUSTED_MODE()        Os_SetUntrusted()
  #define OS_SET_TRUSTED_MODE()          Os_SetTrusted()

#elif defined(OS_TARGET_CORTEXM)

  /* All CortexM ports. */
  extern boolean Os_Running_Code_Is_Trusted(void);
  extern void Os_Set_Untrusted_Mode(void);
  extern void Os_Set_Trusted_Mode(void);

  #define OS_RUNNING_CODE_IS_TRUSTED()   Os_Running_Code_Is_Trusted()
  #define OS_RUNNING_CODE_IS_UNTRUSTED() (!Os_Running_Code_Is_Trusted())
  #define OS_SET_UNTRUSTED_MODE()        Os_Set_Untrusted_Mode()
  #define OS_SET_TRUSTED_MODE()          Os_Set_Trusted_Mode()

#elif defined(OS_TARGET_RH850GHS)

  #define OS_RUNNING_CODE_IS_TRUSTED()   (!Os_CPUMode())
  #define OS_RUNNING_CODE_IS_UNTRUSTED() Os_CPUMode()
  #define OS_SET_UNTRUSTED_MODE()        Os_trap()
  #define OS_SET_TRUSTED_MODE()          Os_trap()

#elif defined(OS_TARGET_FR81SOFTUNE)

  /* FR81Softune. */
  #define OS_RUNNING_CODE_IS_TRUSTED()   (Os_get_um() == 0U)
  #define OS_RUNNING_CODE_IS_UNTRUSTED() (Os_get_um() == 1U)
  #define OS_SET_UNTRUSTED_MODE()        Os_set_untrusted()
  #define OS_SET_TRUSTED_MODE()          asm("  mov ps, r1\n  int #0x40") /*lint !e586 */

#else

  #error "This version of the Os_Trust.h file does not support your target version. Please contact ETAS support."

#endif
