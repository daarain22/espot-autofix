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
* $Namespace_:\Development\Dev_MVC_B$
* $Class_____:H$
* $Name______:rba_Can_MemMap$
* $Variant___:14.12.00_IFX_COMMON$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

/*####################################################################################################################
######################################################################################################################

NOTE:
* Integrator has to map each memmap defines to the required memory section as per project requirement.
* Memory mapping sections provided under comments in this template file is for example configuration.

######################################################################################################################
######################################################################################################################
*/

/* MISRA RULE 19.15 VIOLATION: Memmap file must be included multiple times */
#define MEMMAP_ERROR

/* ============================   BSW   ============================ */

/* Used for global or static variables that are cleared to zero after every reset */
#if defined RBA_CAN_START_SEC_SMALL_RAM0_CLEARED_32
    #define BSW_START_SEC_SMALL_RAM0_CLEARED_32
    #include "Bsw_MemMap.h"
    #undef RBA_CAN_START_SEC_SMALL_RAM0_CLEARED_32
    #undef MEMMAP_ERROR
#elif defined RBA_CAN_STOP_SEC_SMALL_RAM0_CLEARED_32
    #define BSW_STOP_SEC_SMALL_RAM0_CLEARED_32
    #include "Bsw_MemMap.h"
    #undef RBA_CAN_STOP_SEC_SMALL_RAM0_CLEARED_32
    #undef MEMMAP_ERROR

#elif defined RBA_CAN_START_SEC_DEFAULT_RAM0_CLEARED_32
    #define BSW_START_SEC_DEFAULT_RAM0_CLEARED_32
    #include "Bsw_MemMap.h"
    #undef RBA_CAN_START_SEC_DEFAULT_RAM0_CLEARED_32
    #undef MEMMAP_ERROR
#elif defined RBA_CAN_STOP_SEC_DEFAULT_RAM0_CLEARED_32
    #define BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_32
    #include "Bsw_MemMap.h"
    #undef RBA_CAN_STOP_SEC_DEFAULT_RAM0_CLEARED_32
    #undef MEMMAP_ERROR

#elif defined RBA_CAN_START_SEC_SMALL_RAM0_CLEARED_8
    #define BSW_START_SEC_SMALL_RAM0_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef RBA_CAN_START_SEC_SMALL_RAM0_CLEARED_8
    #undef MEMMAP_ERROR
#elif defined RBA_CAN_STOP_SEC_SMALL_RAM0_CLEARED_8
    #define BSW_STOP_SEC_SMALL_RAM0_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef RBA_CAN_STOP_SEC_SMALL_RAM0_CLEARED_8
    #undef MEMMAP_ERROR

#elif defined RBA_CAN_START_SEC_DEFAULT_RAM0_CLEARED_8
    #define BSW_START_SEC_DEFAULT_RAM0_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef RBA_CAN_START_SEC_DEFAULT_RAM0_CLEARED_8
    #undef MEMMAP_ERROR
#elif defined RBA_CAN_STOP_SEC_DEFAULT_RAM0_CLEARED_8
    #define BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef RBA_CAN_STOP_SEC_DEFAULT_RAM0_CLEARED_8
    #undef MEMMAP_ERROR

#elif defined RBA_CAN_START_SEC_SMALL_RAM0_CLEARED_UNSPECIFIED
    #define BSW_START_SEC_SMALL_RAM0_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_CAN_START_SEC_SMALL_RAM0_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined RBA_CAN_STOP_SEC_SMALL_RAM0_CLEARED_UNSPECIFIED
    #define BSW_STOP_SEC_SMALL_RAM0_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_CAN_STOP_SEC_SMALL_RAM0_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR

#elif defined RBA_CAN_START_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
    #define BSW_START_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_CAN_START_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined RBA_CAN_STOP_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
    #define BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_CAN_STOP_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR

#elif defined RBA_CAN_START_SEC_DEFAULT_CONST_32
    #define BSW_START_SEC_DEFAULT_CONST_32
    #include "Bsw_MemMap.h"
    #undef RBA_CAN_START_SEC_DEFAULT_CONST_32
    #undef MEMMAP_ERROR
#elif defined RBA_CAN_STOP_SEC_DEFAULT_CONST_32
    #define BSW_STOP_SEC_DEFAULT_CONST_32
    #include "Bsw_MemMap.h"
    #undef RBA_CAN_STOP_SEC_DEFAULT_CONST_32
    #undef MEMMAP_ERROR

#elif defined RBA_CAN_START_SEC_DEFAULT_CONST_8
    #define BSW_START_SEC_DEFAULT_CONST_8
    #include "Bsw_MemMap.h"
    #undef RBA_CAN_START_SEC_DEFAULT_CONST_8
    #undef MEMMAP_ERROR
#elif defined RBA_CAN_STOP_SEC_DEFAULT_CONST_8
    #define BSW_STOP_SEC_DEFAULT_CONST_8
    #include "Bsw_MemMap.h"
    #undef RBA_CAN_STOP_SEC_DEFAULT_CONST_8
    #undef MEMMAP_ERROR

#elif defined RBA_CAN_START_SEC_DEFAULT_CONST_UNSPECIFIED
    #define BSW_START_SEC_DEFAULT_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_CAN_START_SEC_DEFAULT_CONST_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined RBA_CAN_STOP_SEC_DEFAULT_CONST_UNSPECIFIED
    #define BSW_STOP_SEC_DEFAULT_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_CAN_STOP_SEC_DEFAULT_CONST_UNSPECIFIED
    #undef MEMMAP_ERROR

#elif defined (RBA_CAN_START_SEC_DEFAULT_CODE)
    #define BSW_START_SEC_DEFAULT_CODE
    #include "Bsw_MemMap.h"
    #undef  RBA_CAN_START_SEC_DEFAULT_CODE
    #undef MEMMAP_ERROR
#elif defined (RBA_CAN_STOP_SEC_DEFAULT_CODE)
    #define BSW_STOP_SEC_DEFAULT_CODE
    #include "Bsw_MemMap.h"
    #undef  RBA_CAN_STOP_SEC_DEFAULT_CODE
    #undef MEMMAP_ERROR

#elif defined (RBA_CAN_START_SEC_SPRAM_CODE)
    #define BSW_START_SEC_SPRAM_CODE
    #include "Bsw_MemMap.h"
    #undef  RBA_CAN_START_SEC_SPRAM_CODE
    #undef MEMMAP_ERROR
#elif defined (RBA_CAN_STOP_SEC_SPRAM_CODE)
    #define BSW_STOP_SEC_SPRAM_CODE
    #include "Bsw_MemMap.h"
    #undef  RBA_CAN_STOP_SEC_SPRAM_CODE
    #undef MEMMAP_ERROR

#elif defined MEMMAP_ERROR
  #error "rba_Can_MemMap.h, wrong #pragma command"
#endif

/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* 14.12.00_IFX_COMMON; 0     01.12.2014 IWM7ABT
*   GIT to BASD Transfer: 
*   Tag: BASD_TRANSFER_1412_#1 
*   SHA1 Id: 4008553b23f659dbeeb6bca1ebd1d99d9e549cc9
* 
* 14.09.00_IFX_COMMON; 0     20.08.2014 NNR6KOR
*   GIT to BASD Transfer:
*   Tag: BASD_TRANSFER_14.09.00_#1
*   SHA1 Id: 5149885dabb89dcf8fd64b2a2b44194e48864615
* 
* $
*********************************************************************************************************
</BASDKey>*/
