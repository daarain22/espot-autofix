/*<RBHead>
 ***********************************************************************************************************************
 *                                                                                                                     *
 *                                                  ROBERT BOSCH GMBH                                                  *
 *                                                      STUTTGART                                                      *
 *                                                                                                                     *
 *                                    Alle Rechte vorbehalten - All rights reserved                                    *
 *                                                                                                                     *
 ***********************************************************************************************************************

 ***********************************************************************************************************************
 * Administrative information (automatically filled in by eASEE)
 ***********************************************************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 ***********************************************************************************************************************
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 * $Generated_:$
 ***********************************************************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 ***********************************************************************************************************************
</RBHead>*/

/* <component>_MemMap.h for AUTOSAR Memory Mapping R4.0 Rev 3 */
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
/**/
#if defined RBA_BSWSRV_START_SEC_ENVRAM_32
    #undef  RBA_BSWSRV_START_SEC_ENVRAM_32
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #ifdef __TASKING__
        #pragma section farbss "envram.a4"
        #pragma section farnoclear "envram.a4"
    #else
        #pragma section ".bss.envram.a4" awB
    #endif
#elif defined RBA_BSWSRV_STOP_SEC_ENVRAM_32
    #undef    RBA_BSWSRV_STOP_SEC_ENVRAM_32
    #ifdef __TASKING__
        #pragma section farbss default
        #pragma section farnoclear default
    #else
        #pragma section
    #endif

#elif defined RBA_BSWSRV_START_SEC_VAR_CLEARED_32
    #undef    RBA_BSWSRV_START_SEC_VAR_CLEARED_32
    #define BSW_START_SEC_VAR_CLEARED_32
    #include "Bsw_MemMap.h"
#elif defined RBA_BSWSRV_STOP_SEC_VAR_CLEARED_32
    #undef    RBA_BSWSRV_STOP_SEC_VAR_CLEARED_32
    #define BSW_STOP_SEC_VAR_CLEARED_32
    #include "Bsw_MemMap.h"

#elif defined RBA_BSWSRV_START_SEC_VAR_CLEARED_UNSPECIFIED
    #undef    RBA_BSWSRV_START_SEC_VAR_CLEARED_UNSPECIFIED
    #define BSW_START_SEC_VAR_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
#elif defined RBA_BSWSRV_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #undef    RBA_BSWSRV_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #define BSW_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"

/* CPU instanced memory instead of an array element for each core */
/* IFX supports local RAM addressing in hardware. For JDP it is emulated with small addressing */
/* only used if RBA_MEMLAY_DATA_RAM_ALL is defined */
#elif defined RBA_BSWSRV_START_SEC_RAMALL_CLEARED_UNSPECIFIED
    #undef    RBA_BSWSRV_START_SEC_RAMALL_CLEARED_UNSPECIFIED
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
        #ifdef __TASKING__
            /* Needed to force Tasking Compiler to use near addressing */
            #pragma for_uninitialized_data_use_memory near
            #pragma section nearbss "ram_all.a4"
            #pragma section nearnoclear "ram_all.a4"
        #else
            #pragma section ".zbss.ram_all.a4" awBz
        #endif
    #else
        #ifdef __TASKING__
            #pragma section a0bss "ram_all.a4"
        #else
            #pragma section ".sbss.ram_all.a4" awBs
        #endif
    #endif
#elif defined RBA_BSWSRV_STOP_SEC_RAMALL_CLEARED_UNSPECIFIED
    #undef    RBA_BSWSRV_STOP_SEC_RAMALL_CLEARED_UNSPECIFIED
    #ifdef __TASKING__
        /* Needed to release usage of near addressing */
        #pragma for_uninitialized_data_use_memory default
        #pragma section nearbss default
        #pragma section nearnoclear default
        #pragma section a0bss default
    #else
        #pragma section
    #endif

#elif defined RBA_BSWSRV_START_SEC_CONST_UNSPECIFIED
    #undef    RBA_BSWSRV_START_SEC_CONST_UNSPECIFIED
    #define BSW_START_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
#elif defined RBA_BSWSRV_STOP_SEC_CONST_UNSPECIFIED
    #undef    RBA_BSWSRV_STOP_SEC_CONST_UNSPECIFIED
    #define BSW_STOP_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"

#elif defined RBA_BSWSRV_START_SEC_CODE
    #undef    RBA_BSWSRV_START_SEC_CODE
    #define  BSW_START_SEC_CODE
    #include "Bsw_MemMap.h"
#elif defined RBA_BSWSRV_STOP_SEC_CODE
    #undef    RBA_BSWSRV_STOP_SEC_CODE
    #define  BSW_STOP_SEC_CODE
    #include "Bsw_MemMap.h"

/* Code for simple lock, common lock and interrupt suspend */
#elif defined RBA_BSWSRV_START_SEC_CODE_FAST
    #undef    RBA_BSWSRV_START_SEC_CODE_FAST
    #define  BSW_START_SEC_CODE_FAST
    #include "Bsw_MemMap.h"
#elif defined RBA_BSWSRV_STOP_SEC_CODE_FAST
    #undef    RBA_BSWSRV_STOP_SEC_CODE_FAST
    #define  BSW_STOP_SEC_CODE_FAST
    #include "Bsw_MemMap.h"

/* Code for nonest lock */
#elif defined RBA_BSWSRV_START_SEC_CODE_NONEST
    #undef    RBA_BSWSRV_START_SEC_CODE_NONEST
    #define  BSW_START_SEC_CODE_FAST
    #include "Bsw_MemMap.h"
#elif defined RBA_BSWSRV_STOP_SEC_CODE_NONEST
    #undef    RBA_BSWSRV_STOP_SEC_CODE_NONEST
    #define  BSW_STOP_SEC_CODE_FAST
    #include "Bsw_MemMap.h"

/* Code for low priority lock and low priority interrupt suspend */
#elif defined RBA_BSWSRV_START_SEC_CODE_LOW_PRIO
    #undef    RBA_BSWSRV_START_SEC_CODE_LOW_PRIO
    #define  BSW_START_SEC_CODE
    #include "Bsw_MemMap.h"
#elif defined RBA_BSWSRV_STOP_SEC_CODE_LOW_PRIO
    #undef    RBA_BSWSRV_STOP_SEC_CODE_LOW_PRIO
    #define  BSW_STOP_SEC_CODE
    #include "Bsw_MemMap.h"
	
#else
    #error "unknown MemMap define"
#endif

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/

/*<RBHead>
 ***********************************************************************************************************************
 * End of header file: $Name______:$
 ***********************************************************************************************************************
</RBHead>*/
