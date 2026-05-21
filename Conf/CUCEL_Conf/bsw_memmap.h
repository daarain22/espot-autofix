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
 * $Namespace_:\Development\Dev_MVC_B$
 * $Class_____:H$
 * $Name______:Bsw_MemMap$
 * $Variant___:14.12.00_COMMON$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/


/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
/* <component>_MemMap.h for AUTOSAR Memory Mapping R4.0 Rev 3 */
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
/* ======================================================== */
#include "Mcu_Cfg_Machine.h"

#define BSW_MEMMAP_LEGACY_ENABLE 1     /* please keep deactivated for BSW development */
/* ======================================================== */

#if defined BSW_START_SEC_VAR_CLEARED_8
    #undef  BSW_START_SEC_VAR_CLEARED_8
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.a1" awB
#elif defined BSW_STOP_SEC_VAR_CLEARED_8
    #undef BSW_STOP_SEC_VAR_CLEARED_8
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_VAR_CLEARED_16
    #undef BSW_START_SEC_VAR_CLEARED_16
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.a2" awB
#elif defined BSW_STOP_SEC_VAR_CLEARED_16
    #undef BSW_STOP_SEC_VAR_CLEARED_16
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_VAR_CLEARED_32
    #undef BSW_START_SEC_VAR_CLEARED_32
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.a4" awB
#elif defined BSW_STOP_SEC_VAR_CLEARED_32
    #undef BSW_STOP_SEC_VAR_CLEARED_32
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_VAR_CLEARED_UNSPECIFIED
    #undef BSW_START_SEC_VAR_CLEARED_UNSPECIFIED
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.ax" awB
#elif defined BSW_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #undef BSW_STOP_SEC_VAR_CLEARED_UNSPECIFIED
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section

#elif defined BSW_START_SEC_VAR_FAST_CLEARED_8
    #undef BSW_START_SEC_VAR_FAST_CLEARED_8
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".sbss.a1" awsB
#elif defined BSW_STOP_SEC_VAR_FAST_CLEARED_8
    #undef BSW_STOP_SEC_VAR_FAST_CLEARED_8
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_VAR_FAST_CLEARED_16
    #undef BSW_START_SEC_VAR_FAST_CLEARED_16
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".sbss.a2" awsB
#elif defined BSW_STOP_SEC_VAR_FAST_CLEARED_16
    #undef BSW_STOP_SEC_VAR_FAST_CLEARED_16
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_VAR_FAST_CLEARED_32
    #undef BSW_START_SEC_VAR_FAST_CLEARED_32
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".sbss.a4" awsB
#elif defined BSW_STOP_SEC_VAR_FAST_CLEARED_32
    #undef BSW_STOP_SEC_VAR_FAST_CLEARED_32
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
    #undef BSW_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".sbss.ax" awsB
#elif defined BSW_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED
    #undef BSW_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section

#elif defined BSW_START_SEC_VAR_PBS_CLEARED_8
    #undef  BSW_START_SEC_VAR_PBS_CLEARED_8
    #pragma section ".bss.pbs.a1" awB
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
#elif defined BSW_STOP_SEC_VAR_PBS_CLEARED_8
    #undef BSW_STOP_SEC_VAR_PBS_CLEARED_8
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_VAR_PBS_CLEARED_16
    #undef BSW_START_SEC_VAR_PBS_CLEARED_16
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.pbs.a2" awB
#elif defined BSW_STOP_SEC_VAR_PBS_CLEARED_16
    #undef BSW_STOP_SEC_VAR_PBS_CLEARED_16
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_VAR_PBS_CLEARED_32
    #undef BSW_START_SEC_VAR_PBS_CLEARED_32
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.pbs.a4" awB
#elif defined BSW_STOP_SEC_VAR_PBS_CLEARED_32
    #undef BSW_STOP_SEC_VAR_PBS_CLEARED_32
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_VAR_PBS_CLEARED_UNSPECIFIED
    #undef BSW_START_SEC_VAR_PBS_CLEARED_UNSPECIFIED
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.pbs.ax" awB
#elif defined BSW_STOP_SEC_VAR_PBS_CLEARED_UNSPECIFIED
    #undef BSW_STOP_SEC_VAR_PBS_CLEARED_UNSPECIFIED
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section

#elif defined BSW_START_SEC_RAM0_CLEARED_8
    #undef BSW_START_SEC_RAM0_CLEARED_8
    #pragma section ".bss.ram0.a1" awB
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
#elif defined BSW_STOP_SEC_RAM0_CLEARED_8
    #undef BSW_STOP_SEC_RAM0_CLEARED_8
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_RAM0_CLEARED_16
    #undef BSW_START_SEC_RAM0_CLEARED_16
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.ram0.a2" awB
#elif defined BSW_STOP_SEC_RAM0_CLEARED_16
    #undef BSW_STOP_SEC_RAM0_CLEARED_16
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_RAM0_CLEARED_32
    #undef BSW_START_SEC_RAM0_CLEARED_32
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.ram0.a4" awB
#elif defined BSW_STOP_SEC_RAM0_CLEARED_32
    #undef BSW_STOP_SEC_RAM0_CLEARED_32
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_RAM0_CLEARED_UNSPECIFIED
    #undef BSW_START_SEC_RAM0_CLEARED_UNSPECIFIED
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.ram0.ax" awB
#elif defined BSW_STOP_SEC_RAM0_CLEARED_UNSPECIFIED
    #undef BSW_STOP_SEC_RAM0_CLEARED_UNSPECIFIED
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section

#elif defined BSW_START_SEC_RAM1_CLEARED_8
    #undef BSW_START_SEC_RAM1_CLEARED_8
    #pragma section ".bss.ram1.a1" awB
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
#elif defined BSW_STOP_SEC_RAM1_CLEARED_8
    #undef BSW_STOP_SEC_RAM1_CLEARED_8
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_RAM1_CLEARED_16
    #undef BSW_START_SEC_RAM1_CLEARED_16
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.ram1.a2" awB
#elif defined BSW_STOP_SEC_RAM1_CLEARED_16
    #undef BSW_STOP_SEC_RAM1_CLEARED_16
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_RAM1_CLEARED_32
    #undef BSW_START_SEC_RAM1_CLEARED_32
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.ram1.a4" awB
#elif defined BSW_STOP_SEC_RAM1_CLEARED_32
    #undef BSW_STOP_SEC_RAM1_CLEARED_32
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_RAM1_CLEARED_UNSPECIFIED
    #undef BSW_START_SEC_RAM1_CLEARED_UNSPECIFIED
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.ram1.ax" awB
#elif defined BSW_STOP_SEC_RAM1_CLEARED_UNSPECIFIED
    #undef BSW_STOP_SEC_RAM1_CLEARED_UNSPECIFIED
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section

#elif defined BSW_START_SEC_RAM2_CLEARED_8
    #undef BSW_START_SEC_RAM2_CLEARED_8
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.ram2.a1" awB
#elif defined BSW_STOP_SEC_RAM2_CLEARED_8
    #undef BSW_STOP_SEC_RAM2_CLEARED_8
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_RAM2_CLEARED_16
    #undef BSW_START_SEC_RAM2_CLEARED_16
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.ram2.a2" awB
#elif defined BSW_STOP_SEC_RAM2_CLEARED_16
    #undef BSW_STOP_SEC_RAM2_CLEARED_16
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_RAM2_CLEARED_32
    #undef BSW_START_SEC_RAM2_CLEARED_32
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.ram2.a4" awB
#elif defined BSW_STOP_SEC_RAM2_CLEARED_32
    #undef BSW_STOP_SEC_RAM2_CLEARED_32
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_RAM2_CLEARED_UNSPECIFIED
    #undef BSW_START_SEC_RAM2_CLEARED_UNSPECIFIED
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.ram2.ax" awB
#elif defined BSW_STOP_SEC_RAM2_CLEARED_UNSPECIFIED
    #undef BSW_STOP_SEC_RAM2_CLEARED_UNSPECIFIED
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section

