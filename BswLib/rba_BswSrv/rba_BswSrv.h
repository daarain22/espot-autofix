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


#ifndef RBA_BSWSRV_H
#define RBA_BSWSRV_H

/*
 * important note about Core numbering scheme:
 * ============================================
 * IFX physical         JDP physical        Logical (OS)        Core usage
 * core numbering       core numbering      core numbering
 * -------------------------------------------------------------------------------
 *      0                    2                   0              BSW + boot
 *      1                    0                   1              ASW + Checker core
 *      2                    1                   2              ASW
 * -------------------------------------------------------------------------------
 *
 * For Device2, the logical core #2 is missing
 * For Device1, the only core is numbered "physical core #0" for both IFX and JDP. This reduces resource consumption.
 * Both scheduling and memory layout use the logical numbering scheme.
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "Std_Types.h"
#include "rba_BswSrv_Cfg.h"

#ifndef RBA_BSWSRV_CFG_KNOWN_MACHINE_FAM
#  error "RBA_BSWSRV_CFG_KNOWN_MACHINE_FAM is missing in rba_BswSrv_Cfg.h"
#endif

#if(RBA_BSWSRV_CFG_KNOWN_MACHINE_FAM)
#  include "rba_Reg.h" /* required for machine family */
#  if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
#    ifdef RBA_BSWSRV_CFG_HSM_CORE
#      include "rba_RegHsm.h" /* HSM uses special reg headers and its own special core */
#    else
#      include RBA_REG_CSFR_H     /* required for rba_BswSrv_GetPhysCore() */
#    endif
#  elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
#    ifdef RBA_BSWSRV_CFG_HSM_CORE
#      include "rba_RegHsm.h" /* HSM uses special reg headers and its own special core */
#    endif
#    include RBA_REG_SPR_H      /* required for rba_BswSrv_GetPhysCore() */
#  endif
#endif

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
/* Vendor and module identification */
#define RBA_BSWSRV_VENDOR_ID   (6)
#define RBA_BSWSRV_MODULE_ID   (255)
#define RBA_BSWSRV_INSTANCE_ID (0)

/* Module version information */
#define RBA_BSWSRV_SW_MAJOR_VERSION (3)
#define RBA_BSWSRV_SW_MINOR_VERSION (0)
#define RBA_BSWSRV_SW_PATCH_VERSION (0)

// for testing purposes only
//#define RBA_BSWSRV_PRV_C_IMPL
//#define RBA_BSWSRV_PRV_C_LOCK
//#define RBA_BSWSRV_PRV_SWAP_LOCK

/************************* Defines depending on machine family ************************************/
#if(RBA_BSWSRV_CFG_KNOWN_MACHINE_FAM)

/* set define for activation of CPU architecture specific implementations */
#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
#  define RBA_BSWSRV_PRV_POWER_ARCH
#elif (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
#  ifdef RBA_BSWSRV_CFG_HSM_CORE
#    define RBA_BSWSRV_PRV_ARM_ARCH
#  else
#    define RBA_BSWSRV_PRV_IFX_ARCH
#  endif
#else
#  error "Machine family is not supported"
#endif

/* set define for activation of ASM optimizations where also a C implementations exists. */
#ifndef RBA_BSWSRV_PRV_C_IMPL
#  if defined(RBA_BSWSRV_PRV_POWER_ARCH)
#    define RBA_BSWSRV_PRV_POWER_ASM
#  elif defined(RBA_BSWSRV_PRV_ARM_ARCH)
#    define RBA_BSWSRV_PRV_ARM_ASM
#  elif defined(RBA_BSWSRV_PRV_IFX_ARCH)
#    define RBA_BSWSRV_PRV_IFX_ASM
#  endif
#endif

#if defined(__GNUC_PATCHLEVEL__)
    /* RBA_BSWSRV_GCC_VERSION is only defined if GNU GCC compiler is used */
    #define RBA_BSWSRV_GCC_VERSION (__GNUC__ * 10000 + __GNUC_MINOR__ * 100 + __GNUC_PATCHLEVEL__)
#elif defined(__TASKING__)
#else
    #error "Compiler is not supported #RBA_BSWSRV_GCC_VERSION"
#endif

/************************* Defines for IFX CPU architecture ***************************************/
#if defined(RBA_BSWSRV_PRV_IFX_ARCH)
/* Note: The parameter "regaddr" in the MFCR and MTCR macros may either
   be specified as a 16-bit constant or as a symbolic name (e.g., $psw).  */
#  if defined(RBA_BSWSRV_GCC_VERSION)
#    if ((RBA_BSWSRV_GCC_VERSION < 40600) || (RBA_BSWSRV_GCC_VERSION >= 40700))
#      error "Compiler version is not supported for IFX"
#    endif
/* To be used with #include RBA_REG_CSFR_H */
#    define RBA_BSWSRV_IFX_MFCR(regaddr)          RBA_BSWSRV_IFX_MFCR_PRV(regaddr)
/* MISRA RULE 1.1,9.1 VIOLATION: statement expression is required by function */
#    define RBA_BSWSRV_IFX_MFCR_PRV(regaddr)      ({ uint32 res; asm volatile ("mfcr %0,"#regaddr : "=d" (res) : : "memory"); res; })
#    define RBA_BSWSRV_IFX_MTCR(regaddr,val)      RBA_BSWSRV_IFX_MTCR_PRV(regaddr,val)
#    define RBA_BSWSRV_IFX_MTCR_PRV(regaddr,val)  asm volatile ("mtcr "#regaddr",%0" : : "d" (val) : "memory")
#    define RBA_BSWSRV_IFX_ISYNC()                asm volatile ("isync" : : : "memory")
#    define RBA_BSWSRV_IFX_DSYNC()                asm volatile ("dsync" : : : "memory")
#    define RBA_BSWSRV_NOP()                      asm volatile ("nop" : : : "memory")

#  elif defined(__TASKING__)
#    define RBA_BSWSRV_IFX_MFCR(regaddr)          RBA_BSWSRV_IFX_MFCR_PRV(regaddr)
#    define RBA_BSWSRV_IFX_MFCR_PRV(regaddr)      ((uint32)__mfcr(regaddr))
#    define RBA_BSWSRV_IFX_MTCR(regaddr,val)      RBA_BSWSRV_IFX_MTCR_PRV(regaddr,val)
#    define RBA_BSWSRV_IFX_MTCR_PRV(regaddr,val)  __mtcr(regaddr,val)
#    define RBA_BSWSRV_IFX_ISYNC()                __isync()
#    define RBA_BSWSRV_IFX_DSYNC()                __dsync()
#    define RBA_BSWSRV_NOP()                      __nop()

#  else
#    error "unsupported compiler for IFX"
#  endif


/************************* Defines for Power CPU architecture *************************************/
#elif defined(RBA_BSWSRV_PRV_POWER_ARCH)
#  ifdef RBA_BSWSRV_GCC_VERSION
#    if ((RBA_BSWSRV_GCC_VERSION < 40600) || (RBA_BSWSRV_GCC_VERSION >= 40700))
#      error "Compiler version is not supported for JDP Power architecture"
#    endif
/* To be used with #include RBA_REG_SPR_H */
#    define RBA_BSWSRV_JDP_MFSPR(regaddr)         RBA_BSWSRV_JDP_MFSPR_PRV(regaddr)
/* MISRA RULE 1.1,9.1 VIOLATION: statement expression is required by function */
#    define RBA_BSWSRV_JDP_MFSPR_PRV(regaddr)     ({ uint32 result; asm volatile ("mfspr %0,%1" : "=r" (result) : "n" (regaddr)); result; })
#    define RBA_BSWSRV_JDP_MTSPR(regaddr,val)     RBA_BSWSRV_JDP_MTSPR_PRV(regaddr,val)
#    define RBA_BSWSRV_JDP_MTSPR_PRV(regaddr,val) asm volatile ("mtspr %0,%1" : : "n" (regaddr), "r" (val))

#    define RBA_BSWSRV_JDP_MFDCR(regaddr)         RBA_BSWSRV_JDP_MFDCR_PRV(regaddr)
/* MISRA RULE 1.1,9.1 VIOLATION: statement expression is required by function */
#    define RBA_BSWSRV_JDP_MFDCR_PRV(regaddr)     ({ uint32 result; asm volatile ("mfdcr %0,%1" : "=r" (result) : "n" (regaddr)); result; })
#    define RBA_BSWSRV_JDP_MTDCR(regaddr,val)     RBA_BSWSRV_JDP_MTDCR_PRV(regaddr,val)
#    define RBA_BSWSRV_JDP_MTDCR_PRV(regaddr,val) asm volatile ("mtdcr %0,%1" : : "n" (regaddr), "r" (val))
#    define RBA_BSWSRV_JDP_ISYNC()                asm volatile ("isync" : : : "memory")
#    define RBA_BSWSRV_JDP_MSYNC()                asm volatile ("msync" : : : "memory")  /* MSYNC is equivalent to ISYNC+MBAR */
#    define RBA_BSWSRV_JDP_MBAR()                 asm volatile ("mbar"  : : : "memory")
#    define RBA_BSWSRV_NOP()                      asm volatile ("nop"   : : : "memory")
#  endif
#endif

/************************* Defines related to the number of cores *********************************/
/* There is only one HSM core */
#ifdef RBA_BSWSRV_CFG_HSM_CORE
#  define RBA_BSWSRV_NUM_USED_CORE 1
#endif

/* else use number of cores from MCU */
#ifndef RBA_BSWSRV_NUM_USED_CORE
#  ifndef MCU_RB_NR_OF_AVL_CORES
#    error "Define MCU_RB_NR_OF_AVL_CORES is missing in configuration"
#  endif
#  define RBA_BSWSRV_NUM_USED_CORE MCU_RB_NR_OF_AVL_CORES
#endif

