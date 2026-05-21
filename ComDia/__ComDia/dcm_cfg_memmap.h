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
* $Namespace_:\Comp\Dcm$
* $Class_____:H_TPL$
* $Name______:Dcm_Cfg_MemMap$
* $Variant___:AR40.8.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
 */
/* MISRA RULE 19.15 VIOLATION: MemMap header file should not have header file protection */
/* Projects with RTE enabled and with Dcm_MemMap.h file generated as part of RTE code generation should retain the Dcm_MemMap.h file inclusion and the rest of the code should be avoided*/

/*#include "Dcm_MemMap.h"*/

/* Projects with RTE disabled or RTE projects which do not generate Dcm_MemMap.h as part of RTE code generation, should not have the Dcm_MemMap.h file inclusion, instead
***retain the below piece of the code */

/* MISRA RULE 19.15 VIOLATION: MemMap header file should not have header file protection */
#define MEMMAP_ERROR

#if defined(DCM_START_SEC_CODE)
    #if defined DCM_WAS_STARTED_SEC_ROM_CODE
		#error DCM_WAS_STARTED_SEC_ROM_CODE already defined
	#endif
	#define BSW_START_SEC_DEFAULT_CODE
    #include "Bsw_MemMap.h"
    #undef BSW_START_SEC_DEFAULT_CODE
    #undef MEMMAP_ERROR
	#undef DCM_START_SEC_CODE
	#define DCM_WAS_STARTED_SEC_ROM_CODE

#elif defined(DCM_STOP_SEC_CODE)
    #if ! defined DCM_WAS_STARTED_SEC_ROM_CODE
		#error DCM_STOP_SEC_ROM_CODE without START_SEC
	#else
		#undef DCM_WAS_STARTED_SEC_ROM_CODE
	#endif
	#define BSW_STOP_SEC_DEFAULT_CODE
    #include "Bsw_MemMap.h"
    #undef BSW_STOP_SEC_DEFAULT_CODE
    #undef MEMMAP_ERROR
	#undef DCM_STOP_SEC_CODE

#elif defined(DCM_START_SEC_CONST_UNSPECIFIED)
    #if defined DCM_WAS_STARTED_SEC_CONST_UNSPECIFIED
		#error DCM_WAS_STARTED_SEC_CONST_UNSPECIFIED already defined
	#endif
	#define BSW_START_SEC_DEFAULT_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef BSW_START_SEC_DEFAULT_CONST_UNSPECIFIED
    #undef MEMMAP_ERROR
	#undef DCM_START_SEC_CONST_UNSPECIFIED
	#define DCM_WAS_STARTED_SEC_CONST_UNSPECIFIED

#elif defined(DCM_STOP_SEC_CONST_UNSPECIFIED)
    #if ! defined DCM_WAS_STARTED_SEC_CONST_UNSPECIFIED
		#error DCM_STOP_SEC_CONST_UNSPECIFIED without START_SEC
	#else
		#undef DCM_WAS_STARTED_SEC_CONST_UNSPECIFIED
	#endif
	#define BSW_STOP_SEC_DEFAULT_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef BSW_STOP_SEC_DEFAULT_CONST_UNSPECIFIED
    #undef MEMMAP_ERROR
	#undef DCM_STOP_SEC_CONST_UNSPECIFIED


#elif defined(DCM_START_SEC_CONST_8)
    #if defined DCM_WAS_STARTED_SEC_CONST_8
		#error DCM_WAS_STARTED_SEC_CONST_8 already defined
	#endif
	#define BSW_START_SEC_DEFAULT_CONST_8
    #include "Bsw_MemMap.h"
    #undef BSW_START_SEC_DEFAULT_CONST_8
    #undef MEMMAP_ERROR
	#undef DCM_START_SEC_CONST_8
	#define DCM_WAS_STARTED_SEC_CONST_8

#elif defined(DCM_STOP_SEC_CONST_8)
     #if ! defined DCM_WAS_STARTED_SEC_CONST_8
		#error DCM_STOP_SEC_CONST_8 without START_SEC
	#else
		#undef DCM_WAS_STARTED_SEC_CONST_8
	#endif
	#define BSW_STOP_SEC_DEFAULT_CONST_8
    #include "Bsw_MemMap.h"
    #undef BSW_STOP_SEC_DEFAULT_CONST_8
    #undef MEMMAP_ERROR
	#undef DCM_STOP_SEC_CONST_8

#elif defined(DCM_START_SEC_CONST_16)
   #if defined DCM_WAS_STARTED_SEC_CONST_16
		#error DCM_WAS_STARTED_SEC_CONST_16 already defined
	#endif
	#define BSW_START_SEC_DEFAULT_CONST_16
    #include "Bsw_MemMap.h"
    #undef BSW_START_SEC_DEFAULT_CONST_16
    #undef MEMMAP_ERROR
	#undef DCM_START_SEC_CONST_16
	#define DCM_WAS_STARTED_SEC_CONST_16

