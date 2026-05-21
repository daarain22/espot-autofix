/*<RBHead>
 ***********************************************************************************************************************
 *                                                                                                                     *
 *                                                  ROBERT BOSCH GMBH                                                  *
 *                                                      STUTTGART                                                      *
 *                                                                                                                     *
 *                                    Alle Rechte vorbehalten - All rights reserved                                    *
 *                                                                                                                     *
 ***********************************************************************************************************************

 ***********************************************************************************************************************
 * Administrative information (automatically filled in by eASEE)
 ***********************************************************************************************************************
 *
 * $Filename__:rba_MemLay_MemMap.h$
 *
 * $Author____:SBR6KOR$
 *
 * $Function__:.$
 *
 ***********************************************************************************************************************
 * $Domain____:SDOM$
 * $User______:JWI2SI$
 * $Date______:02.11.2015$
 * $Class_____:SWHDR$
 * $Name______:rba_MemLay_MemMap$
 * $Variant___:1.23.0_COMMON_PF$
 * $Revision__:0$
 * $Type______:H$
 * $State_____:AVAILABLE$
 * $Generated_:$
 ***********************************************************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 ***********************************************************************************************************************
</RBHead>*/


/* <component>_MemMap.h for AUTOSAR Memory Mapping R4.0 Rev 3 */
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
#if defined RBA_MEMLAY_START_SEC_VAR_CLEARED_8
    #undef RBA_MEMLAY_START_SEC_VAR_CLEARED_8
    #define BSW_START_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"
#elif defined RBA_MEMLAY_STOP_SEC_VAR_CLEARED_8
    #undef RBA_MEMLAY_STOP_SEC_VAR_CLEARED_8
	#define BSW_STOP_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"
#elif defined RBA_MEMLAY_START_SEC_VAR_CLEARED_16
    #undef RBA_MEMLAY_START_SEC_VAR_CLEARED_16
    #define BSW_START_SEC_VAR_CLEARED_16
    #include "Bsw_MemMap.h"
#elif defined RBA_MEMLAY_STOP_SEC_VAR_CLEARED_16
    #undef RBA_MEMLAY_STOP_SEC_VAR_CLEARED_16
	#define BSW_STOP_SEC_VAR_CLEARED_16
    #include "Bsw_MemMap.h"
#elif defined RBA_MEMLAY_START_SEC_VAR_CLEARED_32
    #undef RBA_MEMLAY_START_SEC_VAR_CLEARED_32
    #define BSW_START_SEC_VAR_CLEARED_32
    #include "Bsw_MemMap.h"
#elif defined RBA_MEMLAY_STOP_SEC_VAR_CLEARED_32
    #undef RBA_MEMLAY_STOP_SEC_VAR_CLEARED_32
	#define BSW_STOP_SEC_VAR_CLEARED_32
    #include "Bsw_MemMap.h"
#elif defined RBA_MEMLAY_START_SEC_VAR_CLEARED_UNSPECIFIED
    #undef RBA_MEMLAY_START_SEC_VAR_CLEARED_UNSPECIFIED
    #define BSW_START_SEC_VAR_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
#elif defined RBA_MEMLAY_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #undef RBA_MEMLAY_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #define BSW_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"

#elif defined RBA_MEMLAY_START_SEC_DEFAULT_RAM1_CLEARED_32
    #undef RBA_MEMLAY_START_SEC_DEFAULT_RAM1_CLEARED_32
    #define BSW_START_SEC_RAM1_CLEARED_32
    #include "Bsw_MemMap.h"
#elif defined RBA_MEMLAY_STOP_SEC_DEFAULT_RAM1_CLEARED_32
    #undef RBA_MEMLAY_STOP_SEC_DEFAULT_RAM1_CLEARED_32
    #define BSW_STOP_SEC_RAM1_CLEARED_32
    #include "Bsw_MemMap.h"

