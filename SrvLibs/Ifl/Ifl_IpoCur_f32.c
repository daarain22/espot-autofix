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
 * $Name______:Ifl_IpoCur_f32$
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
 * Ifl_IpoCur_f32
 *
 * \brief Interpolation of an float32 curve with input from distribution search.
 *
 * Interpolation of a curve with input from previous search.
 * The search result contains index and ratio in a given distribution.
 * The searchresult is not modified by this function.
 * The searchresult can be used multiple for groups of curves.
 *
 * Record-Layout: RB_CurveGroup
 *
 * Restrictions:
 *   - Only the SrvX_SearchDistr function is allowed to get a vaild searchresult
 *     which is passed to this function. Do not fill up the search result manually.
 *
 * Dependencies:
 *   - Uses structure Ifl_DPResultF32_Type
 *
 * Resources:
 *   -
 *
 * \param   const Ifl_DPResultF32_Type* const dpResult      Pointer to structure with searchresult
 * \param   const float32*                    Val_array     Pointer to array with curve data
 * \return  float32                                         Result of interpolation
 *
 ***********************************************************************************************************************
 */
#if (IFL_CFG_IPOCUR_F32_LOCATION == IFL_CFG_LOCATION_NORMAL)
    #define IFL_START_SEC_CODE
#elif (IFL_CFG_IPOCUR_F32_LOCATION == IFL_CFG_LOCATION_SLOW)
    #define IFL_START_SEC_CODE_SLOW
#elif (IFL_CFG_IPOCUR_F32_LOCATION == IFL_CFG_LOCATION_FAST)
    #define IFL_START_SEC_CODE_FAST
#else
    #define IFL_START_SEC_CODE
#endif
#include "Ifl_MemMap.h"

float32 Ifl_IpoCur_f32(const Ifl_DPResultF32_Type* const dpResult, const float32* Val_array)
{
    Ifl_DPResultF32_Type dpResultCopy;
    Ifl_f32u32u  tmp_f32u32u;
    float32      result_f32;

	#if((defined(IFL_CFG_MEMCOPY)) && (IFL_CFG_MEMCOPY == IFL_CFG_MEMCOPY_RBABSWSRV))	
    
        /* Atomic read from the structure dpResult to a temporary structure */
        /* Call 64 - bit memcopy function from rba_bswsrv.h */
        /* MR12 RULE 11.5 VIOLATION: Pointer to void to a pointer to object type is required. */
        rba_BswSrv_MemCopy64((void*)&dpResultCopy, (const void*)dpResult, 8UL);  
	#else	
        #if ((IFL_CFG_OPTIMIZATION == IFL_CFG_MPCCOMMON) || (IFL_CFG_OPTIMIZATION == IFL_CFG_MPCCUT2))
        {
            /* MR12 RULE 11.5 VIOLATION: Pointer to void to a pointer to object type is required. */
            Ifl_Load_JDP_64bitdata_U64_inline((const void*)dpResult,(void*)&dpResultCopy);
        }
        #elif ((IFL_CFG_OPTIMIZATION == IFL_CFG_TCCOMMON) || (IFL_CFG_OPTIMIZATION == IFL_CFG_TC27XX))
        {
            /* MR12 RULE 11.5 VIOLATION: Pointer to void to a pointer to object type is required. */
            Ifl_Load_IFX_64bitdata_U64_inline((const void*)dpResult,(void*)&dpResultCopy);
        }    
        #else
        {
            /* MR12 RULE 11.5 VIOLATION: Pointer to void to a pointer to object type is required. */
            Ifl_Prv_Copy64((void*)&dpResultCopy, (const void*)dpResult);
        }    
        #endif
	#endif	
    
    result_f32 = Val_array[dpResultCopy.Index];
    
    tmp_f32u32u.f32 = dpResultCopy.Ratio;
    
    /* Check if interpolation has to calculated */
    if(tmp_f32u32u.u32 != 0x0UL)
    {
        result_f32 += (Val_array[dpResultCopy.Index + 1U] - Val_array[dpResultCopy.Index]) * dpResultCopy.Ratio;
    }

    return (result_f32);
}

#if (IFL_CFG_IPOCUR_F32_LOCATION == IFL_CFG_LOCATION_NORMAL)
    #define IFL_STOP_SEC_CODE
#elif (IFL_CFG_IPOCUR_F32_LOCATION == IFL_CFG_LOCATION_SLOW)
    #define IFL_STOP_SEC_CODE_SLOW
#elif (IFL_CFG_IPOCUR_F32_LOCATION == IFL_CFG_LOCATION_FAST)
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
 * AR40.9.1.0; 0     02.04.2015 MRE1COB
 *   Patch for CChecker added
 * 
 * AR40.7.0.0; 0     24.12.2013 MRE1COB
 *   check-in
 * 
 * AR40.6.0.0; 0     16.07.2013 MRE1COB
 *   checkin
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

