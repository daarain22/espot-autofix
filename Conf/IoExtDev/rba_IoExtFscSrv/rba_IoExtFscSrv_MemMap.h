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

/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
/* MR12 RULE 4.10 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
#define MEMMAP_ERROR

/*--------------------------------------------------------------------------------------------------------------*/
/* RBA_IOEXTFSCSRV RAM structures, that are under special observation of monitoring (shall be cleared on reset) */
/*--------------------------------------------------------------------------------------------------------------*/
#if defined RBA_IOEXTFSCSRV_START_SEC_PBS_CLEARED_32
    #define BSW_START_SEC_VAR_PBS_CLEARED_32
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCSRV_START_SEC_PBS_CLEARED_32
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCSRV_STOP_SEC_PBS_CLEARED_32
    #define BSW_STOP_SEC_VAR_PBS_CLEARED_32
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCSRV_STOP_SEC_PBS_CLEARED_32
    #undef MEMMAP_ERROR

/*--------------------------------------------------*/
/* RBA_IOEXTFSCSRV Cleared RAM: unspecified size    */
/*--------------------------------------------------*/
#elif defined RBA_IOEXTFSCSRV_START_SEC_VAR_CLEARED_UNSPECIFIED
    #define BSW_START_SEC_VAR_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCSRV_START_SEC_VAR_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCSRV_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #define BSW_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCSRV_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR

/*--------------------------------------------------*/
/* RBA_IOEXTFSCSRV Initialized RAM: 8 bit values    */
/*--------------------------------------------------*/
#elif defined RBA_IOEXTFSCSRV_START_SEC_VAR_INIT_8
    #define BSW_START_SEC_VAR_INIT_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCSRV_START_SEC_VAR_INIT_8
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCSRV_STOP_SEC_VAR_INIT_8
    #define BSW_STOP_SEC_VAR_INIT_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCSRV_STOP_SEC_VAR_INIT_8
    #undef MEMMAP_ERROR

/*--------------------------------------------------*/
/* RBA_IOEXTFSCSRV Initialized RAM: 32 bit values   */
/*--------------------------------------------------*/
#elif defined RBA_IOEXTFSCSRV_START_SEC_VAR_INIT_32
    #define BSW_START_SEC_VAR_INIT_32
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCSRV_START_SEC_VAR_INIT_32
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCSRV_STOP_SEC_VAR_INIT_32
    #define BSW_STOP_SEC_VAR_INIT_32
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCSRV_STOP_SEC_VAR_INIT_32
    #undef MEMMAP_ERROR

/*--------------------------------------------------*/
/* RBA_IOEXTFSCSRV Initialized RAM: unspecified size */
/*--------------------------------------------------*/
#elif defined RBA_IOEXTFSCSRV_START_SEC_VAR_INIT_UNSPECIFIED
    #define BSW_START_SEC_VAR_INIT_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCSRV_START_SEC_VAR_INIT_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCSRV_STOP_SEC_VAR_INIT_UNSPECIFIED
    #define BSW_STOP_SEC_VAR_INIT_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef  RBA_IOEXTFSCSRV_STOP_SEC_VAR_INIT_UNSPECIFIED
    #undef MEMMAP_ERROR

/*--------------------------------------------------*/
/* RBA_IOEXTFSCSRV Const (ROM): 32 bit values       */
/*--------------------------------------------------*/
#elif defined RBA_IOEXTFSCSRV_START_SEC_CONST_32
    #define BSW_START_SEC_CONST_32
    #include "Bsw_MemMap.h"
    #undef  RBA_IOEXTFSCSRV_START_SEC_CONST_32
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCSRV_STOP_SEC_CONST_32
    #define BSW_STOP_SEC_CONST_32
    #include "Bsw_MemMap.h"
    #undef  RBA_IOEXTFSCSRV_STOP_SEC_CONST_32
    #undef MEMMAP_ERROR

/*--------------------------------------------------*/
/* RBA_IOEXTFSCSRV Const (ROM): unspecified size    */
/*--------------------------------------------------*/
#elif defined RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED
    #define BSW_START_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED
    #define BSW_STOP_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED
    #undef MEMMAP_ERROR

/*--------------------------------------------------*/
/* RBA_IOEXTFSCSRV Code                             */
/*--------------------------------------------------*/
#elif defined RBA_IOEXTFSCSRV_START_SEC_CODE
    #define BSW_START_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCSRV_START_SEC_CODE
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCSRV_STOP_SEC_CODE
    #define BSW_STOP_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCSRV_STOP_SEC_CODE
    #undef MEMMAP_ERROR

/*--------------------------------------------------*/
/* RBA_IOEXTFSCSRV Fast Code                        */
/*--------------------------------------------------*/
#elif defined RBA_IOEXTFSCSRV_START_SEC_CODE_FAST
    #define BSW_START_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCSRV_START_SEC_CODE_FAST
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCSRV_STOP_SEC_CODE_FAST
    #define BSW_STOP_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCSRV_STOP_SEC_CODE_FAST
    #undef MEMMAP_ERROR

/*--------------------------------------------------*/
/* RBA_IOEXTFSCSRV Dma cleared                  tbd */
/*--------------------------------------------------*/
/*--------------------------------------------------*/
/* RBA_IOEXTFSCSRV Dma Init ram                 tbd */
/*--------------------------------------------------*/
/*--------------------------------------------------*/
/* RBA_IOEXTFSCSRV Dma Const                    tbd */
/*--------------------------------------------------*/

#elif defined MEMMAP_ERROR
    #error "rba_IoExtFscSrv_MemMap.h, wrong #pragma command"
#endif

