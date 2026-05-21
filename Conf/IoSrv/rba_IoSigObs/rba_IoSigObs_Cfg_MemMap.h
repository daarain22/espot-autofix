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
* $Namespace_:\Comp\rba_IoSigObs$
* $Class_____:H$
* $Name______:rba_IoSigObs_Cfg_MemMap$
* $Variant___:AR40.6.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

/* MemMap.h for AUTOSAR Memory Mapping R4.0 Rev 3 */

/*------------------------------------------------------------------------------------------------------------------*/
/* RBA_IOSIGOBS pre-compile configuration data structures */
#if defined (RBA_IOSIGOBS_START_SEC_CONFIG_DATA_UNSPECIFIED)
/* MISRA RULE 19.15 VIOLATION: MemMap header concept will not work with protection against multiple inclusion */
    #define BSW_START_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_IOSIGOBS_START_SEC_CONFIG_DATA_UNSPECIFIED
#elif defined (RBA_IOSIGOBS_STOP_SEC_CONFIG_DATA_UNSPECIFIED)
    #define BSW_STOP_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_IOSIGOBS_STOP_SEC_CONFIG_DATA_UNSPECIFIED

/*------------------------------------------------------------------------------------------------------------------*/
/* RBA_IOSIGOBS post-build configuration data structures */
#elif defined (RBA_IOSIGOBS_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED)
    #define BSW_START_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_IOSIGOBS_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#elif defined (RBA_IOSIGOBS_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED)
    #define BSW_STOP_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_IOSIGOBS_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED

/*------------------------------------------------------------------------------------------------------------------*/
/* RBA_IOSIGOBS RAM structures that under special observation of the monitoring and shall be cleared on reset */
#elif defined (RBA_IOSIGOBS_START_SEC_PBS_CLEARED_UNSPECIFIED)
    #define BSW_START_SEC_VAR_PBS_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef      RBA_IOSIGOBS_START_SEC_PBS_CLEARED_UNSPECIFIED
#elif defined (RBA_IOSIGOBS_STOP_SEC_PBS_CLEARED_UNSPECIFIED)
    #define BSW_STOP_SEC_VAR_PBS_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef      RBA_IOSIGOBS_STOP_SEC_PBS_CLEARED_UNSPECIFIED

/*------------------------------------------------------------------------------------------------------------------*/
/* RBA_IOSIGOBS Code */
#elif defined (RBA_IOSIGOBS_START_SEC_CODE)
    #define BSW_START_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef      RBA_IOSIGOBS_START_SEC_CODE
#elif defined (RBA_IOSIGOBS_STOP_SEC_CODE)
    #define BSW_STOP_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef      RBA_IOSIGOBS_STOP_SEC_CODE

/*------------------------------------------------------------------------------------------------------------------*/
#else
  #error "rba_IoSigOBS_MemMap.h: No valid section define found."
#endif

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.6.0.0; 0     07.01.2015 MZW2FE
 *   MemMap.h adapted for supporting generated redirections in linker command 
 *   file
 * 
 * AR40.4.1.0; 0     29.04.2014 MZW2FE
 *   
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:rba_IoSigObs_Cfg_MemMap$
 **********************************************************************************************************************
</BASDKey>*/

