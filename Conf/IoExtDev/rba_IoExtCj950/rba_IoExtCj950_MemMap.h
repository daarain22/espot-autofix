/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
 *************************************************************************
 *    Administrative Information (automatically filled in by eASEE)      *
 *************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 *************************************************************************
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *
 *************************************************************************
</RBHead>*/

/* MemMap.h for AUTOSAR Memory Mapping R4.0 Rev 3 */
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
#define MEMMAP_ERROR

/* RBA_IOEXTCJ950 Post Build ConfigData (ROM): unspecified size */
#if defined RBA_IOEXTCJ950_START_SEC_CONST_CONFIG_DATA_POSTBUILD_UNSPECIFIED
    # define BSW_START_SEC_CONST_UNSPECIFIED
        # include "Bsw_MemMap.h"
    # undef RBA_IOEXTCJ950_START_SEC_CONST_CONFIG_DATA_POSTBUILD_UNSPECIFIED
    # undef MEMMAP_ERROR
#elif defined RBA_IOEXTCJ950_STOP_SEC_CONST_CONFIG_DATA_POSTBUILD_UNSPECIFIED
    # define BSW_STOP_SEC_CONST_UNSPECIFIED
        # include "Bsw_MemMap.h"
    # undef RBA_IOEXTCJ950_STOP_SEC_CONST_CONFIG_DATA_POSTBUILD_UNSPECIFIED
    # undef MEMMAP_ERROR

/* RBA_IOEXTCJ950 Post Build ConfigData (RAM): unspecified size */
#elif defined RBA_IOEXTCJ950_START_SEC_CONFIG_DATA_POSTBUILD_INIT_UNSPECIFIED
    # define BSW_START_SEC_VAR_INIT_UNSPECIFIED
        # include "Bsw_MemMap.h"
    # undef RBA_IOEXTCJ950_START_SEC_CONFIG_DATA_POSTBUILD_INIT_UNSPECIFIED
    # undef MEMMAP_ERROR
#elif defined RBA_IOEXTCJ950_STOP_SEC_CONFIG_DATA_POSTBUILD_INIT_UNSPECIFIED
    # define BSW_STOP_SEC_VAR_INIT_UNSPECIFIED
        # include "Bsw_MemMap.h"
    # undef RBA_IOEXTCJ950_STOP_SEC_CONFIG_DATA_POSTBUILD_INIT_UNSPECIFIED
    # undef MEMMAP_ERROR

/* RBA_IOEXTCJ950 Post Build ConfigData (ROM): unspecified size */
#elif defined RBA_IOEXTCJ950_START_SEC_CONFIG_DATA_POSTBUILD_INIT_32
    # define BSW_START_SEC_VAR_INIT_32
        # include "Bsw_MemMap.h"
    # undef RBA_IOEXTCJ950_START_SEC_CONFIG_DATA_POSTBUILD_INIT_32
    # undef MEMMAP_ERROR
#elif defined RBA_IOEXTCJ950_STOP_SEC_CONFIG_DATA_POSTBUILD_INIT_32
    # define BSW_STOP_SEC_VAR_INIT_32
        # include "Bsw_MemMap.h"
    # undef RBA_IOEXTCJ950_STOP_SEC_CONFIG_DATA_POSTBUILD_INIT_32
    # undef MEMMAP_ERROR

#elif defined RBA_IOEXTCJ950_START_SEC_CONST_CONFIG_DATA_UNSPECIFIED
    # define BSW_START_SEC_CONST_UNSPECIFIED
        # include "Bsw_MemMap.h"
    # undef RBA_IOEXTCJ950_START_SEC_CONST_CONFIG_DATA_UNSPECIFIED
    # undef MEMMAP_ERROR
#elif defined RBA_IOEXTCJ950_STOP_SEC_CONST_CONFIG_DATA_UNSPECIFIED
    # define BSW_STOP_SEC_CONST_UNSPECIFIED
        # include "Bsw_MemMap.h"
    # undef RBA_IOEXTCJ950_STOP_SEC_CONST_CONFIG_DATA_UNSPECIFIED
    # undef MEMMAP_ERROR

/* RBA_IOEXTCJ950 Initialized fast RAM: unspecified size */
#elif defined RBA_IOEXTCJ950_START_SEC_VAR_INIT_FAST_UNSPECIFIED
    # define BSW_START_SEC_VAR_FAST_INIT_UNSPECIFIED
        # include "Bsw_MemMap.h"
    # undef RBA_IOEXTCJ950_START_SEC_VAR_INIT_FAST_UNSPECIFIED
    # undef MEMMAP_ERROR
