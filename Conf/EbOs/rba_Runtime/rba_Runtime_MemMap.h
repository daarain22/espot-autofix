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
 * $Namespace_:\Deliveries\DGS_MDG1$
 * $Class_____:H$
 * $Name______:rba_Runtime_MemMap$
 * $Variant___:AR40.9.0.0_COMMON$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

#if defined (START_WITH_IF)

/* rba_Runtime code section*/

/* Default code */
/* MR12 RULE 4.10 VIOLATION: Memmap file must be included multiple times */
#elif defined(RBA_RUNTIME_START_SEC_CODE)
    #undef RBA_RUNTIME_START_SEC_CODE
    #define BSW_START_SEC_CODE
    #include "Bsw_MemMap.h"
#elif defined(RBA_RUNTIME_STOP_SEC_CODE)
    #undef RBA_RUNTIME_STOP_SEC_CODE
    #define BSW_STOP_SEC_CODE
    #include "Bsw_MemMap.h"

/* Slow code, mostly initialization */
#elif defined(RBA_RUNTIME_START_SEC_CODE_SLOW)
    #undef RBA_RUNTIME_START_SEC_CODE_SLOW
    #define BSW_START_SEC_CODE
    #include "Bsw_MemMap.h"
#elif defined(RBA_RUNTIME_STOP_SEC_CODE_SLOW)
    #undef RBA_RUNTIME_STOP_SEC_CODE_SLOW
    #define BSW_STOP_SEC_CODE
    #include "Bsw_MemMap.h"

/* Fast code, called more often than 20ms */
#elif defined(RBA_RUNTIME_START_SEC_CODE_FAST)
    #undef RBA_RUNTIME_START_SEC_CODE_FAST
    #define BSW_START_SEC_CODE
    #include "Bsw_MemMap.h"
#elif defined(RBA_RUNTIME_STOP_SEC_CODE_FAST)
    #undef RBA_RUNTIME_STOP_SEC_CODE_FAST
    #define BSW_STOP_SEC_CODE
    #include "Bsw_MemMap.h"

/* Fast code with constant runtime behaviour */
#elif defined(RBA_RUNTIME_START_SEC_CODE_RAM)
    #undef    RBA_RUNTIME_START_SEC_CODE_RAM
    #define BSW_START_SEC_CODE
//    #define BSW_START_SEC_CODE_FAST
    #include "Bsw_MemMap.h"
#elif defined(RBA_RUNTIME_STOP_SEC_CODE_RAM)
    #undef    RBA_RUNTIME_STOP_SEC_CODE_RAM
    #define BSW_STOP_SEC_CODE
//    #define BSW_STOP_SEC_CODE_FAST
    #include "Bsw_MemMap.h"

/* Fast code with constant runtime behaviour for debugging/calibration (only used for test function) */
#elif defined(RBA_RUNTIME_START_SEC_CODE_RAM_DEBUG)
    #undef    RBA_RUNTIME_START_SEC_CODE_RAM_DEBUG
    #define BSW_START_SEC_CODE_FAST
    #include "Bsw_MemMap.h"
#elif defined(RBA_RUNTIME_STOP_SEC_CODE_RAM_DEBUG)
    #undef    RBA_RUNTIME_STOP_SEC_CODE_RAM_DEBUG
    #define BSW_STOP_SEC_CODE_FAST
    #include "Bsw_MemMap.h"

/* Callout code */
#elif defined(RBA_RUNTIME_START_SEC_CALLOUT_CODE)
    #undef RBA_RUNTIME_START_SEC_CALLOUT_CODE
    #define BSW_START_SEC_CODE
    #include "Bsw_MemMap.h"
#elif defined(RBA_RUNTIME_STOP_SEC_CALLOUT_CODE)
    #undef RBA_RUNTIME_STOP_SEC_CALLOUT_CODE
    #define BSW_STOP_SEC_CODE
    #include "Bsw_MemMap.h"

/**********************************************************************************************************************/
/* Variables which must be initialized with 0 */
#elif defined(RBA_RUNTIME_START_SEC_VAR_CLEARED)
    #undef RBA_RUNTIME_START_SEC_VAR_CLEARED
    #define BSW_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
#elif defined(RBA_RUNTIME_STOP_SEC_VAR_CLEARED)
    #undef RBA_RUNTIME_STOP_SEC_VAR_CLEARED
    #define BSW_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"

/* Variables that need no initialization */
#elif defined(RBA_RUNTIME_START_SEC_VAR_NO_INIT)
    #undef RBA_RUNTIME_START_SEC_VAR_NO_INIT
    #define BSW_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
#elif defined(RBA_RUNTIME_STOP_SEC_VAR_NO_INIT)
    #undef RBA_RUNTIME_STOP_SEC_VAR_NO_INIT
    #define BSW_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"

/* Constants */
#elif defined (RBA_RUNTIME_START_SEC_CONST)
    #undef RBA_RUNTIME_START_SEC_CONST
    #define BSW_START_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
#elif defined (RBA_RUNTIME_STOP_SEC_CONST)
    #undef RBA_RUNTIME_STOP_SEC_CONST
    #define BSW_STOP_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"

#else
    #error "rba_Runtime: unknown section in memmap include!"
#endif



/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.9.0.0_COMMON; 0     09.06.2015 ABB2ABT
*   git <-> BASD transfer
* 
* AR40.8.0.0_COMMON; 0     30.12.2014 SEK6KOR
*   Configuration updated
* 
* AR40.7.2.0_COMMON; 0     09.10.2014 IE83ABT
*   git -> basd transfer
* 
* AR40.6.2.0_COMMON; 0     05.05.2014 IE83ABT
*   Git -> BASD transfer
* 
* AR40.6.0.0_COMMON; 0     20.02.2014 IE83ABT
*   Git -> BASD transfer
* 
* AR40.5.2.0; 0     29.10.2013 IE83ABT
*   update for DGS delivery ar40.5.2.0
* 
* AR40.4.4.0_COMMON; 1     13.06.2013 IE83ABT
*   Changes after review.
*   Split of configuration for devices.
* 
* AR40.4.4.0_COMMON; 0     16.05.2013 IE83ABT
*   Provided CLF
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name______:rba_Runtime_MemMap$
**********************************************************************************************************************
</BASDKey>*/