#elif defined BSW_START_SEC_SYSRAM_CLEARED_8
    #undef BSW_START_SEC_SYSRAM_CLEARED_8
    #pragma section ".bss.sysram.a1" awB
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
#elif defined BSW_STOP_SEC_SYSRAM_CLEARED_8
    #undef BSW_STOP_SEC_SYSRAM_CLEARED_8
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_SYSRAM_CLEARED_16
    #undef BSW_START_SEC_SYSRAM_CLEARED_16
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.sysram.a2" awB
#elif defined BSW_STOP_SEC_SYSRAM_CLEARED_16
    #undef BSW_STOP_SEC_SYSRAM_CLEARED_16
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_SYSRAM_CLEARED_32
    #undef BSW_START_SEC_SYSRAM_CLEARED_32
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.sysram.a4" awB
#elif defined BSW_STOP_SEC_SYSRAM_CLEARED_32
    #undef BSW_STOP_SEC_SYSRAM_CLEARED_32
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_SYSRAM_CLEARED_UNSPECIFIED
    #undef BSW_START_SEC_SYSRAM_CLEARED_UNSPECIFIED
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.sysram.ax" awB
#elif defined BSW_STOP_SEC_SYSRAM_CLEARED_UNSPECIFIED
    #undef BSW_STOP_SEC_SYSRAM_CLEARED_UNSPECIFIED
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section

/* ======================================================== */
/* == Initialized Variables                              == */
/* ======================================================== */
#elif defined BSW_START_SEC_VAR_INIT_8
    #undef BSW_START_SEC_VAR_INIT_8
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".data.a1" aw
#elif defined BSW_STOP_SEC_VAR_INIT_8
    #undef BSW_STOP_SEC_VAR_INIT_8
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_VAR_INIT_16
    #undef BSW_START_SEC_VAR_INIT_16
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".data.a2" aw
#elif defined BSW_STOP_SEC_VAR_INIT_16
    #undef BSW_STOP_SEC_VAR_INIT_16
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_VAR_INIT_32
    #undef BSW_START_SEC_VAR_INIT_32
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".data.a4" aw
#elif defined BSW_STOP_SEC_VAR_INIT_32
    #undef BSW_STOP_SEC_VAR_INIT_32
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_VAR_INIT_UNSPECIFIED
    #undef BSW_START_SEC_VAR_INIT_UNSPECIFIED
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".data.ax" aw
#elif defined BSW_STOP_SEC_VAR_INIT_UNSPECIFIED
    #undef BSW_STOP_SEC_VAR_INIT_UNSPECIFIED
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section

#elif defined BSW_START_SEC_VAR_FAST_INIT_8
    #undef BSW_START_SEC_VAR_FAST_INIT_8
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".sdata.a1" aws
#elif defined BSW_STOP_SEC_VAR_FAST_INIT_8
    #undef BSW_STOP_SEC_VAR_FAST_INIT_8
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_VAR_FAST_INIT_16
    #undef BSW_START_SEC_VAR_FAST_INIT_16
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".sdata.a2" aws
#elif defined BSW_STOP_SEC_VAR_FAST_INIT_16
    #undef BSW_STOP_SEC_VAR_FAST_INIT_16
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_VAR_FAST_INIT_32
    #undef BSW_START_SEC_VAR_FAST_INIT_32
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".sdata.a4" aws
#elif defined BSW_STOP_SEC_VAR_FAST_INIT_32
    #undef BSW_STOP_SEC_VAR_FAST_INIT_32
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_VAR_FAST_INIT_UNSPECIFIED
    #undef BSW_START_SEC_VAR_FAST_INIT_UNSPECIFIED
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".sdata.ax" aws
#elif defined BSW_STOP_SEC_VAR_FAST_INIT_UNSPECIFIED
    #undef BSW_STOP_SEC_VAR_FAST_INIT_UNSPECIFIED
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section

#elif defined BSW_START_SEC_RAM0_INIT_8
    #undef BSW_START_SEC_RAM0_INIT_8
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".data.ram0.a1" aw
#elif defined BSW_STOP_SEC_RAM0_INIT_8
    #undef BSW_STOP_SEC_RAM0_INIT_8
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_RAM0_INIT_16
    #undef BSW_START_SEC_RAM0_INIT_16
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".data.ram0.a2" aw
#elif defined BSW_STOP_SEC_RAM0_INIT_16
    #undef BSW_STOP_SEC_RAM0_INIT_16
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_RAM0_INIT_32
    #undef BSW_START_SEC_RAM0_INIT_32
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".data.ram0.a4" aw
#elif defined BSW_STOP_SEC_RAM0_INIT_32
    #undef BSW_STOP_SEC_RAM0_INIT_32
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_RAM0_INIT_UNSPECIFIED
    #undef BSW_START_SEC_RAM0_INIT_UNSPECIFIED
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".data.ram0.ax" aw
#elif defined BSW_STOP_SEC_RAM0_INIT_UNSPECIFIED
    #undef BSW_STOP_SEC_RAM0_INIT_UNSPECIFIED
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section

#elif defined BSW_START_SEC_RAM1_INIT_8
    #undef BSW_START_SEC_RAM1_INIT_8
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".data.ram1.a1" aw
#elif defined BSW_STOP_SEC_RAM1_INIT_8
    #undef BSW_STOP_SEC_RAM1_INIT_8
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_RAM1_INIT_16
    #undef BSW_START_SEC_RAM1_INIT_16
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".data.ram1.a2" aw
#elif defined BSW_STOP_SEC_RAM1_INIT_16
    #undef BSW_STOP_SEC_RAM1_INIT_16
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_RAM1_INIT_32
    #undef BSW_START_SEC_RAM1_INIT_32
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".data.ram1.a4" aw
#elif defined BSW_STOP_SEC_RAM1_INIT_32
    #undef BSW_STOP_SEC_RAM1_INIT_32
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_RAM1_INIT_UNSPECIFIED
    #undef BSW_START_SEC_RAM1_INIT_UNSPECIFIED
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".data.ram1.ax" aw
#elif defined BSW_STOP_SEC_RAM1_INIT_UNSPECIFIED
    #undef BSW_STOP_SEC_RAM1_INIT_UNSPECIFIED
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section

#elif defined BSW_START_SEC_RAM2_INIT_8
    #undef BSW_START_SEC_RAM2_INIT_8
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".data.ram2.a1" aw
#elif defined BSW_STOP_SEC_RAM2_INIT_8
    #undef BSW_STOP_SEC_RAM2_INIT_8
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_RAM2_INIT_16
    #undef BSW_START_SEC_RAM2_INIT_16
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".data.ram2.a2" aw
#elif defined BSW_STOP_SEC_RAM2_INIT_16
    #undef BSW_STOP_SEC_RAM2_INIT_16
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_RAM2_INIT_32
    #undef BSW_START_SEC_RAM2_INIT_32
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".data.ram2.a4" aw
#elif defined BSW_STOP_SEC_RAM2_INIT_32
    #undef BSW_STOP_SEC_RAM2_INIT_32
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_RAM2_INIT_UNSPECIFIED
    #undef BSW_START_SEC_RAM2_INIT_UNSPECIFIED
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".data.ram2.ax" aw
#elif defined BSW_STOP_SEC_RAM2_INIT_UNSPECIFIED
    #undef BSW_STOP_SEC_RAM2_INIT_UNSPECIFIED
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section

