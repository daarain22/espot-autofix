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
 * $Name______:Efx_Sin_s16_s16$
 * $Variant___:AR40.10.0.0$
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


const sint32 Efx_ATanTable_s32[] =
{
    536870912L,    /* (atan(2^0) * 2^31)/PI */
    316933405L,    /* (atan(2^-1) * 2^31)/PI */    
    167458907L,    /* (atan(2^-2) * 2^31)/PI */
    85004756L,     /* (atan(2^-3) * 2^31)/PI */
    42667331L,     /* (atan(2^-4) * 2^31)/PI */
    21354465L,     /* (atan(2^-5) * 2^31)/PI */
    10679838L,     /* (atan(2^-6) * 2^31)/PI */
    5340245L,      /* (atan(2^-7) * 2^31)/PI */
    2670163L,      /* (atan(2^-8) * 2^31)/PI */
    1335086L,      /* (atan(2^-9) * 2^31)/PI */
    667544L,       /* (atan(2^-10) * 2^31)/PI */
    333772L,       /* (atan(2^-11) * 2^31)/PI */
    166886L,       /* (atan(2^-12) * 2^31)/PI */
    83443L,        /* (atan(2^-13) * 2^31)/PI */
    41721L,        /* (atan(2^-14) * 2^31)/PI */
    20860L,        /* (atan(2^-15) * 2^31)/PI */
    10430L,        /* (atan(2^-16) * 2^31)/PI */
    5215L,         /* (atan(2^-17) * 2^31)/PI */
    2607L,         /* (atan(2^-18) * 2^31)/PI */
    1303L,         /* (atan(2^-19) * 2^31)/PI */
    651L,          /* (atan(2^-20) * 2^31)/PI */
    325L,          /* (atan(2^-21) * 2^31)/PI */
    162L,          /* (atan(2^-22) * 2^31)/PI */
    81L,           /* (atan(2^-23) * 2^31)/PI */
    40L,           /* (atan(2^-24) * 2^31)/PI */
    20L,           /* (atan(2^-25) * 2^31)/PI */
    10L,           /* (atan(2^-26) * 2^31)/PI */
    5L,            /* (atan(2^-27) * 2^31)/PI */
    2L,            /* (atan(2^-28) * 2^31)/PI */
    1L,            /* (atan(2^-29) * 2^31)/PI */
    0L,            /* (atan(2^-30) * 2^31)/PI */
    0L             /* (atan(2^-31) * 2^31)/PI */
};


/*
 **********************************************************************************************************************
 * Implementation
 **********************************************************************************************************************
 */

#if (EFX_CFG_SIN_S16_S16_LOCATION == EFX_CFG_LOCATION_NORMAL)
    #define EFX_START_SEC_CODE
#elif (EFX_CFG_SIN_S16_S16_LOCATION == EFX_CFG_LOCATION_SLOW)
    #define EFX_START_SEC_CODE_SLOW
#elif (EFX_CFG_SIN_S16_S16_LOCATION == EFX_CFG_LOCATION_FAST)
    #define EFX_START_SEC_CODE_FAST
#else
    #define EFX_START_SEC_CODE
#endif
#include "Efx_MemMap.h"

/**
 **********************************************************************************************************************
 * Returns the sinus and cosinus of a fixed point number given in radians.
 *
 * \param   sint16 x_value        The fixed point value in range [-PI,PI] scaled by 2*PI/216 whose sine and cosine 
                                  is to be returned.
 * \param   sint16* sin_s16       Pointer to computed sine scaled by 1/((2^15)-1) of the argument, in radians.
 * \param   sint16* cos_s16       Pointer to computed cosine scaled by 1/((2^15)-1) of the argument, in radians.
 * \return  void
 *
 **********************************************************************************************************************
 */
