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
 * $Name______:Bfx_MemMap$
 * $Variant___:15.03.00_COMMON$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/

#ifndef BFX_MEMMAP_H
#define BFX_MEMMAP_H


/* BFX_MEMMAP_H */
#endif

/* MISRA RULE 19.15 VIOLATION: The MemMap header shall have no include protection because of the concept of MemMap.
   The MemMep header could be included multiple times in a c file. */
#define BFX_MEMMAP_ERROR

/**********************************************************************************************************************
 **                                        Definitions for module Bfx                                                **
 *********************************************************************************************************************/

/* MISRA RULE 3.4 VIOLATION: The below pragma is set to map Normal configuration to Standard flash */
#if   defined (BFX_START_SEC_CODE)
	#define BSW_START_SEC_CODE
   	#include "Bsw_MemMap.h"
   	#undef BFX_START_SEC_CODE
   	# undef BFX_MEMMAP_ERROR
#elif defined (BFX_STOP_SEC_CODE)
	#define BSW_STOP_SEC_CODE
   	#include "Bsw_MemMap.h"
	# undef BFX_STOP_SEC_CODE
	# undef BFX_MEMMAP_ERROR

/* MISRA RULE 3.4 VIOLATION: The below pragma is set to map Slow configuration to Standard flash */
#elif defined (BFX_START_SEC_CODE_SLOW)
	#define BSW_START_SEC_CODE
   	#include "Bsw_MemMap.h"
	# undef BFX_START_SEC_CODE_SLOW
	# undef BFX_MEMMAP_ERROR
#elif defined (BFX_STOP_SEC_CODE_SLOW)
	#define BSW_STOP_SEC_CODE
   	#include "Bsw_MemMap.h"
	# undef BFX_STOP_SEC_CODE_SLOW
	# undef BFX_MEMMAP_ERROR

/* MISRA RULE 3.4 VIOLATION: The below pragma is to map Fast configuration to SPRAM */
#elif defined (BFX_START_SEC_CODE_FAST)
	#define BSW_START_SEC_CODE_FAST
	#include "Bsw_MemMap.h"
	# undef BFX_START_SEC_CODE_FAST
	# undef BFX_MEMMAP_ERROR
#elif defined (BFX_STOP_SEC_CODE_FAST)
	#define BSW_STOP_SEC_CODE_FAST
  	#include "Bsw_MemMap.h"
	# undef BFX_STOP_SEC_CODE_FAST
	# undef BFX_MEMMAP_ERROR

#elif defined BFX_MEMMAP_ERROR
# error "Bfx_MemMap.h, wrong #pragma command"
#endif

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
 * End of header file: $Name______:Bfx_MemMap$
 **********************************************************************************************************************
</BASDKey>*/
