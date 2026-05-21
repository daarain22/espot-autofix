/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\Efx$
 * $Class_____:C$
 * $Name______:Efx_Limit$
 * $Variant___:AR40.9.1.0$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/


/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
 */

#define __SRVLIBS__

#include "Efx.h"


/*
 **********************************************************************************************************************
 * Implementation
 **********************************************************************************************************************
 */

/*** EFX_CFG_INTERVALCLOSED_S32_U8_LOCATION ***/
#if (EFX_CFG_INTERVALCLOSED_S32_U8_LOCATION != EFX_CFG_LOCATION_INLINE)
    #if (EFX_CFG_INTERVALCLOSED_S32_U8_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_START_SEC_CODE
    #elif (EFX_CFG_INTERVALCLOSED_S32_U8_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_START_SEC_CODE_SLOW
    #elif (EFX_CFG_INTERVALCLOSED_S32_U8_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_START_SEC_CODE_FAST
    #else
        #define EFX_START_SEC_CODE
    #endif
    #include "Efx_MemMap.h"

    boolean Efx_IntervalClosed_s32_u8(sint32 MinVal, sint32 InpVal, sint32 MaxVal)
    {
        return (Efx_Prv_IntervalClosed_s32_u8_Inl(MinVal, InpVal, MaxVal));
    }

    #if (EFX_CFG_INTERVALCLOSED_S32_U8_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_STOP_SEC_CODE
    #elif (EFX_CFG_INTERVALCLOSED_S32_U8_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_STOP_SEC_CODE_SLOW
    #elif (EFX_CFG_INTERVALCLOSED_S32_U8_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_STOP_SEC_CODE_FAST
    #else
        #define EFX_STOP_SEC_CODE
    #endif
    #include "Efx_MemMap.h"
/*** EFX_CFG_INTERVALCLOSED_S32_U8_LOCATION ***/
#endif

/*********************************************************************************************************************/

/*** EFX_CFG_INTERVALCLOSED_U32_U8_LOCATION ***/
#if (EFX_CFG_INTERVALCLOSED_U32_U8_LOCATION != EFX_CFG_LOCATION_INLINE)
    #if (EFX_CFG_INTERVALCLOSED_U32_U8_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_START_SEC_CODE
    #elif (EFX_CFG_INTERVALCLOSED_U32_U8_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_START_SEC_CODE_SLOW
    #elif (EFX_CFG_INTERVALCLOSED_U32_U8_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_START_SEC_CODE_FAST
    #else
        #define EFX_START_SEC_CODE
    #endif
    #include "Efx_MemMap.h"

    boolean Efx_IntervalClosed_u32_u8(uint32 MinVal, uint32 InpVal, uint32 MaxVal)
    {
        return (Efx_Prv_IntervalClosed_u32_u8_Inl(MinVal, InpVal, MaxVal));
    }

    #if (EFX_CFG_INTERVALCLOSED_U32_U8_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_STOP_SEC_CODE
    #elif (EFX_CFG_INTERVALCLOSED_U32_U8_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_STOP_SEC_CODE_SLOW
    #elif (EFX_CFG_INTERVALCLOSED_U32_U8_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_STOP_SEC_CODE_FAST
    #else
        #define EFX_STOP_SEC_CODE
    #endif
    #include "Efx_MemMap.h"
/*** EFX_CFG_INTERVALCLOSED_U32_U8_LOCATION ***/
#endif

/*********************************************************************************************************************/

/*** EFX_CFG_INTERVALLEFTOPEN_S32_U8_LOCATION ***/
#if (EFX_CFG_INTERVALLEFTOPEN_S32_U8_LOCATION != EFX_CFG_LOCATION_INLINE)
    #if (EFX_CFG_INTERVALLEFTOPEN_S32_U8_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_START_SEC_CODE
    #elif (EFX_CFG_INTERVALLEFTOPEN_S32_U8_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_START_SEC_CODE_SLOW
    #elif (EFX_CFG_INTERVALLEFTOPEN_S32_U8_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_START_SEC_CODE_FAST
    #else
        #define EFX_START_SEC_CODE
    #endif
    #include "Efx_MemMap.h"

    boolean Efx_IntervalLeftOpen_s32_u8(sint32 MinVal, sint32 InpVal, sint32 MaxVal)
    {
        return (Efx_Prv_IntervalLeftOpen_s32_u8_Inl(MinVal, InpVal, MaxVal));
    }

    #if (EFX_CFG_INTERVALLEFTOPEN_S32_U8_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_STOP_SEC_CODE
    #elif (EFX_CFG_INTERVALLEFTOPEN_S32_U8_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_STOP_SEC_CODE_SLOW
    #elif (EFX_CFG_INTERVALLEFTOPEN_S32_U8_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_STOP_SEC_CODE_FAST
    #else
        #define EFX_STOP_SEC_CODE
    #endif
    #include "Efx_MemMap.h"
