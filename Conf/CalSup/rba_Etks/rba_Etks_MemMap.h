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
 * $Namespace_:\Comp\rba_Etks$
 * $Class_____:H$
 * $Name______:rba_Etks_MemMap$
 * $Variant___:AR40.4.0.0_COMMON$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/* <component>_MemMap.h for AUTOSAR Memory Mapping R4.0 Rev 3 */
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
/**/
#if defined RBA_ETKS_START_SEC_PROTRAM_8
    #undef  RBA_ETKS_START_SEC_PROTRAM_8
    #define BSW_START_SEC_VAR_RESET_SAFE_8
    #include "Bsw_MemMap.h"
#elif defined RBA_ETKS_STOP_SEC_PROTRAM_8
    #undef    RBA_ETKS_STOP_SEC_PROTRAM_8
    #define BSW_STOP_SEC_VAR_RESET_SAFE_8
    #include "Bsw_MemMap.h"

#elif defined RBA_ETKS_START_SEC_VAR_CLEARED_8
    #undef    RBA_ETKS_START_SEC_VAR_CLEARED_8
    #define BSW_START_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"
#elif defined RBA_ETKS_STOP_SEC_VAR_CLEARED_8
    #undef    RBA_ETKS_STOP_SEC_VAR_CLEARED_8
    #define BSW_STOP_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"

#elif defined RBA_ETKS_START_SEC_VAR_CLEARED_32
    #undef    RBA_ETKS_START_SEC_VAR_CLEARED_32
    #define BSW_START_SEC_VAR_CLEARED_32
    #include "Bsw_MemMap.h"
#elif defined RBA_ETKS_STOP_SEC_VAR_CLEARED_32
    #undef    RBA_ETKS_STOP_SEC_VAR_CLEARED_32
    #define BSW_STOP_SEC_VAR_CLEARED_32
    #include "Bsw_MemMap.h"

#elif defined RBA_ETKS_START_SEC_VAR_CLEARED_UNSPECIFIED
    #undef    RBA_ETKS_START_SEC_VAR_CLEARED_UNSPECIFIED
    #define BSW_START_SEC_VAR_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
#elif defined RBA_ETKS_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #undef    RBA_ETKS_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #define BSW_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"

#elif defined RBA_ETKS_START_SEC_ETKS_INITRAM
    #undef    RBA_ETKS_START_SEC_ETKS_INITRAM
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.rba_etks_initram" awB
#elif defined RBA_ETKS_STOP_SEC_ETKS_INITRAM
    #undef    RBA_ETKS_STOP_SEC_ETKS_INITRAM
    #pragma section

#elif defined RBA_ETKS_START_SEC_ETKS_INITOMDRAM
    #undef    RBA_ETKS_START_SEC_ETKS_INITOMDRAM
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.rba_etks_initomdram" awB
#elif defined RBA_ETKS_STOP_SEC_ETKS_INITOMDRAM
    #undef    RBA_ETKS_STOP_SEC_ETKS_INITOMDRAM
    #pragma section

#elif defined RBA_ETKS_START_SEC_CALIB_8
    #undef    RBA_ETKS_START_SEC_CALIB_8
    #define BSW_START_SEC_CALIB_8
    #include "Bsw_MemMap.h"
#elif defined RBA_ETKS_STOP_SEC_CALIB_8
    #undef    RBA_ETKS_STOP_SEC_CALIB_8
    #define BSW_STOP_SEC_CALIB_8
    #include "Bsw_MemMap.h"

#elif defined RBA_ETKS_START_SEC_CODE
    #undef    RBA_ETKS_START_SEC_CODE
    #define BSW_START_SEC_CODE
    #include "Bsw_MemMap.h"
#elif defined RBA_ETKS_STOP_SEC_CODE
    #undef    RBA_ETKS_STOP_SEC_CODE
    #define BSW_STOP_SEC_CODE
    #include "Bsw_MemMap.h"

#elif defined RBA_ETKS_START_SEC_LABEL_ONLY
    #undef    RBA_ETKS_START_SEC_LABEL_ONLY
    #define BSW_START_SEC_LABEL_ONLY
    #include "Bsw_MemMap.h"
#elif defined RBA_ETKS_STOP_SEC_LABEL_ONLY
    #undef    RBA_ETKS_STOP_SEC_LABEL_ONLY
    #define BSW_STOP_SEC_LABEL_ONLY
    #include "Bsw_MemMap.h"

#else
    #error "unknown MemMap define"
#endif

/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.4.0.0_COMMON; 0     20.01.2015 AWL2SI
*   update
* 
* AR40.1.1.0; 0     26.09.2013 AWL2SI
*   CSCRM00542720
*   [rba_Etks] Provide a MemMap header for each COMP (AR4.0.x) with default 
*   configuration for TC27/JDP57
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name______:rba_Etks_MemMap$
**********************************************************************************************************************
</BASDKey>*/
