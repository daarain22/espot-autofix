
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

/* MemMap header for AUTOSAR Memory Mapping R4.0 Rev 3 */

/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against multiple inclusion intended */
#define MEMMAP_ERROR


/* rba_IoExtLib Cleared RAM: boolean mapped to 8 bit */
#if defined RBA_IOEXTLIB_START_SEC_VAR_BOOLEAN
/* Define here the START section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
    #define BSW_START_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTLIB_START_SEC_VAR_BOOLEAN
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTLIB_STOP_SEC_VAR_BOOLEAN
/* Define here the STOP section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
    #define BSW_STOP_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTLIB_STOP_SEC_VAR_BOOLEAN
    #undef MEMMAP_ERROR

/* rba_IoExtLib Cleared RAM: 8 bit values */
#elif defined RBA_IOEXTLIB_START_SEC_VAR_8BIT
/* Define here the START section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
    #define BSW_START_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTLIB_START_SEC_VAR_8BIT
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTLIB_STOP_SEC_VAR_8BIT
/* Define here the STOP section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
    #define BSW_STOP_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTLIB_STOP_SEC_VAR_8BIT
    #undef MEMMAP_ERROR

/* rba_IoExtLib Cleared RAM: unspecified size */
#elif defined RBA_IOEXTLIB_START_SEC_VAR_UNSPECIFIED
/* Define here the START section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
    #define BSW_START_SEC_VAR_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTLIB_START_SEC_VAR_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTLIB_STOP_SEC_VAR_UNSPECIFIED
/* Define here the STOP section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
    #define BSW_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTLIB_STOP_SEC_VAR_UNSPECIFIED
    #undef MEMMAP_ERROR

/* rba_IoExtLib Initialized RAM: unspecified size */
#elif defined RBA_IOEXTLIB_START_SEC_VAR_INIT_UNSPECIFIED
/* Define here the START section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
    #define BSW_START_SEC_VAR_INIT_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTLIB_START_SEC_VAR_INIT_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTLIB_STOP_SEC_VAR_INIT_UNSPECIFIED
/* Define here the STOP section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
    #define BSW_STOP_SEC_VAR_INIT_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTLIB_STOP_SEC_VAR_INIT_UNSPECIFIED
    #undef MEMMAP_ERROR

/* rba_IoExtLib Const (ROM): unspecified size */
#elif defined RBA_IOEXTLIB_START_SEC_CONST_UNSPECIFIED
/* Define here the START section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
    #define BSW_START_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTLIB_START_SEC_CONST_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTLIB_STOP_SEC_CONST_UNSPECIFIED
/* Define here the STOP section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
    #define BSW_STOP_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTLIB_STOP_SEC_CONST_UNSPECIFIED
    #undef MEMMAP_ERROR

/* rba_IoExtLib Cleared RAM: 32 bit values */
#elif defined RBA_IOEXTLIB_START_SEC_VAR_32BIT
/* Define here the START section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
    #define BSW_START_SEC_VAR_CLEARED_32
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTLIB_START_SEC_VAR_32BIT
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTLIB_STOP_SEC_VAR_32BIT
/* Define here the STOP section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
    #define BSW_STOP_SEC_VAR_CLEARED_32
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTLIB_STOP_SEC_VAR_32BIT
    #undef MEMMAP_ERROR

/* rba_IoExtLib Initialized RAM: 32 bit values */
#elif defined RBA_IOEXTLIB_START_SEC_VAR_INIT_32
/* Define here the START section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
    #define BSW_START_SEC_VAR_INIT_32
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTLIB_START_SEC_VAR_INIT_32
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTLIB_STOP_SEC_VAR_INIT_32
/* Define here the STOP section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
    #define BSW_STOP_SEC_VAR_INIT_32
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTLIB_STOP_SEC_VAR_INIT_32
    #undef MEMMAP_ERROR

/* rba_IoExtLib Const (ROM): 32 bit values */
#elif defined RBA_IOEXTLIB_START_SEC_CONST_32BIT
/* Define here the START section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
    #define BSW_START_SEC_CONST_32
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTLIB_START_SEC_CONST_32BIT
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTLIB_STOP_SEC_CONST_32BIT
/* Define here the STOP section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
    #define BSW_STOP_SEC_CONST_32
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTLIB_STOP_SEC_CONST_32BIT
    #undef MEMMAP_ERROR

/* rba_IoExtLib Protected  RAM : 32Bit values */
#elif defined RBA_IOEXTLIB_START_POWER_ON_INIT_32BIT
/* Define here the START section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
    #pragma section ".bss.protram0.ax" awB
    #undef RBA_IOEXTLIB_START_POWER_ON_INIT_32BIT
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTLIB_STOP_POWER_ON_INIT_32BIT
/* Define here the STOP section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
    #pragma section
    #undef RBA_IOEXTLIB_STOP_POWER_ON_INIT_32BIT
    #undef MEMMAP_ERROR

/* RBA_IOEXTLIB RAM structures that are under special observation of the monitoring and shall be cleared on reset */
#elif defined (RBA_IOEXTLIB_START_SEC_PBS_CLEARED_UNSPECIFIED)
/* Define here the START section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
    #define BSW_START_SEC_VAR_PBS_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTLIB_START_SEC_PBS_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined (RBA_IOEXTLIB_STOP_SEC_PBS_CLEARED_UNSPECIFIED)
/* Define here the STOP section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
    #define BSW_STOP_SEC_VAR_PBS_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTLIB_STOP_SEC_PBS_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR

/* rba_IoExtLib Fast Code */
#elif defined RBA_IOEXTLIB_START_SEC_CODE_FAST
/* Define here the START section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
    #define BSW_START_SEC_CODE_FAST
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTLIB_START_SEC_CODE_FAST
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTLIB_STOP_SEC_CODE_FAST
/* Define here the STOP section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
    #define BSW_STOP_SEC_CODE_FAST
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTLIB_STOP_SEC_CODE_FAST
    #undef MEMMAP_ERROR

/* rba_IoExtLib Code */
#elif defined RBA_IOEXTLIB_START_SEC_CODE
/* Define here the START section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
    #define BSW_START_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTLIB_START_SEC_CODE
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTLIB_STOP_SEC_CODE
/* Define here the STOP section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
    #define BSW_STOP_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTLIB_STOP_SEC_CODE
    #undef MEMMAP_ERROR

#elif defined MEMMAP_ERROR
    #error "rba_IoExtLib_MemMap.h, wrong section"
#endif


