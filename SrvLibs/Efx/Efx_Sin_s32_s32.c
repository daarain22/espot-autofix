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
 * $Name______:Efx_Sin_s32_s32$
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
const uint32 Efx_ATanTable_u32[] =
{
   4294967295UL,         /* (atan(2^0) * 2^34)/PI */
   2535467245UL,         /* (atan(2^-1) * 2^34)/PI */
   1339671258UL,         /* (atan(2^-2) * 2^34)/PI */
   680038048UL,          /* (atan(2^-3) * 2^34)/PI */
   341338648UL,          /* (atan(2^-4) * 2^34)/PI */
   170835722UL,          /* (atan(2^-5) * 2^34)/PI */
   85438706UL,           /* (atan(2^-6) * 2^34)/PI */
   42721960UL,           /* (atan(2^-7) * 2^34)/PI */
   21361306UL,           /* (atan(2^-8) * 2^34)/PI */
   10680693UL,           /* (atan(2^-9) * 2^34)/PI */
   5340352UL,            /* (atan(2^-10) * 2^34)/PI */
   2670176UL,            /* (atan(2^-11) * 2^34)/PI */
   1335088UL,            /* (atan(2^-12) * 2^34)/PI */
   667544UL,             /* (atan(2^-13) * 2^34)/PI */
   333772UL,             /* (atan(2^-14) * 2^34)/PI */
   166886UL,             /* (atan(2^-15) * 2^34)/PI */
   83443UL,              /* (atan(2^-16) * 2^34)/PI */
   41721UL,              /* (atan(2^-17) * 2^34)/PI */
   20860UL,              /* (atan(2^-18) * 2^34)/PI */
   10430UL,              /* (atan(2^-19) * 2^34)/PI */
   5215UL,               /* (atan(2^-20) * 2^34)/PI */
   2607UL,               /* (atan(2^-21) * 2^34)/PI */
   1303UL,               /* (atan(2^-22) * 2^34)/PI */
   651UL,                /* (atan(2^-23) * 2^34)/PI */
   325UL,                /* (atan(2^-24) * 2^34)/PI */
   162UL,                /* (atan(2^-25) * 2^34)/PI */
   81UL,                 /* (atan(2^-26) * 2^34)/PI */
   40UL,                 /* (atan(2^-27) * 2^34)/PI */
   20UL,                 /* (atan(2^-28) * 2^34)/PI */
   10UL,                 /* (atan(2^-29) * 2^34)/PI */
   5UL,                  /* (atan(2^-30) * 2^34)/PI */
   2UL,                  /* (atan(2^-31) * 2^34)/PI */
   1UL,                  /* (atan(2^-32) * 2^34)/PI */
   0UL,                  /* (atan(2^-33) * 2^34)/PI */
   0UL                   /* (atan(2^-34) * 2^34)/PI */
};


/*
 **********************************************************************************************************************
 * Implementation
 **********************************************************************************************************************
 */

#if (EFX_CFG_SIN_S32_S32_LOCATION == EFX_CFG_LOCATION_NORMAL)
    #define EFX_START_SEC_CODE
#elif (EFX_CFG_SIN_S32_S32_LOCATION == EFX_CFG_LOCATION_SLOW)
    #define EFX_START_SEC_CODE_SLOW
#elif (EFX_CFG_SIN_S32_S32_LOCATION == EFX_CFG_LOCATION_FAST)
    #define EFX_START_SEC_CODE_FAST
#else
    #define EFX_START_SEC_CODE
#endif
#include "Efx_MemMap.h"

/**
 **********************************************************************************************************************
 * Returns the sinus and cosinus of a fixed point number given in radians.
 *
 * \param   sint32 x_value        The fixed point value in range [-PI,PI] scaled by 2*PI/232 whose sine and cosine 
                                  is to be returned.
 * \param   sint32* sin_s32       Pointer to computed sine scaled by 1/((2^31)-1) of the argument, in radians.
 * \param   sint32* cos_s32       Pointer to computed cosine scaled by 1/((2^31)-1) of the argument, in radians.
 * \return  void
 *
 **********************************************************************************************************************
 */

