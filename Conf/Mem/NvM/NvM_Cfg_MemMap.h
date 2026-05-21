/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, 2013 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\NvM$
 * $Class_____:H$
 * $Name______:NvM_Cfg_MemMap$
 * $Variant___:AR40.5.0.0_COMMON$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/


/* NvM_Cfg_MemMap.h for AUTOSAR Memory Mapping R4.0 Rev 3 */

/*
 **********************************************************************************************************************
 * Variables mapping
 **********************************************************************************************************************
*/

/* Variables that are cleared to zero after every reset */

/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */

#if defined NVM_START_SEC_VAR_CLEARED_8
    #undef NVM_START_SEC_VAR_CLEARED_8
    #define BSW_START_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"
#elif defined NVM_STOP_SEC_VAR_CLEARED_8
    #undef NVM_STOP_SEC_VAR_CLEARED_8
    #define BSW_STOP_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"
#elif defined NVM_START_SEC_VAR_CLEARED_16
    #undef NVM_START_SEC_VAR_CLEARED_16
    #define BSW_START_SEC_VAR_CLEARED_16
    #include "Bsw_MemMap.h"
#elif defined NVM_STOP_SEC_VAR_CLEARED_16
    #undef NVM_STOP_SEC_VAR_CLEARED_16
    #define BSW_STOP_SEC_VAR_CLEARED_16
    #include "Bsw_MemMap.h"
#elif defined NVM_START_SEC_VAR_CLEARED_32
    #undef NVM_START_SEC_VAR_CLEARED_32
    #define BSW_START_SEC_VAR_CLEARED_32
    #include "Bsw_MemMap.h"
#elif defined NVM_STOP_SEC_VAR_CLEARED_32
    #undef NVM_STOP_SEC_VAR_CLEARED_32
    #define BSW_STOP_SEC_VAR_CLEARED_32
    #include "Bsw_MemMap.h"
#elif defined NVM_START_SEC_VAR_CLEARED_UNSPECIFIED
    #undef NVM_START_SEC_VAR_CLEARED_UNSPECIFIED
    #define BSW_START_SEC_VAR_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
#elif defined NVM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #undef NVM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #define BSW_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"

/* Variables located in saved zone */

#elif defined NVM_START_SEC_VAR_SAVED_ZONE_8
    #undef NVM_START_SEC_VAR_SAVED_ZONE_8
    #define BSW_START_SEC_SAVED_ZONE_8
    #include "Bsw_MemMap.h"
#elif defined NVM_STOP_SEC_VAR_SAVED_ZONE_8
    #undef NVM_STOP_SEC_VAR_SAVED_ZONE_8
    #define BSW_STOP_SEC_SAVED_ZONE_8
    #include "Bsw_MemMap.h"
#elif defined NVM_START_SEC_VAR_SAVED_ZONE_16
    #undef NVM_START_SEC_VAR_SAVED_ZONE_16
    #define BSW_START_SEC_SAVED_ZONE_16
    #include "Bsw_MemMap.h"
#elif defined NVM_STOP_SEC_VAR_SAVED_ZONE_16
    #undef NVM_STOP_SEC_VAR_SAVED_ZONE_16
    #define BSW_STOP_SEC_SAVED_ZONE_16
    #include "Bsw_MemMap.h"
#elif defined NVM_START_SEC_VAR_SAVED_ZONE_32
    #undef NVM_START_SEC_VAR_SAVED_ZONE_32
    #define BSW_START_SEC_SAVED_ZONE_32
    #include "Bsw_MemMap.h"
#elif defined NVM_STOP_SEC_VAR_SAVED_ZONE_32
    #undef NVM_STOP_SEC_VAR_SAVED_ZONE_32
    #define BSW_STOP_SEC_SAVED_ZONE_32
    #include "Bsw_MemMap.h"
#elif defined NVM_START_SEC_VAR_SAVED_ZONE_UNSPECIFIED
    #undef NVM_START_SEC_VAR_SAVED_ZONE_UNSPECIFIED
    #define BSW_START_SEC_SAVED_ZONE_UNSPECIFIED
    #include "Bsw_MemMap.h"
#elif defined NVM_STOP_SEC_VAR_SAVED_ZONE_UNSPECIFIED
    #undef NVM_STOP_SEC_VAR_SAVED_ZONE_UNSPECIFIED
    #define BSW_STOP_SEC_SAVED_ZONE_UNSPECIFIED
    #include "Bsw_MemMap.h"

