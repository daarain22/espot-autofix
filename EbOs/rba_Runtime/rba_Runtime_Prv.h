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
 * $Name______:rba_Runtime_Prv$
 * $Variant___:AR40.9.0.0$
 * $Revision__:0$
 ***********************************************************************************************************************
</BASDKey>*/

#ifndef RBA_RUNTIME_PRV_H_
#define RBA_RUNTIME_PRV_H_

/*!
 * \rba_comp rba_Runtime
 * \ingroup EbOS
 *  @{
 */


/*! \file
 *
 * \brief Runtime measurement private header
 */

/*
 ***********************************************************************************************************************
 * Includes
 ***********************************************************************************************************************
 */

#include "rba_Runtime.h"
#include "rba_Runtime_Compiler.h"


/*
 ***********************************************************************************************************************
 * Preprocessor defines
 ***********************************************************************************************************************
 */

/* Additional checks are made if defined, RAM and runtime usage is significant larger
 * In normal operation this should never be active */
#if 0
# define RBA_RUNTIME_DEBUG
#else
# ifdef RBA_RUNTIME_DEBUG
#  error Debug mode activated
# endif
#endif

/* Enable/disable test function (loop with nops) */
#if 0
# define RBA_RUNTIME_DEBUG_NOP_LOOP
#else
# ifdef RBA_RUNTIME_DEBUG_NOP_LOOP
#  error Nop loop activated
# endif
#endif

/* Macros for special values */
#define RBA_RUNTIME_ISR_MODE RBA_RUNTIME_MSB_U16
#define RBA_RUNTIME_INIT_MIN_U32 RBA_RUNTIME_MAX_U32


/* For controlled measurements */
#if (RBA_RUNTIME_CTRL == STD_ON)
/* Must we run on more than one configured core (to securely transfer data and setup the silicon)? */
/* Are we running in a single core system? */
# if (RBA_RUNTIME_NUM_CORES > 1u)
/* Definition for cross core commands (up to 4 cores are supported, access to combined commands inside uint32 variable
 * for performance improvement) */
#  define RBA_RUNTIME_CROSSCORECOM STD_ON
/* Enum substitute (because of not defined size of enums in ANSI C) type definition of cross core communication */
#  define RBA_RUNTIME_CCC_NOTHING 0u
/* Turn on: Initial command to turn a measure cycle on */
#  define RBA_RUNTIME_CCC_TURNON 1u
/* Trigger: Next cycle is triggered, copy buffer and reconfigure */
#  define RBA_RUNTIME_CCC_TRIGGER 2u
/* Turn off: End a measure cycle, do not copy something */
#  define RBA_RUNTIME_CCC_TURNOFF 3u
/* Calib: Calibrate the measure */
#  define RBA_RUNTIME_CCC_CALIB 4u
# else
#  define RBA_RUNTIME_CROSSCORECOM STD_OFF
# endif
#else /* #if (RBA_RUNTIME_CTRL == STD_ON) */
# define RBA_RUNTIME_CROSSCORECOM STD_OFF
#endif /* #if (RBA_RUNTIME_CTRL == STD_ON) */

/* If input structure is not in flash, define the macro to fetch it from RAM */
#if (RBA_RUNTIME_INTERFACE != RBA_RUNTIME_INTERFACE_CALIBMEAS)
#ifndef SchM_CData_rba_Runtime_rba_Runtime_Input_st
#if (RBA_RUNTIME_INTERFACE != RBA_RUNTIME_DUALMODE)
#  define SchM_CData_rba_Runtime_rba_Runtime_Input_st() ( &rba_Runtime_Input_st )
#else
#   define SchM_CData_rba_Runtime_rba_Runtime_Input_st() ((SchM_CData_rba_Runtime_rba_Runtime_InputSelection_b() > 0u) ? SchM_CData_rba_Runtime_rba_Runtime_InputCalib_st() : &rba_Runtime_Input_st)
#endif
#endif
#endif

/*
 ***********************************************************************************************************************
 * Prototypes
 ***********************************************************************************************************************
 */

/****** Slow memory ******/
#define RBA_RUNTIME_START_SEC_CODE_SLOW
#include "rba_Runtime_MemMap.h"
/* rba_Runtime_Mon.c */
FUNC (void, RBA_RUNTIME_CODE_SLOW) rba_Runtime_MonInit (void);
/* rba_Runtime_Ctrl.c */
#if (RBA_RUNTIME_CTRL == STD_ON)
FUNC (void, RBA_RUNTIME_CODE_SLOW) rba_Runtime_CtrlInit (void);
#endif
/* rba_Runtime_MT.c */
FUNC (void, RBA_RUNTIME_CODE_SLOW) rba_Runtime_MTInit (void);
/* rba_Runtime_IntCorr.c */
FUNC (void, RBA_RUNTIME_CODE_SLOW) rba_Runtime_IntCorrInit (void);
#define RBA_RUNTIME_STOP_SEC_CODE_SLOW
#include "rba_Runtime_MemMap.h"