#elif defined RBA_IOEXTCJ950_STOP_SEC_VAR_INIT_FAST_UNSPECIFIED
    # define BSW_STOP_SEC_VAR_FAST_INIT_UNSPECIFIED
        # include "Bsw_MemMap.h"
    # undef RBA_IOEXTCJ950_STOP_SEC_VAR_INIT_FAST_UNSPECIFIED
    # undef MEMMAP_ERROR

/* RBA_IOEXTCJ950 Initialized RAM: unspecified size */
#elif defined RBA_IOEXTCJ950_START_SEC_VAR_INIT_UNSPECIFIED
    #define BSW_START_SEC_VAR_INIT_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTCJ950_START_SEC_VAR_INIT_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTCJ950_STOP_SEC_VAR_INIT_UNSPECIFIED
    #define BSW_STOP_SEC_VAR_INIT_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTCJ950_STOP_SEC_VAR_INIT_UNSPECIFIED
    #undef MEMMAP_ERROR

/* RBA_IOEXTCJ950 Const (ROM): 32 bit values */
#elif defined RBA_IOEXTCJ950_START_SEC_CONST_32
    # define BSW_START_SEC_CONST_32
        # include "Bsw_MemMap.h"
    # undef RBA_IOEXTCJ950_START_SEC_CONST_32
    # undef MEMMAP_ERROR
#elif defined RBA_IOEXTCJ950_STOP_SEC_CONST_32
    # define BSW_STOP_SEC_CONST_32
        # include "Bsw_MemMap.h"
    # undef RBA_IOEXTCJ950_STOP_SEC_CONST_32
    # undef MEMMAP_ERROR

/* RBA_IOEXTCJ950 Const (ROM): 16 bit values */
#elif defined RBA_IOEXTCJ950_START_SEC_CONST_16
    # define BSW_START_SEC_CONST_16
        # include "Bsw_MemMap.h"
    # undef RBA_IOEXTCJ950_START_SEC_CONST_16
    # undef MEMMAP_ERROR
#elif defined RBA_IOEXTCJ950_STOP_SEC_CONST_16
    # define BSW_STOP_SEC_CONST_16
        # include "Bsw_MemMap.h"
    # undef RBA_IOEXTCJ950_STOP_SEC_CONST_16
    # undef MEMMAP_ERROR

/* RBA_IOEXTCJ950 Const (ROM): 8 bit values */
#elif defined RBA_IOEXTCJ950_START_SEC_CONST_8
    #define BSW_START_SEC_CONST_8
        # include "Bsw_MemMap.h"
    # undef RBA_IOEXTCJ950_START_SEC_CONST_8
    # undef MEMMAP_ERROR
#elif defined RBA_IOEXTCJ950_STOP_SEC_CONST_8
    # define BSW_STOP_SEC_CONST_8
        # include "Bsw_MemMap.h"
    # undef RBA_IOEXTCJ950_STOP_SEC_CONST_8
    # undef MEMMAP_ERROR

/* RBA_IOEXTCJ950 Const (ROM): unspecified size */
#elif defined RBA_IOEXTCJ950_START_SEC_CONST_UNSPECIFIED
    # define BSW_START_SEC_CONST_UNSPECIFIED
        # include "Bsw_MemMap.h"
    # undef RBA_IOEXTCJ950_START_SEC_CONST_UNSPECIFIED
    # undef MEMMAP_ERROR
#elif defined RBA_IOEXTCJ950_STOP_SEC_CONST_UNSPECIFIED
    # define BSW_STOP_SEC_CONST_UNSPECIFIED
        # include "Bsw_MemMap.h"
    # undef RBA_IOEXTCJ950_STOP_SEC_CONST_UNSPECIFIED
    # undef MEMMAP_ERROR

/* RBA_IOEXTCJ950 Code */
#elif defined RBA_IOEXTCJ950_START_SEC_CODE
    # define BSW_START_SEC_CODE
        # include "Bsw_MemMap.h"
    # undef RBA_IOEXTCJ950_START_SEC_CODE
    # undef MEMMAP_ERROR
#elif defined RBA_IOEXTCJ950_STOP_SEC_CODE
    # define BSW_STOP_SEC_CODE
        # include "Bsw_MemMap.h"
    # undef RBA_IOEXTCJ950_STOP_SEC_CODE
    # undef MEMMAP_ERROR