/* Define for maximum return value of rba_BswSrv_GetPhysCore() + 1 */
/* JDP device 2 uses physical core numbers 2 and 0. Therefore an physical core array has to provide 3 array elements too. */
/* For IFX, the core numbering is always continuous.*/
#if (RBA_BSWSRV_NUM_USED_CORE == 1)
#  define RBA_BSWSRV_MAX_PHYS_CORE  1u
#elif (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
#  define RBA_BSWSRV_MAX_PHYS_CORE  RBA_BSWSRV_NUM_USED_CORE
#elif (MCU_RB_MACHINE_TYPE == MCU_RB_JDP_UC1_DEV2)      || \
      (MCU_RB_MACHINE_TYPE == MCU_RB_JDP_UC1_DEV2_C2)   || \
      (MCU_RB_MACHINE_TYPE == MCU_RB_JDP_UC1_DEV3)      || \
      (MCU_RB_MACHINE_TYPE == MCU_RB_JDP_UC1_DEV3_C2)   || \
      (MCU_RB_MACHINE_TYPE == MCU_RB_JDP_UC1_DEV4)      || \
      (MCU_RB_MACHINE_TYPE == MCU_RB_JDP_UC1_DEV4_C2)   || \
      (MCU_RB_MACHINE_TYPE == MCU_RB_ST_UC1_DEV3PLUS_C1)
#  define RBA_BSWSRV_MAX_PHYS_CORE  3u
#else
#  error "Machine type is not supported"
#endif

/************************* Common defines *********************************************************/

/* Interrupt suspend and Locking is not available on HSM targets */
#ifndef RBA_BSWSRV_CFG_HSM_CORE
/* MISRA RULE 19.4 VIOLATION: unbalanced brackets are required to enforce balanced use  */
#  define RBA_BSWSRV_SUSPEND_CORE_LOCAL_INT()       do { rba_BswSrv_SuspendCoreLocalInt()
#  define RBA_BSWSRV_RESUME_CORE_LOCAL_INT()        rba_BswSrv_ResumeCoreLocalInt(); } while(0)
#  define RBA_BSWSRV_GET_LOCK_COMMON()              do { rba_BswSrv_GetLockCommon()
#  define RBA_BSWSRV_RELEASE_LOCK_COMMON()          rba_BswSrv_ReleaseLockCommon(); } while(0)
#  define RBA_BSWSRV_GET_LOCK_NONEST(Lock_pst)      do { rba_BswSrv_GetLockNonest(Lock_pst)
#  define RBA_BSWSRV_RELEASE_LOCK_NONEST(Lock_pst)  rba_BswSrv_ReleaseLockNonest(Lock_pst); } while(0)
#endif

#define RBA_BSWSRV_DEBUG_HALT()                 rba_BswSrv_PrvDebugHalt()

#define RBA_BSWSRV_PARAM_UNUSED(param)          (void)(param)
#ifdef __TASKING__
#  define RBA_BSWSRV_SET_SEQUENCE_POINT()       __asm volatile ("" ::: "memory")
#else
#  define RBA_BSWSRV_SET_SEQUENCE_POINT()       asm volatile ("" ::: "memory")
#endif

/* end of #if(RBA_BSWSRV_CFG_KNOWN_MACHINE_FAM) */
#else
#  define RBA_BSWSRV_PRV_C_IMPL
#endif

/*
 *********************************************************************
 * Type definition
 *********************************************************************
 */

typedef unsigned long long rba_BswSrv_uint64;

#if(RBA_BSWSRV_CFG_KNOWN_MACHINE_FAM)
/* structure content may change without notice as it depends on implementation */
typedef struct
{
#if (RBA_BSWSRV_NUM_USED_CORE > 1)
#  ifdef RBA_BSWSRV_PRV_C_LOCK
    volatile uint32 Prv_Lock_vu32;
#  else
#    ifdef RBA_BSWSRV_PRV_SWAP_LOCK
    volatile uint32 Prv_SwapLock_vu32;      /* 0: no core tries to get the lock, 1: get lock action in progress */
#    endif
    volatile uint32 Prv_CoreLock_vu32;      /* bit 0-7:  n=0: no core has lock
                                                         n>0: physical Core n-1 has lock */
                                            /* bit 8-31: lock nesting counter */
#  endif
    uint32          Prv_adActivation_u32;   /* address at which Lock was activated (log level 2) */
    volatile uint16 Prv_ctLockUse_vu16;     /* lock use counter (may overflow, log level 2)  */
    volatile uint16 Prv_ctLockWait_vu16;    /* lock wait counter (may overflow, log level 2) */
    volatile uint16 Prv_ctLockNest_vu16;    /* lock self nesting counter (may overflow, log level 2) */
#else
    uint8           Prv_Dummy_u8;           /* minimum data structure for single core use */
#endif
} rba_BswSrv_Lock_to;

/* structure content may change without notice as it depends on implementation */
typedef struct
{
#ifdef RBA_BSWSRV_PRV_C_LOCK
    volatile uint32 Prv_Lock_vu32;
#else
#  ifdef RBA_BSWSRV_PRV_SWAP_LOCK
    volatile uint32 Prv_SwapLock_vu32;      /* 0: no core tries to get the lock, 1: get lock action in progress */
#  endif
    volatile uint32 Prv_CoreLock_vu32;      /* bit 0-7:  n=0: no core has lock
                                                         n>RBA_BSWSRV_MAX_PHYS_CORE: physical Core ((n-1)-RBA_BSWSRV_MAX_PHYS_CORE) has SimpleLock */
                                            /* bit 8-31: always 0 for SimpleLock */
#endif
} rba_BswSrv_SimpleLock_to;

/* end of #if(RBA_BSWSRV_CFG_KNOWN_MACHINE_FAM) */
#endif

/*
 ***************************************************************************************************
 * Variable declarations
 ***************************************************************************************************
 */

 /*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */
#if(RBA_BSWSRV_CFG_KNOWN_MACHINE_FAM)
#ifndef RBA_BSWSRV_CFG_HSM_CORE

#define RBA_BSWSRV_START_SEC_CODE
#include "rba_BswSrv_MemMap.h"
extern void rba_BswSrv_LockMeasure_10ms_Proc(void);
extern void rba_BswSrv_TerminateAllCoreLocks(void);
#define RBA_BSWSRV_STOP_SEC_CODE
#include "rba_BswSrv_MemMap.h"

LOCAL_INLINE void rba_BswSrv_SuspendLowPrioInt(void);
LOCAL_INLINE void rba_BswSrv_ResumeLowPrioInt(void);
LOCAL_INLINE void rba_BswSrv_SuspendCoreLocalInt(void);
LOCAL_INLINE void rba_BswSrv_ResumeCoreLocalInt(void);
LOCAL_INLINE void rba_BswSrv_GetLockLowPrio(void);
LOCAL_INLINE void rba_BswSrv_ReleaseLockLowPrio(void);
LOCAL_INLINE void rba_BswSrv_GetLockCommon(void);
LOCAL_INLINE void rba_BswSrv_ReleaseLockCommon(void);
LOCAL_INLINE void rba_BswSrv_GetLockNonest(rba_BswSrv_Lock_to* Lock_pst);
LOCAL_INLINE void rba_BswSrv_ReleaseLockNonest(rba_BswSrv_Lock_to* Lock_pst);
LOCAL_INLINE uint8_least rba_BswSrv_TryToGetSimpleLock(rba_BswSrv_SimpleLock_to* Lock_pst);
LOCAL_INLINE void rba_BswSrv_ReleaseSimpleLock(rba_BswSrv_SimpleLock_to* Lock_pst);

/* rba_BswSrv_Atomic* functions are generally only atomic, if all write actions use rba_BswSrv_Atomic interfaces. */
/* Exceptions are hardware dependant: for JDP and IFX devices accesses to peripheral registers are atomic even when mixed with normal write accesses. */
LOCAL_INLINE void rba_BswSrv_AtomicWrite32(volatile uint32* Var_pvu32, uint32 Value_u32);
LOCAL_INLINE void rba_BswSrv_AtomicSetBit32(volatile uint32* Var_pvu32, uint32 BitPos_u32);
LOCAL_INLINE void rba_BswSrv_AtomicClearBit32(volatile uint32* Var_pvu32, uint32 BitPos_u32);
LOCAL_INLINE void rba_BswSrv_AtomicOr32(volatile uint32* Var_pvu32, uint32 Value_u32);
LOCAL_INLINE void rba_BswSrv_AtomicAnd32(volatile uint32* Var_pvu32, uint32 Value_u32);

/* rba_BswSrv_SyncWrite* functions ensure that values have been written into physical memory before end of function. */
LOCAL_INLINE void rba_BswSrv_SyncWrite8 (volatile uint8*  Var_pvu8,  uint8  Value_u8 );
LOCAL_INLINE void rba_BswSrv_SyncWrite16(volatile uint16* Var_pvu16, uint16 Value_u16);
LOCAL_INLINE void rba_BswSrv_SyncWrite32(volatile uint32* Var_pvu32, uint32 Value_u32);

/* private functions to be used in inline functions only */
/* MISRA RULE 3.4 VIOLATION: pragma is required for function */
#define RBA_BSWSRV_START_SEC_CODE_FAST
#include "rba_BswSrv_MemMap.h"
extern uint8_least rba_BswSrv_PrvTryToGetSimpleLock(rba_BswSrv_SimpleLock_to* Lock_pst);
extern void rba_BswSrv_PrvReleaseSimpleLock(rba_BswSrv_SimpleLock_to* Lock_pst);
extern void rba_BswSrv_PrvSuspendCoreLocalInt(void);
extern void rba_BswSrv_PrvResumeCoreLocalInt(void);
extern void rba_BswSrv_PrvGetLockCommon(void);
extern void rba_BswSrv_PrvReleaseLockCommon(void);
extern void rba_BswSrv_PrvCheckAtomicAddress(const volatile uint32* const Var_cpcvu32);
#define RBA_BSWSRV_STOP_SEC_CODE_FAST
#include "rba_BswSrv_MemMap.h"