#elif defined RBA_MEMLAY_START_SEC_DEFAULT_RAM2_CLEARED_32
    #undef RBA_MEMLAY_START_SEC_DEFAULT_RAM2_CLEARED_32
    #define BSW_START_SEC_RAM2_CLEARED_32
    #include "Bsw_MemMap.h"
#elif defined RBA_MEMLAY_STOP_SEC_DEFAULT_RAM2_CLEARED_32
    #undef RBA_MEMLAY_STOP_SEC_DEFAULT_RAM2_CLEARED_32
    #define BSW_STOP_SEC_RAM2_CLEARED_32
    #include "Bsw_MemMap.h"

/* EnvRam Core 0 (EnvRam0) */
#elif defined RBA_MEMLAY_START_SEC_ENV_RAM0_8
    #undef RBA_MEMLAY_START_SEC_ENV_RAM0_8
    #ifdef __TASKING__
        #pragma section all "envram.a1"
    #else
        #pragma section ".bss.envram.a1" awB
    #endif
#elif defined RBA_MEMLAY_STOP_SEC_ENV_RAM0_8
    #undef RBA_MEMLAY_STOP_SEC_ENV_RAM0_8
    #ifdef __TASKING__
        #pragma section all default
    #else
        #pragma section
    #endif

#elif defined RBA_MEMLAY_START_SEC_ENV_RAM0_16
    #undef RBA_MEMLAY_START_SEC_ENV_RAM0_16
    #ifdef __TASKING__
        #pragma section all "envram.a2"
    #else
        #pragma section ".bss.envram.a2" awB
    #endif
#elif defined RBA_MEMLAY_STOP_SEC_ENV_RAM0_16
    #undef RBA_MEMLAY_STOP_SEC_ENV_RAM0_16
    #ifdef __TASKING__
        #pragma section all default
    #else
        #pragma section
    #endif

#elif defined RBA_MEMLAY_START_SEC_ENV_RAM0_32
    #undef RBA_MEMLAY_START_SEC_ENV_RAM0_32
    #ifdef __TASKING__
        #pragma section all "envram.a4"
    #else
        #pragma section ".bss.envram.a4" awB
    #endif
#elif defined RBA_MEMLAY_STOP_SEC_ENV_RAM0_32
    #undef RBA_MEMLAY_STOP_SEC_ENV_RAM0_32
    #ifdef __TASKING__
        #pragma section all default
    #else
        #pragma section
    #endif

#elif defined RBA_MEMLAY_START_SEC_RAM0_A32768
    #undef RBA_MEMLAY_START_SEC_RAM0_A32768
    #ifdef __TASKING__
        #pragma section all "ram0_a32768"
    #else
        #pragma section ".bss.ram0_a32768" awB
    #endif
#elif defined RBA_MEMLAY_STOP_SEC_RAM0_A32768
    #undef RBA_MEMLAY_STOP_SEC_RAM0_A32768
    #ifdef __TASKING__
        #pragma section all default
    #else
        #pragma section
    #endif

#elif defined RBA_MEMLAY_START_SEC_RAM0_A16384
    #undef RBA_MEMLAY_START_SEC_RAM0_A16384
    #ifdef __TASKING__
        #pragma section all "ram0_a16384"
    #else
        #pragma section ".bss.ram0_a16384" awB
    #endif
#elif defined RBA_MEMLAY_STOP_SEC_RAM0_A16384
    #undef RBA_MEMLAY_STOP_SEC_RAM0_A16384
    #ifdef __TASKING__
        #pragma section all default
    #else
        #pragma section
    #endif

#elif defined RBA_MEMLAY_START_SEC_RAM0_A8192
    #undef RBA_MEMLAY_START_SEC_RAM0_A8192
    #ifdef __TASKING__
        #pragma section all "ram0_a8192"
    #else
        #pragma section ".bss.ram0_a8192" awB
    #endif
#elif defined RBA_MEMLAY_STOP_SEC_RAM0_A8192
    #undef RBA_MEMLAY_STOP_SEC_RAM0_A8192
    #ifdef __TASKING__
        #pragma section all default
    #else
        #pragma section
    #endif

