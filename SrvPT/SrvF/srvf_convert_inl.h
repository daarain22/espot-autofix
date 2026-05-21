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

#ifndef SRVF_CONVERT_INL_H_
#define SRVF_CONVERT_INL_H_


 /**
  *******************************************************************************************************************
  * SrvF_FloatBitPatternExtract_U32_inline
  *
  * \brief Functionality extract the float bit fields and returns as uint32.
  *    This a private function of SrvF.
  *
  */
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
    LOCAL_INLINE uint32 SrvF_FloatBitPatternExtract_U32_inline(real32 X_r32)
    {
        uint32 integer_u32;
        asm volatile ("" : "=d" (integer_u32) : "0" (X_r32));
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement; MR12 RULE 9.1 VIOLATION:  the variable is written in the asm statement */ 
        return integer_u32;

    }
    LOCAL_INLINE real32 SrvF_StoreU32PatternInFloat_R32(uint32 X_u32)
    {
        real32 flt_r32;
        asm volatile ("" : "=d" (flt_r32) : "0" (X_u32));
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement; MR12 RULE 9.1 VIOLATION:  the variable is written in the asm statement */ 
        return flt_r32;

    }
#else
    LOCAL_INLINE uint32 SrvF_FloatBitPatternExtract_U32_inline(real32 X_r32)
    {
        uint32 integer_u32;
        asm volatile ("" : "=r" (integer_u32) : "0" (X_r32));
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement; MR12 RULE 9.1 VIOLATION:  the variable is written in the asm statement */ 
        return integer_u32;

    }
    LOCAL_INLINE real32 SrvF_StoreU32PatternInFloat_R32(uint32 X_u32)
    {
        real32 flt_r32;
        asm volatile ("" : "=r" (flt_r32) : "0" (X_u32));
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement; MR12 RULE 9.1 VIOLATION:  the variable is written in the asm statement */ 
        return flt_r32;

    }
#endif
 /**
  *******************************************************************************************************************
  * SrvF_Extract_FloatBitFields_R32
  *
  * \brief Functionality split the float bit fields and update vis respective pointers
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

LOCAL_INLINE void SrvF_Extract_FloatBitFields_R32_inline(real32 X_r32,uint32* sign_pu32,
                                                  uint32* exponent_pu32,uint32* mantissa_pu32)
{
     uint32 input1_u32;

     input1_u32 = SrvF_FloatBitPatternExtract_U32_inline(X_r32);
     *sign_pu32     = (input1_u32 >> 31U);
     *mantissa_pu32 = input1_u32 & 0x007FFFFFU;
     *exponent_pu32  = ((input1_u32 >> 23U) & 0x000000FFU);

}

#endif /* SRVF_CONVERT_INL_H_ */

