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
 * $Namespace_:\Misc\rba_IoDiagAdapt$
 * $Class_____:H$
 * $Name______:rba_IoDiagAdapt_MemMap$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

#if defined (START_WITH_IF)

/* rba_IoDiagAdapt pre-compile configuration data structures */
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against multiple inclusion intended */
#elif defined (RBA_IODIAGADAPT_START_SEC_CONFIG_DATA_UNSPECIFIED)
# undef        RBA_IODIAGADAPT_START_SEC_CONFIG_DATA_UNSPECIFIED
// Define here the START section where this module specific section should be mapped to
# define BSW_START_SEC_CONST_UNSPECIFIED

#elif defined (RBA_IODIAGADAPT_STOP_SEC_CONFIG_DATA_UNSPECIFIED)
# undef        RBA_IODIAGADAPT_STOP_SEC_CONFIG_DATA_UNSPECIFIED
// Define here the STOP section where this module specific section should be mapped to
# define BSW_STOP_SEC_CONST_UNSPECIFIED


/* rba_IoDiagAdapt Code */
#elif defined (RBA_IODIAGADAPT_START_SEC_CODE)
# undef        RBA_IODIAGADAPT_START_SEC_CODE
// Define here the START section where this module specific section should be mapped to
# define BSW_START_SEC_CODE

#elif defined (RBA_IODIAGADAPT_STOP_SEC_CODE)
# undef        RBA_IODIAGADAPT_STOP_SEC_CODE
// Define here the STOP section where this module specific section should be mapped to
# define BSW_STOP_SEC_CODE


#else
# error "rba_IoDiagAdapt_MemMap.h: No valid section define found."

#endif /* START_WITH_IF */

#include "Bsw_MemMap.h"

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.6.0.0; 0     08.01.2015 UNS2SI
 *   Memory sections changed to generic memory sections.
 * 
 * AR40.5.2.0; 0     07.10.2014 MCH1FE
 *   CSCRM00722103
 * 
 * AR40.3.1.0; 0     27.09.2013 UNS2SI
 *   Monthly Sync (GIT-BASD-Transfer) E9/2013
 * 
 * AR40.2.2.0; 0     25.03.2013 UNS2SI
 *   BASD Transfer E3/2013
 * 
 * AR40.1.1.0; 1     01.10.2012 UNS2SI
 *   GIT-BASD Transfer E9/12
 * 
 * AR40.1.1.0; 0     31.08.2012 UNS2SI
 *   GIT-BASD Transfer E8/12
 * 
 * AR40.1.0.0; 1     25.07.2012 UNS2SI
 *   GIT-BASD Transfer E7/2012
 * 
 * AR40.1.0.0; 0     28.06.2012 ROG2SI
 *   
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:rba_IoDiagAdapt_MemMap$
 **********************************************************************************************************************
</BASDKey>*/

