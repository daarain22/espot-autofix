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
* $Name______:Can_MemMap$
* $Variant___:13.11.00_IFX_COMMON$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

/*####################################################################################################################
######################################################################################################################

NOTE:
* Integrator has to map each memmap defines to the required memory section. 
* Below provided is an example configuration.

######################################################################################################################
######################################################################################################################
*/
/* MISRA RULE 19.15 VIOLATION: Memmap file must be included multiple times */
#define MEMMAP_ERROR

/* ============================   BSW   ============================ */

/* Used for global or static variables that are cleared to zero after every reset */
#if defined CAN_START_SEC_DEFAULT_RAM0_CLEARED_32
    /*  8 bit */
    #define BSW_START_SEC_VAR_CLEARED_32
    #include "Bsw_MemMap.h"
    #undef CAN_START_SEC_DEFAULT_RAM0_CLEARED_32
    #undef MEMMAP_ERROR
#elif defined CAN_STOP_SEC_DEFAULT_RAM0_CLEARED_32
    #define BSW_STOP_SEC_VAR_CLEARED_32
    #include "Bsw_MemMap.h"
    #undef CAN_STOP_SEC_DEFAULT_RAM0_CLEARED_32
    #undef MEMMAP_ERROR

#elif defined CAN_START_SEC_DEFAULT_CONST_UNSPECIFIED
    /* Unspecified size */
    #define BSW_START_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef CAN_START_SEC_DEFAULT_CONST_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined CAN_STOP_SEC_DEFAULT_CONST_UNSPECIFIED
    #define BSW_STOP_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef CAN_STOP_SEC_DEFAULT_CONST_UNSPECIFIED
    #undef MEMMAP_ERROR
	
#elif defined CAN_START_SEC_SMALL_RAM0_INIT_8
    #define BSW_START_SEC_VAR_FAST_INIT_8
    #include "Bsw_MemMap.h"
    #undef CAN_START_SEC_SMALL_RAM0_INIT_8
    #undef MEMMAP_ERROR
#elif defined CAN_STOP_SEC_SMALL_RAM0_INIT_8
    #define BSW_STOP_SEC_VAR_FAST_INIT_8
    #include "Bsw_MemMap.h"
    #undef CAN_STOP_SEC_SMALL_RAM0_INIT_8
    #undef MEMMAP_ERROR	

#elif defined (CAN_START_SEC_DEFAULT_CODE)
  #define BSW_START_SEC_CODE
  #include "Bsw_MemMap.h"
  #undef  CAN_START_SEC_DEFAULT_CODE
#elif defined (CAN_STOP_SEC_DEFAULT_CODE)
  #define BSW_STOP_SEC_CODE
  #include "Bsw_MemMap.h"
  #undef  CAN_STOP_SEC_DEFAULT_CODE

#elif defined (CAN_START_SEC_CODE)
  #define BSW_START_SEC_CODE
  #include "Bsw_MemMap.h"
  #undef  CAN_START_SEC_CODE
#elif defined (CAN_STOP_SEC_CODE)
  #define BSW_STOP_SEC_CODE
  #include "Bsw_MemMap.h"
  #undef  CAN_STOP_SEC_CODE
#elif defined (CAN_START_SEC_SPRAM_CODE)
  #define BSW_START_SEC_CODE
  #include "Bsw_MemMap.h"
  #undef  CAN_START_SEC_SPRAM_CODE
#elif defined (CAN_STOP_SEC_SPRAM_CODE)
  #define BSW_STOP_SEC_CODE
  #include "Bsw_MemMap.h"
  #undef  CAN_STOP_SEC_SPRAM_CODE  

#elif defined MEMMAP_ERROR
  #error "Can_MemMap.h, wrong #pragma command"
#endif

/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* 13.11.00_IFX_COMMON; 0     25.11.2013 PBR4KOR
*   GIT Synchronization:
*   Tag: BASD_TRANSFER_13.11.00_2
*   SHA1 Id:  d8b8512618fd76bae32fb38cbf616f5e1114d6e2
* 
* $
*********************************************************************************************************
</BASDKey>*/
