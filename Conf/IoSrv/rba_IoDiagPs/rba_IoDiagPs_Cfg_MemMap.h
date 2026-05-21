/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2014. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\rba_IoDiagPs$
 * $Class_____:H$
 * $Name______:rba_IoDiagPs_Cfg_MemMap$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

#if defined (START_WITH_IF)

/* rba_IoDiagPs global or static constants */
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against multiple inclusion intended */
#elif defined (RBA_IODIAGPS_START_SEC_CONFIG_DATA_POSTBUILD_8)
# undef        RBA_IODIAGPS_START_SEC_CONFIG_DATA_POSTBUILD_8
// Define here the START section where this module specific section should be mapped to
# define BSW_START_SEC_CONST_8

#elif defined (RBA_IODIAGPS_STOP_SEC_CONFIG_DATA_POSTBUILD_8)
# undef        RBA_IODIAGPS_STOP_SEC_CONFIG_DATA_POSTBUILD_8
// Define here the STOP section where this module specific section should be mapped to
# define BSW_STOP_SEC_CONST_8


#elif defined (RBA_IODIAGPS_START_SEC_CONFIG_DATA_POSTBUILD_16)
# undef        RBA_IODIAGPS_START_SEC_CONFIG_DATA_POSTBUILD_16
// Define here the START section where this module specific section should be mapped to
# define BSW_START_SEC_CONST_16

#elif defined (RBA_IODIAGPS_STOP_SEC_CONFIG_DATA_POSTBUILD_16)
# undef        RBA_IODIAGPS_STOP_SEC_CONFIG_DATA_POSTBUILD_16
// Define here the STOP section where this module specific section should be mapped to
# define BSW_STOP_SEC_CONST_16


/* rba_IoDiagPs pre-compile configuration data structures */
#elif defined (RBA_IODIAGPS_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED)
# undef        RBA_IODIAGPS_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
// Define here the START section where this module specific section should be mapped to
# define BSW_START_SEC_CONST_UNSPECIFIED

#elif defined (RBA_IODIAGPS_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED)
# undef        RBA_IODIAGPS_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
// Define here the STOP section where this module specific section should be mapped to
# define BSW_STOP_SEC_CONST_UNSPECIFIED


/* rba_IoDiagPs post-build configuration data structures */
#elif defined (RBA_IODIAGPS_START_SEC_CONFIG_DATA_UNSPECIFIED)
# undef        RBA_IODIAGPS_START_SEC_CONFIG_DATA_UNSPECIFIED
// Define here the START section where this module specific section should be mapped to
# define BSW_START_SEC_CONST_UNSPECIFIED

#elif defined (RBA_IODIAGPS_STOP_SEC_CONFIG_DATA_UNSPECIFIED)
# undef        RBA_IODIAGPS_STOP_SEC_CONFIG_DATA_UNSPECIFIED
// Define here the STOP section where this module specific section should be mapped to
# define BSW_STOP_SEC_CONST_UNSPECIFIED


/* rba_IoDiagPs RAM structures that shall be cleared on reset */
#elif defined (RBA_IODIAGPS_START_SEC_CONST_UNSPECIFIED)
# undef        RBA_IODIAGPS_START_SEC_CONST_UNSPECIFIED
// Define here the START section where this module specific section should be mapped to
# define BSW_START_SEC_CONST_UNSPECIFIED

#elif defined (RBA_IODIAGPS_STOP_SEC_CONST_UNSPECIFIED)
# undef        RBA_IODIAGPS_STOP_SEC_CONST_UNSPECIFIED
// Define here the STOP section where this module specific section should be mapped to
# define BSW_STOP_SEC_CONST_UNSPECIFIED


/* rba_IoDiagPs structures that are under special observation of the monitoring and shall be cleared on reset */
#elif defined (RBA_IODIAGPS_START_SEC_PBS_CLEARED_UNSPECIFIED)
# undef        RBA_IODIAGPS_START_SEC_PBS_CLEARED_UNSPECIFIED
// Define here the START section where this module specific section should be mapped to
# define BSW_START_SEC_VAR_PBS_CLEARED_UNSPECIFIED

#elif defined (RBA_IODIAGPS_STOP_SEC_PBS_CLEARED_UNSPECIFIED)
# undef        RBA_IODIAGPS_STOP_SEC_PBS_CLEARED_UNSPECIFIED
// Define here the STOP section where this module specific section should be mapped to
# define BSW_STOP_SEC_VAR_PBS_CLEARED_UNSPECIFIED


/* rba_IoDiagPs cleared variables */
#elif defined (RBA_IODIAGPS_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED)
# undef        RBA_IODIAGPS_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
// Define here the START section where this module specific section should be mapped to
# define BSW_START_SEC_VAR_CLEARED_UNSPECIFIED
// NOTE: Section RAM0 is mainly for the access of scheduled functions
//       Section RAM1 is mainly for the access of ASW called service functions

#elif defined (RBA_IODIAGPS_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED)
# undef        RBA_IODIAGPS_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
// Define here the STOP section where this module specific section should be mapped to
# define BSW_STOP_SEC_VAR_CLEARED_UNSPECIFIED
// NOTE: Section RAM0 is mainly for the access of scheduled functions
//       Section RAM1 is mainly for the access of ASW called service functions


/* rba_IoDiagPs Code */
#elif defined (RBA_IODIAGPS_START_SEC_CODE)
# undef        RBA_IODIAGPS_START_SEC_CODE
// Define here the START section where this module specific section should be mapped to
# define BSW_START_SEC_CODE

#elif defined (RBA_IODIAGPS_STOP_SEC_CODE)
# undef        RBA_IODIAGPS_STOP_SEC_CODE
// Define here the STOP section where this module specific section should be mapped to
# define BSW_STOP_SEC_CODE


/* rba_IoDiagPs Code Slow */
#elif defined (RBA_IODIAGPS_START_SEC_CODE_SLOW)
# undef        RBA_IODIAGPS_START_SEC_CODE_SLOW
// Define here the START section where this module specific section should be mapped to
# define BSW_START_SEC_CODE

#elif defined (RBA_IODIAGPS_STOP_SEC_CODE_SLOW)
# undef        RBA_IODIAGPS_STOP_SEC_CODE_SLOW
// Define here the STOP section where this module specific section should be mapped to
# define BSW_STOP_SEC_CODE


#else
# error "rba_IoDiagPs_Cfg_MemMap.h: No valid section define found."

#endif /* START_WITH_IF */

#include "Bsw_MemMap.h"

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.6.0.0; 0     16.12.2014 MCH1FE
 *   CSCRM00744678
 * 
 * AR40.4.1.0; 0     29.04.2014 MCH1FE
 *   AR40.4.1.0
 * 
 * AR40.3.1.0; 0     27.09.2013 UNS2SI
 *   Introduction of new memmap concept
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:rba_IoDiagPs_Cfg_MemMap$
 **********************************************************************************************************************
</BASDKey>*/

