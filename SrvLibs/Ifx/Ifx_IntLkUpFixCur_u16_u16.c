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
 * $Name______:Ifx_IntLkUpFixCur_u16_u16$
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

/*** IFX_CFG_INTLKUPFIXCUR_U16_U16_LOCATION ***/
#if (IFX_CFG_INTLKUPFIXCUR_U16_U16_LOCATION != IFX_CFG_LOCATION_INLINE)
    #if (IFX_CFG_INTLKUPFIXCUR_U16_U16_LOCATION == IFX_CFG_LOCATION_NORMAL)
        #define IFX_START_SEC_CODE
    #elif (IFX_CFG_INTLKUPFIXCUR_U16_U16_LOCATION == IFX_CFG_LOCATION_SLOW)
        #define IFX_START_SEC_CODE_SLOW
    #elif (IFX_CFG_INTLKUPFIXCUR_U16_U16_LOCATION == IFX_CFG_LOCATION_FAST)
        #define IFX_START_SEC_CODE_FAST
    #else
        #define IFX_START_SEC_CODE
    #endif
    #include "Ifx_MemMap.h"

    uint16 Ifx_IntLkUpFixCur_u16_u16(uint16 Xin, uint16 N, const uint16* Val_array, uint16 Offset, uint16 Shift)
    {
        /*** IFX_CFG_OPTIMIZATION ***/
        #if ((IFX_CFG_OPTIMIZATION == IFX_CFG_TCCOMMON) || (IFX_CFG_OPTIMIZATION == IFX_CFG_TC27XX))
        return (rba_IfxTCCommon_Prv_IntLkUpFixCur_u16_u16_Inl(Xin, N, Val_array, Offset, Shift));
        #elif ((IFX_CFG_OPTIMIZATION == IFX_CFG_MPCCOMMON) || (IFX_CFG_OPTIMIZATION == IFX_CFG_MPCCUT2))
        return (rba_IfxMPCCommon_Prv_IntLkUpFixCur_u16_u16_Inl(Xin, N, Val_array, Offset, Shift));
        #else
        return (Ifx_Prv_IntLkUpFixCur_u16_u16_Inl(Xin, N, Val_array, Offset, Shift));
        /*** IFX_CFG_OPTIMIZATION ***/
        #endif
    }

    #if (IFX_CFG_INTLKUPFIXCUR_U16_U16_LOCATION == IFX_CFG_LOCATION_NORMAL)
        #define IFX_STOP_SEC_CODE
    #elif (IFX_CFG_INTLKUPFIXCUR_U16_U16_LOCATION == IFX_CFG_LOCATION_SLOW)
        #define IFX_STOP_SEC_CODE_SLOW
    #elif (IFX_CFG_INTLKUPFIXCUR_U16_U16_LOCATION == IFX_CFG_LOCATION_FAST)
        #define IFX_STOP_SEC_CODE_FAST
    #else
        #define IFX_STOP_SEC_CODE
    #endif
    #include "Ifx_MemMap.h"
/*** IFX_CFG_INTLKUPFIXCUR_U16_U16_LOCATION ***/
#endif

/*********************************************************************************************************************/

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.9.1.0; 0     02.04.2015 MRE1COB
 *   Patch for CChecker run
 * 
 * AR40.9.0.0; 0     28.01.2015 MRE1COB
 *   Ifx Tricore Optimization
 * 
 * AR40.8.0.0; 0     18.07.2014 MRE1COB
 *   BMW Phase 4 Optimization
 * 
 * AR40.6.0.0; 0     16.07.2013 MRE1COB
 *   checkin
 * 
 * AR40.5.0.0; 0     08.01.2013 VKA2FE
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