/*** EFX_CFG_INTERVALLEFTOPEN_S32_U8_LOCATION ***/
#endif

/*********************************************************************************************************************/

/*** EFX_CFG_INTERVALLEFTOPEN_U32_U8_LOCATION ***/
#if (EFX_CFG_INTERVALLEFTOPEN_U32_U8_LOCATION != EFX_CFG_LOCATION_INLINE)
    #if (EFX_CFG_INTERVALLEFTOPEN_U32_U8_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_START_SEC_CODE
    #elif (EFX_CFG_INTERVALLEFTOPEN_U32_U8_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_START_SEC_CODE_SLOW
    #elif (EFX_CFG_INTERVALLEFTOPEN_U32_U8_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_START_SEC_CODE_FAST
    #else
        #define EFX_START_SEC_CODE
    #endif
    #include "Efx_MemMap.h"

    boolean Efx_IntervalLeftOpen_u32_u8(uint32 MinVal, uint32 InpVal, uint32 MaxVal)
    {
        return (Efx_Prv_IntervalLeftOpen_u32_u8_Inl(MinVal, InpVal, MaxVal));
    }

    #if (EFX_CFG_INTERVALLEFTOPEN_U32_U8_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_STOP_SEC_CODE
    #elif (EFX_CFG_INTERVALLEFTOPEN_U32_U8_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_STOP_SEC_CODE_SLOW
    #elif (EFX_CFG_INTERVALLEFTOPEN_U32_U8_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_STOP_SEC_CODE_FAST
    #else
        #define EFX_STOP_SEC_CODE
    #endif
    #include "Efx_MemMap.h"
/*** EFX_CFG_INTERVALLEFTOPEN_U32_U8_LOCATION ***/
#endif

/*********************************************************************************************************************/

/*** EFX_CFG_INTERVALOPEN_S32_U8_LOCATION ***/
#if (EFX_CFG_INTERVALOPEN_S32_U8_LOCATION != EFX_CFG_LOCATION_INLINE)
    #if (EFX_CFG_INTERVALOPEN_S32_U8_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_START_SEC_CODE
    #elif (EFX_CFG_INTERVALOPEN_S32_U8_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_START_SEC_CODE_SLOW
    #elif (EFX_CFG_INTERVALOPEN_S32_U8_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_START_SEC_CODE_FAST
    #else
        #define EFX_START_SEC_CODE
    #endif
    #include "Efx_MemMap.h"

    boolean Efx_IntervalOpen_s32_u8(sint32 MinVal, sint32 InpVal, sint32 MaxVal)
    {
        return (Efx_Prv_IntervalOpen_s32_u8_Inl(MinVal, InpVal, MaxVal));
    }

    #if (EFX_CFG_INTERVALOPEN_S32_U8_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_STOP_SEC_CODE
    #elif (EFX_CFG_INTERVALOPEN_S32_U8_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_STOP_SEC_CODE_SLOW
    #elif (EFX_CFG_INTERVALOPEN_S32_U8_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_STOP_SEC_CODE_FAST
    #else
        #define EFX_STOP_SEC_CODE
    #endif
    #include "Efx_MemMap.h"
/*** EFX_CFG_INTERVALOPEN_S32_U8_LOCATION ***/
#endif

/*********************************************************************************************************************/

/*** EFX_CFG_INTERVALOPEN_U32_U8_LOCATION ***/
#if (EFX_CFG_INTERVALOPEN_U32_U8_LOCATION != EFX_CFG_LOCATION_INLINE)
    #if (EFX_CFG_INTERVALOPEN_U32_U8_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_START_SEC_CODE
    #elif (EFX_CFG_INTERVALOPEN_U32_U8_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_START_SEC_CODE_SLOW
    #elif (EFX_CFG_INTERVALOPEN_U32_U8_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_START_SEC_CODE_FAST
    #else
        #define EFX_START_SEC_CODE
    #endif
    #include "Efx_MemMap.h"

    boolean Efx_IntervalOpen_u32_u8(uint32 MinVal, uint32 InpVal, uint32 MaxVal)
    {
        return (Efx_Prv_IntervalOpen_u32_u8_Inl(MinVal, InpVal, MaxVal));
    }

    #if (EFX_CFG_INTERVALOPEN_U32_U8_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_STOP_SEC_CODE
    #elif (EFX_CFG_INTERVALOPEN_U32_U8_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_STOP_SEC_CODE_SLOW
    #elif (EFX_CFG_INTERVALOPEN_U32_U8_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_STOP_SEC_CODE_FAST
    #else
        #define EFX_STOP_SEC_CODE
    #endif
    #include "Efx_MemMap.h"
