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
 * $Name______:Efx_Edge$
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

/*** EFX_CFG_EDGEBIPOL_U8_U8_LOCATION ***/
#if (EFX_CFG_EDGEBIPOL_U8_U8_LOCATION != EFX_CFG_LOCATION_INLINE)
    #if (EFX_CFG_EDGEBIPOL_U8_U8_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_START_SEC_CODE
    #elif (EFX_CFG_EDGEBIPOL_U8_U8_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_START_SEC_CODE_SLOW
    #elif (EFX_CFG_EDGEBIPOL_U8_U8_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_START_SEC_CODE_FAST
    #else
        #define EFX_START_SEC_CODE
    #endif
    #include "Efx_MemMap.h"

    boolean Efx_EdgeBipol_u8_u8(boolean Inp_Val, boolean* Old_Val)
    {
        return (Efx_Prv_EdgeBipol_u8_u8_Inl(Inp_Val, Old_Val));
    }

    #if (EFX_CFG_EDGEBIPOL_U8_U8_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_STOP_SEC_CODE
    #elif (EFX_CFG_EDGEBIPOL_U8_U8_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_STOP_SEC_CODE_SLOW
    #elif (EFX_CFG_EDGEBIPOL_U8_U8_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_STOP_SEC_CODE_FAST
    #else
        #define EFX_STOP_SEC_CODE
    #endif
    #include "Efx_MemMap.h"
/*** EFX_CFG_EDGEBIPOL_U8_U8_LOCATION ***/
#endif

/*********************************************************************************************************************/

/*** EFX_CFG_EDGEFALLING_U8_U8_LOCATION ***/
#if (EFX_CFG_EDGEFALLING_U8_U8_LOCATION != EFX_CFG_LOCATION_INLINE)
    #if (EFX_CFG_EDGEFALLING_U8_U8_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_START_SEC_CODE
    #elif (EFX_CFG_EDGEFALLING_U8_U8_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_START_SEC_CODE_SLOW
    #elif (EFX_CFG_EDGEFALLING_U8_U8_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_START_SEC_CODE_FAST
    #else
        #define EFX_START_SEC_CODE
    #endif
    #include "Efx_MemMap.h"

    boolean Efx_EdgeFalling_u8_u8(boolean Inp_Val, boolean* Old_Val)
    {
        return (Efx_Prv_EdgeFalling_u8_u8_Inl(Inp_Val, Old_Val));
    }

    #if (EFX_CFG_EDGEFALLING_U8_U8_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_STOP_SEC_CODE
    #elif (EFX_CFG_EDGEFALLING_U8_U8_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_STOP_SEC_CODE_SLOW
    #elif (EFX_CFG_EDGEFALLING_U8_U8_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_STOP_SEC_CODE_FAST
    #else
        #define EFX_STOP_SEC_CODE
    #endif
    #include "Efx_MemMap.h"
/*** EFX_CFG_EDGEFALLING_U8_U8_LOCATION ***/
#endif

/*********************************************************************************************************************/

/*** EFX_CFG_EDGERISING_U8_U8_LOCATION ***/
#if (EFX_CFG_EDGERISING_U8_U8_LOCATION != EFX_CFG_LOCATION_INLINE)
    #if (EFX_CFG_EDGERISING_U8_U8_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_START_SEC_CODE
    #elif (EFX_CFG_EDGERISING_U8_U8_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_START_SEC_CODE_SLOW
    #elif (EFX_CFG_EDGERISING_U8_U8_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_START_SEC_CODE_FAST
    #else
        #define EFX_START_SEC_CODE
    #endif
    #include "Efx_MemMap.h"

    boolean Efx_EdgeRising_u8_u8(boolean Inp_Val, boolean* Old_Val)
    {
        return (Efx_Prv_EdgeRising_u8_u8_Inl(Inp_Val, Old_Val));
    }

    #if (EFX_CFG_EDGERISING_U8_U8_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_STOP_SEC_CODE
    #elif (EFX_CFG_EDGERISING_U8_U8_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_STOP_SEC_CODE_SLOW
    #elif (EFX_CFG_EDGERISING_U8_U8_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_STOP_SEC_CODE_FAST
    #else
        #define EFX_STOP_SEC_CODE
    #endif
    #include "Efx_MemMap.h"
/*** EFX_CFG_EDGERISING_U8_U8_LOCATION ***/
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
 *   checkin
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

