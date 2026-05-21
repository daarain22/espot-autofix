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
* $Namespace_:\Comp\rba_IoDiagHbr$
* $Class_____:H$
* $Name______:rba_IoDiagHbr_Cfg_MemMap$
* $Variant___:AR40.6.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/


#if defined (START_WITH_IF)

/* RBA_IODIAGHBR Const (ROM): unspecified size */
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against multiple inclusion intended */
#elif defined (RBA_IODIAGHBR_START_SEC_CONST_UNSPECIFIED)
# undef      RBA_IODIAGHBR_START_SEC_CONST_UNSPECIFIED
// Define here the START section where this module specific section should be mapped to
# define BSW_START_SEC_CONST_UNSPECIFIED

#elif defined (RBA_IODIAGHBR_STOP_SEC_CONST_UNSPECIFIED)
# undef      RBA_IODIAGHBR_STOP_SEC_CONST_UNSPECIFIED
// Define here the STOP section where this module specific section should be mapped to
# define BSW_STOP_SEC_CONST_UNSPECIFIED


/* RBA_IODIAGHBR Config Data (ROM): unspecified size */
#elif defined (RBA_IODIAGHBR_START_SEC_CONFIG_DATA_UNSPECIFIED)
# undef      RBA_IODIAGHBR_START_SEC_CONFIG_DATA_UNSPECIFIED
// Define here the START section where this module specific section should be mapped to
# define BSW_START_SEC_CONST_UNSPECIFIED

#elif defined (RBA_IODIAGHBR_STOP_SEC_CONFIG_DATA_UNSPECIFIED)
# undef      RBA_IODIAGHBR_STOP_SEC_CONFIG_DATA_UNSPECIFIED
// Define here the STOP section where this module specific section should be mapped to
# define BSW_STOP_SEC_CONST_UNSPECIFIED


/* RBA_IODIAGHBR Post Build Config Data (ROM): 8 bit size */
#elif defined (RBA_IODIAGHBR_START_SEC_CONFIG_DATA_POSTBUILD_8)
# undef      RBA_IODIAGHBR_START_SEC_CONFIG_DATA_POSTBUILD_8
// Define here the START section where this module specific section should be mapped to
# define BSW_START_SEC_CONST_8

#elif defined (RBA_IODIAGHBR_STOP_SEC_CONFIG_DATA_POSTBUILD_8)
# undef      RBA_IODIAGHBR_STOP_SEC_CONFIG_DATA_POSTBUILD_8
// Define here the STOP section where this module specific section should be mapped to
# define BSW_STOP_SEC_CONST_8


/* RBA_IODIAGHBR Post Build Config Data (ROM): 16 bit size */
#elif defined (RBA_IODIAGHBR_START_SEC_CONFIG_DATA_POSTBUILD_16)
# undef      RBA_IODIAGHBR_START_SEC_CONFIG_DATA_POSTBUILD_16
// Define here the START section where this module specific section should be mapped to
# define BSW_START_SEC_CONST_16

#elif defined (RBA_IODIAGHBR_STOP_SEC_CONFIG_DATA_POSTBUILD_16)
# undef      RBA_IODIAGHBR_STOP_SEC_CONFIG_DATA_POSTBUILD_16
// Define here the STOP section where this module specific section should be mapped to
# define BSW_STOP_SEC_CONST_16


/* RBA_IODIAGHBR Post Build Config Data (ROM): unspecified size */
#elif defined (RBA_IODIAGHBR_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED)
# undef      RBA_IODIAGHBR_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
// Define here the START section where this module specific section should be mapped to
# define BSW_START_SEC_CONST_UNSPECIFIED

#elif defined (RBA_IODIAGHBR_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED)
# undef      RBA_IODIAGHBR_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
// Define here the STOP section where this module specific section should be mapped to
# define BSW_STOP_SEC_CONST_UNSPECIFIED