/* RBA_IOEXTCJ950 Fast Code */
#elif defined RBA_IOEXTCJ950_START_SEC_CODE_FAST
    # define BSW_START_SEC_CODE
        # include "Bsw_MemMap.h"
    # undef RBA_IOEXTCJ950_START_SEC_CODE_FAST
    # undef MEMMAP_ERROR
#elif defined RBA_IOEXTCJ950_STOP_SEC_CODE_FAST
    # define BSW_STOP_SEC_CODE
        # include "Bsw_MemMap.h"
    # undef RBA_IOEXTCJ950_STOP_SEC_CODE_FAST
    # undef MEMMAP_ERROR

/* RBA_IOEXTCJ950 Slow Code */
#elif defined RBA_IOEXTCJ950_START_SEC_CODE_SLOW
    # define BSW_START_SEC_CODE
        # include "Bsw_MemMap.h"
    # undef RBA_IOEXTCJ950_START_SEC_CODE_SLOW
    # undef MEMMAP_ERROR
#elif defined RBA_IOEXTCJ950_STOP_SEC_CODE_SLOW
    # define BSW_STOP_SEC_CODE
        # include "Bsw_MemMap.h"
    # undef RBA_IOEXTCJ950_STOP_SEC_CODE_SLOW
    # undef MEMMAP_ERROR

/* RBA_IOEXTCJ950 Cleared RAM: 32 bit values */
#elif defined RBA_IOEXTCJ950_START_SEC_VAR_CLEARED_32
    # define BSW_START_SEC_VAR_CLEARED_32
        # include "Bsw_MemMap.h"
    # undef RBA_IOEXTCJ950_START_SEC_VAR_CLEARED_32
    # undef MEMMAP_ERROR
#elif defined RBA_IOEXTCJ950_STOP_SEC_VAR_CLEARED_32
    # define BSW_STOP_SEC_VAR_CLEARED_32
        # include "Bsw_MemMap.h"
    # undef RBA_IOEXTCJ950_STOP_SEC_VAR_CLEARED_32
    # undef MEMMAP_ERROR

/* RBA_IOEXTCJ950 Cleared RAM: 16 bit values */
#elif defined RBA_IOEXTCJ950_START_SEC_VAR_CLEARED_16
    # define BSW_START_SEC_VAR_CLEARED_16
        # include "Bsw_MemMap.h"
    # undef RBA_IOEXTCJ950_START_SEC_VAR_CLEARED_16
    # undef MEMMAP_ERROR
#elif defined RBA_IOEXTCJ950_STOP_SEC_VAR_CLEARED_16
    # define BSW_STOP_SEC_VAR_CLEARED_16
        # include "Bsw_MemMap.h"
    # undef RBA_IOEXTCJ950_STOP_SEC_VAR_CLEARED_16
    # undef MEMMAP_ERROR

/* RBA_IOEXTCJ950 Cleared RAM: 8 bit values */
#elif defined RBA_IOEXTCJ950_START_SEC_VAR_CLEARED_8
    # define BSW_START_SEC_VAR_CLEARED_8
        # include "Bsw_MemMap.h"
    # undef RBA_IOEXTCJ950_START_SEC_VAR_CLEARED_8
    # undef MEMMAP_ERROR	
#elif defined RBA_IOEXTCJ950_STOP_SEC_VAR_CLEARED_8
    # define BSW_STOP_SEC_VAR_CLEARED_8
        # include "Bsw_MemMap.h"
    # undef RBA_IOEXTCJ950_STOP_SEC_VAR_CLEARED_8
    # undef MEMMAP_ERROR

/* RBA_IOEXTCJ950 RAM Cleared RAM: boolean */
#elif defined RBA_IOEXTCJ950_START_SEC_VAR_CLEARED_BOOLEAN
    # define BSW_START_SEC_VAR_CLEARED_8
        # include "Bsw_MemMap.h"
    # undef RBA_IOEXTCJ950_START_SEC_VAR_CLEARED_BOOLEAN
    # undef MEMMAP_ERROR
#elif defined RBA_IOEXTCJ950_STOP_SEC_VAR_CLEARED_BOOLEAN
    # define BSW_STOP_SEC_VAR_CLEARED_8
        # include "Bsw_MemMap.h"
    # undef RBA_IOEXTCJ950_STOP_SEC_VAR_CLEARED_BOOLEAN
    # undef MEMMAP_ERROR

