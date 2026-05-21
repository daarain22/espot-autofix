/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\WdgM$
 * $Class_____:H$
 * $Name______:WdgM_Cfg_MemMap$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*
 *********************************************************************************************************
 * Defines/Macros
 *********************************************************************************************************
*/

/* MemMap.h for AUTOSAR Memory Mapping R4.0 Rev 3 */

/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against multiple inclusion intended */
#define MEMMAP_ERROR

#if defined WDGM_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
    /* Unspecified size */
    #define BSW_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef WDGM_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined WDGM_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED
    #define BSW_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef WDGM_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR

#elif defined WDGM_START_SEC_VAR_FAST_CLEARED_BOOLEAN
    /*  BOOLEAN */
    #define BSW_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef WDGM_START_SEC_VAR_FAST_CLEARED_BOOLEAN
    #undef MEMMAP_ERROR
#elif defined WDGM_STOP_SEC_VAR_FAST_CLEARED_BOOLEAN
    #define BSW_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef WDGM_STOP_SEC_VAR_FAST_CLEARED_BOOLEAN
    #undef MEMMAP_ERROR

#elif defined WDGM_START_SEC_VAR_FAST_CLEARED_8
    /*  8 bit */
    #define BSW_START_SEC_VAR_FAST_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef WDGM_START_SEC_VAR_FAST_CLEARED_8
    #undef MEMMAP_ERROR
#elif defined WDGM_STOP_SEC_VAR_FAST_CLEARED_8
    #define BSW_STOP_SEC_VAR_FAST_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef WDGM_STOP_SEC_VAR_FAST_CLEARED_8
    #undef MEMMAP_ERROR

#elif defined WDGM_START_SEC_VAR_FAST_CLEARED_16
    /*  16 bit */
    #define BSW_START_SEC_VAR_FAST_CLEARED_16
    #include "Bsw_MemMap.h"
    #undef WDGM_START_SEC_VAR_FAST_CLEARED_16
    #undef MEMMAP_ERROR
#elif defined WDGM_STOP_SEC_VAR_FAST_CLEARED_16
    #define BSW_STOP_SEC_VAR_FAST_CLEARED_16
    #include "Bsw_MemMap.h"
    #undef WDGM_STOP_SEC_VAR_FAST_CLEARED_16
    #undef MEMMAP_ERROR

#elif defined WDGM_START_SEC_VAR_CLEARED_16
    /*  16 bit */
    #define BSW_START_SEC_VAR_CLEARED_16
    #include "Bsw_MemMap.h"
    #undef WDGM_START_SEC_VAR_CLEARED_16
    #undef MEMMAP_ERROR
#elif defined WDGM_STOP_SEC_VAR_CLEARED_16
    #define BSW_STOP_SEC_VAR_CLEARED_16
    #include "Bsw_MemMap.h"
    #undef WDGM_STOP_SEC_VAR_CLEARED_16
    #undef MEMMAP_ERROR

#elif defined WDGM_START_SEC_VAR_CLEARED_32
    /*  32 bit */
    #define BSW_START_SEC_VAR_CLEARED_32
    #include "Bsw_MemMap.h"
    #undef WDGM_START_SEC_VAR_CLEARED_32
    #undef MEMMAP_ERROR
#elif defined WDGM_STOP_SEC_VAR_CLEARED_32
    #define BSW_STOP_SEC_VAR_CLEARED_32
    #include "Bsw_MemMap.h"
    #undef WDGM_STOP_SEC_VAR_CLEARED_32
    #undef MEMMAP_ERROR

#elif defined WDGM_START_SEC_VAR_SLOW_INIT_BOOLEAN
    /* BOOLEAN */
    #define BSW_START_SEC_VAR_INIT_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef WDGM_START_SEC_VAR_SLOW_INIT_BOOLEAN
    #undef MEMMAP_ERROR
#elif defined WDGM_STOP_SEC_VAR_SLOW_INIT_BOOLEAN
    #define BSW_STOP_SEC_VAR_INIT_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef WDGM_STOP_SEC_VAR_SLOW_INIT_BOOLEAN
    #undef MEMMAP_ERROR

#elif defined WDGM_START_SEC_VAR_FAST_INIT_8
    #define  BSW_START_SEC_VAR_FAST_INIT_8
	#include "Bsw_MemMap.h"
    #undef WDGM_START_SEC_VAR_FAST_INIT_8
    #undef MEMMAP_ERROR
#elif defined WDGM_STOP_SEC_VAR_FAST_INIT_8
    #define  BSW_STOP_SEC_VAR_FAST_INIT_8
	#include "Bsw_MemMap.h"
    #undef WDGM_STOP_SEC_VAR_FAST_INIT_8
    #undef MEMMAP_ERROR

