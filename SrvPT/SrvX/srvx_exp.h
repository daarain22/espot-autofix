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

#ifndef _SRVX_EXP_H
#define _SRVX_EXP_H

/**
 ***************************************************************************************************
 * \moduledescription
 *                      Exponential function. Calculated via interpolation of precaluclated array
 *
 * \scope               API
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */

#if   (SRVX_EXP_LOCATION == SRVX_LOCATION_CACHED)

    extern sint32 SrvX_Exp(sint32 X_s32);

#elif (SRVX_EXP_LOCATION == SRVX_LOCATION_INLINE)

    #error >>>>'The function SrvX_Exp can\'t be inlined: Configuration not supported'

#elif (SRVX_EXP_LOCATION == SRVX_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern sint32 SrvX_Exp(sint32 X_s32));

#else

    #error >>>> 'Configuration for SrvX_Exp not supported'

 /* SRVX_EXP_LOCATION */
#endif


/* SRVX_EXP_H */
#endif