/* RBA_IOEXTCJ950 Cleared RAM: unspecified size */
#elif defined RBA_IOEXTCJ950_START_SEC_VAR_CLEARED_UNSPECIFIED
    # define BSW_START_SEC_VAR_CLEARED_UNSPECIFIED
        # include "Bsw_MemMap.h"
    # undef RBA_IOEXTCJ950_START_SEC_VAR_CLEARED_UNSPECIFIED
    # undef MEMMAP_ERROR
#elif defined RBA_IOEXTCJ950_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    # define BSW_STOP_SEC_VAR_CLEARED_UNSPECIFIED
        # include "Bsw_MemMap.h"
    # undef RBA_IOEXTCJ950_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    # undef MEMMAP_ERROR

/* RBA_IOEXTCJ950 RAM Init RAM: boolean */
#elif defined RBA_IOEXTCJ950_START_SEC_VAR_INIT_BOOLEAN
    # define BSW_START_SEC_VAR_INIT_8
        # include "Bsw_MemMap.h"
    # undef RBA_IOEXTCJ950_START_SEC_VAR_INIT_BOOLEAN
    # undef MEMMAP_ERROR
#elif defined RBA_IOEXTCJ950_STOP_SEC_VAR_INIT_BOOLEAN
    # define BSW_STOP_SEC_VAR_INIT_8
        # include "Bsw_MemMap.h"
    # undef RBA_IOEXTCJ950_STOP_SEC_VAR_INIT_BOOLEAN
    # undef MEMMAP_ERROR

/* RBA_IOEXTCJ950 all global or static variables (unspecifed size)
 * that are initialized only after power on reset */
#elif defined RBA_IOEXTCJ950_START_SEC_VAR_POWER_ON_INIT_UNSPECIFIED
    #define BSW_START_SEC_VAR_RESET_SAFE_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTCJ950_START_SEC_VAR_POWER_ON_INIT_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTCJ950_STOP_SEC_VAR_POWER_ON_INIT_UNSPECIFIED
    #define BSW_STOP_SEC_VAR_RESET_SAFE_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTCJ950_STOP_SEC_VAR_POWER_ON_INIT_UNSPECIFIED
    #undef MEMMAP_ERROR

#elif defined RBA_IOEXTCJ950_START_SEC_DEFAULT_PBS_CLEARED_8
    #define BSW_START_SEC_VAR_PBS_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTCJ950_START_SEC_DEFAULT_PBS_CLEARED_8
    #undef MEMMAP_ERROR

#elif defined RBA_IOEXTCJ950_STOP_SEC_DEFAULT_PBS_CLEARED_8
    #define BSW_STOP_SEC_VAR_PBS_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTCJ950_STOP_SEC_DEFAULT_PBS_CLEARED_8
    #undef MEMMAP_ERROR

#elif defined RBA_IOEXTCJ950_START_SEC_DEFAULT_PBS_CLEARED_16
    #define BSW_START_SEC_VAR_PBS_CLEARED_16
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTCJ950_START_SEC_DEFAULT_PBS_CLEARED_16
    #undef MEMMAP_ERROR

#elif defined RBA_IOEXTCJ950_STOP_SEC_DEFAULT_PBS_CLEARED_16
    #define BSW_STOP_SEC_VAR_PBS_CLEARED_16
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTCJ950_STOP_SEC_DEFAULT_PBS_CLEARED_16
    #undef MEMMAP_ERROR

#elif defined RBA_IOEXTCJ950_START_SEC_DEFAULT_PBS_CLEARED_32
    #define BSW_START_SEC_VAR_PBS_CLEARED_32
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTCJ950_START_SEC_DEFAULT_PBS_CLEARED_32
    #undef MEMMAP_ERROR

#elif defined RBA_IOEXTCJ950_STOP_SEC_DEFAULT_PBS_CLEARED_32
    #define BSW_STOP_SEC_VAR_PBS_CLEARED_32
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTCJ950_STOP_SEC_DEFAULT_PBS_CLEARED32
    #undef MEMMAP_ERROR

#elif defined RBA_IOEXTCJ950_START_SEC_DEFAULT_PBS_CLEARED_UNSPECIFIED
    #define BSW_START_SEC_VAR_PBS_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTCJ950_START_SEC_DEFAULT_PBS_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR

#elif defined RBA_IOEXTCJ950_STOP_SEC_DEFAULT_PBS_CLEARED_UNSPECIFIED
    #define BSW_STOP_SEC_VAR_PBS_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTCJ950_STOP_SEC_DEFAULT_PBS_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR


#elif defined MEMMAP_ERROR
# error "rba_IoExtCj950_MemMap.h, wrong #pragma command"
#endif

