/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *RBA_AMU_START_SEC_CODE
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

/* MR12 RULE 4.10 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
#ifndef RBA_AMU_ENABLE_MEMMAP
#   define RBA_AMU_ENABLE_MEMMAP     STD_ON
#endif
/**/
/* rba_Amu Code section */
#if defined RBA_AMU_START_SCTN_CODE_SLOW
#   undef RBA_AMU_START_SCTN_CODE_SLOW
#   if (RBA_AMU_ENABLE_MEMMAP == STD_ON)
#        define  BSW_START_SEC_CODE
#        include "Bsw_MemMap.h"
#    endif
#elif defined RBA_AMU_STOP_SCTN_CODE_SLOW
#   undef RBA_AMU_STOP_SCTN_CODE_SLOW
#   if (RBA_AMU_ENABLE_MEMMAP == STD_ON)
#        define  BSW_STOP_SEC_CODE
#        include "Bsw_MemMap.h"
#   endif
#elif defined RBA_AMU_START_SCTN_CODE_NORMAL
#   undef RBA_AMU_START_SCTN_CODE_NORMAL
#   if (RBA_AMU_ENABLE_MEMMAP == STD_ON)
#        define  BSW_START_SEC_CODE
#        include "Bsw_MemMap.h"
#   endif
#elif defined RBA_AMU_STOP_SCTN_CODE_NORMAL
#   undef RBA_AMU_STOP_SCTN_CODE_NORMAL
#   if (RBA_AMU_ENABLE_MEMMAP == STD_ON)
#        define  BSW_STOP_SEC_CODE
#        include "Bsw_MemMap.h"
#   endif
#elif defined RBA_AMU_START_SCTN_CODE_FAST
#   undef RBA_AMU_START_SCTN_CODE_FAST
#   if (RBA_AMU_ENABLE_MEMMAP == STD_ON)
#        define  BSW_START_SEC_CODE
#        include "Bsw_MemMap.h"
#   endif
#elif defined RBA_AMU_STOP_SCTN_CODE_FAST
#   undef RBA_AMU_STOP_SCTN_CODE_FAST
#   if (RBA_AMU_ENABLE_MEMMAP == STD_ON)
#        define  BSW_STOP_SEC_CODE
#        include "Bsw_MemMap.h"
#   endif
/* rba_Amu const 8 */
#elif defined RBA_AMU_START_SCTN_CONST_8
#   undef RBA_AMU_START_SCTN_CONST_8
#   if (RBA_AMU_ENABLE_MEMMAP == STD_ON)
#        define BSW_START_SEC_CONST_8
#        include "Bsw_MemMap.h"
#   endif
#elif defined RBA_AMU_STOP_SCTN_CONST_8
#   undef RBA_AMU_STOP_SCTN_CONST_8
#   if (RBA_AMU_ENABLE_MEMMAP == STD_ON)
#        define BSW_STOP_SEC_CONST_8
#        include "Bsw_MemMap.h"
#   endif
#elif defined RBA_AMU_START_SCTN_CONST_32
#   undef RBA_AMU_START_SCTN_CONST_32
#   if (RBA_AMU_ENABLE_MEMMAP == STD_ON)
#        define BSW_START_SEC_CONST_32
#        include "Bsw_MemMap.h"
#   endif
#elif defined RBA_AMU_STOP_SCTN_CONST_32
#   undef RBA_AMU_STOP_SCTN_CONST_32
#   if (RBA_AMU_ENABLE_MEMMAP == STD_ON)
#        define BSW_STOP_SEC_CONST_32
#        include "Bsw_MemMap.h"
#   endif
#elif defined RBA_AMU_START_SCTN_CONST_64
#   undef RBA_AMU_START_SCTN_CONST_64
#   if (RBA_AMU_ENABLE_MEMMAP == STD_ON)
#        define BSW_START_SEC_CALIB_64
#        include "Bsw_MemMap.h"
#   endif
#elif defined RBA_AMU_STOP_SCTN_CONST_64
#   undef RBA_AMU_STOP_SCTN_CONST_64
#   if (RBA_AMU_ENABLE_MEMMAP == STD_ON)
#        define BSW_STOP_SEC_CALIB_64
#        include "Bsw_MemMap.h"
#   endif

