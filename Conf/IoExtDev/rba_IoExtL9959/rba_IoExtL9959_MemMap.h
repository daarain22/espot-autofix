/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, 2013 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\rba_IoExtL9959$
* $Class_____:H$
* $Name______:rba_IoExtL9959_MemMap$
* $Variant___:AR40.5.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#define MEMMAP_ERROR

#if defined (START_WITH_IF)
/* RBA_IOEXTL9959 RAM cleared to zero after every reset : boolean */
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
#elif defined (RBA_IOEXTL9959_START_SEC_VAR_CLEARED_BOOLEAN)
    #define BSW_START_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef        RBA_IOEXTL9959_START_SEC_VAR_CLEARED_BOOLEAN
    #undef MEMMAP_ERROR
#elif defined (RBA_IOEXTL9959_STOP_SEC_VAR_CLEARED_BOOLEAN)
    #define BSW_STOP_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef        RBA_IOEXTL9959_STOP_SEC_VAR_CLEARED_BOOLEAN
    #undef MEMMAP_ERROR

/* RBA_IOEXTL9959 RAM cleared to zero after every reset : 8 bit values */
#elif defined (RBA_IOEXTL9959_START_SEC_VAR_CLEARED_8BIT)
    #define BSW_START_SEC_VAR_CLEARED_8
	#include "Bsw_MemMap.h"
    #undef        RBA_IOEXTL9959_START_SEC_VAR_CLEARED_8BIT
    #undef MEMMAP_ERROR
#elif defined (RBA_IOEXTL9959_STOP_SEC_VAR_CLEARED_8BIT)
    #define BSW_STOP_SEC_VAR_CLEARED_8
	#include "Bsw_MemMap.h"
    #undef        RBA_IOEXTL9959_STOP_SEC_VAR_CLEARED_8BIT
    #undef MEMMAP_ERROR

/* RBA_IOEXTL9959 RAM cleared to zero after every reset : 16 bit values */
#elif defined (RBA_IOEXTL9959_START_SEC_VAR_CLEARED_16BIT)
    #define BSW_START_SEC_VAR_CLEARED_16
	#include "Bsw_MemMap.h"
    #undef        RBA_IOEXTL9959_START_SEC_VAR_CLEARED_16BIT
    #undef MEMMAP_ERROR
#elif defined (RBA_IOEXTL9959_STOP_SEC_VAR_CLEARED_16BIT)
    #define BSW_STOP_SEC_VAR_CLEARED_16
	#include "Bsw_MemMap.h"
    #undef        RBA_IOEXTL9959_STOP_SEC_VAR_CLEARED_16BIT
    #undef MEMMAP_ERROR

/* RBA_IOEXTL9959 RAM cleared to zero after every reset : 32 bit values */
#elif defined (RBA_IOEXTL9959_START_SEC_VAR_CLEARED_32BIT)
    #define BSW_START_SEC_VAR_CLEARED_32
    #include "Bsw_MemMap.h"
    #undef        RBA_IOEXTL9959_START_SEC_VAR_CLEARED_32BIT
    #undef MEMMAP_ERROR
#elif defined (RBA_IOEXTL9959_STOP_SEC_VAR_CLEARED_32BIT)
    #define BSW_STOP_SEC_VAR_CLEARED_32
    #include "Bsw_MemMap.h"
    #undef        RBA_IOEXTL9959_STOP_SEC_VAR_CLEARED_32BIT
    #undef MEMMAP_ERROR

/* RBA_IOEXTL9959 RAM cleared to zero after every reset : unspecified size */
#elif defined (RBA_IOEXTL9959_START_SEC_VAR_CLEARED_UNSPECIFIED)
    #define BSW_START_SEC_VAR_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef        RBA_IOEXTL9959_START_SEC_VAR_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined (RBA_IOEXTL9959_STOP_SEC_VAR_CLEARED_UNSPECIFIED)
    #define BSW_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef        RBA_IOEXTL9959_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR

/* RBA_IOEXTL9959 Initialized RAM: boolean */
#elif defined (RBA_IOEXTL9959_START_SEC_VAR_BOOLEAN)
    #define BSW_START_SEC_VAR_INIT_8
    #include "Bsw_MemMap.h"
    #undef        RBA_IOEXTL9959_START_SEC_VAR_BOOLEAN
    #undef MEMMAP_ERROR
