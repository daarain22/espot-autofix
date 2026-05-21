/*<RBHead>
 ************************************************************************* 
 *                                                                       * 
 *                      ROBERT BOSCH GMBH                                * 
 *                          STUTTGART                                    * 
 *                                                                       * 
 *          Alle Rechte vorbehalten - All rights reserved                * 
 *                                                                       * 
 ************************************************************************* 
																		    
 ************************************************************************* 
 *    Administrative Information (automatically filled in by eASEE)      * 
 ************************************************************************* 
 *	
 * $Filename__:$ 
 * 
 * $Author____:$ 
 * 
 * $Function__:$ 
 * 
 ************************************************************************* 
 * $Domain____:$ 
 * $User______:$ 
 * $Date______:$ 
 * $Class_____:$ 
 * $Name______:$ 
 * $Variant___:$ 
 * $Revision__:$ 
 * $Type______:$ 
 * $State_____:$ 
 * $Generated_:$ 
 ************************************************************************* 
 * 
 * $UniqueName:$ 
 * $Component_:$ 
 * 
 * 
 ************************************************************************* 
 * List Of Changes 
 * 
 * $History$ 
 * 
 ************************************************************************* 
 </RBHead>*/

/*
 ***********************************************************************************************************************
 * Includes
 ***********************************************************************************************************************
 */

#include "common.h"
#include "srvf_inf.h"


/**
 ***********************************************************************************************************************
 * SrvF_SearchDistr_S16_R32
 *
 * \brief Searches the position of input within the given real32 distribution and returns information that is
 * necessary for interpolation of goups of curves and maps.
 *
 * Scans through the distribution array X and returns the index of the setpoint (sample before Xin)
 * and the ratio of distance input to setpoint and setpoint to next setpoint.
 *
 * Calculation:
 *   index = Index of setpoint (sample before Xin)
 *   ratio = (Xin - X[index]) / (X[index+1] - X[index])
 *
 * The ratio can only be: 0<= ratio <1. The ratio "0.0" indicates that Xin exactly
 * matches a sample in the distribution.
 *
 * Restrictions:
 *   - The minimum allowed value of N_u32 is 1. The maximum allowed value of N_u32 is 4294967295.
 *
 * Dependencies:
 *   - Uses structure SrvF_SearchResultR32_t
 *
 * Resources:
 *   - 8 bytes per search result
 *
 * \param   SrvF_SearchResultR32_t* const   SResX_cpst      Pointer to structure to return the index before X and ratio
 * \param   sint16                          Xin_s16         Input value
 * \param   sint16                          N_u32           Number of samples in distribution
 * \param   const sint16*                   X_pcs16         Pointer to distribution
 * \return  void                                            Searchresult is retuned in the structure given by parameter
 *
 ***********************************************************************************************************************
 */
void SrvF_SearchDistr_S16_R32(SrvF_SearchResultR32_t* const SResX_cpst, sint16 Xin_s16, uint32 N_u32, const sint16* X_pcs16)
{
    uint64* Temp_Ptr_pu64;
    uint32 Temp_Index_u32 = 0UL;
    real32 Temp_Ratio_r32 = 0.0F;
    uint64u Temp_u64u;
    uint32 Ext_u32;

    /* Assign address of the global structure to the temporary pointer */ 
    Temp_Ptr_pu64 = (uint64*)(void*)SResX_cpst;    
    /* check if input is out of lower range of distribution */
    if (Xin_s16 > *X_pcs16)
    {
        /* check if input is out of upper range of distribution */
        /* MISRA RULE 12.13 VIOLATION: -- operator is only used in combination with an array. Needed for fast code */
        if (Xin_s16 < X_pcs16[--N_u32])
        {
            /* search setpoint */
            /* MISRA RULE 12.13 VIOLATION: -- operator is only used in combination with an array. Needed for fast code */
            while(X_pcs16[--N_u32] > Xin_s16)
            {
            }
            Temp_Ratio_r32 = ((SrvF_IntegertoReal_S32_R32_inline((sint32)(Xin_s16 - X_pcs16[N_u32]))) / (SrvF_IntegertoReal_S32_R32_inline((sint32)(X_pcs16[(N_u32+1UL)] - X_pcs16[N_u32]))));
        }
        Temp_Index_u32 = N_u32;
    }
        /* Get the bit pattern of the Temp_Ratio_r32. The 32-bit pattern of the float value will be extracted and stored in high byte */

    Ext_u32 = SrvF_FloatBitPatternExtract_U32_inline(Temp_Ratio_r32);
    #if ((defined (CPU_BYTE_ORDER)) && (CPU_BYTE_ORDER == HIGH_BYTE_FIRST))// Check for endianess
    {
        /* Load the calculated index and ratio value into the union */
        Temp_u64u.u64s.l = Ext_u32;
        Temp_u64u.u64s.h = Temp_Index_u32;
    }
    #else
    {
        Temp_u64u.u64s.l = Temp_Index_u32;
        Temp_u64u.u64s.h = Ext_u32;
    }
    #endif
    
    /* Load the calculated index and ratio into the global structure. This is done by loading the values to the temporary pointer which 
    points to the address of the global structure */
    /* This loading will take single instruction to load the values into global structure thus ensuring data consistancy and re-entrancy */
    /* Loading the bit pattern of the calculated ratio value will be converted into the float value while loading to the structure */
	
    #if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
	{
        SrvX_Store_JDP_64bitdata_U64_inline(Temp_u64u.u64, Temp_Ptr_pu64);
	}
	#else
	{
        SrvX_Store_TC27_64bitdata_U64_inline(Temp_u64u.u64, Temp_Ptr_pu64);
	}
	#endif
}