/* rba_Amu const unspecified size*/
#elif defined RBA_AMU_START_SEC_CONST_UNSPECIFIED
#   undef    RBA_AMU_START_SEC_CONST_UNSPECIFIED
#   if (RBA_AMU_ENABLE_MEMMAP == STD_ON)
#        define BSW_START_SEC_CONST_UNSPECIFIED
#        include "Bsw_MemMap.h"
#   endif
#elif defined RBA_AMU_STOP_SEC_CONST_UNSPECIFIED
#   undef    RBA_AMU_STOP_SEC_CONST_UNSPECIFIED
#   if (RBA_AMU_ENABLE_MEMMAP == STD_ON)
#        define BSW_STOP_SEC_CONST_UNSPECIFIED
#        include "Bsw_MemMap.h"
#   endif
/* rba_Amu variable : 16 bit size init*/
#elif defined RBA_AMU_START_SEC_VAR_INIT_16
#   undef RBA_AMU_START_SEC_VAR_INIT_16
#   if (RBA_AMU_ENABLE_MEMMAP == STD_ON)
#        define BSW_START_SEC_RAM0_INIT_16
#        include "Bsw_MemMap.h"
#   endif
#elif defined RBA_AMU_STOP_SEC_VAR_INIT_16
#   undef RBA_AMU_STOP_SEC_VAR_INIT_16
#   if (RBA_AMU_ENABLE_MEMMAP == STD_ON)
#       define BSW_STOP_SEC_RAM0_INIT_16
#       include "Bsw_MemMap.h"
#   endif
/* rba_Amu variable : 32 bit size init*/
#elif defined RBA_AMU_START_SEC_VAR_INIT_32
#   undef RBA_AMU_START_SEC_VAR_INIT_32
#   if (RBA_AMU_ENABLE_MEMMAP == STD_ON)
#       define BSW_START_SEC_RAM1_INIT_32
#       include "Bsw_MemMap.h"
#   endif
#elif defined RBA_AMU_STOP_SEC_VAR_INIT_32
#   undef RBA_AMU_STOP_SEC_VAR_INIT_32
#   if (RBA_AMU_ENABLE_MEMMAP == STD_ON)
#       define BSW_STOP_SEC_RAM1_INIT_32
#       include "Bsw_MemMap.h"
#   endif
/* rba_Amu variable : size unspecified*/
#elif defined RBA_AMU_START_SEC_VAR_CLEARED_UNSPECIFIED
#   undef RBA_AMU_START_SEC_VAR_CLEARED_UNSPECIFIED
#   if (RBA_AMU_ENABLE_MEMMAP == STD_ON)
#       define BSW_START_SEC_RAM0_CLEARED_UNSPECIFIED
#       include "Bsw_MemMap.h"
#   endif
#elif defined RBA_AMU_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#   undef RBA_AMU_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#   if (RBA_AMU_ENABLE_MEMMAP == STD_ON)
#       define BSW_STOP_SEC_RAM0_CLEARED_UNSPECIFIED
#       include "Bsw_MemMap.h"
#   endif




/* rba_Amu variable : size unspecified*/
#elif defined RBA_AMU_START_RAM1_CLEARED_UNSPECIFIED
#   undef RBA_AMU_START_RAM1_CLEARED_UNSPECIFIED
#   if (RBA_AMU_ENABLE_MEMMAP == STD_ON)
#        define BSW_START_SEC_RAM1_CLEARED_UNSPECIFIED
#        include "Bsw_MemMap.h"
#   endif
#elif defined RBA_AMU_STOP_RAM1_CLEARED_UNSPECIFIED
#   undef RBA_AMU_STOP_RAM1_CLEARED_UNSPECIFIED
#   if (RBA_AMU_ENABLE_MEMMAP == STD_ON)
#        define BSW_STOP_SEC_RAM1_CLEARED_UNSPECIFIED
#        include "Bsw_MemMap.h"
#   endif
/* rba_Amu variable : size unspecified*/
#elif defined RBA_AMU_START_RAM2_CLEARED_UNSPECIFIED
#   undef RBA_AMU_START_RAM2_CLEARED_UNSPECIFIED
#   if (RBA_AMU_ENABLE_MEMMAP == STD_ON)
#        define BSW_START_SEC_RAM2_CLEARED_UNSPECIFIED
#        include "Bsw_MemMap.h"
#   endif
#elif defined RBA_AMU_STOP_RAM2_CLEARED_UNSPECIFIED
#   undef RBA_AMU_STOP_RAM2_CLEARED_UNSPECIFIED
#   if (RBA_AMU_ENABLE_MEMMAP == STD_ON)
#        define BSW_STOP_SEC_RAM2_CLEARED_UNSPECIFIED
#        include "Bsw_MemMap.h"
#   endif




