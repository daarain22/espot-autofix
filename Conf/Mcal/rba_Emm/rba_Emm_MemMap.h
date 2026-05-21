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
 * $Namespace_:\Comp\rba_Emm$
 * $Class_____:H$
 * $Name______:rba_Emm_MemMap$
 * $Variant___:AR40.4.0.0_COMMON$
 * $Revision__:1$
 **********************************************************************************************************************
</BASDKey>*/

/*
 * rba_Emm_MemMap.h
 *
 *  Created on: 10.09.2013
 *      Author: sba1fe
 */
#ifndef RBA_EMM_ACTIVATE_SW_RECOVERABLE_MODE
#define RBA_EMM_ACTIVATE_SW_RECOVERABLE_MODE
#endif

/* rba_Emm_MemMap.h for AUTOSAR Memory Mapping R4.0 Rev 3 */
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
#ifndef RBA_EMM_ENABLE_MEMMAP
#   define RBA_EMM_ENABLE_MEMMAP     STD_ON
#endif
/**/
// rba_Emm slow code section (initialization)
#if defined     RBA_EMM_START_SEC_SLOW_CODE                             // for slow code section (initialization)
#   if (RBA_EMM_ENABLE_MEMMAP == STD_ON)
#       define  BSW_START_SEC_DEFAULT_CODE
#       include "Bsw_MemMap.h"
#   endif
#   undef       RBA_EMM_START_SEC_SLOW_CODE
#   undef MEMMAP_ERROR
#elif defined   RBA_EMM_STOP_SEC_SLOW_CODE
#   if (RBA_EMM_ENABLE_MEMMAP == STD_ON)
#       define  BSW_STOP_SEC_DEFAULT_CODE
#       include "Bsw_MemMap.h"
#   endif
#   undef       RBA_EMM_STOP_SEC_SLOW_CODE
#   undef MEMMAP_ERROR
#elif defined RBA_EMM_START_SEC_DEFAULT_CODE                              // for default code
#   if (RBA_EMM_ENABLE_MEMMAP == STD_ON)
#       define BSW_START_SEC_DEFAULT_CODE
#       include "Bsw_MemMap.h"
#   endif
#   undef RBA_EMM_START_SEC_DEFAULT_CODE
#   undef MEMMAP_ERROR
#elif defined RBA_EMM_STOP_SEC_DEFAULT_CODE
#   if (RBA_EMM_ENABLE_MEMMAP == STD_ON)
#       define BSW_STOP_SEC_DEFAULT_CODE
#       include "Bsw_MemMap.h"
#   endif
#   undef RBA_EMM_STOP_SEC_DEFAULT_CODE
#   undef MEMMAP_ERROR
#elif defined RBA_EMM_START_SEC_DEFAULT_CONST                           // for example constants
#   if (RBA_EMM_ENABLE_MEMMAP == STD_ON)
#       define BSW_START_SEC_DEFAULT_CONST_32
#       include "Bsw_MemMap.h"
#   endif
#   undef RBA_EMM_START_SEC_DEFAULT_CONST
#   undef MEMMAP_ERROR
#elif defined RBA_EMM_STOP_SEC_DEFAULT_CONST
#   if (RBA_EMM_ENABLE_MEMMAP == STD_ON)
#       define BSW_STOP_SEC_DEFAULT_CONST_32
#       include "Bsw_MemMap.h"
#   endif
#   undef RBA_EMM_STOP_SEC_DEFAULT_CONST
#   undef MEMMAP_ERROR

#elif defined RBA_EMM_START_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED        // for vars called by my self
#   if (RBA_EMM_ENABLE_MEMMAP == STD_ON)
#       define BSW_START_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
#       include "Bsw_MemMap.h"
#   endif
#   undef RBA_EMM_START_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
#   undef MEMMAP_ERROR
#elif defined RBA_EMM_STOP_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
#   if (RBA_EMM_ENABLE_MEMMAP == STD_ON)
#       define BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
#       include "Bsw_MemMap.h"
#   endif
#   undef RBA_EMM_STOP_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
#   undef MEMMAP_ERROR

#elif defined RBA_EMM_START_SEC_DEFAULT_RAM1_CLEARED_UNSPECIFIED        // for vars called from user
#   if (RBA_EMM_ENABLE_MEMMAP == STD_ON)
#       define BSW_START_SEC_DEFAULT_RAM1_CLEARED_UNSPECIFIED
#       include "Bsw_MemMap.h"
#   endif
#   undef RBA_EMM_START_SEC_DEFAULT_RAM1_CLEARED_UNSPECIFIED
#   undef MEMMAP_ERROR
#elif defined RBA_EMM_STOP_SEC_DEFAULT_RAM1_CLEARED_UNSPECIFIED
#   if (RBA_EMM_ENABLE_MEMMAP == STD_ON)
#       define BSW_STOP_SEC_DEFAULT_RAM1_CLEARED_UNSPECIFIED
#       include "Bsw_MemMap.h"
#   endif
#   undef RBA_EMM_STOP_SEC_DEFAULT_RAM1_CLEARED_UNSPECIFIED
#   undef MEMMAP_ERROR

/* EMM specific MemMap for Safety APIs */
#elif defined RBA_EMM_START_SEC_API_CODE     // BSW_START_SEC_CODE
#   if (RBA_EMM_ENABLE_MEMMAP == STD_ON)
#       if (defined(MCU_RB_MACHINE_FAM))
#           if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
                /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
#               pragma section ".text_vle.Mo_CodeCyclicCheck" axv       /*".text_vle.bsw" axv*/
#           else
#               pragma section ".text.Mo_CodeCyclicCheck" ax            /*".text.bsw" ax*/
#           endif
#       else
#           error MCU_RB_MACHINE_FAM undefined
#       endif
#   endif
#   undef RBA_EMM_START_SEC_API_CODE
#elif defined RBA_EMM_STOP_SEC_API_CODE    // BSW_STOP_SEC_CODE
#   if (RBA_EMM_ENABLE_MEMMAP == STD_ON)
#       pragma section
#   endif
#   undef RBA_EMM_STOP_SEC_API_CODE

#else
    #error   "Unknown MemMap define"

#endif







/* **************** */

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.4.0.0_COMMON; 1     19.01.2015 SBA1FE
 *   release
 * 
 * AR40.4.0.0_COMMON; 0     12.01.2015 SBA1FE
 *   release
 * 
 * AR40.2.1.0_COMMON; 0     17.04.2014 SBA1FE
 *   AR40.2.1.0 pre-release
 * 
 * AR40.1.2.0_COMMON; 0     24.10.2013 SBA1FE
 *   MemMap configuration header for rba_Emm
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:rba_Emm_MemMap$
 **********************************************************************************************************************
</BASDKey>*/