/*** EFX_CFG_INTERVALOPEN_U32_U8_LOCATION ***/
#endif

/*********************************************************************************************************************/

/*** EFX_CFG_INTERVALRIGHTOPEN_S32_U8_LOCATION ***/
#if (EFX_CFG_INTERVALRIGHTOPEN_S32_U8_LOCATION != EFX_CFG_LOCATION_INLINE)
    #if (EFX_CFG_INTERVALRIGHTOPEN_S32_U8_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_START_SEC_CODE
    #elif (EFX_CFG_INTERVALRIGHTOPEN_S32_U8_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_START_SEC_CODE_SLOW
    #elif (EFX_CFG_INTERVALRIGHTOPEN_S32_U8_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_START_SEC_CODE_FAST
    #else
        #define EFX_START_SEC_CODE
    #endif
    #include "Efx_MemMap.h"

    boolean Efx_IntervalRightOpen_s32_u8(sint32 MinVal, sint32 InpVal, sint32 MaxVal)
    {
        return (Efx_Prv_IntervalRightOpen_s32_u8_Inl(MinVal, InpVal, MaxVal));
    }

    #if (EFX_CFG_INTERVALRIGHTOPEN_S32_U8_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_STOP_SEC_CODE
    #elif (EFX_CFG_INTERVALRIGHTOPEN_S32_U8_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_STOP_SEC_CODE_SLOW
    #elif (EFX_CFG_INTERVALRIGHTOPEN_S32_U8_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_STOP_SEC_CODE_FAST
    #else
        #define EFX_STOP_SEC_CODE
    #endif
    #include "Efx_MemMap.h"
/*** EFX_CFG_INTERVALRIGHTOPEN_S32_U8_LOCATION ***/
#endif

/*********************************************************************************************************************/

/*** EFX_CFG_INTERVALRIGHTOPEN_U32_U8_LOCATION ***/
#if (EFX_CFG_INTERVALRIGHTOPEN_U32_U8_LOCATION != EFX_CFG_LOCATION_INLINE)
    #if (EFX_CFG_INTERVALRIGHTOPEN_U32_U8_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_START_SEC_CODE
    #elif (EFX_CFG_INTERVALRIGHTOPEN_U32_U8_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_START_SEC_CODE_SLOW
    #elif (EFX_CFG_INTERVALRIGHTOPEN_U32_U8_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_START_SEC_CODE_FAST
    #else
        #define EFX_START_SEC_CODE
    #endif
    #include "Efx_MemMap.h"

    boolean Efx_IntervalRightOpen_u32_u8(uint32 MinVal, uint32 InpVal, uint32 MaxVal)
    {
        return (Efx_Prv_IntervalRightOpen_u32_u8_Inl(MinVal, InpVal, MaxVal));
    }

    #if (EFX_CFG_INTERVALRIGHTOPEN_U32_U8_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_STOP_SEC_CODE
    #elif (EFX_CFG_INTERVALRIGHTOPEN_U32_U8_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_STOP_SEC_CODE_SLOW
    #elif (EFX_CFG_INTERVALRIGHTOPEN_U32_U8_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_STOP_SEC_CODE_FAST
    #else
        #define EFX_STOP_SEC_CODE
    #endif
    #include "Efx_MemMap.h"
/*** EFX_CFG_INTERVALRIGHTOPEN_U32_U8_LOCATION ***/
#endif

/*********************************************************************************************************************/