void Efx_Prv_SinCos_s16(sint16 x_value, sint16* sin_s16, sint16* cos_s16)
{
    sint32 x_s32;
    sint32 y_s32;
    sint32 z_s32;
    sint32 tx_s32;
    sint32 d_s32;
    sint16 neg_s16 = 1;
    sint16 pi_sym_s16 = 1;
    uint8 k_u8;
    uint32 temp_u32;

    temp_u32 = (((uint32)x_value) << 16U);
    z_s32 = (sint32)temp_u32;
    
    /* Special Case
      (-(EFX_MINSINT32)) will again result in EFX_MINSINT32. Hence it is treated as special case       */
    if(z_s32 == EFX_MINSINT32)
    {
        z_s32 = 0L;
        pi_sym_s16 = -1;
    }
    
    if (z_s32 < 0L)
    {
        z_s32 = -z_s32;
        neg_s16 = -1;
    }

    /* Angles greater than PI/2 */
    if (z_s32 > EFX_PI_HALF_S32)
    {
        z_s32 = -(EFX_PI_NEG_S32 + z_s32);
        pi_sym_s16 = -1;
    }

    /* shift-add algorithm */
    /* x_s32 = (cos(atan(2^0))*cos(atan(2^-1))*....*cos(atan(2^-31))) * (((2^15) - 1) << 16) =  1304025951 */
    x_s32 = EFX_KAPPA_S32;
    y_s32 = 0x0L;

    for (k_u8 = 0u; k_u8 < 32U; k_u8++)
    {        
        /* Decision on the direction of rotation
           -if z_s32 < 0, rotation is in clockwise direction
           -if z_s32 >= 0, rotation is in anti-clockwise direction           */
        d_s32 = (z_s32 < 0L) ? (-1L) : 1L;
        
        /* Cosine calculation */
        temp_u32 = ((uint32)y_s32 >> k_u8);
        
        /* Overflow check after shift, but before multiplication */
        if(y_s32 < 0L) // If the number was signed
        {
            // Patch in the sign bits:
            temp_u32 = temp_u32 | (0xFFFFFFFFUL << (32u - k_u8));
        }
            
        tx_s32 = x_s32 - (d_s32 * (sint32)temp_u32);
        
        /* Sine calculation */
        temp_u32 = ((uint32)x_s32 >> k_u8);
        
        /* Overflow check after shift, but before multiplication */
        if(x_s32 < 0L) // If the number was signed
        {
            // Patch in the sign bits:
            temp_u32 = temp_u32 | (0xFFFFFFFFUL << (32U - k_u8));
        }
        y_s32 = y_s32 + (d_s32 * (sint32)temp_u32);
        
        /* Monitoring the angle rotated */
        z_s32 = z_s32 - (d_s32 * (Efx_ATanTable_s32[k_u8]));

        x_s32 = tx_s32;
    }

    /* Removes the additional scaling factor 2^16. sin and cos is calculate in the range[0, PI/2] and it 
       should be positive. But due to a delta of 15 in the output, this value is negative value for 
       output near zero. */
    if(x_s32 < 0)
    {
        temp_u32 = ((uint32)(-x_s32) >> 16U);
        x_s32 = -((sint32)temp_u32);
    }
    else
    {
        temp_u32 = ((uint32)x_s32 >> 16U);
        x_s32 = (sint32)(temp_u32);
    }
    
    if(y_s32 < 0)
    {
        temp_u32 = ((uint32)(-y_s32) >> 16U);
        y_s32 = -((sint32)temp_u32);
    }
    else
    {
        temp_u32 = ((uint32)y_s32 >> 16U);
        y_s32 = ((sint32)temp_u32);
    }
    
    /* sin(-x) = -sin(x) */
    *sin_s16 = ((sint16)(y_s32) * neg_s16);
    
    /* cos(180 - x) = -cos(x) */
    *cos_s16 = ((sint16)(x_s32) * pi_sym_s16);
}

/**
 **********************************************************************************************************************
 * Returns the sine of a fixed point number given in radians.
 *
 * \param   sint16 value                The value point value in range [-PI,PI] scaled by 2*PI/216 whose sine 
                                        is to be returned.
 * \return  sint16                      The sine scaled by 1/((215)-1) of the argument.
 *
 **********************************************************************************************************************
 */ 
sint16 Efx_Sin_s16_s16(sint16 x_value)
{
    sint16 sin_s16;
    sint16 cos_s16;
    
    Efx_Prv_SinCos_s16(x_value, &sin_s16, &cos_s16);
    
    return(sin_s16);
}

#if (EFX_CFG_SIN_S16_S16_LOCATION == EFX_CFG_LOCATION_NORMAL)
    #define EFX_STOP_SEC_CODE
#elif (EFX_CFG_SIN_S16_S16_LOCATION == EFX_CFG_LOCATION_SLOW)
    #define EFX_STOP_SEC_CODE_SLOW
#elif (EFX_CFG_SIN_S16_S16_LOCATION == EFX_CFG_LOCATION_FAST)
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
 * AR40.10.0.0; 0     26.07.2015 NDI1COB
 *   Updated for MISRA 2012 warnings
 * 
 * AR40.9.1.0; 0     02.04.2015 MRE1COB
 *   Patch for CChecker run
 * 
 * AR40.6.0.0; 0     16.07.2013 MRE1COB
 *   checkin
 * 
 * AR40.5.0.0; 1     07.01.2013 VKA2FE
 *   Extended Fixed Point Routines Library
 * 
 * AR40.5.0.0; 0     14.12.2012 VKA2FE
 *   Extended Fixed Point Routines Library
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

