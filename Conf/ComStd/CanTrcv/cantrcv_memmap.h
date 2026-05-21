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
* $Namespace_:\Comp\CanTrcv$Class_____:
* $Name______:CanTrcv_MemMap$Variant___:
* $Revision__:
**********************************************************************************************************************
</BASDKey>*/

/* MemMap.h for AUTOSAR Memory Mapping R4.0 Rev 3 */
/* MISRA RULE 19.15 VIOLATION: This file is required for Memory mapping       */
#define MEMMAP_ERROR

/* ============================   BSW   ============================ */

/*----------------------------------------------------------------------------*/
/* Constants with attributes that show that they reside in one segment for module configuration. */
/* Mostly for the Post Build modules and for the Configuration Data */
/* But right now it is unused as we support only selectable not loadable in Post Build */


/*----------------------------------------------------------------------------*/
/* To be used for calibration */
/*----------------------------------------------------------------------------*/



/*----------------------------------------------------------------------------*/
/* To be used for global or static constants */
/* All generated constant variables */
/*----------------------------------------------------------------------------*/

#if defined CANTRCV_START_SEC_CONST_BOOLEAN
    #define BSW_START_SEC_DEFAULT_CONST_8
    #include "Bsw_MemMap.h"
    #undef CANTRCV_START_SEC_CONST_BOOLEAN
    #undef MEMMAP_ERROR
#elif defined CANTRCV_STOP_SEC_CONST_BOOLEAN
    #define BSW_STOP_SEC_DEFAULT_CONST_8
    #include "Bsw_MemMap.h"
    #undef CANTRCV_STOP_SEC_CONST_BOOLEAN
    #undef MEMMAP_ERROR


#elif defined CANTRCV_START_SEC_CONST_8
    #define BSW_START_SEC_DEFAULT_CONST_8
    #include "Bsw_MemMap.h"
    #undef CANTRCV_START_SEC_CONST_8
    #undef MEMMAP_ERROR
#elif defined CANTRCV_STOP_SEC_CONST_8
    #define BSW_STOP_SEC_DEFAULT_CONST_8
    #include "Bsw_MemMap.h"
    #undef CANTRCV_STOP_SEC_CONST_8
    #undef MEMMAP_ERROR


#elif defined CANTRCV_START_SEC_CONST_UNSPECIFIED
    #define BSW_START_SEC_DEFAULT_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef CANTRCV_START_SEC_CONST_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined CANTRCV_STOP_SEC_CONST_UNSPECIFIED
    #define BSW_STOP_SEC_DEFAULT_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef CANTRCV_STOP_SEC_CONST_UNSPECIFIED
    #undef MEMMAP_ERROR


#elif defined CANTRCV_START_SEC_CONFIG_DATA_UNSPECIFIED
    #define BSW_START_SEC_DEFAULT_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef CANTRCV_START_SEC_CONFIG_DATA_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined CANTRCV_STOP_SEC_CONFIG_DATA_UNSPECIFIED
    #define BSW_STOP_SEC_DEFAULT_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef CANTRCV_STOP_SEC_CONFIG_DATA_UNSPECIFIED
    #undef MEMMAP_ERROR

#elif defined CANTRCV_START_SEC_CONFIG_DATA_8
    #define BSW_START_SEC_DEFAULT_CONST_8
    #include "Bsw_MemMap.h"
    #undef CANTRCV_START_SEC_CONFIG_DATA_8
    #undef MEMMAP_ERROR
#elif defined CANTRCV_STOP_SEC_CONFIG_DATA_8
    #define BSW_STOP_SEC_DEFAULT_CONST_8
    #include "Bsw_MemMap.h"
    #undef CANTRCV_STOP_SEC_CONFIG_DATA_8
    #undef MEMMAP_ERROR


#elif defined CANTRCV_START_SEC_CONFIG_DATA_16
    #define BSW_START_SEC_DEFAULT_CONST_16
    #include "Bsw_MemMap.h"
    #undef CANTRCV_START_SEC_CONFIG_DATA_16
    #undef MEMMAP_ERROR
#elif defined CANTRCV_STOP_SEC_CONFIG_DATA_16
    #define BSW_STOP_SEC_DEFAULT_CONST_16
    #include "Bsw_MemMap.h"
    #undef CANTRCV_STOP_SEC_CONFIG_DATA_16
    #undef MEMMAP_ERROR


/*----------------------------------------------------------------------------*/
/* To be used for RAM buffers of variables saved in non volatile memory. */
/*----------------------------------------------------------------------------*/


/*----------------------------------------------------------------------------*/
/* To be used for all global or static variables that are never initialized. */
/* NOT USED */
/*----------------------------------------------------------------------------*/