#elif defined(DCM_STOP_SEC_CONST_16)
    #if ! defined DCM_WAS_STARTED_SEC_CONST_16
		#error DCM_STOP_SEC_CONST_16 without START_SEC
	#else
		#undef DCM_WAS_STARTED_SEC_CONST_16
	#endif
	#define BSW_STOP_SEC_DEFAULT_CONST_16
    #include "Bsw_MemMap.h"
    #undef BSW_STOP_SEC_DEFAULT_CONST_16
    #undef MEMMAP_ERROR
	#undef DCM_STOP_SEC_CONST_16

#elif defined(DCM_START_SEC_CONST_32)
    #if defined DCM_WAS_STARTED_SEC_CONST_32
		#error DCM_WAS_STARTED_SEC_CONST_32 already defined
	#endif
	#define BSW_START_SEC_DEFAULT_CONST_32
    #include "Bsw_MemMap.h"
    #undef BSW_START_SEC_DEFAULT_CONST_32
    #undef MEMMAP_ERROR
	#undef DCM_START_SEC_CONST_32
	#define DCM_WAS_STARTED_SEC_CONST_32

#elif defined(DCM_STOP_SEC_CONST_32)
    #if ! defined DCM_WAS_STARTED_SEC_CONST_32
		#error DCM_STOP_SEC_CONST_32 without START_SEC
	#else
		#undef DCM_WAS_STARTED_SEC_CONST_32
	#endif
	#define BSW_STOP_SEC_DEFAULT_CONST_32
    #include "Bsw_MemMap.h"
    #undef BSW_STOP_SEC_DEFAULT_CONST_32
    #undef MEMMAP_ERROR
	#undef DCM_STOP_SEC_CONST_32

#elif defined(DCM_START_SEC_VAR_NO_INIT_BOOLEAN)
    #if defined DCM_WAS_STARTED_SEC_VAR_NO_INIT_BOOLEAN
		#error DCM_WAS_STARTED_SEC_VAR_NO_INIT_BOOLEAN already defined
	#endif
	#define BSW_START_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef BSW_START_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR
	#undef DCM_START_SEC_VAR_NO_INIT_BOOLEAN
	#define DCM_WAS_STARTED_SEC_VAR_NO_INIT_BOOLEAN

#elif defined(DCM_STOP_SEC_VAR_NO_INIT_BOOLEAN)
     #if ! defined DCM_WAS_STARTED_SEC_VAR_NO_INIT_BOOLEAN
		#error DCM_STOP_SEC_VAR_NO_INIT_BOOLEAN without START_SEC
	#else
		#undef DCM_WAS_STARTED_SEC_VAR_NO_INIT_BOOLEAN
	#endif
	#define BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR
	#undef DCM_STOP_SEC_VAR_NO_INIT_BOOLEAN


#elif defined(DCM_START_SEC_VAR_NO_INIT_8)
   #if defined DCM_WAS_STARTED_SEC_VAR_NO_INIT_8
		#error DCM_WAS_STARTED_SEC_VAR_NO_INIT_8 already defined
	#endif
	#define BSW_START_SEC_DEFAULT_RAM0_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef BSW_START_SEC_DEFAULT_RAM0_CLEARED_8
    #undef MEMMAP_ERROR
	#undef DCM_START_SEC_VAR_NO_INIT_8
	#define DCM_WAS_STARTED_SEC_VAR_NO_INIT_8

#elif defined(DCM_STOP_SEC_VAR_NO_INIT_8)
    #if ! defined DCM_WAS_STARTED_SEC_VAR_NO_INIT_8
		#error DCM_STOP_SEC_VAR_NO_INIT_8 without START_SEC
	#else
		#undef DCM_WAS_STARTED_SEC_VAR_NO_INIT_8
	#endif
	#define BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_8
    #undef MEMMAP_ERROR
	#undef DCM_STOP_SEC_VAR_NO_INIT_8

#elif defined(DCM_START_SEC_VAR_NO_INIT_16)
    #if defined DCM_WAS_STARTED_SEC_VAR_NO_INIT_16
		#error DCM_WAS_STARTED_SEC_VAR_NO_INIT_16 already defined
	#endif
	#define BSW_START_SEC_DEFAULT_RAM0_CLEARED_16
    #include "Bsw_MemMap.h"
    #undef BSW_START_SEC_DEFAULT_RAM0_CLEARED_16
    #undef MEMMAP_ERROR
	#undef DCM_START_SEC_VAR_NO_INIT_16
	#define DCM_WAS_STARTED_SEC_VAR_NO_INIT_16

#elif defined(DCM_STOP_SEC_VAR_NO_INIT_16)
     #if ! defined DCM_WAS_STARTED_SEC_VAR_NO_INIT_16
		#error DCM_STOP_SEC_VAR_NO_INIT_16 without START_SEC
	#else
		#undef DCM_WAS_STARTED_SEC_VAR_NO_INIT_16
	#endif
	#define BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_16
    #include "Bsw_MemMap.h"
    #undef BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_16
    #undef MEMMAP_ERROR
	#undef DCM_STOP_SEC_VAR_NO_INIT_16