#define RBA_BSWSRV_START_SEC_CODE_NONEST
#include "rba_BswSrv_MemMap.h"
extern void rba_BswSrv_PrvGetLockNonest(rba_BswSrv_Lock_to* Lock_pst);
extern void rba_BswSrv_PrvReleaseLockNonest(rba_BswSrv_Lock_to* Lock_pst);
#define RBA_BSWSRV_STOP_SEC_CODE_NONEST
#include "rba_BswSrv_MemMap.h"

#define RBA_BSWSRV_START_SEC_CODE_LOW_PRIO
#include "rba_BswSrv_MemMap.h"
extern void rba_BswSrv_PrvSuspendLowPrioInt(void);
extern void rba_BswSrv_PrvResumeLowPrioInt(void);
extern void rba_BswSrv_PrvGetLockLowPrio(void);
extern void rba_BswSrv_PrvReleaseLockLowPrio(void);
#define RBA_BSWSRV_STOP_SEC_CODE_LOW_PRIO
#include "rba_BswSrv_MemMap.h"

/* end of #ifndef RBA_BSWSRV_CFG_HSM_CORE */
#endif


LOCAL_INLINE void   rba_BswSrv_PrvDebugHalt(void);
LOCAL_INLINE uint32 rba_BswSrv_GetPhysCore(void);

/* end of #if(RBA_BSWSRV_CFG_KNOWN_MACHINE_FAM) */
#endif

#define RBA_BSWSRV_START_SEC_CODE
#include "rba_BswSrv_MemMap.h"
extern void* rba_BswSrv_MemCopy(void* xDest_pv, const void* xSrc_pcv, uint32 numBytes_u32);
extern void* rba_BswSrv_MemSet(void* xDest_pv, sint32 xPattern_s32, uint32 numBytes_u32);
extern sint32 rba_BswSrv_MemCompare(const void* xSrc1_pcv, const void* xSrc2_pcv, uint32 numBytes_u32);
#define RBA_BSWSRV_STOP_SEC_CODE
#include "rba_BswSrv_MemMap.h"
LOCAL_INLINE uint32 rba_BswSrv_CountLeadingZero32(uint32 Input_u32);
LOCAL_INLINE uint32 rba_BswSrv_ByteOrderSwap32(uint32 Input_u32);
LOCAL_INLINE uint16 rba_BswSrv_ByteOrderSwap16(uint16 Input_u16);
LOCAL_INLINE void   rba_BswSrv_MemCopy64(rba_BswSrv_uint64* xDest_pu64, const rba_BswSrv_uint64* xSrc_pcu64, uint32 numBytes_u32);
LOCAL_INLINE void   rba_BswSrv_MemCopy32(uint32* xDest_pu32, const uint32* xSrc_pcu32, uint32 numBytes_u32);
LOCAL_INLINE void   rba_BswSrv_MemCopy16(uint16* xDest_pu16, const uint16* xSrc_pcu16, uint32 numBytes_u32);
LOCAL_INLINE void   rba_BswSrv_MemCopy8(uint8* xDest_pu8, const uint8* xSrc_pcu8, uint32 numBytes_u32);
LOCAL_INLINE uint32 rba_BswSrv_MemCompare64(const rba_BswSrv_uint64* xSrc1_pcu64, const rba_BswSrv_uint64* xSrc2_pcu64, uint32 numBytes_u32);
LOCAL_INLINE uint32 rba_BswSrv_MemCompare32(const uint32* xSrc1_pcu32, const uint32* xSrc2_pcu32, uint32 numBytes_u32);
LOCAL_INLINE uint32 rba_BswSrv_MemCompare16(const uint16* xSrc1_pcu16, const uint16* xSrc2_pcu16, uint32 numBytes_u32);
LOCAL_INLINE uint32 rba_BswSrv_MemCompare8(const uint8* xSrc1_pcu8, const uint8* xSrc2_pcu8, uint32 numBytes_u32);
LOCAL_INLINE void   rba_BswSrv_MemSet64(rba_BswSrv_uint64* xDest_pu64, rba_BswSrv_uint64 xPattern_u64, uint32 numBytes_u32);
LOCAL_INLINE void   rba_BswSrv_MemSet32(uint32* xDest_pu32, uint32 xPattern_u32, uint32 numBytes_u32);
LOCAL_INLINE void   rba_BswSrv_MemSet16(uint16* xDest_pu16, uint32 xPattern_u32, uint32 numBytes_u32);
LOCAL_INLINE void   rba_BswSrv_MemSet8(uint8* xDest_pu8, uint32 xPattern_u32, uint32 numBytes_u32);

/*
 ***************************************************************************************************
 * Inline function definitions
 ***************************************************************************************************
 */
#if(RBA_BSWSRV_CFG_KNOWN_MACHINE_FAM)
#ifndef RBA_BSWSRV_CFG_HSM_CORE
/**
 *********************************************************************
 * rba_BswSrv_TryToGetSimpleLock
 *
 * Try to get a SimpleLock without interrupt suspend.
 *********************************************************************
 */
LOCAL_INLINE uint8_least rba_BswSrv_TryToGetSimpleLock(rba_BswSrv_SimpleLock_to* Lock_pst)
{
    uint8_least stReturn_qu8;
    stReturn_qu8 = rba_BswSrv_PrvTryToGetSimpleLock(Lock_pst);
    RBA_BSWSRV_SET_SEQUENCE_POINT();  /* forces call instead of jump to previous function */

    return stReturn_qu8;
}

/**
 *********************************************************************
 * rba_BswSrv_ReleaseSimpleLock
 *
 * release a SimpleLock without interrupt suspend.
 *********************************************************************
 */
LOCAL_INLINE void rba_BswSrv_ReleaseSimpleLock(rba_BswSrv_SimpleLock_to* Lock_pst)
{
    rba_BswSrv_PrvReleaseSimpleLock(Lock_pst);
    RBA_BSWSRV_SET_SEQUENCE_POINT();  /* forces call instead of jump to previous function */
}

/**
 *********************************************************************
 * rba_BswSrv_SuspendLowPrioInt
 *
 * Suspend low priority interrupt processing of current core
 *********************************************************************
 */
LOCAL_INLINE void rba_BswSrv_SuspendLowPrioInt(void)
{
    rba_BswSrv_PrvSuspendLowPrioInt();
    RBA_BSWSRV_SET_SEQUENCE_POINT();  /* forces call instead of jump to previous function */
}

/**
 *********************************************************************
 * rba_BswSrv_ResumeLowPrioInt
 *
 * Resume low priority interrupt processing of current core
 *********************************************************************
 */
LOCAL_INLINE void rba_BswSrv_ResumeLowPrioInt(void)
{
    rba_BswSrv_PrvResumeLowPrioInt();
    RBA_BSWSRV_SET_SEQUENCE_POINT();  /* forces call instead of jump to previous function */
}

/**
 *********************************************************************
 * rba_BswSrv_SuspendCoreLocalInt
 *
 * Suspend interrupt processing of current core
 *********************************************************************
 */
LOCAL_INLINE void rba_BswSrv_SuspendCoreLocalInt(void)
{
    rba_BswSrv_PrvSuspendCoreLocalInt();
    RBA_BSWSRV_SET_SEQUENCE_POINT();  /* forces call instead of jump to previous function */
}

/**
 *********************************************************************
 * rba_BswSrv_ResumeCoreLocalInt
 *
 * Resume interrupt processing of current core
 *********************************************************************
 */
LOCAL_INLINE void rba_BswSrv_ResumeCoreLocalInt(void)
{
    rba_BswSrv_PrvResumeCoreLocalInt();
    RBA_BSWSRV_SET_SEQUENCE_POINT();  /* forces call instead of jump to previous function */
}

/**
 *********************************************************************
 * rba_BswSrv_GetLockLowPrio
 *
 * Get low priority spinlock. Must not be called, if a common lock or
 * a nonest lock is already active for the current core.
 *********************************************************************
 */
LOCAL_INLINE void rba_BswSrv_GetLockLowPrio(void)
{
#if (RBA_BSWSRV_NUM_USED_CORE > 1)
    rba_BswSrv_PrvGetLockLowPrio();
#else
    rba_BswSrv_PrvSuspendLowPrioInt();
#endif
    RBA_BSWSRV_SET_SEQUENCE_POINT();  /* forces call instead of jump to previous function */
}

/**
 *********************************************************************
 * rba_BswSrv_ReleaseLockLowPrio
 *
 * Release low priority spinlock. Must not be called, if a common lock or
 * a nonest lock is already active for the current core.
 *********************************************************************
 */
LOCAL_INLINE void rba_BswSrv_ReleaseLockLowPrio(void)
{
#if (RBA_BSWSRV_NUM_USED_CORE > 1)
    rba_BswSrv_PrvReleaseLockLowPrio();
#else
    rba_BswSrv_PrvResumeLowPrioInt();
#endif
    RBA_BSWSRV_SET_SEQUENCE_POINT();  /* forces call instead of jump to previous function */
}

/**
 *********************************************************************
 * rba_BswSrv_GetLockCommon
 *
 * Get common spinlock. Must not be called, if a nonest lock is already
 * active for the current core.
 *********************************************************************
 */
LOCAL_INLINE void rba_BswSrv_GetLockCommon(void)
{
#if (RBA_BSWSRV_NUM_USED_CORE > 1)
    rba_BswSrv_PrvGetLockCommon();
#else
    rba_BswSrv_PrvSuspendCoreLocalInt();
#endif
    RBA_BSWSRV_SET_SEQUENCE_POINT();  /* forces call instead of jump to previous function */
}

/**
 *********************************************************************
 * rba_BswSrv_ReleaseLockCommon
 *
 * Release common spinlock. Must not be called, if a nonest lock is already
 * active for the current core.
 *********************************************************************
 */