#elif defined RBA_MEMLAY_START_SEC_RAM0_A4096
    #undef RBA_MEMLAY_START_SEC_RAM0_A4096
    #ifdef __TASKING__
        #pragma section all "ram0_a4096"
    #else
        #pragma section ".bss.ram0_a4096" awB
    #endif
#elif defined RBA_MEMLAY_STOP_SEC_RAM0_A4096
    #undef RBA_MEMLAY_STOP_SEC_RAM0_A4096
    #ifdef __TASKING__
        #pragma section all default
    #else
        #pragma section
    #endif

#elif defined RBA_MEMLAY_START_SEC_RAM0_A2048
    #undef RBA_MEMLAY_START_SEC_RAM0_A2048
    #ifdef __TASKING__
        #pragma section all "ram0_a2048"
    #else
        #pragma section ".bss.ram0_a2048" awB
    #endif
#elif defined RBA_MEMLAY_STOP_SEC_RAM0_A2048
    #undef RBA_MEMLAY_STOP_SEC_RAM0_A2048
    #ifdef __TASKING__
        #pragma section all default
    #else
        #pragma section
    #endif

#elif defined RBA_MEMLAY_START_SEC_RAM0_A1024
    #undef RBA_MEMLAY_START_SEC_RAM0_A1024
    #ifdef __TASKING__
        #pragma section all "ram0_a1024"
    #else
        #pragma section ".bss.ram0_a1024" awB
    #endif
#elif defined RBA_MEMLAY_STOP_SEC_RAM0_A1024
    #undef RBA_MEMLAY_STOP_SEC_RAM0_A1024
    #ifdef __TASKING__
        #pragma section all default
    #else
        #pragma section
    #endif

#elif defined RBA_MEMLAY_START_SEC_RAM0_A512
    #undef RBA_MEMLAY_START_SEC_RAM0_A512
    #ifdef __TASKING__
        #pragma section all "ram0_a512"
    #else
        #pragma section ".bss.ram0_a512" awB
    #endif
#elif defined RBA_MEMLAY_STOP_SEC_RAM0_A512
    #undef RBA_MEMLAY_STOP_SEC_RAM0_512
    #ifdef __TASKING__
        #pragma section all default
    #else
        #pragma section
    #endif

#elif defined RBA_MEMLAY_START_SEC_RAM0_A256
    #undef RBA_MEMLAY_START_SEC_RAM0_A256
    #ifdef __TASKING__
        #pragma section all "ram0_a256"
    #else
        #pragma section ".bss.ram0_a256" awB
    #endif
#elif defined RBA_MEMLAY_STOP_SEC_RAM0_A256
    #undef RBA_MEMLAY_STOP_SEC_RAM0_A256
    #ifdef __TASKING__
        #pragma section all default
    #else
        #pragma section
    #endif

#elif defined RBA_MEMLAY_START_SEC_RAM0_A128
    #undef RBA_MEMLAY_START_SEC_RAM0_A128
    #ifdef __TASKING__
        #pragma section all ".bss.ram0_a128"
    #else
        #pragma section ".bss.ram0_a128" awB
    #endif
#elif defined RBA_MEMLAY_STOP_SEC_RAM0_A128
    #undef RBA_MEMLAY_STOP_SEC_RAM0_A128
    #ifdef __TASKING__
        #pragma section all default
    #else
        #pragma section
    #endif

#elif defined RBA_MEMLAY_START_SEC_RAM0_A64
    #undef RBA_MEMLAY_START_SEC_RAM0_A64
    #ifdef __TASKING__
        #pragma section all "ram0_a64"
    #else
        #pragma section ".bss.ram0_a64" awB
    #endif
#elif defined RBA_MEMLAY_STOP_SEC_RAM0_A64
    #undef RBA_MEMLAY_STOP_SEC_RAM0_A64
    #ifdef __TASKING__
        #pragma section all default
    #else
        #pragma section
    #endif

