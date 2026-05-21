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
 * $Namespace_:\Comp\Ifl$
 * $Class_____:C$
 * $Name______:Ifl_DPSearch_f32$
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

#include "Ifl.h"


/*
 **********************************************************************************************************************
 * Implementation
 **********************************************************************************************************************
 */


/**
 ***********************************************************************************************************************
 * Ifl_DPSearch_f32
 *
 * \brief Searches the position of input within the given float32 distribution and returns information that is
 * necessary for interpolation of groups of curves and maps.
 *
 * Routine uses approximate index method to calculate the intermediate index value and from which a forward or backward
 * linear search is done to find the exact index. Then the ratio is calculated by the formula given below.
 *
 * Approximate index method reduces the need to search the array fully thereby reducing the runtime.
 *
 * Calculation:
 *     approximate index = (((Xin - X_array[0]) * N) / (X_array[N-1] - X_array[0]))
 *     ratio = (Xin - X[index]) / (X[index+1] - X[index])
 *
 * The ratio can only be: 0<= ratio <1. The ratio "0.0" indicates that Xin exactly
 * matches a sample in the distribution.
 *
 * Restrictions:
 *     - The minimum allowed value of N is 1. The maximum allowed value of N is 4294967295.
 *
 * Dependencies:
 *     - Uses structure Ifl_DPResultF32_Type
 *
 * Resources:
 *     - 8 bytes per search result
 *
 * \param     Ifl_DPResultF32_Type* const dpResult         Pointer to structure to return the index before X and ratio
 * \param     float32                     Xin              Input value
 * \param     uint32                      N                Number of samples in distribution
 * \param     const float32*              X_array          Pointer to distribution
 * \return    void                                         Search result is retuned in the structure given by parameter
 *
 ***********************************************************************************************************************
 */

#if (IFL_CFG_DPSEARCH_F32_LOCATION == IFL_CFG_LOCATION_NORMAL)
    #define IFL_START_SEC_CODE
#elif (IFL_CFG_DPSEARCH_F32_LOCATION == IFL_CFG_LOCATION_SLOW)
    #define IFL_START_SEC_CODE_SLOW
#elif (IFL_CFG_DPSEARCH_F32_LOCATION == IFL_CFG_LOCATION_FAST)
    #define IFL_START_SEC_CODE_FAST
#else
    #define IFL_START_SEC_CODE
#endif
#include "Ifl_MemMap.h"

