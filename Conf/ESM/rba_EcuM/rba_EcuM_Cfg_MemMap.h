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
 * $Namespace_:\Comp\rba_EcuM$
 * $Class_____:H$
 * $Name______:rba_EcuM_Cfg_MemMap$
 * $Variant___:AR40.6.1.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/* MemMap.h for AUTOSAR Memory Mapping R4.0 Rev 3 */


/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against multiple inclusion intended */
#define MEMMAP_ERROR


#if defined RBA_ECUM_START_SEC_VAR_CLEARED_8
    /*  8 bit */
    #define BSW_START_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef RBA_ECUM_START_SEC_VAR_CLEARED_8
    #undef MEMMAP_ERROR
#elif defined RBA_ECUM_STOP_SEC_VAR_CLEARED_8
    #define BSW_STOP_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef RBA_ECUM_STOP_SEC_VAR_CLEARED_8
    #undef MEMMAP_ERROR

#elif defined RBA_ECUM_START_SEC_VAR_INIT_16
    /* 16 bit */
    #define BSW_START_SEC_VAR_INIT_16
    #include "Bsw_MemMap.h"
    #undef RBA_ECUM_START_SEC_VAR_INIT_16
    #undef MEMMAP_ERROR
#elif defined RBA_ECUM_STOP_SEC_VAR_INIT_16
    #define BSW_STOP_SEC_VAR_INIT_16
    #include "Bsw_MemMap.h"
    #undef RBA_ECUM_STOP_SEC_VAR_INIT_16
    #undef MEMMAP_ERROR



#elif defined RBA_ECUM_START_SEC_VAR_CLEARED_BOOLEAN
    #define BSW_START_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef RBA_ECUM_START_SEC_VAR_CLEARED_BOOLEAN
    #undef MEMMAP_ERROR
#elif defined RBA_ECUM_STOP_SEC_VAR_CLEARED_BOOLEAN
    #define BSW_STOP_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef RBA_ECUM_STOP_SEC_VAR_CLEARED_BOOLEAN
    #undef MEMMAP_ERROR



#elif defined RBA_ECUM_START_SEC_CONST_8
    /*  8 bit */
    #define BSW_START_SEC_CONST_8
    #include "Bsw_MemMap.h"
    #undef RBA_ECUM_START_SEC_CONST_8
    #undef MEMMAP_ERROR
#elif defined RBA_ECUM_STOP_SEC_CONST_8
    #define BSW_STOP_SEC_CONST_8
    #include "Bsw_MemMap.h"
    #undef RBA_ECUM_STOP_SEC_CONST_8
    #undef MEMMAP_ERROR


#elif defined RBA_ECUM_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
    #define BSW_START_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_ECUM_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined RBA_ECUM_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
    #define BSW_STOP_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_ECUM_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
    #undef MEMMAP_ERROR

#elif defined RBA_ECUM_START_SEC_CODE
    #define  BSW_START_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef RBA_ECUM_START_SEC_CODE
    #undef MEMMAP_ERROR
#elif defined RBA_ECUM_STOP_SEC_CODE
    #define  BSW_STOP_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef RBA_ECUM_STOP_SEC_CODE
    #undef MEMMAP_ERROR


#elif defined RBA_ECUM_START_SEC_CALLOUT_CODE
    #define BSW_START_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef RBA_ECUM_START_SEC_CALLOUT_CODE
    #undef MEMMAP_ERROR
#elif defined RBA_ECUM_STOP_SEC_CALLOUT_CODE
    #define BSW_STOP_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef RBA_ECUM_STOP_SEC_CALLOUT_CODE
    #undef MEMMAP_ERROR
#endif


#ifdef MEMMAP_ERROR
  #error "rba_EcuM_Cfg_MemMap.h, wrong #pragma command"
#endif


/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.6.1.0; 0     30.04.2015 JNA5COB
*   CSCRM00764579:Implementation of EcuMModuleID to PBVC environment
* 
* AR40.6.0.0; 0     22.12.2014 JNA5COB
*   CSCRM00726610:Improve ecuM Error Handling
* 
* AR40.4.0.0; 2     23.08.2013 JNA5COB
*   CSCRM00523739:review points updated
* 
* AR40.4.0.0; 1     20.08.2013 JNA5COB
*   CSCRM00523739:Review points updated
* 
* AR40.4.0.0; 0     08.08.2013 JNA5COB
*   Initial version
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name______:rba_EcuM_Cfg_MemMap$
**********************************************************************************************************************
</BASDKey>*/



