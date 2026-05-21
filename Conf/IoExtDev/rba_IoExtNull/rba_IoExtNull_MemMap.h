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

/* RBA_IOEXTNULL ROM structures */
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against multiple inclusion intended */
#elif defined (RBA_IOEXTNULL_START_SEC_CONST_UNSPECIFIED)
  #undef      RBA_IOEXTNULL_START_SEC_CONST_UNSPECIFIED
  #define BSW_START_SEC_CONST_UNSPECIFIED
#elif defined (RBA_IOEXTNULL_STOP_SEC_CONST_UNSPECIFIED)
  #undef      RBA_IOEXTNULL_STOP_SEC_CONST_UNSPECIFIED
  #define BSW_STOP_SEC_CONST_UNSPECIFIED

/* RBA_IOEXTNULL Code */
#elif defined (RBA_IOEXTNULL_START_SEC_CODE)
  #undef      RBA_IOEXTNULL_START_SEC_CODE
  #define BSW_START_SEC_CODE
#elif defined (RBA_IOEXTNULL_STOP_SEC_CODE)
  #undef      RBA_IOEXTNULL_STOP_SEC_CODE
  #define BSW_STOP_SEC_CODE

#else
# error "rba_IoExtNull_MemMap.h: No valid section define found."

#endif /* START_WITH_IF */

#include "Bsw_MemMap.h"