/*
 **********************************************************************************************************************
 * Constants mapping
 **********************************************************************************************************************
*/

/* Global or static Constants */

#elif defined NVM_START_SEC_CONST_8
    #undef NVM_START_SEC_CONST_8
    #define BSW_START_SEC_CONST_8
    #include "Bsw_MemMap.h"
#elif defined NVM_STOP_SEC_CONST_8
    #undef NVM_STOP_SEC_CONST_8
    #define BSW_STOP_SEC_CONST_8
    #include "Bsw_MemMap.h"
#elif defined NVM_START_SEC_CONST_16
    #undef NVM_START_SEC_CONST_16
    #define BSW_START_SEC_CONST_16
    #include "Bsw_MemMap.h"
#elif defined NVM_STOP_SEC_CONST_16
    #undef NVM_STOP_SEC_CONST_16
    #define BSW_STOP_SEC_CONST_16
    #include "Bsw_MemMap.h"
#elif defined NVM_START_SEC_CONST_32
    #undef NVM_START_SEC_CONST_32
    #define BSW_START_SEC_CONST_32
    #include "Bsw_MemMap.h"
#elif defined NVM_STOP_SEC_CONST_32
    #undef NVM_STOP_SEC_CONST_32
    #define BSW_STOP_SEC_CONST_32
    #include "Bsw_MemMap.h"
#elif defined NVM_START_SEC_CONST_UNSPECIFIED
    #undef NVM_START_SEC_CONST_UNSPECIFIED
    #define BSW_START_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
#elif defined NVM_STOP_SEC_CONST_UNSPECIFIED
    #undef NVM_STOP_SEC_CONST_UNSPECIFIED
    #define BSW_STOP_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"

/* ROM buffers of NVRAM blocks */

#elif defined NVM_START_SEC_CONST_SAVED_RECOVERY_ZONE_8
    #undef NVM_START_SEC_CONST_SAVED_RECOVERY_ZONE_8
    #define BSW_START_SEC_CONST_SAVED_RECOVERY_ZONE_8
    #include "Bsw_MemMap.h"
#elif defined NVM_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_8
    #undef NVM_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_8
    #define BSW_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_8
    #include "Bsw_MemMap.h"
#elif defined NVM_START_SEC_CONST_SAVED_RECOVERY_ZONE_16
    #undef NVM_START_SEC_CONST_SAVED_RECOVERY_ZONE_16
    #define BSW_START_SEC_CONST_SAVED_RECOVERY_ZONE_16
    #include "Bsw_MemMap.h"
#elif defined NVM_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_16
    #undef NVM_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_16
    #define BSW_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_16
    #include "Bsw_MemMap.h"
#elif defined NVM_START_SEC_CONST_SAVED_RECOVERY_ZONE_32
    #undef NVM_START_SEC_CONST_SAVED_RECOVERY_ZONE_32
    #define BSW_START_SEC_CONST_SAVED_RECOVERY_ZONE_32
    #include "Bsw_MemMap.h"
#elif defined NVM_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_32
    #undef NVM_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_32
    #define BSW_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_32
    #include "Bsw_MemMap.h"
#elif defined NVM_START_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED
    #undef NVM_START_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED
    #define BSW_START_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED
    #include "Bsw_MemMap.h"
#elif defined NVM_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED
    #undef NVM_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED
    #define BSW_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED
    #include "Bsw_MemMap.h"

/*
 **********************************************************************************************************************
 * Code mapping
 **********************************************************************************************************************
*/

/* Code located in normal code section  (not defined by Autosar!)*/

#elif defined NVM_START_SEC_CODE
    #undef NVM_START_SEC_CODE
    #define  BSW_START_SEC_CODE
    #include "Bsw_MemMap.h"
#elif defined NVM_STOP_SEC_CODE
    #undef NVM_STOP_SEC_CODE
    #define  BSW_STOP_SEC_CODE
    #include "Bsw_MemMap.h"

/*********************************************************************************************************************/
#else
    #error "NvM_Cfg_MemMap.h: unknown MemMap define "
#endif

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.5.0.0_COMMON; 0     18.12.2014 AEA1FE
 *   AR40.5.0.0
 * 
 * AR40.4.1.0_COMMON; 0     21.10.2014 AEA1FE
 *   AR40.4.1.0
 * 
 * AR40.2.1.0_COMMON; 0     18.10.2013 FRNEUKAM
 *   
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:NvM_Cfg_MemMap$
 **********************************************************************************************************************
</BASDKey>*/