/*** EFX_CFG_TYPELIMITER_S32_S16_LOCATION ***/
#if (EFX_CFG_TYPELIMITER_S32_S16_LOCATION != EFX_CFG_LOCATION_INLINE)
    #if (EFX_CFG_TYPELIMITER_S32_S16_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_START_SEC_CODE
    #elif (EFX_CFG_TYPELIMITER_S32_S16_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_START_SEC_CODE_SLOW
    #elif (EFX_CFG_TYPELIMITER_S32_S16_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_START_SEC_CODE_FAST
    #else
        #define EFX_START_SEC_CODE
    #endif
    #include "Efx_MemMap.h"

    sint16 Efx_TypeLimiter_s32_s16(sint32 Input_Val)
    {
        /*** EFX_CFG_OPTIMIZATION ***/
        #if ((EFX_CFG_OPTIMIZATION == EFX_CFG_TCCOMMON) || (EFX_CFG_OPTIMIZATION == EFX_CFG_TC27XX))
        return (rba_EfxTCCommon_Prv_TypeLimiter_s32_s16_Inl(Input_Val));
        #elif (EFX_CFG_OPTIMIZATION == EFX_CFG_MPCCUT2)
        return (rba_EfxMPCCut2_Prv_TypeLimiter_s32_s16_Inl(Input_Val));
        #elif (EFX_CFG_OPTIMIZATION == EFX_CFG_MPCCOMMON)
        return (rba_EfxMPCCommon_Prv_TypeLimiter_s32_s16_Inl(Input_Val));
        #else
        return (Efx_Prv_TypeLimiter_s32_s16_Inl(Input_Val));
        /*** EFX_CFG_OPTIMIZATION ***/
        #endif
    }

    #if (EFX_CFG_TYPELIMITER_S32_S16_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_STOP_SEC_CODE
    #elif (EFX_CFG_TYPELIMITER_S32_S16_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_STOP_SEC_CODE_SLOW
    #elif (EFX_CFG_TYPELIMITER_S32_S16_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_STOP_SEC_CODE_FAST
    #else
        #define EFX_STOP_SEC_CODE
    #endif
    #include "Efx_MemMap.h"
/*** EFX_CFG_TYPELIMITER_S32_S16_LOCATION ***/
#endif

/*********************************************************************************************************************/

/*** EFX_CFG_TYPELIMITER_S32_S8_LOCATION ***/
#if (EFX_CFG_TYPELIMITER_S32_S8_LOCATION != EFX_CFG_LOCATION_INLINE)
    #if (EFX_CFG_TYPELIMITER_S32_S8_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_START_SEC_CODE
    #elif (EFX_CFG_TYPELIMITER_S32_S8_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_START_SEC_CODE_SLOW
    #elif (EFX_CFG_TYPELIMITER_S32_S8_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_START_SEC_CODE_FAST
    #else
        #define EFX_START_SEC_CODE
    #endif
    #include "Efx_MemMap.h"

    sint8 Efx_TypeLimiter_s32_s8(sint32 Input_Val)
    {
        /*** EFX_CFG_OPTIMIZATION ***/
        #if ((EFX_CFG_OPTIMIZATION == EFX_CFG_TCCOMMON) || (EFX_CFG_OPTIMIZATION == EFX_CFG_TC27XX))
        return (rba_EfxTCCommon_Prv_TypeLimiter_s32_s8_Inl(Input_Val));
        #elif (EFX_CFG_OPTIMIZATION == EFX_CFG_MPCCUT2)
        return (rba_EfxMPCCut2_Prv_TypeLimiter_s32_s8_Inl(Input_Val));
        #elif (EFX_CFG_OPTIMIZATION == EFX_CFG_MPCCOMMON)
        return (rba_EfxMPCCommon_Prv_TypeLimiter_s32_s8_Inl(Input_Val));
        #else
        return (Efx_Prv_TypeLimiter_s32_s8_Inl(Input_Val));
        /*** EFX_CFG_OPTIMIZATION ***/
        #endif
    }

    #if (EFX_CFG_TYPELIMITER_S32_S8_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_STOP_SEC_CODE
    #elif (EFX_CFG_TYPELIMITER_S32_S8_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_STOP_SEC_CODE_SLOW
    #elif (EFX_CFG_TYPELIMITER_S32_S8_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_STOP_SEC_CODE_FAST
    #else
        #define EFX_STOP_SEC_CODE
    #endif
    #include "Efx_MemMap.h"
/*** EFX_CFG_TYPELIMITER_S32_S8_LOCATION ***/
#endif

/*********************************************************************************************************************/

