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
#if defined RBA_DME_START_SEC_VAR_CLEARED_8
    #undef  RBA_DME_START_SEC_VAR_CLEARED_8
    #define BSW_START_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"
#elif defined RBA_DME_STOP_SEC_VAR_CLEARED_8
    #undef    RBA_DME_STOP_SEC_VAR_CLEARED_8
    #define BSW_STOP_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"

#elif defined RBA_DME_START_SEC_VAR_CLEARED_32
    #undef    RBA_DME_START_SEC_VAR_CLEARED_32
    #define BSW_START_SEC_VAR_CLEARED_32
    #include "Bsw_MemMap.h"
#elif defined RBA_DME_STOP_SEC_VAR_CLEARED_32
    #undef    RBA_DME_STOP_SEC_VAR_CLEARED_32
    #define BSW_STOP_SEC_VAR_CLEARED_32
    #include "Bsw_MemMap.h"

#elif defined RBA_DME_START_SEC_VAR_CLEARED_UNSPECIFIED
    #undef    RBA_DME_START_SEC_VAR_CLEARED_UNSPECIFIED
    #define BSW_START_SEC_VAR_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
#elif defined RBA_DME_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #undef    RBA_DME_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #define BSW_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"

/* CPU instanced memory instead of an array element for each core */
/* IFX supports lokal RAM adressing in hardware. For JDP it is emulated with small adressing */
/* only used if RBA_MEMLAY_DATA_RAM_ALL is defined */
#elif defined RBA_DME_START_SEC_RAMALL_CLEARED_UNSPECIFIED
    #undef    RBA_DME_START_SEC_RAMALL_CLEARED_UNSPECIFIED
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
        #ifdef __TASKING__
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
#elif defined RBA_DME_STOP_SEC_RAMALL_CLEARED_UNSPECIFIED
    #undef    RBA_DME_STOP_SEC_RAMALL_CLEARED_UNSPECIFIED
    #ifdef __TASKING__
        #pragma for_uninitialized_data_use_memory default
        #pragma section nearbss default
        #pragma section nearnoclear default
        #pragma section a0bss default
    #else
        #pragma section
    #endif

#elif defined RBA_DME_START_SEC_PROTRAM_8
    #undef    RBA_DME_START_SEC_PROTRAM_8
    #define BSW_START_SEC_VAR_RESET_SAFE_8
    #include "Bsw_MemMap.h"
#elif defined RBA_DME_STOP_SEC_PROTRAM_8
    #undef    RBA_DME_STOP_SEC_PROTRAM_8
    #define BSW_STOP_SEC_VAR_RESET_SAFE_8
    #include "Bsw_MemMap.h"

#elif defined RBA_DME_START_SEC_PROTRAM_UNSPECIFIED
    #undef    RBA_DME_START_SEC_PROTRAM_UNSPECIFIED
    #define BSW_START_SEC_VAR_RESET_SAFE_UNSPECIFIED
    #include "Bsw_MemMap.h"
#elif defined RBA_DME_STOP_SEC_PROTRAM_UNSPECIFIED
    #undef    RBA_DME_STOP_SEC_PROTRAM_UNSPECIFIED
    #define BSW_STOP_SEC_VAR_RESET_SAFE_UNSPECIFIED
    #include "Bsw_MemMap.h"

#elif defined RBA_DME_START_SEC_EDRAM_STANDBY
    #undef    RBA_DME_START_SEC_EDRAM_STANDBY
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #ifdef __TASKING__
        #pragma section farbss "edram_standby"
        #pragma section farnoclear "edram_standby"
    #else
        #pragma section ".bss.edram_standby" awB
    #endif
#elif defined RBA_DME_STOP_SEC_EDRAM_STANDBY
    #undef    RBA_DME_STOP_SEC_EDRAM_STANDBY
    #ifdef __TASKING__
        #pragma section farbss default
        #pragma section farnoclear default
    #else
        #pragma section
    #endif

#elif defined RBA_DME_START_SEC_EDRAM_FIXCAL
    #undef    RBA_DME_START_SEC_EDRAM_FIXCAL
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #ifdef __TASKING__
        #pragma section farbss "edram_fixcal"
        #pragma section farnoclear "edram_fixcal"
    #else
        #pragma section ".bss.edram_fixcal" awB
    #endif
#elif defined RBA_DME_STOP_SEC_EDRAM_FIXCAL
    #undef    RBA_DME_STOP_SEC_EDRAM_FIXCAL
    #ifdef __TASKING__
        #pragma section farbss default
        #pragma section farnoclear default
    #else
        #pragma section
    #endif

#elif defined RBA_DME_START_SEC_CONST_UNSPECIFIED
    #undef    RBA_DME_START_SEC_CONST_UNSPECIFIED
    #define BSW_START_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
#elif defined RBA_DME_STOP_SEC_CONST_UNSPECIFIED
    #undef    RBA_DME_STOP_SEC_CONST_UNSPECIFIED
    #define BSW_STOP_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"

#elif defined RBA_DME_START_SEC_CONST_VDS_INFOBLOCK
    #undef    RBA_DME_START_SEC_CONST_VDS_INFOBLOCK
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #ifdef __TASKING__
        #pragma section farrom "vds_infoblock"
    #else
        #pragma section ".rodata.vds_infoblock" a
    #endif
#elif defined RBA_DME_STOP_SEC_CONST_VDS_INFOBLOCK
    #undef    RBA_DME_STOP_SEC_CONST_VDS_INFOBLOCK
    #ifdef __TASKING__
        #pragma section farrom default
    #else
        #pragma section
    #endif

#elif defined RBA_DME_START_SEC_CODE
    #undef    RBA_DME_START_SEC_CODE
    #define BSW_START_SEC_CODE
    #include "Bsw_MemMap.h"
#elif defined RBA_DME_STOP_SEC_CODE
    #undef    RBA_DME_STOP_SEC_CODE
    #define BSW_STOP_SEC_CODE
    #include "Bsw_MemMap.h"

#elif defined RBA_DME_START_SEC_LABEL_ONLY
    #undef    RBA_DME_START_SEC_LABEL_ONLY
    #define BSW_START_SEC_LABEL_ONLY
    #include "Bsw_MemMap.h"
#elif defined RBA_DME_STOP_SEC_LABEL_ONLY
    #undef    RBA_DME_STOP_SEC_LABEL_ONLY
    #define BSW_STOP_SEC_LABEL_ONLY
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
