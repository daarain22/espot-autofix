 /* Copy write information as per the latest templates */

/* MemMap.h for AUTOSAR Memory Mapping R4.0 Rev 3 */
/* MISRA RULE 19.15 VIOLATION: Precautions shall be taken in order to prevent the contents of a header file being included twice.
   But If protection is brought, then there will compilation error, Hence suppressed */
#define MEMMAP_ERROR

/* ============================   BSW   ============================ */

/*----------------------------------------------------------------------------*/
/* Constants with attributes that show that they reside in one segment for module configuration. */
/* Mostly for the Post Build modules and for the Configuration Data */
/* But right now it is unused as we support only selectable not loadable in Post Build */

#if defined CANNM_START_SEC_VAR_CLEARED_UNSPECIFIED
    /* UNSPECIFIED */
    #define BSW_START_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef CANNM_START_SEC_VAR_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined CANNM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #define BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef CANNM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR

#elif defined CANNM_START_SEC_CONST_UNSPECIFIED
    /* Unspecified size */
    #define BSW_START_SEC_DEFAULT_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef CANNM_START_SEC_CONST_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined CANNM_STOP_SEC_CONST_UNSPECIFIED
    #define BSW_STOP_SEC_DEFAULT_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef CANNM_STOP_SEC_CONST_UNSPECIFIED
    #undef MEMMAP_ERROR

#elif defined CANNM_START_SEC_CONST_8
    #define BSW_START_SEC_DEFAULT_CONST_8
    #include "Bsw_MemMap.h"
    #undef CANNM_START_SEC_CONST_8
    #undef MEMMAP_ERROR
#elif defined CANNM_STOP_SEC_CONST_8
    #define BSW_STOP_SEC_DEFAULT_CONST_8
    #include "Bsw_MemMap.h"
    #undef CANNM_STOP_SEC_CONST_8
    #undef MEMMAP_ERROR

#elif defined CANNM_START_SEC_VAR_CLEARED_32
    /* 32 bit */
    #define BSW_START_SEC_DEFAULT_RAM0_CLEARED_32
    #include "Bsw_MemMap.h"
    #undef CANNM_START_SEC_VAR_CLEARED_32
    #undef MEMMAP_ERROR
#elif defined CANNM_STOP_SEC_VAR_CLEARED_32
    #define BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_32
    #include "Bsw_MemMap.h"
    #undef CANNM_STOP_SEC_VAR_CLEARED_32
    #undef MEMMAP_ERROR

#elif defined CANNM_START_SEC_VAR_CLEARED_8
    /*  8 bit */
    #define BSW_START_SEC_DEFAULT_RAM0_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef CANNM_START_SEC_VAR_CLEARED_8
    #undef MEMMAP_ERROR
#elif defined CANNM_STOP_SEC_VAR_CLEARED_8
    #define BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef CANNM_STOP_SEC_VAR_CLEARED_8
    #undef MEMMAP_ERROR

#elif defined CANNM_START_SEC_CODE
   #define  BSW_START_SEC_DEFAULT_CODE
	#include "Bsw_MemMap.h"
   #undef CANNM_START_SEC_CODE
   #undef MEMMAP_ERROR
#elif defined CANNM_STOP_SEC_CODE
   #define  BSW_STOP_SEC_DEFAULT_CODE
	#include "Bsw_MemMap.h"
   #undef CANNM_STOP_SEC_CODE
   #undef MEMMAP_ERROR

#elif defined CANNM_START_SEC_CODE_FAST
   #define  BSW_START_SEC_DEFAULT_CODE
	#include "Bsw_MemMap.h"
   #undef CANNM_START_SEC_CODE_FAST
   #undef MEMMAP_ERROR
#elif defined CANNM_STOP_SEC_CODE_FAST
   #define  BSW_STOP_SEC_DEFAULT_CODE
	#include "Bsw_MemMap.h"
   #undef CANNM_STOP_SEC_CODE_FAST
   #undef MEMMAP_ERROR

#elif defined MEMMAP_ERROR
   #error "CanNm_MemMap.h, wrong #pragma command"
#endif

