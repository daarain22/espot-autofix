/** @file     WdgM_MemMap.h
  *
  * @brief    Dummy for RTE
  *
  * @note     sde4kor, 22.01.13
  */


#if defined WDGM_START_SEC_CODE
    #define  WDGM_START_SEC_CODE
    #include "WdgM_Cfg_MemMap.h"
    #undef WDGM_START_SEC_CODE
#elif defined WDGM_STOP_SEC_CODE
    #define  WDGM_STOP_SEC_CODE
    #include "WdgM_Cfg_MemMap.h"
    #undef WDGM_STOP_SEC_CODE
#endif
