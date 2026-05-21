/** @file     rba_IoDiagHbr_MemMap.h
  *
  * @brief    Dummy for RTE
  *
  * @note     ms81ru, 12.08.14
  */

#if defined RBA_IODIAGHBR_START_SEC_CODE
    #define  RBA_IODIAGHBRSTART_SEC_CODE
    #include "rba_IoDiagHbr_Cfg_MemMap.h"
    #undef RBA_IODIAGHBR_START_SEC_CODE
#elif defined RBA_IODIAGHBR_STOP_SEC_CODE
    #define  RBA_IODIAGHBR_STOP_SEC_CODE
    #include "rba_IoDiagHbr_Cfg_MemMap.h"
    #undef RBA_IODIAGHBR_STOP_SEC_CODE
#endif