/* ======================================================== */
/* == Reset Save Variables                               == */
/* ======================================================== */
#elif defined BSW_START_SEC_SAVED_ZONE_8
    #undef BSW_START_SEC_SAVED_ZONE_8
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.protram.a1" awB
#elif defined BSW_STOP_SEC_SAVED_ZONE_8
    #undef BSW_STOP_SEC_SAVED_ZONE_8
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_SAVED_ZONE_16
    #undef BSW_START_SEC_SAVED_ZONE_16
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.protram.a2" awB
#elif defined BSW_STOP_SEC_SAVED_ZONE_16
    #undef BSW_STOP_SEC_SAVED_ZONE_16
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_SAVED_ZONE_32
    #undef BSW_START_SEC_SAVED_ZONE_32
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.protram.a4" awB
#elif defined BSW_STOP_SEC_SAVED_ZONE_32
    #undef BSW_STOP_SEC_SAVED_ZONE_32
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_SAVED_ZONE_UNSPECIFIED
    #undef BSW_START_SEC_SAVED_ZONE_UNSPECIFIED
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.protram.ax" awB
#elif defined BSW_STOP_SEC_SAVED_ZONE_UNSPECIFIED
    #undef BSW_STOP_SEC_SAVED_ZONE_UNSPECIFIED
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section

#elif defined BSW_START_SEC_VAR_RESET_SAFE_8
    #undef BSW_START_SEC_VAR_RESET_SAFE_8
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.protram.a1" awB
#elif defined BSW_STOP_SEC_VAR_RESET_SAFE_8
    #undef BSW_STOP_SEC_VAR_RESET_SAFE_8
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_VAR_RESET_SAFE_16
    #undef BSW_START_SEC_VAR_RESET_SAFE_16
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.protram.a2" awB
#elif defined BSW_STOP_SEC_VAR_RESET_SAFE_16
    #undef BSW_STOP_SEC_VAR_RESET_SAFE_16
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_VAR_RESET_SAFE_32
    #undef BSW_START_SEC_VAR_RESET_SAFE_32
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.protram.a4" awB
#elif defined BSW_STOP_SEC_VAR_RESET_SAFE_32
    #undef BSW_STOP_SEC_VAR_RESET_SAFE_32
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_VAR_RESET_SAFE_UNSPECIFIED
    #undef BSW_START_SEC_VAR_RESET_SAFE_UNSPECIFIED
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.protram.ax" awB
#elif defined BSW_STOP_SEC_VAR_RESET_SAFE_UNSPECIFIED
    #undef BSW_STOP_SEC_VAR_RESET_SAFE_UNSPECIFIED
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section

/* ======================================================== */
/* == Constants                                          == */
/* ======================================================== */
#elif defined BSW_START_SEC_CONST_8
    #undef BSW_START_SEC_CONST_8
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".rodata.bsw.a1" a
#elif defined BSW_STOP_SEC_CONST_8
    #undef BSW_STOP_SEC_CONST_8
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_CONST_16
    #undef BSW_START_SEC_CONST_16
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".rodata.bsw.a2" a
#elif defined BSW_STOP_SEC_CONST_16
    #undef BSW_STOP_SEC_CONST_16
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_CONST_32
    #undef BSW_START_SEC_CONST_32
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".rodata.bsw.a4" a
#elif defined BSW_STOP_SEC_CONST_32
    #undef BSW_STOP_SEC_CONST_32
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_CONST_UNSPECIFIED
    #undef BSW_START_SEC_CONST_UNSPECIFIED
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".rodata.bsw.ax" a
#elif defined BSW_STOP_SEC_CONST_UNSPECIFIED
    #undef BSW_STOP_SEC_CONST_UNSPECIFIED
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section

#elif defined BSW_START_SEC_CONST_SAVED_RECOVERY_ZONE_8
    #undef BSW_START_SEC_CONST_SAVED_RECOVERY_ZONE_8
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".rodata.bsw.a1" a
#elif defined BSW_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_8
    #undef BSW_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_8
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_CONST_SAVED_RECOVERY_ZONE_16
    #undef BSW_START_SEC_CONST_SAVED_RECOVERY_ZONE_16
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".rodata.bsw.a2" a
#elif defined BSW_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_16
    #undef BSW_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_16
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_CONST_SAVED_RECOVERY_ZONE_32
    #undef BSW_START_SEC_CONST_SAVED_RECOVERY_ZONE_32
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".rodata.bsw.a4" a
#elif defined BSW_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_32
    #undef BSW_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_32
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED
    #undef BSW_START_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".rodata.bsw.ax" a
#elif defined BSW_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED
    #undef BSW_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section

/* ======================================================== */
/* == Calibration data                                   == */
/* ======================================================== */
#elif defined BSW_START_SEC_CALIB_8
    #undef BSW_START_SEC_CALIB_8
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".caldata.a1" a
#elif defined BSW_STOP_SEC_CALIB_8
    #undef BSW_STOP_SEC_CALIB_8
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_CALIB_16
    #undef BSW_START_SEC_CALIB_16
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".caldata.a2" a
#elif defined BSW_STOP_SEC_CALIB_16
    #undef BSW_STOP_SEC_CALIB_16
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_CALIB_32
    #undef BSW_START_SEC_CALIB_32
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".caldata.a4" a
#elif defined BSW_STOP_SEC_CALIB_32
    #undef BSW_STOP_SEC_CALIB_32
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_CALIB_64
    #undef BSW_START_SEC_CALIB_64
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".caldata.a8" a 8
#elif defined BSW_STOP_SEC_CALIB_64
    #undef BSW_STOP_SEC_CALIB_64
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_CALIB_UNSPECIFIED
    #undef BSW_START_SEC_CALIB_UNSPECIFIED
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".caldata.ax" a
#elif defined BSW_STOP_SEC_CALIB_UNSPECIFIED
    #undef BSW_STOP_SEC_CALIB_UNSPECIFIED
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section

/* ======================================================== */
/* == Code                                               == */
/* ======================================================== */
#elif defined BSW_START_SEC_CODE
    #undef BSW_START_SEC_CODE
    #if (defined(MCU_RB_MACHINE_FAM))
        #if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
            //#pragma section ".text_vle.bsw" axv
        #else
            //#pragma section ".text.bsw" ax
        #endif
    #else
        #error "MCU_RB_MACHINE_FAM undefined"
    #endif
#elif defined BSW_STOP_SEC_CODE
    #undef BSW_STOP_SEC_CODE
    #pragma section

#elif defined BSW_START_SEC_CODE_FAST
    #undef BSW_START_SEC_CODE_FAST
    #if (defined(MCU_RB_MACHINE_FAM))
        #if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
           // #pragma section ".text_vle.spram" axv
        #else
           // #pragma section ".text.spram" ax
         #endif
    #else
        #error "MCU_RB_MACHINE_FAM undefined"
    #endif
#elif defined BSW_STOP_SEC_CODE_FAST
    #undef BSW_STOP_SEC_CODE_FAST
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section