/*----------------------------------------------------------------------------*/
/* used for variables that are never cleared and never initialized */
/* NOT USED */
/*----------------------------------------------------------------------------*/



/*----------------------------------------------------------------------------*/

/* Used for global or static variables that are
    cleared to zero after every reset */
#elif defined CANTRCV_START_SEC_VAR_CLEARED_BOOLEAN
    #define BSW_START_SEC_DEFAULT_RAM0_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef CANTRCV_START_SEC_VAR_CLEARED_BOOLEAN
    #undef MEMMAP_ERROR
#elif defined CANTRCV_STOP_SEC_VAR_CLEARED_BOOLEAN
    #define BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef CANTRCV_STOP_SEC_VAR_CLEARED_BOOLEAN
    #undef MEMMAP_ERROR

#elif defined CANTRCV_START_SEC_VAR_CLEARED_8
    #define BSW_START_SEC_DEFAULT_RAM0_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef CANTRCV_START_SEC_VAR_CLEARED_8
    #undef MEMMAP_ERROR
#elif defined CANTRCV_STOP_SEC_VAR_CLEARED_8
    #define BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef CANTRCV_STOP_SEC_VAR_CLEARED_8
    #undef MEMMAP_ERROR

#elif defined CANTRCV_START_SEC_VAR_NO_INIT_16
    #define BSW_START_SEC_DEFAULT_RAM0_CLEARED_16
    #include "Bsw_MemMap.h"
    #undef CANTRCV_START_SEC_VAR_NO_INIT_16
    #undef MEMMAP_ERROR
#elif defined CANTRCV_STOP_SEC_VAR_NO_INIT_16
    #define BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_16
    #include "Bsw_MemMap.h"
    #undef CANTRCV_STOP_SEC_VAR_NO_INIT_16
    #undef MEMMAP_ERROR


#elif defined CANTRCV_START_SEC_VAR_CLEARED_32
    #define BSW_START_SEC_DEFAULT_RAM0_CLEARED_32
    #include "Bsw_MemMap.h"
    #undef CANTRCV_START_SEC_VAR_CLEARED_32
    #undef MEMMAP_ERROR
#elif defined CANTRCV_STOP_SEC_VAR_CLEARED_32
    #define BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_32
    #include "Bsw_MemMap.h"
    #undef CANTRCV_STOP_SEC_VAR_CLEARED_32
    #undef MEMMAP_ERROR

#elif defined CANTRCV_START_SEC_VAR_CLEARED_UNSPECIFIED
    #define BSW_START_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef CANTRCV_START_SEC_VAR_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined CANTRCV_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #define BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef CANTRCV_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR

#elif defined CANTRCV_START_SEC_VAR_NO_INIT_UNSPECIFIED
    #define BSW_START_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef CANTRCV_START_SEC_VAR_NO_INIT_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined CANTRCV_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
    #define BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef CANTRCV_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
    #undef MEMMAP_ERROR



/*----------------------------------------------------------------------------*/
/* used for variables that are cleared to zero only after power on reset */
/* NOT USED */
/*-----------------------------------------------------------------------------*/



/*----------------------------------------------------------------------------*/
/* used for variables that are initialized with values after every reset */
/* NOT USED */
/*----------------------------------------------------------------------------*/



/*----------------------------------------------------------------------------*/
/* used for variables that are initialized with values only after power on reset */
/* NOT USED */
/*----------------------------------------------------------------------------*/



/*----------------------------------------------------------------------------*/
/* VAR_FAST                for variables which are accessed frequently  */
/*----------------------------------------------------------------------------*/
/*-----------------------------------------------------------------------------*/


/*-----------------------------------------------------------------------------*/



/*----------------------------------------------------------------------------*/
/* DEFAULT                normal or slow access        cyclic variable >= 10ms  */
/*----------------------------------------------------------------------------*/
#elif defined CANTRCV_START_SEC_CODE
    #define  BSW_START_SEC_DEFAULT_CODE
    #include "Bsw_MemMap.h"
    #undef CANTRCV_START_SEC_CODE
    #undef MEMMAP_ERROR
#elif defined CANTRCV_STOP_SEC_CODE
    #define  BSW_STOP_SEC_DEFAULT_CODE
    #include "Bsw_MemMap.h"
    #undef CANTRCV_STOP_SEC_CODE
    #undef MEMMAP_ERROR

/* Code that shall go into fast code memory segments - Scratchpad Memory (SPRAM) */




#elif defined MEMMAP_ERROR
  //  #error "CANTRCV_MemMap.h, wrong #pragma command"
#endif


/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.17.0.0; 0     01.04.2015 SUJ1SI
*   
* 
* $
*********************************************************************************************************
</BASDKey>*/
