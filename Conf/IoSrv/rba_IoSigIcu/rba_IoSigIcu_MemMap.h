/** @file     rba_IoSigIcu_MemMap.h
  *
  * @brief    Dummy for RTE
  *
  * @note     ms81ru
  */
#if defined RBA_IOSIGICU_START_SEC_CODE
    #define  RBA_IOSIGICU_START_SEC_CODE
    #include "rba_IoSigIcu_Cfg_MemMap.h"
    #undef RBA_IOSIGICU_START_SEC_CODE
#elif defined RBA_IOSIGICU_STOP_SEC_CODE
    #define  RBA_IOSIGICU_STOP_SEC_CODE
    #include "rba_IoSigIcu_Cfg_MemMap.h"
    #undef RBA_IOSIGICU_STOP_SEC_CODE
#endif
