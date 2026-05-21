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
 * $Name______:rba_Runtime_Driver_Prv$
 * $Variant___:AR40.6.2.0$
 * $Revision__:1$
 ***********************************************************************************************************************
</BASDKey>*/

#ifndef RBA_RUNTIME_DRIVER_PRV_H_
#define RBA_RUNTIME_DRIVER_PRV_H_

/*!
 * \rba_comp rba_Runtime
 * \ingroup EbOS
 *  @{
 */


/*! \file
 *
 * \brief Runtime measurement driver private header
 */

/*
 ***********************************************************************************************************************
 * Includes
 ***********************************************************************************************************************
 */

#include "rba_Runtime.h"
#include "rba_Runtime_Driver_OS_Inl.h"


/*
 ***********************************************************************************************************************
 * Preprocessor defines
 ***********************************************************************************************************************
 */

/* Macro to define the not called function to deactivate the measure */
/* MISRA RULE 11.3 VIOLATION: Cast from function pointer to integral type is necessary in this case */
#define RBA_RUNTIME_NOT_CALLED (uint32)&rba_Runtime_DriverPauseFunction


/*
 ***********************************************************************************************************************
 * Prototypes
 ***********************************************************************************************************************
 */

#if (RBA_RUNTIME_CTRL == STD_ON)

# define RBA_RUNTIME_START_SEC_CODE_SLOW
# include "rba_Runtime_MemMap.h"

FUNC (void, RBA_RUNTIME_CODE_SLOW) rba_Runtime_DriverPreOSInit (void);
/* Function to set a breakpoint to a function that is never called */
FUNC (void, RBA_RUNTIME_CODE_SLOW) rba_Runtime_DriverPauseFunction (void);

# define RBA_RUNTIME_STOP_SEC_CODE_SLOW
# include "rba_Runtime_MemMap.h"

# define RBA_RUNTIME_START_SEC_CODE
# include "rba_Runtime_MemMap.h"

/* rba_Runtime_Driver_#target#.c */
FUNC (void, RBA_RUNTIME_CODE) rba_Runtime_DriverInit (uint8_least coreId_qu8);
FUNC (void, RBA_RUNTIME_CODE) rba_Runtime_DriverShutdown (uint8_least coreId_qu8);
FUNC (void, RBA_RUNTIME_CODE) rba_Runtime_DriverSetup (uint8_least coreId_qu8);
FUNC (void, RBA_RUNTIME_CODE) rba_Runtime_DriverDisable (uint8_least coreId_qu8);

# define RBA_RUNTIME_STOP_SEC_CODE
# include "rba_Runtime_MemMap.h"

/* JDP only, must be here in header because of MISRA ! */
# if (RBA_RUNTIME_TARGET == RBA_RUNTIME_TARGET_JDP)

#  define RBA_RUNTIME_START_SEC_CODE_RAM
#  include "rba_Runtime_MemMap.h"

 /* Trap handler, called directly from OS vector */
FUNC (void, RBA_RUNTIME_CODE_RAM) b_rba_Runtime_DebugException_Trap (void);

/* Service routine, called from b_rba_Runtime_DebugException_Trap */
RBA_RUNTIME_NOINLINE (FUNC (void, RBA_RUNTIME_CODE_RAM) rba_Runtime_DriverBrkSR (
    uint32 callerAddress_u32, uint32 contextId_u32));

#  define RBA_RUNTIME_STOP_SEC_CODE_RAM
#  include "rba_Runtime_MemMap.h"

# endif /* #if RBA_RUNTIME_TARGET == RBA_RUNTIME_TARGET_JDP */

#endif /* if (RBA_RUNTIME_CTRL == STD_ON) */


/*<BASDKey>
 ***********************************************************************************************************************
 * End of header file: $Name___:$
 ***********************************************************************************************************************
</BASDKey>*/

/*! @} */

#endif /* RBA_RUNTIME_DRIVER_PRV_H_ */
