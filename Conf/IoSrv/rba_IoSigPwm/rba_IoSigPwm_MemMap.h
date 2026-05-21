/** @file     rba_IoSigPwm_MemMap.h
  *
  * @brief    Dummy for RTE
  *
  * @note     sde4kor, 22.01.13
  */

#if defined RBA_IOSIGPWM_START_SEC_CODE
    #define  RBA_IOSIGPWM_START_SEC_CODE
    #include "rba_IoSigPwm_Cfg_MemMap.h"
    #undef RBA_IOSIGPWM_START_SEC_CODE
#elif defined RBA_IOSIGPWM_STOP_SEC_CODE
    #define  RBA_IOSIGPWM_STOP_SEC_CODE
    #include "rba_IoSigPwm_Cfg_MemMap.h"
    #undef RBA_IOSIGPWM_STOP_SEC_CODE
#endif



