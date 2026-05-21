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

#include "common.h"
#include "srvx_inf.h"


/**
 ***********************************************************************************************************************
 * SrvX_SearchDistr_S16_S32
 *
 * \brief Searches the position of input within the given sint16 distribution and returns information that is
 * necessary for interpolation of goups of curves and maps.
 *
 * Scans through the distribution array X and returns the index of the setpoint (sample before Xin)
 * and the ratio of distance input to setpoint and setpoint to next setpoint.
 *
 * Calculation:
 *   index = Index of setpoint (sample before Xin)
 *   ratio = (Xin - X[index]) / (X[index+1] - X[index])
 *
 * The physical ratio can only be: 0<= ratio <1. The ratio "0" indicates that Xin exactly
 * matches a sample in the distribution.
 *
 * Record-Layout: RB_Axis_S16
 *
 * Restrictions:
 *   - Negative values and null are not allowed for number of samples N_s16. Behaviour is not specified.
 *   - The minimum allowed value of N_s16 is 1. The maximum allowed value of N_s16 is 32767.
 *   - A physical ratio of "1" is not possible due to integer scaling.
 *   - The value of the ratio is scaled by 2^16 and it can be truncated due to integer division.
 *
 * Dependencies:
 *   - Uses structure SrvX_SearchResultU32_t
 *
 * Resources:
 *   - 4 bytes per search result
 *
 * \param     SrvX_SearchResultU32_t* const SRes_cpst       Pointer to return-structure for index before X and ratio
 * \param     sint16                        Xin_s16         Input to distribution
 * \param     sint16                        N_s16           Number of samples
 * \param     const sint16*                 X_pcs16         Pointer to distribution
 * \return    void                                          Returns over structure parameter
 *
 ***********************************************************************************************************************
 */
void SrvX_SearchDistr_S16_S32(SrvX_SearchResultU32_t* const SRes_cpst, sint16 Xin_s16, sint16 N_s16, const sint16* X_pcs16)
{
    /* MISRA RULE 18.4 VIOLATION: Union is used for efficient implementation */
	uint64* Temp_Ptr_pu64;
	uint32 Temp_Index_u32 = 0;
	uint32 Temp_Ratio_u32 = 0;
	uint64u Temp;
 
 	/* Assign address of the global structure to the temporary pointer */
	Temp_Ptr_pu64 = (uint64*)(void*)SRes_cpst;
	
    /* check if input is out of lower range of distruibution */
    if (Xin_s16 > *X_pcs16)
    {
        /* check if input is out of upper range of distruibution */
        /* MISRA RULE 12.13 VIOLATION: -- operator is only used in combination with an arry. Needed for fast code */
        if (Xin_s16 < X_pcs16[--N_s16])
        {
            /* search setpoint */
            /* MISRA RULE 12.13 VIOLATION: -- operator is only used in combination with an arry. Needed for fast code */
            while(X_pcs16[--N_s16] > Xin_s16)
            {
            }
            Temp_Ratio_u32 = SrvB_Div_U64U32_U32((((uint64)(Xin_s16 - X_pcs16[N_s16])) << 31U),
                                                    ((uint32)(X_pcs16[(N_s16 + 1)] - X_pcs16[N_s16])));
        }
		Temp_Index_u32 = (uint32)(N_s16);
    }
	/* Load the calculated index and ratio value into the union */
	#if ((defined (CPU_BYTE_ORDER)) && (CPU_BYTE_ORDER == HIGH_BYTE_FIRST))// Check for endianess
    {
        /* Load the calculated index and ratio value into the union */
        Temp.u64s.l = Temp_Ratio_u32;
        Temp.u64s.h = Temp_Index_u32;
    }
    #else
    {
		Temp.u64s.l = Temp_Index_u32;
		Temp.u64s.h = Temp_Ratio_u32;
    }
    #endif
	
	/* Load the calculated index and ratio into the global structure. This is done by loading the values to the temporary pointer which 
	points to the address of the global structure */
	/* This loading will take single instruction to load the values into gloabal structure thus ensuring data consistancy and re-entrancy */
	
	#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
	{
        SrvX_Store_JDP_64bitdata_U64_inline(Temp.u64, Temp_Ptr_pu64);
	}
    #else
	{
        SrvX_Store_TC27_64bitdata_U64_inline(Temp.u64, Temp_Ptr_pu64);
	}
	#endif
}

