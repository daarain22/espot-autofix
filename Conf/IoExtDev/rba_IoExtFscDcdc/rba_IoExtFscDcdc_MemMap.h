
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

/* rba_IoExtFscDcdc Cleared fast RAM: boolean */
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
/* MR12 RULE 4.10 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
#elif defined (RBA_IOEXTFSCDCDC_START_SEC_VAR_FAST_CLEARED_BOOLEAN)
/* Define here the START section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
  #define BSW_START_SEC_VAR_FAST_CLEARED_8
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_START_SEC_VAR_FAST_CLEARED_BOOLEAN
#elif defined (RBA_IOEXTFSCDCDC_STOP_SEC_VAR_FAST_CLEARED_BOOLEAN)
/* Define here the STOP section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
  #define BSW_STOP_SEC_VAR_FAST_CLEARED_8
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_STOP_SEC_VAR_FAST_CLEARED_BOOLEAN

/* rba_IoExtFscDcdc Cleared fast RAM: 8 bit values */
#elif defined (RBA_IOEXTFSCDCDC_START_SEC_VAR_FAST_CLEARED_8)
/* Define here the START section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
  #define BSW_START_SEC_VAR_FAST_CLEARED_8
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_START_SEC_VAR_FAST_CLEARED_8
#elif defined (RBA_IOEXTFSCDCDC_STOP_SEC_VAR_FAST_CLEARED_8)
/* Define here the STOP section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
  #define BSW_STOP_SEC_VAR_FAST_CLEARED_8
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_STOP_SEC_VAR_FAST_CLEARED_8

/* rba_IoExtFscDcdc Cleared fast RAM: 16 bit values */
#elif defined (RBA_IOEXTFSCDCDC_START_SEC_VAR_FAST_CLEARED_16)
/* Define here the START section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
  #define BSW_START_SEC_VAR_FAST_CLEARED_16
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_START_SEC_VAR_FAST_CLEARED_16
#elif defined (RBA_IOEXTFSCDCDC_STOP_SEC_VAR_FAST_CLEARED_16)
/* Define here the STOP section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
  #define BSW_STOP_SEC_VAR_FAST_CLEARED_16
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_STOP_SEC_VAR_FAST_CLEARED_16

/* rba_IoExtFscDcdc Cleared fast RAM: 32 bit values */
#elif defined (RBA_IOEXTFSCDCDC_START_SEC_VAR_FAST_CLEARED_32)
/* Define here the START section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
  #define BSW_START_SEC_VAR_FAST_CLEARED_32
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_START_SEC_VAR_FAST_CLEARED_32
#elif defined (RBA_IOEXTFSCDCDC_STOP_SEC_VAR_FAST_CLEARED_32)
/* Define here the STOP section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
  #define BSW_STOP_SEC_VAR_FAST_CLEARED_32
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_STOP_SEC_VAR_FAST_CLEARED_32

/* rba_IoExtFscDcdc Cleared fast RAM: unspecified size */
#elif defined (RBA_IOEXTFSCDCDC_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED)
/* Define here the START section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
  #define BSW_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
#elif defined (RBA_IOEXTFSCDCDC_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED)
/* Define here the STOP section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
  #define BSW_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED

/* rba_IoExtFscDcdc Cleared RAM: boolean */
#elif defined (RBA_IOEXTFSCDCDC_START_SEC_VAR_CLEARED_BOOLEAN)
/* Define here the START section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
  #define BSW_START_SEC_VAR_CLEARED_8
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_START_SEC_VAR_CLEARED_BOOLEAN
#elif defined (RBA_IOEXTFSCDCDC_STOP_SEC_VAR_CLEARED_BOOLEAN)
/* Define here the STOP section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
  #define BSW_STOP_SEC_VAR_CLEARED_8
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_STOP_SEC_VAR_CLEARED_BOOLEAN

/* rba_IoExtFscDcdc Cleared RAM: 8 bit values */
#elif defined (RBA_IOEXTFSCDCDC_START_SEC_VAR_CLEARED_8)
/* Define here the START section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
  #define BSW_START_SEC_VAR_CLEARED_8
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_START_SEC_VAR_CLEARED_8
#elif defined (RBA_IOEXTFSCDCDC_STOP_SEC_VAR_CLEARED_8)
/* Define here the STOP section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
  #define BSW_STOP_SEC_VAR_CLEARED_8
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_STOP_SEC_VAR_CLEARED_8

/* rba_IoExtFscDcdc Cleared RAM: 16 bit values */
#elif defined (RBA_IOEXTFSCDCDC_START_SEC_VAR_CLEARED_16)
/* Define here the START section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
  #define BSW_START_SEC_VAR_CLEARED_16
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_START_SEC_VAR_CLEARED_16
#elif defined (RBA_IOEXTFSCDCDC_STOP_SEC_VAR_CLEARED_16)
/* Define here the STOP section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
  #define BSW_STOP_SEC_VAR_CLEARED_16
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_STOP_SEC_VAR_CLEARED_16

/* rba_IoExtFscDcdc Cleared RAM: 32 bit values */
#elif defined (RBA_IOEXTFSCDCDC_START_SEC_VAR_CLEARED_32)
/* Define here the START section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
  #define BSW_START_SEC_VAR_CLEARED_32
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_START_SEC_VAR_CLEARED_32
#elif defined (RBA_IOEXTFSCDCDC_STOP_SEC_VAR_CLEARED_32)
/* Define here the STOP section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
  #define BSW_STOP_SEC_VAR_CLEARED_32
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_STOP_SEC_VAR_CLEARED_32

/* rba_IoExtFscDcdc Cleared RAM: unspecified size */
#elif defined (RBA_IOEXTFSCDCDC_START_SEC_VAR_CLEARED_UNSPECIFIED)
/* Define here the START section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
  #define BSW_START_SEC_VAR_CLEARED_UNSPECIFIED
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_START_SEC_VAR_CLEARED_UNSPECIFIED
#elif defined (RBA_IOEXTFSCDCDC_STOP_SEC_VAR_CLEARED_UNSPECIFIED)
/* Define here the STOP section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
  #define BSW_STOP_SEC_VAR_CLEARED_UNSPECIFIED
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_STOP_SEC_VAR_CLEARED_UNSPECIFIED

/* rba_IoExtFscDcdc Initialized RAM: boolean */
#elif defined (RBA_IOEXTFSCDCDC_START_SEC_VAR_INIT_BOOLEAN)
/* Define here the START section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
  #define BSW_START_SEC_VAR_INIT_8
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_START_SEC_VAR_INIT_BOOLEAN
#elif defined (RBA_IOEXTFSCDCDC_STOP_SEC_VAR_INIT_BOOLEAN)
/* Define here the STOP section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
  #define BSW_STOP_SEC_VAR_INIT_8
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_STOP_SEC_VAR_INIT_BOOLEAN

/* rba_IoExtFscDcdc Initialized RAM: 8 bit values */
#elif defined (RBA_IOEXTFSCDCDC_START_SEC_VAR_INIT_8)
/* Define here the START section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
  #define BSW_START_SEC_VAR_INIT_8
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_START_SEC_VAR_INIT_8
#elif defined (RBA_IOEXTFSCDCDC_STOP_SEC_VAR_INIT_8)
/* Define here the STOP section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
  #define BSW_STOP_SEC_VAR_INIT_8
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_STOP_SEC_VAR_INIT_8

/* rba_IoExtFscDcdc Initialized RAM: 16 bit values */
#elif defined (RBA_IOEXTFSCDCDC_START_SEC_VAR_INIT_16)
/* Define here the START section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
  #define BSW_START_SEC_VAR_INIT_16
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_START_SEC_VAR_INIT_16
#elif defined (RBA_IOEXTFSCDCDC_STOP_SEC_VAR_INIT_16)
/* Define here the STOP section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
  #define BSW_STOP_SEC_VAR_INIT_16
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_STOP_SEC_VAR_INIT_16

/* rba_IoExtFscDcdc Initialized RAM: 32 bit values */
#elif defined (RBA_IOEXTFSCDCDC_START_SEC_VAR_INIT_32)
/* Define here the START section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
  #define BSW_START_SEC_VAR_INIT_32
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_START_SEC_VAR_INIT_32
#elif defined (RBA_IOEXTFSCDCDC_STOP_SEC_VAR_INIT_32)
/* Define here the STOP section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
  #define BSW_STOP_SEC_VAR_INIT_32
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_STOP_SEC_VAR_INIT_32

/* rba_IoExtFscDcdc Initialized RAM: unspecified size */
#elif defined (RBA_IOEXTFSCDCDC_START_SEC_VAR_INIT_UNSPECIFIED)
/* Define here the START section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
  #define BSW_START_SEC_VAR_INIT_UNSPECIFIED
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_START_SEC_VAR_INIT_UNSPECIFIED
#elif defined (RBA_IOEXTFSCDCDC_STOP_SEC_VAR_INIT_UNSPECIFIED)
/* Define here the STOP section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
  #define BSW_STOP_SEC_VAR_INIT_UNSPECIFIED
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_STOP_SEC_VAR_INIT_UNSPECIFIED

/* rba_IoExtFscDcdc Initialized fast RAM: boolean */
#elif defined (RBA_IOEXTFSCDCDC_START_SEC_VAR_FAST_INIT_BOOLEAN)
/* Define here the START section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
  #define BSW_START_SEC_VAR_FAST_INIT_8
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_START_SEC_VAR_FAST_INIT_BOOLEAN
#elif defined (RBA_IOEXTFSCDCDC_STOP_SEC_VAR_FAST_INIT_BOOLEAN)
/* Define here the STOP section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
  #define BSW_STOP_SEC_VAR_FAST_INIT_8
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_STOP_SEC_VAR_FAST_INIT_BOOLEAN

/* rba_IoExtFscDcdc Initialized fast RAM: 8 bit values */
#elif defined (RBA_IOEXTFSCDCDC_START_SEC_VAR_FAST_INIT_8)
/* Define here the START section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
  #define BSW_START_SEC_VAR_FAST_INIT_8
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_START_SEC_VAR_FAST_INIT_8
#elif defined (RBA_IOEXTFSCDCDC_STOP_SEC_VAR_FAST_INIT_8)
/* Define here the STOP section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
  #define BSW_STOP_SEC_VAR_FAST_INIT_8
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_STOP_SEC_VAR_FAST_INIT_8

/* rba_IoExtFscDcdc Initialized fast RAM: 16 bit values */
#elif defined (RBA_IOEXTFSCDCDC_START_SEC_VAR_FAST_INIT_16)
/* Define here the START section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
  #define BSW_START_SEC_VAR_FAST_INIT_16
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_START_SEC_VAR_FAST_INIT_16
#elif defined (RBA_IOEXTFSCDCDC_STOP_SEC_VAR_FAST_INIT_16)
/* Define here the STOP section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
  #define BSW_STOP_SEC_VAR_FAST_INIT_16
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_STOP_SEC_VAR_FAST_INIT_16

/* rba_IoExtFscDcdc Initialized fast RAM: 32 bit values */
#elif defined (RBA_IOEXTFSCDCDC_START_SEC_VAR_FAST_INIT_32)
/* Define here the START section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
  #define BSW_START_SEC_VAR_FAST_INIT_32
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_START_SEC_VAR_FAST_INIT_32
#elif defined (RBA_IOEXTFSCDCDC_STOP_SEC_VAR_FAST_INIT_32)
/* Define here the STOP section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
  #define BSW_STOP_SEC_VAR_FAST_INIT_32
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_STOP_SEC_VAR_FAST_INIT_32

/* rba_IoExtFscDcdc Initialized fast RAM: unspecified size */
#elif defined (RBA_IOEXTFSCDCDC_START_SEC_VAR_FAST_INIT_UNSPECIFIED)
/* Define here the START section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
  #define BSW_START_SEC_VAR_FAST_INIT_UNSPECIFIED
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_START_SEC_VAR_FAST_INIT_UNSPECIFIED
#elif defined (RBA_IOEXTFSCDCDC_STOP_SEC_VAR_FAST_INIT_UNSPECIFIED)
/* Define here the STOP section where this module specific section should be mapped to */
/* NOTE: This memory mapping is used for variables which can be located in any physical memory. */
/*       Location for minimum runtime depends on scheduling. */
  #define BSW_STOP_SEC_VAR_FAST_INIT_UNSPECIFIED
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_STOP_SEC_VAR_FAST_INIT_UNSPECIFIED