#elif defined(DCM_START_SEC_VAR_NO_INIT_32)
    #if defined DCM_WAS_STARTED_SEC_VAR_NO_INIT_32
		#error DCM_WAS_STARTED_SEC_VAR_NO_INIT_32 already defined
	#endif
	#define BSW_START_SEC_DEFAULT_RAM0_CLEARED_32
    #include "Bsw_MemMap.h"
    #undef BSW_START_SEC_DEFAULT_RAM0_CLEARED_32
    #undef MEMMAP_ERROR
	#undef DCM_START_SEC_VAR_NO_INIT_32
	#define DCM_WAS_STARTED_SEC_VAR_NO_INIT_32

#elif defined(DCM_STOP_SEC_VAR_NO_INIT_32)
    #if ! defined DCM_WAS_STARTED_SEC_VAR_NO_INIT_32
		#error DCM_STOP_SEC_VAR_NO_INIT_32 without START_SEC
	#else
		#undef DCM_WAS_STARTED_SEC_VAR_NO_INIT_32
	#endif
	#define BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_32
    #include "Bsw_MemMap.h"
    #undef BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_32
    #undef MEMMAP_ERROR
	#undef DCM_STOP_SEC_VAR_NO_INIT_32

#elif defined(DCM_START_SEC_VAR_NO_INIT_UNSPECIFIED)
    #if defined DCM_WAS_STARTED_SEC_VAR_NO_INIT_UNSPECIFIED
		#error DCM_WAS_STARTED_SEC_VAR_NO_INIT_UNSPECIFIED already defined
	#endif
	#define BSW_START_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef BSW_START_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR
	#undef DCM_START_SEC_VAR_NO_INIT_UNSPECIFIED
	#define DCM_WAS_STARTED_SEC_VAR_NO_INIT_UNSPECIFIED

#elif defined(DCM_STOP_SEC_VAR_NO_INIT_UNSPECIFIED)
    #if ! defined DCM_WAS_STARTED_SEC_VAR_NO_INIT_UNSPECIFIED
		#error DCM_STOP_SEC_VAR_NO_INIT_UNSPECIFIED without START_SEC
	#else
		#undef DCM_WAS_STARTED_SEC_VAR_NO_INIT_UNSPECIFIED
	#endif
	#define BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR
	#undef DCM_STOP_SEC_VAR_NO_INIT_UNSPECIFIED

#elif defined(DCM_START_SEC_VAR_INIT_8)
     #if defined DCM_WAS_STARTED_SEC_VAR_INIT_8
		#error DCM_WAS_STARTED_SEC_VAR_INIT_8 already defined
	#endif
	#define BSW_START_SEC_DEFAULT_RAM0_INIT_8
    #include "Bsw_MemMap.h"
    #undef BSW_START_SEC_DEFAULT_RAM0_INIT_8
    #undef MEMMAP_ERROR
	#undef DCM_START_SEC_VAR_INIT_8
	#define DCM_WAS_STARTED_SEC_VAR_INIT_8

#elif defined(DCM_STOP_SEC_VAR_INIT_8)
    #if ! defined DCM_WAS_STARTED_SEC_VAR_INIT_8
		#error DCM_STOP_SEC_VAR_INIT_8 without START_SEC
	#else
		#undef DCM_WAS_STARTED_SEC_VAR_INIT_8
	#endif
	#define BSW_STOP_SEC_DEFAULT_RAM0_INIT_8
    #include "Bsw_MemMap.h"
    #undef BSW_STOP_SEC_DEFAULT_RAM0_INIT_8
    #undef MEMMAP_ERROR
	#undef DCM_STOP_SEC_VAR_INIT_8

#elif defined(DCM_START_SEC_VAR_INIT_16)
     #if defined DCM_WAS_STARTED_SEC_VAR_INIT_16
		#error DCM_WAS_STARTED_SEC_VAR_INIT_16 already defined
	#endif
	#define BSW_START_SEC_DEFAULT_RAM0_INIT_16
    #include "Bsw_MemMap.h"
    #undef BSW_START_SEC_DEFAULT_RAM0_INIT_16
    #undef MEMMAP_ERROR
	#undef DCM_START_SEC_VAR_INIT_16
	#define DCM_WAS_STARTED_SEC_VAR_INIT_16

#elif defined(DCM_STOP_SEC_VAR_INIT_16)
    #if ! defined DCM_WAS_STARTED_SEC_VAR_INIT_16
		#error DCM_STOP_SEC_VAR_INIT_16 without START_SEC
	#else
		#undef DCM_WAS_STARTED_SEC_VAR_INIT_16
	#endif
	#define BSW_STOP_SEC_DEFAULT_RAM0_INIT_16
    #include "Bsw_MemMap.h"
    #undef BSW_STOP_SEC_DEFAULT_RAM0_INIT_16
    #undef MEMMAP_ERROR
	#undef DCM_STOP_SEC_VAR_INIT_16

