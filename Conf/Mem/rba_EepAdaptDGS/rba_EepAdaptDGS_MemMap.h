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
 * $Namespace_:\Misc\rba_EepAdaptDGS$
 * $Class_____:H$
 * $Name______:rba_EepAdaptDGS_MemMap$
 * $Variant___:AR40.5.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/* <component>_MemMap.h for AUTOSAR Memory Mapping R4.0 Rev 3 */
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
#define MEMMAP_ERROR

/* ============================   BSW   ============================ */



/* Used for global or static variables that are
    cleared to zero after every reset */
#if defined RBA_EEPADAPTDGS_START_SEC_VAR_CLEARED_BOOLEAN
    /*  8 bit */
    #define BSW_START_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef RBA_EEPADAPTDGS_START_SEC_VAR_CLEARED_BOOLEAN
    #undef MEMMAP_ERROR
#elif defined RBA_EEPADAPTDGS_STOP_SEC_VAR_CLEARED_BOOLEAN
    #define BSW_STOP_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef RBA_EEPADAPTDGS_STOP_SEC_VAR_CLEARED_BOOLEAN
    #undef MEMMAP_ERROR

#elif defined RBA_EEPADAPTDGS_START_SEC_VAR_CLEARED_8
    /*  8 bit */
    #define BSW_START_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef RBA_EEPADAPTDGS_START_SEC_VAR_CLEARED_8
    #undef MEMMAP_ERROR
#elif defined RBA_EEPADAPTDGS_STOP_SEC_VAR_CLEARED_8
    #define BSW_STOP_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef RBA_EEPADAPTDGS_STOP_SEC_VAR_CLEARED_8
    #undef MEMMAP_ERROR

#elif defined RBA_EEPADAPTDGS_START_SEC_VAR_CLEARED_16
    /* 16 bit */
    #define BSW_START_SEC_VAR_CLEARED_16
    #include "Bsw_MemMap.h"
    #undef RBA_EEPADAPTDGS_START_SEC_VAR_CLEARED_16
    #undef MEMMAP_ERROR
#elif defined RBA_EEPADAPTDGS_STOP_SEC_VAR_CLEARED_16
    #define BSW_STOP_SEC_VAR_CLEARED_16
    #include "Bsw_MemMap.h"
    #undef RBA_EEPADAPTDGS_STOP_SEC_VAR_CLEARED_16
    #undef MEMMAP_ERROR

#elif defined RBA_EEPADAPTDGS_START_SEC_VAR_CLEARED_32
    /* 32 bit */
    #define BSW_START_SEC_VAR_CLEARED_32
    #include "Bsw_MemMap.h"
    #undef RBA_EEPADAPTDGS_START_SEC_VAR_CLEARED_32
    #undef MEMMAP_ERROR
#elif defined RBA_EEPADAPTDGS_STOP_SEC_VAR_CLEARED_32
    #define BSW_STOP_SEC_VAR_CLEARED_32
    #include "Bsw_MemMap.h"
    #undef RBA_EEPADAPTDGS_STOP_SEC_VAR_CLEARED_32
    #undef MEMMAP_ERROR


#elif defined RBA_EEPADAPTDGS_START_SEC_VAR_CLEARED_UNSPECIFIED
    /* Unspecified size */
    #define BSW_START_SEC_VAR_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_EEPADAPTDGS_START_SEC_VAR_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined RBA_EEPADAPTDGS_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #define BSW_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_EEPADAPTDGS_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR

	/* Protected Ram Core 1 (ProtRam1) */
#elif defined RBA_EEPADAPTDGS_START_SEC_DEFAULT_RESET_SAFE_8
    /*  8 bit */
    #define BSW_START_SEC_VAR_RESET_SAFE_8
    #include "Bsw_MemMap.h"
    #undef RBA_EEPADAPTDGS_START_SEC_DEFAULT_RESET_SAFE_8
    #undef MEMMAP_ERROR
#elif defined RBA_EEPADAPTDGS_STOP_SEC_DEFAULT_RESET_SAFE_8
    #define BSW_STOP_SEC_VAR_RESET_SAFE_8
    #include "Bsw_MemMap.h"
    #undef RBA_EEPADAPTDGS_STOP_SEC_DEFAULT_RESET_SAFE_8
    #undef MEMMAP_ERROR

