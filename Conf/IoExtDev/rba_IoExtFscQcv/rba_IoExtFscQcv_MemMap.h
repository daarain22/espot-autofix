/*<RBHead>
 *************************************************************************
 * *
 * ROBERT BOSCH GMBH * 
 * STUTTGART * 
 * * 
 * Alle Rechte vorbehalten - All rights reserved * 
 * * 
 ************************************************************************* 
 * 
 *   __   __   ___  ___ 
 *  /_ / /  / /__  /    /__/ 
 * /__/ /__/ __ / /__  /  / 
 * 
 * 
 ************************************************************************* 
 * Administrative Information (automatically filled in by eASEE) * 
 ************************************************************************* 
 * 
 * $$Filename__:$$ 
 * 
 * $$Author____:$$ 
 * 
 * $$Function__:$            ECU_CFG : rba_IoExtFscQcv \ 13.03.00_JDP4_BGA_416; 0$$ 
 * 
 ************************************************************************* 
 * $$Domain____:$$ 
 * $$User______:$$ 
 * $$Date______:$$ 
 * $$Class_____:$$ 
 * $$Name______:$$ 
 * $$Variant___:$$ 
 * $$Revision__:$$ 
 * $$Type______:$$ 
 * $$State_____:$$ 
 * 
 ************************************************************************* 
 * List Of Changes 
 * 
 * $$History$
 * $1.12.0; 0     09.03.2015 LENZSI
 * $  put SDOM header
 * $
 * $1.11.0_ESA_COMMON; 0     04.02.2015 NNR6KOR
 * $  CSCRM00756032: replace usage of config tag rba_IoExtFscSrv_DriverDisDrvEn 
 * $  by rba_IoExtFscSrv_DriverDrvEnSensitivity
 * $
 * $1.8.0_ESA_COMMON; 0     27.06.2014 WOW2ABT
 * $  CSCRM00646520 memmap pbs
 * $
 * $1.7.0_ESA_COMMON; 0     04.04.2014 SMT6KOR
 * $  Transferred from BASD:
 * $  ECU_CFG : rba_IoExtFscQcv \ AR40.3.0.0_COMMON; 0 (\Comp\rba_IoExtFscQcv)
 * $
 * $1.6.0_ESA_COMMON; 0     28.11.2013 MOR2ABT
 * $  Transferred from BASD:
 * $  ECU_CFG : rba_IoExtFscQcv \ AR40.2.1.0; 1 (\Comp\rba_IoExtFscQcv)
 * $
 * $1.4.0_ESA_COMMON; 0     14.06.2013 MOR2ABT
 * $  Transferred from BASD:
 * $  ECU_CFG : rba_IoExtFscQcv \ AR40.1.2.0_COMMON; 1
 * $
 * $1.3.0; 0     27.03.2013 MOR2ABT
 * $  Transferred from BASD:
 * $  ECU_CFG : rba_IoExtFscQcv \ 13.03.00_IFX3A_LQFP; 0
 * $
 * $$$ 
 * 
 * 
 *************************************************************************************************** 
 </RBHead>*/

/* IGNORE RULE 5220: MemMap header concept - no protection against multiple inclusion intended */
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against multiple inclusion intended */
#define MEMMAP_ERROR

/* rba_IoExtFscQcv RAM structures, that are under special observation of monitoring (shall be cleared on reset) */
#if defined RBA_IOEXTFSCQCV_START_SEC_PBS_CLEARED_32
    #define BSW_START_SEC_VAR_PBS_CLEARED_32
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCQCV_START_SEC_PBS_CLEARED_32
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCQCV_STOP_SEC_PBS_CLEARED_32
    #define BSW_STOP_SEC_VAR_PBS_CLEARED_32
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCQCV_STOP_SEC_PBS_CLEARED_32
    #undef MEMMAP_ERROR

/* rba_IoExtFscQcv Cleared fast RAM: boolean mapped to 8 bit */
#elif defined RBA_IOEXTFSCQCV_START_SEC_VAR_FAST_CLEARED_BOOLEAN
    #define BSW_START_SEC_VAR_FAST_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCQCV_START_SEC_VAR_FAST_CLEARED_BOOLEAN
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCQCV_STOP_SEC_VAR_FAST_CLEARED_BOOLEAN
    #define BSW_STOP_SEC_VAR_FAST_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCQCV_STOP_SEC_VAR_FAST_CLEARED_BOOLEAN
    #undef MEMMAP_ERROR

