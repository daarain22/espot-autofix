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
 * $Namespace_:\Comp\Fee$
 * $Class_____:H$
 * $Name______:Fee_MemMap$
 * $Variant___:AR40.5.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/


/* Fee_MemMap.h for AUTOSAR Memory Mapping R4.0 Rev 3 */

/*
 **********************************************************************************************************************
 * Variables mapping
 **********************************************************************************************************************
*/


/*
 **********************************************************************************************************************
 * Code mapping
 **********************************************************************************************************************
*/

/* Code located in normal code section  (not defined by Autosar!)*/

#if defined FEE_START_SEC_CODE
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
    #undef FEE_START_SEC_CODE
    #define  BSW_START_SEC_DEFAULT_CODE
    #include "Bsw_MemMap.h"
#elif defined FEE_STOP_SEC_CODE
    #undef FEE_STOP_SEC_CODE
    #define  BSW_STOP_SEC_DEFAULT_CODE
    #include "Bsw_MemMap.h"



/*********************************************************************************************************************/
#else
    #error "Fee_MemMap.h: unknown MemMap define "
#endif

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.5.0.0; 0     22.01.2015 MZT2FE
 *   Release AR40.5.0.0
 * 
 * AR40.3.0.0; 0     19.12.2013 LE79BA
 *   
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:Fee_MemMap$
 **********************************************************************************************************************
</BASDKey>*/

