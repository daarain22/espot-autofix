/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, 2014 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\rba_IoExtSmp480$
* $Class_____:H$
* $Name______:rba_IoExtSmp480_MemMap$
* $Variant___:AR40.5.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

/* MemMap.h for AUTOSAR Memory Mapping R4.0 Rev 3 */

/*------------------------------------------------------------------------------------------------------------------*/
/* RBA_IOEXTSMP480 post-build configuration data structures */
#if defined (RBA_IOEXTSMP480_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED)
/* MISRA RULE 19.15 VIOLATION: MemMap header concept will not work with protection against multiple inclusion */
/* Define here the START section where this module specific section should be mapped to */
    #define BSW_START_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef     RBA_IOEXTSMP480_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#elif defined (RBA_IOEXTSMP480_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED)
/* Define here the STOP section where this module specific section should be mapped to */
    #define BSW_STOP_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef     RBA_IOEXTSMP480_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED

 /* RBA_IOEXTSMP480 RAM structures, that are under special observation of monitoring (shall be cleared on reset) */
#elif defined (RBA_IOEXTSMP480_START_SEC_PBS_CLEARED_UNSPECIFIED)
/* Define here the START section where this module specific section should be mapped to */
    #define BSW_START_SEC_VAR_PBS_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef     RBA_IOEXTSMP480_START_SEC_PBS_CLEARED_UNSPECIFIED
#elif (defined RBA_IOEXTSMP480_STOP_SEC_PBS_CLEARED_UNSPECIFIED)
/* Define here the STOP section where this module specific section should be mapped to */
    #define BSW_STOP_SEC_VAR_PBS_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef     RBA_IOEXTSMP480_STOP_SEC_PBS_CLEARED_UNSPECIFIED

/*------------------------------------------------------------------------------------------------------------------*/
/* RBA_IOEXTSMP480 RAM structures that shall be cleared on reset */
#elif defined (RBA_IOEXTSMP480_START_SEC_VAR_CLEARED_UNSPECIFIED)
/* Define here the START section where this module specific section should be mapped to */
/* NOTE: Section RAM0 is mainly for the access of scheduled functions          */
/*       Section RAM1 is mainly for the access of ASW called service functions */
    #define BSW_START_SEC_VAR_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef     RBA_IOEXTSMP480_START_SEC_VAR_CLEARED_UNSPECIFIED
#elif defined (RBA_IOEXTSMP480_STOP_SEC_VAR_CLEARED_UNSPECIFIED)
/* Define here the STOP section where this module specific section should be mapped to */
/* NOTE: Section RAM0 is mainly for the access of scheduled functions          */
/*       Section RAM1 is mainly for the access of ASW called service functions */
    #define BSW_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef     RBA_IOEXTSMP480_STOP_SEC_VAR_CLEARED_UNSPECIFIED

/*------------------------------------------------------------------------------------------------------------------*/
/* RBA_IOEXTSMP480 constant structures */
#elif defined (RBA_IOEXTSMP480_START_SEC_CONST_UNSPECIFIED)
/* Define here the START section where this module specific section should be mapped to */
    #define BSW_START_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef     RBA_IOEXTSMP480_START_SEC_CONST_UNSPECIFIED
#elif defined (RBA_IOEXTSMP480_STOP_SEC_CONST_UNSPECIFIED)
/* Define here the STOP section where this module specific section should be mapped to */
    #define BSW_STOP_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef     RBA_IOEXTSMP480_STOP_SEC_CONST_UNSPECIFIED

/*------------------------------------------------------------------------------------------------------------------*/
/* RBA_IOEXTSMP480 code */
#elif defined (RBA_IOEXTSMP480_START_SEC_CODE)
/* Define here the START section where this module specific section should be mapped to */
    #define BSW_START_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef     RBA_IOEXTSMP480_START_SEC_CODE
#elif defined (RBA_IOEXTSMP480_STOP_SEC_CODE)
/* Define here the STOP section where this module specific section should be mapped to */
    #define BSW_STOP_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef     RBA_IOEXTSMP480_STOP_SEC_CODE

/*------------------------------------------------------------------------------------------------------------------*/
#else
  #error "rba_IoExtSmp480_MemMap.h: No valid section define found."
#endif

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.5.0.0; 0     07.01.2015 MZW2FE
 *   MemMap.h adapted for supporting generated redirections in linker command 
 *   file
 * 
 * AR40.3.1.0; 0     29.04.2014 MZW2FE
 *   update mem-map due to implemented request
 * 
 * AR40.2.1.0; 0     30.10.2013 MZW2FE
 *   implementation of request CSCRM00560128: Provide a MemMap header
 * 
 * AR40.1.1.0; 0     28.02.2013 ABV2SI
 *   BASD Transfer 02 2013
 * 
 * AR40.0.5.0; 0     30.11.2012 UNS2SI
 *   GIT-BASD Transfer E11/12
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:rba_IoExtSmp480_MemMap$
 **********************************************************************************************************************
</BASDKey>*/

