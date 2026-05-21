/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, 2011 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Deliveries\DGS_MDG1$
* $Class_____:H$
* $Name______:rba_MultiStackTrace_MemMap$
* $Variant___:AR40.8.0.0_COMMON$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

/* MISRA RULE 19.15 VIOLATION: MemMap file must be included multiple times */
#define RBA_MULTISTACKTRACE_MEMMAP_ERROR 


#if defined RBA_MULTISTACKTRACE_START_SEC_VAR_CLEARED
	#define BSW_START_SEC_VAR_CLEARED_UNSPECIFIED
	#include "Bsw_MemMap.h"
    #undef RBA_MULTISTACKTRACE_START_SEC_VAR_CLEARED
    #undef RBA_MULTISTACKTRACE_MEMMAP_ERROR
#elif defined RBA_MULTISTACKTRACE_STOP_SEC_VAR_CLEARED
	#define BSW_STOP_SEC_VAR_CLEARED_UNSPECIFIED
	#include "Bsw_MemMap.h"
    #undef RBA_MULTISTACKTRACE_STOP_SEC_VAR_CLEARED
    #undef RBA_MULTISTACKTRACE_MEMMAP_ERROR


#elif defined RBA_MULTISTACKTRACE_START_SEC_CONST
	#define BSW_START_SEC_CONST_UNSPECIFIED
	#include "Bsw_MemMap.h"
    #undef RBA_MULTISTACKTRACE_START_SEC_CONST
    #undef RBA_MULTISTACKTRACE_MEMMAP_ERROR
#elif defined RBA_MULTISTACKTRACE_STOP_SEC_CONST
	#define BSW_STOP_SEC_CONST_UNSPECIFIED
	#include "Bsw_MemMap.h"
    #undef RBA_MULTISTACKTRACE_STOP_SEC_CONST
    #undef RBA_MULTISTACKTRACE_MEMMAP_ERROR


#elif defined RBA_MULTISTACKTRACE_START_SEC_CODE
	#define BSW_START_SEC_CODE
	#include "Bsw_MemMap.h"
    #undef RBA_MULTISTACKTRACE_START_SEC_CODE
    #undef RBA_MULTISTACKTRACE_MEMMAP_ERROR
#elif defined RBA_MULTISTACKTRACE_STOP_SEC_CODE
	#define BSW_STOP_SEC_CODE
	#include "Bsw_MemMap.h"
    #undef RBA_MULTISTACKTRACE_STOP_SEC_CODE
    #undef RBA_MULTISTACKTRACE_MEMMAP_ERROR


#elif defined RBA_MULTISTACKTRACE_MEMMAP_ERROR 
  #error "rba_MultiStackTrace_MemMap.h, wrong #pragma command"
#endif 


/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.8.0.0_COMMON; 0     16.01.2015 IE83ABT
*   updated memmap file
* 
* AR40.5.2.0; 0     29.10.2013 IE83ABT
*   update for DGS delivery ar40.5.2.0
* 
* AR40.4.4.0_COMMON; 0     13.06.2013 IE83ABT
*   Introduced configuration for MemMap concept
* 
* $
**********************************************************************************************************************
</BASDKey>*/