/* rba_Amu variable : size unspecified*/
#elif defined RBA_AMU_START_RAM2_CLEARED_32
#   undef RBA_AMU_START_RAM2_CLEARED_32
#   if (RBA_AMU_ENABLE_MEMMAP == STD_ON)
#        define BSW_START_SEC_RAM2_CLEARED_32
#        include "Bsw_MemMap.h"
#   endif
#elif defined RBA_AMU_STOP_RAM2_CLEARED_32
#   undef RBA_AMU_STOP_RAM2_CLEARED_32
#   if (RBA_AMU_ENABLE_MEMMAP == STD_ON)
#        define BSW_STOP_SEC_RAM2_CLEARED_32
#        include "Bsw_MemMap.h"
#   endif


/* rba_Amu variable : AMU Ram size 4 Byte*/
#elif defined RBA_AMU_START_SEC_VAR_CLEARED_32
#   undef RBA_AMU_START_SEC_VAR_CLEARED_32
#   if (RBA_AMU_ENABLE_MEMMAP == STD_ON)
#        define BSW_START_SEC_SYSRAM_CLEARED_32
#        include "Bsw_MemMap.h"
#   endif
#elif defined RBA_AMU_STOP_SEC_VAR_CLEARED_32
#   undef RBA_AMU_STOP_SEC_VAR_CLEARED_32
#   if (RBA_AMU_ENABLE_MEMMAP == STD_ON)
#        define BSW_STOP_SEC_SYSRAM_CLEARED_32
#        include "Bsw_MemMap.h"
#   endif
/* rba_Amu variable : AMU Ram size unspecified*/
#elif defined RBA_AMU_START_SEC_DEFAULT_SYSRAM_CLEARED_UNSPECIFIED
#   undef RBA_AMU_START_SEC_DEFAULT_SYSRAM_CLEARED_UNSPECIFIED
#   if (RBA_AMU_ENABLE_MEMMAP == STD_ON)
#        define BSW_START_SEC_SYSRAM_CLEARED_UNSPECIFIED
#        include "Bsw_MemMap.h"
#   endif
#elif defined RBA_AMU_STOP_SEC_DEFAULT_SYSRAM_CLEARED_UNSPECIFIED
#   undef RBA_AMU_STOP_SEC_DEFAULT_SYSRAM_CLEARED_UNSPECIFIED
#   if (RBA_AMU_ENABLE_MEMMAP == STD_ON)
#        define BSW_STOP_SEC_SYSRAM_CLEARED_UNSPECIFIED
#        include "Bsw_MemMap.h"
#   endif
/*LinkerLabel */
#elif defined RBA_AMU_START_SEC_LABEL_ONLY
#   undef RBA_AMU_START_SEC_LABEL_ONLY
#   if (RBA_AMU_ENABLE_MEMMAP == STD_ON)
#        define BSW_START_SEC_LABEL_ONLY
#        include "Bsw_MemMap.h"
#   endif
#elif defined RBA_AMU_STOP_SEC_LABEL_ONLY
#   undef RBA_AMU_STOP_SEC_LABEL_ONLY
#   if (RBA_AMU_ENABLE_MEMMAP == STD_ON)
#        define BSW_STOP_SEC_LABEL_ONLY
#        include "Bsw_MemMap.h"
#   endif
#else
    #error "rba_Amu_MemMap.h: unknown MemMap define "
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
