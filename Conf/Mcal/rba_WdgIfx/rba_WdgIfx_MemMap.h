/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, 2012 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:$
* $Namespace_:$
* $Class_____:$
* $Name______:$
* $Variant___:$
* $Revision__:$
**********************************************************************************************************************
</BASDKey>*/
#ifndef WDGIFX_ENABLE_MEMMAP
#   define WDGIFX_ENABLE_MEMMAP     STD_ON
#endif
/*
 * To be used for mapping code to application block, boot block,
 * external flash etc
 */
#if defined   (RBA_WDGIFX_START_SEC_CODE)
   #undef      RBA_WDGIFX_START_SEC_CODE
   #if (WDGIFX_ENABLE_MEMMAP == STD_ON)
   #define   BSW_START_SEC_CODE
   #include "Bsw_MemMap.h"
   #endif
#elif defined (RBA_WDGIFX_STOP_SEC_CODE)
   #undef      RBA_WDGIFX_STOP_SEC_CODE
   #if (WDGIFX_ENABLE_MEMMAP == STD_ON)
   #define BSW_STOP_SEC_CODE
   #include "Bsw_MemMap.h"
   #endif
/*
 * To be used for global or static variables (8 bits) that are cleared to zero
 * after every reset (the normal case)
 */

#elif defined (RBA_WDGIFX_START_SEC_VAR_CLEARED_8BIT)
   #undef      RBA_WDGIFX_START_SEC_VAR_CLEARED_8BIT
   #if (WDGIFX_ENABLE_MEMMAP == STD_ON)
   #define BSW_START_SEC_VAR_CLEARED_8
   #include "Bsw_MemMap.h"
   #endif
#elif defined (RBA_WDGIFX_STOP_SEC_VAR_CLEARED_8BIT)
   #undef      RBA_WDGIFX_STOP_SEC_VAR_CLEARED_8BIT
   #if (WDGIFX_ENABLE_MEMMAP == STD_ON)
   #define BSW_STOP_SEC_VAR_CLEARED_8
   #include "Bsw_MemMap.h"
   #endif
   /*
 * To be used for global or static variables (16 bits) that are cleared to zero
 * after every reset (the normal case)
 */

#elif defined (RBA_WDGIFX_START_SEC_VAR_CLEARED_16BIT)
   #undef      RBA_WDGIFX_START_SEC_VAR_CLEARED_16BIT
   #if (WDGIFX_ENABLE_MEMMAP == STD_ON)
   #define BSW_START_SEC_VAR_CLEARED_16
   #include "Bsw_MemMap.h"
   #endif
#elif defined (RBA_WDGIFX_STOP_SEC_VAR_CLEARED_16BIT)
   #undef      RBA_WDGIFX_STOP_SEC_VAR_CLEARED_16BIT
   #if (WDGIFX_ENABLE_MEMMAP == STD_ON)
   #define BSW_STOP_SEC_VAR_CLEARED_16
   #include "Bsw_MemMap.h"
   #endif
/*
 * To be used for global or static variables (32 bits) that are cleared to zero
 * after every reset (the normal case)
 */

#elif defined (RBA_WDGIFX_START_SEC_VAR_CLEARED_32BIT)
   #undef      RBA_WDGIFX_START_SEC_VAR_CLEARED_32BIT
   #if (WDGIFX_ENABLE_MEMMAP == STD_ON)
   #define BSW_START_SEC_VAR_CLEARED_32
   #include "Bsw_MemMap.h"
   #endif
#elif defined (RBA_WDGIFX_STOP_SEC_VAR_CLEARED_32BIT)
   #undef      RBA_WDGIFX_STOP_SEC_VAR_CLEARED_32BIT
   #if (WDGIFX_ENABLE_MEMMAP == STD_ON)
   #define BSW_STOP_SEC_VAR_CLEARED_32
   #include "Bsw_MemMap.h"
   #endif
   /*
 * To be used for linktime configuration
 *
 */
#elif defined (RBA_WDGIFX_START_SEC_CONFIG_DATA_UNSPECIFIED)
   #undef      RBA_WDGIFX_START_SEC_CONFIG_DATA_UNSPECIFIED
   #if (WDGIFX_ENABLE_MEMMAP == STD_ON)
   #define BSW_START_SEC_VAR_CLEARED_UNSPECIFIED
   #include "Bsw_MemMap.h"
   #endif
#elif defined (RBA_WDGIFX_STOP_SEC_CONFIG_DATA_UNSPECIFIED)
   #undef      RBA_WDGIFX_STOP_SEC_CONFIG_DATA_UNSPECIFIED
   #if (WDGIFX_ENABLE_MEMMAP == STD_ON)
   #define BSW_STOP_SEC_VAR_CLEARED_UNSPECIFIED
   #include "Bsw_MemMap.h"
   #endif
   /*
 * To be used for linktime configuration
 *
 */
#elif defined (RBA_WDGIFX_START_SEC_DEFAULT_CONST_UNSPECIFIED)
   #undef      RBA_WDGIFX_START_SEC_DEFAULT_CONST_UNSPECIFIED
   #if (WDGIFX_ENABLE_MEMMAP == STD_ON)
   #define BSW_START_SEC_CONST_UNSPECIFIED
   #include "Bsw_MemMap.h"
   #endif
#elif defined (RBA_WDGIFX_STOP_SEC_DEFAULT_CONST_UNSPECIFIED)
   #undef      RBA_WDGIFX_STOP_SEC_DEFAULT_CONST_UNSPECIFIED
   #if (WDGIFX_ENABLE_MEMMAP == STD_ON)
   #define BSW_STOP_SEC_CONST_UNSPECIFIED
   #include "Bsw_MemMap.h"
   #endif


#else
    #error   "Unknown MemMap define"
#endif

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:$
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:$
 **********************************************************************************************************************
</BASDKey>*/
