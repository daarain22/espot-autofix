
/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, 2013 Robert Bosch GmbH. All rights reserved.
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


#ifndef RBA_I2C_ENABLE_MEMMAP
 #define RBA_I2C_ENABLE_MEMMAP     STD_ON
#endif

/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
#if defined (RBA_I2C_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED)
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
#   undef        RBA_I2C_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#   if (RBA_I2C_ENABLE_MEMMAP == STD_ON)
    // Define here the START section where this module specific section should be mapped to
#       define BSW_START_SEC_CONST_UNSPECIFIED
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
#       include "Bsw_MemMap.h"
#   endif

/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
#elif defined (RBA_I2C_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED)
#   undef        RBA_I2C_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#   if (RBA_I2C_ENABLE_MEMMAP == STD_ON)
    // Define here the STOP section where this module specific section should be mapped to
#       define BSW_STOP_SEC_CONST_UNSPECIFIED
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
#       include "Bsw_MemMap.h"
#   endif
/* Global cleared unspecified variables */
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
#elif defined (RBA_I2C_START_SEC_VAR_CLEARED_UNSPECIFIED)
#   undef        RBA_I2C_START_SEC_VAR_CLEARED_UNSPECIFIED
#   if (RBA_I2C_ENABLE_MEMMAP == STD_ON)
    // Define here the START section where this module specific section should be mapped to
#       define BSW_START_SEC_VAR_CLEARED_UNSPECIFIED
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
#       include "Bsw_MemMap.h"
#   endif
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
#elif defined (RBA_I2C_STOP_SEC_VAR_CLEARED_UNSPECIFIED)
#   undef        RBA_I2C_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#   if (RBA_I2C_ENABLE_MEMMAP == STD_ON)
    // Define here the START section where this module specific section should be mapped to
#       define BSW_STOP_SEC_VAR_CLEARED_UNSPECIFIED
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
#       include "Bsw_MemMap.h"
#   endif
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
/* Global INIT unspecified variables */
#elif defined (RBA_I2C_START_SEC_VAR_INIT_UNSPECIFIED)
#   undef        RBA_I2C_START_SEC_VAR_INIT_UNSPECIFIED
#   if (RBA_I2C_ENABLE_MEMMAP == STD_ON)
    // Define here the START section where this module specific section should be mapped to
#       define BSW_START_SEC_VAR_INIT_UNSPECIFIED
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
#       include "Bsw_MemMap.h"
#   endif
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
#elif defined (RBA_I2C_STOP_SEC_VAR_INIT_UNSPECIFIED)
#   undef        RBA_I2C_STOP_SEC_VAR_INIT_UNSPECIFIED
#   if (RBA_I2C_ENABLE_MEMMAP == STD_ON)
    // Define here the START section where this module specific section should be mapped to
#       define BSW_STOP_SEC_VAR_INIT_UNSPECIFIED
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
#       include "Bsw_MemMap.h"
#   endif
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
/* Global 32 Bit variables uninit */
#elif defined (RBA_I2C_START_SEC_VAR_CLEARED_32)
# undef        RBA_I2C_START_SEC_VAR_CLEARED_32
#if (RBA_I2C_ENABLE_MEMMAP == STD_ON)
    // Define here the START section where this module specific section should be mapped to
    # define BSW_START_SEC_VAR_CLEARED_32
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
    #include "Bsw_MemMap.h"
#endif
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
#elif defined (RBA_I2C_STOP_SEC_VAR_CLEARED_32)
#   undef        RBA_I2C_STOP_SEC_VAR_CLEARED_32
#   if (RBA_I2C_ENABLE_MEMMAP == STD_ON)
    // Define here the START section where this module specific section should be mapped to
#       define BSW_STOP_SEC_VAR_CLEARED_32
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
#       include "Bsw_MemMap.h"
#   endif
/* Global 32 Bit variables initlize */
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
#elif defined (RBA_I2C_START_SEC_VAR_INIT_32)
# undef        RBA_I2C_START_SEC_VAR_INIT_32
#if (RBA_I2C_ENABLE_MEMMAP == STD_ON)
    // Define here the START section where this module specific section should be mapped to
    # define BSW_START_SEC_VAR_INIT_32
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
    #include "Bsw_MemMap.h"
#endif
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
#elif defined (RBA_I2C_STOP_SEC_VAR_INIT_32)
# undef        RBA_I2C_STOP_SEC_VAR_INIT_32
#if (RBA_I2C_ENABLE_MEMMAP == STD_ON)
    // Define here the START section where this module specific section should be mapped to
    # define BSW_STOP_SEC_VAR_INIT_32
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
    #include "Bsw_MemMap.h"
#endif
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
/* Global 8 Bit variables initlize */
#elif defined (RBA_I2C_START_SEC_VAR_INIT_8)
#   undef        RBA_I2C_START_SEC_VAR_INIT_8
#   if (RBA_I2C_ENABLE_MEMMAP == STD_ON)
    // Define here the START section where this module specific section should be mapped to
#       define BSW_START_SEC_VAR_INIT_16
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
#       include "Bsw_MemMap.h"
#   endif
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
#elif defined (RBA_I2C_STOP_SEC_VAR_INIT_8)
#   undef        RBA_I2C_STOP_SEC_VAR_INIT_8
#   if (RBA_I2C_ENABLE_MEMMAP == STD_ON)
    // Define here the START section where this module specific section should be mapped to
#       define BSW_STOP_SEC_VAR_INIT_8
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
#       include "Bsw_MemMap.h"
#   endif
/* RBA_I2C RAM structures that shall be cleared on reset */
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
#elif defined (RBA_I2C_START_SEC_VAR_CLEARED_UNSPECIFIED)
#   undef        RBA_I2C_START_SEC_VAR_CLEARED_UNSPECIFIED
#   if (RBA_I2C_ENABLE_MEMMAP == STD_ON)
    // Define here the START section where this module specific section should be mapped to
#        define BSW_START_SEC_VAR_CLEARED_UNSPECIFIED
    // NOTE: Section RAM0 is mainly for the access of scheduled functions
    //       Section RAM1 is mainly for the access of ASW called service functions
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
#       include "Bsw_MemMap.h"
#   endif
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
#elif defined (RBA_I2C_STOP_SEC_VAR_CLEARED_UNSPECIFIED)
#    undef        RBA_I2C_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#    if (RBA_I2C_ENABLE_MEMMAP == STD_ON)
    // Define here the STOP section where this module specific section should be mapped to
#       define BSW_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    // NOTE: Section RAM0 is mainly for the access of scheduled functions
    //       Section RAM1 is mainly for the access of ASW called service functions
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
#       include "Bsw_MemMap.h"
#   endif
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
/* RBA_I2C Code */
#elif defined (RBA_I2C_START_SEC_CODE)
# undef        RBA_I2C_START_SEC_CODE
#if (RBA_I2C_ENABLE_MEMMAP == STD_ON)
    // Define here the START section where this module specific section should be mapped to
    # define BSW_START_SEC_CODE
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
    #include "Bsw_MemMap.h"
#endif
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
#elif defined (RBA_I2C_STOP_SEC_CODE)
# undef        RBA_I2C_STOP_SEC_CODE
#if (RBA_I2C_ENABLE_MEMMAP == STD_ON)
    // Define here the STOP section where this module specific section should be mapped to
    # define BSW_STOP_SEC_CODE
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
    #include "Bsw_MemMap.h"
#endif
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
#else
# error "rba_I2C_Cfg_MemMap.h: No valid section define found."

#endif /* START_WITH_IF */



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

