/*<BASDKey>
 ***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, 2011 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\rba_Runtime$
 * $Class_____:H$
 * $Name______:rba_Runtime_Chk$
 * $Variant___:AR40.9.0.0$
 * $Revision__:0$
 ***********************************************************************************************************************
</BASDKey>*/

#ifndef RBA_RUNTIME_CHK_H_
#define RBA_RUNTIME_CHK_H_

/*!
 * \rba_comp rba_Runtime
 * \ingroup EbOS
 *  @{
 */


/*! \file
 *
 * \brief Runtime measurement header to include and check the configuration
 */

/*
 ***********************************************************************************************************************
 * Includes
 ***********************************************************************************************************************
 */

#include "rba_Runtime_Cfg.h"
#include "rba_Runtime_Cfg_SchM.h"
#include "Os.h"

/*
 ***********************************************************************************************************************
 * Preprocessor defines
 ***********************************************************************************************************************
 */

/* Macros for special values */
#define RBA_RUNTIME_MAX_U32 0xffffffffuL
#define RBA_RUNTIME_MAX_U16 ((uint16)0xffff)
#define RBA_RUNTIME_MAX_U8 ((uint8)0xff)
#define RBA_RUNTIME_MSB_U32 0x80000000uL
#define RBA_RUNTIME_MSB_U16 ((uint16)0x8000)
#define RBA_RUNTIME_MSB_U8 ((uint8)0x80)
#define RBA_RUNTIME_LSB_U32 0x00000001uL

/* Macros to check limits without preprocessor */
#define RBA_RUNTIME_CHECK_LOWERLIMIT(name,val,min) \
extern uint8 rba_Runtime_StatesSizeNegative_IfToSmall_##name[2u*(val) - 2u*(min) + 1u];
#define RBA_RUNTIME_CHECK_UPPERLIMIT(name,val,max) \
extern uint8 rba_Runtime_StatesSizeNegative_IfToGreat_##name[2u*(max) - 2u*(val) + 1u];

/*
 ***********************************************************************************************************************
 * Config check and preparation
 ***********************************************************************************************************************
 */

/* Define number of cores */
#define RBA_RUNTIME_NUM_CORES OS_NUM_CORES

/* Define number of os objects (tasks+isrs) */
#define RBA_RUNTIME_NUM_TASKS OS_NUM_TASKS
#define RBA_RUNTIME_NUM_ISRS OS_NUM_ISRS
#define RBA_RUNTIME_NUM_OS_OBJECTS (RBA_RUNTIME_NUM_TASKS+RBA_RUNTIME_NUM_ISRS)

/* Target selection was made? */
#ifndef RBA_RUNTIME_TARGET
# define RBA_RUNTIME_TARGET_GENERIC 0u
# define RBA_RUNTIME_TARGET_IFX 1u
# define RBA_RUNTIME_TARGET_JDP 2u

# ifndef MCU_RB_MACHINE_FAM
#  define RBA_RUNTIME_TARGET RBA_RUNTIME_TARGET_GENERIC
# else
#  if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
#   define RBA_RUNTIME_TARGET RBA_RUNTIME_TARGET_IFX
#  elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
#   define RBA_RUNTIME_TARGET RBA_RUNTIME_TARGET_JDP
#  else
#   define RBA_RUNTIME_TARGET RBA_RUNTIME_TARGET_GENERIC
#  endif
# endif
#endif

/* For controlled measurements */
#if (RBA_RUNTIME_CTRL == STD_ON)

/* Check for max number of cores */
# if (RBA_RUNTIME_NUM_CORES > 4)
#  error Not more than 4 cores supported by cross core communication
# endif

#endif

/* For monitoring sample generation */
#ifndef RBA_RUNTIME_MON_SAMPLES_PER_MINUTE
# define RBA_RUNTIME_MON_SAMPLES_PER_MINUTE 60u
#endif

/* Too many samples per minute configured? */
#if (RBA_RUNTIME_MON_SAMPLES_PER_MINUTE > (RBA_RUNTIME_MAINFCT_CALLS_PER_SECOND * 60u))
# error RBA_RUNTIME_MON_SAMPLES_PER_MINUTE is to high in conjunction with low call frequency of main function
#endif


/* Check for possible overflow of monitoring samples (timer should not count MAX_U32 times in one sample) */
/* how many seconds takes one sample: 60 / RBA_RUNTIME_MON_SAMPLES_PER_MINUTE
   how many seconds without overflow: RBA_RUNTIME_MAX_U32 / RBA_RUNTIME_TICKS_PER_SECOND
   -> (60 / RBA_RUNTIME_MON_SAMPLES_PER_MINUTE > RBA_RUNTIME_MAX_U32 / RBA_RUNTIME_TICKS_PER_SECOND)
*/
/* Not possible with #if statement because values are not known by the preprocessor */
/* MR12 RULE 1.1 VIOLATION: Statement needed to check the configuration*/
RBA_RUNTIME_CHECK_UPPERLIMIT(MonSamplesPerMinuteInv, (60u / RBA_RUNTIME_MON_SAMPLES_PER_MINUTE) + 1u, RBA_RUNTIME_MAX_U32 / RBA_RUNTIME_TICKS_PER_SECOND);

/* Is this a simulation? */
#ifndef RBA_RUNTIME_SIMULATION
# define RBA_RUNTIME_SIMULATION STD_OFF
#endif


/*<BASDKey>
 ***********************************************************************************************************************
 * End of header file: $Name___:$
 ***********************************************************************************************************************
</BASDKey>*/

/*! @} */

#endif /* RBA_RUNTIME_CHK_H_ */
