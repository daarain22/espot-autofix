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
 * $Name______:Mfx_MulShRight_s16s16u8_u16$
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

/*** MFX_CFG_MULSHRIGHT_S16S16U8_U16_LOCATION ***/
#if (MFX_CFG_MULSHRIGHT_S16S16U8_U16_LOCATION != MFX_CFG_LOCATION_INLINE)
    #if (MFX_CFG_MULSHRIGHT_S16S16U8_U16_LOCATION == MFX_CFG_LOCATION_NORMAL)
        #define MFX_START_SEC_CODE
    #elif (MFX_CFG_MULSHRIGHT_S16S16U8_U16_LOCATION == MFX_CFG_LOCATION_SLOW)
        #define MFX_START_SEC_CODE_SLOW
    #elif (MFX_CFG_MULSHRIGHT_S16S16U8_U16_LOCATION == MFX_CFG_LOCATION_FAST)
        #define MFX_START_SEC_CODE_FAST
    #else
        #define MFX_START_SEC_CODE
    #endif
    #include "Mfx_MemMap.h"

    uint16 Mfx_MulShRight_s16s16u8_u16(sint16 x_value, sint16 y_value, uint8 shift)
    {
        /*** MFX_CFG_OPTIMIZATION ***/
        #if ((MFX_CFG_OPTIMIZATION == MFX_CFG_TCCOMMON) || (MFX_CFG_OPTIMIZATION == MFX_CFG_TC27XX))
        return (rba_MfxTCCommon_Prv_MulShRight_s16s16u8_u16_Inl(x_value, y_value, shift));
        #elif (MFX_CFG_OPTIMIZATION == MFX_CFG_MPCCUT2)
        return (rba_MfxMPCCut2_Prv_MulShRight_s16s16u8_u16_Inl(x_value, y_value, shift));
        #elif (MFX_CFG_OPTIMIZATION == MFX_CFG_MPCCOMMON)
        return (rba_MfxMPCCommon_Prv_MulShRight_s16s16u8_u16_Inl(x_value, y_value, shift));
        #else
        return (Mfx_Prv_MulShRight_s16s16u8_u16_Inl(x_value, y_value, shift));
        /*** MFX_CFG_OPTIMIZATION ***/
        #endif
    }

    #if (MFX_CFG_MULSHRIGHT_S16S16U8_U16_LOCATION == MFX_CFG_LOCATION_NORMAL)
        #define MFX_STOP_SEC_CODE
    #elif (MFX_CFG_MULSHRIGHT_S16S16U8_U16_LOCATION == MFX_CFG_LOCATION_SLOW)
        #define MFX_STOP_SEC_CODE_SLOW
    #elif (MFX_CFG_MULSHRIGHT_S16S16U8_U16_LOCATION == MFX_CFG_LOCATION_FAST)
        #define MFX_STOP_SEC_CODE_FAST
    #else
        #define MFX_STOP_SEC_CODE
    #endif
    #include "Mfx_MemMap.h"
/*** MFX_CFG_MULSHRIGHT_S16S16U8_U16_LOCATION ***/
#endif

/*********************************************************************************************************************/

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.9.1.0; 0     02.04.2015 MRE1COB
 *   Patch for CChecker run
 * 
 * AR40.7.3.0; 0     20.06.2014 MRE1COB
 *   Configuration for MPCCommon 
 *     and MPCCut added
 * 
 * AR40.7.0.0; 0     10.01.2014 MRE1COB
 *   Configuration for Cut2 Controller Added
 * 
 * AR40.6.0.0; 0     16.07.2013 MRE1COB
 *   Checkin
 * 
 * AR40.5.0.0; 0     14.12.2012 VKA2FE
 *   Fixed Point Math Routines Library
 * 
 * AR40.4.0.0; 0     29.06.2012 VKA2FE
 *   Fixed Point Math Routines Library
 * 
 * AR40.2.0.0; 0     09.08.2011 VKA2FE
 *   Fixed Point Math Routines Library
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