/****** PRam memory ******/
#define RBA_RUNTIME_START_SEC_CODE_RAM
#include "rba_Runtime_MemMap.h"
/* rba_Runtime.c */
RBA_RUNTIME_NOINLINE (FUNC (void, RBA_RUNTIME_CODE_RAM) rba_Runtime_EmptyFct (void));
#define RBA_RUNTIME_STOP_SEC_CODE_RAM
#include "rba_Runtime_MemMap.h"

/****** PRam debug memory ******/
#ifdef RBA_RUNTIME_DEBUG_NOP_LOOP
# define RBA_RUNTIME_START_SEC_CODE_RAM_DEBUG
# include "rba_Runtime_MemMap.h"
/* rba_Runtime.c */
FUNC (void, RBA_RUNTIME_CODE_RAM_DEBUG) rba_Runtime_NopLoop (void);
# define RBA_RUNTIME_STOP_SEC_CODE_RAM_DEBUG
# include "rba_Runtime_MemMap.h"
#else
# define rba_Runtime_NopLoop()
#endif


/****** Normal memory ******/
#define RBA_RUNTIME_START_SEC_CODE
#include "rba_Runtime_MemMap.h"
/* rba_Runtime_Mon.c */
FUNC (void, RBA_RUNTIME_CODE) rba_Runtime_MonMainFunction (void);
/* rba_Runtime_IntCorr.c */
RBA_RUNTIME_NOINLINE (FUNC (void, RBA_RUNTIME_CODE) rba_Runtime_IntCorrPreOSInit_Wrapper (void));
RBA_RUNTIME_NOINLINE (FUNC (void, RBA_RUNTIME_CODE) rba_Runtime_IntCorrPreOSInit_WrapperMid (void));
FUNC (void, RBA_RUNTIME_CODE) rba_Runtime_IntCorrPreOSInit (void);
#if (RBA_RUNTIME_CTRL == STD_ON)
/* rba_Runtime_Ctrl.c */
FUNC (void, RBA_RUNTIME_CODE) rba_Runtime_CtrlMainFunction (void);
# if (RBA_RUNTIME_CROSSCORECOM == STD_ON)
FUNC (void, RBA_RUNTIME_CODE) rba_Runtime_CtrlCrossCoreMainFunction (uint8_least coreId_qu8, uint8_least cmd_qu8);
# endif
#endif


/* Debug and test */
#ifdef RBA_RUNTIME_DEBUG
FUNC (void, RBA_RUNTIME_CODE) rba_Runtime_Assert (void);
#else
# define rba_Runtime_Assert(x)
#endif

#define RBA_RUNTIME_STOP_SEC_CODE
#include "rba_Runtime_MemMap.h"

/****** Fast memory ******/
#define RBA_RUNTIME_START_SEC_CODE_FAST
#include "rba_Runtime_MemMap.h"
#if (RBA_RUNTIME_CTRL == STD_ON)
/* rba_Runtime_Ctrl.c */
FUNC (void, RBA_RUNTIME_CODE_FAST) rba_Runtime_CtrlConvertMonMsr (uint8_least id, uint32 rt_u32, uint32 respT_u32);
#endif
#define RBA_RUNTIME_STOP_SEC_CODE_FAST
#include "rba_Runtime_MemMap.h"

/*
 ***********************************************************************************************************************
 * Extern declarations
 ***********************************************************************************************************************
 */

#define RBA_RUNTIME_START_SEC_VAR_CLEARED
#include "rba_Runtime_MemMap.h"

#if (RBA_RUNTIME_CTRL == STD_ON)
# if (RBA_RUNTIME_CROSSCORECOM == STD_ON)
extern VAR (uint32, RBA_RUNTIME_VAR_CLEARED) rba_Runtime_CtrlCrossCoreCommand_u32;
# endif
#endif

#define RBA_RUNTIME_STOP_SEC_VAR_CLEARED
#include "rba_Runtime_MemMap.h"



#define RBA_RUNTIME_START_SEC_CONST
#include "rba_Runtime_MemMap.h"

#if (RBA_RUNTIME_CTRL == STD_ON)
/* Generate constant to deliver informations to the frontend (12 byte) */
extern CONST (volatile rba_Runtime_CtrlInfo_tst, RBA_RUNTIME_CONST) rba_Runtime_CtrlInfo_cst;
#endif

#define RBA_RUNTIME_STOP_SEC_CONST
#include "rba_Runtime_MemMap.h"



#define RBA_RUNTIME_START_SEC_VAR_CLEARED
#include "rba_Runtime_MemMap.h"

#if (RBA_RUNTIME_CTRL == STD_ON)
/* Checksum of addresses */
extern VAR (volatile uint32, RBA_RUNTIME_VAR_CLEARED) rba_Runtime_CtrlChecksum_u32;
#endif

#define RBA_RUNTIME_STOP_SEC_VAR_CLEARED
#include "rba_Runtime_MemMap.h"

/*! @} */

/*<BASDKey>
 ***********************************************************************************************************************
 * End of header file: $Name___:$
 ***********************************************************************************************************************
</BASDKey>*/

#endif /* RBA_RUNTIME_PRV_H_ */
