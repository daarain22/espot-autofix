/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************  
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
 *************************************************************************
 *    Administrative Information (automatically filled in by eASEE)      *
 *************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 *************************************************************************
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *
 ***************************************************************************************************
</RBHead>*/

/* MemMap.h for AUTOSAR Memory Mapping R4.0 Rev 3 */

/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against multiple inclusion intended */
#define MEMMAP_ERROR

/* rba_IoExtFscInjS RAM structures, that are under special observation of monitoring (shall be cleared on reset) */
#if defined RBA_IOEXTFSCINJS_START_SEC_PBS_CLEARED_UNSPECIFIED
    #define BSW_START_SEC_VAR_PBS_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCINJS_START_SEC_PBS_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCINJS_STOP_SEC_PBS_CLEARED_UNSPECIFIED
    #define BSW_STOP_SEC_VAR_PBS_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCINJS_STOP_SEC_PBS_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR

/* rba_IoExtFscInjS RAM structures, that are under special observation of monitoring (shall be cleared on reset) */
#elif defined RBA_IOEXTFSCINJS_START_SEC_PBS_CLEARED_8
    #define BSW_START_SEC_VAR_PBS_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCINJS_START_SEC_PBS_CLEARED_8
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCINJS_STOP_SEC_PBS_CLEARED_8
    #define BSW_STOP_SEC_VAR_PBS_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCINJS_STOP_SEC_PBS_CLEARED_8
    #undef MEMMAP_ERROR

/* rba_IoExtFscInjS Cleared fast RAM: boolean mapped to 8 bit */
#elif defined RBA_IOEXTFSCINJS_START_SEC_VAR_FAST_CLEARED_BOOLEAN
    #define BSW_START_SEC_VAR_FAST_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCINJS_START_SEC_VAR_FAST_CLEARED_BOOLEAN
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCINJS_STOP_SEC_VAR_FAST_CLEARED_BOOLEAN
    #define BSW_STOP_SEC_VAR_FAST_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCINJS_STOP_SEC_VAR_FAST_CLEARED_BOOLEAN
    #undef MEMMAP_ERROR

/* rba_IoExtFscInjS Cleared fast RAM: 8 bit values */
#elif defined RBA_IOEXTFSCINJS_START_SEC_VAR_FAST_CLEARED_8
    #define BSW_START_SEC_VAR_FAST_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCINJS_START_SEC_VAR_FAST_CLEARED_8
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCINJS_STOP_SEC_VAR_FAST_CLEARED_8
    #define BSW_STOP_SEC_VAR_FAST_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCINJS_STOP_SEC_VAR_FAST_CLEARED_8
    #undef MEMMAP_ERROR

/* rba_IoExtFscInjS Cleared fast RAM: 16 bit values */
#elif defined RBA_IOEXTFSCINJS_START_SEC_VAR_FAST_CLEARED_16
    #define BSW_START_SEC_VAR_FAST_CLEARED_16
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCINJS_START_SEC_VAR_FAST_CLEARED_16
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCINJS_STOP_SEC_VAR_FAST_CLEARED_16
    #define BSW_STOP_SEC_VAR_FAST_CLEARED_16
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCINJS_STOP_SEC_VAR_FAST_CLEARED_16
    #undef MEMMAP_ERROR

/* rba_IoExtFscInjS Cleared fast RAM: 32 bit values */
#elif defined RBA_IOEXTFSCINJS_START_SEC_VAR_FAST_CLEARED_32
    #define BSW_START_SEC_VAR_FAST_CLEARED_32
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCINJS_START_SEC_VAR_FAST_CLEARED_32
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCINJS_STOP_SEC_VAR_FAST_CLEARED_32
    #define BSW_STOP_SEC_VAR_FAST_CLEARED_32
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCINJS_STOP_SEC_VAR_FAST_CLEARED_32
    #undef MEMMAP_ERROR

/* rba_IoExtFscInjS Cleared fast RAM: unspecified size */
#elif defined RBA_IOEXTFSCINJS_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
    #define BSW_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCINJS_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCINJS_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED
    #define BSW_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCINJS_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR

/* rba_IoExtFscInjS Cleared RAM: boolean mapped to 8 bit */
#elif defined RBA_IOEXTFSCINJS_START_SEC_VAR_CLEARED_BOOLEAN
    #define BSW_START_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCINJS_START_SEC_VAR_CLEARED_BOOLEAN
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCINJS_STOP_SEC_VAR_CLEARED_BOOLEAN
    #define BSW_STOP_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCINJS_STOP_SEC_VAR_CLEARED_BOOLEAN
    #undef MEMMAP_ERROR

/* rba_IoExtFscInjS Cleared RAM: 8 bit values */
#elif defined RBA_IOEXTFSCINJS_START_SEC_VAR_CLEARED_8
    #define BSW_START_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCINJS_START_SEC_VAR_CLEARED_8
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCINJS_STOP_SEC_VAR_CLEARED_8
    #define BSW_STOP_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCINJS_STOP_SEC_VAR_CLEARED_8
    #undef MEMMAP_ERROR

