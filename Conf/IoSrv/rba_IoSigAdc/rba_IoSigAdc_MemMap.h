/** @file     rba_IoSigAdc_MemMap.h
  *
  * @brief    Dummy for RTE
  *
  * @note     sde4kor, 22.01.13
  */
#if defined RBA_IOSIGADC_START_SEC_CODE
    #define  RBA_IOSIGADC_START_SEC_CODE
    #include "rba_IoSigAdc_Cfg_MemMap.h"
    #undef RBA_IOSIGADC_START_SEC_CODE
#elif defined RBA_IOSIGADC_STOP_SEC_CODE
    #define  RBA_IOSIGADC_STOP_SEC_CODE
    #include "rba_IoSigAdc_Cfg_MemMap.h"
    #undef RBA_IOSIGADC_STOP_SEC_CODE
#endif


