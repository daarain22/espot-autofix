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
 * $Namespace_:\Misc\rba_WdgDeadline$
 * $Class_____:H$
 * $Name______:rba_WdgDeadline_MemMap$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/


/* MemMap.h for AUTOSAR Memory Mapping R4.0 Rev 3 */

/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against multiple inclusion intended */
/*
**********************************************************************************************************************
* Defines/Macros
**********************************************************************************************************************
*/
#define MEMMAP_ERROR

#if defined RBA_WDGDEADLINE_START_SEC_CONFIG_DATA_UNSPECIFIED
    /* Unspecified size */
    #define BSW_START_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_WDGDEADLINE_START_SEC_CONFIG_DATA_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined RBA_WDGDEADLINE_STOP_SEC_CONFIG_DATA_UNSPECIFIED
    #define BSW_STOP_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_WDGDEADLINE_STOP_SEC_CONFIG_DATA_UNSPECIFIED
    #undef MEMMAP_ERROR

#elif defined RBA_WDGDEADLINE_START_SEC_CONFIG_DATA_FAST_UNSPECIFIED
    /* Unspecified size */
    #define BSW_START_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_WDGDEADLINE_START_SEC_CONFIG_DATA_FAST_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined RBA_WDGDEADLINE_STOP_SEC_CONFIG_DATA_FAST_UNSPECIFIED
    #define BSW_STOP_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_WDGDEADLINE_STOP_SEC_CONFIG_DATA_FAST_UNSPECIFIED
    #undef MEMMAP_ERROR

#elif defined RBA_WDGDEADLINE_START_SEC_CODE
    #define  BSW_START_SEC_CODE
	#include "Bsw_MemMap.h"
    #undef RBA_WDGDEADLINE_START_SEC_CODE
    #undef MEMMAP_ERROR
#elif defined RBA_WDGDEADLINE_STOP_SEC_CODE
    #define  BSW_STOP_SEC_CODE
	#include "Bsw_MemMap.h"
    #undef RBA_WDGDEADLINE_STOP_SEC_CODE
    #undef MEMMAP_ERROR

#elif defined RBA_WDGDEADLINE_START_SEC_CODE_SLOW
    #define  BSW_START_SEC_CODE
	#include "Bsw_MemMap.h"
    #undef RBA_WDGDEADLINE_START_SEC_CODE_SLOW
    #undef MEMMAP_ERROR
#elif defined RBA_WDGDEADLINE_STOP_SEC_CODE_SLOW
    #define  BSW_STOP_SEC_CODE
	#include "Bsw_MemMap.h"
    #undef RBA_WDGDEADLINE_STOP_SEC_CODE_SLOW
    #undef MEMMAP_ERROR

/* The below example piece of code has to be copied and modified accordingly based on the number of
   application cores configured in rba_WdgDeadline.

  Value of x : 1, 2, 3,4, 5 ...... based on number of application cores configured */

/*
#elif defined RBA_WDGDEADLINE_START_SEC_APPLICATIONx_CODE
    #define  rba_WdgDeadline_Applicationx_START_SEC_CODE
    #include "rba_WdgDeadline_Applicationx_MemMap.h"
    #undef RBA_WDGDEADLINE_START_SEC_APPLICATIONx_CODE
    #undef MEMMAP_ERROR
#elif defined RBA_WDGDEADLINE_STOP_SEC_APPLICATIONx_CODE
    #define  rba_WdgDeadline_Applicationx_STOP_SEC_CODE
    #include "rba_WdgDeadline_Applicationx_MemMap.h"
    #undef RBA_WDGDEADLINE_STOP_SEC_APPLICATIONx_CODE
    #undef MEMMAP_ERROR
*/
/* Below is the example when two application cores are configured, but not mandatory */

#elif defined RBA_WDGDEADLINE_START_SEC_APPLICATION1_CODE
    #define  rba_WdgDeadline_Application1_START_SEC_CODE
	#include "rba_WdgDeadline_Application1_MemMap.h"
    #undef RBA_WDGDEADLINE_START_SEC_APPLICATION1_CODE
    #undef MEMMAP_ERROR
#elif defined RBA_WDGDEADLINE_STOP_SEC_APPLICATION1_CODE
    #define  rba_WdgDeadline_Application1_STOP_SEC_CODE
	#include "rba_WdgDeadline_Application1_MemMap.h"
    #undef RBA_WDGDEADLINE_STOP_SEC_APPLICATION1_CODE
    #undef MEMMAP_ERROR

#elif defined RBA_WDGDEADLINE_START_SEC_APPLICATION2_CODE
    #define  rba_WdgDeadline_Application2_START_SEC_CODE
	#include "rba_WdgDeadline_Application2_MemMap.h"
    #undef RBA_WDGDEADLINE_START_SEC_APPLICATION2_CODE
    #undef MEMMAP_ERROR
#elif defined RBA_WDGDEADLINE_STOP_SEC_APPLICATION2_CODE
    #define  rba_WdgDeadline_Application2_STOP_SEC_CODE
	#include "rba_WdgDeadline_Application2_MemMap.h"
    #undef RBA_WDGDEADLINE_STOP_SEC_APPLICATION2_CODE
    #undef MEMMAP_ERROR


#elif defined MEMMAP_ERROR
    #error "rba_WdgDeadline_MemMap.h, wrong #pragma command"
#endif

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.6.0.0; 0     20.01.2015 MAL6KOR
 *   CSCRM00725008: Updated for E1/2015 release
 * 
 * AR40.5.0.0; 0     02.07.2014 MAL6KOR
 *   CSCRM00677142 : Check and correct BASD header's in C and H file for WdgS
 * 
 * AR40.4.0.0; 2     11.10.2013 MAL6KOR
 *   To remove MISRA warnings
 * 
 * AR40.4.0.0; 1     08.10.2013 MAL6KOR
 *   MemMap Review Changes done
 * 
 * AR40.4.0.0; 0     01.10.2013 MAL6KOR
 *   
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:rba_WdgDeadline_MemMap$
 **********************************************************************************************************************
</BASDKey>*/