LOCAL_INLINE void rba_BswSrv_ReleaseLockCommon(void)
{
#if (RBA_BSWSRV_NUM_USED_CORE > 1)
    rba_BswSrv_PrvReleaseLockCommon();
#else
    rba_BswSrv_PrvResumeCoreLocalInt();
#endif
    RBA_BSWSRV_SET_SEQUENCE_POINT();  /* forces call instead of jump to previous function */
}

/**
 *********************************************************************
 * rba_BswSrv_GetLockNonest
 *
 * Get specified nonest lock. Must not be called, if a different nonest lock
 * is already active for the current core.
 *
 * \param   Lock_pst        pointer to nonest lock
 *********************************************************************
 */
LOCAL_INLINE void rba_BswSrv_GetLockNonest(rba_BswSrv_Lock_to* Lock_pst)
{
#if (RBA_BSWSRV_NUM_USED_CORE > 1)
    rba_BswSrv_PrvGetLockNonest(Lock_pst);
#else
    RBA_BSWSRV_PARAM_UNUSED(Lock_pst);
    rba_BswSrv_PrvSuspendCoreLocalInt();
#endif
    RBA_BSWSRV_SET_SEQUENCE_POINT();  /* forces call instead of jump to previous function */
}

/**
 *********************************************************************
 * rba_BswSrv_ReleaseLockNonest
 *
 * Release specified nonest lock. Must not be called, if a different nonest lock
 * is already active for the current core.
 *
 * \param   Lock_pst        pointer to nonest lock
 *********************************************************************
 */
LOCAL_INLINE void rba_BswSrv_ReleaseLockNonest(rba_BswSrv_Lock_to* Lock_pst)
{
#if (RBA_BSWSRV_NUM_USED_CORE > 1)
    rba_BswSrv_PrvReleaseLockNonest(Lock_pst);
#else
    RBA_BSWSRV_PARAM_UNUSED(Lock_pst);
    rba_BswSrv_PrvResumeCoreLocalInt();
#endif
    RBA_BSWSRV_SET_SEQUENCE_POINT();  /* forces call instead of jump to previous function */
}

/**
 *********************************************************************
 * rba_BswSrv_AtomicWrite32
 *
 * Write 32 bit data compatible to atomic read-modify write
 * This is a possible workaround for a hardware which does not support fully atomic accesses.
 * JDP: previous write gets lost, if there is a concurrent "atomic set word if zero" stwdx
 *
 * \param   Var_pvu32       pointer to destination
 * \param   Value_u32       new value
 *********************************************************************
 */
/* MR12 RULE 2.7,8.13 VIOLATION: *Var_pvu32 and Value_u32 are definitely used, but checker ignores assembly code. */
LOCAL_INLINE void rba_BswSrv_AtomicWrite32(volatile uint32* Var_pvu32, uint32 Value_u32)
{
    /* non atomic equivalent: *Var_pvu32 = Value_u32 */
#if defined(RBA_BSWSRV_PRV_POWER_ARCH)
    /* workaround for a hardware problem: previous write gets lost, if there is a concurrent "atomic set word if zero" stwdx */
    uint32 Decoration_u32 = 0x00000000u;
    asm volatile ("stwdx %1,%2,%0" : : "r" (Var_pvu32), "r" (Value_u32), "r" (Decoration_u32) : "memory");
    #if (MCU_RB_MACHINE_TYPE == MCU_RB_ST_UC1_DEV3PLUS_C1)
    rba_BswSrv_PrvCheckAtomicAddress(Var_pvu32); /* check address range of atomic access */
    #endif
#elif defined(RBA_BSWSRV_PRV_IFX_ARCH)
    /* IFX architecture support real atomic read modify write without special write access */
    *Var_pvu32 = Value_u32;
#else
#  error "CPU architecture is not supported"
#endif
}

/**
 *********************************************************************
 * rba_BswSrv_AtomicSetBit32
 *
 * Set specified bit in 32 bit data atomic
 *
 * \param   Var_pvu32       pointer to destination
 * \param   BitPos_u32      bit position
 *********************************************************************
 */
/* MR12 RULE 2.7,8.13 VIOLATION: *Var_pvu32 and BitPos_u32 are definitely used, but checker ignores assembly code. */
LOCAL_INLINE void rba_BswSrv_AtomicSetBit32(volatile uint32* Var_pvu32, uint32 BitPos_u32)
{
    /* non atomic equivalent: *Var_pvu32 |= 1u << BitPos_u32 */
#if defined(RBA_BSWSRV_PRV_POWER_ARCH)
    uint32 Mask_u32 = 1u << BitPos_u32;
    uint32 Decoration_u32 = 0xC0000000u;
    asm volatile ("stwdx %1,%2,%0" : : "r" (Var_pvu32), "r" (Mask_u32), "r" (Decoration_u32) : "memory");
    #if (MCU_RB_MACHINE_TYPE == MCU_RB_ST_UC1_DEV3PLUS_C1)
    rba_BswSrv_PrvCheckAtomicAddress(Var_pvu32); /* check address range of atomic access */
    #endif
#elif defined(RBA_BSWSRV_PRV_IFX_ARCH)
#  ifdef __TASKING__
    __imaskldmst((int*)Var_pvu32,1,BitPos_u32,1);
#  else
    rba_BswSrv_uint64 temp_u64;
    asm volatile("imask %A1, 1, %2, 1; \n\
                  ldmst [%0]0, %A1" :"+a"(Var_pvu32), "=d"(temp_u64) : "d"(BitPos_u32) : "memory");
#  endif
#else
#  error "CPU architecture is not supported"
#endif
}

/**
 *********************************************************************
 * rba_BswSrv_AtomicClearBit32
 *
 * Clear specified bit in 32 bit data atomic
 *
 * \param   Var_pvu32       pointer to destination
 * \param   BitPos_u32      bit position
 *********************************************************************
 */
/* MR12 RULE 2.7,8.13 VIOLATION: *Var_pvu32 and BitPos_u32 are definitely used, but checker ignores assembly code. */
LOCAL_INLINE void rba_BswSrv_AtomicClearBit32(volatile uint32* Var_pvu32, uint32 BitPos_u32)
{
    /* non atomic equivalent: *Var_pvu32 &= ~(1u << BitPos_u32) */
#if defined(RBA_BSWSRV_PRV_POWER_ARCH)
    uint32 Mask_u32 = ~(1uL << BitPos_u32);
    uint32 Decoration_u32 = 0xA0000000u;
    asm volatile ("stwdx %1,%2,%0" : : "r" (Var_pvu32), "r" (Mask_u32), "r" (Decoration_u32) : "memory");
    #if (MCU_RB_MACHINE_TYPE == MCU_RB_ST_UC1_DEV3PLUS_C1)
    rba_BswSrv_PrvCheckAtomicAddress(Var_pvu32); /* check address range of atomic access */
    #endif
#elif defined(RBA_BSWSRV_PRV_IFX_ARCH)
#  ifdef __TASKING__
    __imaskldmst((int*)Var_pvu32,0,BitPos_u32,1);
#  else
    rba_BswSrv_uint64 temp_u64;
    asm volatile("imask %A1, 0, %2, 1; \n\
                  ldmst [%0]0, %A1" :"+a"(Var_pvu32), "=d"(temp_u64) : "d"(BitPos_u32) : "memory");
#  endif
#else
#  error "CPU architecture is not supported"
#endif
}

/**
 *********************************************************************
 * rba_BswSrv_AtomicAnd32
 *
 * atomic and
 *
 * \param   Var_pvu32       pointer to destination
 * \param   Value_u32       and value
 *********************************************************************
 */
/* MR12 RULE 2.7,8.13 VIOLATION: *Var_pvu32 and Value_u32 are definitely used, but checker ignores assembly code. */
LOCAL_INLINE void rba_BswSrv_AtomicAnd32(volatile uint32* Var_pvu32, uint32 Value_u32)
{
    /* non atomic equivalent: *Var_pvu32 &= Value_u32 */
#if defined(RBA_BSWSRV_PRV_POWER_ARCH)
    uint32 Decoration_u32 = 0xA0000000u;
    asm volatile ("stwdx %1,%2,%0" : : "r" (Var_pvu32), "r" (Value_u32), "r" (Decoration_u32) : "memory");
    #if (MCU_RB_MACHINE_TYPE == MCU_RB_ST_UC1_DEV3PLUS_C1)
    rba_BswSrv_PrvCheckAtomicAddress(Var_pvu32); /* check address range of atomic access */
    #endif
#elif defined(RBA_BSWSRV_PRV_IFX_ARCH)
    rba_BswSrv_uint64 temp_u64 = ((rba_BswSrv_uint64)(~Value_u32)) << 32u; /* And: mask = ~Value_u32 , data = 0 */
#  ifdef __TASKING__
    __asm volatile("ldmst [%0]0, %1" ::"a"(Var_pvu32) , "e"(temp_u64) : "memory");
#  else
    asm volatile("ldmst [%0]0, %A1" ::"a"(Var_pvu32) , "d"(temp_u64) : "memory");
#  endif
#else
#  error "CPU architecture is not supported"
#endif
}

/**
 *********************************************************************
 * rba_BswSrv_AtomicOr32
 *
 * atomic or
 *
 * \param   Var_pvu32       pointer to destination
 * \param   Value_u32       or value
 *********************************************************************
 */