/*** EFX_CFG_TYPELIMITER_S32_U16_LOCATION ***/
#if (EFX_CFG_TYPELIMITER_S32_U16_LOCATION != EFX_CFG_LOCATION_INLINE)
    #if (EFX_CFG_TYPELIMITER_S32_U16_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_START_SEC_CODE
    #elif (EFX_CFG_TYPELIMITER_S32_U16_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_START_SEC_CODE_SLOW
    #elif (EFX_CFG_TYPELIMITER_S32_U16_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_START_SEC_CODE_FAST
    #else
        #define EFX_START_SEC_CODE
    #endif
    #include "Efx_MemMap.h"

    uint16 Efx_TypeLimiter_s32_u16(sint32 Input_Val)
    {
        /*** EFX_CFG_OPTIMIZATION ***/
        #if ((EFX_CFG_OPTIMIZATION == EFX_CFG_TCCOMMON) || (EFX_CFG_OPTIMIZATION == EFX_CFG_TC27XX))
        return (rba_EfxTCCommon_Prv_TypeLimiter_s32_u16_Inl(Input_Val));
        #elif (EFX_CFG_OPTIMIZATION == EFX_CFG_MPCCUT2)
        return (rba_EfxMPCCut2_Prv_TypeLimiter_s32_u16_Inl(Input_Val));
        #elif (EFX_CFG_OPTIMIZATION == EFX_CFG_MPCCOMMON)
        return (rba_EfxMPCCommon_Prv_TypeLimiter_s32_u16_Inl(Input_Val));
        #else
        return (Efx_Prv_TypeLimiter_s32_u16_Inl(Input_Val));
        /*** EFX_CFG_OPTIMIZATION ***/
        #endif
    }

    #if (EFX_CFG_TYPELIMITER_S32_U16_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_STOP_SEC_CODE
    #elif (EFX_CFG_TYPELIMITER_S32_U16_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_STOP_SEC_CODE_SLOW
    #elif (EFX_CFG_TYPELIMITER_S32_U16_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_STOP_SEC_CODE_FAST
    #else
        #define EFX_STOP_SEC_CODE
    #endif
    #include "Efx_MemMap.h"
/*** EFX_CFG_TYPELIMITER_S32_U16_LOCATION ***/
#endif

/*********************************************************************************************************************/

/*** EFX_CFG_TYPELIMITER_S32_U32_LOCATION ***/
#if (EFX_CFG_TYPELIMITER_S32_U32_LOCATION != EFX_CFG_LOCATION_INLINE)
    #if (EFX_CFG_TYPELIMITER_S32_U32_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_START_SEC_CODE
    #elif (EFX_CFG_TYPELIMITER_S32_U32_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_START_SEC_CODE_SLOW
    #elif (EFX_CFG_TYPELIMITER_S32_U32_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_START_SEC_CODE_FAST
    #else
        #define EFX_START_SEC_CODE
    #endif
    #include "Efx_MemMap.h"

    uint32 Efx_TypeLimiter_s32_u32(sint32 Input_Val)
    {
        /*** EFX_CFG_OPTIMIZATION ***/
        #if ((EFX_CFG_OPTIMIZATION == EFX_CFG_TCCOMMON) || (EFX_CFG_OPTIMIZATION == EFX_CFG_TC27XX))
        return (rba_EfxTCCommon_Prv_TypeLimiter_s32_u32_Inl(Input_Val));
        #elif (EFX_CFG_OPTIMIZATION == EFX_CFG_MPCCUT2)
        return (rba_EfxMPCCut2_Prv_TypeLimiter_s32_u32_Inl(Input_Val));
        #elif (EFX_CFG_OPTIMIZATION == EFX_CFG_MPCCOMMON)
        return (rba_EfxMPCCommon_Prv_TypeLimiter_s32_u32_Inl(Input_Val));
        #else
        return (Efx_Prv_TypeLimiter_s32_u32_Inl(Input_Val));
        /*** EFX_CFG_OPTIMIZATION ***/
        #endif
    }

    #if (EFX_CFG_TYPELIMITER_S32_U32_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_STOP_SEC_CODE
    #elif (EFX_CFG_TYPELIMITER_S32_U32_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_STOP_SEC_CODE_SLOW
    #elif (EFX_CFG_TYPELIMITER_S32_U32_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_STOP_SEC_CODE_FAST
    #else
        #define EFX_STOP_SEC_CODE
    #endif
    #include "Efx_MemMap.h"
/*** EFX_CFG_TYPELIMITER_S32_U32_LOCATION ***/
#endif

/*********************************************************************************************************************/