#elif defined (RBA_IOEXTL9959_STOP_SEC_VAR_BOOLEAN)
    #define BSW_STOP_SEC_VAR_INIT_8
    #include "Bsw_MemMap.h"
    #undef        RBA_IOEXTL9959_STOP_SEC_VAR_BOOLEAN
    #undef MEMMAP_ERROR

/* RBA_IOEXTL9959 Initialized RAM: 8 bit values */
#elif defined (RBA_IOEXTL9959_START_SEC_VAR_8BIT)
    #define BSW_START_SEC_VAR_INIT_8
    #include "Bsw_MemMap.h"
    #undef        RBA_IOEXTL9959_START_SEC_VAR_8BIT
    #undef MEMMAP_ERROR
#elif defined (RBA_IOEXTL9959_STOP_SEC_VAR_8BIT)
    #define BSW_STOP_SEC_VAR_INIT_8
    #include "Bsw_MemMap.h"
    #undef        RBA_IOEXTL9959_STOP_SEC_VAR_8BIT
    #undef MEMMAP_ERROR

/* RBA_IOEXTL9959 Initialized RAM: 16 bit values */
#elif defined (RBA_IOEXTL9959_START_SEC_VAR_16BIT)
    #define BSW_START_SEC_VAR_INIT_16
    #include "Bsw_MemMap.h"
    #undef        RBA_IOEXTL9959_START_SEC_VAR_16BIT
    #undef MEMMAP_ERROR
#elif defined (RBA_IOEXTL9959_STOP_SEC_VAR_16BIT)
    #define BSW_STOP_SEC_VAR_INIT_16
    #include "Bsw_MemMap.h"
    #undef        RBA_IOEXTL9959_STOP_SEC_VAR_16BIT
    #undef MEMMAP_ERROR

/* RBA_IOEXTL9959 Initialized RAM: 32 bit values */
#elif defined (RBA_IOEXTL9959_START_SEC_VAR_32BIT)
    #define BSW_START_SEC_VAR_INIT_32
    #include "Bsw_MemMap.h"
    #undef        RBA_IOEXTL9959_START_SEC_VAR_32BIT
    #undef MEMMAP_ERROR
#elif defined (RBA_IOEXTL9959_STOP_SEC_VAR_32BIT)
    #define BSW_STOP_SEC_VAR_INIT_32
    #include "Bsw_MemMap.h"
    #undef        RBA_IOEXTL9959_STOP_SEC_VAR_32BIT
    #undef MEMMAP_ERROR

/* RBA_IOEXTL9959 Initialized RAM: unspecified size */
#elif defined (RBA_IOEXTL9959_START_SEC_VAR_UNSPECIFIED)
    #define BSW_START_SEC_VAR_INIT_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef        RBA_IOEXTL9959_START_SEC_VAR_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined (RBA_IOEXTL9959_STOP_SEC_VAR_UNSPECIFIED)
    #define BSW_STOP_SEC_VAR_INIT_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef        RBA_IOEXTL9959_STOP_SEC_VAR_UNSPECIFIED
    #undef MEMMAP_ERROR

/* RBA_IOEXTL9959 Initialized fast RAM: boolean */
#elif defined (RBA_IOEXTL9959_START_SEC_VAR_FAST_BOOLEAN)
    #define BSW_START_SEC_VAR_FAST_INIT_8
    #include "Bsw_MemMap.h"
    #undef        RBA_IOEXTL9959_START_SEC_VAR_FAST_BOOLEAN
    #undef MEMMAP_ERROR
#elif defined (RBA_IOEXTL9959_STOP_SEC_VAR_FAST_BOOLEAN)
    #define BSW_STOP_SEC_VAR_FAST_INIT_8
    #include "Bsw_MemMap.h"
    #undef        RBA_IOEXTL9959_STOP_SEC_VAR_FAST_BOOLEAN
    #undef MEMMAP_ERROR

/* RBA_IOEXTL9959 Initialized fast RAM: 8 bit values */
#elif defined (RBA_IOEXTL9959_START_SEC_VAR_FAST_8BIT)
    #define BSW_START_SEC_VAR_FAST_INIT_8
    #include "Bsw_MemMap.h"
    #undef        RBA_IOEXTL9959_START_SEC_VAR_FAST_8BIT
    #undef MEMMAP_ERROR
