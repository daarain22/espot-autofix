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

#if defined (START_WITH_IF)

/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
/* MR12 RULE 4.10 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
/*--------------------------------------------------------------------------------------------------------------*/
/* RBA_IOEXTFSCSPS RAM structures, that are under special observation of monitoring (shall be cleared on reset) */
/*--------------------------------------------------------------------------------------------------------------*/
#elif defined (RBA_IOEXTFSCSPS_START_SEC_VAR_CLEARED_32)
/* Define here the START section where this module specific section should be mapped to */
  #define BSW_START_SEC_VAR_CLEARED_32
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCSPS_START_SEC_VAR_CLEARED_32
#elif defined (RBA_IOEXTFSCSPS_STOP_SEC_VAR_CLEARED_32)
/* Define here the STOP section where this module specific section should be mapped to */
  #define BSW_STOP_SEC_VAR_CLEARED_32
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCSPS_STOP_SEC_VAR_CLEARED_32

/*------------------------------------------------------*/
/* RBA_IOEXTFSCSPS Cleared RAM: unspecified size        */
/*------------------------------------------------------*/
#elif defined (RBA_IOEXTFSCSPS_START_SEC_VAR_CLEARED_UNSPECIFIED)
/* Define here the START section where this module specific section should be mapped to */
  #define BSW_START_SEC_VAR_CLEARED_UNSPECIFIED
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCSPS_START_SEC_VAR_CLEARED_UNSPECIFIED
#elif defined (RBA_IOEXTFSCSPS_STOP_SEC_VAR_CLEARED_UNSPECIFIED)
/* Define here the STOP section where this module specific section should be mapped to */
  #define BSW_STOP_SEC_VAR_CLEARED_UNSPECIFIED
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCSPS_STOP_SEC_VAR_CLEARED_UNSPECIFIED

/*------------------------------------------------------*/
/* RBA_IOEXTFSCSPS Initialized RAM: 32 bit values       */
/*------------------------------------------------------*/
#elif defined (RBA_IOEXTFSCSPS_START_SEC_VAR_INIT_32)
/* Define here the START section where this module specific section should be mapped to */
  #define BSW_START_SEC_VAR_INIT_32
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCSPS_START_SEC_VAR_INIT_32
#elif defined (RBA_IOEXTFSCSPS_STOP_SEC_VAR_INIT_32)
/* Define here the STOP section where this module specific section should be mapped to */
  #define BSW_STOP_SEC_VAR_INIT_32
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCSPS_STOP_SEC_VAR_INIT_32

/*------------------------------------------------------*/
/* RBA_IOEXTFSCSPS Initialized RAM: unspecified siz   e */
/*------------------------------------------------------*/
#elif defined (RBA_IOEXTFSCSPS_START_SEC_VAR_INIT_UNSPECIFIED)
/* Define here the START section where this module specific section should be mapped to */
  #define BSW_START_SEC_VAR_INIT_UNSPECIFIED
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCSPS_START_SEC_VAR_INIT_UNSPECIFIED
#elif defined (RBA_IOEXTFSCSPS_STOP_SEC_VAR_INIT_UNSPECIFIED)
/* Define here the STOP section where this module specific section should be mapped to */
  #define BSW_STOP_SEC_VAR_INIT_UNSPECIFIED
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCSPS_STOP_SEC_VAR_INIT_UNSPECIFIED

/*------------------------------------------------------*/
/* RBA_IOEXTFSCSPS Const (ROM): unspecified size        */
/*------------------------------------------------------*/
#elif defined (RBA_IOEXTFSCSPS_START_SEC_CONST_UNSPECIFIED)
/* Define here the START section where this module specific section should be mapped to */
  #define BSW_START_SEC_CONST_UNSPECIFIED
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCSPS_START_SEC_CONST_UNSPECIFIED
#elif defined (RBA_IOEXTFSCSPS_STOP_SEC_CONST_UNSPECIFIED)
/* Define here the STOP section where this module specific section should be mapped to */
  #define BSW_STOP_SEC_CONST_UNSPECIFIED
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCSPS_STOP_SEC_CONST_UNSPECIFIED

/*------------------------------------------------------*/
/* RBA_IOEXTFSCSPS Code                                 */
/*------------------------------------------------------*/
#elif defined (RBA_IOEXTFSCSPS_START_SEC_CODE)
/* Define here the START section where this module specific section should be mapped to */
  #define BSW_START_SEC_CODE
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCSPS_START_SEC_CODE
#elif defined (RBA_IOEXTFSCSPS_STOP_SEC_CODE)
/* Define here the STOP section where this module specific section should be mapped to */
  #define BSW_STOP_SEC_CODE
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCSPS_STOP_SEC_CODE

/*------------------------------------------------------*/
/* RBA_IOEXTFSCSPS Fast Code                            */
/*------------------------------------------------------*/
#elif defined (RBA_IOEXTFSCSPS_START_SEC_CODE_FAST)
/* Define here the START section where this module specific section should be mapped to */
  #define BSW_START_SEC_CODE_FAST
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCSPS_START_SEC_CODE_FAST
#elif defined (RBA_IOEXTFSCSPS_STOP_SEC_CODE_FAST)
/* Define here the STOP section where this module specific section should be mapped to */
  #define BSW_STOP_SEC_CODE_FAST
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCSPS_STOP_SEC_CODE_FAST

/*------------------------------------------------------*/
/* RBA_IOEXTFSCSPS Post Build Pointer: unspecified size */
/*------------------------------------------------------*/
#elif defined (RBA_IOEXTFSCSPS_START_SEC_DEFAULT_PBS_CLEARED_UNSPECIFIED)
  #define  BSW_START_SEC_VAR_PBS_CLEARED_UNSPECIFIED
  #include "Bsw_MemMap.h"
  #undef   RBA_IOEXTFSCSPS_START_SEC_DEFAULT_PBS_CLEARED_UNSPECIFIED
#elif defined (RBA_IOEXTFSCSPS_STOP_SEC_DEFAULT_PBS_CLEARED_UNSPECIFIED)
  #define  BSW_STOP_SEC_VAR_PBS_CLEARED_UNSPECIFIED
  #include "Bsw_MemMap.h"
  #undef   RBA_IOEXTFSCSPS_STOP_SEC_DEFAULT_PBS_CLEARED_UNSPECIFIED

#else
  #error "rba_IoExtFscSps_MemMap.h: No valid section define found."
#endif

