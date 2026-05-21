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
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
 */

#include "common.h"
#include "srvf_inf.h"


/*
 **********************************************************************************************************************
 *
 *
 *
 * FACTOR K, PRECISE AND APPROXIMATIVE
 *
 *
 *
 **********************************************************************************************************************
 */


#if (SRVF_FILTERCALCK_R32_LOCATION != SRVF_LOCATION_INLINE)
    real32 SrvF_FilterCalcK_R32(real32 T1rec_r32, real32 dT_r32)
    {
        return (SrvF_FilterCalcK_R32_inline(T1rec_r32, dT_r32));
    }
/* SRVF_FILTERCALCK_R32_LOCATION != SRVF_LOCATION_INLINE */
#endif


#if (SRVF_FILTERCALCKAPP_R32_LOCATION != SRVF_LOCATION_INLINE)
    real32 SrvF_FilterCalcKApp_R32(real32 T1rec_r32, real32 dT_r32)
    {
        return (SrvF_FilterCalcKApp_R32_inline(T1rec_r32, dT_r32));
    }
/* SRVF_FILTERCALCKAPP_R32_LOCATION != SRVF_LOCATION_INLINE */
#endif
