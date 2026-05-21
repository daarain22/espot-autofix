/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, 2015 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\Fls$
 * $Class_____:H$
 * $Name______:Fls_MemMap$
 * $Variant___:AR40.5.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/


/* Fls_MemMap.h for AUTOSAR Memory Mapping R4.0 Rev 3 */

/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */


/*
 **********************************************************************************************************************
 * Variables mapping
 **********************************************************************************************************************
*/
/* Variables that are cleared to zero after every reset */



/*
 **********************************************************************************************************************
 * Constants mapping
 **********************************************************************************************************************
*/
/* Global or static Constants */

/* Fls Const (ROM): unspecified size */
#if defined FLS_START_SEC_CONST_UNSPECIFIED
    #undef FLS_START_SEC_CONST_UNSPECIFIED
    #define BSW_START_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
#elif defined FLS_STOP_SEC_CONST_UNSPECIFIED
    #undef FLS_STOP_SEC_CONST_UNSPECIFIED
    #define BSW_STOP_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"



/*
 **********************************************************************************************************************
 * Code mapping
 **********************************************************************************************************************
*/
/* Code located in normal code section (not defined by Autosar!) */



/*********************************************************************************************************************/
#else
    #error "Fls_MemMap.h: Unknown MemMap #define"
#endif


/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.5.0.0; 0     22.01.2015 SLD2LE
 *   
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:Fls_MemMap$
 **********************************************************************************************************************
</BASDKey>*/