/* rba_IoExtFscDcdc Const (ROM): boolean */
#elif defined (RBA_IOEXTFSCDCDC_START_SEC_CONST_BOOLEAN)
/* Define here the START section where this module specific section should be mapped to */
  #define BSW_START_SEC_CONST_8
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_START_SEC_CONST_BOOLEAN
#elif defined (RBA_IOEXTFSCDCDC_STOP_SEC_CONST_BOOLEAN)
/* Define here the STOP section where this module specific section should be mapped to */
  #define BSW_STOP_SEC_CONST_8
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_STOP_SEC_CONST_BOOLEAN

/* rba_IoExtFscDcdc Const (ROM): 8 bit values */
#elif defined (RBA_IOEXTFSCDCDC_START_SEC_CONST_8)
/* Define here the START section where this module specific section should be mapped to */
  #define BSW_START_SEC_CONST_8
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_START_SEC_CONST_8
#elif defined (RBA_IOEXTFSCDCDC_STOP_SEC_CONST_8)
/* Define here the STOP section where this module specific section should be mapped to */
  #define BSW_STOP_SEC_CONST_8
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_STOP_SEC_CONST_8

/* rba_IoExtFscDcdc Const (ROM): 16 bit values */
#elif defined (RBA_IOEXTFSCDCDC_START_SEC_CONST_16)
/* Define here the START section where this module specific section should be mapped to */
  #define BSW_START_SEC_CONST_16
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_START_SEC_CONST_16
#elif defined (RBA_IOEXTFSCDCDC_STOP_SEC_CONST_16)
/* Define here the STOP section where this module specific section should be mapped to */
  #define BSW_STOP_SEC_CONST_16
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_STOP_SEC_CONST_16

