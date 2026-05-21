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
 * $Name______:Efx_SlewRate_u16$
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


/**
 **********************************************************************************************************************
 * Efx_SlewRate_u16
 *
 * \brief Limits the rate of increase/decrease of uint32 input signal by lim_pos/lim_neg respectively
 *
 * \param  uint16  limit_pos   positive slope
 * \param  uint16  input       Input Signal
 * \param  uint16  limit_neg   negative slope
 * \param  uint16* output      Output signal
 * \param  uint8*  init        Pointer on a flag used to detect the first call of the API
 **********************************************************************************************************************
 */
#if (EFX_CFG_SLEWRATE_U16_LOCATION == EFX_CFG_LOCATION_NORMAL)
    #define EFX_START_SEC_CODE
#elif (EFX_CFG_SLEWRATE_U16_LOCATION == EFX_CFG_LOCATION_SLOW)
    #define EFX_START_SEC_CODE_SLOW
#elif (EFX_CFG_SLEWRATE_U16_LOCATION == EFX_CFG_LOCATION_FAST)
    #define EFX_START_SEC_CODE_FAST
#else
    #define EFX_START_SEC_CODE
#endif
#include "Efx_MemMap.h"

void Efx_SlewRate_u16(uint16 limit_pos, uint16 input, uint16 limit_neg, uint16* output, uint8* init)
{
    /* Check to detect the first call of the function */
    if (*init == 0)
    {
        *output = input;

        /* *init is assigned with 1 to indicate that the subsequent call is not the first call to the function */
        *init = 1;
    }
    else
    {
        /* If input is greater than (*output + lim_pos), then output is limited to (*output + lim_pos)
         If input is less than (*output - lim_neg), then output is limited to (*output - lim_neg)
         otherwise output takes the value of input                                                   */
        *output = Mfx_Prv_Limit_u16_Inl(input, Mfx_Prv_Sub_u16u16_u16_Inl(*output, limit_neg),
                                        Mfx_Prv_Add_u16u16_u16_Inl(*output, limit_pos));
    }
}

#if (EFX_CFG_SLEWRATE_U16_LOCATION == EFX_CFG_LOCATION_NORMAL)
    #define EFX_STOP_SEC_CODE
#elif (EFX_CFG_SLEWRATE_U16_LOCATION == EFX_CFG_LOCATION_SLOW)
    #define EFX_STOP_SEC_CODE_SLOW
#elif (EFX_CFG_SLEWRATE_U16_LOCATION == EFX_CFG_LOCATION_FAST)
    #define EFX_STOP_SEC_CODE_FAST
#else
    #define EFX_STOP_SEC_CODE
#endif
#include "Efx_MemMap.h"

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
 * AR40.5.0.0; 0     14.12.2012 VKA2FE
 *   Extended Fixed Point Routines Library
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

