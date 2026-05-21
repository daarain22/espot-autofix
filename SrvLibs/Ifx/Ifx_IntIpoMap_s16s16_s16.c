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
 * $Namespace_:\Comp\Ifx$
 * $Class_____:C$
 * $Name______:Ifx_IntIpoMap_s16s16_s16$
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

#include "Ifx.h"


/*
 **********************************************************************************************************************
 * Implementation
 **********************************************************************************************************************
 */

/*** IFX_CFG_INTIPOMAP_S16S16_S16_LOCATION ***/
#if (IFX_CFG_INTIPOMAP_S16S16_S16_LOCATION != IFX_CFG_LOCATION_INLINE)
    #if (IFX_CFG_INTIPOMAP_S16S16_S16_LOCATION == IFX_CFG_LOCATION_NORMAL)
        #define IFX_START_SEC_CODE
    #elif (IFX_CFG_INTIPOMAP_S16S16_S16_LOCATION == IFX_CFG_LOCATION_SLOW)
        #define IFX_START_SEC_CODE_SLOW
    #elif (IFX_CFG_INTIPOMAP_S16S16_S16_LOCATION == IFX_CFG_LOCATION_FAST)
        #define IFX_START_SEC_CODE_FAST
    #else
        #define IFX_START_SEC_CODE
    #endif
    #include "Ifx_MemMap.h"

    sint16 Ifx_IntIpoMap_s16s16_s16(sint16 Xin, sint16 Yin, sint16 Nx, sint16 Ny, const sint16* X_array, 
                                    const sint16* Y_array, const sint16* Val_array)
    {
        /*** IFX_CFG_OPTIMIZATION ***/
        #if ((IFX_CFG_OPTIMIZATION == IFX_CFG_TCCOMMON) || (IFX_CFG_OPTIMIZATION == IFX_CFG_TC27XX))
        return (rba_IfxTCCommon_Prv_IntIpoMap_s16s16_s16_Inl(Xin, Yin, Nx, Ny, X_array, Y_array, Val_array));
        #elif ((IFX_CFG_OPTIMIZATION == IFX_CFG_MPCCOMMON) || (IFX_CFG_OPTIMIZATION == IFX_CFG_MPCCUT2))
        return (rba_IfxMPCCommon_Prv_IntIpoMap_s16s16_s16_Inl(Xin, Yin, Nx, Ny, X_array, Y_array, Val_array));
        #else
        return (Ifx_Prv_IntIpoMap_s16s16_s16_Inl(Xin, Yin, Nx, Ny, X_array, Y_array, Val_array));
        /*** IFX_CFG_OPTIMIZATION ***/
        #endif
    }

    #if (IFX_CFG_INTIPOMAP_S16S16_S16_LOCATION == IFX_CFG_LOCATION_NORMAL)
        #define IFX_STOP_SEC_CODE
    #elif (IFX_CFG_INTIPOMAP_S16S16_S16_LOCATION == IFX_CFG_LOCATION_SLOW)
        #define IFX_STOP_SEC_CODE_SLOW
    #elif (IFX_CFG_INTIPOMAP_S16S16_S16_LOCATION == IFX_CFG_LOCATION_FAST)
        #define IFX_STOP_SEC_CODE_FAST
    #else
        #define IFX_STOP_SEC_CODE
    #endif
    #include "Ifx_MemMap.h"
/*** IFX_CFG_INTIPOMAP_S16S16_S16_LOCATION ***/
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
 * AR40.5.0.0; 1     08.01.2013 VKA2FE
 *   Fixed Point In-terpolation Routines Library
 * 
 * AR40.5.0.0; 0     14.12.2012 VKA2FE
 *   Fixed Point In-terpolation Routines Library
 * 
 * AR40.4.0.0; 0     29.06.2012 AFL8FE
 *   Fixed Point In-terpolation Routines Library
 * 
 * AR40.1.0.0; 0     29.07.2011 VKA2FE
 *   Fixed Point In-terpolation Routines Library
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

