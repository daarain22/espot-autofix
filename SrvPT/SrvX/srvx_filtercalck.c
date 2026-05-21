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
#include "srvx_inf.h"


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


#if (SRVX_FILTERCALCK_U16_LOCATION != SRVX_LOCATION_INLINE)
    uint16 SrvX_FilterCalcK_U16(sint32 T1rec_s32, sint32 dT_s32)
    {
        return (SrvX_FilterCalcK_U16_inline(T1rec_s32, dT_s32));
    }
/* SRVX_FILTERCALCK_U16_LOCATION != SRVX_LOCATION_INLINE */
#endif


#if (SRVX_FILTERCALCKAPP_U16_LOCATION != SRVX_LOCATION_INLINE)
    uint16 SrvX_FilterCalcKApp_U16(sint32 T1rec_s32, sint32 dT_s32)
    {
        return (SrvX_FilterCalcKApp_U16_inline(T1rec_s32, dT_s32));
    }
/* SRVX_FILTERCALCKAPP_U16_LOCATION != SRVX_LOCATION_INLINE */
#endif