#elif defined RBA_EEPADAPTDGS_START_SEC_DEFAULT_RESET_SAFE_16
    /* 16 bit */
    #define BSW_START_SEC_VAR_RESET_SAFE_16
    #include "Bsw_MemMap.h"
    #undef RBA_EEPADAPTDGS_START_SEC_DEFAULT_RESET_SAFE_16
    #undef MEMMAP_ERROR
#elif defined RBA_EEPADAPTDGS_STOP_SEC_DEFAULT_RESET_SAFE_16
    #define BSW_STOP_SEC_VAR_RESET_SAFE_16
    #include "Bsw_MemMap.h"
    #undef RBA_EEPADAPTDGS_STOP_SEC_DEFAULT_RESET_SAFE_16
    #undef MEMMAP_ERROR

#elif defined RBA_EEPADAPTDGS_START_SEC_DEFAULT_RESET_SAFE_UNSPECIFIED
    /* unspecified */
    #define BSW_START_SEC_VAR_RESET_SAFE_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_EEPADAPTDGS_START_SEC_DEFAULT_RESET_SAFE_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined RBA_EEPADAPTDGS_STOP_SEC_DEFAULT_RESET_SAFE_UNSPECIFIED
    #define BSW_STOP_SEC_VAR_RESET_SAFE_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_EEPADAPTDGS_STOP_SEC_DEFAULT_RESET_SAFE_UNSPECIFIED
    #undef MEMMAP_ERROR

/* EnvRam Core 0 (EnvRam0) */
#elif defined RBA_EEPADAPTDGS_START_SEC_DEFAULT_ENVRAM_8
    /*  8 bit */
    #pragma section ".bss.envram.a1" awB
    #undef RBA_EEPADAPTDGS_START_SEC_DEFAULT_ENVRAM_8
    #undef MEMMAP_ERROR
#elif defined RBA_EEPADAPTDGS_STOP_SEC_DEFAULT_ENVRAM_8
    #pragma section
    #undef RBA_EEPADAPTDGS_STOP_SEC_DEFAULT_ENVRAM_8
    #undef MEMMAP_ERROR

#elif defined RBA_EEPADAPTDGS_START_SEC_DEFAULT_ENVRAM_16
    /* 16 bit */
    /* MISRA RULE 3.4 VIOLATION: MISRA can't recognise this section */
    #pragma section ".bss.envram.a2" awB
    #undef RBA_EEPADAPTDGS_START_SEC_DEFAULT_ENVRAM_16
    #undef MEMMAP_ERROR
#elif defined RBA_EEPADAPTDGS_STOP_SEC_DEFAULT_ENVRAM_16
    #pragma section
    #undef RBA_EEPADAPTDGS_STOP_SEC_DEFAULT_ENVRAM_16
    #undef MEMMAP_ERROR

#elif defined RBA_EEPADAPTDGS_START_SEC_DEFAULT_ENVRAM_32
    /* 32 bit */
    #pragma section ".bss.envram.a4" awB
    #undef RBA_EEPADAPTDGS_START_SEC_DEFAULT_ENVRAM_32
    #undef MEMMAP_ERROR
#elif defined RBA_EEPADAPTDGS_STOP_SEC_DEFAULT_ENVRAM_32
    #pragma section
    #undef RBA_EEPADAPTDGS_STOP_SEC_DEFAULT_ENVRAM_32
    #undef MEMMAP_ERROR

#elif defined RBA_EEPADAPTDGS_START_SEC_DEFAULT_ENVRAM_64
    /* 64 bit */
    /* MISRA RULE 3.4 VIOLATION: MISRA can't recognise this section */
    #pragma section ".bss.envram.a8" awB
    #undef RBA_EEPADAPTDGS_START_SEC_DEFAULT_ENVRAM_64
    #undef MEMMAP_ERROR
#elif defined RBA_EEPADAPTDGS_STOP_SEC_DEFAULT_ENVRAM_64
    #pragma section
    #undef RBA_EEPADAPTDGS_STOP_SEC_DEFAULT_ENVRAM_64
    #undef MEMMAP_ERROR

#elif defined RBA_EEPADAPTDGS_START_SEC_DEFAULT_ENVRAM_UNSPECIFIED
    /* Unspecified size */
    #pragma section ".bss.envram" awB
    #undef RBA_EEPADAPTDGS_START_SEC_DEFAULT_ENVRAM_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined RBA_EEPADAPTDGS_STOP_SEC_DEFAULT_ENVRAM_UNSPECIFIED
    #pragma section
    #undef RBA_EEPADAPTDGS_STOP_SEC_DEFAULT_ENVRAM_UNSPECIFIED
    #undef MEMMAP_ERROR