void Ifl_DPSearch_f32(Ifl_DPResultF32_Type* const dpResult, float32 Xin, uint32 N, const float32*  X_array)
{
    /* MISRA RULE 18.4 VIOLATION: -- Union is used to avoid float comparison */
    Ifl_f32u32u tmp1_f32u32u;

    /* MISRA RULE 18.4 VIOLATION: -- Union is used to avoid float comparison */
    Ifl_uint64u Temp_u64u;
    
    /* MISRA RULE 18.4 VIOLATION: -- Union is used to avoid float comparison */
    Ifl_f32u32u tmp2_f32u32u;
    uint32 temp_u32;
    float32 temp_f32;
    
    uint32 Index_u32  = 0UL;
    float32 Ratio_f32 = 0.0F;   
    
    /* Check if input is out of lower range of distribution */
    if (Xin > *X_array)
    {
        /* Check if input is out of upper range of distribution */
        if (Xin < X_array[N-1U])
        {
            /* Approximate index calculation */
            temp_u32 = (N-1U);
            temp_f32 = (((Xin - X_array[0]) * (float32)temp_u32) / (X_array[N-1U] - X_array[0]));
            temp_u32 = (uint32)temp_f32;
            tmp1_f32u32u.f32 = Xin;
            tmp2_f32u32u.f32 = X_array[temp_u32];
            
            /* If Xin and X-array[index] are not equal ratio and index calculation has to been done */
            if(tmp1_f32u32u.u32 != tmp2_f32u32u.u32)
            {
                /* Backward linear search to find the index */  
                if (Xin < X_array[temp_u32])
                {
                    /* MISRA RULE 12.13 VIOLATION: -- operator is only used in combination with an array.
                                        Needed for fast code */
                    while(X_array[--temp_u32] > Xin)
                    {
                    }
                }
                /* Forward linear search to find the index */ 
                else
                {
                    /* MISRA RULE 12.13 VIOLATION: ++ operator is only used in combination with an array.
                                        Needed for fast code */ 
                    while(X_array[++temp_u32] < Xin)
                    {
                    }
                    
                    if(Xin < X_array[temp_u32])
                    {
                        temp_u32--;
                    }
                }
            
                tmp2_f32u32u.f32 = X_array[temp_u32];

                /* If Xin and X-array[index] are not equal ratio calculation has to been done */
                if(tmp1_f32u32u.u32 != tmp2_f32u32u.u32)
                {
                    Ratio_f32 = (((Xin - X_array[temp_u32])))
                                        / (((X_array[(temp_u32 + 1U)] - X_array[temp_u32])));
                }
            }
                
            Index_u32 = temp_u32;
        }
        else
        {
            Index_u32 = N-1U;
        }
    }
    
    tmp2_f32u32u.f32 = Ratio_f32;

    #if ((defined (CPU_BYTE_ORDER)) && (CPU_BYTE_ORDER == HIGH_BYTE_FIRST))
        /* Load the calculated index and ratio value into the union */
        Temp_u64u.u64s.l = tmp2_f32u32u.u32;        
        Temp_u64u.u64s.h = Index_u32;
    #else
        /* Load the calculated index and ratio value into the union */
        Temp_u64u.u64s.l = Index_u32;
        Temp_u64u.u64s.h = tmp2_f32u32u.u32;        
    #endif
    
    #if((defined(IFL_CFG_MEMCOPY)) && (IFL_CFG_MEMCOPY == IFL_CFG_MEMCOPY_RBABSWSRV))    
        /* Atomic write to the structure DpResult from a temporary variable */
        /* Call 64 - bit memcopy function from rba_bswsrv.h */
        /* MR12 RULE 11.5 VIOLATION: Pointer to void to a pointer to object type is required. */
        rba_BswSrv_MemCopy64((void*)dpResult, &Temp_u64u.u64, 8UL);  
    #else    
        #if ((IFL_CFG_OPTIMIZATION == IFL_CFG_MPCCOMMON) || (IFL_CFG_OPTIMIZATION == IFL_CFG_MPCCUT2))
        {
            /* Atomic write to the structure DpResult from a temporary variable */
        /* MR12 RULE 11.5 VIOLATION: Pointer to void to a pointer to object type is required. */
            Ifl_Store_JDP_64bitdata_U64_inline(Temp_u64u.u64, (void*)dpResult);
        }
        #elif ((IFL_CFG_OPTIMIZATION == IFL_CFG_TCCOMMON) || (IFL_CFG_OPTIMIZATION == IFL_CFG_TC27XX))
        {
            /* Atomic write to the structure DpResult from a temporary variable */
        /* MR12 RULE 11.5 VIOLATION: Pointer to void to a pointer to object type is required. */
            Ifl_Store_IFX_64bitdata_U64_inline(Temp_u64u.u64, (void*)dpResult);
        }    
        #else
        {
            /* Atomic write to the structure DpResult from a temporary variable */
        /* MR12 RULE 11.5 VIOLATION: Pointer to void to a pointer to object type is required. */
           Ifl_Prv_Copy64((void*)dpResult, &Temp_u64u.u64);    
        }    
        #endif
    #endif    
}

#if (IFL_CFG_DPSEARCH_F32_LOCATION == IFL_CFG_LOCATION_NORMAL)
    #define IFL_STOP_SEC_CODE
#elif (IFL_CFG_DPSEARCH_F32_LOCATION == IFL_CFG_LOCATION_SLOW)
    #define IFL_STOP_SEC_CODE_SLOW
#elif (IFL_CFG_DPSEARCH_F32_LOCATION == IFL_CFG_LOCATION_FAST)
    #define IFL_STOP_SEC_CODE_FAST
#else
    #define IFL_STOP_SEC_CODE
#endif
#include "Ifl_MemMap.h"

/*********************************************************************************************************************/

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.10.0.0; 0     26.07.2015 NDI1COB
 *   updated for misra 2012 warnings, fix for Err4773,Err4777 and inclusion of 
 *   rba_bswsrv
 * 
 * AR40.9.1.1; 0     30.06.2015 NDI1COB
 *   To provide atomicity while accessing global structures
 * 
 * AR40.9.1.0; 1     29.04.2015 NDI1COB
 *   Search using approx. index algorithm
 * 
 * AR40.9.1.0; 0     02.04.2015 MRE1COB
 *   Patch for CChecker added
 * 
 * AR40.6.0.0; 0     16.07.2013 MRE1COB
 *   checkin
 * 
 * AR40.5.0.0; 0     14.12.2012 VKA2FE
 *   Floating Point Interpolation Routines Library
 * 
 * AR40.4.0.0; 0     29.06.2012 AFL8FE
 *   Floating Point Interpolation Routines Library
 * 
 * AR40.1.0.0; 0     29.07.2011 VKA2FE
 *   Floating Point Interpolation Routines Library
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