/* rba_IoExtFscInjS Cleared RAM: 16 bit values */
#elif defined RBA_IOEXTFSCINJS_START_SEC_VAR_CLEARED_16
    #define BSW_START_SEC_VAR_CLEARED_16
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCINJS_START_SEC_VAR_CLEARED_16
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCINJS_STOP_SEC_VAR_CLEARED_16
    #define BSW_STOP_SEC_VAR_CLEARED_16
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCINJS_STOP_SEC_VAR_CLEARED_16
    #undef MEMMAP_ERROR

/* rba_IoExtFscInjS Cleared RAM: 32 bit values */
#elif defined RBA_IOEXTFSCINJS_START_SEC_VAR_CLEARED_32
    #define BSW_START_SEC_VAR_CLEARED_32
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCINJS_START_SEC_VAR_CLEARED_32
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCINJS_STOP_SEC_VAR_CLEARED_32
    #define BSW_STOP_SEC_VAR_CLEARED_32
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCINJS_STOP_SEC_VAR_CLEARED_32
    #undef MEMMAP_ERROR

/* rba_IoExtFscInjS Cleared RAM: unspecified size */
#elif defined RBA_IOEXTFSCINJS_START_SEC_VAR_CLEARED_UNSPECIFIED
    #define BSW_START_SEC_VAR_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCINJS_START_SEC_VAR_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCINJS_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #define BSW_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCINJS_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR

/* rba_IoExtFscInjS Initialized RAM: boolean mapped to 8 bit */
#elif defined RBA_IOEXTFSCINJS_START_SEC_VAR_INIT_BOOLEAN
    #define BSW_START_SEC_VAR_INIT_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCINJS_START_SEC_VAR_INIT_BOOLEAN
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCINJS_STOP_SEC_VAR_INIT_BOOLEAN
    #define BSW_STOP_SEC_VAR_INIT_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCINJS_STOP_SEC_VAR_INIT_BOOLEAN
    #undef MEMMAP_ERROR

/* rba_IoExtFscInjS Initialized RAM: 8 bit values */
#elif defined RBA_IOEXTFSCINJS_START_SEC_VAR_INIT_8
    #define BSW_START_SEC_VAR_INIT_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCINJS_START_SEC_VAR_INIT_8
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCINJS_STOP_SEC_VAR_INIT_8
    #define BSW_STOP_SEC_VAR_INIT_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCINJS_STOP_SEC_VAR_INIT_8
    #undef MEMMAP_ERROR

/* rba_IoExtFscInjS Initialized RAM: 16 bit values */
#elif defined RBA_IOEXTFSCINJS_START_SEC_VAR_INIT_16
    #define BSW_START_SEC_VAR_INIT_16
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCINJS_START_SEC_VAR_INIT_16
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCINJS_STOP_SEC_VAR_INIT_16
    #define BSW_STOP_SEC_VAR_INIT_16
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCINJS_STOP_SEC_VAR_INIT_16
    #undef MEMMAP_ERROR

/* rba_IoExtFscInjS Initialized RAM: 32 bit values */
#elif defined RBA_IOEXTFSCINJS_START_SEC_VAR_INIT_32
    #define BSW_START_SEC_VAR_INIT_32
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCINJS_START_SEC_VAR_INIT_32
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCINJS_STOP_SEC_VAR_INIT_32
    #define BSW_STOP_SEC_VAR_INIT_32
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCINJS_STOP_SEC_VAR_INIT_32
    #undef MEMMAP_ERROR

/* rba_IoExtFscInjS Initialized RAM: unspecified size */
#elif defined RBA_IOEXTFSCINJS_START_SEC_VAR_INIT_UNSPECIFIED
    #define BSW_START_SEC_VAR_INIT_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCINJS_START_SEC_VAR_INIT_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCINJS_STOP_SEC_VAR_INIT_UNSPECIFIED
    #define BSW_STOP_SEC_VAR_INIT_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCINJS_STOP_SEC_VAR_INIT_UNSPECIFIED
    #undef MEMMAP_ERROR

/* rba_IoExtFscInjS Initialized fast RAM: boolean mapped to 8 bit */
#elif defined RBA_IOEXTFSCINJS_START_SEC_VAR_FAST_INIT_BOOLEAN
    #define BSW_START_SEC_VAR_FAST_INIT_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCINJS_START_SEC_VAR_FAST_INIT_BOOLEAN
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCINJS_STOP_SEC_VAR_FAST_INIT_BOOLEAN
    #define BSW_STOP_SEC_VAR_FAST_INIT_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCINJS_STOP_SEC_VAR_FAST_INIT_BOOLEAN
    #undef MEMMAP_ERROR

/* rba_IoExtFscInjS Initialized fast RAM: 8 bit values */
#elif defined RBA_IOEXTFSCINJS_START_SEC_VAR_FAST_INIT_8
    #define BSW_START_SEC_VAR_FAST_INIT_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCINJS_START_SEC_VAR_FAST_INIT_8
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCINJS_STOP_SEC_VAR_FAST_INIT_8
    #define BSW_STOP_SEC_VAR_FAST_INIT_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCINJS_STOP_SEC_VAR_FAST_INIT_8
    #undef MEMMAP_ERROR

