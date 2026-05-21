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
 * $Namespace_:\Comp\Com$
 * $Class_____:H_TPL$
 * $Name______:Com_MemMap$
 * $Variant___:AR40.15.2.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/


// ---- Section mapping for Com (Com) ---------------------------------

#define MEMMAP_ERROR

#if defined COM_START_SEC_CONST_UNSPECIFIED
    /* Unspecified size */
    #define BSW_START_SEC_DEFAULT_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef COM_START_SEC_CONST_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined COM_STOP_SEC_CONST_UNSPECIFIED
    #define BSW_STOP_SEC_DEFAULT_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef COM_STOP_SEC_CONST_UNSPECIFIED
    #undef MEMMAP_ERROR

#elif defined COM_START_SEC_CONST_32
    #define BSW_START_SEC_DEFAULT_CONST_32
    #include "Bsw_MemMap.h"
    #undef COM_START_SEC_CONST_32
    #undef MEMMAP_ERROR

#elif defined COM_STOP_SEC_CONST_32
    #define BSW_STOP_SEC_DEFAULT_CONST_32
    #include "Bsw_MemMap.h"
    #undef COM_STOP_SEC_CONST_32
    #undef MEMMAP_ERROR

#elif defined COM_START_SEC_CONST_8
    #define BSW_START_SEC_DEFAULT_CONST_8
    #include "Bsw_MemMap.h"
    #undef COM_START_SEC_CONST_8
    #undef MEMMAP_ERROR
#elif defined COM_STOP_SEC_CONST_8
    #define BSW_STOP_SEC_DEFAULT_CONST_8
    #include "Bsw_MemMap.h"
    #undef COM_STOP_SEC_CONST_8
    #undef MEMMAP_ERROR

#elif defined COM_START_SEC_CODE
    #define  BSW_START_SEC_DEFAULT_CODE
    #include "Bsw_MemMap.h"
    #undef COM_START_SEC_CODE
    #undef MEMMAP_ERROR

#elif defined COM_STOP_SEC_CODE
    #define  BSW_STOP_SEC_DEFAULT_CODE
    #include "Bsw_MemMap.h"
    #undef COM_STOP_SEC_CODE
    #undef MEMMAP_ERROR

#elif defined COM_START_SEC_VAR_CLEARED_UNSPECIFIED
    /* UNSPECIFIED */
    #define BSW_START_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef COM_START_SEC_VAR_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR

#elif defined COM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #define BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef COM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR

/*----------------------------------------------------------------------------*/
/* used for variables that are initialized with values after every reset */
/*----------------------------------------------------------------------------*/

 #elif defined COM_START_SEC_VAR_INIT_UNSPECIFIED
    /* Unspecified size */
    #define BSW_START_SEC_DEFAULT_RAM0_INIT_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef COM_START_SEC_VAR_INIT_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined COM_STOP_SEC_VAR_INIT_UNSPECIFIED
    #define BSW_STOP_SEC_DEFAULT_RAM0_INIT_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef COM_STOP_SEC_VAR_INIT_UNSPECIFIED
    #undef MEMMAP_ERROR
/*----------------------------------------------------------------------------*/

#elif defined COM_START_SEC_VAR_CLEARED_16
    /* 16 bit */
    #define BSW_START_SEC_DEFAULT_RAM0_CLEARED_16
    #include "Bsw_MemMap.h"
    #undef COM_START_SEC_VAR_CLEARED_16
    #undef MEMMAP_ERROR

#elif defined COM_STOP_SEC_VAR_CLEARED_16
    #define BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_16
    #include "Bsw_MemMap.h"
    #undef COM_STOP_SEC_VAR_CLEARED_16
    #undef MEMMAP_ERROR

#elif defined COM_START_SEC_VAR_CLEARED_32
    /* 32 bit */
    #define BSW_START_SEC_DEFAULT_RAM0_CLEARED_32
    #include "Bsw_MemMap.h"
    #undef COM_START_SEC_VAR_CLEARED_32
    #undef MEMMAP_ERROR

#elif defined COM_STOP_SEC_VAR_CLEARED_32
    #define BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_32
    #include "Bsw_MemMap.h"
    #undef COM_STOP_SEC_VAR_CLEARED_32
    #undef MEMMAP_ERROR

#elif defined COM_START_SEC_VAR_CLEARED_8
    /*  8 bit */
    #define BSW_START_SEC_DEFAULT_RAM0_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef COM_START_SEC_VAR_CLEARED_8
    #undef MEMMAP_ERROR
#elif defined COM_STOP_SEC_VAR_CLEARED_8
    #define BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef COM_STOP_SEC_VAR_CLEARED_8
    #undef MEMMAP_ERROR

/* Code that shall go into fast code memory segments - Scratchpad Memory (SPRAM) */
#elif defined COM_START_SEC_CODE_FAST
    #define  BSW_START_SEC_SPRAM_CODE
    #include "Bsw_MemMap.h"
    #undef COM_START_SEC_CODE_FAST
    #undef MEMMAP_ERROR
#elif defined COM_STOP_SEC_CODE_FAST
    #define  BSW_STOP_SEC_SPRAM_CODE
    #include "Bsw_MemMap.h"
    #undef COM_STOP_SEC_CODE_FAST
    #undef MEMMAP_ERROR

#elif defined MEMMAP_ERROR
  //  #error "PDUR_MemMap.h, wrong #pragma command"
#endif
// -------- END OF FILE -------------------------------------------------------
