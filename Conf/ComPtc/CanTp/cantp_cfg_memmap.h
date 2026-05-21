/* BASDKey_start */
/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************/
/* BASDKey_end */
/* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\CanTp$
* $Class_____:H_TPL$
* $Name______:CanTp_Cfg_MemMap$
* $Variant___:AR40.7.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

// ---- Section mapping for CanTp ----------------------

/* MemMap.h for AUTOSAR CanTp R4.0 Rev 2 */

#define MEMMAP_ERROR

/* ============================   BSW   ============================ */
#if defined CANTP_START_SEC_RAM_CLEARED
	#if defined CANTP_WAS_STARTED_SEC_RAM_CLEARED
		#error CANTP_WAS_STARTED_SEC_RAM_CLEARED already defined
	#endif
	#define BSW_START_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef BSW_START_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR
	#undef CANTP_START_SEC_RAM_CLEARED
	#define CANTP_WAS_STARTED_SEC_RAM_CLEARED

#elif defined CANTP_STOP_SEC_RAM_CLEARED
	#if ! defined CANTP_WAS_STARTED_SEC_RAM_CLEARED
		#error CANTP_STOP_SEC_RAM_CLEARED without START_SEC
	#else
		#undef CANTP_WAS_STARTED_SEC_RAM_CLEARED
	#endif
	#define BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR
	#undef CANTP_STOP_SEC_RAM_CLEARED

#elif defined CANTP_START_SEC_RAM_INIT
	#if defined CANTP_WAS_STARTED_SEC_RAM_INIT
		#error CANTP_WAS_STARTED_SEC_RAM_INIT already defined
	#endif
	#define BSW_START_SEC_DEFAULT_RAM0_INIT_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef BSW_START_SEC_DEFAULT_RAM0_INIT_UNSPECIFIED
    #undef MEMMAP_ERROR
	#undef CANTP_START_SEC_RAM_INIT
	#define CANTP_WAS_STARTED_SEC_RAM_INIT

#elif defined CANTP_STOP_SEC_RAM_INIT
	#if ! defined CANTP_WAS_STARTED_SEC_RAM_INIT
		#error CANTP_STOP_SEC_RAM_INIT without START_SEC
	#else
		#undef CANTP_WAS_STARTED_SEC_RAM_INIT
	#endif
	#define BSW_STOP_SEC_DEFAULT_RAM0_INIT_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef BSW_STOP_SEC_DEFAULT_RAM0_INIT_UNSPECIFIED
    #undef MEMMAP_ERROR
	#undef CANTP_STOP_SEC_RAM_INIT

#elif defined CANTP_START_SEC_ROM_CONST
	#if defined CANTP_WAS_STARTED_SEC_ROM_CONST
		#error CANTP_WAS_STARTED_SEC_ROM_CONST already defined
	#endif
	#define BSW_START_SEC_DEFAULT_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef BSW_START_SEC_DEFAULT_CONST_UNSPECIFIED
    #undef MEMMAP_ERROR
	#undef CANTP_START_SEC_ROM_CONST
	#define CANTP_WAS_STARTED_SEC_ROM_CONST

#elif defined CANTP_STOP_SEC_ROM_CONST
	#if ! defined CANTP_WAS_STARTED_SEC_ROM_CONST
		#error CANTP_STOP_SEC_ROM_CONST without START_SEC
	#else
		#undef CANTP_WAS_STARTED_SEC_ROM_CONST
	#endif
	#define BSW_STOP_SEC_DEFAULT_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef BSW_STOP_SEC_DEFAULT_CONST_UNSPECIFIED
    #undef MEMMAP_ERROR
	#undef CANTP_STOP_SEC_ROM_CONST

#elif defined CANTP_START_SEC_ROM_CODE
	#if defined CANTP_WAS_STARTED_SEC_ROM_CODE
		#error CANTP_WAS_STARTED_SEC_ROM_CODE already defined
	#endif
	#define BSW_START_SEC_DEFAULT_CODE
    #include "Bsw_MemMap.h"
    #undef BSW_START_SEC_DEFAULT_CODE
    #undef MEMMAP_ERROR
	#undef CANTP_START_SEC_ROM_CODE
	#define CANTP_WAS_STARTED_SEC_ROM_CODE

#elif defined CANTP_STOP_SEC_ROM_CODE
	#if ! defined CANTP_WAS_STARTED_SEC_ROM_CODE
		#error CANTP_STOP_SEC_ROM_CODE without START_SEC
	#else
		#undef CANTP_WAS_STARTED_SEC_ROM_CODE
	#endif
	#define BSW_STOP_SEC_DEFAULT_CODE
    #include "Bsw_MemMap.h"
    #undef BSW_STOP_SEC_DEFAULT_CODE
    #undef MEMMAP_ERROR
	#undef CANTP_STOP_SEC_ROM_CODE

#elif defined MEMMAP_ERROR
    #error "CanTp_MemMap.h, wrong #pragma command"
#endif