#elif defined RBA_MEMLAY_START_SEC_RAM0_A32
    #undef RBA_MEMLAY_START_SEC_RAM0_A32
    #ifdef __TASKING__
        #pragma section all "ram0_a32"
    #else
        #pragma section ".bss.ram0_a32" awB
    #endif
#elif defined RBA_MEMLAY_STOP_SEC_RAM0_A32
    #undef RBA_MEMLAY_STOP_SEC_RAM0_A32
    #ifdef __TASKING__
        #pragma section all default
    #else
        #pragma section
    #endif

#elif defined RBA_MEMLAY_START_SEC_RAM0_A16
    #undef RBA_MEMLAY_START_SEC_RAM0_A16
    #ifdef __TASKING__
        #pragma section all "ram0_a16"
    #else
        #pragma section ".bss.ram0_a16" awB
    #endif
#elif defined RBA_MEMLAY_STOP_SEC_RAM0_A16
    #undef RBA_MEMLAY_STOP_SEC_RAM0_A16
    #ifdef __TASKING__
        #pragma section all default
    #else
        #pragma section
    #endif

#elif defined RBA_MEMLAY_START_SEC_RAM0_A8
    #undef RBA_MEMLAY_START_SEC_RAM0_A8
    #ifdef __TASKING__
        #pragma section all "ram0_a8"
    #else
        #pragma section ".bss.ram0_a8" awB
    #endif
#elif defined RBA_MEMLAY_STOP_SEC_RAM0_A8
    #undef RBA_MEMLAY_STOP_SEC_RAM0_A8
    #ifdef __TASKING__
        #pragma section all default
    #else
        #pragma section
    #endif

#elif defined RBA_MEMLAY_START_SEC_RAM1_A128
    #undef RBA_MEMLAY_START_SEC_RAM1_A128
    #ifdef __TASKING__
        #pragma section all "ram1_a128"
    #else
        #pragma section ".bss.ram1_a128" awB
    #endif
#elif defined RBA_MEMLAY_STOP_SEC_RAM1_A128
    #undef RBA_MEMLAY_STOP_SEC_RAM1_A128
    #ifdef __TASKING__
        #pragma section all default
    #else
        #pragma section
    #endif

/* Used for global or static variables that are
    initialized with values after every reset */
#elif defined RBA_MEMLAY_START_SEC_VAR_INIT_8
    #undef RBA_MEMLAY_START_SEC_VAR_INIT_8
    #define BSW_START_SEC_VAR_INIT_8
    #include "Bsw_MemMap.h"
#elif defined RBA_MEMLAY_STOP_SEC_VAR_INIT_8
    #undef RBA_MEMLAY_STOP_SEC_VAR_INIT_8
	#define BSW_STOP_SEC_VAR_INIT_8
    #include "Bsw_MemMap.h"
#elif defined RBA_MEMLAY_START_SEC_VAR_INIT_16
    #undef RBA_MEMLAY_START_SEC_VAR_INIT_16
    #define BSW_START_SEC_VAR_INIT_16
    #include "Bsw_MemMap.h"
#elif defined RBA_MEMLAY_STOP_SEC_VAR_INIT_16
    #undef RBA_MEMLAY_STOP_SEC_VAR_INIT_16
	#define BSW_STOP_SEC_VAR_INIT_16
    #include "Bsw_MemMap.h"
#elif defined RBA_MEMLAY_START_SEC_VAR_INIT_32
    #undef RBA_MEMLAY_START_SEC_VAR_INIT_32
    #define BSW_START_SEC_VAR_INIT_32
    #include "Bsw_MemMap.h"
#elif defined RBA_MEMLAY_STOP_SEC_VAR_INIT_32
    #undef RBA_MEMLAY_STOP_SEC_VAR_INIT_32
	#define BSW_STOP_SEC_VAR_INIT_32
    #include "Bsw_MemMap.h"

/* Used for global or static variables that are used in fast tasks and
    cleared to zero after every reset */
