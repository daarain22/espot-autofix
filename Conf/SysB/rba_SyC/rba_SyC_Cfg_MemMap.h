/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\rba_SyC$
* $Class_____:H$
* $Name______:rba_SyC_Cfg_MemMap$
* $Variant___:AR40.6.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/


// Note: the content of this file is depending on microcontroller and compiler and has to be adapted by the integrator

#ifndef RBA_SYC_MEMMAP_CFG_H_
#define RBA_SYC_MEMMAP_CFG_H_

//note: this area is protected against multiple includes


/* RBA_SYC_MEMMAP_CFG_H_ */
#endif


/* MISRA RULE 19.15 VIOLATION: the area below is _not_ protected against multiple includes
 * because this header have to be multiple time included with different options */
#ifdef RBA_SYC_MEMMAP_CHECK
    #undef RBA_SYC_MEMMAP_CHECK
#endif


/* ####################################################################################################
 *  RAM
 * ####################################################################################################
 */

/* =================================================================================================
 *  RAM areas which are cleared to 0 on every reset
 * =================================================================================================
 */

#ifdef RBA_SYC_START_SEC_VAR_CLEARED_16
    #undef RBA_SYC_START_SEC_VAR_CLEARED_16
    #define BSW_START_SEC_VAR_CLEARED_16
    #include "Bsw_MemMap.h"
    #define RBA_SYC_MEMMAP_CHECK
#endif

#ifdef RBA_SYC_STOP_SEC_VAR_CLEARED_16
    #undef RBA_SYC_STOP_SEC_VAR_CLEARED_16
    #define BSW_STOP_SEC_VAR_CLEARED_16
    #include "Bsw_MemMap.h"
    #define RBA_SYC_MEMMAP_CHECK
#endif

#ifdef RBA_SYC_START_SEC_VAR_CLEARED_UNSPECIFIED
    #undef RBA_SYC_START_SEC_VAR_CLEARED_UNSPECIFIED
    #define BSW_START_SEC_VAR_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #define RBA_SYC_MEMMAP_CHECK
#endif

#ifdef RBA_SYC_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #undef RBA_SYC_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #define BSW_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #define RBA_SYC_MEMMAP_CHECK
#endif


/* =================================================================================================
 *  RAM areas which are initialized on every reset
 * =================================================================================================
 */

#ifdef RBA_SYC_START_SEC_VAR_INIT_BOOLEAN
    #undef RBA_SYC_START_SEC_VAR_INIT_BOOLEAN
    #define BSW_START_SEC_VAR_INIT_8
    #include "Bsw_MemMap.h"
    #define RBA_SYC_MEMMAP_CHECK
#endif

#ifdef RBA_SYC_STOP_SEC_VAR_INIT_BOOLEAN
    #undef RBA_SYC_STOP_SEC_VAR_INIT_BOOLEAN
    #define BSW_STOP_SEC_VAR_INIT_8
    #include "Bsw_MemMap.h"
    #define RBA_SYC_MEMMAP_CHECK
#endif


#ifdef RBA_SYC_START_SEC_VAR_INIT_UNSPECIFIED
    #undef RBA_SYC_START_SEC_VAR_INIT_UNSPECIFIED
    #define BSW_START_SEC_VAR_INIT_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #define RBA_SYC_MEMMAP_CHECK
#endif

#ifdef RBA_SYC_STOP_SEC_VAR_INIT_UNSPECIFIED
    #undef RBA_SYC_STOP_SEC_VAR_INIT_UNSPECIFIED
    #define BSW_STOP_SEC_VAR_INIT_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #define RBA_SYC_MEMMAP_CHECK
#endif


#ifdef RBA_SYC_START_SEC_VAR_INIT_8
    #undef RBA_SYC_START_SEC_VAR_INIT_8
    #define BSW_START_SEC_VAR_INIT_8
    #include "Bsw_MemMap.h"
    #define RBA_SYC_MEMMAP_CHECK
#endif