/* rba_IoExtFscDcdc Const (ROM): 32 bit values */
#elif defined (RBA_IOEXTFSCDCDC_START_SEC_CONST_32)
/* Define here the START section where this module specific section should be mapped to */
  #define BSW_START_SEC_CONST_32
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_START_SEC_CONST_32
#elif defined (RBA_IOEXTFSCDCDC_STOP_SEC_CONST_32)
/* Define here the STOP section where this module specific section should be mapped to */
  #define BSW_STOP_SEC_CONST_32
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_STOP_SEC_CONST_32

/* rba_IoExtFscDcdc Const (ROM): unspecified size */
#elif defined (RBA_IOEXTFSCDCDC_START_SEC_CONST_UNSPECIFIED)
/* Define here the START section where this module specific section should be mapped to */
  #define BSW_START_SEC_CONST_UNSPECIFIED
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_START_SEC_CONST_UNSPECIFIED
#elif defined (RBA_IOEXTFSCDCDC_STOP_SEC_CONST_UNSPECIFIED)
/* Define here the STOP section where this module specific section should be mapped to */
  #define BSW_STOP_SEC_CONST_UNSPECIFIED
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_STOP_SEC_CONST_UNSPECIFIED

/* rba_IoExtFscDcdc Config (ROM): unspecified size */
#elif defined (RBA_IOEXTFSCDCDC_START_SEC_CONFIG_DATA_UNSPECIFIED)
/* Define here the START section where this module specific section should be mapped to */
  #define BSW_START_SEC_CONST_UNSPECIFIED
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_START_SEC_CONFIG_DATA_UNSPECIFIED
#elif defined (RBA_IOEXTFSCDCDC_STOP_SEC_CONFIG_DATA_UNSPECIFIED)
/* Define here the STOP section where this module specific section should be mapped to */
  #define BSW_STOP_SEC_CONST_UNSPECIFIED
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_STOP_SEC_CONFIG_DATA_UNSPECIFIED

