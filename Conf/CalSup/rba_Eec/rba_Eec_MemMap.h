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
#if defined RBA_EEC_START_SEC_VAR_CLEARED_32
    #undef  RBA_EEC_START_SEC_VAR_CLEARED_32
    #define BSW_START_SEC_VAR_CLEARED_32
    #include "Bsw_MemMap.h"
#elif defined RBA_EEC_STOP_SEC_VAR_CLEARED_32
    #undef    RBA_EEC_STOP_SEC_VAR_CLEARED_32
    #define BSW_STOP_SEC_VAR_CLEARED_32
    #include "Bsw_MemMap.h"

#elif defined RBA_EEC_START_SEC_EDRAM_POWERFAIL
    #undef    RBA_EEC_START_SEC_EDRAM_POWERFAIL
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #ifdef __TASKING__
        #pragma section farbss "edram_powerfail"
        #pragma section farnoclear "edram_powerfail"
    #else
        #pragma section ".bss.edram_powerfail" awB
    #endif
#elif defined RBA_EEC_STOP_SEC_EDRAM_POWERFAIL
    #undef    RBA_EEC_STOP_SEC_EDRAM_POWERFAIL
    #ifdef __TASKING__
        #pragma section farbss default
        #pragma section farnoclear default
    #else
        #pragma section
    #endif

#elif defined RBA_EEC_START_SEC_EDRAM_CLEAR
    #undef    RBA_EEC_START_SEC_EDRAM_CLEAR
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #ifdef __TASKING__
        #pragma section farbss "edram_clear"
        #pragma section farnoclear "edram_clear"
    #else
        #pragma section ".bss.edram_clear" awB
    #endif
#elif defined RBA_EEC_STOP_SEC_EDRAM_CLEAR
    #undef    RBA_EEC_STOP_SEC_EDRAM_CLEAR
    #ifdef __TASKING__
        #pragma section farbss default
        #pragma section farnoclear default
    #else
        #pragma section
    #endif

#elif defined RBA_EEC_START_SEC_VAR_PORST_CLEARED_8
    #undef    RBA_EEC_START_SEC_VAR_PORST_CLEARED_8
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #ifdef __TASKING__
        #pragma section farbss "porst_clrd.a1"
        #pragma section farnoclear "porst_clrd.a1"
    #else
        #pragma section ".bss.porst_clrd.a1" awB
    #endif
#elif defined RBA_EEC_STOP_SEC_VAR_PORST_CLEARED_8
    #undef    RBA_EEC_STOP_SEC_VAR_PORST_CLEARED_8
    #ifdef __TASKING__
        #pragma section farbss default
        #pragma section farnoclear default
    #else
        #pragma section
    #endif

#elif defined RBA_EEC_START_SEC_VAR_PORST_CLEARED_32
    #undef    RBA_EEC_START_SEC_VAR_PORST_CLEARED_32
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #ifdef __TASKING__
        #pragma section farbss "porst_clrd.a4"
        #pragma section farnoclear "porst_clrd.a4"
    #else
        #pragma section ".bss.porst_clrd.a4" awB
    #endif
#elif defined RBA_EEC_STOP_SEC_VAR_PORST_CLEARED_32
    #undef    RBA_EEC_STOP_SEC_VAR_PORST_CLEARED_32
    #ifdef __TASKING__
        #pragma section farbss default
        #pragma section farnoclear default
    #else
        #pragma section
    #endif

#elif defined RBA_EEC_START_SEC_PROTRAM_8
    #undef    RBA_EEC_START_SEC_PROTRAM_8
    #define BSW_START_SEC_VAR_RESET_SAFE_8
    #include "Bsw_MemMap.h"
#elif defined RBA_EEC_STOP_SEC_PROTRAM_8
    #undef    RBA_EEC_STOP_SEC_PROTRAM_8
    #define BSW_STOP_SEC_VAR_RESET_SAFE_8
    #include "Bsw_MemMap.h"

#elif defined RBA_EEC_START_SEC_CODE
    #undef    RBA_EEC_START_SEC_CODE
    #define BSW_START_SEC_CODE
    #include "Bsw_MemMap.h"
#elif defined RBA_EEC_STOP_SEC_CODE
    #undef    RBA_EEC_STOP_SEC_CODE
    #define BSW_STOP_SEC_CODE
    #include "Bsw_MemMap.h"

#elif defined RBA_EEC_START_SEC_LABEL_ONLY
    #undef    RBA_EEC_START_SEC_LABEL_ONLY
    #define BSW_START_SEC_LABEL_ONLY
    #include "Bsw_MemMap.h"
#elif defined RBA_EEC_STOP_SEC_LABEL_ONLY
    #undef    RBA_EEC_STOP_SEC_LABEL_ONLY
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
