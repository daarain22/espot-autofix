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

#ifndef _SRVF_SORT_H
#define _SRVF_SORT_H



/* SRVF_MEDIAN_R32_LOCATION *******************************************************************************************/
#if   (SRVF_MEDIAN_R32_LOCATION == SRVF_LOCATION_CACHED)

    real32 SrvF_Median_R32(real32 *const Array_cpr32, uint8 N_u8);

#elif (SRVF_MEDIAN_R32_LOCATION == SRVF_LOCATION_INLINE)

    #error >>>>'SrvF_Median_R32 can\'t be inlined: configuration not supported'

#elif (SRVF_MEDIAN_R32_LOCATION == SRVF_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(real32 SrvF_Median_R32(real32* const Array_cpr32, uint8 N_u8));

#else

    #error >>>>'Configuration for SrvF_Median_R32 not supported'

/* SRVF_MEDIAN_R32_LOCATION */
#endif


/* _SRVF_SORT_H */
#endif