#elif defined (RBA_IOEXTL9959_STOP_SEC_VAR_FAST_8BIT)
    #define BSW_STOP_SEC_VAR_FAST_INIT_8
    #include "Bsw_MemMap.h"
    #undef        RBA_IOEXTL9959_STOP_SEC_VAR_FAST_8BIT
    #undef MEMMAP_ERROR

/* RBA_IOEXTL9959 Initialized fast RAM: 16 bit values */
#elif defined (RBA_IOEXTL9959_START_SEC_VAR_FAST_16BIT)
    #define BSW_START_SEC_VAR_FAST_INIT_16
    #include "Bsw_MemMap.h"
    #undef        RBA_IOEXTL9959_START_SEC_VAR_FAST_16BIT
    #undef MEMMAP_ERROR
#elif defined (RBA_IOEXTL9959_STOP_SEC_VAR_FAST_16BIT)
    #define BSW_STOP_SEC_VAR_FAST_INIT_16
    #include "Bsw_MemMap.h"
    #undef        RBA_IOEXTL9959_STOP_SEC_VAR_FAST_16BIT
    #undef MEMMAP_ERROR

/* RBA_IOEXTL9959 Initialized fast RAM: 32 bit values */
#elif defined (RBA_IOEXTL9959_START_SEC_VAR_FAST_32BIT)
    #define BSW_START_SEC_VAR_FAST_INIT_32
    #include "Bsw_MemMap.h"
    #undef        RBA_IOEXTL9959_START_SEC_VAR_FAST_32BIT
    #undef MEMMAP_ERROR
#elif defined (RBA_IOEXTL9959_STOP_SEC_VAR_FAST_32BIT)
    #define BSW_STOP_SEC_VAR_FAST_INIT_32
    #include "Bsw_MemMap.h"
    #undef        RBA_IOEXTL9959_STOP_SEC_VAR_FAST_32BIT
    #undef MEMMAP_ERROR

/* RBA_IOEXTL9959 Initialized fast RAM: unspecified size */
#elif defined (RBA_IOEXTL9959_START_SEC_VAR_FAST_UNSPECIFIED)
    #define BSW_START_SEC_VAR_FAST_INIT_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef        RBA_IOEXTL9959_START_SEC_VAR_FAST_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined (RBA_IOEXTL9959_STOP_SEC_VAR_FAST_UNSPECIFIED)
    #define BSW_STOP_SEC_VAR_FAST_INIT_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef        RBA_IOEXTL9959_STOP_SEC_VAR_FAST_UNSPECIFIED
    #undef MEMMAP_ERROR

/* RBA_IOEXTL9959 Post Build Pointer: unspecified size */
#elif defined (RBA_IOEXTL9959_START_SEC_DEFAULT_PBS_CLEARED_UNSPECIFIED)
    #define BSW_START_SEC_VAR_PBS_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef        RBA_IOEXTL9959_START_SEC_DEFAULT_PBS_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined (RBA_IOEXTL9959_STOP_SEC_DEFAULT_PBS_CLEARED_UNSPECIFIED)
    #define BSW_STOP_SEC_VAR_PBS_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef        RBA_IOEXTL9959_STOP_SEC_DEFAULT_PBS_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR

/* RBA_IOEXTL9959 Const (ROM): boolean */
#elif defined (RBA_IOEXTL9959_START_SEC_CONST_BOOLEAN)
    #define BSW_START_SEC_CONST_8
    #include "Bsw_MemMap.h"
    #undef        RBA_IOEXTL9959_START_SEC_CONST_BOOLEAN
    #undef MEMMAP_ERROR
#elif defined (RBA_IOEXTL9959_STOP_SEC_CONST_BOOLEAN)
    #define BSW_STOP_SEC_CONST_8
    #include "Bsw_MemMap.h"
    #undef        RBA_IOEXTL9959_STOP_SEC_CONST_BOOLEAN
    #undef MEMMAP_ERROR

/* RBA_IOEXTL9959 Const (ROM): 8 bit values */
#elif defined (RBA_IOEXTL9959_START_SEC_CONST_8BIT)
    #define BSW_START_SEC_CONST_8
    #include "Bsw_MemMap.h"
    #undef        RBA_IOEXTL9959_START_SEC_CONST_8BIT
    #undef MEMMAP_ERROR
#elif defined (RBA_IOEXTL9959_STOP_SEC_CONST_8BIT)
    #define BSW_STOP_SEC_CONST_8
    #include "Bsw_MemMap.h"
    #undef        RBA_IOEXTL9959_STOP_SEC_CONST_8BIT
    #undef MEMMAP_ERROR