/* MR12 RULE 2.7,8.13 VIOLATION: *Var_pvu32 and Value_u32 are definitely used, but checker ignores assembly code. */
LOCAL_INLINE void rba_BswSrv_AtomicOr32(volatile uint32* Var_pvu32, uint32 Value_u32)
{
    /* non atomic equivalent: *Var_pvu32 |= Value_u32 */
#if defined(RBA_BSWSRV_PRV_POWER_ARCH)
    uint32 Decoration_u32 = 0xC0000000u;
    asm volatile ("stwdx %1,%2,%0" : : "r" (Var_pvu32), "r" (Value_u32), "r" (Decoration_u32) : "memory");
    #if (MCU_RB_MACHINE_TYPE == MCU_RB_ST_UC1_DEV3PLUS_C1)
    rba_BswSrv_PrvCheckAtomicAddress(Var_pvu32); /* check address range of atomic access */
    #endif
#elif defined(RBA_BSWSRV_PRV_IFX_ARCH)
    rba_BswSrv_uint64 temp_u64 = (((rba_BswSrv_uint64)(Value_u32)) << 32u) + 0xFFFFFFFFu; /* Or: mask = Value_u32 , data = 0xFFFFFFFF */
#  ifdef __TASKING__
    __asm volatile("ldmst [%0]0, %1" ::"a"(Var_pvu32) , "e"(temp_u64) : "memory");
#  else
    asm volatile("ldmst [%0]0, %A1" ::"a"(Var_pvu32) , "d"(temp_u64) : "memory");
#  endif
#else
#  error "CPU architecture is not supported"
#endif
}

/**
 *********************************************************************
 * rba_BswSrv_SyncWrite8
 *
 * synchronized write to memory
 *
 * \param   Var_pvu8       pointer to destination
 * \param   Value_u8       value
 *********************************************************************
 */
LOCAL_INLINE void rba_BswSrv_SyncWrite8 (volatile uint8* Var_pvu8, uint8 Value_u8)
{
    RBA_BSWSRV_SET_SEQUENCE_POINT();
#if defined(RBA_BSWSRV_PRV_POWER_ARCH)
    *Var_pvu8 = Value_u8;
    RBA_BSWSRV_JDP_MBAR();
#elif defined(RBA_BSWSRV_PRV_IFX_ARCH)
    *Var_pvu8 = Value_u8;
    RBA_BSWSRV_IFX_DSYNC();
    (void)*Var_pvu8;
#else
#  error "CPU architecture is not supported"
#endif
    RBA_BSWSRV_SET_SEQUENCE_POINT();
}

/**
 *********************************************************************
 * rba_BswSrv_SyncWrite16
 *
 * synchronized write to memory
 *
 * \param   Var_pvu16       pointer to destination
 * \param   Value_u16       value
 *********************************************************************
 */
LOCAL_INLINE void rba_BswSrv_SyncWrite16(volatile uint16* Var_pvu16, uint16 Value_u16)
{
    RBA_BSWSRV_SET_SEQUENCE_POINT();
#if defined(RBA_BSWSRV_PRV_POWER_ARCH)
    *Var_pvu16 = Value_u16;
    RBA_BSWSRV_JDP_MBAR();
#elif defined(RBA_BSWSRV_PRV_IFX_ARCH)
    *Var_pvu16 = Value_u16;
    RBA_BSWSRV_IFX_DSYNC();
    (void)*Var_pvu16;
#else
#  error "CPU architecture is not supported"
#endif
    RBA_BSWSRV_SET_SEQUENCE_POINT();
}

/**
 *********************************************************************
 * rba_BswSrv_SyncWrite32
 *
 * synchronized write to memory
 *
 * \param   Var_pvu32       pointer to destination
 * \param   Value_u32       value
 *********************************************************************
 */
LOCAL_INLINE void rba_BswSrv_SyncWrite32(volatile uint32* Var_pvu32, uint32 Value_u32)
{
    RBA_BSWSRV_SET_SEQUENCE_POINT();
#if defined(RBA_BSWSRV_PRV_POWER_ARCH)
    *Var_pvu32 = Value_u32;
    RBA_BSWSRV_JDP_MBAR();
#elif defined(RBA_BSWSRV_PRV_IFX_ARCH)
    *Var_pvu32 = Value_u32;
    RBA_BSWSRV_IFX_DSYNC();
    (void)*Var_pvu32;
#else
#  error "CPU architecture is not supported"
#endif
    RBA_BSWSRV_SET_SEQUENCE_POINT();
}

/* end of #ifndef RBA_BSWSRV_CFG_HSM_CORE */
#endif

/**
 *********************************************************************
 * rba_BswSrv_PrvDebugHalt
 *
 * Halt execution if Debugger is connected (not a public interface)
 *********************************************************************
 */
LOCAL_INLINE void rba_BswSrv_PrvDebugHalt(void)
{
#if defined(RBA_BSWSRV_PRV_POWER_ARCH)
    uint32 regDbcr0;
    /* MR12 RULE 1.2,9.1 VIOLATION: statement expression is required by function */
    regDbcr0 = RBA_BSWSRV_JDP_MFSPR_PRV(RBA_REG_SPR_DBCR0_MXSPR_OFFSET);
    /* check DBCR0.EDM bit for detecting debugger pressence.               */
    /* It is assumed, that EDBCR0.DNH_EN bit is always set by the debugger */
    if ((regDbcr0 & 0x80000000u) != 0u)
    {
        asm volatile ("se_dnh": : : "memory");
    }

#elif defined(RBA_BSWSRV_PRV_IFX_ARCH)
#  ifdef __TASKING__
    __debug();
#  else
    asm volatile ("debug" : : : "memory");
#  endif

#elif defined(RBA_BSWSRV_PRV_ARM_ARCH)
    /* HSM on JDP uses ARM Cortex architecture*/
    /* Check if the debugger is connected */
    if(RBA_REGHSM_COREDEBUG->DHCSR & RBA_REGHSM_COREDEBUG_DHCSR_C_DEBUGEN_MSK)
    {
        asm volatile ("bkpt": : : "memory");
    }
#else
#  error "CPU architecture is not supported"
#endif
}

/**
 *********************************************************************
 * rba_BswSrv_GetPhysCore
 *
 * Get physical core number. Maximum return value is (RBA_BSWSRV_MAX_PHYS_CORE - 1).
 * Always returns 0 on single core devices.
 *
 * \return  physical core number
 * \retval  uint32
 * \seealso
 * \usedresources
 *********************************************************************
 */
LOCAL_INLINE uint32 rba_BswSrv_GetPhysCore(void)
{
#if (RBA_BSWSRV_NUM_USED_CORE == 1)
    return 0;
#elif defined(RBA_BSWSRV_PRV_IFX_ARCH)
    /* MR12 RULE 1.2,9.1 VIOLATION: statement expression is required by function */
    return RBA_BSWSRV_IFX_MFCR(RBA_REG_CSFR_CORE_ID_MXCR_OFFSET);
#elif defined(RBA_BSWSRV_PRV_POWER_ARCH)
    /* MR12 RULE 1.2,9.1 VIOLATION: statement expression is required by function */
    return RBA_BSWSRV_JDP_MFSPR(RBA_REG_SPR_PIR_MXSPR_OFFSET);
#else
#  error "CPU architecture is not supported"
#endif
}

/* end of #if(RBA_BSWSRV_CFG_KNOWN_MACHINE_FAM) */
#endif

/**
 *********************************************************************
 * rba_BswSrv_CountLeadingZero32
 *
 * count leading zeros in 32 bit value.
 *
 * \param   Input_u32: input value
 * \return  number of leading zeros
 * \retval  uint32
 * \seealso
 * \usedresources
 *********************************************************************
 */
/* MR12 RULE 2.7 VIOLATION: Input_u32 is definitely used, but checker ignores assembly code. */
LOCAL_INLINE uint32 rba_BswSrv_CountLeadingZero32(uint32 Input_u32)
{
    uint32 numLeadingZero_u32;

    /* count leading zeros */
#if defined(RBA_BSWSRV_PRV_IFX_ASM)
#  ifdef __TASKING__
    numLeadingZero_u32 = (uint32)__clz(Input_u32);
#  else
    asm volatile(" clz %0,%1 " : "=d"(numLeadingZero_u32) : "d"(Input_u32));
#  endif
#elif defined(RBA_BSWSRV_PRV_POWER_ASM)
    asm volatile(" cntlzw %0,%1 " : "=r"(numLeadingZero_u32) : "r"(Input_u32));
#else
    numLeadingZero_u32 = 32u;
    while(Input_u32 != 0u)
    {
        Input_u32 >>= 1u;
        numLeadingZero_u32--;
    }
#endif

    /* MR12 RULE 9.1 VIOLATION: variable is set by inline assembly, but the checker does not understand this. */
    return numLeadingZero_u32;
}

/**
 *********************************************************************
 * rba_BswSrv_ByteOrderSwap32
 *
 * Swaps the byte order of a 32 bit value for endianess conversion.
 *
 * \param   Input_u32: input value
 * \return  value with swapped byte order
 * \retval  uint32
 * \seealso
 * \usedresources
 *********************************************************************
 */
/* MR12 RULE 2.7 VIOLATION: Input_u32 is definitely used, but checker ignores assembly code. */
LOCAL_INLINE uint32 rba_BswSrv_ByteOrderSwap32(uint32 Input_u32)
{
    uint32 retVal_u32;

#if defined(RBA_BSWSRV_PRV_IFX_ASM)
#  ifdef __TASKING__
    __asm volatile(" sh.h %0, %1,  #8   \n\
                     sh.h %1, %1, #-8   \n\
                     or %1, %0          \n\
                     sh %0, %1, #-16    \n\
                     insert %0, %0, %1, #16, #16 \n\
                   ": "=&d" (retVal_u32) : "d" (Input_u32));
#  else
    asm volatile(" sh.h %0, %1,  8   \n\
                   sh.h %1, %1, -8   \n\
                   or %1, %0         \n\
                   sh %0, %1, -16    \n\
                   insert %0, %0, %1, 16, 16 \n\
                 ": "=&d" (retVal_u32) : "d" (Input_u32));
#  endif
#elif defined(RBA_BSWSRV_PRV_POWER_ASM)
    asm volatile(" rotlwi %0,%1,8           \n\
                   rlwimi %0,%1,24,0,7      \n\
                   rlwimi %0,%1,24,16,23    \n\
                 ": "=&r" (retVal_u32) : "r" (Input_u32));
#else
    retVal_u32 = (Input_u32 << 24u) | ((Input_u32 & 0xFF00u) << 8u) | ((Input_u32 & 0x00FF0000u) >> 8u) | (Input_u32 >> 24u);
#endif

    /* MR12 RULE 9.1 VIOLATION: variable is set by inline assembly, but the checker does not understand this */
    return retVal_u32;
}

