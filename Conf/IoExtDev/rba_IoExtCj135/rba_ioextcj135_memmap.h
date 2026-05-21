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
/* MR12 RULE 4.10 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
#define MEMMAP_ERROR

/* RBA_IOEXTCJ135 Post Build ConfigData (ROM): unspecified size */
#if defined RBA_IOEXTCJ135_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
# define BSW_START_SEC_CONST_UNSPECIFIED
# include "Bsw_MemMap.h"
# undef RBA_IOEXTCJ135_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined RBA_IOEXTCJ135_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
# define BSW_STOP_SEC_CONST_UNSPECIFIED
# include "Bsw_MemMap.h"
# undef RBA_IOEXTCJ135_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
# undef MEMMAP_ERROR

/* RBA_IOEXTCJ135 RAM structures, that are under special observation of the monitoring and shall be cleared on reset */
#elif defined RBA_IOEXTCJ135_START_SEC_PBS_CLEARED_UNSPECIFIED
#define BSW_START_SEC_VAR_PBS_CLEARED_UNSPECIFIED
# include "Bsw_MemMap.h"
#undef RBA_IOEXTCJ135_START_SEC_PBS_CLEARED_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined RBA_IOEXTCJ135_STOP_SEC_PBS_CLEARED_UNSPECIFIED
#define BSW_STOP_SEC_VAR_PBS_CLEARED_UNSPECIFIED
# include "Bsw_MemMap.h"
#undef RBA_IOEXTCJ135_STOP_SEC_PBS_CLEARED_UNSPECIFIED
# undef MEMMAP_ERROR

/* RBA_IOEXTCJ135 Cleared fast RAM: unspecified size */
#elif defined RBA_IOEXTCJ135_START_SEC_VAR_FAST_UNSPECIFIED
# define BSW_START_SEC_VAR_INIT_UNSPECIFIED
# include "Bsw_MemMap.h"
# undef RBA_IOEXTCJ135_START_SEC_VAR_FAST_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined RBA_IOEXTCJ135_STOP_SEC_VAR_FAST_UNSPECIFIED
# define BSW_STOP_SEC_VAR_INIT_UNSPECIFIED
# include "Bsw_MemMap.h"
# undef RBA_IOEXTCJ135_STOP_SEC_VAR_FAST_UNSPECIFIED
# undef MEMMAP_ERROR

/* RBA_IOEXTCJ135 Const (ROM): 32 bit values */
#elif defined RBA_IOEXTCJ135_START_SEC_CONST_32
# define BSW_START_SEC_CONST_32
# include "Bsw_MemMap.h"
# undef RBA_IOEXTCJ135_START_SEC_CONST_32
# undef MEMMAP_ERROR
#elif defined RBA_IOEXTCJ135_STOP_SEC_CONST_32
# define BSW_STOP_SEC_CONST_32
# include "Bsw_MemMap.h"
# undef RBA_IOEXTCJ135_STOP_SEC_CONST_32
# undef MEMMAP_ERROR

/* RBA_IOEXTCJ135 Const (ROM): 16 bit values */
#elif defined RBA_IOEXTCJ135_START_SEC_CONST_16
# define BSW_START_SEC_CONST_16
# include "Bsw_MemMap.h"
# undef RBA_IOEXTCJ135_START_SEC_CONST_16
# undef MEMMAP_ERROR
#elif defined RBA_IOEXTCJ135_STOP_SEC_CONST_16
# define BSW_STOP_SEC_CONST_16
# include "Bsw_MemMap.h"
# undef RBA_IOEXTCJ135_STOP_SEC_CONST_16
# undef MEMMAP_ERROR

/* RBA_IOEXTCJ135 Const (ROM): 8 bit values */
#elif defined RBA_IOEXTCJ135_START_SEC_CONST_8
#define BSW_START_SEC_CONST_8
# include "Bsw_MemMap.h"
# undef RBA_IOEXTCJ135_START_SEC_CONST_8
# undef MEMMAP_ERROR
#elif defined RBA_IOEXTCJ135_STOP_SEC_CONST_8
# define BSW_STOP_SEC_CONST_8
# include "Bsw_MemMap.h"
# undef RBA_IOEXTCJ135_STOP_SEC_CONST_8
# undef MEMMAP_ERROR

/* RBA_IOEXTCJ135 Const (ROM): unspecified size */
#elif defined RBA_IOEXTCJ135_START_SEC_CONST_UNSPECIFIED
# define BSW_START_SEC_CONST_UNSPECIFIED
# include "Bsw_MemMap.h"
# undef RBA_IOEXTCJ135_START_SEC_CONST_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined RBA_IOEXTCJ135_STOP_SEC_CONST_UNSPECIFIED
# define BSW_STOP_SEC_CONST_UNSPECIFIED
# include "Bsw_MemMap.h"
# undef RBA_IOEXTCJ135_STOP_SEC_CONST_UNSPECIFIED
# undef MEMMAP_ERROR

