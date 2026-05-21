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
#include "srvf_inf.h"

/**
 ***********************************************************************************************************************
 * SrvF_Extract_FloatBitFields_R32
 *
 * \brief Functionality split the float bit fields and update via respective pointers
 *
 *
 * Restrictions:
 * The denormal values will not be considered as valid inputs to the  function,
 * and will not be validated/processed .
 * No additional check will be made for overflow/underflow protection.
 *
 * Dependencies: SrvF_FloatBitPatternExtract_U32_inline
 *  -
 *
 * Resources:
 *  -
 *
 * \param     real32   X_r32            Input float value.
 * \param     uint32*  sign_pu32        Pointer with which sign bit is updated.
 * \param     uint32*  exponent_pu32    Pointer with which exponent bits are updated.
 * \param     uint32*  mantissa_pu32    Pointer with which mantissa bits are updated.
 * \return    void
 ***********************************************************************************************************************
 */

#if (SRVF_EXTRACT_FLOATBITFIELDS_R32_LOCATION != SRVF_LOCATION_INLINE)
void SrvF_Extract_FloatBitFields_R32(real32 X_r32,uint32* sign_pu32,uint32* exponent_pu32,uint32* mantissa_pu32)
{
    SrvF_Extract_FloatBitFields_R32_inline(X_r32,sign_pu32,exponent_pu32,mantissa_pu32);
}
#endif