/**
 *********************************************************************
 * rba_BswSrv_ByteOrderSwap16
 *
 * Swaps the byte order of a 16 bit value for endianess conversion.
 *
 * \param   Input_u16: input value
 * \return  value with swapped byte order
 * \retval  uint16
 * \seealso
 * \usedresources
 *********************************************************************
 */
/* MR12 RULE 2.7 VIOLATION: Input_u16 is definitely used, but checker ignores assembly code. */
LOCAL_INLINE uint16 rba_BswSrv_ByteOrderSwap16(uint16 Input_u16)
{
    uint16 retVal_u16;

#if defined(RBA_BSWSRV_PRV_IFX_ASM)
#  ifdef __TASKING__
    __asm volatile(" extr.u %0, %1, #8, #8 \n\
                     insert %0, %0, %1, #8, #8 \n\
                   ": "=&d" (retVal_u16) : "d" (Input_u16));
#  else
    asm volatile(" extr.u %0, %1, 8, 8     \n\
                   insert %0, %0, %1, 8, 8 \n\
                 ": "=&d" (retVal_u16) : "d" (Input_u16));
#  endif
#else
    retVal_u16 = (uint16)(((uint32)(Input_u16 & 0x00FFu) << 8u) | ((uint32)(Input_u16 & 0xFF00u) >> 8u));
#endif

    /* MR12 RULE 9.1 VIOLATION: variable is set by inline assembly, but the checker does not understand this. */
    return retVal_u16;
}


/**
 ***************************************************************************************************
 * rba_BswSrv_MemCopy64 - copy non overlapping memory in 64 Bit blocks
 *
 * Memory copy routine. Source and destination must not overlap. Pointer parameters must be 8 Byte
 * aligned. The size should be a multiple of 8. If not, it is rounded down to the next multiple
 * of 8.
 *
 * \param   xDest_pu64      destination address
 * \param   xSrc_pcu64      source address
 * \param   numBytes_u32    number of bytes to be copied
 * \seealso     rba_BswSrv_MemCopy8, rba_BswSrv_MemCopy16, rba_BswSrv_MemCopy32
 ***************************************************************************************************
 */
/* MR12 RULE 2.7 VIOLATION: xDest_pu64 and xSrc_pcu64 are definitely used, but checker ignores assembly code. */
LOCAL_INLINE void rba_BswSrv_MemCopy64(rba_BswSrv_uint64* xDest_pu64, const rba_BswSrv_uint64* xSrc_pcu64, uint32 numBytes_u32)
{
#if defined(RBA_BSWSRV_PRV_IFX_ASM)
    rba_BswSrv_uint64 xTemp_u64;
    uint32 ctLoop_u32;

    for(ctLoop_u32 = 0u; ctLoop_u32 < (numBytes_u32 / 8u); ctLoop_u32++)
    {
        #ifdef __TASKING__
        __asm volatile( "       \n\
            ld.d   %0,[%2+]8    \n\
            st.d   [%1+]8,%0    \n\
            " : "=e"(xTemp_u64), "=a"(xDest_pu64), "=a"(xSrc_pcu64) : "1"(xDest_pu64),  "2"(xSrc_pcu64) : "memory" );
            /*       0                1                 2          */
        #else
        asm volatile( "         \n\
            ld.d   %A0,[%2+]8   \n\
            st.d   [%1+]8,%A0   \n\
            " : "=d"(xTemp_u64), "+a"(xDest_pu64), "+a"(xSrc_pcu64) : : "memory");
            /*       0                1                 2          */
        #endif
    }
#elif defined(RBA_BSWSRV_PRV_POWER_ASM)
    uint32 ctLoop_u32;

    for(ctLoop_u32 = 0u; ctLoop_u32 < (numBytes_u32 / 8u); ctLoop_u32++)
    {
#  if defined(RBA_BSWSRV_CFG_JDP_PIC_SUPPORT)
        /* R30 is used exclusively by the compiler for position independent code. Therefore it must not be specified in clobber list. */
        asm volatile(" mr       %%r29,%%r30  \n\
                       e_lmw    %%r30,0(%1)  \n\
                       e_stmw   %%r30,0(%0)  \n\
                       se_addi  %1,8         \n\
                       se_addi  %0,8         \n\
                       mr       %%r30,%%r29  \n\
                     " : "+wr"(xDest_pu64), "+wr"(xSrc_pcu64) : : "r0", "r29", "r31", "memory");
                     /*       0                 1        */
#  else
        asm volatile(" e_lmw    %%r30,0(%1)  \n\
                       e_stmw   %%r30,0(%0)  \n\
                       se_addi  %1,8         \n\
                       se_addi  %0,8         \n\
                     " : "+wr"(xDest_pu64), "+wr"(xSrc_pcu64) : : "r0", "r30", "r31", "memory");
                     /*       0                 1        */
#  endif
                     /* r0 must be clobbered, because it must not be used for load/store instructions */
    }
#else
    uint32 ctLoop_u32;

    for(ctLoop_u32 = 0u; ctLoop_u32 < (numBytes_u32 / 8u); ctLoop_u32++)
    {
        *xDest_pu64 = *xSrc_pcu64;
        xDest_pu64++;
        xSrc_pcu64++;
    }
#endif
    return;
}

/**
 ***************************************************************************************************
 * rba_BswSrv_MemCopy32 - copy non overlapping memory in 32 Bit blocks
 *
 * Memory copy routine. Source and destination must not overlap. Pointer parameters must be 4 Byte
 * aligned. The size should be a multiple of 4. If not, it is rounded down to the next multiple
 * of 4.
 *
 * \param   xDest_pu32      destination address
 * \param   xSrc_pcu32      source address
 * \param   numBytes_u32    number of bytes to be copied
 * \seealso     rba_BswSrv_MemCopy8, rba_BswSrv_MemCopy16, rba_BswSrv_MemCopy64
 ***************************************************************************************************
 */
LOCAL_INLINE void rba_BswSrv_MemCopy32(uint32* xDest_pu32, const uint32* xSrc_pcu32, uint32 numBytes_u32)
{
    uint32 ctLoop_u32;

    for(ctLoop_u32 = 0u; ctLoop_u32 < (numBytes_u32 / 4u); ctLoop_u32++)
    {
        *xDest_pu32 = *xSrc_pcu32;
        xDest_pu32++;
        xSrc_pcu32++;
    }

    return;
}

/**
 ***************************************************************************************************
 * rba_BswSrv_MemCopy16 - copy non overlapping memory in 16 Bit blocks
 *
 * Memory copy routine. Source and destination must not overlap. Pointer parameters must be 2 Byte
 * aligned. The size should be a multiple of 2. If not, it is rounded down to the next multiple
 * of 2.
 *
 * \param   xDest_pu16      destination address
 * \param   xSrc_pcu16      source address
 * \param   numBytes_u32    number of bytes to be copied
 * \seealso     rba_BswSrv_MemCopy8, rba_BswSrv_MemCopy32, rba_BswSrv_MemCopy64
 ***************************************************************************************************
 */
LOCAL_INLINE void rba_BswSrv_MemCopy16(uint16* xDest_pu16, const uint16* xSrc_pcu16, uint32 numBytes_u32)
{
    uint32 ctLoop_u32;

    for(ctLoop_u32 = 0u; ctLoop_u32 < (numBytes_u32 / 2u); ctLoop_u32++)
    {
        *xDest_pu16 = *xSrc_pcu16;
        xDest_pu16++;
        xSrc_pcu16++;
    }

    return;
}

/**
 ***************************************************************************************************
 * rba_BswSrv_MemCopy8 - copy non overlapping memory
 *
 * Memory copy routine. Source and destination must not overlap.
 *
 * \param   xDest_pu8       destination address
 * \param   xSrc_pcu8       source address
 * \param   numBytes_u32    number of bytes to be copied
 * \seealso     rba_BswSrv_MemCopy16, rba_BswSrv_MemCopy32, rba_BswSrv_MemCopy64
 ***************************************************************************************************
 */
LOCAL_INLINE void rba_BswSrv_MemCopy8(uint8* xDest_pu8, const uint8* xSrc_pcu8, uint32 numBytes_u32)
{
    uint32 ctLoop_u32;

    for(ctLoop_u32 = 0u; ctLoop_u32 < numBytes_u32; ctLoop_u32++)
    {
        *xDest_pu8 = *xSrc_pcu8;
        xDest_pu8++;
        xSrc_pcu8++;
    }

    return;
}

/**
 ***************************************************************************************************
 * rba_BswSrv_MemCompare64 - compare memory in 64 Bit blocks
 *
 * Memory compare routine. Pointer parameters must be 8 Byte aligned. The size should be a
 * multiple of 8. If not, it is rounded down to the next multiple of 8.
 *
 * \param   xSrc1_pcu32     first source address
 * \param   xSrc2_pcu32     second source address
 * \param   numBytes_u32    number of bytes to be compared
 * \return  stEqual_u32     result of comparison
 * \retval  0               memory area contents are equal
 * \retval  1               memory area contents differ
 * \seealso     rba_BswSrv_MemCompare8, rba_BswSrv_MemCompare16, rba_BswSrv_MemCompare32
 ***************************************************************************************************
 */