/*** EFX_CFG_TYPELIMITER_S32_U8_LOCATION ***/
#if (EFX_CFG_TYPELIMITER_S32_U8_LOCATION != EFX_CFG_LOCATION_INLINE)
    #if (EFX_CFG_TYPELIMITER_S32_U8_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_START_SEC_CODE
    #elif (EFX_CFG_TYPELIMITER_S32_U8_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_START_SEC_CODE_SLOW
    #elif (EFX_CFG_TYPELIMITER_S32_U8_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_START_SEC_CODE_FAST
    #else
        #define EFX_START_SEC_CODE
    #endif
    #include "Efx_MemMap.h"

    uint8 Efx_TypeLimiter_s32_u8(sint32 Input_Val)
    {
        /*** EFX_CFG_OPTIMIZATION ***/
        #if ((EFX_CFG_OPTIMIZATION == EFX_CFG_TCCOMMON) || (EFX_CFG_OPTIMIZATION == EFX_CFG_TC27XX))
        return (rba_EfxTCCommon_Prv_TypeLimiter_s32_u8_Inl(Input_Val));
        #elif (EFX_CFG_OPTIMIZATION == EFX_CFG_MPCCUT2)
        return (rba_EfxMPCCut2_Prv_TypeLimiter_s32_u8_Inl(Input_Val));
        #elif (EFX_CFG_OPTIMIZATION == EFX_CFG_MPCCOMMON)
        return (rba_EfxMPCCommon_Prv_TypeLimiter_s32_u8_Inl(Input_Val));
        #else
        return (Efx_Prv_TypeLimiter_s32_u8_Inl(Input_Val));
        /*** EFX_CFG_OPTIMIZATION ***/
        #endif
    }

    #if (EFX_CFG_TYPELIMITER_S32_U8_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_STOP_SEC_CODE
    #elif (EFX_CFG_TYPELIMITER_S32_U8_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_STOP_SEC_CODE_SLOW
    #elif (EFX_CFG_TYPELIMITER_S32_U8_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_STOP_SEC_CODE_FAST
    #else
        #define EFX_STOP_SEC_CODE
    #endif
    #include "Efx_MemMap.h"
/*** EFX_CFG_TYPELIMITER_S32_U8_LOCATION ***/
#endif

/*********************************************************************************************************************/

/*** EFX_CFG_TYPELIMITER_U32_S16_LOCATION ***/
#if (EFX_CFG_TYPELIMITER_U32_S16_LOCATION != EFX_CFG_LOCATION_INLINE)
    #if (EFX_CFG_TYPELIMITER_U32_S16_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_START_SEC_CODE
    #elif (EFX_CFG_TYPELIMITER_U32_S16_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_START_SEC_CODE_SLOW
    #elif (EFX_CFG_TYPELIMITER_U32_S16_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_START_SEC_CODE_FAST
    #else
        #define EFX_START_SEC_CODE
    #endif
    #include "Efx_MemMap.h"

    sint16 Efx_TypeLimiter_u32_s16(uint32 Input_Val)
    {
        /*** EFX_CFG_OPTIMIZATION ***/
        #if ((EFX_CFG_OPTIMIZATION == EFX_CFG_TCCOMMON) || (EFX_CFG_OPTIMIZATION == EFX_CFG_TC27XX))
        return (rba_EfxTCCommon_Prv_TypeLimiter_u32_s16_Inl(Input_Val));
        #elif (EFX_CFG_OPTIMIZATION == EFX_CFG_MPCCUT2)
        return (rba_EfxMPCCut2_Prv_TypeLimiter_u32_s16_Inl(Input_Val));
        #elif (EFX_CFG_OPTIMIZATION == EFX_CFG_MPCCOMMON)
        return (rba_EfxMPCCommon_Prv_TypeLimiter_u32_s16_Inl(Input_Val));
        #else
        return (Efx_Prv_TypeLimiter_u32_s16_Inl(Input_Val));
        /*** EFX_CFG_OPTIMIZATION ***/
        #endif
    }

    #if (EFX_CFG_TYPELIMITER_U32_S16_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_STOP_SEC_CODE
    #elif (EFX_CFG_TYPELIMITER_U32_S16_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_STOP_SEC_CODE_SLOW
    #elif (EFX_CFG_TYPELIMITER_U32_S16_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_STOP_SEC_CODE_FAST
    #else
        #define EFX_STOP_SEC_CODE
    #endif
    #include "Efx_MemMap.h"
/*** EFX_CFG_TYPELIMITER_U32_S16_LOCATION ***/
#endif

/*********************************************************************************************************************/

