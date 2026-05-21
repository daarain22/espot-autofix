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
 * $Namespace_:\Comp\rba_IoSigDio$
 * $Class_____:H$
 * $Name______:rba_IoSigDio_Cfg_MemMap$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

#if defined (START_WITH_IF)

/* RBA_IOSIGDIO global or static constants */
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against multiple inclusion intended */
#elif defined (RBA_IOSIGDIO_START_SEC_CONST_UNSPECIFIED)
# undef        RBA_IOSIGDIO_START_SEC_CONST_UNSPECIFIED
// Define here the START section where this module specific section should be mapped to
# define BSW_START_SEC_CONST_UNSPECIFIED

#elif defined (RBA_IOSIGDIO_STOP_SEC_CONST_UNSPECIFIED)
# undef        RBA_IOSIGDIO_STOP_SEC_CONST_UNSPECIFIED
// Define here the STOP section where this module specific section should be mapped to
# define BSW_STOP_SEC_CONST_UNSPECIFIED


/* RBA_IOSIGDIO pre-compile configuration data structures */
#elif defined (RBA_IOSIGDIO_START_SEC_CONFIG_DATA_UNSPECIFIED)
# undef        RBA_IOSIGDIO_START_SEC_CONFIG_DATA_UNSPECIFIED
// Define here the START section where this module specific section should be mapped to
# define BSW_START_SEC_CONST_UNSPECIFIED

#elif defined (RBA_IOSIGDIO_STOP_SEC_CONFIG_DATA_UNSPECIFIED)
# undef        RBA_IOSIGDIO_STOP_SEC_CONFIG_DATA_UNSPECIFIED
// Define here the STOP section where this module specific section should be mapped to
# define BSW_STOP_SEC_CONST_UNSPECIFIED


/* RBA_IOSIGDIO post-build configuration data structures */
#elif defined (RBA_IOSIGDIO_START_SEC_CONFIG_DATA_POSTBUILD_8)
# undef        RBA_IOSIGDIO_START_SEC_CONFIG_DATA_POSTBUILD_8
// Define here the START section where this module specific section should be mapped to
# define BSW_START_SEC_CONST_8

#elif defined (RBA_IOSIGDIO_STOP_SEC_CONFIG_DATA_POSTBUILD_8)
# undef        RBA_IOSIGDIO_STOP_SEC_CONFIG_DATA_POSTBUILD_8
// Define here the STOP section where this module specific section should be mapped to
# define BSW_STOP_SEC_CONST_8


/* RBA_IOSIGDIO post-build configuration data structures */
#elif defined (RBA_IOSIGDIO_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED)
# undef        RBA_IOSIGDIO_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
// Define here the START section where this module specific section should be mapped to
# define BSW_START_SEC_CONST_UNSPECIFIED

#elif defined (RBA_IOSIGDIO_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED)
# undef        RBA_IOSIGDIO_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
// Define here the STOP section where this module specific section should be mapped to
# define BSW_STOP_SEC_CONST_UNSPECIFIED


/* RBA_IOSIGDIO RAM structures that shall be cleared on reset */
#elif defined (RBA_IOSIGDIO_START_SEC_VAR_CLEARED_8)
# undef        RBA_IOSIGDIO_START_SEC_VAR_CLEARED_8
// Define here the START section where this module specific section should be mapped to
# define BSW_START_SEC_VAR_CLEARED_8
// NOTE: Section RAM0 is mainly for the access of scheduled functions
//       Section RAM1 is mainly for the access of ASW called service functions

#elif defined (RBA_IOSIGDIO_STOP_SEC_VAR_CLEARED_8)
# undef        RBA_IOSIGDIO_STOP_SEC_VAR_CLEARED_8
// Define here the STOP section where this module specific section should be mapped to
# define BSW_STOP_SEC_VAR_CLEARED_8
// NOTE: Section RAM0 is mainly for the access of scheduled functions
//       Section RAM1 is mainly for the access of ASW called service functions


/* RBA_IOSIGDIO RAM structures that shall be cleared on reset */
#elif defined (RBA_IOSIGDIO_START_SEC_VAR_CLEARED_32)
# undef        RBA_IOSIGDIO_START_SEC_VAR_CLEARED_32
// Define here the START section where this module specific section should be mapped to
# define BSW_START_SEC_VAR_CLEARED_32
// NOTE: Section RAM0 is mainly for the access of scheduled functions
//       Section RAM1 is mainly for the access of ASW called service functions

#elif defined (RBA_IOSIGDIO_STOP_SEC_VAR_CLEARED_32)
# undef        RBA_IOSIGDIO_STOP_SEC_VAR_CLEARED_32
// Define here the STOP section where this module specific section should be mapped to
# define BSW_STOP_SEC_VAR_CLEARED_32
// NOTE: Section RAM0 is mainly for the access of scheduled functions
//       Section RAM1 is mainly for the access of ASW called service functions


/* RBA_IOSIGDIO Unspecified cleared post build section RAM: unspecified size */
#elif defined (RBA_IOSIGDIO_START_SEC_PBS_CLEARED_UNSPECIFIED)
# undef        RBA_IOSIGDIO_START_SEC_PBS_CLEARED_UNSPECIFIED
// Define here the START section where this module specific section should be mapped to
# define BSW_START_SEC_VAR_PBS_CLEARED_UNSPECIFIED

#elif defined (RBA_IOSIGDIO_STOP_SEC_PBS_CLEARED_UNSPECIFIED)
# undef        RBA_IOSIGDIO_STOP_SEC_PBS_CLEARED_UNSPECIFIED
// Define here the STOP section where this module specific section should be mapped to
# define BSW_STOP_SEC_VAR_PBS_CLEARED_UNSPECIFIED


/* RBA_IOSIGDIO Code */
#elif defined (RBA_IOSIGDIO_START_SEC_CODE)
# undef        RBA_IOSIGDIO_START_SEC_CODE
// Define here the START section where this module specific section should be mapped to
# define BSW_START_SEC_CODE

#elif defined (RBA_IOSIGDIO_STOP_SEC_CODE)
# undef        RBA_IOSIGDIO_STOP_SEC_CODE
// Define here the STOP section where this module specific section should be mapped to
# define BSW_STOP_SEC_CODE


#else
# error "rba_IoSigDio_Cfg_MemMap.h: No valid section define found."

#endif /* START_WITH_IF */

#include "Bsw_MemMap.h"

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.6.0.0; 0     08.01.2015 UNS2SI
 *   Memory sections changed to generic memory sections.
 * 
 * AR40.4.1.0; 0     10.04.2014 UNS2SI
 *   Update of memmap configuration
 * 
 * AR40.3.1.0; 2     18.10.2013 UNS2SI
 *   Update for PreRelease E10/2013
 * 
 * AR40.3.1.0; 1     06.08.2013 UNS2SI
 *   Implementation of review findings.
 * 
 * AR40.3.1.0; 0     05.08.2013 UNS2SI
 *   CSCRM00523767: Implementation of new MemMap header
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:rba_IoSigDio_Cfg_MemMap$
 **********************************************************************************************************************
</BASDKey>*/

