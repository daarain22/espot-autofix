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
* $Namespace_:\Development\Dev_MVC_B$
* $Class_____:H$
* $Name______:rba_IoSigStm_Cfg_MemMap$
* $Variant___:14.09.00_COMMON$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#if defined (START_WITH_IF)

/* RBA_IOSIGSTM post-build configuration data structures */
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against multiple inclusion intended */
#elif defined (RBA_IOSIGSTM_START_SEC_CONFIG_DATA_POSTBUILD_8)
# undef        RBA_IOSIGSTM_START_SEC_CONFIG_DATA_POSTBUILD_8
// Define here the START section where this module specific section should be mapped to
# define BSW_START_SEC_DEFAULT_CONST_8

#elif defined (RBA_IOSIGSTM_STOP_SEC_CONFIG_DATA_POSTBUILD_8)
# undef        RBA_IOSIGSTM_STOP_SEC_CONFIG_DATA_POSTBUILD_8
// Define here the STOP section where this module specific section should be mapped to
# define BSW_STOP_SEC_DEFAULT_CONST_8


/* RBA_IOSIGSTM post-build configuration data structures */
#elif defined (RBA_IOSIGSTM_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED)
# undef        RBA_IOSIGSTM_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
// Define here the START section where this module specific section should be mapped to
# define BSW_START_SEC_DEFAULT_CONST_UNSPECIFIED

#elif defined (RBA_IOSIGSTM_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED)
# undef        RBA_IOSIGSTM_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
// Define here the STOP section where this module specific section should be mapped to
# define BSW_STOP_SEC_DEFAULT_CONST_UNSPECIFIED


/* RBA_IOSIGSTM Unspecified cleared post build section RAM: unspecified size */
#elif defined (RBA_IOSIGSTM_START_SEC_PBS_CLEARED_UNSPECIFIED)
# undef      RBA_IOSIGSTM_START_SEC_PBS_CLEARED_UNSPECIFIED
// Define here the START section where this module specific section should be mapped to
# define BSW_START_SEC_DEFAULT_PBS_CLEARED_UNSPECIFIED

#elif defined (RBA_IOSIGSTM_STOP_SEC_PBS_CLEARED_UNSPECIFIED)
# undef      RBA_IOSIGSTM_STOP_SEC_PBS_CLEARED_UNSPECIFIED
// Define here the STOP section where this module specific section should be mapped to
# define BSW_STOP_SEC_DEFAULT_PBS_CLEARED_UNSPECIFIED



/* RBA_IOSIGSTM Code */
#elif defined (RBA_IOSIGSTM_START_SEC_CODE)
# undef        RBA_IOSIGSTM_START_SEC_CODE
// Define here the START section where this module specific section should be mapped to
# define BSW_START_SEC_DEFAULT_CODE

#elif defined (RBA_IOSIGSTM_STOP_SEC_CODE)
# undef        RBA_IOSIGSTM_STOP_SEC_CODE
// Define here the STOP section where this module specific section should be mapped to
# define BSW_STOP_SEC_DEFAULT_CODE


#else
#error "rba_IoSigStm_Cfg_MemMap.h: No valid section define found."

#endif /* START_WITH_IF */

#include "Bsw_MemMap.h"

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * 14.09.00_COMMON; 0     26.08.2014 NNR6KOR
 *   GIT to BASD Transfer:
 *   Tag: BASD_TRANSFER_14.09.00_#1
 *   SHA1 Id: 5149885dabb89dcf8fd64b2a2b44194e48864615
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:rba_IoSigStm_Cfg_MemMap$
 **********************************************************************************************************************
</BASDKey>*/