/* RBA_IOEXTL9959 Const (ROM): 16 bit values */
#elif defined (RBA_IOEXTL9959_START_SEC_CONST_16BIT)
    #define BSW_START_SEC_CONST_16
    #include "Bsw_MemMap.h"
    #undef        RBA_IOEXTL9959_START_SEC_CONST_16BIT
    #undef MEMMAP_ERROR
#elif defined (RBA_IOEXTL9959_STOP_SEC_CONST_16BIT)
    #define BSW_STOP_SEC_CONST_16
    #include "Bsw_MemMap.h"
    #undef        RBA_IOEXTL9959_STOP_SEC_CONST_16BIT
    #undef MEMMAP_ERROR

/* RBA_IOEXTL9959 Const (ROM): 32 bit values */
#elif defined (RBA_IOEXTL9959_START_SEC_CONST_32BIT)
    #define BSW_START_SEC_CONST_32
    #include "Bsw_MemMap.h"
    #undef        RBA_IOEXTL9959_START_SEC_CONST_32BIT
    #undef MEMMAP_ERROR
#elif defined (RBA_IOEXTL9959_STOP_SEC_CONST_32BIT)
    #define BSW_STOP_SEC_CONST_32
    #include "Bsw_MemMap.h"
    #undef        RBA_IOEXTL9959_STOP_SEC_CONST_32BIT
    #undef MEMMAP_ERROR

/* RBA_IOEXTL9959 Const (ROM): unspecified size */
#elif defined (RBA_IOEXTL9959_START_SEC_CONST_UNSPECIFIED)
    #define BSW_START_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef        RBA_IOEXTL9959_START_SEC_CONST_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined (RBA_IOEXTL9959_STOP_SEC_CONST_UNSPECIFIED)
    #define BSW_STOP_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef        RBA_IOEXTL9959_STOP_SEC_CONST_UNSPECIFIED
    #undef MEMMAP_ERROR

/* RBA_IOEXTL9959 post build Const (ROM): boolean */
#elif defined (RBA_IOEXTL9959_START_SEC_CONFIG_DATA_POSTBUILD_BOOLEAN)
    #define BSW_START_SEC_CONST_8
    #include "Bsw_MemMap.h"
    #undef        RBA_IOEXTL9959_START_SEC_CONFIG_DATA_POSTBUILD_BOOLEAN
	#undef MEMMAP_ERROR
#elif defined (RBA_IOEXTL9959_STOP_SEC_CONFIG_DATA_POSTBUILD_BOOLEAN)
    #define BSW_STOP_SEC_CONST_8
    #include "Bsw_MemMap.h"
    #undef        RBA_IOEXTL9959_STOP_SEC_CONFIG_DATA_POSTBUILD_BOOLEAN
	#undef MEMMAP_ERROR

/* RBA_IOEXTL9959 post build Const (ROM): 8 bit values */
#elif defined (RBA_IOEXTL9959_START_SEC_CONFIG_DATA_POSTBUILD_8BIT)
    #define BSW_START_SEC_CONST_8
    #include "Bsw_MemMap.h"
    #undef        RBA_IOEXTL9959_START_SEC_CONFIG_DATA_POSTBUILD_8BIT
    #undef MEMMAP_ERROR
#elif defined (RBA_IOEXTL9959_STOP_SEC_CONFIG_DATA_POSTBUILD_8BIT)
    #define BSW_STOP_SEC_CONST_8
    #include "Bsw_MemMap.h"
    #undef        RBA_IOEXTL9959_STOP_SEC_CONFIG_DATA_POSTBUILD_8BIT
    #undef MEMMAP_ERROR

/* RBA_IOEXTL9959 post build Const (ROM): 16 bit values */
#elif defined (RBA_IOEXTL9959_START_SEC_CONFIG_DATA_POSTBUILD_16BIT)
    #define BSW_START_SEC_CONST_16
    #include "Bsw_MemMap.h"
    #undef        RBA_IOEXTL9959_START_SEC_CONFIG_DATA_POSTBUILD_16BIT
    #undef MEMMAP_ERROR
#elif defined (RBA_IOEXTL9959_STOP_SEC_CONFIG_DATA_POSTBUILD_16BIT)
    #define BSW_STOP_SEC_CONST_16
    #include "Bsw_MemMap.h"
    #undef        RBA_IOEXTL9959_STOP_SEC_CONFIG_DATA_POSTBUILD_16BIT
    #undef MEMMAP_ERROR

