/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2013. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Deliveries\DGS_MDG1$
 * $Class_____:H$
 * $Name______:Cpl_MemMap$
 * $Variant___:15.03.00_COMMON$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/


/*
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/


/*
**********************************************************************************************************************
* Defines/Macros
**********************************************************************************************************************
*/

/* MemMap.h for AUTOSAR Memory Mapping R4.0 Rev 2 */

/*
**********************************************************************************************************************
The following section checks which of the preprocessor constants are defined for
the memory layout. Each .c file will do the following for each function 
definition:

1. define the CPL_START_SEC_<type> 
2. include this file 
3. define the function itself
4. define CPL_STOP_SEC_<type> after the function, 
5. include this file again.

There are two options for layout definitions in this file:

1. The standard Memmap concept using a central definition in another file. 
   Projects that do not use the CUBAS SW, In the case of a project using the 
   CUBAS SW, the BSW memmap header file will be available e.g.
       
        #if defined CPL_START_SEC_<section name>
            #define  BSW_START_SEC_<section name>
            #include "Bsw_MemMap.h"
            #undef CPL_START_SEC_<section name>

2. Alternatively, the definition can be made directly in CPL with a #pragma e.g.
    
        #elif defined (CPL_START_SEC_<section name>)
           #undef      CPL_START_SEC_<section name>
           #pragma section ".text.bsw" ax

There are many different section names possible. Only those currently used in the
CPL module are defined below.
**********************************************************************************************************************
*/

/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
#if defined CPL_START_SEC_CODE
    #define  BSW_START_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef CPL_START_SEC_CODE
    
#elif defined CPL_STOP_SEC_CODE
    #define  BSW_STOP_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef CPL_STOP_SEC_CODE

/* Constants allocating 32 bits */ 
#elif defined CPL_START_SEC_CONST_32
    #define BSW_START_SEC_CONST_32
    #include "Bsw_MemMap.h"
    #undef CPL_START_SEC_CONST_32

#elif defined CPL_STOP_SEC_CONST_32
    #define BSW_STOP_SEC_CONST_32
    #include "Bsw_MemMap.h"
    #undef CPL_STOP_SEC_CONST_32 

#else
    #error "No valid memmap constant defined before including Cpl_MemMap.h"
#endif 

/*
**********************************************************************************************************************
* Type definitions
**********************************************************************************************************************
*/


/*
**********************************************************************************************************************
* Variables
**********************************************************************************************************************
*/


/*
**********************************************************************************************************************
* Extern declarations
**********************************************************************************************************************
*/

/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40_JDP.6.0.0; 0     08.01.2015 BRH4ABT
*   Since names for the memory sections were changed
*   the MemMap file is updated.
* 
* AR40_JDP.3.1.0; 2     09.10.2013 WWA2ABT
*   Correction of Autosar reference
* 
* AR40_JDP.3.1.0; 1     06.10.2013 SW84FE
*   Unused memory sections are cleared from configuation example
* 
* AR40_JDP.3.1.0; 0     06.09.2013 BRH4ABT
*   MemMap for COMP: Cpl JDP
* 
* AR40.3.1.0; 0     06.09.2013 BRH4ABT
*   
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name______:Cpl_MemMap$
**********************************************************************************************************************
</BASDKey>*/
