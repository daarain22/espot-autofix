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
 * $Namespace_:\Comp\rba_OsShell$
 * $Class_____:H$
 * $Name______:rba_OsShell_MemMap$
 * $Variant___:AR40.8.0.0_COMMON$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/* rba_OsShell_MemMap.h for AUTOSAR Memory Mapping R4.0 Rev 3 */
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
/**/
#if defined RBA_OSSHELL_START_SEC_VAR_CLEARED_8
    #undef    RBA_OSSHELL_START_SEC_VAR_CLEARED_8
    #define BSW_START_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"
#elif defined RBA_OSSHELL_STOP_SEC_VAR_CLEARED_8
    #undef    RBA_OSSHELL_STOP_SEC_VAR_CLEARED_8
    #define BSW_STOP_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"

/* rba_OsShell variable : 16 bit size*/
#elif defined RBA_OSSHELL_START_SEC_VAR_CLEARED_16
    #undef    RBA_OSSHELL_START_SEC_VAR_CLEARED_16
    #define BSW_START_SEC_VAR_CLEARED_16
    #include "Bsw_MemMap.h"
#elif defined RBA_OSSHELL_STOP_SEC_VAR_CLEARED_16
    #undef    RBA_OSSHELL_STOP_SEC_VAR_CLEARED_16
    #define BSW_STOP_SEC_VAR_CLEARED_16
    #include "Bsw_MemMap.h"

 #elif defined RBA_OSSHELL_START_SEC_VAR_ERRCNTR_8
    #undef    RBA_OSSHELL_START_SEC_VAR_ERRCNTR_8
    #define BSW_START_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"
    #elif defined RBA_OSSHELL_STOP_SEC_VAR_ERRCNTR_8
    #undef    RBA_OSSHELL_STOP_SEC_VAR_ERRCNTR_8
    #define BSW_STOP_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"

/* rba_OsShell variable : NVM RAM var - 16 bit size */
#elif defined RBA_OSSHELL_START_SEC_NVMVAR_16
    #undef    RBA_OSSHELL_START_SEC_NVMVAR_16
    #define BSW_START_SEC_VAR_RESET_SAFE_16
    #include "Bsw_MemMap.h"
#elif defined RBA_OSSHELL_STOP_SEC_NVMVAR_16
    #undef    RBA_OSSHELL_STOP_SEC_NVMVAR_16
    #define BSW_STOP_SEC_VAR_RESET_SAFE_16
    #include "Bsw_MemMap.h"

/* rba_OsShell variable : NVM RAM var - UNSPECIFIED bit size */
#elif defined RBA_OSSHELL_START_SEC_NVMVAR_UNSPECIFIED
    #undef    RBA_OSSHELL_START_SEC_NVMVAR_UNSPECIFIED
    #define BSW_START_SEC_VAR_RESET_SAFE_UNSPECIFIED
    #include "Bsw_MemMap.h"
#elif defined RBA_OSSHELL_STOP_SEC_NVMVAR_UNSPECIFIED
    #undef    RBA_OSSHELL_STOP_SEC_NVMVAR_UNSPECIFIED
    #define BSW_STOP_SEC_VAR_RESET_SAFE_UNSPECIFIED
    #include "Bsw_MemMap.h"

/* rba_OsShell variable : 32 bit size*/
#elif defined RBA_OSSHELL_START_SEC_VAR_CLEARED_32
    #undef    RBA_OSSHELL_START_SEC_VAR_CLEARED_32
    #define BSW_START_SEC_VAR_CLEARED_32
    #include "Bsw_MemMap.h"
#elif defined RBA_OSSHELL_STOP_SEC_VAR_CLEARED_32
    #undef    RBA_OSSHELL_STOP_SEC_VAR_CLEARED_32
    #define BSW_STOP_SEC_VAR_CLEARED_32
    #include "Bsw_MemMap.h"