#elif defined WDGM_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
    /* Unspecified size */
/* MISRA RULE 3.4 VIOLATION: using #pragma directive  - intended Memmory section needs  #pragma directive */
    #pragma section ".bss.porst_clrd.ax" awB
    #undef WDGM_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined WDGM_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
/* MISRA RULE 3.4 VIOLATION: using #pragma directive  - intended Memmory section needs  #pragma directive */
    #pragma section
    #undef WDGM_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR

#elif defined WDGM_START_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED
    /* Unspecified size */
/* MISRA RULE 3.4 VIOLATION: using #pragma directive  - intended Memmory section needs  #pragma directive */
    #pragma section ".bss.porst_clrd.ax" awB
    #undef WDGM_START_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined WDGM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED
/* MISRA RULE 3.4 VIOLATION: using #pragma directive  - intended Memmory section needs  #pragma directive */
    #pragma section
    #undef WDGM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR

#elif defined WDGM_START_SEC_VAR_FAST_POWER_ON_CLEARED_8
    /*  8 bit */
/* MISRA RULE 3.4 VIOLATION: using #pragma directive  - intended Memmory section needs  #pragma directive */
    #pragma section ".bss.porst_clrd.a1" awB
    #undef WDGM_START_SEC_VAR_FAST_POWER_ON_CLEARED_8
    #undef MEMMAP_ERROR
#elif defined WDGM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_8
/* MISRA RULE 3.4 VIOLATION: using #pragma directive  - intended Memmory section needs  #pragma directive */
    #pragma section
    #undef WDGM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_8
    #undef MEMMAP_ERROR

#elif defined WDGM_START_SEC_CONFIG_DATA_FAST_UNSPECIFIED
    /* Unspecified size */
    #define BSW_START_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef WDGM_START_SEC_CONFIG_DATA_FAST_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined WDGM_STOP_SEC_CONFIG_DATA_FAST_UNSPECIFIED
    #define BSW_STOP_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef WDGM_STOP_SEC_CONFIG_DATA_FAST_UNSPECIFIED
    #undef MEMMAP_ERROR

#elif defined WDGM_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
    /* Unspecified size */
    #define BSW_START_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef WDGM_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined WDGM_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
    #define BSW_STOP_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef WDGM_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
    #undef MEMMAP_ERROR

/*For all the sections defined in RTE */

#elif defined WDGM_START_SEC_CODE_FAST
    #define  BSW_START_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef WDGM_START_SEC_CODE_FAST
    #undef MEMMAP_ERROR
#elif defined WDGM_STOP_SEC_CODE_FAST
    #define  BSW_STOP_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef WDGM_STOP_SEC_CODE_FAST
    #undef MEMMAP_ERROR

#elif defined WDGM_START_SEC_CODE_SLOW
    #define  BSW_START_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef WDGM_START_SEC_CODE_SLOW
    #undef MEMMAP_ERROR
#elif defined WDGM_STOP_SEC_CODE_SLOW
    #define  BSW_STOP_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef WDGM_STOP_SEC_CODE_SLOW
    #undef MEMMAP_ERROR

/*For all the sections defined in RTE*/
#elif defined WDGM_START_SEC_CODE
   #define BSW_START_SEC_CODE
   #include "Bsw_MemMap.h"
   #undef WDGM_START_SEC_CODE
   #undef MEMMAP_ERROR

#elif defined WDGM_STOP_SEC_CODE
   #define BSW_STOP_SEC_CODE
   #include "Bsw_MemMap.h"
   #undef WDGM_STOP_SEC_CODE
   #undef MEMMAP_ERROR


#elif defined MEMMAP_ERROR
    #error "WdgM_Cfg_MemMap.h, wrong #pragma command"
#endif

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.6.0.0; 0     20.01.2015 MAL6KOR
 *   CSCRM00725008: Updated for E1/2015 release
 * 
 * AR40.5.0.0; 0     02.07.2014 MAL6KOR
 *   CSCRM00677142 : Check and correct BASD header's in C and H file for WdgS
 * 
 * AR40.4.0.0; 2     18.12.2013 JGU4KOR
 *   CSCRM00572711: Implementation of Compiler Abstraction
 *   new pragma was introduced during CA
 * 
 * AR40.4.0.0; 1     11.10.2013 MAL6KOR
 *   To remove MISRA warnings
 * 
 * AR40.4.0.0; 0     01.10.2013 MAL6KOR
 *   
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:WdgM_Cfg_MemMap$
 **********************************************************************************************************************
</BASDKey>*/
