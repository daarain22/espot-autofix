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
 * $Namespace_:\Comp\BswM$
 * $Class_____:H$
 * $Name______:BswM_Cfg_MemMap$
 * $Variant___:AR40.8.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/


/* MemMap.h for AUTOSAR Memory Mapping R4.0 Rev 3 */

/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against multiple inclusion intended */
#define MEMMAP_ERROR

/* note: this area is protected against multiple includes */

/* ============================   BSW   ============================ */

/* Used for global or static variables that are
    cleared to zero after every reset */
#if defined BSWM_START_SEC_VAR_CLEARED_8
    /*  8 bit */
    #define BSW_START_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef BSWM_START_SEC_VAR_CLEARED_8
    #undef MEMMAP_ERROR
#elif defined BSWM_STOP_SEC_VAR_CLEARED_8
    #define BSW_STOP_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef BSWM_STOP_SEC_VAR_CLEARED_8
    #undef MEMMAP_ERROR

#elif defined BSWM_START_SEC_VAR_CLEARED_32
    /* 32 bit */
    #define BSW_START_SEC_VAR_CLEARED_32
    #include "Bsw_MemMap.h"
    #undef BSWM_START_SEC_VAR_CLEARED_32
    #undef MEMMAP_ERROR
#elif defined BSWM_STOP_SEC_VAR_CLEARED_32
    #define BSW_STOP_SEC_VAR_CLEARED_32
    #include "Bsw_MemMap.h"
    #undef BSWM_STOP_SEC_VAR_CLEARED_32
    #undef MEMMAP_ERROR

#elif defined BSWM_START_SEC_VAR_CLEARED_BOOLEAN
    /* BOOLEAN size */
    #define BSW_START_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef BSWM_START_SEC_VAR_CLEARED_BOOLEAN
    #undef MEMMAP_ERROR
#elif defined BSWM_STOP_SEC_VAR_CLEARED_BOOLEAN
    #define BSW_STOP_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef BSWM_STOP_SEC_VAR_CLEARED_BOOLEAN
    #undef MEMMAP_ERROR

/* Used for global or static variables that are
    initialized with values after every reset */

#elif defined BSWM_START_SEC_VAR_INIT_8
    /*  8 bit */
    #define BSW_START_SEC_VAR_INIT_8
    #include "Bsw_MemMap.h"
    #undef BSWM_START_SEC_VAR_INIT_8
    #undef MEMMAP_ERROR
#elif defined BSWM_STOP_SEC_VAR_INIT_8
    #define BSW_STOP_SEC_VAR_INIT_8
    #include "Bsw_MemMap.h"
    #undef BSWM_STOP_SEC_VAR_INIT_8
    #undef MEMMAP_ERROR

#elif defined BSWM_START_SEC_VAR_INIT_16
    /*  16 bit */
    #define BSW_START_SEC_VAR_INIT_16
    #include "Bsw_MemMap.h"
    #undef BSWM_START_SEC_VAR_INIT_16
    #undef MEMMAP_ERROR
#elif defined BSWM_STOP_SEC_VAR_INIT_16
    #define BSW_STOP_SEC_VAR_INIT_16
    #include "Bsw_MemMap.h"
    #undef BSWM_STOP_SEC_VAR_INIT_16
    #undef MEMMAP_ERROR

#elif defined BSWM_START_SEC_VAR_INIT_UNSPECIFIED
    /* Unspecified size */
    #define BSW_START_SEC_VAR_INIT_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef BSWM_START_SEC_VAR_INIT_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined BSWM_STOP_SEC_VAR_INIT_UNSPECIFIED
    #define BSW_STOP_SEC_VAR_INIT_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef BSWM_STOP_SEC_VAR_INIT_UNSPECIFIED
    #undef MEMMAP_ERROR

#elif defined BSWM_START_SEC_VAR_INIT_BOOLEAN
    /* BOOLEAN size */
    #define BSW_START_SEC_VAR_INIT_8
    #include "Bsw_MemMap.h"
    #undef BSWM_START_SEC_VAR_INIT_BOOLEAN
    #undef MEMMAP_ERROR
#elif defined BSWM_STOP_SEC_VAR_INIT_BOOLEAN
    #define BSW_STOP_SEC_VAR_INIT_8
    #include "Bsw_MemMap.h"
    #undef BSWM_STOP_SEC_VAR_INIT_BOOLEAN
    #undef MEMMAP_ERROR

/* Global or static constants */
#elif defined BSWM_START_SEC_CONST_8
    /*  8 bit */
    #define BSW_START_SEC_CONST_8
    #include "Bsw_MemMap.h"
    #undef BSWM_START_SEC_CONST_8
    #undef MEMMAP_ERROR
#elif defined BSWM_STOP_SEC_CONST_8
    #define BSW_STOP_SEC_CONST_8
    #include "Bsw_MemMap.h"
    #undef BSWM_STOP_SEC_CONST_8
    #undef MEMMAP_ERROR

#elif defined BSWM_START_SEC_CONST_16
    /* 16 bit */
    #define BSW_START_SEC_CONST_16
    #include "Bsw_MemMap.h"
    #undef BSWM_START_SEC_CONST_16
    #undef MEMMAP_ERROR
#elif defined BSWM_STOP_SEC_CONST_16
    #define BSW_STOP_SEC_CONST_16
    #include "Bsw_MemMap.h"
    #undef BSWM_STOP_SEC_CONST_16
    #undef MEMMAP_ERROR

#elif defined BSWM_START_SEC_CONST_UNSPECIFIED
    /* Unspecified size */
    #define BSW_START_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef BSWM_START_SEC_CONST_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined BSWM_STOP_SEC_CONST_UNSPECIFIED
    #define BSW_STOP_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef BSWM_STOP_SEC_CONST_UNSPECIFIED
    #undef MEMMAP_ERROR
/*For all the sections defined in RTE have included via BswM_MemMap.h file and redeclarations have been removed with the following mapping*/
#elif defined BSWM_START_SEC_CODE
    #define  BswM_START_SEC_CODE
	#include "BswM_MemMap.h"
    #undef BSWM_START_SEC_CODE
    #undef MEMMAP_ERROR
#elif defined BSWM_STOP_SEC_CODE
    #define  BswM_STOP_SEC_CODE
	#include "BswM_MemMap.h"
    #undef BSWM_STOP_SEC_CODE
    #undef MEMMAP_ERROR
#endif

#ifdef MEMMAP_ERROR
  #error "BswM_Cfg_MemMap.h, wrong #pragma command"
#endif

/*
<BASDKey>
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $History___:
 * 
 * AR40.8.0.0; 0     18.07.2015 PMR1KOR
 *   CSCRM00893001:Combined Request CSCRM00835549 + fix MISRA 2012 warnings.
 * 
 * AR40.7.0.0; 0     31.12.2014 JYD1KOR
 *   Git to Basd transfer
 * 
 * AR40.5.0.0; 1     08.01.2014 GJR1KOR
 *   CSCRM00551607 - Interrupt handling in BswM
 * 
 * AR40.5.0.0; 0     06.09.2013 SIH6KOR
 *   CSCRM00523746:To support new MemMap concept
 * 
 * $
 **********************************************************************************************************************

 **********************************************************************************************************************
 * End of header file: $Name______:BswM_Cfg_MemMap$
 **********************************************************************************************************************
</BASDKey>
*/