/* MR12 RULE 2.7 VIOLATION: xSrc1_pcu64 and xSrc1_pcu64 are definitely used, but checker ignores assembly code. */
LOCAL_INLINE uint32 rba_BswSrv_MemCompare64(const rba_BswSrv_uint64* xSrc1_pcu64, const rba_BswSrv_uint64* xSrc2_pcu64, uint32 numBytes_u32)
{
#if defined(RBA_BSWSRV_PRV_IFX_ASM)
    uint32 stEqual_u32;
    rba_BswSrv_uint64 xTemp1_u64;
    rba_BswSrv_uint64 xTemp2_u64;
    uint8* ctLoop_pu8;

    /* initialize return value */
    stEqual_u32 = 1u;
    if (numBytes_u32 > 7u)
    {
        /* MISRA RULE 11.3 VIOLATION: cast is required for inline assembly */
        ctLoop_pu8 = (uint8*)((numBytes_u32 / 8u) - 1u);

        /* fast forward compare loop */
        #ifdef __TASKING__
        __asm volatile("        \n\
        1:                      \n\
            ld.d   %4,[%1+]8    \n\
            ld.d   %5,[%2+]8    \n\
            jne    %4.0,%5.0,2n \n\
            jne    %4.1,%5.1,2n \n\
            loop   %3,1p        \n\
            mov    %0,#0        \n\
        2:                      "
        : "=d"(stEqual_u32),"=a"(xSrc1_pcu64),"=a"(xSrc2_pcu64),"=a"(ctLoop_pu8),"=e"(xTemp1_u64),"=e"(xTemp2_u64)
        /*     0                1                2                3                4                5    */
        : "0" (stEqual_u32),"1"(xSrc1_pcu64),"2"(xSrc2_pcu64),"3"(ctLoop_pu8): "memory");
        #else
        asm volatile("          \n\
        1:                      \n\
            ld.d   %A4,[%1+]8   \n\
            ld.d   %A5,[%2+]8   \n\
            jne    %L4,%L5,2f   \n\
            jne    %H4,%H5,2f   \n\
            loop   %3,1b        \n\
            mov    %0,0         \n\
        2:                      "
        : "+d"(stEqual_u32),"+a"(xSrc1_pcu64),"+a"(xSrc2_pcu64),"+a"(ctLoop_pu8),"=d"(xTemp1_u64),"=d"(xTemp2_u64): : "memory");
        /*     0                 1                 2                 3                4                5      */
        #endif
    }
#else
    uint32 stEqual_u32 = 0u;
    uint32 ctLoop_u32;

    for(ctLoop_u32 = 0u; ctLoop_u32 < (numBytes_u32 / 8u); ctLoop_u32++)
    {
        /* MISRA RULE 12.13 VIOLATION: required for code optimization */
        if (*xSrc1_pcu64++ != *xSrc2_pcu64++)
        {
            stEqual_u32 = 1u;
            break;
        }
    }
#endif
    return stEqual_u32;
}

/**
 ***************************************************************************************************
 * rba_BswSrv_MemCompare32 - compare memory in 32 Bit blocks
 *
 * Memory compare routine. Pointer parameters must be 4 Byte aligned. The size should be a
 * multiple of 4. If not, it is rounded down to the next multiple of 4.
 *
 * \param   xSrc1_pcu32     first source address
 * \param   xSrc2_pcu32     second source address
 * \param   numBytes_u32    number of bytes to be compared
 * \return  stEqual_u32     result of comparison
 * \retval  0               memory area contents are equal
 * \retval  1               memory area contents differ
 * \seealso     rba_BswSrv_MemCompare8, rba_BswSrv_MemCompare16, rba_BswSrv_MemCompare64
 ***************************************************************************************************
 */
/* MR12 RULE 2.7 VIOLATION: xSrc1_pcu32 and xSrc1_pcu32 are definitely used, but checker ignores assembly code. */
LOCAL_INLINE uint32 rba_BswSrv_MemCompare32(const uint32* xSrc1_pcu32, const uint32* xSrc2_pcu32, uint32 numBytes_u32)
{
#if defined(RBA_BSWSRV_PRV_IFX_ASM)
    uint32 stEqual_u32;
    uint32 xTemp1_u32;
    uint32 xTemp2_u32;
    uint8* ctLoop_pu8;

    /* initialize return value */
    stEqual_u32 = 1u;

    if (numBytes_u32 > 3u)
    {
        /* MISRA RULE 11.3 VIOLATION: cast is required for inline assembly */
        ctLoop_pu8 = (uint8*)((numBytes_u32 / 4u) - 1u);

        /* fast forward compare loop */
        #ifdef __TASKING__
        __asm volatile( "       \n\
        1:                      \n\
            ld.w   %4,[%1+]4    \n\
            ld.w   %5,[%2+]4    \n\
            jne    %4,%5,2n     \n\
            loop   %3,1p        \n\
            mov    %0,#0        \n\
        2:                      "
        : "=d"(stEqual_u32),"=a"(xSrc1_pcu32),"a"(xSrc2_pcu32),"a"(ctLoop_pu8),"=d"(xTemp1_u32),"=d"(xTemp2_u32)
        /*     0                1                2                 3               4                5     */
        : "0" (stEqual_u32),"1"(xSrc1_pcu32),"2"(xSrc2_pcu32),"3"(ctLoop_pu8) : "memory");
        #else
        asm volatile("          \n\
        1:                      \n\
            ld.w   %4,[%1+]4    \n\
            ld.w   %5,[%2+]4    \n\
            jne    %4,%5,2f     \n\
            loop   %3,1b        \n\
            mov    %0,0         \n\
        2:                      "
        : "+d"(stEqual_u32),"+a"(xSrc1_pcu32),"+a"(xSrc2_pcu32),"+a"(ctLoop_pu8),"=d"(xTemp1_u32),"=d"(xTemp2_u32): : "memory");
        /*     0                 1                 2                 3                4                5      */
        #endif
    }
#else
    uint32 stEqual_u32 = 0u;
    uint32 ctLoop_u32;

    for(ctLoop_u32 = 0u; ctLoop_u32 < (numBytes_u32 / 4u); ctLoop_u32++)
    {
        /* MISRA RULE 12.13 VIOLATION: required for code optimization */
        if (*xSrc1_pcu32++ != *xSrc2_pcu32++)
        {
            stEqual_u32 = 1u;
            break;
        }
    }
#endif
    return stEqual_u32;
}

/**
 ***************************************************************************************************
 * rba_BswSrv_MemCompare16 - compare memory in 16 Bit blocks
 *
 * Memory compare routine. Pointer parameters must be 2 Byte aligned. The size should be a
 * multiple of 2. If not, it is rounded down to the next multiple of 2.
 *
 * \param   xSrc1_pcu16     first source address
 * \param   xSrc2_pcu16     second source address
 * \param   numBytes_u32    number of bytes to be compared
 * \return  stEqual_u32     result of comparison
 * \retval  0               memory area contents are equal
 * \retval  1               memory area contents differ
 * \seealso     rba_BswSrv_MemCompare8, rba_BswSrv_MemCompare32, rba_BswSrv_MemCompare64
 ***************************************************************************************************
 */
/* MR12 RULE 2.7 VIOLATION: xSrc1_pcu16 and xSrc1_pcu16 are definitely used, but checker ignores assembly code. */
LOCAL_INLINE uint32 rba_BswSrv_MemCompare16(const uint16* xSrc1_pcu16, const uint16* xSrc2_pcu16, uint32 numBytes_u32)
{
#if defined(RBA_BSWSRV_PRV_IFX_ASM)
    uint32 stEqual_u32;
    uint32 xTemp1_u32;
    uint32 xTemp2_u32;
    uint8* ctLoop_pu8;

    /* initialize return value */
    stEqual_u32 = 1u;

    if (numBytes_u32 > 1u)
    {
        /* MISRA RULE 11.3 VIOLATION: cast is required for inline assembly */
        ctLoop_pu8 = (uint8*)((numBytes_u32 / 2u) - 1u);

        /* fast forward compare loop */
        #ifdef __TASKING__
        __asm volatile("       \n\
        1:                     \n\
            ld.hu  %4,[%1+]2   \n\
            ld.hu  %5,[%2+]2   \n\
            jne    %4,%5,2n    \n\
            loop   %3,1p       \n\
            mov    %0,#0       \n\
        2:                     "
        : "=d"(stEqual_u32),"a"(xSrc1_pcu16),"a"(xSrc2_pcu16),"a"(ctLoop_pu8),"=d"(xTemp1_u32),"=d"(xTemp2_u32)
        /*     0                1                2                3                4                5     */
        : "0" (stEqual_u32),"1"(xSrc1_pcu16),"2"(xSrc2_pcu16),"3"(ctLoop_pu8) : "memory");
        #else
        asm volatile("          \n\
        1:                      \n\
            ld.hu  %4,[%1+]2    \n\
            ld.hu  %5,[%2+]2    \n\
            jne    %4,%5,2f     \n\
            loop   %3,1b        \n\
            mov    %0,0         \n\
        2:                      "
        : "+d"(stEqual_u32),"+a"(xSrc1_pcu16),"+a"(xSrc2_pcu16),"+a"(ctLoop_pu8),"=d"(xTemp1_u32),"=d"(xTemp2_u32): : "memory");
        /*     0                 1                 2                 3                4                5      */
        #endif
    }
#else
    uint32 stEqual_u32 = 0u;
    uint32 ctLoop_u32;

    for(ctLoop_u32 = 0u; ctLoop_u32 < (numBytes_u32 / 2u); ctLoop_u32++)
    {
        /* MISRA RULE 12.13 VIOLATION: required for code optimization */
        if (*xSrc1_pcu16++ != *xSrc2_pcu16++)
        {
            stEqual_u32 = 1u;
            break;
        }
    }
#endif
    return stEqual_u32;
}

/**
 ***************************************************************************************************
 * rba_BswSrv_MemCompare8 - compare memory
 *
 * Memory compare routine.
 *
 * \param   xSrc1_pcu8      pointer to the first source address
 * \param   xSrc2_pcu8      pointer to the second source address
 * \param   numBytes_u32    number of bytes to be compared
 * \return  stEqual_u32     result of comparison
 * \retval  0               memory area contents are equal
 * \retval  1               memory area contents differ
 * \seealso     rba_BswSrv_MemCompare16, rba_BswSrv_MemCompare32, rba_BswSrv_MemCompare64
 ***************************************************************************************************
 */