#elif defined(DCM_START_SEC_VAR_INIT_32)
    #if defined DCM_WAS_STARTED_SEC_VAR_INIT_32
		#error DCM_WAS_STARTED_SEC_VAR_INIT_32 already defined
	#endif
	#define BSW_START_SEC_DEFAULT_RAM0_INIT_32
    #include "Bsw_MemMap.h"
    #undef BSW_START_SEC_DEFAULT_RAM0_INIT_32
    #undef MEMMAP_ERROR
	#undef DCM_START_SEC_VAR_INIT_32
	#define DCM_WAS_STARTED_SEC_VAR_INIT_32

#elif defined(DCM_STOP_SEC_VAR_INIT_32)
     #if ! defined DCM_WAS_STARTED_SEC_VAR_INIT_32
		#error DCM_STOP_SEC_VAR_INIT_32 without START_SEC
	#else
		#undef DCM_WAS_STARTED_SEC_VAR_INIT_32
	#endif
	#define BSW_STOP_SEC_DEFAULT_RAM0_INIT_32
    #include "Bsw_MemMap.h"
    #undef BSW_STOP_SEC_DEFAULT_RAM0_INIT_32
    #undef MEMMAP_ERROR
	#undef DCM_STOP_SEC_VAR_INIT_32

#elif defined(DCM_START_SEC_VAR_INIT_BOOLEAN)
     #if defined DCM_WAS_STARTED_SEC_VAR_INIT_BOOLEAN
		#error DCM_WAS_STARTED_SEC_VAR_INIT_BOOLEAN already defined
	#endif
	#define BSW_START_SEC_DEFAULT_RAM0_INIT_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef BSW_START_SEC_DEFAULT_RAM0_INIT_UNSPECIFIED
    #undef MEMMAP_ERROR
	#undef DCM_START_SEC_VAR_INIT_BOOLEAN
	#define DCM_WAS_STARTED_SEC_VAR_INIT_BOOLEAN

#elif defined(DCM_STOP_SEC_VAR_INIT_BOOLEAN)
    #if ! defined DCM_WAS_STARTED_SEC_VAR_INIT_BOOLEAN
		#error DCM_STOP_SEC_VAR_INIT_BOOLEAN without START_SEC
	#else
		#undef DCM_WAS_STARTED_SEC_VAR_INIT_BOOLEAN
	#endif
	#define BSW_STOP_SEC_DEFAULT_RAM0_INIT_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef BSW_STOP_SEC_DEFAULT_RAM0_INIT_UNSPECIFIED
    #undef MEMMAP_ERROR
	#undef DCM_STOP_SEC_VAR_INIT_BOOLEAN

#elif defined(DCM_START_SEC_VAR_CLEARED_UNSPECIFIED)
    #if defined DCM_WAS_STARTED_SEC_VAR_CLEARED_UNSPECIFIED
		#error DCM_WAS_STARTED_SEC_VAR_CLEARED_UNSPECIFIED already defined
	#endif
	#define BSW_START_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef BSW_START_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR
	#undef DCM_START_SEC_VAR_CLEARED_UNSPECIFIED
	#define DCM_WAS_STARTED_SEC_VAR_CLEARED_UNSPECIFIED

#elif defined(DCM_STOP_SEC_VAR_CLEARED_UNSPECIFIED)
    #if ! defined DCM_WAS_STARTED_SEC_VAR_CLEARED_UNSPECIFIED
		#error DCM_STOP_SEC_VAR_CLEARED_UNSPECIFIED without START_SEC
	#else
		#undef DCM_WAS_STARTED_SEC_VAR_CLEARED_UNSPECIFIED
	#endif
	#define BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR
	#undef DCM_STOP_SEC_VAR_CLEARED_UNSPECIFIED

#elif defined(DCM_START_SEC_VAR_CLEARED_BOOLEAN)
    #if defined DCM_WAS_STARTED_SEC_VAR_CLEARED_BOOLEAN
		#error DCM_WAS_STARTED_SEC_VAR_CLEARED_BOOLEAN already defined
	#endif
	#define BSW_START_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef BSW_START_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR
	#undef DCM_START_SEC_VAR_CLEARED_BOOLEAN
	#define DCM_WAS_STARTED_SEC_VAR_CLEARED_BOOLEAN

#elif defined(DCM_STOP_SEC_VAR_CLEARED_BOOLEAN)
   #if ! defined DCM_WAS_STARTED_SEC_VAR_CLEARED_BOOLEAN
		#error DCM_STOP_SEC_VAR_CLEARED_BOOLEAN without START_SEC
	#else
		#undef DCM_WAS_STARTED_SEC_VAR_CLEARED_BOOLEAN
	#endif
	#define BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR
	#undef DCM_STOP_SEC_VAR_CLEARED_BOOLEAN

#elif defined(DCM_START_SEC_VAR_CLEARED_8)
    #if defined DCM_WAS_STARTED_SEC_VAR_CLEARED_8
		#error DCM_WAS_STARTED_SEC_VAR_CLEARED_8 already defined
	#endif
	#define BSW_START_SEC_DEFAULT_RAM0_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef BSW_START_SEC_DEFAULT_RAM0_CLEARED_8
    #undef MEMMAP_ERROR
	#undef DCM_START_SEC_VAR_CLEARED_8
	#define DCM_WAS_STARTED_SEC_VAR_CLEARED_8