#ifdef RBA_SYC_STOP_SEC_VAR_INIT_8
    #undef RBA_SYC_STOP_SEC_VAR_INIT_8
    #define BSW_STOP_SEC_VAR_INIT_8
    #include "Bsw_MemMap.h"
    #define RBA_SYC_MEMMAP_CHECK
#endif


/* =================================================================================================
 *  RAM areas which are only cleared on a power-on reset
 * =================================================================================================
 */

#ifdef RBA_SYC_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
    #undef RBA_SYC_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
    /* MISRA RULE 3.4 VIOLATION: The #pragma are needed to specify a memory section. */
    #pragma section ".bss.porst_clrd.ax" awB
    #define RBA_SYC_MEMMAP_CHECK
#endif

#ifdef RBA_SYC_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
    #undef RBA_SYC_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
    /* MISRA RULE 3.4 VIOLATION: The #pragma are needed to specify a memory section. */
    #pragma section
    #define RBA_SYC_MEMMAP_CHECK
#endif


#ifdef RBA_SYC_START_SEC_VAR_POWER_ON_CLEARED_32
    #undef RBA_SYC_START_SEC_VAR_POWER_ON_CLEARED_32
    /* MISRA RULE 3.4 VIOLATION: The #pragma are needed to specify a memory section. */
    #pragma section ".bss.porst_clrd.a4" awB
    #define RBA_SYC_MEMMAP_CHECK
#endif

#ifdef RBA_SYC_STOP_SEC_VAR_POWER_ON_CLEARED_32
    #undef RBA_SYC_STOP_SEC_VAR_POWER_ON_CLEARED_32
    /* MISRA RULE 3.4 VIOLATION: The #pragma are needed to specify a memory section. */
    #pragma section
    #define RBA_SYC_MEMMAP_CHECK
#endif


#ifdef RBA_SYC_START_SEC_VAR_POWER_ON_CLEARED_8
    #undef RBA_SYC_START_SEC_VAR_POWER_ON_CLEARED_8
    /* MISRA RULE 3.4 VIOLATION: The #pragma are needed to specify a memory section. */
    #pragma section ".bss.porst_clrd.a1" awB
    #define RBA_SYC_MEMMAP_CHECK
#endif

#ifdef RBA_SYC_STOP_SEC_VAR_POWER_ON_CLEARED_8
    #undef RBA_SYC_STOP_SEC_VAR_POWER_ON_CLEARED_8
    /* MISRA RULE 3.4 VIOLATION: The #pragma are needed to specify a memory section. */
    #pragma section
    #define RBA_SYC_MEMMAP_CHECK
#endif


#ifdef RBA_SYC_START_SEC_VAR_SUPPLY_MEM
    #undef RBA_SYC_START_SEC_VAR_SUPPLY_MEM
    /* MISRA RULE 3.4 VIOLATION: The #pragma are needed to specify a memory section. */
    #pragma section ".bss.supplymem.ax" awB
    #define RBA_SYC_MEMMAP_CHECK
#endif

#ifdef RBA_SYC_STOP_SEC_VAR_SUPPLY_MEM
    #undef RBA_SYC_STOP_SEC_VAR_SUPPLY_MEM
    /* MISRA RULE 3.4 VIOLATION: The #pragma are needed to specify a memory section. */
    #pragma section
    #define RBA_SYC_MEMMAP_CHECK
#endif


/* ####################################################################################################
 *  CODE
 * ####################################################################################################
 */

#ifdef RBA_SYC_START_SEC_CODE
    #undef RBA_SYC_START_SEC_CODE
    #define BSW_START_SEC_CODE
    #include "Bsw_MemMap.h"
    #define RBA_SYC_MEMMAP_CHECK
#endif

#ifdef RBA_SYC_STOP_SEC_CODE
    #undef RBA_SYC_STOP_SEC_CODE
    #define BSW_STOP_SEC_CODE
    #include "Bsw_MemMap.h"
    #define RBA_SYC_MEMMAP_CHECK
#endif


/* ####################################################################################################
 *  MEASUREMENT POINTS
 * ####################################################################################################
 */