/* RBA_IOEXTL9959 post build Const (ROM): 32 bit values */
#elif defined (RBA_IOEXTL9959_START_SEC_CONFIG_DATA_POSTBUILD_32BIT)
    #define BSW_START_SEC_CONST_32
    #include "Bsw_MemMap.h"
    #undef        RBA_IOEXTL9959_START_SEC_CONFIG_DATA_POSTBUILD_32BIT
    #undef MEMMAP_ERROR
#elif defined (RBA_IOEXTL9959_STOP_SEC_CONFIG_DATA_POSTBUILD_32BIT)
    #define BSW_STOP_SEC_CONST_32
    #include "Bsw_MemMap.h"
    #undef        RBA_IOEXTL9959_STOP_SEC_CONFIG_DATA_POSTBUILD_32BIT
    #undef MEMMAP_ERROR

/* RBA_IOEXTL9959 post build Const (ROM): unspecified size */
#elif defined (RBA_IOEXTL9959_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED)
    #define BSW_START_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef        RBA_IOEXTL9959_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined (RBA_IOEXTL9959_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED)
    #define BSW_STOP_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef        RBA_IOEXTL9959_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
    #undef MEMMAP_ERROR

/* RBA_IOEXTL9959 Slow Code */
#elif defined (RBA_IOEXTL9959_START_SEC_CODE_SLOW)
    #define  BSW_START_SEC_CODE
	#include "Bsw_MemMap.h"
    #undef        RBA_IOEXTL9959_START_SEC_CODE_SLOW
    #undef MEMMAP_ERROR
#elif defined (RBA_IOEXTL9959_STOP_SEC_CODE_SLOW)
    #define  BSW_STOP_SEC_CODE
	#include "Bsw_MemMap.h"
    #undef        RBA_IOEXTL9959_STOP_SEC_CODE_SLOW
    #undef MEMMAP_ERROR

/* RBA_IOEXTL9959 Code */
#elif defined (RBA_IOEXTL9959_START_SEC_CODE)
    #define BSW_START_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef        RBA_IOEXTL9959_START_SEC_CODE
    #undef MEMMAP_ERROR
#elif defined (RBA_IOEXTL9959_STOP_SEC_CODE)
    #define BSW_STOP_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef        RBA_IOEXTL9959_STOP_SEC_CODE
    #undef MEMMAP_ERROR

/* RBA_IOEXTL9959 Fast Code */
#elif defined (RBA_IOEXTL9959_START_SEC_CODE_FAST)
    #define BSW_START_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef        RBA_IOEXTL9959_START_SEC_CODE_FAST
    #undef MEMMAP_ERROR
#elif defined (RBA_IOEXTL9959_STOP_SEC_CODE_FAST)
    #define BSW_STOP_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef        RBA_IOEXTL9959_STOP_SEC_CODE_FAST
    #undef MEMMAP_ERROR


#endif /* START_WITH_IF */

#ifdef MEMMAP_ERROR
  #error "rba_IoExtL9959_MemMap.h, wrong #pragma command"
#endif

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.5.0.0; 0     15.12.2014 JHA5KOR
 *   Memmap update based on 
 *   SHA1 ID- d6e5b89f2e94f2a1bca1bc8937b66e741df75726
 * 
 * AR40.3.1.0; 0     16.04.2014 JHA5KOR
 *   CSCRM00646378
 * 
 * AR40.2.1.0; 1     28.10.2013 JHA5KOR
 *   GIT-BASD transfer
 * 
 * AR40.2.1.0; 0     21.10.2013 JHA5KOR
 *   CSCRM00560124 - Memmap header concept
 * 
 * AR40.1.2.0; 0     15.05.2013 JSC1FE
 *   BASD Transfer 05/2013
 * 
 * AR40.1.0.0; 0     25.01.2013 ROG2SI
 *   BASD Transfer 01/2013
 * 
 * AR40.0.3.0; 0     02.10.2012 ROG2SI
 *   BASD Transfer Oct. 2012
 * 
 * AR40.0.2.0; 1     24.07.2012 ROG2SI
 *   BASD Transfer 07/2012
 * 
 * AR40.0.2.0; 0     29.06.2012 ROG2SI
 *   
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:rba_IoExtL9959_MemMap$
 **********************************************************************************************************************
</BASDKey>*/