#elif defined(DCM_STOP_SEC_VAR_CLEARED_8)
    #if ! defined DCM_WAS_STARTED_SEC_VAR_CLEARED_8
		#error DCM_STOP_SEC_VAR_CLEARED_8 without START_SEC
	#else
		#undef DCM_WAS_STARTED_SEC_VAR_CLEARED_8
	#endif
	#define BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_8
    #undef MEMMAP_ERROR
	#undef DCM_STOP_SEC_VAR_CLEARED_8

#elif defined(DCM_START_SEC_VAR_CLEARED_16)
    #if defined DCM_WAS_STARTED_SEC_VAR_CLEARED_16
		#error DCM_WAS_STARTED_SEC_VAR_CLEARED_16 already defined
	#endif
	#define BSW_START_SEC_DEFAULT_RAM0_CLEARED_16
    #include "Bsw_MemMap.h"
    #undef BSW_START_SEC_DEFAULT_RAM0_CLEARED_16
    #undef MEMMAP_ERROR
	#undef DCM_START_SEC_VAR_CLEARED_16
	#define DCM_WAS_STARTED_SEC_VAR_CLEARED_16

#elif defined(DCM_STOP_SEC_VAR_CLEARED_16)
    #if ! defined DCM_WAS_STARTED_SEC_VAR_CLEARED_16
		#error DCM_STOP_SEC_VAR_CLEARED_16 without START_SEC
	#else
		#undef DCM_WAS_STARTED_SEC_VAR_CLEARED_16
	#endif
	#define BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_16
    #include "Bsw_MemMap.h"
    #undef BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_16
    #undef MEMMAP_ERROR
	#undef DCM_STOP_SEC_VAR_CLEARED_16

#elif defined(DCM_START_SEC_VAR_CLEARED_32)
    #if defined DCM_WAS_STARTED_SEC_VAR_CLEARED_32
		#error DCM_WAS_STARTED_SEC_VAR_CLEARED_32 already defined
	#endif
	#define BSW_START_SEC_DEFAULT_RAM0_CLEARED_32
    #include "Bsw_MemMap.h"
    #undef BSW_START_SEC_DEFAULT_RAM0_CLEARED_32
    #undef MEMMAP_ERROR
	#undef DCM_START_SEC_VAR_CLEARED_32
	#define DCM_WAS_STARTED_SEC_VAR_CLEARED_32

#elif defined(DCM_STOP_SEC_VAR_CLEARED_32)
    #if ! defined DCM_WAS_STARTED_SEC_VAR_CLEARED_32
		#error DCM_STOP_SEC_VAR_CLEARED_32 without START_SEC
	#else
		#undef DCM_WAS_STARTED_SEC_VAR_CLEARED_32
	#endif
	#define BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_32
    #include "Bsw_MemMap.h"
    #undef BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_32
    #undef MEMMAP_ERROR
	#undef DCM_STOP_SEC_VAR_CLEARED_32

#elif defined(DCM_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED)
    #if defined DCM_WAS_STARTED_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
		#error DCM_WAS_STARTED_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED already defined
	#endif
	#define BSW_START_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef BSW_START_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR
	#undef DCM_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
	#define DCM_WAS_STARTED_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED

#elif defined(DCM_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED)
    #if ! defined DCM_WAS_STARTED_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
		#error DCM_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED without START_SEC
	#else
		#undef DCM_WAS_STARTED_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
	#endif
	#define BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR
	#undef DCM_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED

#elif defined(DCM_START_SEC_VAR_POWER_ON_CLEARED_BOOLEAN)
    #if defined DCM_WAS_STARTED_SEC_VAR_POWER_ON_CLEARED_BOOLEAN
		#error DCM_WAS_STARTED_SEC_VAR_POWER_ON_CLEARED_BOOLEAN already defined
	#endif
	#define BSW_START_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef BSW_START_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR
	#undef DCM_START_SEC_VAR_POWER_ON_CLEARED_BOOLEAN
	#define DCM_WAS_STARTED_SEC_VAR_POWER_ON_CLEARED_BOOLEAN

#elif defined(DCM_STOP_SEC_VAR_POWER_ON_CLEARED_BOOLEAN)
    #if ! defined DCM_WAS_STARTED_SEC_VAR_POWER_ON_CLEARED_BOOLEAN
		#error DCM_STOP_SEC_VAR_POWER_ON_CLEARED_BOOLEAN without START_SEC
	#else
		#undef DCM_WAS_STARTED_SEC_VAR_POWER_ON_CLEARED_BOOLEAN
	#endif
	#define BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR
	#undef DCM_STOP_SEC_VAR_POWER_ON_CLEARED_BOOLEAN