/* ======================================================== */
/* == Label only                                         == */
/* ======================================================== */
#elif defined BSW_START_SEC_LABEL_ONLY
    #undef BSW_START_SEC_LABEL_ONLY
    #if  defined(__arm__)
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
        #pragma section ".label_only"
    #else
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
        #pragma section ".label_only" awB
    #endif
#elif defined BSW_STOP_SEC_LABEL_ONLY
    #undef BSW_STOP_SEC_LABEL_ONLY
 /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section

/* ========================================================= */
/* == Legacy, please keep deactivated for BSW development == */
/* ========================================================= */
#elif (BSW_MEMMAP_LEGACY_ENABLE == 0)
    #error "Bsw_MemMap.h, wrong #pragma command"

#elif defined BSW_START_SEC_DEFAULT_RAM0_CLEARED_8
    #undef  BSW_START_SEC_DEFAULT_RAM0_CLEARED_8
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.ram0.a1" awB
#elif defined BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_8
    #undef BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_8
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section
#elif defined BSW_START_SEC_DEFAULT_RAM0_CLEARED_16
    #undef BSW_START_SEC_DEFAULT_RAM0_CLEARED_16
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.ram0.a2" awB
#elif defined BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_16
    #undef BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_16
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section
#elif defined BSW_START_SEC_DEFAULT_RAM0_CLEARED_32
    #undef BSW_START_SEC_DEFAULT_RAM0_CLEARED_32
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.ram0.a4" awB
#elif defined BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_32
    #undef BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_32
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section
#elif defined BSW_START_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
    #undef BSW_START_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.ram0.ax" awB
#elif defined BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
    #undef BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section

#elif defined BSW_START_SEC_DEFAULT_RAM1_CLEARED_8
    #undef BSW_START_SEC_DEFAULT_RAM1_CLEARED_8
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section ".bss.ram1.a1" awB
#elif defined BSW_STOP_SEC_DEFAULT_RAM1_CLEARED_8
    #undef BSW_STOP_SEC_DEFAULT_RAM1_CLEARED_8
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_DEFAULT_RAM1_CLEARED_16
    #undef BSW_START_SEC_DEFAULT_RAM1_CLEARED_16
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section ".bss.ram1.a2" awB
#elif defined BSW_STOP_SEC_DEFAULT_RAM1_CLEARED_16
    #undef BSW_STOP_SEC_DEFAULT_RAM1_CLEARED_16
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section
#elif defined BSW_START_SEC_DEFAULT_RAM1_CLEARED_32
    #undef BSW_START_SEC_DEFAULT_RAM1_CLEARED_32
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.ram1.a4" awB
#elif defined BSW_STOP_SEC_DEFAULT_RAM1_CLEARED_32
    #undef BSW_STOP_SEC_DEFAULT_RAM1_CLEARED_32
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section
#elif defined BSW_START_SEC_DEFAULT_RAM1_CLEARED_UNSPECIFIED
	#undef BSW_START_SEC_DEFAULT_RAM1_CLEARED_UNSPECIFIED
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.ram1.ax" awB
#elif defined BSW_STOP_SEC_DEFAULT_RAM1_CLEARED_UNSPECIFIED
    #undef BSW_STOP_SEC_DEFAULT_RAM1_CLEARED_UNSPECIFIED
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section

#elif defined BSW_START_SEC_DEFAULT_RAM2_CLEARED_8
    #undef BSW_START_SEC_DEFAULT_RAM2_CLEARED_8
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.ram2.a1" awB
#elif defined BSW_STOP_SEC_DEFAULT_RAM2_CLEARED_8
    #undef BSW_STOP_SEC_DEFAULT_RAM2_CLEARED_8
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section
#elif defined BSW_START_SEC_DEFAULT_RAM2_CLEARED_16
    #undef BSW_START_SEC_DEFAULT_RAM2_CLEARED_16
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.ram2.a2" awB
#elif defined BSW_STOP_SEC_DEFAULT_RAM2_CLEARED_16
    #undef BSW_STOP_SEC_DEFAULT_RAM2_CLEARED_16
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section
#elif defined BSW_START_SEC_DEFAULT_RAM2_CLEARED_32
    #undef BSW_START_SEC_DEFAULT_RAM2_CLEARED_32
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.ram2.a4" awB
#elif defined BSW_STOP_SEC_DEFAULT_RAM2_CLEARED_32
    #undef BSW_STOP_SEC_DEFAULT_RAM2_CLEARED_32
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section
#elif defined BSW_START_SEC_DEFAULT_RAM2_CLEARED_UNSPECIFIED
    #undef BSW_START_SEC_DEFAULT_RAM2_CLEARED_UNSPECIFIED
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.ram2.ax" awB
#elif defined BSW_STOP_SEC_DEFAULT_RAM2_CLEARED_UNSPECIFIED
    #undef BSW_STOP_SEC_DEFAULT_RAM2_CLEARED_UNSPECIFIED
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section

#elif defined BSW_START_SEC_DEFAULT_PBS_CLEARED_8
    #undef  BSW_START_SEC_DEFAULT_PBS_CLEARED_8
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.pbs.a1" awB
#elif defined BSW_STOP_SEC_DEFAULT_PBS_CLEARED_8
    #undef BSW_STOP_SEC_DEFAULT_PBS_CLEARED_8
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_DEFAULT_PBS_CLEARED_16
    #undef BSW_START_SEC_DEFAULT_PBS_CLEARED_16
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.pbs.a2" awB
#elif defined BSW_STOP_SEC_DEFAULT_PBS_CLEARED_16
    #undef BSW_STOP_SEC_DEFAULT_PBS_CLEARED_16
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_DEFAULT_PBS_CLEARED_32
    #undef BSW_START_SEC_DEFAULT_PBS_CLEARED_32
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.pbs.a4" awB
#elif defined BSW_STOP_SEC_DEFAULT_PBS_CLEARED_32
    #undef BSW_STOP_SEC_DEFAULT_PBS_CLEARED_32
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_DEFAULT_PBS_CLEARED_UNSPECIFIED
    #undef BSW_START_SEC_DEFAULT_PBS_CLEARED_UNSPECIFIED
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.pbs.ax" awB
#elif defined BSW_STOP_SEC_DEFAULT_PBS_CLEARED_UNSPECIFIED
    #undef BSW_STOP_SEC_DEFAULT_PBS_CLEARED_UNSPECIFIED
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section

#elif defined BSW_START_SEC_SMALL_RAM0_CLEARED_8
    #undef BSW_START_SEC_SMALL_RAM0_CLEARED_8
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".sbss.var0.a1" awsB
#elif defined BSW_STOP_SEC_SMALL_RAM0_CLEARED_8
    #undef BSW_STOP_SEC_SMALL_RAM0_CLEARED_8
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section
#elif defined BSW_START_SEC_SMALL_RAM0_CLEARED_16
    #undef BSW_START_SEC_SMALL_RAM0_CLEARED_16
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".sbss.var0.a2" awsB
#elif defined BSW_STOP_SEC_SMALL_RAM0_CLEARED_16
    #undef BSW_STOP_SEC_SMALL_RAM0_CLEARED_16
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section
#elif defined BSW_START_SEC_SMALL_RAM0_CLEARED_32
    #undef BSW_START_SEC_SMALL_RAM0_CLEARED_32
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".sbss.var0.a4" awsB
#elif defined BSW_STOP_SEC_SMALL_RAM0_CLEARED_32
    #undef BSW_STOP_SEC_SMALL_RAM0_CLEARED_32
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section
#elif defined BSW_START_SEC_SMALL_RAM0_CLEARED_UNSPECIFIED
    #undef BSW_START_SEC_SMALL_RAM0_CLEARED_UNSPECIFIED
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".sbss.var0.ax" awsB
#elif defined BSW_STOP_SEC_SMALL_RAM0_CLEARED_UNSPECIFIED
    #undef BSW_STOP_SEC_SMALL_RAM0_CLEARED_UNSPECIFIED
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section

