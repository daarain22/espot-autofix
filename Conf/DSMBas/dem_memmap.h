/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************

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
 * $Generated_:$
 *************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/

/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
#if defined(Dem_START_SEC_CODE)
    #undef Dem_START_SEC_CODE
    #define BSW_START_SEC_DEFAULT_CODE
    #include "Bsw_MemMap.h"
#elif defined(Dem_STOP_SEC_CODE)
    #undef Dem_STOP_SEC_CODE
    #define BSW_STOP_SEC_DEFAULT_CODE
    #include "Bsw_MemMap.h"
#elif defined(DEM_START_SEC_CODE)
    #undef DEM_START_SEC_CODE
    #define BSW_START_SEC_DEFAULT_CODE
    #include "Bsw_MemMap.h"
#elif defined(DEM_STOP_SEC_CODE)
    #undef DEM_STOP_SEC_CODE
    #define BSW_STOP_SEC_DEFAULT_CODE
    #include "Bsw_MemMap.h"
#elif defined(DEM_START_SEC_VAR_CLEARED_32)
    #undef DEM_START_SEC_VAR_CLEARED_32
    #define BSW_START_SEC_DEFAULT_RAM0_CLEARED_32
    #include "Bsw_MemMap.h"
#elif defined(DEM_STOP_SEC_VAR_CLEARED_32)
    #undef DEM_STOP_SEC_VAR_CLEARED_32
    #define BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_32
    #include "Bsw_MemMap.h"
#elif defined(DEM_START_SEC_VAR_CLEARED_16)
    #undef DEM_START_SEC_VAR_CLEARED_16
    #define BSW_START_SEC_DEFAULT_RAM0_CLEARED_16
    #include "Bsw_MemMap.h"
#elif defined(DEM_STOP_SEC_VAR_CLEARED_16)
    #undef DEM_STOP_SEC_VAR_CLEARED_16
    #define BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_16
    #include "Bsw_MemMap.h"
#elif defined(DEM_START_SEC_VAR_CLEARED_8)
    #undef DEM_START_SEC_VAR_CLEARED_8
    #define BSW_START_SEC_DEFAULT_RAM0_CLEARED_8
    #include "Bsw_MemMap.h"
#elif defined(DEM_STOP_SEC_VAR_CLEARED_8)
    #undef DEM_STOP_SEC_VAR_CLEARED_8
    #define BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_8
    #include "Bsw_MemMap.h"
#elif defined(DEM_START_SEC_VAR_INIT_32)
    #undef DEM_START_SEC_VAR_INIT_32
    #define BSW_START_SEC_DEFAULT_RAM0_INIT_32
    #include "Bsw_MemMap.h"
#elif defined(DEM_STOP_SEC_VAR_INIT_32)
    #undef DEM_STOP_SEC_VAR_INIT_32
    #define BSW_STOP_SEC_DEFAULT_RAM0_INIT_32
    #include "Bsw_MemMap.h"
#elif defined(DEM_START_SEC_VAR_INIT_8)
    #undef DEM_START_SEC_VAR_INIT_8
    #define BSW_START_SEC_DEFAULT_RAM0_INIT_8
    #include "Bsw_MemMap.h"
#elif defined(DEM_STOP_SEC_VAR_INIT_8)
    #undef DEM_STOP_SEC_VAR_INIT_8
    #define BSW_STOP_SEC_DEFAULT_RAM0_INIT_8
    #include "Bsw_MemMap.h"
#else
    #error "unknown MemMap define"
#endif




