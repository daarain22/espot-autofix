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
 * $Namespace_:\Comp\rba_IoSigFsc$
 * $Class_____:H$
 * $Name______:rba_IoSigFsc_Cfg_MemMap$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

#if defined (START_WITH_IF)

/* RBA_IOSIGFSC global or static constants */
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against multiple inclusion intended */
#elif defined (RBA_IOSIGFSC_START_SEC_CONST_UNSPECIFIED)
# undef        RBA_IOSIGFSC_START_SEC_CONST_UNSPECIFIED
// Define here the START section where this module specific section should be mapped to
# define BSW_START_SEC_CONST_UNSPECIFIED

#elif defined (RBA_IOSIGFSC_STOP_SEC_CONST_UNSPECIFIED)
# undef        RBA_IOSIGFSC_STOP_SEC_CONST_UNSPECIFIED
// Define here the STOP section where this module specific section should be mapped to
# define BSW_STOP_SEC_CONST_UNSPECIFIED


/* RBA_IOSIGFSC pre-compile configuration data structures */
#elif defined (RBA_IOSIGFSC_START_SEC_CONFIG_DATA_UNSPECIFIED)
# undef        RBA_IOSIGFSC_START_SEC_CONFIG_DATA_UNSPECIFIED
// Define here the START section where this module specific section should be mapped to
# define BSW_START_SEC_CONST_UNSPECIFIED

#elif defined (RBA_IOSIGFSC_STOP_SEC_CONFIG_DATA_UNSPECIFIED)
# undef        RBA_IOSIGFSC_STOP_SEC_CONFIG_DATA_UNSPECIFIED
// Define here the STOP section where this module specific section should be mapped to
# define BSW_STOP_SEC_CONST_UNSPECIFIED


/* RBA_IOSIGFSC post-build configuration data structures */
#elif defined (RBA_IOSIGFSC_START_SEC_CONFIG_DATA_POSTBUILD_16)
# undef        RBA_IOSIGFSC_START_SEC_CONFIG_DATA_POSTBUILD_16
// Define here the START section where this module specific section should be mapped to
# define BSW_START_SEC_CONST_16

#elif defined (RBA_IOSIGFSC_STOP_SEC_CONFIG_DATA_POSTBUILD_16)
# undef        RBA_IOSIGFSC_STOP_SEC_CONFIG_DATA_POSTBUILD_16
// Define here the STOP section where this module specific section should be mapped to
# define BSW_STOP_SEC_CONST_16


/* RBA_IOSIGFSC post-build configuration data structures */
#elif defined (RBA_IOSIGFSC_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED)
# undef        RBA_IOSIGFSC_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
// Define here the START section where this module specific section should be mapped to
# define BSW_START_SEC_CONST_UNSPECIFIED

#elif defined (RBA_IOSIGFSC_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED)
# undef        RBA_IOSIGFSC_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
// Define here the STOP section where this module specific section should be mapped to
# define BSW_STOP_SEC_CONST_UNSPECIFIED


/* RBA_IOSIGFSC Initialized RAM: unspecified size */
#elif defined (RBA_IOSIGFSC_START_SEC_VAR_INIT_UNSPECIFIED)
# undef        RBA_IOSIGFSC_START_SEC_VAR_INIT_UNSPECIFIED
// Define here the START section where this module specific section should be mapped to
# define BSW_START_SEC_VAR_INIT_UNSPECIFIED
// NOTE: Section RAM0 is mainly for the access of scheduled functions
//       Section RAM1 is mainly for the access of ASW called service functions

#elif defined (RBA_IOSIGFSC_STOP_SEC_VAR_INIT_UNSPECIFIED)
# undef        RBA_IOSIGFSC_STOP_SEC_VAR_INIT_UNSPECIFIED
// Define here the START section where this module specific section should be mapped to
# define BSW_STOP_SEC_VAR_INIT_UNSPECIFIED
// NOTE: Section RAM0 is mainly for the access of scheduled functions
//       Section RAM1 is mainly for the access of ASW called service functions


/* RBA_IOSIGFSC RAM structures that shall be cleared on reset */
#elif defined (RBA_IOSIGFSC_START_SEC_VAR_CLEARED_32)
# undef        RBA_IOSIGFSC_START_SEC_VAR_CLEARED_32
// Define here the START section where this module specific section should be mapped to
# define BSW_START_SEC_VAR_CLEARED_32
// NOTE: Section RAM0 is mainly for the access of scheduled functions
//       Section RAM1 is mainly for the access of ASW called service functions

#elif defined (RBA_IOSIGFSC_STOP_SEC_VAR_CLEARED_32)
# undef        RBA_IOSIGFSC_STOP_SEC_VAR_CLEARED_32
// Define here the STOP section where this module specific section should be mapped to
# define BSW_STOP_SEC_VAR_CLEARED_32
// NOTE: Section RAM0 is mainly for the access of scheduled functions
//       Section RAM1 is mainly for the access of ASW called service functions


/* RBA_IOSIGFSC Unspecified cleared post build section RAM: unspecified size */
#elif defined (RBA_IOSIGFSC_START_SEC_PBS_CLEARED_UNSPECIFIED)
# undef        RBA_IOSIGFSC_START_SEC_PBS_CLEARED_UNSPECIFIED
// Define here the START section where this module specific section should be mapped to
# define BSW_START_SEC_VAR_PBS_CLEARED_UNSPECIFIED

#elif defined (RBA_IOSIGFSC_STOP_SEC_PBS_CLEARED_UNSPECIFIED)
# undef        RBA_IOSIGFSC_STOP_SEC_PBS_CLEARED_UNSPECIFIED
// Define here the STOP section where this module specific section should be mapped to
# define BSW_STOP_SEC_VAR_PBS_CLEARED_UNSPECIFIED


/* RBA_IOSIGFSC Code */
#elif defined (RBA_IOSIGFSC_START_SEC_CODE)
# undef        RBA_IOSIGFSC_START_SEC_CODE
// Define here the START section where this module specific section should be mapped to
# define BSW_START_SEC_CODE

#elif defined (RBA_IOSIGFSC_STOP_SEC_CODE)
# undef        RBA_IOSIGFSC_STOP_SEC_CODE
// Define here the STOP section where this module specific section should be mapped to
# define BSW_STOP_SEC_CODE


#else
# error "rba_IoSigFsc_Cfg_MemMap.h: No valid section define found."

#endif /* START_WITH_IF */

#include "Bsw_MemMap.h"

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.6.0.0; 0     12.12.2014 FUN8FE
 *   Provide configuration which was used for testing
 * 
 * AR40.5.2.0; 0     31.10.2014 FUN8FE
 *   Update memmap
 * 
 * AR40.3.1.0; 0     15.10.2013 FUN8FE
 *   
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:rba_IoSigFsc_Cfg_MemMap$
 **********************************************************************************************************************
</BASDKey>*/