#elif defined BSW_START_SEC_SMALL_RAM1_CLEARED_8
    #undef BSW_START_SEC_SMALL_RAM1_CLEARED_8
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".sbss.var1.a1" awsB
#elif defined BSW_STOP_SEC_SMALL_RAM1_CLEARED_8
    #undef BSW_STOP_SEC_SMALL_RAM1_CLEARED_8
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section
#elif defined BSW_START_SEC_SMALL_RAM1_CLEARED_16
    #undef BSW_START_SEC_SMALL_RAM1_CLEARED_16
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".sbss.var1.a2" awsB
#elif defined BSW_STOP_SEC_SMALL_RAM1_CLEARED_16
    #undef BSW_STOP_SEC_SMALL_RAM1_CLEARED_16
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section
#elif defined BSW_START_SEC_SMALL_RAM1_CLEARED_32
    #undef BSW_START_SEC_SMALL_RAM1_CLEARED_32
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".sbss.var1.a4" awsB
#elif defined BSW_STOP_SEC_SMALL_RAM1_CLEARED_32
    #undef BSW_STOP_SEC_SMALL_RAM1_CLEARED_32
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section
#elif defined BSW_START_SEC_SMALL_RAM1_CLEARED_UNSPECIFIED
    #undef BSW_START_SEC_SMALL_RAM1_CLEARED_UNSPECIFIED
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".sbss.var1.ax" awsB
#elif defined BSW_STOP_SEC_SMALL_RAM1_CLEARED_UNSPECIFIED
    #undef BSW_STOP_SEC_SMALL_RAM1_CLEARED_UNSPECIFIED
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section

#elif defined BSW_START_SEC_SMALL_RAM2_CLEARED_8
    #undef BSW_START_SEC_SMALL_RAM2_CLEARED_8
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".sbss.var2.a1" awsB
#elif defined BSW_STOP_SEC_SMALL_RAM2_CLEARED_8
    #undef BSW_STOP_SEC_SMALL_RAM2_CLEARED_8
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section
#elif defined BSW_START_SEC_SMALL_RAM2_CLEARED_16
    #undef BSW_START_SEC_SMALL_RAM2_CLEARED_16
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".sbss.var2.a2" awsB
#elif defined BSW_STOP_SEC_SMALL_RAM2_CLEARED_16
    #undef BSW_STOP_SEC_SMALL_RAM2_CLEARED_16
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section

#elif defined BSW_START_SEC_SMALL_RAM2_CLEARED_32
    #undef BSW_START_SEC_SMALL_RAM2_CLEARED_32
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".sbss.var2.a4" awsB
#elif defined BSW_STOP_SEC_SMALL_RAM2_CLEARED_32
    #undef BSW_STOP_SEC_SMALL_RAM2_CLEARED_32
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section
#elif defined BSW_START_SEC_SMALL_RAM2_CLEARED_UNSPECIFIED
    #undef BSW_START_SEC_SMALL_RAM2_CLEARED_UNSPECIFIED
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".sbss.var2.ax" awsB
#elif defined BSW_STOP_SEC_SMALL_RAM2_CLEARED_UNSPECIFIED
    #undef BSW_STOP_SEC_SMALL_RAM2_CLEARED_UNSPECIFIED
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section

#elif defined BSW_START_SEC_DEFAULT_RAM0_INIT_8
    #undef BSW_START_SEC_DEFAULT_RAM0_INIT_8
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".data.var0.a1" aw
#elif defined BSW_STOP_SEC_DEFAULT_RAM0_INIT_8
    #undef BSW_STOP_SEC_DEFAULT_RAM0_INIT_8
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section
#elif defined BSW_START_SEC_DEFAULT_RAM0_INIT_16
    #undef BSW_START_SEC_DEFAULT_RAM0_INIT_16
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".data.var0.a2" aw
#elif defined BSW_STOP_SEC_DEFAULT_RAM0_INIT_16
    #undef BSW_STOP_SEC_DEFAULT_RAM0_INIT_16
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section
#elif defined BSW_START_SEC_DEFAULT_RAM0_INIT_32
    #undef BSW_START_SEC_DEFAULT_RAM0_INIT_32
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".data.var0.a4" aw
#elif defined BSW_STOP_SEC_DEFAULT_RAM0_INIT_32
    #undef BSW_STOP_SEC_DEFAULT_RAM0_INIT_32
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section
#elif defined BSW_START_SEC_DEFAULT_RAM0_INIT_UNSPECIFIED
    #undef BSW_START_SEC_DEFAULT_RAM0_INIT_UNSPECIFIED
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".data.var0.ax" aw
#elif defined BSW_STOP_SEC_DEFAULT_RAM0_INIT_UNSPECIFIED
    #undef BSW_STOP_SEC_DEFAULT_RAM0_INIT_UNSPECIFIED
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section

#elif defined BSW_START_SEC_DEFAULT_RAM1_INIT_8
    #undef BSW_START_SEC_DEFAULT_RAM1_INIT_8
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".data.var1.a1" aw
#elif defined BSW_STOP_SEC_DEFAULT_RAM1_INIT_8
    #undef BSW_STOP_SEC_DEFAULT_RAM1_INIT_8
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section
#elif defined BSW_START_SEC_DEFAULT_RAM1_INIT_16
    #undef BSW_START_SEC_DEFAULT_RAM1_INIT_16
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".data.var1.a2" aw
#elif defined BSW_STOP_SEC_DEFAULT_RAM1_INIT_16
    #undef BSW_STOP_SEC_DEFAULT_RAM1_INIT_16
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section
#elif defined BSW_START_SEC_DEFAULT_RAM1_INIT_32
    #undef BSW_START_SEC_DEFAULT_RAM1_INIT_32
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".data.var1.a4" aw
#elif defined BSW_STOP_SEC_DEFAULT_RAM1_INIT_32
    #undef BSW_STOP_SEC_DEFAULT_RAM1_INIT_32
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section
#elif defined BSW_START_SEC_DEFAULT_RAM1_INIT_UNSPECIFIED
    #undef BSW_START_SEC_DEFAULT_RAM1_INIT_UNSPECIFIED
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".data.var1.ax" aw
#elif defined BSW_STOP_SEC_DEFAULT_RAM1_INIT_UNSPECIFIED
    #undef BSW_STOP_SEC_DEFAULT_RAM1_INIT_UNSPECIFIED
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section

#elif defined BSW_START_SEC_DEFAULT_RAM2_INIT_8
    #undef BSW_START_SEC_DEFAULT_RAM2_INIT_8
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".data.var2.a1" aw
#elif defined BSW_STOP_SEC_DEFAULT_RAM2_INIT_8
    #undef BSW_STOP_SEC_DEFAULT_RAM2_INIT_8
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section
#elif defined BSW_START_SEC_DEFAULT_RAM2_INIT_16
    #undef BSW_START_SEC_DEFAULT_RAM2_INIT_16
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".data.var2.a2" aw