/* MR12 RULE 2.7 VIOLATION: xSrc1_pcu8 and xSrc1_pcu8 are definitely used, but checker ignores assembly code. */
LOCAL_INLINE uint32 rba_BswSrv_MemCompare8(const uint8* xSrc1_pcu8, const uint8* xSrc2_pcu8, uint32 numBytes_u32)
{
#if defined(RBA_BSWSRV_PRV_IFX_ASM)
    uint32 stEqual_u32;
    uint32 xTemp1_u32;
    uint32 xTemp2_u32;
    uint8* ctLoop_pu8;

    /* initialize return value */
    stEqual_u32 = 1u;

    if (numBytes_u32 > 0u)
    {
        /* MISRA RULE 11.3 VIOLATION: cast is required for inline assembly */
        ctLoop_pu8 = (uint8*)(numBytes_u32 - 1u);

        /* fast forward compare loop */
        #ifdef __TASKING__
        __asm volatile( "       \n\
        1:                      \n\
            ld.bu  %4,[%1+]1    \n\
            ld.bu  %5,[%2+]1    \n\
            jne    %4,%5,2n     \n\
            loop   %3,1p        \n\
            mov    %0,#0        \n\
        2:                      "
        : "=d"(stEqual_u32),"=a"(xSrc1_pcu8),"=a"(xSrc2_pcu8),"=a"(ctLoop_pu8),"=d"(xTemp1_u32),"=d"(xTemp2_u32)
        /*     0                1               2               3                4                5     */
        : "0" (stEqual_u32),"1"(xSrc1_pcu8),"2"(xSrc2_pcu8),"3"(ctLoop_pu8) : "memory");
        #else
        asm volatile("          \n\
        1:                      \n\
            ld.bu  %4,[%1+]1    \n\
            ld.bu  %5,[%2+]1    \n\
            jne    %4,%5,2f     \n\
            loop   %3,1b        \n\
            mov    %0,0         \n\
        2:                      \n\
        "
        : "+d"(stEqual_u32),"+a"(xSrc1_pcu8),"+a"(xSrc2_pcu8),"+a"(ctLoop_pu8),"=d"(xTemp1_u32),"=d"(xTemp2_u32): : "memory");
        /*   0                   1                2                3                4                5       */
        #endif
    }
#else
    uint32 stEqual_u32 = 0u;
    uint32 ctLoop_u32;

    for(ctLoop_u32 = 0u; ctLoop_u32 < numBytes_u32; ctLoop_u32++)
    {
        /* MISRA RULE 12.13 VIOLATION: required for code optimization */
        if (*xSrc1_pcu8++ != *xSrc2_pcu8++)
        {
            stEqual_u32 = 1u;
            break;
        }
    }
#endif
    return stEqual_u32;
}

/**
 ***************************************************************************************************
 * rba_BswSrv_MemSet64 - initialize memory with 64 Bit data
 *
 * Memory initialization routine. 64 Bit Pattern is written to the destination.
 * Destination must be 4 Byte aligned. The size should be a multiple of 8. If not, it is rounded
 * down to the next multiple of 8.
 *
 * \param   xDest_pu32      destination address
 * \param   Pattern_u32     fill pattern
 * \param   numBytes_u32    number of bytes to be initialized
 * \seealso     rba_BswSrv_MemSet8, rba_BswSrv_MemSet16, rba_BswSrv_MemSet32
 ***************************************************************************************************
 */
/* MR12 RULE 2.7 VIOLATION: xDest_pu64 and xPattern_u64 are definitely used, but checker ignores assembly code. */
LOCAL_INLINE void rba_BswSrv_MemSet64(rba_BswSrv_uint64* xDest_pu64, rba_BswSrv_uint64 xPattern_u64, uint32 numBytes_u32)
{
#if defined(RBA_BSWSRV_PRV_IFX_ASM)
    uint8* ct_pu8;

    if (numBytes_u32 > 7u)
    {
        /* MISRA RULE 11.3 VIOLATION: cast is required for inline assembly */
        ct_pu8      = (uint8*)(((numBytes_u32) / 8u) - 1u);

        /* fast forward copy loop */
        #ifdef __TASKING__
        __asm volatile("        \n\
        1:                      \n\
           st.d   [%0+]8,%2     \n\
           loop   %1,1p         "
        : "=a"(xDest_pu64),"=a"(ct_pu8): "e"(xPattern_u64),"0"(xDest_pu64),"1"(ct_pu8) : "memory");
        /*    0               1            2     */
        #else
        asm volatile("          \n\
        1:                      \n\
            st.d   [%0+]8,%A2   \n\
            loop   %1,1b        "
        : "+a"(xDest_pu64),"+a"(ct_pu8): "d"(xPattern_u64): "memory");
        /*     0                1            2     */
        #endif
    }
#elif defined(RBA_BSWSRV_PRV_POWER_ASM)
    if (numBytes_u32 > 7u)
    {
        uint32 ctLoop_u32 = numBytes_u32 / 8u;

#  if defined(RBA_BSWSRV_CFG_JDP_PIC_SUPPORT)
        /* R30 is used exclusively by the compiler for position independent code. Therefore it must not be specified in clobber list. */
        /* fast forward copy loop */
        asm volatile("                      \n\
                mr   %%r29,%%r30            \n\
                mr   %%r30,%H[Pattern]      \n\
                mr   %%r31,%L[Pattern]      \n\
                mtctr   %[ctLoop]           \n\
            1:                              \n\
                e_stmw  %%r30,0(%[Dest])    \n\
                se_addi %[Dest],8           \n\
                e_bc 2,lt,1b                \n\
                mr   %%r30,%%r29            \n\
            " : [ctLoop] "+r"(ctLoop_u32), [Dest] "+wr"(xDest_pu64) : [Pattern] "r"(xPattern_u64) : "ctr", "r0","r29", "r31", "memory");
#  else
        /* fast forward copy loop */
        asm volatile("                      \n\
                mr   %%r30,%H[Pattern]      \n\
                mr   %%r31,%L[Pattern]      \n\
                mtctr   %[ctLoop]           \n\
            1:                              \n\
                e_stmw  %%r30,0(%[Dest])    \n\
                se_addi %[Dest],8           \n\
                e_bc 2,lt,1b                \n\
            " : [ctLoop] "+r"(ctLoop_u32), [Dest] "+wr"(xDest_pu64) : [Pattern] "r"(xPattern_u64) : "ctr", "r0","r30", "r31", "memory");
#  endif
    }
#else
    uint32 ctLoop_u32;

    for(ctLoop_u32 = 0u; ctLoop_u32 < (numBytes_u32 / 8u); ctLoop_u32++)
    {
        *xDest_pu64 = xPattern_u64;
        xDest_pu64++;
    }
#endif
    return;
}

/**
 ***************************************************************************************************
 * rba_BswSrv_MemSet32 - initialize memory with 32 Bit data
 *
 * Memory initialization routine. 32 Bit Pattern is written to the destination.
 * Destination must be 4 Byte aligned. The size should be a multiple of 4. If not, it is rounded
 * down to the next multiple of 4.
 *
 * \param   xDest_pu32      destination address
 * \param   Pattern_u32     fill pattern
 * \param   numBytes_u32    number of bytes to be initialized
 * \seealso     rba_BswSrv_MemSet8, rba_BswSrv_MemSet16, rba_BswSrv_MemSet64
 ***************************************************************************************************
 */
LOCAL_INLINE void rba_BswSrv_MemSet32(uint32* xDest_pu32, uint32 xPattern_u32, uint32 numBytes_u32)
{
    uint32 ctLoop_u32;

    for(ctLoop_u32 = 0u; ctLoop_u32 < (numBytes_u32 / 4u); ctLoop_u32++)
    {
        *xDest_pu32 = xPattern_u32;
        xDest_pu32++;
    }

    return;
}

/**
 ***************************************************************************************************
 * rba_BswSrv_MemSet16 - initialize memory with 16 Bit data
 *
 * Memory initialization routine. 16 Bit Pattern is written to the destination.
 * Destination must be 2 Byte aligned. The size should be a multiple of 2. If not, it is rounded
 * down to the next multiple of 2.
 *
 * \param   xDest_pu32      destination address
 * \param   Pattern_u32     fill pattern
 * \param   numBytes_u32    number of bytes to be initialized
 * \seealso     rba_BswSrv_MemSet8, rba_BswSrv_MemSet32, rba_BswSrv_MemSet64
 ***************************************************************************************************
 */
LOCAL_INLINE void rba_BswSrv_MemSet16(uint16* xDest_pu16, uint32 xPattern_u32, uint32 numBytes_u32)
{
    uint32 ctLoop_u32;

    for(ctLoop_u32 = 0u; ctLoop_u32 < (numBytes_u32 / 2u); ctLoop_u32++)
    {
        *xDest_pu16 = (uint16)xPattern_u32;
        xDest_pu16++;
    }

    return;
}

/**
 ***************************************************************************************************
 * rba_BswSrv_MemSet8 - initialize memory with 8 Bit data
 *
 * Memory initialization routine. 8 Bit Pattern is written to the destination.
 *
 * \param   xDest_pu8       destination address
 * \param   xPattern_u32    fill pattern, only lower 8 bit used
 * \param   numBytes_u32    number of bytes to be initialized
 * \seealso     rba_BswSrv_MemSet16, rba_BswSrv_MemSet32, rba_BswSrv_MemSet64
 ***************************************************************************************************
 */
LOCAL_INLINE void rba_BswSrv_MemSet8(uint8* xDest_pu8, uint32 xPattern_u32, uint32 numBytes_u32)
{
    uint32 ctLoop_u32;

    for(ctLoop_u32 = 0u; ctLoop_u32 < numBytes_u32; ctLoop_u32++)
    {
        *xDest_pu8 = (uint8)xPattern_u32;
        xDest_pu8++;
    }

    return;
}

/* end of #ifndef RBA_BSWSRV_H */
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