#elif defined RBA_MEMLAY_START_SEC_VAR_FAST_CLEARED_8
    #undef RBA_MEMLAY_START_SEC_VAR_FAST_CLEARED_8
    #define BSW_START_SEC_VAR_FAST_CLEARED_8
    #include "Bsw_MemMap.h"
#elif defined RBA_MEMLAY_STOP_SEC_VAR_FAST_CLEARED_8
    #undef RBA_MEMLAY_STOP_SEC_VAR_FAST_CLEARED_8
	#define BSW_STOP_SEC_VAR_FAST_CLEARED_8
    #include "Bsw_MemMap.h"
#elif defined RBA_MEMLAY_START_SEC_VAR_FAST_CLEARED_16
    #undef RBA_MEMLAY_START_SEC_VAR_FAST_CLEARED_16
    #define BSW_START_SEC_VAR_FAST_CLEARED_16
    #include "Bsw_MemMap.h"
#elif defined RBA_MEMLAY_STOP_SEC_VAR_FAST_CLEARED_16
    #undef RBA_MEMLAY_STOP_SEC_VAR_FAST_CLEARED_16
	#define BSW_STOP_SEC_VAR_FAST_CLEARED_16
    #include "Bsw_MemMap.h"
#elif defined RBA_MEMLAY_START_SEC_VAR_FAST_CLEARED_32
    #undef RBA_MEMLAY_START_SEC_VAR_FAST_CLEARED_32
    #define BSW_START_SEC_VAR_FAST_CLEARED_32
    #include "Bsw_MemMap.h"
#elif defined RBA_MEMLAY_STOP_SEC_VAR_FAST_CLEARED_32
    #undef RBA_MEMLAY_STOP_SEC_VAR_FAST_CLEARED_32
	#define BSW_STOP_SEC_VAR_FAST_CLEARED_32
    #include "Bsw_MemMap.h"


/* Used for global or static variables that are used in fast tasks and
    initialized with values after every reset */
#elif defined RBA_MEMLAY_START_SEC_VAR_FAST_INIT_8
    #undef RBA_MEMLAY_START_SEC_VAR_FAST_INIT_8
    #define BSW_START_SEC_VAR_FAST_INIT_8
    #include "Bsw_MemMap.h"
#elif defined RBA_MEMLAY_STOP_SEC_VAR_FAST_INIT_8
    #undef RBA_MEMLAY_STOP_SEC_VAR_FAST_INIT_8
	#define BSW_STOP_SEC_VAR_FAST_INIT_8
    #include "Bsw_MemMap.h"
#elif defined RBA_MEMLAY_START_SEC_VAR_FAST_INIT_16
    #undef RBA_MEMLAY_START_SEC_VAR_FAST_INIT_16
    #define BSW_START_SEC_VAR_FAST_INIT_16
    #include "Bsw_MemMap.h"
#elif defined RBA_MEMLAY_STOP_SEC_VAR_FAST_INIT_16
    #undef RBA_MEMLAY_STOP_SEC_VAR_FAST_INIT_16
	#define BSW_STOP_SEC_VAR_FAST_INIT_16
    #include "Bsw_MemMap.h"
#elif defined RBA_MEMLAY_START_SEC_VAR_FAST_INIT_32
    #undef RBA_MEMLAY_START_SEC_VAR_FAST_INIT_32
    #define BSW_START_SEC_VAR_FAST_INIT_32
    #include "Bsw_MemMap.h"
#elif defined RBA_MEMLAY_STOP_SEC_VAR_FAST_INIT_32
    #undef RBA_MEMLAY_STOP_SEC_VAR_FAST_INIT_32
	#define BSW_STOP_SEC_VAR_FAST_INIT_32
    #include "Bsw_MemMap.h"

#elif defined RBA_MEMLAY_START_SEC_PROT_RAM0_8
    #undef RBA_MEMLAY_START_SEC_PROT_RAM0_8
    #define BSW_START_SEC_VAR_RESET_SAFE_8
    #include "Bsw_MemMap.h"
