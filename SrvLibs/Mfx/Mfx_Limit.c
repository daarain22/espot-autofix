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
 * $Namespace_:\Comp\Mfx$
 * $Class_____:C$
 * $Name______:Mfx_Limit$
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

#include "Mfx.h"


/*
 **********************************************************************************************************************
 * Implementation
 **********************************************************************************************************************
 */

/*** MFX_CFG_LIMIT_S16_LOCATION ***/
#if (MFX_CFG_LIMIT_S16_LOCATION != MFX_CFG_LOCATION_INLINE)
    #if (MFX_CFG_LIMIT_S16_LOCATION == MFX_CFG_LOCATION_NORMAL)
        #define MFX_START_SEC_CODE
    #elif (MFX_CFG_LIMIT_S16_LOCATION == MFX_CFG_LOCATION_SLOW)
        #define MFX_START_SEC_CODE_SLOW
    #elif (MFX_CFG_LIMIT_S16_LOCATION == MFX_CFG_LOCATION_FAST)
        #define MFX_START_SEC_CODE_FAST
    #else
        #define MFX_START_SEC_CODE
    #endif
    #include "Mfx_MemMap.h"

    sint16 Mfx_Limit_s16(sint16 value, sint16 min_value, sint16 max_value)
    {
        return (Mfx_Prv_Limit_s16_Inl(value, min_value, max_value));
    }

    #if (MFX_CFG_LIMIT_S16_LOCATION == MFX_CFG_LOCATION_NORMAL)
        #define MFX_STOP_SEC_CODE
    #elif (MFX_CFG_LIMIT_S16_LOCATION == MFX_CFG_LOCATION_SLOW)
        #define MFX_STOP_SEC_CODE_SLOW
    #elif (MFX_CFG_LIMIT_S16_LOCATION == MFX_CFG_LOCATION_FAST)
        #define MFX_STOP_SEC_CODE_FAST
    #else
        #define MFX_STOP_SEC_CODE
    #endif
    #include "Mfx_MemMap.h"
/*** MFX_CFG_LIMIT_S16_LOCATION ***/
#endif

/*********************************************************************************************************************/

/*** MFX_CFG_LIMIT_S32_LOCATION ***/
#if (MFX_CFG_LIMIT_S32_LOCATION != MFX_CFG_LOCATION_INLINE)
    #if (MFX_CFG_LIMIT_S32_LOCATION == MFX_CFG_LOCATION_NORMAL)
        #define MFX_START_SEC_CODE
    #elif (MFX_CFG_LIMIT_S32_LOCATION == MFX_CFG_LOCATION_SLOW)
        #define MFX_START_SEC_CODE_SLOW
    #elif (MFX_CFG_LIMIT_S32_LOCATION == MFX_CFG_LOCATION_FAST)
        #define MFX_START_SEC_CODE_FAST
    #else
        #define MFX_START_SEC_CODE
    #endif
    #include "Mfx_MemMap.h"

    sint32 Mfx_Limit_s32(sint32 value, sint32 min_value, sint32 max_value)
    {
        return (Mfx_Prv_Limit_s32_Inl(value, min_value, max_value));
    }

    #if (MFX_CFG_LIMIT_S32_LOCATION == MFX_CFG_LOCATION_NORMAL)
        #define MFX_STOP_SEC_CODE
    #elif (MFX_CFG_LIMIT_S32_LOCATION == MFX_CFG_LOCATION_SLOW)
        #define MFX_STOP_SEC_CODE_SLOW
    #elif (MFX_CFG_LIMIT_S32_LOCATION == MFX_CFG_LOCATION_FAST)
        #define MFX_STOP_SEC_CODE_FAST
    #else
        #define MFX_STOP_SEC_CODE
    #endif
    #include "Mfx_MemMap.h"
/*** MFX_CFG_LIMIT_S32_LOCATION ***/
#endif

/*********************************************************************************************************************/

/*** MFX_CFG_LIMIT_S8_LOCATION ***/
#if (MFX_CFG_LIMIT_S8_LOCATION != MFX_CFG_LOCATION_INLINE)
    #if (MFX_CFG_LIMIT_S8_LOCATION == MFX_CFG_LOCATION_NORMAL)
        #define MFX_START_SEC_CODE
    #elif (MFX_CFG_LIMIT_S8_LOCATION == MFX_CFG_LOCATION_SLOW)
        #define MFX_START_SEC_CODE_SLOW
    #elif (MFX_CFG_LIMIT_S8_LOCATION == MFX_CFG_LOCATION_FAST)
        #define MFX_START_SEC_CODE_FAST
    #else
        #define MFX_START_SEC_CODE
    #endif
    #include "Mfx_MemMap.h"

    sint8 Mfx_Limit_s8(sint8 value, sint8 min_value, sint8 max_value)
    {
        return (Mfx_Prv_Limit_s8_Inl(value, min_value, max_value));
    }

    #if (MFX_CFG_LIMIT_S8_LOCATION == MFX_CFG_LOCATION_NORMAL)
        #define MFX_STOP_SEC_CODE
    #elif (MFX_CFG_LIMIT_S8_LOCATION == MFX_CFG_LOCATION_SLOW)
        #define MFX_STOP_SEC_CODE_SLOW
    #elif (MFX_CFG_LIMIT_S8_LOCATION == MFX_CFG_LOCATION_FAST)
        #define MFX_STOP_SEC_CODE_FAST
    #else
        #define MFX_STOP_SEC_CODE
    #endif
    #include "Mfx_MemMap.h"
/*** MFX_CFG_LIMIT_S8_LOCATION ***/
#endif

/*********************************************************************************************************************/