#elif defined BSW_STOP_SEC_DEFAULT_RAM2_INIT_16
    #undef BSW_STOP_SEC_DEFAULT_RAM2_INIT_16
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section
#elif defined BSW_START_SEC_DEFAULT_RAM2_INIT_32
    #undef BSW_START_SEC_DEFAULT_RAM2_INIT_32
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".data.var2.a4" aw
#elif defined BSW_STOP_SEC_DEFAULT_RAM2_INIT_32
    #undef BSW_STOP_SEC_DEFAULT_RAM2_INIT_32
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section
#elif defined BSW_START_SEC_DEFAULT_RAM2_INIT_UNSPECIFIED
    #undef BSW_START_SEC_DEFAULT_RAM2_INIT_UNSPECIFIED
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".data.var2.ax" aw
#elif defined BSW_STOP_SEC_DEFAULT_RAM2_INIT_UNSPECIFIED
    #undef BSW_STOP_SEC_DEFAULT_RAM2_INIT_UNSPECIFIED
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section

#elif defined BSW_START_SEC_SMALL_RAM0_INIT_8
    #undef BSW_START_SEC_SMALL_RAM0_INIT_8
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".sdata.var0.a1" aws
#elif defined BSW_STOP_SEC_SMALL_RAM0_INIT_8
    #undef BSW_STOP_SEC_SMALL_RAM0_INIT_8
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section
#elif defined BSW_START_SEC_SMALL_RAM0_INIT_16
    #undef BSW_START_SEC_SMALL_RAM0_INIT_16
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".sdata.var0.a2" aws
#elif defined BSW_STOP_SEC_SMALL_RAM0_INIT_16
    #undef BSW_STOP_SEC_SMALL_RAM0_INIT_16
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section
#elif defined BSW_START_SEC_SMALL_RAM0_INIT_32
    #undef BSW_START_SEC_SMALL_RAM0_INIT_32
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".sdata.var0.a4" aws
#elif defined BSW_STOP_SEC_SMALL_RAM0_INIT_32
    #undef BSW_STOP_SEC_SMALL_RAM0_INIT_32
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section
#elif defined BSW_START_SEC_SMALL_RAM0_INIT_UNSPECIFIED
    #undef BSW_START_SEC_SMALL_RAM0_INIT_UNSPECIFIED
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".sdata.var0.ax" aws
#elif defined BSW_STOP_SEC_SMALL_RAM0_INIT_UNSPECIFIED
    #undef BSW_STOP_SEC_SMALL_RAM0_INIT_UNSPECIFIED
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section

#elif defined BSW_START_SEC_SMALL_RAM1_INIT_8
    #undef BSW_START_SEC_SMALL_RAM1_INIT_8
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".sdata.var1.a1" aws
#elif defined BSW_STOP_SEC_SMALL_RAM1_INIT_8
    #undef BSW_STOP_SEC_SMALL_RAM1_INIT_8
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section
#elif defined BSW_START_SEC_SMALL_RAM1_INIT_16
    #undef BSW_START_SEC_SMALL_RAM1_INIT_16
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".sdata.var1.a2" aws
#elif defined BSW_STOP_SEC_SMALL_RAM1_INIT_16
    #undef BSW_STOP_SEC_SMALL_RAM1_INIT_16
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section
#elif defined BSW_START_SEC_SMALL_RAM1_INIT_32
    #undef BSW_START_SEC_SMALL_RAM1_INIT_32
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".sdata.var1.a4" aws
#elif defined BSW_STOP_SEC_SMALL_RAM1_INIT_32
    #undef BSW_STOP_SEC_SMALL_RAM1_INIT_32
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section
#elif defined BSW_START_SEC_SMALL_RAM1_INIT_UNSPECIFIED
    #undef BSW_START_SEC_SMALL_RAM1_INIT_UNSPECIFIED
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".sdata.var1.ax" aws
#elif defined BSW_STOP_SEC_SMALL_RAM1_INIT_UNSPECIFIED
    #undef BSW_STOP_SEC_SMALL_RAM1_INIT_UNSPECIFIED
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section

#elif defined BSW_START_SEC_SMALL_RAM2_INIT_8
    #undef BSW_START_SEC_SMALL_RAM2_INIT_8
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".sdata.var2.a1" aws
#elif defined BSW_STOP_SEC_SMALL_RAM2_INIT_8
    #undef BSW_STOP_SEC_SMALL_RAM2_INIT_8
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section
#elif defined BSW_START_SEC_SMALL_RAM2_INIT_16
    #undef BSW_START_SEC_SMALL_RAM2_INIT_16
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".sdata.var2.a2" aws
#elif defined BSW_STOP_SEC_SMALL_RAM2_INIT_16
    #undef BSW_STOP_SEC_SMALL_RAM2_INIT_16
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section
#elif defined BSW_START_SEC_SMALL_RAM2_INIT_32
    #undef BSW_START_SEC_SMALL_RAM2_INIT_32
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".sdata.var2.a4" aws
#elif defined BSW_STOP_SEC_SMALL_RAM2_INIT_32
    #undef BSW_STOP_SEC_SMALL_RAM2_INIT_32
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section
#elif defined BSW_START_SEC_SMALL_RAM2_INIT_UNSPECIFIED
    #undef BSW_START_SEC_SMALL_RAM2_INIT_UNSPECIFIED
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".sdata.var2.ax" aws
#elif defined BSW_STOP_SEC_SMALL_RAM2_INIT_UNSPECIFIED
    #undef BSW_STOP_SEC_SMALL_RAM2_INIT_UNSPECIFIED
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section

#elif defined BSW_START_SEC_SMALL_SYSRAM_CLEARED_8
    #undef BSW_START_SEC_SMALL_SYSRAM_CLEARED_8
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".sbss.varsys.a1" awsB
#elif defined BSW_STOP_SEC_SMALL_SYSRAM_CLEARED_8
    #undef BSW_STOP_SEC_SMALL_SYSRAM_CLEARED_8
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section
#elif defined BSW_START_SEC_SMALL_SYSRAM_CLEARED_16
    #undef BSW_START_SEC_SMALL_SYSRAM_CLEARED_16
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".sbss.varsys.a2" awsB
#elif defined BSW_STOP_SEC_SMALL_SYSRAM_CLEARED_16
    #undef BSW_STOP_SEC_SMALL_SYSRAM_CLEARED_16
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section
#elif defined BSW_START_SEC_SMALL_SYSRAM_CLEARED_32
    #undef BSW_START_SEC_SMALL_SYSRAM_CLEARED_32
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".sbss.varsys.a4" awsB
#elif defined BSW_STOP_SEC_SMALL_SYSRAM_CLEARED_32
    #undef BSW_STOP_SEC_SMALL_SYSRAM_CLEARED_32
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section
#elif defined BSW_START_SEC_SMALL_SYSRAM_CLEARED_UNSPECIFIED
    #undef BSW_START_SEC_SMALL_SYSRAM_CLEARED_UNSPECIFIED
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".sbss.varsys.ax" awsB
#elif defined BSW_STOP_SEC_SMALL_SYSRAM_CLEARED_UNSPECIFIED
    #undef BSW_STOP_SEC_SMALL_SYSRAM_CLEARED_UNSPECIFIED
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section

