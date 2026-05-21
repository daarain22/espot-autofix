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
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "common.h"
#include "devlib_physrngchk_inf.h"     /* Interface header of this atomic component */

/**
 ***************************************************************************************************
 * This module provides the function for "Physical range check for the Sensors" supporting 32-bit sensed physical value.
 *
 * \param  const real32                 PhysVal_r32      Sensed physical value supported by real32
 * \param  const DevLib_PhysRng_r32_t  *PhysValRng_pr32  Pointer to the physical value range supported by real32
 * \param  const DSM_DFCType            DFC_PhysRngHi    DFC to report the Physical range high fault
 * \param  const DSM_DFCType            DFC_PhysRngLo    DFC to report the Physical range low fault
 * \param  const DSM_FIdType            FId_PhysRngChk   FId to inhibit the physical out of range check
 * \param  const bool                   stPhysRngChkDis  Physical range check disable status
 * \param  const sint32                 dT               Scheduling time of the Calling process
 * \return       None
 * \retval       void
 * \seealso          -
 * \usedresources
 *
 * Function Description : This function is to be called by the sensor DE modules.
 *                        In the function, Sensed physical value is compared for the Physical
 *                        out of range.
 *                        If the Sensed physical value is less than the Minimum threshold
 *                        (PhysValRng_pr32->Min_r32_C), then error is reported to DFC_PhysRngLo.
 *                        If the Sensed physical value is greater than the Maximum threshold
 *                        (PhysValRng_pr32->Max_r32_C), then error is reported to DFC_PhysRngHi.
 *                        These 2 DFCs are reset if the FId_PhysRngChk is inhibited or
 *                        stPhysRngChkDis is TRUE.
 ***************************************************************************************************
 */
/* Is the "Physical Range Check is enabled */
#if DEVLIB_PHYSRNGCHK_SY == 1
void DevLib_PhysRngChk_r32(
     const real32                 PhysVal_r32
   , const DevLib_PhysRng_r32_t  *PhysValRng_pr32
   , const DSM_DFCType            DFC_PhysRngHi
   , const DSM_DFCType            DFC_PhysRngLo
   , const DSM_FIdType            FId_PhysRngChk
   , const bool                   stPhysRngChkDis
   , const sint32                 dT
  )
{    
	/* Check if the Physical range check is not inhibited due to errors in the lower layer */
    if ((DSM_GetDscPermission(FId_PhysRngChk) && (stPhysRngChkDis == FALSE)) != FALSE)
    {
        /* Check the range of sensed physical value and report the error to DSM if sensed physical value is out of range */
        PARAM_UNUSED(DSM_DebRepCheck(DFC_PhysRngHi
                            ,((PhysVal_r32 > PhysValRng_pr32->Max_r32_C) ? DSM_CHECK_RESULT_DEF:DSM_CHECK_RESULT_OK)
                            ,0
                            ,dT));

        /* Check the range of sensed physical value and report the error to DSM if sensed physical value is out of range */
        PARAM_UNUSED(DSM_DebRepCheck(DFC_PhysRngLo
                   ,((PhysVal_r32 < PhysValRng_pr32->Min_r32_C) ? DSM_CHECK_RESULT_DEF:DSM_CHECK_RESULT_OK)
                   ,0
                   ,dT));
    }
    else
    {   /* Reset the debounce in the DFC for the physical range check */
        DSM_ResetDebounce(DFC_PhysRngHi);
        DSM_ResetDebounce(DFC_PhysRngLo);
    }
    
} /* End of function */

#endif /* End of DEVLIB_PHYSRNGCHK_SY */
