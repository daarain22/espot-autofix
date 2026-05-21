/** @file     Swc_NvM_User_MemMap.h
  *
  * @brief    mapping of RTE generated sections
  *
  * @note     sde4kor, 22.01.13
  */

#if defined Swc_NvM_User_START_SEC_CODE
    #define  BSW_START_SEC_DEFAULT_CODE
    #include "Bsw_MemMap.h"
    #undef Swc_NvM_User_START_SEC_CODE
#elif defined Swc_NvM_User_STOP_SEC_CODE
    #define  BSW_STOP_SEC_DEFAULT_CODE
    #include "Bsw_MemMap.h"
    #undef Swc_NvM_User_STOP_SEC_CODE
#endif