#elif defined(DCM_START_SEC_VAR_POWER_ON_CLEARED_8)
   #if defined DCM_WAS_STARTED_SEC_VAR_POWER_ON_CLEARED_8
		#error DCM_WAS_STARTED_SEC_VAR_POWER_ON_CLEARED_8 already defined
	#endif
	#define BSW_START_SEC_DEFAULT_RAM0_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef BSW_START_SEC_DEFAULT_RAM0_CLEARED_8
    #undef MEMMAP_ERROR
	#undef DCM_START_SEC_VAR_POWER_ON_CLEARED_8
	#define DCM_WAS_STARTED_SEC_VAR_POWER_ON_CLEARED_8

#elif defined(DCM_STOP_SEC_VAR_POWER_ON_CLEARED_8)
     #if ! defined DCM_WAS_STARTED_SEC_VAR_POWER_ON_CLEARED_8
		#error DCM_STOP_SEC_VAR_POWER_ON_CLEARED_8 without START_SEC
	#else
		#undef DCM_WAS_STARTED_SEC_VAR_POWER_ON_CLEARED_8
	#endif
	#define BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_8
    #undef MEMMAP_ERROR
	#undef DCM_STOP_SEC_VAR_POWER_ON_CLEARED_8

#elif defined(DCM_START_SEC_VAR_POWER_ON_CLEARED_16)
    #if defined DCM_WAS_STARTED_SEC_VAR_POWER_ON_CLEARED_16
		#error DCM_WAS_STARTED_SEC_VAR_POWER_ON_CLEARED_16 already defined
	#endif
	#define BSW_START_SEC_DEFAULT_RAM0_CLEARED_16
    #include "Bsw_MemMap.h"
    #undef BSW_START_SEC_DEFAULT_RAM0_CLEARED_16
    #undef MEMMAP_ERROR
	#undef DCM_START_SEC_VAR_POWER_ON_CLEARED_16
	#define DCM_WAS_STARTED_SEC_VAR_POWER_ON_CLEARED_16

#elif defined(DCM_STOP_SEC_VAR_POWER_ON_CLEARED_16)
     #if ! defined DCM_WAS_STARTED_SEC_VAR_POWER_ON_CLEARED_16
		#error DCM_STOP_SEC_VAR_POWER_ON_CLEARED_16 without START_SEC
	#else
		#undef DCM_WAS_STARTED_SEC_VAR_POWER_ON_CLEARED_16
	#endif
	#define BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_16
    #include "Bsw_MemMap.h"
    #undef BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_16
    #undef MEMMAP_ERROR
	#undef DCM_STOP_SEC_VAR_POWER_ON_CLEARED_16

#elif defined(DCM_START_SEC_VAR_POWER_ON_CLEARED_32)
    #if defined DCM_WAS_STARTED_SEC_VAR_POWER_ON_CLEARED_32
		#error DCM_WAS_STARTED_SEC_VAR_POWER_ON_CLEARED_32 already defined
	#endif
	#define BSW_START_SEC_DEFAULT_RAM0_CLEARED_32
    #include "Bsw_MemMap.h"
    #undef BSW_START_SEC_DEFAULT_RAM0_CLEARED_32
    #undef MEMMAP_ERROR
	#undef DCM_START_SEC_VAR_POWER_ON_CLEARED_32
	#define DCM_WAS_STARTED_SEC_VAR_POWER_ON_CLEARED_32

#elif defined(DCM_STOP_SEC_VAR_POWER_ON_CLEARED_32)
    #if ! defined DCM_WAS_STARTED_SEC_VAR_POWER_ON_CLEARED_32
		#error DCM_STOP_SEC_VAR_POWER_ON_CLEARED_32 without START_SEC
	#else
		#undef DCM_WAS_STARTED_SEC_VAR_POWER_ON_CLEARED_32
	#endif
	#define BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_32
    #include "Bsw_MemMap.h"
    #undef BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_32
    #undef MEMMAP_ERROR
	#undef DCM_STOP_SEC_VAR_POWER_ON_CLEARED_32

#elif defined(DCM_START_SEC_VAR_POWER_ON_INIT_UNSPECIFIED)
    #if defined DCM_WAS_STARTED_SEC_VAR_POWER_ON_INIT_UNSPECIFIED
		#error DCM_WAS_STARTED_SEC_VAR_POWER_ON_INIT_UNSPECIFIED already defined
	#endif
	#define BSW_START_SEC_DEFAULT_RAM0_INIT_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef BSW_START_SEC_DEFAULT_RAM0_INIT_UNSPECIFIED
    #undef MEMMAP_ERROR
	#undef DCM_START_SEC_VAR_POWER_ON_INIT_UNSPECIFIED
	#define DCM_WAS_STARTED_SEC_VAR_POWER_ON_INIT_UNSPECIFIED

#elif defined(DCM_STOP_SEC_VAR_POWER_ON_INIT_UNSPECIFIED)
    #if ! defined DCM_WAS_STARTED_SEC_VAR_POWER_ON_INIT_UNSPECIFIED
		#error DCM_STOP_SEC_VAR_POWER_ON_INIT_UNSPECIFIED without START_SEC
	#else
		#undef DCM_WAS_STARTED_SEC_VAR_POWER_ON_INIT_UNSPECIFIED
	#endif
	#define BSW_STOP_SEC_DEFAULT_RAM0_INIT_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef BSW_STOP_SEC_DEFAULT_RAM0_INIT_UNSPECIFIED
    #undef MEMMAP_ERROR
	#undef DCM_STOP_SEC_VAR_POWER_ON_INIT_UNSPECIFIED

