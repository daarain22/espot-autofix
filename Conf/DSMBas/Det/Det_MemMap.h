/** @file     Det_MemMap.h
  *
  * @brief    Dummy for RTE
  *
  * @note     sde4kor, 22.01.13
  */

#if defined DET_START_SEC_CODE
    #define  DET_START_SEC_CODE
    #include "Det_Cfg_MemMap.h"
    #undef DET_START_SEC_CODE
#elif defined DET_STOP_SEC_CODE
    #define  DET_STOP_SEC_CODE
    #include "Det_Cfg_MemMap.h"
    #undef DET_STOP_SEC_CODE
#endif

