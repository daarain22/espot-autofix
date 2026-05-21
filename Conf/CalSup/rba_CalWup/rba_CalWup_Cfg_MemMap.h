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
</RBHead>*/

/* <component>_MemMap.h for AUTOSAR Memory Mapping R4.0 Rev 3 */
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
/**/
/* rba_CalWup const variable : unspecified size*/
#if defined RBA_CALWUP_START_SEC_CONST_UNSPECIFIED
    #undef  RBA_CALWUP_START_SEC_CONST_UNSPECIFIED
    #define BSW_START_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
#elif defined RBA_CALWUP_STOP_SEC_CONST_UNSPECIFIED
    #undef    RBA_CALWUP_STOP_SEC_CONST_UNSPECIFIED
    #define BSW_STOP_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"

/* rba_CalWup variable : 8 bit size*/
#elif defined RBA_CALWUP_START_SEC_VAR_CLEARED_8
    #undef    RBA_CALWUP_START_SEC_VAR_CLEARED_8
    #define BSW_START_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"
#elif defined RBA_CALWUP_STOP_SEC_VAR_CLEARED_8
    #undef    RBA_CALWUP_STOP_SEC_VAR_CLEARED_8
    #define BSW_STOP_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"

/* rba_CalWup variable : 16 bit size*/
#elif defined RBA_CALWUP_START_SEC_VAR_CLEARED_16
    #undef    RBA_CALWUP_START_SEC_VAR_CLEARED_16
    #define BSW_START_SEC_VAR_CLEARED_16
    #include "Bsw_MemMap.h"
#elif defined RBA_CALWUP_STOP_SEC_VAR_CLEARED_16
    #undef    RBA_CALWUP_STOP_SEC_VAR_CLEARED_16
    #define BSW_STOP_SEC_VAR_CLEARED_16
    #include "Bsw_MemMap.h"

/* rba_CalWup variable : 32 bit size*/
#elif defined RBA_CALWUP_START_SEC_VAR_CLEARED_32
    #undef    RBA_CALWUP_START_SEC_VAR_CLEARED_32
    #define BSW_START_SEC_VAR_CLEARED_32
    #include "Bsw_MemMap.h"
#elif defined RBA_CALWUP_STOP_SEC_VAR_CLEARED_32
    #undef    RBA_CALWUP_STOP_SEC_VAR_CLEARED_32
    #define BSW_STOP_SEC_VAR_CLEARED_32
    #include "Bsw_MemMap.h"

/* rba_CalWup variable : unspecified size*/
#elif defined RBA_CALWUP_START_SEC_VAR_CLEARED_UNSPECIFIED
	#undef  RBA_CALWUP_START_SEC_VAR_CLEARED_UNSPECIFIED
	#define BSW_START_SEC_VAR_CLEARED_UNSPECIFIED
	#include "Bsw_MemMap.h"
#elif defined RBA_CALWUP_STOP_SEC_VAR_CLEARED_UNSPECIFIED
	#undef  RBA_CALWUP_STOP_SEC_VAR_CLEARED_UNSPECIFIED
	#define BSW_STOP_SEC_VAR_CLEARED_UNSPECIFIED
	#include "Bsw_MemMap.h"
/* rba_CalWup Calibration: 8 bit size */
#elif defined RBA_CALWUP_START_SEC_CALIB_8
    #undef    RBA_CALWUP_START_SEC_CALIB_8
    #define BSW_START_SEC_CALIB_8
    #include "Bsw_MemMap.h"
#elif defined RBA_CALWUP_STOP_SEC_CALIB_8
    #undef    RBA_CALWUP_STOP_SEC_CALIB_8
    #define BSW_STOP_SEC_CALIB_8
    #include "Bsw_MemMap.h"

/* rba_CalWup Calibration: 16 bit size */
#elif defined RBA_CALWUP_START_SEC_CALIB_16
    #undef    RBA_CALWUP_START_SEC_CALIB_16
    #define BSW_START_SEC_CALIB_16
    #include "Bsw_MemMap.h"
#elif defined RBA_CALWUP_STOP_SEC_CALIB_16
    #undef    RBA_CALWUP_STOP_SEC_CALIB_16
    #define BSW_STOP_SEC_CALIB_16
    #include "Bsw_MemMap.h"

/* rba_CalWup code section*/
#elif defined RBA_CALWUP_START_SEC_CODE
    #undef    RBA_CALWUP_START_SEC_CODE
    #define BSW_START_SEC_CODE
    #include "Bsw_MemMap.h"
#elif defined RBA_CALWUP_STOP_SEC_CODE
    #undef    RBA_CALWUP_STOP_SEC_CODE
    #define BSW_STOP_SEC_CODE
    #include "Bsw_MemMap.h"

/* rba_CalWup Protected variable : 8 bit size */
#elif defined RBA_CALWUP_START_SEC_SAVED_ZONE_UNSPECIFIED
    #undef    RBA_CALWUP_START_SEC_SAVED_ZONE_UNSPECIFIED
    #define BSW_START_SEC_SAVED_ZONE_UNSPECIFIED
    #include "Bsw_MemMap.h"
#elif defined RBA_CALWUP_STOP_SEC_SAVED_ZONE_UNSPECIFIED
    #undef    RBA_CALWUP_STOP_SEC_SAVED_ZONE_UNSPECIFIED
    #define BSW_STOP_SEC_SAVED_ZONE_UNSPECIFIED
    #include "Bsw_MemMap.h"

#else
    #error "unknown MemMap define"
#endif

/*! @} */

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$

 *************************************************************************
</RBHead>*/

/*<RBHead>
 **********************************************************************************************************************
 * End of header file: $Name______:$
 **********************************************************************************************************************
</RBHead>*/