/* rba_IoExtFscDcdc Callout Code */
#elif defined (RBA_IOEXTFSCDCDC_START_SEC_CALLOUT_CODE)
/* Define here the START section where this module specific section should be mapped to */
  #define BSW_START_SEC_CODE
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_START_SEC_CALLOUT_CODE
#elif defined (RBA_IOEXTFSCDCDC_STOP_SEC_CALLOUT_CODE)
/* Define here the STOP section where this module specific section should be mapped to */
  #define BSW_STOP_SEC_CODE
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_STOP_SEC_CALLOUT_CODE

/* rba_IoExtFscDcdc Code */
#elif defined (RBA_IOEXTFSCDCDC_START_SEC_CODE)
/* Define here the START section where this module specific section should be mapped to */
  #define BSW_START_SEC_CODE
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_START_SEC_CODE
#elif defined (RBA_IOEXTFSCDCDC_STOP_SEC_CODE)
/* Define here the STOP section where this module specific section should be mapped to */
  #define BSW_STOP_SEC_CODE
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_STOP_SEC_CODE

/* rba_IoExtFscDcdc Fast Code */
#elif defined (RBA_IOEXTFSCDCDC_START_SEC_CODE_FAST)
/* Define here the START section where this module specific section should be mapped to */
  #define BSW_START_SEC_CODE_FAST
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_START_SEC_CODE_FAST
#elif defined (RBA_IOEXTFSCDCDC_STOP_SEC_CODE_FAST)
/* Define here the STOP section where this module specific section should be mapped to */
  #define BSW_STOP_SEC_CODE_FAST
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_STOP_SEC_CODE_FAST

