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
#if defined(FiM_START_SEC_CODE)
    #undef FiM_START_SEC_CODE
    #define BSW_START_SEC_DEFAULT_CODE
    #include "Bsw_MemMap.h"
#elif defined(FiM_STOP_SEC_CODE)
    #undef FiM_STOP_SEC_CODE
    #define BSW_STOP_SEC_DEFAULT_CODE
    #include "Bsw_MemMap.h"
#elif defined(FIM_START_SEC_CODE)
    #undef FIM_START_SEC_CODE
    #define BSW_START_SEC_DEFAULT_CODE
    #include "Bsw_MemMap.h"
#elif defined(FIM_STOP_SEC_CODE)
    #undef FIM_STOP_SEC_CODE
    #define BSW_STOP_SEC_DEFAULT_CODE
    #include "Bsw_MemMap.h"
#else
    #error "unknown MemMap define"
#endif






