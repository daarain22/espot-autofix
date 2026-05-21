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
 * $Namespace_:\Comp\Wdglf$
 * $Class_____:H$
 * $Name______:WdgIf_MemMap$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/


/* MemMap.h for AUTOSAR Memory Mapping R4.0 Rev 3 */

/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against multiple inclusion intended */
/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
#define MEMMAP_ERROR

#if defined WDGIF_START_SEC_CONFIG_DATA_FAST_UNSPECIFIED
    /* Unspecified size */
    #define BSW_START_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef WDGIF_START_SEC_CONFIG_DATA_FAST_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined WDGIF_STOP_SEC_CONFIG_DATA_FAST_UNSPECIFIED
    #define BSW_STOP_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef WDGIF_STOP_SEC_CONFIG_DATA_FAST_UNSPECIFIED
    #undef MEMMAP_ERROR

#elif defined WDGIF_START_SEC_CODE
    #define  BSW_START_SEC_CODE
	#include "Bsw_MemMap.h"
    #undef WDGIF_START_SEC_CODE
    #undef MEMMAP_ERROR
#elif defined WDGIF_STOP_SEC_CODE
    #define  BSW_STOP_SEC_CODE
	#include "Bsw_MemMap.h"
    #undef WDGIF_STOP_SEC_CODE
    #undef MEMMAP_ERROR

#elif defined WDGIF_START_SEC_CODE_FAST
    #define  BSW_START_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef WDGIF_START_SEC_CODE_FAST
    #undef MEMMAP_ERROR
#elif defined WDGIF_STOP_SEC_CODE_FAST
    #define  BSW_STOP_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef WDGIF_STOP_SEC_CODE_FAST
    #undef MEMMAP_ERROR

#elif defined WDGIF_START_SEC_CODE_SLOW
    #define  BSW_START_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef WDGIF_START_SEC_CODE_SLOW
    #undef MEMMAP_ERROR
#elif defined WDGIF_STOP_SEC_CODE_SLOW
    #define  BSW_STOP_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef WDGIF_STOP_SEC_CODE_SLOW
    #undef MEMMAP_ERROR


#elif defined MEMMAP_ERROR
    #error "WdgIf_MemMap.h, wrong #pragma command"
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
 * End of header file: $Name______:WdgIf_MemMap$
 **********************************************************************************************************************
</BASDKey>*/