#elif defined BSW_START_SEC_DEFAULT_SYSRAM_CLEARED_8
    #undef BSW_START_SEC_DEFAULT_SYSRAM_CLEARED_8
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.sysram.a1" awB
#elif defined BSW_STOP_SEC_DEFAULT_SYSRAM_CLEARED_8
    #undef BSW_STOP_SEC_DEFAULT_SYSRAM_CLEARED_8
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section
#elif defined BSW_START_SEC_DEFAULT_SYSRAM_CLEARED_16
    #undef BSW_START_SEC_DEFAULT_SYSRAM_CLEARED_16
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.sysram.a2" awB
#elif defined BSW_STOP_SEC_DEFAULT_SYSRAM_CLEARED_16
    #undef BSW_STOP_SEC_DEFAULT_SYSRAM_CLEARED_16
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section
#elif defined BSW_START_SEC_DEFAULT_SYSRAM_CLEARED_32
    #undef BSW_START_SEC_DEFAULT_SYSRAM_CLEARED_32
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.sysram.a4" awB
#elif defined BSW_STOP_SEC_DEFAULT_SYSRAM_CLEARED_32
    #undef BSW_STOP_SEC_DEFAULT_SYSRAM_CLEARED_32
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section
#elif defined BSW_START_SEC_DEFAULT_SYSRAM_CLEARED_UNSPECIFIED
    #undef BSW_START_SEC_DEFAULT_SYSRAM_CLEARED_UNSPECIFIED
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.sysram.ax" awB
#elif defined BSW_STOP_SEC_DEFAULT_SYSRAM_CLEARED_UNSPECIFIED
    #undef BSW_STOP_SEC_DEFAULT_SYSRAM_CLEARED_UNSPECIFIED
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section

#elif defined BSW_START_SEC_SAVED_ZONE_8
    #undef BSW_START_SEC_SAVED_ZONE_8
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.protram.a1" awB
#elif defined BSW_STOP_SEC_SAVED_ZONE_8
    #undef BSW_STOP_SEC_SAVED_ZONE_8
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section
#elif defined BSW_START_SEC_SAVED_ZONE_16
    #undef BSW_START_SEC_SAVED_ZONE_16
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.protram.a2" awB
#elif defined BSW_STOP_SEC_SAVED_ZONE_16
    #undef BSW_STOP_SEC_SAVED_ZONE_16
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section
#elif defined BSW_START_SEC_SAVED_ZONE_32
    #undef BSW_START_SEC_SAVED_ZONE_32
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.protram.a4" awB
#elif defined BSW_STOP_SEC_SAVED_ZONE_32
    #undef BSW_STOP_SEC_SAVED_ZONE_32
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section
#elif defined BSW_START_SEC_SAVED_ZONE_UNSPECIFIED
    #undef BSW_START_SEC_SAVED_ZONE_UNSPECIFIED
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.protram" awB
#elif defined BSW_STOP_SEC_SAVED_ZONE_UNSPECIFIED
    #undef BSW_STOP_SEC_SAVED_ZONE_UNSPECIFIED
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section

#elif defined BSW_START_SEC_DEFAULT_RESET_SAFE_8
    #undef BSW_START_SEC_DEFAULT_RESET_SAFE_8
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.protram.a1" awB
#elif defined BSW_STOP_SEC_DEFAULT_RESET_SAFE_8
    #undef BSW_STOP_SEC_DEFAULT_RESET_SAFE_8
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section
#elif defined BSW_START_SEC_DEFAULT_RESET_SAFE_16
    #undef BSW_START_SEC_DEFAULT_RESET_SAFE_16
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.protram.a2" awB
#elif defined BSW_STOP_SEC_DEFAULT_RESET_SAFE_16
    #undef BSW_STOP_SEC_DEFAULT_RESET_SAFE_16
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section
#elif defined BSW_START_SEC_DEFAULT_RESET_SAFE_32
    #undef BSW_START_SEC_DEFAULT_RESET_SAFE_32
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.protram.a4" awB
#elif defined BSW_STOP_SEC_DEFAULT_RESET_SAFE_32
    #undef BSW_STOP_SEC_DEFAULT_RESET_SAFE_32
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section
#elif defined BSW_START_SEC_DEFAULT_RESET_SAFE_UNSPECIFIED
    #undef BSW_START_SEC_DEFAULT_RESET_SAFE_UNSPECIFIED
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.protram.ax" awB
#elif defined BSW_STOP_SEC_DEFAULT_RESET_SAFE_UNSPECIFIED
    #undef BSW_STOP_SEC_DEFAULT_RESET_SAFE_UNSPECIFIED
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section

#elif defined BSW_START_SEC_DEFAULT_RESET_SAFE_RAM0_8
    #undef BSW_START_SEC_DEFAULT_RESET_SAFE_RAM0_8
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.protram0.a1" awB
#elif defined BSW_STOP_SEC_DEFAULT_RESET_SAFE_RAM0_8
    #undef BSW_STOP_SEC_DEFAULT_RESET_SAFE_RAM0_8
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_DEFAULT_RESET_SAFE_RAM0_16
    #undef BSW_START_SEC_DEFAULT_RESET_SAFE_RAM0_16
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.protram0.a2" awB
#elif defined BSW_STOP_SEC_DEFAULT_RESET_SAFE_RAM0_16
    #undef BSW_STOP_SEC_DEFAULT_RESET_SAFE_RAM0_16
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_DEFAULT_RESET_SAFE_RAM0_32
    #undef BSW_START_SEC_DEFAULT_RESET_SAFE_RAM0_32
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.protram0.a4" awB
#elif defined BSW_STOP_SEC_DEFAULT_RESET_SAFE_RAM0_32
    #undef BSW_STOP_SEC_DEFAULT_RESET_SAFE_RAM0_32
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_DEFAULT_RESET_SAFE_RAM0_UNSPECIFIED
    #undef BSW_START_SEC_DEFAULT_RESET_SAFE_RAM0_UNSPECIFIED
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.protram0.ax" awB
#elif defined BSW_STOP_SEC_DEFAULT_RESET_SAFE_RAM0_UNSPECIFIED
    #undef BSW_STOP_SEC_DEFAULT_RESET_SAFE_RAM0_UNSPECIFIED
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_DEFAULT_RESET_SAFE_RAM1_8
    #undef BSW_START_SEC_DEFAULT_RESET_SAFE_RAM1_8
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.protram1.a1" awB
#elif defined BSW_STOP_SEC_DEFAULT_RESET_SAFE_RAM1_8
    #undef BSW_STOP_SEC_DEFAULT_RESET_SAFE_RAM1_8
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_DEFAULT_RESET_SAFE_RAM1_16
    #undef BSW_START_SEC_DEFAULT_RESET_SAFE_RAM1_16
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.protram1.a2" awB
#elif defined BSW_STOP_SEC_DEFAULT_RESET_SAFE_RAM1_16
    #undef BSW_STOP_SEC_DEFAULT_RESET_SAFE_RAM1_16
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_DEFAULT_RESET_SAFE_RAM1_32
    #undef BSW_START_SEC_DEFAULT_RESET_SAFE_RAM1_32
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.protram1.a4" awB
#elif defined BSW_STOP_SEC_DEFAULT_RESET_SAFE_RAM1_32
    #undef BSW_STOP_SEC_DEFAULT_RESET_SAFE_RAM1_32
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_DEFAULT_RESET_SAFE_RAM1_UNSPECIFIED
    #undef BSW_START_SEC_DEFAULT_RESET_SAFE_RAM1_UNSPECIFIED
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.protram1.ax" awB
#elif defined BSW_STOP_SEC_DEFAULT_RESET_SAFE_RAM1_UNSPECIFIED
    #undef BSW_STOP_SEC_DEFAULT_RESET_SAFE_RAM1_UNSPECIFIED
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_DEFAULT_RESET_SAFE_RAM2_8
    #undef BSW_START_SEC_DEFAULT_RESET_SAFE_RAM2_8
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.protram2.a1" awB
#elif defined BSW_STOP_SEC_DEFAULT_RESET_SAFE_RAM2_8
    #undef BSW_STOP_SEC_DEFAULT_RESET_SAFE_RAM2_8
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_DEFAULT_RESET_SAFE_RAM2_16
    #undef BSW_START_SEC_DEFAULT_RESET_SAFE_RAM2_16
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.protram2.a2" awB
#elif defined BSW_STOP_SEC_DEFAULT_RESET_SAFE_RAM2_16
    #undef BSW_STOP_SEC_DEFAULT_RESET_SAFE_RAM2_16
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_DEFAULT_RESET_SAFE_RAM2_32
    #undef BSW_START_SEC_DEFAULT_RESET_SAFE_RAM2_32
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.protram2.a4" awB
#elif defined BSW_STOP_SEC_DEFAULT_RESET_SAFE_RAM2_32
    #undef BSW_STOP_SEC_DEFAULT_RESET_SAFE_RAM2_32
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_DEFAULT_RESET_SAFE_RAM2_UNSPECIFIED
    #undef BSW_START_SEC_DEFAULT_RESET_SAFE_RAM2_UNSPECIFIED
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.protram2.ax" awB
#elif defined BSW_STOP_SEC_DEFAULT_RESET_SAFE_RAM2_UNSPECIFIED
    #undef BSW_STOP_SEC_DEFAULT_RESET_SAFE_RAM2_UNSPECIFIED
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_CONST_SAVED_RECOVERY_ZONE_8
    #undef BSW_START_SEC_CONST_SAVED_RECOVERY_ZONE_8
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".rodata.bsw.a1" a
#elif defined BSW_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_8
    #undef BSW_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_8
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_CONST_SAVED_RECOVERY_ZONE_16
    #undef BSW_START_SEC_CONST_SAVED_RECOVERY_ZONE_16
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".rodata.bsw.a2" a
#elif defined BSW_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_16
    #undef BSW_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_16
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_CONST_SAVED_RECOVERY_ZONE_32
    #undef BSW_START_SEC_CONST_SAVED_RECOVERY_ZONE_32
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".rodata.bsw.a4" a
#elif defined BSW_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_32
    #undef BSW_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_32
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED
    #undef BSW_START_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".rodata.bsw" a