#elif defined(DCM_START_SEC_VAR_POWER_ON_INIT_BOOLEAN)
   #if defined DCM_WAS_STARTED_SEC_VAR_POWER_ON_INIT_BOOLEAN
		#error DCM_WAS_STARTED_SEC_VAR_POWER_ON_INIT_BOOLEAN already defined
	#endif
	#define BSW_START_SEC_DEFAULT_RAM0_INIT_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef BSW_START_SEC_DEFAULT_RAM0_INIT_UNSPECIFIED
    #undef MEMMAP_ERROR
	#undef DCM_START_SEC_VAR_POWER_ON_INIT_BOOLEAN
	#define DCM_WAS_STARTED_SEC_VAR_POWER_ON_INIT_BOOLEAN

#elif defined(DCM_STOP_SEC_VAR_POWER_ON_INIT_BOOLEAN)
    #if ! defined DCM_WAS_STARTED_SEC_VAR_POWER_ON_INIT_BOOLEAN
		#error DCM_STOP_SEC_VAR_POWER_ON_INIT_BOOLEAN without START_SEC
	#else
		#undef DCM_WAS_STARTED_SEC_VAR_POWER_ON_INIT_BOOLEAN
	#endif
	#define BSW_STOP_SEC_DEFAULT_RAM0_INIT_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef BSW_STOP_SEC_DEFAULT_RAM0_INIT_UNSPECIFIED
    #undef MEMMAP_ERROR
	#undef DCM_STOP_SEC_VAR_POWER_ON_INIT_BOOLEAN


#elif defined(DCM_START_SEC_VAR_POWER_ON_INIT_8)
    #if defined DCM_WAS_STARTED_SEC_VAR_POWER_ON_INIT_8
		#error DCM_WAS_STARTED_SEC_VAR_POWER_ON_INIT_8 already defined
	#endif
	#define BSW_START_SEC_DEFAULT_RAM0_INIT_8
    #include "Bsw_MemMap.h"
    #undef BSW_START_SEC_DEFAULT_RAM0_INIT_8
    #undef MEMMAP_ERROR
	#undef DCM_START_SEC_VAR_POWER_ON_INIT_8
	#define DCM_WAS_STARTED_SEC_VAR_POWER_ON_INIT_8

#elif defined(DCM_STOP_SEC_VAR_POWER_ON_INIT_8)
    #if ! defined DCM_WAS_STARTED_SEC_VAR_POWER_ON_INIT_8
		#error DCM_STOP_SEC_VAR_POWER_ON_INIT_8 without START_SEC
	#else
		#undef DCM_WAS_STARTED_SEC_VAR_POWER_ON_INIT_8
	#endif
	#define BSW_STOP_SEC_DEFAULT_RAM0_INIT_8
    #include "Bsw_MemMap.h"
    #undef BSW_STOP_SEC_DEFAULT_RAM0_INIT_8
    #undef MEMMAP_ERROR
	#undef DCM_STOP_SEC_VAR_POWER_ON_INIT_8


#elif defined(DCM_START_SEC_VAR_POWER_ON_INIT_16)
    #if defined DCM_WAS_STARTED_SEC_VAR_POWER_ON_INIT_16
		#error DCM_WAS_STARTED_SEC_VAR_POWER_ON_INIT_16 already defined
	#endif
	#define BSW_START_SEC_DEFAULT_RAM0_INIT_16
    #include "Bsw_MemMap.h"
    #undef BSW_START_SEC_DEFAULT_RAM0_INIT_16
    #undef MEMMAP_ERROR
	#undef DCM_START_SEC_VAR_POWER_ON_INIT_16
	#define DCM_WAS_STARTED_SEC_VAR_POWER_ON_INIT_16

#elif defined(DCM_STOP_SEC_VAR_POWER_ON_INIT_16)
    #if ! defined DCM_WAS_STARTED_SEC_VAR_POWER_ON_INIT_16
		#error DCM_STOP_SEC_VAR_POWER_ON_INIT_16 without START_SEC
	#else
		#undef DCM_WAS_STARTED_SEC_VAR_POWER_ON_INIT_16
	#endif
	#define BSW_STOP_SEC_DEFAULT_RAM0_INIT_16
    #include "Bsw_MemMap.h"
    #undef BSW_STOP_SEC_DEFAULT_RAM0_INIT_16
    #undef MEMMAP_ERROR
	#undef DCM_STOP_SEC_VAR_POWER_ON_INIT_16

#elif defined(DCM_START_SEC_VAR_POWER_ON_INIT_32)
    #if defined DCM_WAS_STARTED_SEC_VAR_POWER_ON_INIT_32
		#error DCM_WAS_STARTED_SEC_VAR_POWER_ON_INIT_32 already defined
	#endif
	#define BSW_START_SEC_DEFAULT_RAM0_INIT_32
    #include "Bsw_MemMap.h"
    #undef BSW_START_SEC_DEFAULT_RAM0_INIT_32
    #undef MEMMAP_ERROR
	#undef DCM_START_SEC_VAR_POWER_ON_INIT_32
	#define DCM_WAS_STARTED_SEC_VAR_POWER_ON_INIT_32