#elif defined RBA_MEMLAY_STOP_SEC_PROT_RAM0_8
    #undef RBA_MEMLAY_STOP_SEC_PROT_RAM0_8
    #define BSW_STOP_SEC_VAR_RESET_SAFE_8
    #include "Bsw_MemMap.h"
#elif defined RBA_MEMLAY_START_SEC_PROT_RAM1_16
    #undef RBA_MEMLAY_START_SEC_PROT_RAM1_16
    #ifdef __TASKING__
        #pragma section all "protram1.a2"
    #else
        #pragma section ".bss.protram1.a2" awB
    #endif
#elif defined RBA_MEMLAY_STOP_SEC_PROT_RAM1_16
    #undef RBA_MEMLAY_STOP_SEC_PROT_RAM1_16
    #ifdef __TASKING__
        #pragma section all default
    #else
        #pragma section
    #endif
#elif defined RBA_MEMLAY_START_SEC_PROT_RAM1_32
    #undef RBA_MEMLAY_START_SEC_PROT_RAM1_32
    #ifdef __TASKING__
        #pragma section all "protram1.a4"
    #else
        #pragma section ".bss.protram1.a4" awB
    #endif
#elif defined RBA_MEMLAY_STOP_SEC_PROT_RAM1_32
    #undef RBA_MEMLAY_STOP_SEC_PROT_RAM1_32
    #ifdef __TASKING__
        #pragma section all default
    #else
        #pragma section
    #endif

/* Global or static constants */
#elif defined RBA_MEMLAY_START_SEC_CONST_8
    #undef RBA_MEMLAY_START_SEC_CONST_8
    #define BSW_START_SEC_CONST_8
    #include "Bsw_MemMap.h"
#elif defined RBA_MEMLAY_STOP_SEC_CONST_8
    #undef RBA_MEMLAY_STOP_SEC_CONST_8
	#define BSW_STOP_SEC_CONST_8
    #include "Bsw_MemMap.h"
#elif defined RBA_MEMLAY_START_SEC_CONST_16
    #undef RBA_MEMLAY_START_SEC_CONST_16
    #define BSW_START_SEC_CONST_16
    #include "Bsw_MemMap.h"
#elif defined RBA_MEMLAY_STOP_SEC_CONST_16
    #undef RBA_MEMLAY_STOP_SEC_CONST_16
	#define BSW_STOP_SEC_CONST_16
    #include "Bsw_MemMap.h"
#elif defined RBA_MEMLAY_START_SEC_CONST_32
    #undef RBA_MEMLAY_START_SEC_CONST_32
    #define BSW_START_SEC_CONST_32
    #include "Bsw_MemMap.h"
#elif defined RBA_MEMLAY_STOP_SEC_CONST_32
    #undef RBA_MEMLAY_STOP_SEC_CONST_32
	#define BSW_STOP_SEC_CONST_32
    #include "Bsw_MemMap.h"


#elif defined RBA_MEMLAY_START_SEC_CODE
    #define  BSW_START_SEC_CODE
	#include "Bsw_MemMap.h"
    #undef RBA_MEMLAY_START_SEC_CODE

#elif defined RBA_MEMLAY_STOP_SEC_CODE
    #define  BSW_STOP_SEC_CODE
	#include "Bsw_MemMap.h"
    #undef RBA_MEMLAY_STOP_SEC_CODE

/* Code that shall go into fast code memory segments */
#elif defined RBA_MEMLAY_START_SEC_CODE_FAST
    #define  BSW_START_SEC_CODE_FAST
	#include "Bsw_MemMap.h"
    #undef RBA_MEMLAY_START_SEC_CODE_FAST
#elif defined RBA_MEMLAY_STOP_SEC_CODE_FAST
    #define  BSW_STOP_SEC_CODE_FAST
	#include "Bsw_MemMap.h"
    #undef RBA_MEMLAY_STOP_SEC_CODE_FAST