#elif defined BSW_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED
    #undef BSW_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section

#elif defined BSW_START_SEC_DEFAULT_CONST_8
    #undef BSW_START_SEC_DEFAULT_CONST_8
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".rodata.bsw.a1" a
#elif defined BSW_STOP_SEC_DEFAULT_CONST_8
    #undef BSW_STOP_SEC_DEFAULT_CONST_8
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section
#elif defined BSW_START_SEC_DEFAULT_CONST_16
    #undef BSW_START_SEC_DEFAULT_CONST_16
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".rodata.bsw.a2" a
#elif defined BSW_STOP_SEC_DEFAULT_CONST_16
    #undef BSW_STOP_SEC_DEFAULT_CONST_16
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section
#elif defined BSW_START_SEC_DEFAULT_CONST_32
    #undef BSW_START_SEC_DEFAULT_CONST_32
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".rodata.bsw.a4" a
#elif defined BSW_STOP_SEC_DEFAULT_CONST_32
    #undef BSW_STOP_SEC_DEFAULT_CONST_32
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section
#elif defined BSW_START_SEC_DEFAULT_CONST_UNSPECIFIED
    #undef BSW_START_SEC_DEFAULT_CONST_UNSPECIFIED
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".rodata.bsw.ax" a
#elif defined BSW_STOP_SEC_DEFAULT_CONST_UNSPECIFIED
    #undef BSW_STOP_SEC_DEFAULT_CONST_UNSPECIFIED
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section

	/* Calibration constants */
#elif defined BSW_START_SEC_DEFAULT_CALIB_8
    #undef BSW_START_SEC_DEFAULT_CALIB_8
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".caldata.a1" a
#elif defined BSW_STOP_SEC_DEFAULT_CALIB_8
    #undef BSW_STOP_SEC_DEFAULT_CALIB_8
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section
#elif defined BSW_START_SEC_DEFAULT_CALIB_16
    #undef BSW_START_SEC_DEFAULT_CALIB_16
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".caldata.a2" a
#elif defined BSW_STOP_SEC_DEFAULT_CALIB_16
    #undef BSW_STOP_SEC_DEFAULT_CALIB_16
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section
#elif defined BSW_START_SEC_DEFAULT_CALIB_32
    #undef BSW_START_SEC_DEFAULT_CALIB_32
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".caldata.a4" a
#elif defined BSW_STOP_SEC_DEFAULT_CALIB_32
    #undef BSW_STOP_SEC_DEFAULT_CALIB_32
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section
#elif defined BSW_START_SEC_DEFAULT_CALIB_UNSPECIFIED
    #undef BSW_START_SEC_DEFAULT_CALIB_UNSPECIFIED
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".caldata.ax" a
#elif defined BSW_STOP_SEC_DEFAULT_CALIB_UNSPECIFIED
    #undef BSW_STOP_SEC_DEFAULT_CALIB_UNSPECIFIED
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section

#elif defined BSW_START_SEC_SPRAM_CODE
    #undef BSW_START_SEC_SPRAM_CODE
    #if (defined(MCU_RB_MACHINE_FAM))
        #if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
            /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
            //#pragma section ".text_vle.spram" axv
        #else
            /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
            //#pragma section ".text.spram" ax
         #endif
    #else
        #error "MCU_RB_MACHINE_FAM undefined"
    #endif
#elif defined BSW_STOP_SEC_SPRAM_CODE
    #undef BSW_STOP_SEC_SPRAM_CODE
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section


#elif defined BSW_STOP_SEC_DEFAULT_CODE
    #undef BSW_STOP_SEC_DEFAULT_CODE
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section
#elif defined BSW_START_SEC_DEFAULT_CODE
    #undef BSW_START_SEC_DEFAULT_CODE
    #if (defined(MCU_RB_MACHINE_FAM))
        #if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
            /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
            //#pragma section ".text_vle.bsw" axv
        #else
            /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
            //#pragma section ".text.bsw" ax
        #endif
    #else
        #error "MCU_RB_MACHINE_FAM undefined"
    #endif

#elif defined BSW_START_SEC_LABEL_ONLY
    #undef BSW_START_SEC_LABEL_ONLY
    #if  defined(__arm__)
        /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
        #pragma section ".label_only"
    #else
        /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
        #pragma section ".label_only" awB
    #endif
#elif defined BSW_STOP_SEC_LABEL_ONLY
    #undef BSW_STOP_SEC_LABEL_ONLY
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
	#pragma section

#else
    #error "Bsw_MemMap.h, wrong #pragma command"
#endif


/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 *
 * 14.12.00_COMMON; 0     01.12.2014 NNR6KOR
 *   GIT to BASD Transfer:
 *   Tag: BASD_TRANSFER_1412_#1
 *   SHA1 Id: 4008553b23f659dbeeb6bca1ebd1d99d9e549cc9
 *
 * 14.09.00_COMMON; 0     20.08.2014 NNR6KOR
 *   GIT to BASD Transfer:
 *   Tag: BASD_TRANSFER_14.09.00_#1
 *   SHA1 Id: 5149885dabb89dcf8fd64b2a2b44194e48864615
 *
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:Bsw_MemMap$
 **********************************************************************************************************************
</BASDKey>*/

