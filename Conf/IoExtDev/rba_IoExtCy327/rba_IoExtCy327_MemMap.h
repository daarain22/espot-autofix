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
***************************************************************************************************
</RBHead>*/

/* MemMap.h for Memory Mapping */

/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against multiple inclusion intended */
#define MEMMAP_ERROR

/* RBA_IOEXTCY327 RAM cleared to zero after every reset : boolean */
#if defined RBA_IOEXTCY327_START_SEC_VAR_CLEARED_BOOLEAN
    #define BSW_START_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_START_SEC_VAR_CLEARED_BOOLEAN
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTCY327_STOP_SEC_VAR_CLEARED_BOOLEAN
    #define BSW_STOP_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_STOP_SEC_VAR_CLEARED_BOOLEAN
    #undef MEMMAP_ERROR

/* RBA_IOEXTCY327 RAM cleared to zero after every reset : 8 bit values */
#elif defined RBA_IOEXTCY327_START_SEC_VAR_CLEARED_8BIT
	#define BSW_START_SEC_VAR_CLEARED_8
	#include "Bsw_MemMap.h"
	#undef RBA_IOEXTCY327_START_SEC_VAR_CLEARED_8BIT
	#undef MEMMAP_ERROR
#elif defined RBA_IOEXTCY327_STOP_SEC_VAR_CLEARED_8BIT
    #define BSW_STOP_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_STOP_SEC_VAR_CLEARED_8BIT
    #undef MEMMAP_ERROR

/* RBA_IOEXTCY327 RAM cleared to zero after every reset : 16 bit values */
#elif defined RBA_IOEXTCY327_START_SEC_VAR_CLEARED_16BIT
	#define BSW_START_SEC_VAR_CLEARED_16
	#include "Bsw_MemMap.h"
	#undef RBA_IOEXTCY327_START_SEC_VAR_CLEARED_16BIT
	#undef MEMMAP_ERROR
#elif defined RBA_IOEXTCY327_STOP_SEC_VAR_CLEARED_16BIT
    #define BSW_STOP_SEC_VAR_CLEARED_16
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_STOP_SEC_VAR_CLEARED_16BIT
    #undef MEMMAP_ERROR

/* RBA_IOEXTCY327 RAM cleared to zero after every reset : 32 bit values */
#elif defined RBA_IOEXTCY327_START_SEC_VAR_CLEARED_32BIT
    #define BSW_START_SEC_VAR_CLEARED_32
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_START_SEC_VAR_CLEARED_32BIT
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTCY327_STOP_SEC_VAR_CLEARED_32BIT
    #define BSW_STOP_SEC_VAR_CLEARED_32
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_STOP_SEC_VAR_CLEARED_32BIT
    #undef MEMMAP_ERROR

/* RBA_IOEXTCY327 RAM cleared to zero after every reset : unspecified size */
#elif defined RBA_IOEXTCY327_START_SEC_VAR_CLEARED_UNSPECIFIED
    #define BSW_START_SEC_VAR_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_START_SEC_VAR_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTCY327_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #define BSW_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR

/* RBA_IOEXTCY327 Initialized RAM: boolean */
#elif defined RBA_IOEXTCY327_START_SEC_VAR_BOOLEAN
    #define BSW_START_SEC_VAR_INIT_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_START_SEC_VAR_BOOLEAN
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTCY327_STOP_SEC_VAR_BOOLEAN
    #define BSW_STOP_SEC_VAR_INIT_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_STOP_SEC_VAR_BOOLEAN
    #undef MEMMAP_ERROR

/* RBA_IOEXTCY327 Initialized RAM: 8 bit values */
#elif defined RBA_IOEXTCY327_START_SEC_VAR_8BIT
    #define BSW_START_SEC_VAR_INIT_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_START_SEC_VAR_8BIT
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTCY327_STOP_SEC_VAR_8BIT
    #define BSW_STOP_SEC_VAR_INIT_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_STOP_SEC_VAR_8BIT
    #undef MEMMAP_ERROR

/* RBA_IOEXTCY327 Initialized RAM: 16 bit values */
#elif defined RBA_IOEXTCY327_START_SEC_VAR_16BIT
    #define BSW_START_SEC_VAR_INIT_16
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_START_SEC_VAR_16BIT
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTCY327_STOP_SEC_VAR_16BIT
    #define BSW_STOP_SEC_VAR_INIT_16
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_STOP_SEC_VAR_16BIT
    #undef MEMMAP_ERROR

/* RBA_IOEXTCY327 Initialized RAM: 32 bit values */
#elif defined RBA_IOEXTCY327_START_SEC_VAR_32BIT
    #define BSW_START_SEC_VAR_INIT_32
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_START_SEC_VAR_32BIT
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTCY327_STOP_SEC_VAR_32BIT
    #define BSW_STOP_SEC_VAR_INIT_32
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_STOP_SEC_VAR_32BIT
    #undef MEMMAP_ERROR