#ifdef RBA_SYC_START_SEC_MEASUREMENT_8
    #undef RBA_SYC_START_SEC_MEASUREMENT_8
    /* MISRA RULE 3.4 VIOLATION: The #pragma are needed to specify a memory section. */
    #pragma section ".bss.mpdisplay.a1" awB
    #define RBA_SYC_MEMMAP_CHECK
#endif

#ifdef RBA_SYC_STOP_SEC_MEASUREMENT_8
    #undef RBA_SYC_STOP_SEC_MEASUREMENT_8
    /* MISRA RULE 3.4 VIOLATION: The #pragma are needed to specify a memory section. */
    #pragma section
    #define RBA_SYC_MEMMAP_CHECK
#endif

#ifdef RBA_SYC_START_SEC_MEASUREMENT_32
    #undef RBA_SYC_START_SEC_MEASUREMENT_32
    /* MISRA RULE 3.4 VIOLATION: The #pragma are needed to specify a memory section. */
    #pragma section ".bss.mpdisplay.a4" awB
    #define RBA_SYC_MEMMAP_CHECK
#endif

#ifdef RBA_SYC_STOP_SEC_MEASUREMENT_32
    #undef RBA_SYC_STOP_SEC_MEASUREMENT_32
    /* MISRA RULE 3.4 VIOLATION: The #pragma are needed to specify a memory section. */
    #pragma section
    #define RBA_SYC_MEMMAP_CHECK
#endif


// check if nothing was forgotten
#ifndef RBA_SYC_MEMMAP_CHECK
    #error rba_SyC_MemMap header was included, but no section was taken
#else
    #undef RBA_SYC_MEMMAP_CHECK
#endif



/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.6.0.0; 0     09.12.2014 TSS1FE
*   Delivery E01/2015 (Release)
*   (git 193ffb6d9edda7b8d3b8409c703e1f70313ad48b)
* 
* AR40.5.0.0; 0     04.07.2014 EGN2FE
*   Delivery E07/2014 (Release)
*   (git 08414d0d7a4075aa1b089328d063def3de63e9c5)
* 
* AR40.5.0.0_PRE; 1     16.05.2014 TSS1FE
*   Update for PreRelease AR40.5.0.0_PRE
*   (git 0885f0596466297318995ecbc232662eb0795f4c)
* 
* AR40.5.0.0_PRE; 0     16.04.2014 TSS1FE
*   Delivery E04/2014 (PreRelease)
*   (git 7b9b1537a68fa80c6d3edeb420a94ebe0de85150)
* 
* AR40.4_CSCRM00559334; 0     08.01.2014 TSS1FE
*   CSCRM00559334: Provide Measurement Points
*   
*   (git 144eb3dbfc4bfaafbb6296641a826abac56fb4b7)
* 
* AR40.4.0.0_PRE_COMMON; 0     25.10.2013 TSS1FE
*   PreRelease E10/2013
*   
*   CSCRM00578390 [SysB] Provide PAC: SysB for PreRelease E10/2013 
*   (AR40.4.0.0_PRE)
*   CSCRM00523749 [CUBAS] Provide a MemMap header for each COMP (AR4.0.x) with 
*   default configuration for TC27/JDP57
*   CSCRM00568352 [SysB] Provide automated integration test cases for ESB1 based
*    on BSW-Integrated Test Framework
*   CSCRM00562892 [SysB][rba_SyC] Rework 5V undervoltage
*   CSCRM00568344 [SysB][rba_SyC] Improve Implementation
*   CSCRM00577195 [SysB][rba_SyC] Reference to Dem operation cycle in 
*   rba_Syc_ObservationCounters_Prot_EcucValues.arxml causes BCT validation 
*   error
*   CSCRM00564996 [SysB][rba_SyC] Rework integration code
*   CSCRM00566361 [SysB][rba_SyC] Use diagnosis results of abstraction layer for
*    StopCounter
*   
*   (git 88d4290904673e41a55a669c191a7aa0dfe68b96)
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name______:rba_SyC_Cfg_MemMap$
**********************************************************************************************************************
</BASDKey>*/