/* Global or static constants */
#elif defined RBA_EEPADAPTDGS_START_SEC_CONST_8
    /*  8 bit */
    #define BSW_START_SEC_CONST_8
    #include "Bsw_MemMap.h"
    #undef RBA_EEPADAPTDGS_START_SEC_CONST_8
    #undef MEMMAP_ERROR
#elif defined RBA_EEPADAPTDGS_STOP_SEC_CONST_8
    #define BSW_STOP_SEC_CONST_8
    #include "Bsw_MemMap.h"
    #undef RBA_EEPADAPTDGS_STOP_SEC_CONST_8
    #undef MEMMAP_ERROR

#elif defined RBA_EEPADAPTDGS_START_SEC_CONST_32
    /* 32 bit */
    #define BSW_START_SEC_CONST_32
    #include "Bsw_MemMap.h"
    #undef RBA_EEPADAPTDGS_START_SEC_CONST_32
    #undef MEMMAP_ERROR
#elif defined RBA_EEPADAPTDGS_STOP_SEC_CONST_32
    #define BSW_STOP_SEC_CONST_32
    #include "Bsw_MemMap.h"
    #undef RBA_EEPADAPTDGS_STOP_SEC_CONST_32
    #undef MEMMAP_ERROR

#elif defined RBA_EEPADAPTDGS_START_SEC_CONST_UNSPECIFIED
    /* Unspecified size */
    #define BSW_START_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_EEPADAPTDGS_START_SEC_CONST_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined RBA_EEPADAPTDGS_STOP_SEC_CONST_UNSPECIFIED
    #define BSW_STOP_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_EEPADAPTDGS_STOP_SEC_CONST_UNSPECIFIED
    #undef MEMMAP_ERROR

/* Calibration constants */
#elif defined RBA_EEPADAPTDGS_START_SEC_DEFAULT_CALIB_8
    /*  8 bit */
    #define BSW_START_SEC_CALIB_8
    #include "Bsw_MemMap.h"
    #undef RBA_EEPADAPTDGS_START_SEC_DEFAULT_CALIB_8
    #undef MEMMAP_ERROR
#elif defined RBA_EEPADAPTDGS_STOP_SEC_DEFAULT_CALIB_8
    #define BSW_STOP_SEC_CALIB_8
    #include "Bsw_MemMap.h"
    #undef RBA_EEPADAPTDGS_STOP_SEC_DEFAULT_CALIB_8
    #undef MEMMAP_ERROR


#elif defined RBA_EEPADAPTDGS_START_SEC_CODE
    #define  BSW_START_SEC_CODE
	#include "Bsw_MemMap.h"
    #undef RBA_EEPADAPTDGS_START_SEC_CODE
    #undef MEMMAP_ERROR
#elif defined RBA_EEPADAPTDGS_STOP_SEC_CODE
    #define  BSW_STOP_SEC_CODE
	#include "Bsw_MemMap.h"
    #undef RBA_EEPADAPTDGS_STOP_SEC_CODE
    #undef MEMMAP_ERROR


#elif defined RBA_EEPADAPTDGS_START_SEC_CODE_SLOW
    #define  BSW_START_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef RBA_EEPADAPTDGS_START_SEC_CODE_SLOW
    #undef MEMMAP_ERROR
#elif defined RBA_EEPADAPTDGS_STOP_SEC_CODE_SLOW
    #define  BSW_STOP_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef RBA_EEPADAPTDGS_STOP_SEC_CODE_SLOW
    #undef MEMMAP_ERROR


#elif defined RBA_EEPADAPTDGS_START_SEC_LABEL_ONLY
    #define BSW_START_SEC_LABEL_ONLY
    #include "Bsw_MemMap.h"
    #undef RBA_EEPADAPTDGS_START_SEC_LABEL_ONLY
    #undef MEMMAP_ERROR
#elif defined RBA_EEPADAPTDGS_STOP_SEC_LABEL_ONLY
    #define BSW_STOP_SEC_LABEL_ONLY
    #include "Bsw_MemMap.h"
    #undef RBA_EEPADAPTDGS_STOP_SEC_LABEL_ONLY
    #undef MEMMAP_ERROR

#elif defined MEMMAP_ERROR
    #error "rba_EepAdaptDGS_MemMap.h, wrong #pragma command"
#endif