/* RBA_IOEXTCY327 Initialized RAM: unspecified size */
#elif defined RBA_IOEXTCY327_START_SEC_VAR_UNSPECIFIED
    #define BSW_START_SEC_VAR_INIT_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_START_SEC_VAR_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTCY327_STOP_SEC_VAR_UNSPECIFIED
    #define BSW_STOP_SEC_VAR_INIT_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_STOP_SEC_VAR_UNSPECIFIED
    #undef MEMMAP_ERROR

/* RBA_IOEXTCY327 Initialized fast RAM: boolean */
#elif defined RBA_IOEXTCY327_START_SEC_VAR_FAST_BOOLEAN
    #define BSW_START_SEC_VAR_FAST_CLEARED_8
    # include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_START_SEC_VAR_FAST_BOOLEAN
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTCY327_STOP_SEC_VAR_FAST_BOOLEAN
    #define BSW_STOP_SEC_VAR_FAST_CLEARED_8
    # include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_STOP_SEC_VAR_FAST_BOOLEAN
    #undef MEMMAP_ERROR

/* RBA_IOEXTCY327 Initialized fast RAM: 8 bit values */
#elif defined RBA_IOEXTCY327_START_SEC_VAR_FAST_8BIT
    #define BSW_START_SEC_VAR_FAST_CLEARED_8
    # include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_START_SEC_VAR_FAST_8BIT
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTCY327_STOP_SEC_VAR_FAST_8BIT
    #define BSW_STOP_SEC_VAR_FAST_CLEARED_8
    # include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_STOP_SEC_VAR_FAST_8BIT
    #undef MEMMAP_ERROR

/* RBA_IOEXTCY327 Initialized fast RAM: 16 bit values */
#elif defined RBA_IOEXTCY327_START_SEC_VAR_FAST_16BIT
    #define BSW_START_SEC_VAR_FAST_CLEARED_16
    # include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_START_SEC_VAR_FAST_16BIT
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTCY327_STOP_SEC_VAR_FAST_16BIT
    #define BSW_STOP_SEC_VAR_FAST_CLEARED_16
    # include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_STOP_SEC_VAR_FAST_16BIT
    #undef MEMMAP_ERROR

/* RBA_IOEXTCY327 Initialized fast RAM: 32 bit values */
#elif defined RBA_IOEXTCY327_START_SEC_VAR_FAST_32BIT
    #define BSW_START_SEC_VAR_FAST_CLEARED_32
    # include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_START_SEC_VAR_FAST_32BIT
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTCY327_STOP_SEC_VAR_FAST_32BIT
    #define BSW_STOP_SEC_VAR_FAST_CLEARED_32
    # include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_STOP_SEC_VAR_FAST_32BIT
    #undef MEMMAP_ERROR

/* RBA_IOEXTCY327 Initialized fast RAM: unspecified size */
#elif defined RBA_IOEXTCY327_START_SEC_VAR_FAST_UNSPECIFIED
    #define BSW_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
    # include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_START_SEC_VAR_FAST_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTCY327_STOP_SEC_VAR_FAST_UNSPECIFIED
    #define BSW_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED
    # include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_STOP_SEC_VAR_FAST_UNSPECIFIED
    #undef MEMMAP_ERROR

/* RBA_IOEXTCY327 Const (ROM): boolean */
#elif defined RBA_IOEXTCY327_START_SEC_CONST_BOOLEAN
    #define BSW_START_SEC_CONST_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_START_SEC_CONST_BOOLEAN
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTCY327_STOP_SEC_CONST_BOOLEAN
    #define BSW_STOP_SEC_CONST_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_STOP_SEC_CONST_BOOLEAN
    #undef MEMMAP_ERROR

/* RBA_IOEXTCY327 Const (ROM): 8 bit values */
#elif defined RBA_IOEXTCY327_START_SEC_CONST_8BIT
    #define BSW_START_SEC_CONST_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_START_SEC_CONST_8BIT
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTCY327_STOP_SEC_CONST_8BIT
    #define BSW_STOP_SEC_CONST_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_STOP_SEC_CONST_8BIT
    #undef MEMMAP_ERROR

/* RBA_IOEXTCY327 Const (ROM): 16 bit values */
#elif defined RBA_IOEXTCY327_START_SEC_CONST_16BIT
    #define BSW_START_SEC_CONST_16
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_START_SEC_CONST_16BIT
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTCY327_STOP_SEC_CONST_16BIT
    #define BSW_STOP_SEC_CONST_16
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_STOP_SEC_CONST_16BIT
    #undef MEMMAP_ERROR

