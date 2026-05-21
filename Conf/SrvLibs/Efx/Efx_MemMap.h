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
 * $Name______:Efx_MemMap$
 * $Variant___:15.03.00_COMMON$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/

#ifndef EFX_MEMMAP_H
#define EFX_MEMMAP_H


/* EFX_MEMMAP_H */
#endif

/* MISRA RULE 19.15 VIOLATION: The MemMap header shall have no include protection because of the concept of MemMap.
   The MemMep header could be included multiple times in a c file. */
#define EFX_MEMMAP_ERROR

/**********************************************************************************************************************
 **                                        Definitions for module Efx                                                **
 *********************************************************************************************************************/

/* MISRA RULE 3.4 VIOLATION: The below pragma is set to map Normal configuration to Standard flash */
#if   defined (EFX_START_SEC_CODE)
	#define BSW_START_SEC_CODE
   	#include "Bsw_MemMap.h"
   	#undef EFX_START_SEC_CODE
   	#undef EFX_MEMMAP_ERROR
#elif defined (EFX_STOP_SEC_CODE)
	#define BSW_STOP_SEC_CODE
   	#include "Bsw_MemMap.h"
   	#undef EFX_STOP_SEC_CODE
	#undef EFX_MEMMAP_ERROR

/* MISRA RULE 3.4 VIOLATION: The below pragma is set to map Slow configuration to Standard flash */
#elif defined (EFX_START_SEC_CODE_SLOW)
	#define BSW_START_SEC_CODE
   	#include "Bsw_MemMap.h"
	# undef EFX_START_SEC_CODE_SLOW
	# undef EFX_MEMMAP_ERROR
#elif defined (EFX_STOP_SEC_CODE_SLOW)
	#define BSW_STOP_SEC_CODE
	#include "Bsw_MemMap.h"
	# undef EFX_STOP_SEC_CODE_SLOW
	# undef EFX_MEMMAP_ERROR

/* MISRA RULE 3.4 VIOLATION: The below pragma is to map Fast configuration to SPRAM */
#elif defined (EFX_START_SEC_CODE_FAST)
	#define BSW_START_SEC_CODE_FAST
  	#include "Bsw_MemMap.h"
	# undef EFX_START_SEC_CODE_FAST
	# undef EFX_MEMMAP_ERROR
#elif defined (EFX_STOP_SEC_CODE_FAST)
	#define BSW_STOP_SEC_CODE_FAST
	#include "Bsw_MemMap.h"
	# undef EFX_STOP_SEC_CODE_FAST
	# undef EFX_MEMMAP_ERROR

#elif defined EFX_MEMMAP_ERROR
# error "Efx_MemMap.h, wrong #pragma command"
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
 * End of header file: $Name______:Efx_MemMap$
 **********************************************************************************************************************
</BASDKey>*/
