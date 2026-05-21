/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2013. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Misc\rba_IoSigIfAdapt$
 * $Class_____:H$
 * $Name______:rba_IoSigIfAdapt_MemMap$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

#if defined (START_WITH_IF)

/* rba_IoSigIfAdapt Variables (RAM) that shall be cleared on reset: unspecified size */
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against multiple inclusion intended */
#elif defined (RBA_IOSIGIFADAPT_START_SEC_VAR_CLEARED_UNSPECIFIED)
# undef        RBA_IOSIGIFADAPT_START_SEC_VAR_CLEARED_UNSPECIFIED
// Define here the START section where this module specific section should be mapped to
# define BSW_START_SEC_VAR_CLEARED_UNSPECIFIED
// NOTE: Section RAM0 is mainly for the access of scheduled functions
//       Section RAM1 is mainly for the access of ASW called service functions

#elif defined (RBA_IOSIGIFADAPT_STOP_SEC_VAR_CLEARED_UNSPECIFIED)
# undef        RBA_IOSIGIFADAPT_STOP_SEC_VAR_CLEARED_UNSPECIFIED
// Define here the STOP section where this module specific section should be mapped to
# define BSW_STOP_SEC_VAR_CLEARED_UNSPECIFIED
// NOTE: Section RAM0 is mainly for the access of scheduled functions
//       Section RAM1 is mainly for the access of ASW called service functions


/* rba_IoSigIfAdapt Calibration Variables (RAM) that shall be initialzed on reset: unspecified size */
#elif defined (RBA_IOSIGIFADAPT_START_SEC_INTERNAL_VAR_INIT_UNSPECIFIED)
# undef        RBA_IOSIGIFADAPT_START_SEC_INTERNAL_VAR_INIT_UNSPECIFIED
// Define here the START section where this module specific section should be mapped to
# define BSW_START_SEC_VAR_INIT_UNSPECIFIED
// NOTE: Section RAM0 is mainly for the access of scheduled functions
//       Section RAM1 is mainly for the access of ASW called service functions

#elif defined (RBA_IOSIGIFADAPT_STOP_SEC_INTERNAL_VAR_INIT_UNSPECIFIED)
# undef        RBA_IOSIGIFADAPT_STOP_SEC_INTERNAL_VAR_INIT_UNSPECIFIED
// Define here the STOP section where this module specific section should be mapped to
# define BSW_STOP_SEC_VAR_INIT_UNSPECIFIED
// NOTE: Section RAM0 is mainly for the access of scheduled functions
//       Section RAM1 is mainly for the access of ASW called service functions


/* rba_IoSigIfAdapt Const (ROM): 32 bit size*/
#elif defined (RBA_IOSIGIFADAPT_START_SEC_CONST_32)
# undef        RBA_IOSIGIFADAPT_START_SEC_CONST_32
// Define here the START section where this module specific section should be mapped to
# define BSW_START_SEC_CONST_32

#elif defined (RBA_IOSIGIFADAPT_STOP_SEC_CONST_32)
# undef        RBA_IOSIGIFADAPT_STOP_SEC_CONST_32
// Define here the STOP section where this module specific section should be mapped to
# define BSW_STOP_SEC_CONST_32


/* rba_IoSigIfAdapt Config Data (ROM): unspecified size */
#elif defined (RBA_IOSIGIFADAPT_START_SEC_CONFIG_DATA_UNSPECIFIED)
# undef        RBA_IOSIGIFADAPT_START_SEC_CONFIG_DATA_UNSPECIFIED
// Define here the START section where this module specific section should be mapped to
# define BSW_START_SEC_CONST_UNSPECIFIED

#elif defined (RBA_IOSIGIFADAPT_STOP_SEC_CONFIG_DATA_UNSPECIFIED)
# undef        RBA_IOSIGIFADAPT_STOP_SEC_CONFIG_DATA_UNSPECIFIED
// Define here the STOP section where this module specific section should be mapped to
# define BSW_STOP_SEC_CONST_UNSPECIFIED


/* rba_IoSigIfAdapt Code */
#elif defined (RBA_IOSIGIFADAPT_START_SEC_CODE)
# undef        RBA_IOSIGIFADAPT_START_SEC_CODE
// Define here the START section where this module specific section should be mapped to
# define BSW_START_SEC_CODE

#elif defined (RBA_IOSIGIFADAPT_STOP_SEC_CODE)
# undef        RBA_IOSIGIFADAPT_STOP_SEC_CODE
// Define here the STOP section where this module specific section should be mapped to
# define BSW_STOP_SEC_CODE


/* rba_IoSigIfAdapt Callout Code*/
#elif defined (RBA_IOSIGIFADAPT_START_SEC_CALLOUT_CODE)
# undef        RBA_IOSIGIFADAPT_START_SEC_CALLOUT_CODE
// Define here the START section where this module specific section should be mapped to
# define BSW_START_SEC_CODE

#elif defined (RBA_IOSIGIFADAPT_STOP_SEC_CALLOUT_CODE)
# undef        RBA_IOSIGIFADAPT_STOP_SEC_CALLOUT_CODE
// Define here the STOP section where this module specific section should be mapped to
# define BSW_STOP_SEC_CODE


#else
# error "rba_IoSigIfAdapt_MemMap.h: No valid section define found."

#endif /* START_WITH_IF */

// QAC: Suppress WARNING: <=6=(388) [L] #include causes nesting to exceed 15 levels.
// QAC: Reason: QAC CCB decided to remove this rule from CDG rule set.
// PRQA S 388 1
#include "Bsw_MemMap.h"

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.6.0.0; 0     08.01.2015 UNS2SI
 *   Memory sections changed to generic memory sections.
 * 
 * AR40.4.0.0; 0     13.01.2014 UNS2SI
 *   Correction of cchecker finding.
 * 
 * AR40.3.1.0; 1     25.09.2013 UNS2SI
 *   Implementation of review findings
 * 
 * AR40.3.1.0; 0     23.09.2013 UNS2SI
 *   CSCRM00561704 [IoSrv][IoSigIfAdapt] Provide a MemMap header for each COMP 
 *   (AR4.0.x) with default configuration for TC27/JDP57
 * 
 * AR40.3.0.0; 0     18.07.2013 UNS2SI
 *   Conf Update
 * 
 * AR40.1.1.0; 0     01.10.2012 UNS2SI
 *   GIT-BASD Transfer E9/12
 * 
 * AR40.1.0.0; 0     20.06.2012 ZAM1FE
 *   
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:rba_IoSigIfAdapt_MemMap$
 **********************************************************************************************************************
</BASDKey>*/