/* rba_IoExtFscDcdc RAM structures, that are under special observation of monitoring (shall be cleared on reset) */
#elif defined (RBA_IOEXTFSCDCDC_START_SEC_PBS_CLEARED_UNSPECIFIED)
/* Define here the START section where this module specific section should be mapped to */
  #define BSW_START_SEC_VAR_PBS_CLEARED_UNSPECIFIED
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_START_SEC_PBS_CLEARED_UNSPECIFIED
#elif defined (RBA_IOEXTFSCDCDC_STOP_SEC_PBS_CLEARED_UNSPECIFIED)
/* Define here the STOP section where this module specific section should be mapped to */
  #define BSW_STOP_SEC_VAR_PBS_CLEARED_UNSPECIFIED
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_STOP_SEC_PBS_CLEARED_UNSPECIFIED

/* rba_IoExtFscDcdc Post build config data unsepecified */
#elif defined (RBA_IOEXTFSCDCDC_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED)
/* Define here the START section where this module specific section should be mapped to */
  #define BSW_START_SEC_CONST_UNSPECIFIED
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#elif defined (RBA_IOEXTFSCDCDC_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED)
/* Define here the STOP section where this module specific section should be mapped to */
  #define BSW_STOP_SEC_CONST_UNSPECIFIED
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED

/* rba_IoExtFscDcdc Post build config data u32 */
#elif defined (RBA_IOEXTFSCDCDC_START_SEC_CONFIG_DATA_POSTBUILD_32)
/* Define here the START section where this module specific section should be mapped to */
  #define BSW_START_SEC_CONST_32
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_START_SEC_CONFIG_DATA_POSTBUILD_32
#elif defined (RBA_IOEXTFSCDCDC_STOP_SEC_CONFIG_DATA_POSTBUILD_32)
/* Define here the STOP section where this module specific section should be mapped to */
  #define BSW_STOP_SEC_CONST_32
  #include "Bsw_MemMap.h"
  #undef RBA_IOEXTFSCDCDC_STOP_SEC_CONFIG_DATA_POSTBUILD_32
#else
  #error "rba_IoExtFscDcdc_MemMap.h: No valid section define found."
#endif /* START_WITH_IF */

