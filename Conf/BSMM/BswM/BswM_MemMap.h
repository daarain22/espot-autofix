/** @file     BswM_MemMap.h
  *
  * @brief    Dummy for RTE
  *
  * @note     sde4kor, 22.01.13
  */

/* MISRA RULE 19.15 VIOLATION: The MemMap header shall have no include protection because of the concept of MemMap.
   The MemMep header could be included multiple times in a c file. */


#if defined BSWM_START_SEC_CODE
    #define  BSWM_START_SEC_CODE
    #include "MemMap.h"
    #undef BSWM_START_SEC_CODE
#elif defined BSWM_STOP_SEC_CODE
    #define  BSWM_STOP_SEC_CODE
    #include "MemMap.h"
    #undef BSWM_STOP_SEC_CODE
#endif