/* rba_IoExtFscQcv Cleared fast RAM: 8 bit values */
#elif defined RBA_IOEXTFSCQCV_START_SEC_VAR_FAST_CLEARED_8
    #define BSW_START_SEC_VAR_FAST_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCQCV_START_SEC_VAR_FAST_CLEARED_8
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCQCV_STOP_SEC_VAR_FAST_CLEARED_8
    #define BSW_STOP_SEC_VAR_FAST_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCQCV_STOP_SEC_VAR_FAST_CLEARED_8
    #undef MEMMAP_ERROR

/* rba_IoExtFscQcv Cleared fast RAM: 16 bit values */
#elif defined RBA_IOEXTFSCQCV_START_SEC_VAR_FAST_CLEARED_16
    #define BSW_START_SEC_VAR_FAST_CLEARED_16
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCQCV_START_SEC_VAR_FAST_CLEARED_16
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCQCV_STOP_SEC_VAR_FAST_CLEARED_16
    #define BSW_STOP_SEC_VAR_FAST_CLEARED_16
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCQCV_STOP_SEC_VAR_FAST_CLEARED_16
    #undef MEMMAP_ERROR

/* rba_IoExtFscQcv Cleared fast RAM: 32 bit values */
#elif defined RBA_IOEXTFSCQCV_START_SEC_VAR_FAST_CLEARED_32
    #define BSW_START_SEC_VAR_FAST_CLEARED_32
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCQCV_START_SEC_VAR_FAST_CLEARED_32
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCQCV_STOP_SEC_VAR_FAST_CLEARED_32
    #define BSW_STOP_SEC_VAR_FAST_CLEARED_32
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCQCV_STOP_SEC_VAR_FAST_CLEARED_32
    #undef MEMMAP_ERROR

/* rba_IoExtFscQcv Cleared fast RAM: unspecified size */
#elif defined RBA_IOEXTFSCQCV_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
    #define BSW_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCQCV_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCQCV_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED
    #define BSW_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCQCV_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR

/* rba_IoExtFscQcv Cleared RAM: boolean mapped to 8 bit */
#elif defined RBA_IOEXTFSCQCV_START_SEC_VAR_CLEARED_BOOLEAN
    #define BSW_START_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCQCV_START_SEC_VAR_CLEARED_BOOLEAN
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCQCV_STOP_SEC_VAR_CLEARED_BOOLEAN
    #define BSW_STOP_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCQCV_STOP_SEC_VAR_CLEARED_BOOLEAN
    #undef MEMMAP_ERROR

/* rba_IoExtFscQcv Cleared RAM: 8 bit values */
#elif defined RBA_IOEXTFSCQCV_START_SEC_VAR_CLEARED_8
    #define BSW_START_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCQCV_START_SEC_VAR_CLEARED_8
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCQCV_STOP_SEC_VAR_CLEARED_8
    #define BSW_STOP_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCQCV_STOP_SEC_VAR_CLEARED_8
    #undef MEMMAP_ERROR

/* rba_IoExtFscQcv Cleared RAM: 16 bit values */
#elif defined RBA_IOEXTFSCQCV_START_SEC_VAR_CLEARED_16
    #define BSW_START_SEC_VAR_CLEARED_16
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCQCV_START_SEC_VAR_CLEARED_16
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCQCV_STOP_SEC_VAR_CLEARED_16
    #define BSW_STOP_SEC_VAR_CLEARED_16
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCQCV_STOP_SEC_VAR_CLEARED_16
    #undef MEMMAP_ERROR

/* rba_IoExtFscQcv Cleared RAM: 32 bit values */
#elif defined RBA_IOEXTFSCQCV_START_SEC_VAR_CLEARED_32
    #define BSW_START_SEC_VAR_CLEARED_32
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCQCV_START_SEC_VAR_CLEARED_32
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCQCV_STOP_SEC_VAR_CLEARED_32
    #define BSW_STOP_SEC_VAR_CLEARED_32
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCQCV_STOP_SEC_VAR_CLEARED_32
    #undef MEMMAP_ERROR

/* rba_IoExtFscQcv Cleared RAM: unspecified size */
#elif defined RBA_IOEXTFSCQCV_START_SEC_VAR_CLEARED_UNSPECIFIED
    #define BSW_START_SEC_VAR_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCQCV_START_SEC_VAR_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCQCV_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #define BSW_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCQCV_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR

/* rba_IoExtFscQcv Initialized RAM: boolean mapped to 8 bit */
#elif defined RBA_IOEXTFSCQCV_START_SEC_VAR_INIT_BOOLEAN
    #define BSW_START_SEC_VAR_INIT_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCQCV_START_SEC_VAR_INIT_BOOLEAN
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCQCV_STOP_SEC_VAR_INIT_BOOLEAN
    #define BSW_STOP_SEC_VAR_INIT_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCQCV_STOP_SEC_VAR_INIT_BOOLEAN
    #undef MEMMAP_ERROR

/* rba_IoExtFscQcv Initialized RAM: 8 bit values */
#elif defined RBA_IOEXTFSCQCV_START_SEC_VAR_INIT_8
    #define BSW_START_SEC_VAR_INIT_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCQCV_START_SEC_VAR_INIT_8
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCQCV_STOP_SEC_VAR_INIT_8
    #define BSW_STOP_SEC_VAR_INIT_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCQCV_STOP_SEC_VAR_INIT_8
    #undef MEMMAP_ERROR

/* rba_IoExtFscQcv Initialized RAM: 16 bit values */
#elif defined RBA_IOEXTFSCQCV_START_SEC_VAR_INIT_16
    #define BSW_START_SEC_VAR_INIT_16
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCQCV_START_SEC_VAR_INIT_16
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCQCV_STOP_SEC_VAR_INIT_16
    #define BSW_STOP_SEC_VAR_INIT_16
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCQCV_STOP_SEC_VAR_INIT_16
    #undef MEMMAP_ERROR

/* rba_IoExtFscQcv Initialized RAM: 32 bit values */
#elif defined RBA_IOEXTFSCQCV_START_SEC_VAR_INIT_32
    #define BSW_START_SEC_VAR_INIT_32
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCQCV_START_SEC_VAR_INIT_32
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCQCV_STOP_SEC_VAR_INIT_32
    #define BSW_STOP_SEC_VAR_INIT_32
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCQCV_STOP_SEC_VAR_INIT_32
    #undef MEMMAP_ERROR

/* rba_IoExtFscQcv Initialized RAM: unspecified size */
#elif defined RBA_IOEXTFSCQCV_START_SEC_VAR_INIT_UNSPECIFIED
    #define BSW_START_SEC_VAR_INIT_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCQCV_START_SEC_VAR_INIT_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCQCV_STOP_SEC_VAR_INIT_UNSPECIFIED
    #define BSW_STOP_SEC_VAR_INIT_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCQCV_STOP_SEC_VAR_INIT_UNSPECIFIED
    #undef MEMMAP_ERROR

/* rba_IoExtFscQcv Initialized fast RAM: boolean mapped to 8 bit */
#elif defined RBA_IOEXTFSCQCV_START_SEC_VAR_FAST_INIT_BOOLEAN
    #define BSW_START_SEC_VAR_FAST_INIT_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCQCV_START_SEC_VAR_FAST_INIT_BOOLEAN
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCQCV_STOP_SEC_VAR_FAST_INIT_BOOLEAN
    #define BSW_STOP_SEC_VAR_FAST_INIT_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCQCV_STOP_SEC_VAR_FAST_INIT_BOOLEAN
    #undef MEMMAP_ERROR

/* rba_IoExtFscQcv Initialized fast RAM: 8 bit values */
#elif defined RBA_IOEXTFSCQCV_START_SEC_VAR_FAST_INIT_8
    #define BSW_START_SEC_VAR_FAST_INIT_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCQCV_START_SEC_VAR_FAST_INIT_8
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCQCV_STOP_SEC_VAR_FAST_INIT_8
    #define BSW_STOP_SEC_VAR_FAST_INIT_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCQCV_STOP_SEC_VAR_FAST_INIT_8
    #undef MEMMAP_ERROR

/* rba_IoExtFscQcv Initialized fast RAM: 16 bit values */
#elif defined RBA_IOEXTFSCQCV_START_SEC_VAR_FAST_INIT_16
    #define BSW_START_SEC_VAR_FAST_INIT_16
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCQCV_START_SEC_VAR_FAST_INIT_16
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCQCV_STOP_SEC_VAR_FAST_INIT_16
    #define BSW_STOP_SEC_VAR_FAST_INIT_16
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCQCV_STOP_SEC_VAR_FAST_INIT_16
    #undef MEMMAP_ERROR