#elif defined RBA_MEMLAY_START_SEC_VAR_DMA_BUFFER
    #undef RBA_MEMLAY_START_SEC_VAR_DMA_BUFFER
    #ifdef __TASKING__
        #pragma section all "dma_buffer.a4"
    #else
        #pragma section ".bss.dma_buffer.a4" awB
    #endif
#elif defined RBA_MEMLAY_STOP_SEC_VAR_DMA_BUFFER
    #undef RBA_MEMLAY_STOP_SEC_VAR_DMA_BUFFER
    #ifdef __TASKING__
        #pragma section all default
    #else
        #pragma section
    #endif

/* Measurement Points */
#elif defined RBA_MEMLAY_START_SEC_MPRAM_8
    #undef RBA_MEMLAY_START_SEC_MPRAM_8
    #ifdef __TASKING__
        #pragma section all "mpdisplay.a1"
    #else
        #pragma section ".bss.mpdisplay.a1" awB
    #endif
#elif defined RBA_MEMLAY_STOP_SEC_MPRAM_8
    #undef RBA_MEMLAY_STOP_SEC_MPRAM_8
    #ifdef __TASKING__
        #pragma section all default
    #else
        #pragma section
    #endif
#elif defined RBA_MEMLAY_START_SEC_MPRAM_16
    #undef RBA_MEMLAY_START_SEC_MPRAM_16
    #ifdef __TASKING__
        #pragma section all "mpdisplay.a2"
    #else
        #pragma section ".bss.mpdisplay.a2" awB
    #endif
#elif defined RBA_MEMLAY_STOP_SEC_MPRAM_16
    #undef RBA_MEMLAY_STOP_SEC_MPRAM_16
    #ifdef __TASKING__
        #pragma section all default
    #else
        #pragma section
    #endif
#elif defined RBA_MEMLAY_START_SEC_MPRAM_32
    #undef RBA_MEMLAY_START_SEC_MPRAM_32
    #ifdef __TASKING__
        #pragma section all "mpdisplay.a4"
    #else
        #pragma section ".bss.mpdisplay.a4" awB
    #endif
#elif defined RBA_MEMLAY_STOP_SEC_MPRAM_32
    #undef RBA_MEMLAY_STOP_SEC_MPRAM_32
    #ifdef __TASKING__
        #pragma section all default
    #else
        #pragma section
    #endif

#elif defined RBA_MEMLAY_START_SEC_LABEL_ONLY
    #undef RBA_MEMLAY_START_SEC_LABEL_ONLY
    #define BSW_START_SEC_LABEL_ONLY
    #include "Bsw_MemMap.h"
#elif defined RBA_MEMLAY_STOP_SEC_LABEL_ONLY
    #undef RBA_MEMLAY_STOP_SEC_LABEL_ONLY
    #define BSW_STOP_SEC_LABEL_ONLY
    #include "Bsw_MemMap.h"

#else
    #error "rba_MemLay_MemMap.h: unknown MemMap define "
#endif

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History
 * 
 * 1.23.0_COMMON_PF; 0     02.11.2015 JWI2SI
 *   1.23.0
 * 
 * 1.21.0_COMMON_PF; 0     25.04.2015 JWI2SI
 *   Config for rba_MemLay 1.21.1
 * 
 * 1.15.0_ESA_COMMON; 0     03.02.2015 SMT6KOR
 *   AR40.4.0.0
 * 
 * 1.13.0_ESA_COMMON; 0     01.08.2014 WOW2ABT
 *   linker files without safeguard
 * 
 * 1.8.0_ESA_COMMON; 0     28.11.2013 MOR2ABT
 *   Transferred from BASD:
 *   ECU_CFG : rba_MemLay \ AR40.1.1.0_COMMON; 2 (\Comp\rba_MemLay)
 * 
 * 1.6.0_ESA_COMMON; 0     14.06.2013 MOR2ABT
 *   Transferred from BASD:
 *   ECU_CFG : rba_MemLay \ AR40.0.6.0_COMMON; 0
 * 
 * $
 *
 ***********************************************************************************************************************
</RBHead>*/












