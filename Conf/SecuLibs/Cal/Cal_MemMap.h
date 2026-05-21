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
* $Name______:Cal_MemMap$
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

/* MemMap.h for AUTOSAR Memory Mapping R4.0 Rev 3 */

/*
**********************************************************************************************************************
The following section checks which of the preprocessor constants are defined for
the memory layout. Each .c file will do the following for each function
definition:

1. define the CAL_START_SEC_<type>
2. include this file
3. define the function itself
4. define CAL_STOP_SEC_<type> after the function,
5. include this file again.

There are two options for layout definitions in this file:

1. The standard Memmap concept using a central definition in another file.
   Projects that do not use the CUBAS SW, In the case of a project using the
   CUBAS SW, the BSW memmap header file will be available e.g.

        #if defined CAL_START_SEC_<section name>
            #define  BSW_START_SEC_<section name>
            #include "Bsw_MemMap.h"
            #undef CAL_START_SEC_<section name>

2. Alternatively, the definition can be made directly in Cal with a #pragma e.g.

        #elif defined (CAL_START_SEC_<section name>)
           #undef      CAL_START_SEC_<section name>
           #pragma section ".text.bsw" ax

There are many different section names possible. Only those currently used in the
Cal module are defined below.
**********************************************************************************************************************
*/

/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
#if defined CAL_START_SEC_CODE
    #define  BSW_START_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef CAL_START_SEC_CODE
#elif defined CAL_STOP_SEC_CODE
    #define  BSW_STOP_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef CAL_STOP_SEC_CODE

#else
    #error "No valid memmap constant defined before including Cal_MemMap.h"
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
 * AR40_JDP.6.0.0; 0     15.12.2014 BRH4ABT
 *   Add of additional MemMap location for TestCd.
 *   Remove of specific mapping for TestCd.
 * 
 * AR40_JDP.4.0.0; 0     06.12.2013 BRH4ABT
 *   CSCRM00482668: Development of Cal Interfaces for MAC inclusive Testing
 * 
 * AR40_JDP.3.1.0; 2     11.10.2013 WWA2ABT
 *   Final transfer of corrections for review findings from git to BASD
 * 
 * AR40_JDP.3.1.0; 1     23.09.2013 WWA2ABT
 *   Additional comments, examples and definition for the memlay concept
 * 
 * AR40_JDP.3.1.0; 0     05.09.2013 BRH4ABT
 *   MemMap for COMP: Cal JDP
 * 
 * AR40.3.1.0; 0     05.09.2013 BRH4ABT
 *   
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:Cal_MemMap$
 **********************************************************************************************************************
</BASDKey>*/