/* rba_IoExtFscQcv Initialized fast RAM: 32 bit values */
#elif defined RBA_IOEXTFSCQCV_START_SEC_VAR_FAST_INIT_32
    #define BSW_START_SEC_VAR_FAST_INIT_32
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCQCV_START_SEC_VAR_FAST_INIT_32
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCQCV_STOP_SEC_VAR_FAST_INIT_32
    #define BSW_STOP_SEC_VAR_FAST_INIT_32
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCQCV_STOP_SEC_VAR_FAST_INIT_32
    #undef MEMMAP_ERROR

/* rba_IoExtFscQcv Initialized fast RAM: unspecified size */
#elif defined RBA_IOEXTFSCQCV_START_SEC_VAR_FAST_INIT_UNSPECIFIED
    #define BSW_START_SEC_VAR_FAST_INIT_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCQCV_START_SEC_VAR_FAST_INIT_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCQCV_STOP_SEC_VAR_FAST_INIT_UNSPECIFIED
    #define BSW_STOP_SEC_VAR_FAST_INIT_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCQCV_STOP_SEC_VAR_FAST_INIT_UNSPECIFIED
    #undef MEMMAP_ERROR

/* rba_IoExtFscQcv Const (ROM): boolean mapped to 8 bit */
#elif defined RBA_IOEXTFSCQCV_START_SEC_CONST_BOOLEAN
    #define BSW_START_SEC_CONST_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCQCV_START_SEC_CONST_BOOLEAN
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCQCV_STOP_SEC_CONST_BOOLEAN
    #define BSW_STOP_SEC_CONST_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCQCV_STOP_SEC_CONST_BOOLEAN
    #undef MEMMAP_ERROR

/* rba_IoExtFscQcv Const (ROM): 8 bit values */
#elif defined RBA_IOEXTFSCQCV_START_SEC_CONST_8
    #define BSW_START_SEC_CONST_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCQCV_START_SEC_CONST_8
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCQCV_STOP_SEC_CONST_8
    #define BSW_STOP_SEC_CONST_8
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCQCV_STOP_SEC_CONST_8
    #undef MEMMAP_ERROR

/* rba_IoExtFscQcv Const (ROM): 16 bit values */
#elif defined RBA_IOEXTFSCQCV_START_SEC_CONST_16
    #define BSW_START_SEC_CONST_16
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCQCV_START_SEC_CONST_16
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCQCV_STOP_SEC_CONST_16
    #define BSW_STOP_SEC_CONST_16
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCQCV_STOP_SEC_CONST_16
    #undef MEMMAP_ERROR

/* rba_IoExtFscQcv Const (ROM): 32 bit values */
#elif defined RBA_IOEXTFSCQCV_START_SEC_CONST_32
    #define BSW_START_SEC_CONST_32
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCQCV_START_SEC_CONST_32
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCQCV_STOP_SEC_CONST_32
    #define BSW_STOP_SEC_CONST_32
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCQCV_STOP_SEC_CONST_32
    #undef MEMMAP_ERROR

/* rba_IoExtFscQcv Const (ROM): unspecified size */
#elif defined RBA_IOEXTFSCQCV_START_SEC_CONST_UNSPECIFIED
    #define BSW_START_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCQCV_START_SEC_CONST_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCQCV_STOP_SEC_CONST_UNSPECIFIED
    #define BSW_STOP_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCQCV_STOP_SEC_CONST_UNSPECIFIED
    #undef MEMMAP_ERROR

/* rba_IoExtFscQcv Code */
#elif defined RBA_IOEXTFSCQCV_START_SEC_CODE
    #define BSW_START_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCQCV_START_SEC_CODE
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCQCV_STOP_SEC_CODE
    #define BSW_STOP_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCQCV_STOP_SEC_CODE
    #undef MEMMAP_ERROR

/* rba_IoExtFscQcv Fast Code */
#elif defined RBA_IOEXTFSCQCV_START_SEC_CODE_FAST
    #define BSW_START_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCQCV_START_SEC_CODE_FAST
    #undef MEMMAP_ERROR
#elif defined RBA_IOEXTFSCQCV_STOP_SEC_CODE_FAST
    #define BSW_STOP_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef RBA_IOEXTFSCQCV_STOP_SEC_CODE_FAST
    #undef MEMMAP_ERROR

#elif defined MEMMAP_ERROR
    #error "rba_IoExtFscQcv_MemMap.h, wrong #pragma command"
#endif

