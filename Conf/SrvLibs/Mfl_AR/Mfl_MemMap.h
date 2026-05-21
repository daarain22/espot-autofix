/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2013. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\Mfl$
 * $Class_____:H$
 * $Name______:Mfl_MemMap$
 * $Variant___:15.03.00_COMMON$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/

#ifndef MFL_MEMMAP_H
#define MFL_MEMMAP_H


/* MFL_MEMMAP_H */
#endif

/* MISRA RULE 19.15 VIOLATION: The MemMap header shall have no include protection because of the concept of MemMap.
   The MemMep header could be included multiple times in a c file. */
#define MFL_MEMMAP_ERROR

/**********************************************************************************************************************
 **                                        Definitions for module Mfl                                                **
 *********************************************************************************************************************/

/* MISRA RULE 3.4 VIOLATION: The below pragma is set to map Normal configuration to Standard flash */
#if   defined (MFL_START_SEC_CODE)
	#define BSW_START_SEC_CODE
	#include "Bsw_MemMap.h"
	# undef MFL_START_SEC_CODE
	# undef MFL_MEMMAP_ERROR
#elif defined (MFL_STOP_SEC_CODE)
	#define BSW_STOP_SEC_CODE
	#include "Bsw_MemMap.h"
	# undef MFL_STOP_SEC_CODE
	# undef MFL_MEMMAP_ERROR

/* MISRA RULE 3.4 VIOLATION: The below pragma is set to map Slow configuration to Standard flash */
#elif defined (MFL_START_SEC_CODE_SLOW)
	#define BSW_START_SEC_CODE
	#include "Bsw_MemMap.h"
	# undef MFL_START_SEC_CODE_SLOW
	# undef MFL_MEMMAP_ERROR
#elif defined (MFL_STOP_SEC_CODE_SLOW)
	#define BSW_STOP_SEC_CODE
	#include "Bsw_MemMap.h"
	# undef MFL_STOP_SEC_CODE_SLOW
	# undef MFL_MEMMAP_ERROR

/* MISRA RULE 3.4 VIOLATION: The below pragma is to map Fast configuration to SPRAM */
#elif defined (MFL_START_SEC_CODE_FAST)
	#define BSW_START_SEC_CODE_FAST
	#include "Bsw_MemMap.h"
	# undef MFL_START_SEC_CODE_FAST
	# undef MFL_MEMMAP_ERROR
#elif defined (MFL_STOP_SEC_CODE_FAST)
	#define BSW_STOP_SEC_CODE_FAST
	#include "Bsw_MemMap.h"
	# undef MFL_STOP_SEC_CODE_FAST
	# undef MFL_MEMMAP_ERROR

#elif defined MFL_MEMMAP_ERROR
# error "Mfl_MemMap.h, wrong #pragma command"
#endif

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 *   
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:Mfl_MemMap$
 **********************************************************************************************************************
</BASDKey>*/
