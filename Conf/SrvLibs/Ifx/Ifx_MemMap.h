/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Development\Dev_MVC_B$
 * $Class_____:H$
 * $Name______:Ifx_MemMap$
 * $Variant___:15.03.00_COMMON$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/

#ifndef IFX_MEMMAP_H
#define IFX_MEMMAP_H


/* IFX_MEMMAP_H */
#endif

/* MISRA RULE 19.15 VIOLATION: The MemMap header shall have no include protection because of the concept of MemMap.
   The MemMep header could be included multiple times in a c file. */
#define IFX_MEMMAP_ERROR

/**********************************************************************************************************************
 **                                        Definitions for module Ifx                                                **
 *********************************************************************************************************************/

/* MISRA RULE 3.4 VIOLATION: The below pragma is set to map Normal configuration to Standard flash */
#if   defined (IFX_START_SEC_CODE)
	#define BSW_START_SEC_CODE
	#include "Bsw_MemMap.h"
	# undef IFX_START_SEC_CODE
	# undef IFX_MEMMAP_ERROR
#elif defined (IFX_STOP_SEC_CODE)
	#define BSW_STOP_SEC_CODE
	#include "Bsw_MemMap.h"
	# undef IFX_STOP_SEC_CODE
	# undef IFX_MEMMAP_ERROR

/* MISRA RULE 3.4 VIOLATION: The below pragma is set to map Slow configuration to Standard flash */
#elif defined (IFX_START_SEC_CODE_SLOW)
	#define BSW_START_SEC_CODE
	#include "Bsw_MemMap.h"
	# undef IFX_START_SEC_CODE_SLOW
	# undef IFX_MEMMAP_ERROR
#elif defined (IFX_STOP_SEC_CODE_SLOW)
	#define BSW_STOP_SEC_CODE
	#include "Bsw_MemMap.h"
	# undef IFX_STOP_SEC_CODE_SLOW
	# undef IFX_MEMMAP_ERROR

/* MISRA RULE 3.4 VIOLATION: The below pragma is to map Fast configuration to SPRAM */
#elif defined (IFX_START_SEC_CODE_FAST)
	#define BSW_START_SEC_CODE_FAST
	#include "Bsw_MemMap.h"
	# undef IFX_START_SEC_CODE_FAST
	# undef IFX_MEMMAP_ERROR
#elif defined (IFX_STOP_SEC_CODE_FAST)
	#define BSW_STOP_SEC_CODE_FAST
	#include "Bsw_MemMap.h"
	# undef IFX_STOP_SEC_CODE_FAST
	# undef IFX_MEMMAP_ERROR

#elif defined IFX_MEMMAP_ERROR
# error "Ifx_MemMap.h, wrong #pragma command"
#endif

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:Ifx_MemMap$
 **********************************************************************************************************************
</BASDKey>*/