/* rba_OsShell Lock variable : 32 bit size, MUST be in RAM1 or RAM2 for ST Device 3+, moveable on other devices */
#elif defined RBA_OSSHELL_START_SEC_VAR_CLEARED_LOCK_32
    #undef    RBA_OSSHELL_START_SEC_VAR_CLEARED_LOCK_32
    #if (MCU_RB_MACHINE_TYPE == MCU_RB_ST_UC1_DEV3PLUS_C1)
        #define BSW_START_SEC_RAM1_CLEARED_32
    #else
        #define BSW_START_SEC_VAR_CLEARED_32
    #endif
    #include "Bsw_MemMap.h"
#elif defined RBA_OSSHELL_STOP_SEC_VAR_CLEARED_LOCK_32
    #undef    RBA_OSSHELL_STOP_SEC_VAR_CLEARED_LOCK_32
    #if (MCU_RB_MACHINE_TYPE == MCU_RB_ST_UC1_DEV3PLUS_C1)
        #define BSW_STOP_SEC_RAM1_CLEARED_32
    #else
        #define BSW_STOP_SEC_VAR_CLEARED_32
    #endif
    #include "Bsw_MemMap.h"

/* rba_OsShell variable : 16 bit size init*/
#elif defined RBA_OSSHELL_START_SEC_VAR_INIT_16
    #undef RBA_OSSHELL_START_SEC_VAR_INIT_16
    #define BSW_START_SEC_VAR_INIT_16
    #include "Bsw_MemMap.h"
#elif defined RBA_OSSHELL_STOP_SEC_VAR_INIT_16
    #undef RBA_OSSHELL_STOP_SEC_VAR_INIT_16
    #define BSW_STOP_SEC_VAR_INIT_16
    #include "Bsw_MemMap.h"

/* rba_OsShell variable : 32 bit size init*/
#elif defined RBA_OSSHELL_START_SEC_VAR_INIT_32
    #undef RBA_OSSHELL_START_SEC_VAR_INIT_32
    #define BSW_START_SEC_VAR_INIT_32
    #include "Bsw_MemMap.h"
#elif defined RBA_OSSHELL_STOP_SEC_VAR_INIT_32
    #undef RBA_OSSHELL_STOP_SEC_VAR_INIT_32
    #define BSW_STOP_SEC_VAR_INIT_32
    #include "Bsw_MemMap.h"

/* rba_OsShell variable : size unspecified*/
#elif defined RBA_OSSHELL_START_SEC_VAR_CLEARED_UNSPECIFIED
    #undef RBA_OSSHELL_START_SEC_VAR_CLEARED_UNSPECIFIED
    #define BSW_START_SEC_VAR_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
#elif defined RBA_OSSHELL_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #undef RBA_OSSHELL_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #define BSW_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"

/* rba_OsShell variable : boolean*/
#elif defined RBA_OSSHELL_START_SEC_CLEARED_BOOLEAN
    #undef    RBA_OSSHELL_START_SEC_CLEARED_BOOLEAN
    #define BSW_START_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"
#elif defined RBA_OSSHELL_STOP_SEC_CLEARED_BOOLEAN
    #undef    RBA_OSSHELL_STOP_SEC_CLEARED_BOOLEAN
    #define BSW_STOP_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"

#elif defined RBA_OSSHELL_START_SEC_INIT_BOOLEAN
    #undef    RBA_OSSHELL_START_SEC_INIT_BOOLEAN
    #define BSW_START_SEC_VAR_INIT_8
    #include "Bsw_MemMap.h"
#elif defined RBA_OSSHELL_STOP_SEC_INIT_BOOLEAN
    #undef    RBA_OSSHELL_STOP_SEC_INIT_BOOLEAN
    #define BSW_STOP_SEC_VAR_INIT_8
    #include "Bsw_MemMap.h"

/* rba_OsShell variable : enum*/
#elif defined RBA_OSSHELL_START_SEC_VAR_INIT_ENUM
    #undef    RBA_OSSHELL_START_SEC_VAR_INIT_ENUM
    #define BSW_START_SEC_VAR_INIT_UNSPECIFIED
    #include "Bsw_MemMap.h"
