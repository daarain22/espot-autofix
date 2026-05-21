/** @file     rba_IoSigDio_MemMap.h
  *
  * @brief    Dummy for RTE
  *
  * @note     sde4kor, 22.01.13
  */

#if defined RBA_IOSIGDIO_START_SEC_CODE
    #define  RBA_IOSIGDIO_START_SEC_CODE
    #include "rba_IoSigDio_Cfg_MemMap.h"
    #undef RBA_IOSIGDIO_START_SEC_CODE
#elif defined RBA_IOSIGDIO_STOP_SEC_CODE
    #define  RBA_IOSIGDIO_STOP_SEC_CODE
    #include "rba_IoSigDio_Cfg_MemMap.h"
    #undef RBA_IOSIGDIO_STOP_SEC_CODE
#endif