/* rba_IoExtFscInjS Initialized fast RAM: 16 bit values */
#elif defined RBA_IOEXTFSCINJS_START_SEC_VAR_FAST_INIT_16
    #define BSW_START_SEC_VAR_FAST_INIT_16
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCINJS_START_SEC_VAR_FAST_INIT_16
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCINJS_STOP_SEC_VAR_FAST_INIT_16
    #define BSW_STOP_SEC_VAR_FAST_INIT_16
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCINJS_STOP_SEC_VAR_FAST_INIT_16
    #undef MEMMAP_ERROR

/* rba_IoExtFscInjS Initialized fast RAM: 32 bit values */
#elif defined RBA_IOEXTFSCINJS_START_SEC_VAR_FAST_INIT_32
    #define BSW_START_SEC_VAR_FAST_INIT_32
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCINJS_START_SEC_VAR_FAST_INIT_32
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCINJS_STOP_SEC_VAR_FAST_INIT_32
    #define BSW_STOP_SEC_VAR_FAST_INIT_32
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCINJS_STOP_SEC_VAR_FAST_INIT_32
    #undef MEMMAP_ERROR

/* rba_IoExtFscInjS Initialized fast RAM: unspecified size */
#elif defined RBA_IOEXTFSCINJS_START_SEC_VAR_FAST_INIT_UNSPECIFIED
    #define BSW_START_SEC_VAR_FAST_INIT_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCINJS_START_SEC_VAR_FAST_INIT_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCINJS_STOP_SEC_VAR_FAST_INIT_UNSPECIFIED
    #define BSW_STOP_SEC_VAR_FAST_INIT_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCINJS_STOP_SEC_VAR_FAST_INIT_UNSPECIFIED
    #undef MEMMAP_ERROR

/* rba_IoExtFscInjS Const (ROM): boolean mapped to 8 bit */
#elif defined RBA_IOEXTFSCINJS_START_SEC_CONST_BOOLEAN
    #define BSW_START_SEC_CONST_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCINJS_START_SEC_CONST_BOOLEAN
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCINJS_STOP_SEC_CONST_BOOLEAN
    #define BSW_STOP_SEC_CONST_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCINJS_STOP_SEC_CONST_BOOLEAN
    #undef MEMMAP_ERROR

/* rba_IoExtFscInjS Const (ROM): 8 bit values */
#elif defined RBA_IOEXTFSCINJS_START_SEC_CONST_8
    #define BSW_START_SEC_CONST_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCINJS_START_SEC_CONST_8
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCINJS_STOP_SEC_CONST_8
    #define BSW_STOP_SEC_CONST_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCINJS_STOP_SEC_CONST_8
    #undef MEMMAP_ERROR

/* rba_IoExtFscInjS Const (ROM): 16 bit values */
#elif defined RBA_IOEXTFSCINJS_START_SEC_CONST_16
    #define BSW_START_SEC_CONST_16
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCINJS_START_SEC_CONST_16
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCINJS_STOP_SEC_CONST_16
    #define BSW_STOP_SEC_CONST_16
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCINJS_STOP_SEC_CONST_16
    #undef MEMMAP_ERROR

/* rba_IoExtFscInjS Const (ROM): 32 bit values */
#elif defined RBA_IOEXTFSCINJS_START_SEC_CONST_32
    #define BSW_START_SEC_CONST_32
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCINJS_START_SEC_CONST_32
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCINJS_STOP_SEC_CONST_32
    #define BSW_STOP_SEC_CONST_32
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCINJS_STOP_SEC_CONST_32
    #undef MEMMAP_ERROR

/* rba_IoExtFscInjS Const (ROM): unspecified size */
#elif defined RBA_IOEXTFSCINJS_START_SEC_CONST_UNSPECIFIED
    #define BSW_START_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCINJS_START_SEC_CONST_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCINJS_STOP_SEC_CONST_UNSPECIFIED
    #define BSW_STOP_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCINJS_STOP_SEC_CONST_UNSPECIFIED
    #undef MEMMAP_ERROR

/* rba_IoExtFscInjS Code */
#elif defined RBA_IOEXTFSCINJS_START_SEC_CODE
    #define BSW_START_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCINJS_START_SEC_CODE
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCINJS_STOP_SEC_CODE
    #define BSW_STOP_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCINJS_STOP_SEC_CODE
    #undef MEMMAP_ERROR

/* rba_IoExtFscInjS Fast Code */
#elif defined RBA_IOEXTFSCINJS_START_SEC_CODE_FAST
    #define BSW_START_SEC_CODE_FAST
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCINJS_START_SEC_CODE_FAST
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCINJS_STOP_SEC_CODE_FAST
    #define BSW_STOP_SEC_CODE_FAST
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCINJS_STOP_SEC_CODE_FAST
    #undef MEMMAP_ERROR

#elif defined MEMMAP_ERROR
    #error "rba_IoExtFscInjS_MemMap.h, wrong #pragma command"
#endif