/* RBA_IOEXTCY327 Const (ROM): 32 bit values */
#elif defined RBA_IOEXTCY327_START_SEC_CONST_32BIT
    /* 32 bit */
    #define BSW_START_SEC_CONST_32
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_START_SEC_CONST_32BIT
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTCY327_STOP_SEC_CONST_32BIT
    #define BSW_STOP_SEC_CONST_32
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_STOP_SEC_CONST_32BIT
    #undef MEMMAP_ERROR

/* RBA_IOEXTCY327 Const (ROM): unspecified size */
#elif defined RBA_IOEXTCY327_START_SEC_CONST_UNSPECIFIED
    #define BSW_START_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_START_SEC_CONST_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTCY327_STOP_SEC_CONST_UNSPECIFIED
    #define BSW_STOP_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_STOP_SEC_CONST_UNSPECIFIED
    #undef MEMMAP_ERROR

/* RBA_IOEXTCY327 Config (ROM): unspecified size */
#elif defined RBA_IOEXTCY327_START_SEC_CONFIG_DATA_UNSPECIFIED
    #define BSW_START_SEC_CONST_UNSPECIFIED
    # include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_START_SEC_CONFIG_DATA_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTCY327_STOP_SEC_CONFIG_DATA_UNSPECIFIED
    #define BSW_STOP_SEC_CONST_UNSPECIFIED
    # include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_STOP_SEC_CONFIG_DATA_UNSPECIFIED
    #undef MEMMAP_ERROR

/* RBA_IOEXTCY327 post build Const (ROM): boolean */
#elif defined RBA_IOEXTCY327_START_SEC_CONFIG_DATA_POSTBUILD_BOOLEAN
    #define BSW_START_SEC_CONST_8
    # include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_START_SEC_CONFIG_DATA_POSTBUILD_BOOLEAN
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTCY327_STOP_SEC_CONFIG_DATA_POSTBUILD_BOOLEAN
    #define BSW_STOP_SEC_CONST_8
    # include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_STOP_SEC_CONFIG_DATA_POSTBUILD_BOOLEAN
    #undef MEMMAP_ERROR

/* RBA_IOEXTCY327 post build Const (ROM): 8 bit values */
#elif defined RBA_IOEXTCY327_START_SEC_CONFIG_DATA_POSTBUILD_8BIT
    #define BSW_START_SEC_CONST_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_START_SEC_CONFIG_DATA_POSTBUILD_8BIT
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTCY327_STOP_SEC_CONFIG_DATA_POSTBUILD_8BIT
    #define BSW_STOP_SEC_CONST_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_STOP_SEC_CONFIG_DATA_POSTBUILD_8BIT
    #undef MEMMAP_ERROR

/* RBA_IOEXTCY327 post build Const (ROM): 16 bit values */
#elif defined RBA_IOEXTCY327_START_SEC_CONFIG_DATA_POSTBUILD_16BIT
    #define BSW_START_SEC_CONST_16
    # include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_START_SEC_CONFIG_DATA_POSTBUILD_16BIT
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTCY327_STOP_SEC_CONFIG_DATA_POSTBUILD_16BIT
    #define BSW_STOP_SEC_CONST_16
    # include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_STOP_SEC_CONFIG_DATA_POSTBUILD_16BIT
    #undef MEMMAP_ERROR

/* RBA_IOEXTCY327 post build Const (ROM): 32 bit values */
#elif defined RBA_IOEXTCY327_START_SEC_CONFIG_DATA_POSTBUILD_32BIT
    #define BSW_START_SEC_CONST_32
    # include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_START_SEC_CONFIG_DATA_POSTBUILD_32BIT
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTCY327_STOP_SEC_CONFIG_DATA_POSTBUILD_32BIT
    #define BSW_STOP_SEC_CONST_32
    # include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_STOP_SEC_CONFIG_DATA_POSTBUILD_32BIT
    #undef MEMMAP_ERROR

/* RBA_IOEXTCY327 Post build Const (ROM): config data unsepecified */
#elif defined RBA_IOEXTCY327_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
    #define BSW_START_SEC_CONST_UNSPECIFIED
    # include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTCY327_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
    #define BSW_STOP_SEC_CONST_UNSPECIFIED
    # include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
    #undef MEMMAP_ERROR

/* RBA_IOEXTCY327 Slow Code */
#elif defined RBA_IOEXTCY327_START_SEC_CODE_SLOW
	# define BSW_START_SEC_CODE
	# include "Bsw_MemMap.h"
	# undef RBA_IOEXTCY327_START_SEC_CODE_SLOW
	# undef MEMMAP_ERROR
#elif defined RBA_IOEXTCY327_STOP_SEC_CODE_SLOW
	# define BSW_STOP_SEC_CODE
	# include "Bsw_MemMap.h"
	# undef RBA_IOEXTCY327_STOP_SEC_CODE_SLOW
	# undef MEMMAP_ERROR