#elif defined RBA_OSSHELL_STOP_SEC_VAR_INIT_ENUM
    #undef    RBA_OSSHELL_STOP_SEC_VAR_INIT_ENUM
    #define BSW_STOP_SEC_VAR_INIT_UNSPECIFIED
    #include "Bsw_MemMap.h"

/* rba_OsShell constants 32*/
#elif defined RBA_OSSHELL_START_SEC_CONST_32
    #undef    RBA_OSSHELL_START_SEC_CONST_32
    #define BSW_START_SEC_CONST_32
    #include "Bsw_MemMap.h"
#elif defined RBA_OSSHELL_STOP_SEC_CONST_32
    #undef    RBA_OSSHELL_STOP_SEC_CONST_32
    #define BSW_STOP_SEC_CONST_32
    #include "Bsw_MemMap.h"

/* rba_OsShell constants 16*/
#elif defined RBA_OSSHELL_START_SEC_CONST_16
    #undef    RBA_OSSHELL_START_SEC_CONST_16
    #define BSW_START_SEC_CONST_16
    #include "Bsw_MemMap.h"
#elif defined RBA_OSSHELL_STOP_SEC_CONST_16
    #undef    RBA_OSSHELL_STOP_SEC_CONST_16
    #define BSW_STOP_SEC_CONST_16
    #include "Bsw_MemMap.h"

/* rba_OsShell const unspecified size*/
#elif defined RBA_OSSHELL_START_SEC_CONST_UNSPECIFIED
    #undef    RBA_OSSHELL_START_SEC_CONST_UNSPECIFIED
    #define BSW_START_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
#elif defined RBA_OSSHELL_STOP_SEC_CONST_UNSPECIFIED
    #undef    RBA_OSSHELL_STOP_SEC_CONST_UNSPECIFIED
    #define BSW_STOP_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"

/* rba_OsShell code section*/
#elif defined RBA_OSSHELL_START_SEC_CODE
    #undef    RBA_OSSHELL_START_SEC_CODE
    #define BSW_START_SEC_CODE
    #include "Bsw_MemMap.h"
#elif defined RBA_OSSHELL_STOP_SEC_CODE
    #undef    RBA_OSSHELL_STOP_SEC_CODE
    #define BSW_STOP_SEC_CODE
    #include "Bsw_MemMap.h"

/* rba_OsShell fast code section*/
#elif defined RBA_OSSHELL_START_SEC_CODE_FAST
    #undef    RBA_OSSHELL_START_SEC_CODE_FAST
    #define BSW_START_SEC_CODE_FAST
    #include "Bsw_MemMap.h"
#elif defined RBA_OSSHELL_STOP_SEC_CODE_FAST
    #undef    RBA_OSSHELL_STOP_SEC_CODE_FAST
    #define BSW_STOP_SEC_CODE_FAST
    #include "Bsw_MemMap.h"

#else
    #error "unknown MemMap define"
#endif

/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.8.0.0_COMMON; 0     30.12.2014 SEK6KOR
*   Configuration updated
* 
* AR40.7.2.0_COMMON; 0     09.10.2014 IE83ABT
*   git --> basd transfer
* 
* AR40.7.0.0_COMMON; 0     26.06.2014 ABB2ABT
*   reference MDG1 configuration for AR40.7.0.0
* 
* AR40.6.1.0; 3     20.02.2014 IE83ABT
*   Git -> Basd transfer
* 
* AR40.6.1.0; 2     17.02.2014 IE83ABT
*   comment Bsw_MemMap.h includes
* 
* AR40.6.1.0; 1     17.02.2014 HSR3KOR
*   OsShell Testcase updated - CSCRM00589137(Resources)
* 
* AR40.6.1.0; 0     10.02.2014 IE83ABT
*   Git -> BASD transfer
* 
* AR40.5.2.0; 0     28.10.2013 KLMEYER
*   
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name______:rba_OsShell_MemMap$
**********************************************************************************************************************
</BASDKey>*/
