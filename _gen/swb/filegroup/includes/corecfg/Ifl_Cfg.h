/*
********************************************************************************************************************** 
*
* COPYRIGHT RESERVED, 2016 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
********************************************************************************************************************** 
*/

#ifndef IFL_CFG_H
#define IFL_CFG_H

/*
 **********************************************************************************************************************
 * Switches for the usage of 64-bit memory copy functionality for Atomic read/write from rba_BswSrv or Ifl
 **********************************************************************************************************************
 */
#define IFL_CFG_MEMCOPY_RBABSWSRV      1
#define IFL_CFG_MEMCOPY_IFL            2

/* Activation for Atomic read/write */
#define IFL_CFG_MEMCOPY          IFL_CFG_MEMCOPY_IFL

/*
 **********************************************************************************************************************
 * GetVersionInfo
 **********************************************************************************************************************
 */

/* Availability and activity of GetVersionInfo function */
#define IFL_VERSIONINFOAPI           STD_ON

/*
 **********************************************************************************************************************
 * Memory Configuration
 **********************************************************************************************************************
 */

/* Macro for code location           */
/* Do not change these macros        */
#define IFL_CFG_LOCATION_NORMAL      1
#define IFL_CFG_LOCATION_FAST        2
#define IFL_CFG_LOCATION_SLOW        3
#define IFL_CFG_LOCATION_INLINE      4

/*
 **********************************************************************************************************************
 * Switches for Optimizations
 **********************************************************************************************************************
 */

/* Defines for optimization switches */
/* Do not change these macros        */
#define IFL_CFG_NOOPTIMIZATION       0
#define IFL_CFG_TCCOMMON             1
#define IFL_CFG_TC27XX               2
#define IFL_CFG_MPCCOMMON            3
#define IFL_CFG_MPCCUT2              4

/* Activation of specific optimization */
#define IFL_CFG_OPTIMIZATION          IFL_CFG_TC27XX

/*********************************************************************************************************************/

/* Modification of location of services                              */
/* values:     IFL_CFG_LOCATION_NORMAL                               */
/*                                 -  Location in normal flash       */
/*             IFL_CFG_LOCATION_FAST                                 */
/*                                 -  Location in fast flash         */
/*             IFL_CFG_LOCATION_SLOW                                 */
/*                                 -  Location in slow flash         */
/*             IFL_CFG_LOCATION_INLINE                               */
/*                                 -  Service is inlined             */

#define IFL_CFG_DPSEARCH_F32_LOCATION                      IFL_CFG_LOCATION_NORMAL
#define IFL_CFG_INTERPOLATE_F32_LOCATION                   IFL_CFG_LOCATION_NORMAL
#define IFL_CFG_INTIPOCUR_F32_F32_LOCATION                 IFL_CFG_LOCATION_NORMAL
#define IFL_CFG_INTIPOMAP_F32F32_F32_LOCATION              IFL_CFG_LOCATION_NORMAL
#define IFL_CFG_IPOCUR_F32_LOCATION                        IFL_CFG_LOCATION_NORMAL
#define IFL_CFG_IPOMAP_F32_LOCATION                        IFL_CFG_LOCATION_NORMAL

/*
 **********************************************************************************************************************
 * Implementation
 **********************************************************************************************************************
 */

/* Patch to speed up the run of QAC tool */
#if (!defined(__QACDF__) || (defined(__QACDF__) && defined(__SRVLIBS__)))

/* Normal code section ***********************************************************************************************/

#define IFL_START_SEC_CODE
#include "Ifl_MemMap.h"
    extern void Ifl_DPSearch_f32(Ifl_DPResultF32_Type* const dpResult, float32 Xin, uint32 N, const float32*  X_array);
    extern float32 Ifl_Interpolate_f32(float32 Value1, float32 Value2, float32 Coef);
    extern float32 Ifl_IntIpoCur_f32_f32(float32 X_in, uint32 N, const float32* X_array, const float32* Val_array);
    extern float32 Ifl_IntIpoMap_f32f32_f32(float32 Xin, float32 Yin, uint32 Nx, uint32 Ny, const float32* X_array, const float32* Y_array, const float32* Val_array);
    extern float32 Ifl_IpoCur_f32(const Ifl_DPResultF32_Type* const dpResult, const float32* Val_array);
    extern float32 Ifl_IpoMap_f32(const Ifl_DPResultF32_Type* const dpResultX, const Ifl_DPResultF32_Type* const dpResultY, uint32 num_value, const float32*  Val_array);
#define IFL_STOP_SEC_CODE
#include "Ifl_MemMap.h"

#else
    extern void Ifl_DPSearch_f32(Ifl_DPResultF32_Type* const dpResult, float32 Xin, uint32 N, const float32*  X_array);
    extern float32 Ifl_Interpolate_f32(float32 Value1, float32 Value2, float32 Coef);
    extern float32 Ifl_IntIpoCur_f32_f32(float32 X_in, uint32 N, const float32* X_array, const float32* Val_array);
    extern float32 Ifl_IntIpoMap_f32f32_f32(float32 Xin, float32 Yin, uint32 Nx, uint32 Ny, const float32* X_array, const float32* Y_array, const float32* Val_array);
    extern float32 Ifl_IpoCur_f32(const Ifl_DPResultF32_Type* const dpResult, const float32* Val_array);
    extern float32 Ifl_IpoMap_f32(const Ifl_DPResultF32_Type* const dpResultX, const Ifl_DPResultF32_Type* const dpResultY, uint32 num_value, const float32*  Val_array);
#endif
/* IFL_CFG_H_ */
#endif
