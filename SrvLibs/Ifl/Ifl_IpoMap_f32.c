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
 * $Name______:Ifl_IpoMap_f32$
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
 **********************************************************************************************************************
 * Ifl_IpoMap_f32
 *
 * \brief Interpolation of an float32 map with inputs from distribution search.
 *
 * Interpolation of a map with input
 * from previous search of index and ratio of two given distributions.
 * The searchresult is not modified by this function.
 *
 * Record-Layout: RB_MapGroup
 *
 * Restrictions:
 *   - Only the SrvX_SearchDistr functions are allowed to get a vaild searchresult
 *     which is passed to this function.
 *   - Null is not allowed for number of samples num_value. Behaviour is not specified.
 *
 * Dependencies:
 *   - Calls function Ifl_IpoCur_f32
 *
 * Resources:
 *   -
 *
 * \param   const Ifl_DPResultF32_Type* const dpResultX     Pointer to structure with searchresult of x-axis
 * \param   const Ifl_DPResultF32_Type* const dpResultY     Pointer to structure with searchresult of y-axis
 * \param   uint32                            num_value     Number of y-axis samples
 * \param   const float32*                    Val_array     Pointer to values of map
 * \return  float32                                         Result of interpolation
 *
 **********************************************************************************************************************
 */
#if (IFL_CFG_IPOMAP_F32_LOCATION == IFL_CFG_LOCATION_NORMAL)
    #define IFL_START_SEC_CODE
#elif (IFL_CFG_IPOMAP_F32_LOCATION == IFL_CFG_LOCATION_SLOW)
    #define IFL_START_SEC_CODE_SLOW
#elif (IFL_CFG_IPOMAP_F32_LOCATION == IFL_CFG_LOCATION_FAST)
    #define IFL_START_SEC_CODE_FAST
#else
    #define IFL_START_SEC_CODE
#endif
#include "Ifl_MemMap.h"

float32 Ifl_IpoMap_f32(const Ifl_DPResultF32_Type* const dpResultX, const Ifl_DPResultF32_Type* const dpResultY, 
                       uint32 num_value, const float32*  Val_array)
{
    float32 TmpVal_f32[2];
    Ifl_DPResultF32_Type TmpSres_st;
    Ifl_DPResultF32_Type dpResultCopyX;
    Ifl_DPResultF32_Type dpResultCopyY;    

	#if((defined(IFL_CFG_MEMCOPY)) && (IFL_CFG_MEMCOPY == IFL_CFG_MEMCOPY_RBABSWSRV))	
    
        /* Atomic read from the structure dpResultX to a temporary structure */
        /* Call 64 - bit memcopy function from rba_bswsrv.h */
        /* MR12 RULE 11.5 VIOLATION: Pointer to void to a pointer to object type is required. */
        rba_BswSrv_MemCopy64((void*)&dpResultCopyX, (const void*)dpResultX, 8UL);    
        
        /* Atomic read from the structure dpResultY to a temporary structure */
        /* Call 64 - bit memcopy function from rba_bswsrv.h */
        /* MR12 RULE 11.5 VIOLATION: Pointer to void to a pointer to object type is required. */
        rba_BswSrv_MemCopy64((void*)&dpResultCopyY, (const void*)dpResultY, 8UL);    
	#else
        #if ((IFL_CFG_OPTIMIZATION == IFL_CFG_MPCCOMMON) || (IFL_CFG_OPTIMIZATION == IFL_CFG_MPCCUT2))
        {
            /* MR12 RULE 11.5 VIOLATION: Pointer to void to a pointer to object type is required. */
            Ifl_Load_JDP_64bitdata_U64_inline((const void*)dpResultX,(void*)&dpResultCopyX);
            
            /* MR12 RULE 11.5 VIOLATION: Pointer to void to a pointer to object type is required. */
            Ifl_Load_JDP_64bitdata_U64_inline((const void*)dpResultY,(void*)&dpResultCopyY);
        }
        #elif ((IFL_CFG_OPTIMIZATION == IFL_CFG_TCCOMMON) || (IFL_CFG_OPTIMIZATION == IFL_CFG_TC27XX))
        {
            /* MR12 RULE 11.5 VIOLATION: Pointer to void to a pointer to object type is required. */
            Ifl_Load_IFX_64bitdata_U64_inline((const void*)dpResultX,(void*)&dpResultCopyX);
            
            /* MR12 RULE 11.5 VIOLATION: Pointer to void to a pointer to object type is required. */
            Ifl_Load_IFX_64bitdata_U64_inline((const void*)dpResultY,(void*)&dpResultCopyY);
        }    
        #else
        {
             /* MR12 RULE 11.5 VIOLATION: Pointer to void to a pointer to object type is required. */
             Ifl_Prv_Copy64((void*)&dpResultCopyX, (const void*)dpResultX);
             
             /* MR12 RULE 11.5 VIOLATION: Pointer to void to a pointer to object type is required. */   
             Ifl_Prv_Copy64((void*)&dpResultCopyY, (const void*)dpResultY);
        }    
        #endif  
    #endif
    
    /* first fetch 2 virtual points on one X between two Y */
    TmpVal_f32[0] = Ifl_IpoCur_f32(&dpResultCopyY, &Val_array[ (dpResultCopyX.Index      * num_value)]);
    TmpVal_f32[1] = Ifl_IpoCur_f32(&dpResultCopyY, &Val_array[((dpResultCopyX.Index + 1U) * num_value)]);

    /* correct X-index because we only interpolate between 2 points in last step */
    TmpSres_st.Index = 0;
    TmpSres_st.Ratio = dpResultCopyX.Ratio;

    /* interpolate between the 2 virtual points and return result */
    return  (Ifl_IpoCur_f32(&TmpSres_st, &TmpVal_f32[0]));

}

#if (IFL_CFG_IPOMAP_F32_LOCATION == IFL_CFG_LOCATION_NORMAL)
    #define IFL_STOP_SEC_CODE
#elif (IFL_CFG_IPOMAP_F32_LOCATION == IFL_CFG_LOCATION_SLOW)
    #define IFL_STOP_SEC_CODE_SLOW
#elif (IFL_CFG_IPOMAP_F32_LOCATION == IFL_CFG_LOCATION_FAST)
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
 * AR40.6.0.0; 0     16.07.2013 MRE1COB
 *   checkin
 * 
 * AR40.5.0.0; 0     08.01.2013 VKA2FE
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