/* RBA_IODIAGHBR structures that under special observation of the monitoring and shall be cleared on reset */
#elif defined (RBA_IODIAGHBR_START_SEC_PBS_CLEARED_UNSPECIFIED)
# undef      RBA_IODIAGHBR_START_SEC_PBS_CLEARED_UNSPECIFIED
// Define here the START section where this module specific section should be mapped to
# define BSW_START_SEC_VAR_PBS_CLEARED_UNSPECIFIED

#elif defined (RBA_IODIAGHBR_STOP_SEC_PBS_CLEARED_UNSPECIFIED)
# undef      RBA_IODIAGHBR_STOP_SEC_PBS_CLEARED_UNSPECIFIED
// Define here the STOP section where this module specific section should be mapped to
# define BSW_STOP_SEC_VAR_PBS_CLEARED_UNSPECIFIED


/* RBA_IODIAGHBR Variables (RAM) cleared to 0 after every reset: unspecified size */
#elif defined (RBA_IODIAGHBR_START_SEC_VAR_CLEARED_UNSPECIFIED)
# undef      RBA_IODIAGHBR_START_SEC_VAR_CLEARED_UNSPECIFIED
// Define here the START section where this module specific section should be mapped to
# define BSW_START_SEC_VAR_CLEARED_UNSPECIFIED
// NOTE: Section RAM0 is mainly for the access of scheduled functions
//       Section RAM1 is mainly for the access of ASW called service functions

#elif defined (RBA_IODIAGHBR_STOP_SEC_VAR_CLEARED_UNSPECIFIED)
# undef      RBA_IODIAGHBR_STOP_SEC_VAR_CLEARED_UNSPECIFIED
// Define here the STOP section where this module specific section should be mapped to
# define BSW_STOP_SEC_VAR_CLEARED_UNSPECIFIED
// NOTE: Section RAM0 is mainly for the access of scheduled functions
//       Section RAM1 is mainly for the access of ASW called service functions


/* RBA_IODIAGHBR Code */
#elif defined (RBA_IODIAGHBR_START_SEC_CODE)
# undef      RBA_IODIAGHBR_START_SEC_CODE
// Define here the START section where this module specific section should be mapped to
#define  BSW_START_SEC_CODE

#elif defined (RBA_IODIAGHBR_STOP_SEC_CODE)
# undef      RBA_IODIAGHBR_STOP_SEC_CODE
// Define here the STOP section where this module specific section should be mapped to
# define BSW_STOP_SEC_CODE


/* RBA_IODIAGHBR Slow Code */
#elif defined (RBA_IODIAGHBR_START_SEC_CODE_SLOW)
# undef      RBA_IODIAGHBR_START_SEC_CODE_SLOW
// Define here the START section where this module specific section should be mapped to
# define BSW_START_SEC_CODE

#elif defined (RBA_IODIAGHBR_STOP_SEC_CODE_SLOW)
# undef      RBA_IODIAGHBR_STOP_SEC_CODE_SLOW
// Define here the STOP section where this module specific section should be mapped to
# define BSW_STOP_SEC_CODE

#else
# error "rba_IoDiagHbr_Cfg_MemMap.h: No valid section define found."

#endif /* START_WITH_IF */

#include "Bsw_MemMap.h"

/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.6.0.0; 0     25.12.2014 KHL1HC
*   Support for relocation
* 
* AR40.4.1.0; 1     14.04.2014 KHL1HC
*   PBS update
* 
* AR40.4.1.0; 0     26.03.2014 KHL1HC
*   Update memmap for AR40.4.1.0
* 
* AR40.4.0.0; 0     19.12.2013 UNS2SI
*   Release of IoSrv AR40.4.0.0
* 
* AR40.3.1.0; 1     25.10.2013 UNS2SI
*   BASD Transfer E10/13, PreRelease
* 
* AR40.3.1.0; 0     27.09.2013 UNS2SI
*   Introduction of new memmap concept
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name______:rba_IoDiagHbr_Cfg_MemMap$
**********************************************************************************************************************
</BASDKey>*/
