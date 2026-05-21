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
 * $Namespace_:\Comp\rba_Reset$
 * $Class_____:H$
 * $Name______:rba_Reset_MemMap$
 * $Variant___:AR40.4.0.0.$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/* <component>_MemMap.h for AUTOSAR Memory Mapping R4.0 Rev 3 */
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
/**/
#ifndef RBA_RESET_ENABLE_MEMMAP
#   define RBA_RESET_ENABLE_MEMMAP     STD_OFF
#endif
/**/
#if defined RBA_RESET_START_SEC_VAR_CLEARED_32
#   undef    RBA_RESET_START_SEC_VAR_CLEARED_32
#   if (RBA_RESET_ENABLE_MEMMAP == STD_ON)
#   define BSW_START_SEC_VAR_CLEARED_32
#   include "Bsw_MemMap.h"
#   endif
#elif defined RBA_RESET_STOP_SEC_VAR_CLEARED_32
#   undef    RBA_RESET_STOP_SEC_VAR_CLEARED_32
#   if (RBA_RESET_ENABLE_MEMMAP == STD_ON)
#   define BSW_STOP_SEC_VAR_CLEARED_32
#   include "Bsw_MemMap.h"
#   endif
#elif defined RBA_RESET_START_SEC_CONST_UNSPECIFIED
    #undef    RBA_RESET_START_SEC_CONST_UNSPECIFIED
#   if (RBA_RESET_ENABLE_MEMMAP == STD_ON)
    #define BSW_START_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
#   endif
#elif defined RBA_RESET_STOP_SEC_CONST_UNSPECIFIED
    #undef    RBA_RESET_STOP_SEC_CONST_UNSPECIFIED
#   if (RBA_RESET_ENABLE_MEMMAP == STD_ON)
    #define BSW_STOP_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
#   endif
#elif defined RBA_RESET_START_SEC_DEFAULT_CODE
    #undef    RBA_RESET_START_SEC_DEFAULT_CODE
#   if (RBA_RESET_ENABLE_MEMMAP == STD_ON)
    #define  BSW_START_SEC_CODE
    #include "Bsw_MemMap.h"
#   endif
#elif defined RBA_RESET_STOP_SEC_DEFAULT_CODE
    #undef    RBA_RESET_STOP_SEC_DEFAULT_CODE
#   if (RBA_RESET_ENABLE_MEMMAP == STD_ON)
    #define  BSW_STOP_SEC_CODE
    #include "Bsw_MemMap.h"
#   endif
#else
    #error "unknown MemMap define"
#endif

/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.4.0.0.; 0     19.01.2015 WIP2FE
*   
* 
* AR40.1.1.0; 0     29.10.2013 WIP2FE
*   
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name______:rba_Reset_MemMap$
**********************************************************************************************************************
</BASDKey>*/