#elif defined(DCM_STOP_SEC_VAR_POWER_ON_INIT_32)
    #if ! defined DCM_WAS_STARTED_SEC_VAR_POWER_ON_INIT_32
		#error DCM_STOP_SEC_VAR_POWER_ON_INIT_32 without START_SEC
	#else
		#undef DCM_WAS_STARTED_SEC_VAR_POWER_ON_INIT_32
	#endif
	#define BSW_STOP_SEC_DEFAULT_RAM0_INIT_32
    #include "Bsw_MemMap.h"
    #undef BSW_STOP_SEC_DEFAULT_RAM0_INIT_32
    #undef MEMMAP_ERROR
	#undef DCM_STOP_SEC_VAR_POWER_ON_INIT_32

#elif defined(DCM_START_SEC_VAR_INIT_UNSPECIFIED)
    #if defined DCM_WAS_STARTED_SEC_VAR_INIT_UNSPECIFIED
		#error DCM_WAS_STARTED_SEC_VAR_INIT_UNSPECIFIED already defined
	#endif
	#define BSW_START_SEC_DEFAULT_RAM0_INIT_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef BSW_START_SEC_DEFAULT_RAM0_INIT_UNSPECIFIED
    #undef MEMMAP_ERROR
	#undef DCM_START_SEC_VAR_INIT_UNSPECIFIED
	#define DCM_WAS_STARTED_SEC_VAR_INIT_UNSPECIFIED

#elif defined(DCM_STOP_SEC_VAR_INIT_UNSPECIFIED)
    #if ! defined DCM_WAS_STARTED_SEC_VAR_INIT_UNSPECIFIED
		#error DCM_STOP_SEC_VAR_INIT_UNSPECIFIED without START_SEC
	#else
		#undef DCM_WAS_STARTED_SEC_VAR_INIT_UNSPECIFIED
	#endif
	#define BSW_STOP_SEC_DEFAULT_RAM0_INIT_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef BSW_STOP_SEC_DEFAULT_RAM0_INIT_UNSPECIFIED
    #undef MEMMAP_ERROR
	#undef DCM_STOP_SEC_VAR_INIT_UNSPECIFIED

#elif defined(Dcm_START_SEC_CODE)
    #if defined Dcm_WAS_STARTED_SEC_ROM_CODE
		#error Dcm_WAS_STARTED_SEC_ROM_CODE already defined
	#endif
	#define BSW_START_SEC_DEFAULT_CODE
    #include "Bsw_MemMap.h"
    #undef BSW_START_SEC_DEFAULT_CODE
    #undef MEMMAP_ERROR
	#undef Dcm_START_SEC_CODE
	#define Dcm_WAS_STARTED_SEC_ROM_CODE

#elif defined(Dcm_STOP_SEC_CODE)
    #if ! defined Dcm_WAS_STARTED_SEC_ROM_CODE
		#error Dcm_STOP_SEC_ROM_CODE without START_SEC
	#else
		#undef Dcm_WAS_STARTED_SEC_ROM_CODE
	#endif
	#define BSW_STOP_SEC_DEFAULT_CODE
    #include "Bsw_MemMap.h"
    #undef BSW_STOP_SEC_DEFAULT_CODE
    #undef MEMMAP_ERROR
	#undef Dcm_STOP_SEC_CODE

#elif defined(DCM_START_SEC_SAVED_ZONE_8)
    #if defined DCM_WAS_STARTED_SEC_SAVED_ZONE_8
        #error DCM_WAS_STARTED_SEC_SAVED_ZONE_8 already defined
    #endif
    #define BSW_START_SEC_SAVED_ZONE_8
    #include "Bsw_MemMap.h"
    #undef BSW_START_SEC_SAVED_ZONE_8
    #undef MEMMAP_ERROR
    #undef DCM_START_SEC_SAVED_ZONE_8
    #define DCM_WAS_STARTED_SEC_SAVED_ZONE_8

#elif defined(DCM_STOP_SEC_SAVED_ZONE_8)
    #if ! defined DCM_WAS_STARTED_SEC_SAVED_ZONE_8
        #error DCM_STOP_SEC_SAVED_ZONE_8 without START_SEC
    #else
        #undef DCM_WAS_STARTED_SEC_SAVED_ZONE_8
    #endif
    #define BSW_STOP_SEC_SAVED_ZONE_8
    #include "Bsw_MemMap.h"
    #undef BSW_STOP_SEC_SAVED_ZONE_8
    #undef MEMMAP_ERROR
    #undef DCM_STOP_SEC_SAVED_ZONE_8


#elif defined MEMMAP_ERROR
    #error "Dcm_MemMap.h, wrong #pragma command"


#endif  /* End of section mapping for Dcm */

/*-------- END OF FILE -------------------------------------------------------*/