/*** EFX_CFG_TYPELIMITER_U32_S32_LOCATION ***/
#if (EFX_CFG_TYPELIMITER_U32_S32_LOCATION != EFX_CFG_LOCATION_INLINE)
    #if (EFX_CFG_TYPELIMITER_U32_S32_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_START_SEC_CODE
    #elif (EFX_CFG_TYPELIMITER_U32_S32_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_START_SEC_CODE_SLOW
    #elif (EFX_CFG_TYPELIMITER_U32_S32_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_START_SEC_CODE_FAST
    #else
        #define EFX_START_SEC_CODE
    #endif
    #include "Efx_MemMap.h"

    sint32 Efx_TypeLimiter_u32_s32(uint32 Input_Val)
    {
        /*** EFX_CFG_OPTIMIZATION ***/
        #if ((EFX_CFG_OPTIMIZATION == EFX_CFG_TCCOMMON) || (EFX_CFG_OPTIMIZATION == EFX_CFG_TC27XX))
        return (rba_EfxTCCommon_Prv_TypeLimiter_u32_s32_Inl(Input_Val));
        #elif (EFX_CFG_OPTIMIZATION == EFX_CFG_MPCCUT2)
        return (rba_EfxMPCCut2_Prv_TypeLimiter_u32_s32_Inl(Input_Val));
        #elif (EFX_CFG_OPTIMIZATION == EFX_CFG_MPCCOMMON)
        return (rba_EfxMPCCommon_Prv_TypeLimiter_u32_s32_Inl(Input_Val));
        #else
        return (Efx_Prv_TypeLimiter_u32_s32_Inl(Input_Val));
        /*** EFX_CFG_OPTIMIZATION ***/
        #endif
    }

    #if (EFX_CFG_TYPELIMITER_U32_S32_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_STOP_SEC_CODE
    #elif (EFX_CFG_TYPELIMITER_U32_S32_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_STOP_SEC_CODE_SLOW
    #elif (EFX_CFG_TYPELIMITER_U32_S32_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_STOP_SEC_CODE_FAST
    #else
        #define EFX_STOP_SEC_CODE
    #endif
    #include "Efx_MemMap.h"
/*** EFX_CFG_TYPELIMITER_U32_S32_LOCATION ***/
#endif

/*********************************************************************************************************************/

/*** EFX_CFG_TYPELIMITER_U32_S8_LOCATION ***/
#if (EFX_CFG_TYPELIMITER_U32_S8_LOCATION != EFX_CFG_LOCATION_INLINE)
    #if (EFX_CFG_TYPELIMITER_U32_S8_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_START_SEC_CODE
    #elif (EFX_CFG_TYPELIMITER_U32_S8_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_START_SEC_CODE_SLOW
    #elif (EFX_CFG_TYPELIMITER_U32_S8_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_START_SEC_CODE_FAST
    #else
        #define EFX_START_SEC_CODE
    #endif
    #include "Efx_MemMap.h"

    sint8 Efx_TypeLimiter_u32_s8(uint32 Input_Val)
    {
        /*** EFX_CFG_OPTIMIZATION ***/
        #if ((EFX_CFG_OPTIMIZATION == EFX_CFG_TCCOMMON) || (EFX_CFG_OPTIMIZATION == EFX_CFG_TC27XX))
        return (rba_EfxTCCommon_Prv_TypeLimiter_u32_s8_Inl(Input_Val));
        #elif (EFX_CFG_OPTIMIZATION == EFX_CFG_MPCCUT2)
        return (rba_EfxMPCCut2_Prv_TypeLimiter_u32_s8_Inl(Input_Val));
        #elif (EFX_CFG_OPTIMIZATION == EFX_CFG_MPCCOMMON)
        return (rba_EfxMPCCommon_Prv_TypeLimiter_u32_s8_Inl(Input_Val));
        #else
        return (Efx_Prv_TypeLimiter_u32_s8_Inl(Input_Val));
        /*** EFX_CFG_OPTIMIZATION ***/
        #endif
    }

    #if (EFX_CFG_TYPELIMITER_U32_S8_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_STOP_SEC_CODE
    #elif (EFX_CFG_TYPELIMITER_U32_S8_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_STOP_SEC_CODE_SLOW
    #elif (EFX_CFG_TYPELIMITER_U32_S8_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_STOP_SEC_CODE_FAST
    #else
        #define EFX_STOP_SEC_CODE
    #endif
    #include "Efx_MemMap.h"
/*** EFX_CFG_TYPELIMITER_U32_S8_LOCATION ***/
#endif

/*********************************************************************************************************************/