void Efx_Prv_SinCos_s32(sint32 x_value, sint32* sin_s32, sint32* cos_s32)
{
   /* MISRA RULE 18.4 VIOLATION: A union is used, without usage of union speed will decrease.*/
   Efx_sint64u z_s64u;
   Efx_sint64 x_s64;
   Efx_sint64 y_s64;
   Efx_sint64 tx_s64;
   sint32 theta_s32;
   sint32 neg_s32 = 1L;
   sint32 pi_sym_s32 = 1L;
   sint32 d_s32;
   uint8 k_u8;
   Efx_uint64 temp_u64;

   theta_s32 = x_value;
   
   /* Special Case
      (-(EFX_MINSINT32)) will again result in EFX_MINSINT32. Hence it is treated as special case       */
   if(theta_s32 == EFX_MINSINT32)
   {
       theta_s32 = 0L;
       pi_sym_s32 = -1L;
   }
   
   if(theta_s32 < 0L)
   {
       theta_s32 = -theta_s32;
       neg_s32 = -1L;
   }

   /* Angles greater than PI/2 */
   if(theta_s32 > EFX_PI_HALF_S32)
   {
       theta_s32 = -(EFX_PI_NEG_S32 + theta_s32);
       pi_sym_s32 = -1L;
   }

   /* shift-add algorithm */
   /* The value of An_s32 = 10432525980. */
   x_s64 = EFX_KAPPA_S64;
   y_s64 = 0LL;
   
   /* The input angle is scaled by 2^3. Use of 64-bit will increase the accuracy */
   temp_u64 = ((Efx_uint64)theta_s32 << 3U);
   z_s64u.s64 = (Efx_sint64)temp_u64;

   for(k_u8 = 0; k_u8 < 35U; k_u8++)
   {        
       /* Decision on the direction of rotation
           -if z_s64 < 0, rotation is in clockwise direction
           -if z_s64 >= 0, rotation is in anti-clockwise direction           */
       d_s32 = (z_s64u.s64s.h < 0L) ?  (-1L) : 1L;
       
       /* Cosine calculation */
       tx_s64 = x_s64 - (((Efx_sint64)(d_s32) * (Efx_Prv_RightShift_s64u8_s64_Inl(y_s64,k_u8) )));               
       
       /* Sine calculation */
       y_s64 = y_s64 + (((Efx_sint64)(d_s32) * (Efx_Prv_RightShift_s64u8_s64_Inl(x_s64,k_u8) )));       
       
       /* Monitoring the angle rotated */
       z_s64u.s64 = z_s64u.s64 - ((Efx_sint64)(d_s32) * (Efx_sint64)(Efx_ATanTable_u32[k_u8]));
       
       x_s64 = tx_s64;
   }

   /* Removes the additional scaling factor 2^3 */
   x_s64 = Efx_Prv_RightShift_s64u8_s64_Inl(x_s64,3) ;
   y_s64 = Efx_Prv_RightShift_s64u8_s64_Inl(y_s64,3) ;
   
   /* sin(-x) = -sin(x) */
   *sin_s32 = ((sint32)y_s64 * neg_s32);
   
   /* cos(180 - x) = -cos(x) */
   *cos_s32 = ((sint32)x_s64 * pi_sym_s32);
}


/**
 **********************************************************************************************************************
 * Returns the sine of a fixed point number given in radians.
 *
 * \return  sint32                      The sine scaled by 1/((2^31)-1) of the argument.
 *
 **********************************************************************************************************************
 */
sint32 Efx_Sin_s32_s32(sint32 x_value)
{
    sint32 sin_s32;
    sint32 cos_s32;
    
    Efx_Prv_SinCos_s32(x_value, &sin_s32, &cos_s32);
    
    return sin_s32;
}


#if (EFX_CFG_SIN_S32_S32_LOCATION == EFX_CFG_LOCATION_NORMAL)
    #define EFX_STOP_SEC_CODE
#elif (EFX_CFG_SIN_S32_S32_LOCATION == EFX_CFG_LOCATION_SLOW)
    #define EFX_STOP_SEC_CODE_SLOW
#elif (EFX_CFG_SIN_S32_S32_LOCATION == EFX_CFG_LOCATION_FAST)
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

