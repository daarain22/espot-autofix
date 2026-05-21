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

#ifndef _SRVF_CONTROLLER_H
#define _SRVF_CONTROLLER_H


/* SRVF_CALCTEQ_R32_LOCATION ******************************************************************************************/
#if (SRVF_CALCTEQ_R32_LOCATION == SRVF_LOCATION_CACHED)

    extern real32 SrvF_CalcTeQ_R32(real32 T1rec_r32, real32 dT_r32);

#elif (SRVF_CALCTEQ_R32_LOCATION == SRVF_LOCATION_INLINE)

    #define SrvF_CalcTeQ_R32 SrvF_CalcTeQ_R32_inline

#elif (SRVF_CALCTEQ_R32_LOCATION == SRVF_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern real32 SrvF_CalcTeQ_R32(real32 T1rec_r32, real32 dT_r32));

#else
    #error >>>> 'Configuration for SrvF_CalcTeQ_R32 is not supported'

/* SRVF_CALCTEQ_R32_LOCATION */
#endif


/* _SRVF_CONTROLLER_H */
#endif