/* RBA_IOEXTCY327 Code */
#elif defined RBA_IOEXTCY327_START_SEC_CODE
	# define BSW_START_SEC_CODE
	# include "Bsw_MemMap.h"
	# undef RBA_IOEXTCY327_START_SEC_CODE
	# undef MEMMAP_ERROR
#elif defined RBA_IOEXTCY327_STOP_SEC_CODE
	# define BSW_STOP_SEC_CODE
	# include "Bsw_MemMap.h"
	# undef RBA_IOEXTCY327_STOP_SEC_CODE
	# undef MEMMAP_ERROR

/* RBA_IOEXTCY327 Fast Code */
#elif defined RBA_IOEXTCY327_START_SEC_CODE_FAST
    #define BSW_START_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_START_SEC_CODE_FAST
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTCY327_STOP_SEC_CODE_FAST
    #define BSW_STOP_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_STOP_SEC_CODE_FAST
    #undef MEMMAP_ERROR

/* RBA_IOEXTCY327 all global or static variables (unspecifed size)
 * that are initialized only after power on reset */
#elif defined RBA_IOEXTCY327_START_SEC_VAR_POWER_ON_INIT_UNSPECIFIED
    #define BSW_START_SEC_VAR_RESET_SAFE_UNSPECIFIED
    #include "Bsw_MemMap.h"
	#undef RBA_IOEXTCY327_START_SEC_VAR_POWER_ON_INIT_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTCY327_STOP_SEC_VAR_POWER_ON_INIT_UNSPECIFIED
    #define BSW_STOP_SEC_VAR_RESET_SAFE_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_STOP_SEC_VAR_POWER_ON_INIT_UNSPECIFIED
    #undef MEMMAP_ERROR

/* rba_IoExtCy327 Initialized RAM: unspecified size */
#elif defined RBA_IOEXTCY327_START_SEC_VAR_INIT_UNSPECIFIED
    #define BSW_START_SEC_VAR_INIT_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_START_SEC_VAR_INIT_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTCY327_STOP_SEC_VAR_INIT_UNSPECIFIED
    #define BSW_STOP_SEC_VAR_INIT_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_STOP_SEC_VAR_INIT_UNSPECIFIED
    #undef MEMMAP_ERROR

/* RBA_IOEXTCY327 Post build pointer (unspecifed size) */
#elif defined RBA_IOEXTCY327_START_SEC_DEFAULT_PBS_CLEARED_UNSPECIFIED
    #define BSW_START_SEC_VAR_PBS_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_START_SEC_DEFAULT_PBS_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTCY327_STOP_SEC_DEFAULT_PBS_CLEARED_UNSPECIFIED
    #define BSW_STOP_SEC_VAR_PBS_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_STOP_SEC_DEFAULT_PBS_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR

/* RBA_IOEXTCY327 variables with 16bit length that shall be cleared to zero only after power on reset */
#elif defined RBA_IOEXTCY327_START_SEC_POWER_ON_CLEARED_16
    #define BSW_START_SEC_VAR_RESET_SAFE_16
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_START_SEC_POWER_ON_CLEARED_16
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTCY327_STOP_SEC_POWER_ON_CLEARED_16
    #define BSW_STOP_SEC_VAR_RESET_SAFE_16
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_STOP_SEC_POWER_ON_CLEARED_16
    #undef MEMMAP_ERROR

/* RBA_IOEXTCY327 variables with 8bit length that shall be cleared to zero only after power on reset */
#elif defined RBA_IOEXTCY327_START_SEC_POWER_ON_CLEARED_8
    #define BSW_START_SEC_VAR_RESET_SAFE_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_START_SEC_POWER_ON_CLEARED_8
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTCY327_STOP_SEC_POWER_ON_CLEARED_8
    #define BSW_STOP_SEC_VAR_RESET_SAFE_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_STOP_SEC_POWER_ON_CLEARED_8
    #undef MEMMAP_ERROR

/* RBA_IOEXTCY327 variables with 8bit length that shall be cleared to zero only after power on reset */
#elif defined RBA_IOEXTCY327_START_SEC_POWER_ON_CLEARED_BOOLEAN
    #define BSW_START_SEC_VAR_RESET_SAFE_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_START_SEC_POWER_ON_CLEARED_BOOLEAN
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTCY327_STOP_SEC_POWER_ON_CLEARED_BOOLEAN
    #define BSW_STOP_SEC_VAR_RESET_SAFE_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTCY327_STOP_SEC_POWER_ON_CLEARED_BOOLEAN
    #undef MEMMAP_ERROR
#endif /* #if defined RBA_IOEXTCY327_START_SEC_VAR_CLEARED_BOOLEAN */

#ifdef MEMMAP_ERROR
  #error "rba_IoExtCy327_MemMap.h, wrong #pragma command"
#endif