/*** MFX_CFG_LIMIT_U16_LOCATION ***/
#if (MFX_CFG_LIMIT_U16_LOCATION != MFX_CFG_LOCATION_INLINE)
    #if (MFX_CFG_LIMIT_U16_LOCATION == MFX_CFG_LOCATION_NORMAL)
        #define MFX_START_SEC_CODE
    #elif (MFX_CFG_LIMIT_U16_LOCATION == MFX_CFG_LOCATION_SLOW)
        #define MFX_START_SEC_CODE_SLOW
    #elif (MFX_CFG_LIMIT_U16_LOCATION == MFX_CFG_LOCATION_FAST)
        #define MFX_START_SEC_CODE_FAST
    #else
        #define MFX_START_SEC_CODE
    #endif
    #include "Mfx_MemMap.h"

    uint16 Mfx_Limit_u16(uint16 value, uint16 min_value, uint16 max_value)
    {
        return (Mfx_Prv_Limit_u16_Inl(value, min_value, max_value));
    }

    #if (MFX_CFG_LIMIT_U16_LOCATION == MFX_CFG_LOCATION_NORMAL)
        #define MFX_STOP_SEC_CODE
    #elif (MFX_CFG_LIMIT_U16_LOCATION == MFX_CFG_LOCATION_SLOW)
        #define MFX_STOP_SEC_CODE_SLOW
    #elif (MFX_CFG_LIMIT_U16_LOCATION == MFX_CFG_LOCATION_FAST)
        #define MFX_STOP_SEC_CODE_FAST
    #else
        #define MFX_STOP_SEC_CODE
    #endif
    #include "Mfx_MemMap.h"
/*** MFX_CFG_LIMIT_U16_LOCATION ***/
#endif

/*********************************************************************************************************************/

/*** MFX_CFG_LIMIT_U32_LOCATION ***/
#if (MFX_CFG_LIMIT_U32_LOCATION != MFX_CFG_LOCATION_INLINE)
    #if (MFX_CFG_LIMIT_U32_LOCATION == MFX_CFG_LOCATION_NORMAL)
        #define MFX_START_SEC_CODE
    #elif (MFX_CFG_LIMIT_U32_LOCATION == MFX_CFG_LOCATION_SLOW)
        #define MFX_START_SEC_CODE_SLOW
    #elif (MFX_CFG_LIMIT_U32_LOCATION == MFX_CFG_LOCATION_FAST)
        #define MFX_START_SEC_CODE_FAST
    #else
        #define MFX_START_SEC_CODE
    #endif
    #include "Mfx_MemMap.h"

    uint32 Mfx_Limit_u32(uint32 value, uint32 min_value, uint32 max_value)
    {
        return (Mfx_Prv_Limit_u32_Inl(value, min_value, max_value));
    }

    #if (MFX_CFG_LIMIT_U32_LOCATION == MFX_CFG_LOCATION_NORMAL)
        #define MFX_STOP_SEC_CODE
    #elif (MFX_CFG_LIMIT_U32_LOCATION == MFX_CFG_LOCATION_SLOW)
        #define MFX_STOP_SEC_CODE_SLOW
    #elif (MFX_CFG_LIMIT_U32_LOCATION == MFX_CFG_LOCATION_FAST)
        #define MFX_STOP_SEC_CODE_FAST
    #else
        #define MFX_STOP_SEC_CODE
    #endif
    #include "Mfx_MemMap.h"
/*** MFX_CFG_LIMIT_U32_LOCATION ***/
#endif

/*********************************************************************************************************************/

/*** MFX_CFG_LIMIT_U8_LOCATION ***/
#if (MFX_CFG_LIMIT_U8_LOCATION != MFX_CFG_LOCATION_INLINE)
    #if (MFX_CFG_LIMIT_U8_LOCATION == MFX_CFG_LOCATION_NORMAL)
        #define MFX_START_SEC_CODE
    #elif (MFX_CFG_LIMIT_U8_LOCATION == MFX_CFG_LOCATION_SLOW)
        #define MFX_START_SEC_CODE_SLOW
    #elif (MFX_CFG_LIMIT_U8_LOCATION == MFX_CFG_LOCATION_FAST)
        #define MFX_START_SEC_CODE_FAST
    #else
        #define MFX_START_SEC_CODE
    #endif
    #include "Mfx_MemMap.h"

    uint8 Mfx_Limit_u8(uint8 value, uint8 min_value, uint8 max_value)
    {
        return (Mfx_Prv_Limit_u8_Inl(value, min_value, max_value));
    }

    #if (MFX_CFG_LIMIT_U8_LOCATION == MFX_CFG_LOCATION_NORMAL)
        #define MFX_STOP_SEC_CODE
    #elif (MFX_CFG_LIMIT_U8_LOCATION == MFX_CFG_LOCATION_SLOW)
        #define MFX_STOP_SEC_CODE_SLOW
    #elif (MFX_CFG_LIMIT_U8_LOCATION == MFX_CFG_LOCATION_FAST)
        #define MFX_STOP_SEC_CODE_FAST
    #else
        #define MFX_STOP_SEC_CODE
    #endif
    #include "Mfx_MemMap.h"
/*** MFX_CFG_LIMIT_U8_LOCATION ***/
#endif

/*********************************************************************************************************************/

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.9.1.0; 0     02.04.2015 MRE1COB
 *   Patch for CChecker run
 * 
 * AR40.6.0.0; 0     16.07.2013 MRE1COB
 *   Checkin
 * 
 * AR40.4.0.0; 0     29.06.2012 VKA2FE
 *   Fixed Point Math Routines Library
 * 
 * AR40.1.0.0; 0     29.07.2011 VKA2FE
 *   Fixed Point Math Routines Library
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