/*** EFX_CFG_TYPELIMITER_U32_U16_LOCATION ***/
#if (EFX_CFG_TYPELIMITER_U32_U16_LOCATION != EFX_CFG_LOCATION_INLINE)
    #if (EFX_CFG_TYPELIMITER_U32_U16_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_START_SEC_CODE
    #elif (EFX_CFG_TYPELIMITER_U32_U16_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_START_SEC_CODE_SLOW
    #elif (EFX_CFG_TYPELIMITER_U32_U16_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_START_SEC_CODE_FAST
    #else
        #define EFX_START_SEC_CODE
    #endif
    #include "Efx_MemMap.h"

    uint16 Efx_TypeLimiter_u32_u16(uint32 Input_Val)
    {
        /*** EFX_CFG_OPTIMIZATION ***/
        #if ((EFX_CFG_OPTIMIZATION == EFX_CFG_TCCOMMON) || (EFX_CFG_OPTIMIZATION == EFX_CFG_TC27XX))
        return (rba_EfxTCCommon_Prv_TypeLimiter_u32_u16_Inl(Input_Val));
        #elif (EFX_CFG_OPTIMIZATION == EFX_CFG_MPCCUT2)
        return (rba_EfxMPCCut2_Prv_TypeLimiter_u32_u16_Inl(Input_Val));
        #elif (EFX_CFG_OPTIMIZATION == EFX_CFG_MPCCOMMON)
        return (rba_EfxMPCCommon_Prv_TypeLimiter_u32_u16_Inl(Input_Val));
        #else
        return (Efx_Prv_TypeLimiter_u32_u16_Inl(Input_Val));
        /*** EFX_CFG_OPTIMIZATION ***/
        #endif
    }

    #if (EFX_CFG_TYPELIMITER_U32_U16_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_STOP_SEC_CODE
    #elif (EFX_CFG_TYPELIMITER_U32_U16_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_STOP_SEC_CODE_SLOW
    #elif (EFX_CFG_TYPELIMITER_U32_U16_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_STOP_SEC_CODE_FAST
    #else
        #define EFX_STOP_SEC_CODE
    #endif
    #include "Efx_MemMap.h"
/*** EFX_CFG_TYPELIMITER_U32_U16_LOCATION ***/
#endif

/*********************************************************************************************************************/

/*** EFX_CFG_TYPELIMITER_U32_U8_LOCATION ***/
#if (EFX_CFG_TYPELIMITER_U32_U8_LOCATION != EFX_CFG_LOCATION_INLINE)
    #if (EFX_CFG_TYPELIMITER_U32_U8_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_START_SEC_CODE
    #elif (EFX_CFG_TYPELIMITER_U32_U8_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_START_SEC_CODE_SLOW
    #elif (EFX_CFG_TYPELIMITER_U32_U8_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_START_SEC_CODE_FAST
    #else
        #define EFX_START_SEC_CODE
    #endif
    #include "Efx_MemMap.h"

    uint8 Efx_TypeLimiter_u32_u8(uint32 Input_Val)
    {
        /*** EFX_CFG_OPTIMIZATION ***/
        #if ((EFX_CFG_OPTIMIZATION == EFX_CFG_TCCOMMON) || (EFX_CFG_OPTIMIZATION == EFX_CFG_TC27XX))
        return (rba_EfxTCCommon_Prv_TypeLimiter_u32_u8_Inl(Input_Val));
        #elif (EFX_CFG_OPTIMIZATION == EFX_CFG_MPCCUT2)
        return (rba_EfxMPCCut2_Prv_TypeLimiter_u32_u8_Inl(Input_Val));
        #elif (EFX_CFG_OPTIMIZATION == EFX_CFG_MPCCOMMON)
        return (rba_EfxMPCCommon_Prv_TypeLimiter_u32_u8_Inl(Input_Val));
        #else
        return (Efx_Prv_TypeLimiter_u32_u8_Inl(Input_Val));
        /*** EFX_CFG_OPTIMIZATION ***/
        #endif
    }

    #if (EFX_CFG_TYPELIMITER_U32_U8_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_STOP_SEC_CODE
    #elif (EFX_CFG_TYPELIMITER_U32_U8_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_STOP_SEC_CODE_SLOW
    #elif (EFX_CFG_TYPELIMITER_U32_U8_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_STOP_SEC_CODE_FAST
    #else
        #define EFX_STOP_SEC_CODE
    #endif
    #include "Efx_MemMap.h"
/*** EFX_CFG_TYPELIMITER_U32_U8_LOCATION ***/
#endif

/*********************************************************************************************************************/

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.9.1.0; 0     02.04.2015 MRE1COB
 *   Patch for CChecker run
 * 
 * AR40.7.0.0; 0     10.01.2014 MRE1COB
 *   Configuration for Cut2 Controller Added
 * 
 * AR40.6.0.0; 0     16.07.2013 MRE1COB
 *   checkin
 * 
 * AR40.5.0.0; 0     14.12.2012 VKA2FE
 *   Extended Fixed Point Routines Library
 * 
 * AR40.4.0.0; 0     29.06.2012 AFL8FE
 *   Extended Fixed Point Routines Library
 * 
 * AR40.1.0.0; 0     29.07.2011 VKA2FE
 *   Extended Fixed Point Routines Library
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

