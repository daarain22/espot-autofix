/** @file     NvM_MemMap.h
  *
  * @brief    Dummy for RTE
  *
  * @note     sde4kor, 22.01.13
  */

#if defined NVM_START_SEC_CODE
    #define  NVM_START_SEC_CODE
    #include "NvM_Cfg_MemMap.h"
    #undef NVM_START_SEC_CODE
#elif defined NVM_STOP_SEC_CODE
    #define  NVM_STOP_SEC_CODE
    #include "NvM_Cfg_MemMap.h"
    #undef NVM_STOP_SEC_CODE
#endif