/* RBA_IOEXTCJ135 Code */
#elif defined RBA_IOEXTCJ135_START_SEC_CODE
# define BSW_START_SEC_CODE
# include "Bsw_MemMap.h"
# undef RBA_IOEXTCJ135_START_SEC_CODE
# undef MEMMAP_ERROR
#elif defined RBA_IOEXTCJ135_STOP_SEC_CODE
# define BSW_STOP_SEC_CODE
# include "Bsw_MemMap.h"
# undef RBA_IOEXTCJ135_STOP_SEC_CODE
# undef MEMMAP_ERROR

/* RBA_IOEXTCJ135 Slow Code */
#elif defined RBA_IOEXTCJ135_START_SEC_CODE_SLOW
# define BSW_START_SEC_CODE
# include "Bsw_MemMap.h"
# undef RBA_IOEXTCJ135_START_SEC_CODE_SLOW
# undef MEMMAP_ERROR
#elif defined RBA_IOEXTCJ135_STOP_SEC_CODE_SLOW
# define BSW_STOP_SEC_CODE
# include "Bsw_MemMap.h"
# undef RBA_IOEXTCJ135_STOP_SEC_CODE_SLOW
# undef MEMMAP_ERROR

/* RBA_IOEXTCJ135 Cleared RAM: 32 bit values */
#elif defined RBA_IOEXTCJ135_START_SEC_VAR_CLEARED_32
# define BSW_START_SEC_VAR_CLEARED_32
# include "Bsw_MemMap.h"
# undef RBA_IOEXTCJ135_START_SEC_VAR_CLEARED_32
# undef MEMMAP_ERROR
#elif defined RBA_IOEXTCJ135_STOP_SEC_VAR_CLEARED_32
# define BSW_STOP_SEC_VAR_CLEARED_32
# include "Bsw_MemMap.h"
# undef RBA_IOEXTCJ135_STOP_SEC_VAR_CLEARED_32
# undef MEMMAP_ERROR

/* RBA_IOEXTCJ135 Cleared RAM: 16 bit values */
#elif defined RBA_IOEXTCJ135_START_SEC_VAR_CLEARED_16
# define BSW_START_SEC_VAR_CLEARED_16
# include "Bsw_MemMap.h"
# undef RBA_IOEXTCJ135_START_SEC_VAR_CLEARED_16
# undef MEMMAP_ERROR
#elif defined RBA_IOEXTCJ135_STOP_SEC_VAR_CLEARED_16
# define BSW_STOP_SEC_VAR_CLEARED_16
# include "Bsw_MemMap.h"
# undef RBA_IOEXTCJ135_STOP_SEC_VAR_CLEARED_16
# undef MEMMAP_ERROR

/* RBA_IOEXTCJ135 Cleared RAM: 8 bit values */
#elif defined RBA_IOEXTCJ135_START_SEC_VAR_CLEARED_8
# define BSW_START_SEC_VAR_CLEARED_8
# include "Bsw_MemMap.h"
# undef RBA_IOEXTCJ135_START_SEC_VAR_CLEARED_8
# undef MEMMAP_ERROR
#elif defined RBA_IOEXTCJ135_STOP_SEC_VAR_CLEARED_8
# define BSW_STOP_SEC_VAR_CLEARED_8
# include "Bsw_MemMap.h"
# undef RBA_IOEXTCJ135_STOP_SEC_VAR_CLEARED_8
# undef MEMMAP_ERROR

/* RBA_IOEXTCj135 RAM Cleared RAM: boolean */
#elif defined RBA_IOEXTCJ135_START_SEC_VAR_CLEARED_BOOLEAN
# define BSW_START_SEC_VAR_CLEARED_8
# include "Bsw_MemMap.h"
# undef RBA_IOEXTCJ135_START_SEC_VAR_CLEARED_BOOLEAN
# undef MEMMAP_ERROR
#elif defined RBA_IOEXTCJ135_STOP_SEC_VAR_CLEARED_BOOLEAN
# define BSW_STOP_SEC_VAR_CLEARED_8
# include "Bsw_MemMap.h"
# undef RBA_IOEXTCJ135_STOP_SEC_VAR_CLEARED_BOOLEAN
# undef MEMMAP_ERROR

/* RBA_IOEXTCJ135 Cleared RAM: unspecified size */
#elif defined RBA_IOEXTCJ135_START_SEC_VAR_CLEARED_UNSPECIFIED
# define BSW_START_SEC_VAR_CLEARED_UNSPECIFIED
# include "Bsw_MemMap.h"
# undef RBA_IOEXTCJ135_START_SEC_VAR_CLEARED_UNSPECIFIED
# undef MEMMAP_ERROR
#elif defined RBA_IOEXTCJ135_STOP_SEC_VAR_CLEARED_UNSPECIFIED
# define BSW_STOP_SEC_VAR_CLEARED_UNSPECIFIED
# include "Bsw_MemMap.h"
# undef RBA_IOEXTCJ135_STOP_SEC_VAR_CLEARED_UNSPECIFIED
# undef MEMMAP_ERROR

#elif defined MEMMAP_ERROR
# error "rba_IoExtCj135_MemMap.h, wrong #pragma command"
#endif
