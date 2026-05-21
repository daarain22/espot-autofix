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

#ifndef SRVF_CONVERT_H_
#define SRVF_CONVERT_H_

/* SRVF_EXTRACT_FLOATBITFIELDS_R32_LOCATION **********************************************************************************************/
#if (SRVF_EXTRACT_FLOATBITFIELDS_R32_LOCATION == SRVF_LOCATION_CACHED)

    extern void SrvF_Extract_FloatBitFields_R32(real32 X_r32,uint32* sign_pu32,
                            uint32* exponent_pu32,uint32* mantissa_pu32);

#elif (SRVF_EXTRACT_FLOATBITFIELDS_R32_LOCATION == SRVF_LOCATION_INLINE)

    #define SrvF_Extract_FloatBitFields_R32 SrvF_Extract_FloatBitFields_R32_inline

#elif (SRVF_EXTRACT_FLOATBITFIELDS_R32_LOCATION == SRVF_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern void SrvF_Extract_FloatBitFields_R32(real32 X_r32,
                        uint32* sign_pu32,uint32* exponent_pu32,uint32* mantissa_pu32));

#else
    #error >>>> 'Configuration for SrvF_Extract_FloatBitFields_R32 is not supported'

/* SRVF_EXTRACT_FLOATBITFIELDS_R32_LOCATION */
#endif


#endif /* SRVF_CONVERT_H_ */
