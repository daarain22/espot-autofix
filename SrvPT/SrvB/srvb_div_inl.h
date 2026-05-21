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



#ifndef _SRVB_DIV_INL_H
#define _SRVB_DIV_INL_H

#define MAXSINT64 0x7FFFFFFFFFFFFFFFLL
#define MINSINT64 ( -(MAXSINT64) -1LL)

/*
 ***********************************************************************************************************************
 *
 * List of Functions
 *
 *     SrvB_Div_U64U32_U32,
 *     SrvB_Div_U64S32_S32,                     SrvB_Div_U64S32_U32,
 *     SrvB_Div_U64U32_S32,
 *
 *     SrvB_Mod_S32S32_S16,                     SrvB_Mod_S32S32_S8,
 *     SrvB_Mod_U32U32_U16,                     SrvB_Mod_U32U32_U8,
 *
 ***********************************************************************************************************************
 */


/*
 ***********************************************************************************************************************
 *
 *
 *
 * INTERNAL ROUTINES
 *
 *
 *
 ***********************************************************************************************************************
 */
#if (SRVB_CFG_OPTIMIZATION != 0)
LOCAL_INLINE sint64u SrvB_DivMod_S32S32_S64_inline(sint32 X_s32, sint32 Y_s32)
{
#if (SRVB_CFG_OPTIMIZATION == SRVB_CFG_TC27XX)
    return (SrvB_TC27Asm_DivMod_S32S32_S64_inline(X_s32,Y_s32));
#elif (SRVB_CFG_OPTIMIZATION == SRVB_CFG_MPCCOMMON)
    return (SrvB_JDPAsm_DivMod_S32S32_S64_inline(X_s32,Y_s32));
#else
    return (SrvB_JDPCut2Asm_DivMod_S32S32_S64_inline(X_s32,Y_s32));
#endif
}
#endif

#if (SRVB_CFG_OPTIMIZATION != 0)
LOCAL_INLINE uint64u SrvB_DivMod_U32U32_U64_inline(uint32 X_u32, uint32 Y_u32)
{
#if (SRVB_CFG_OPTIMIZATION == SRVB_CFG_TC27XX)
    return (SrvB_TC27Asm_DivMod_U32U32_U64_inline(X_u32,Y_u32));
#elif (SRVB_CFG_OPTIMIZATION == SRVB_CFG_MPCCOMMON)
    return (SrvB_JDPAsm_DivMod_U32U32_U64_inline(X_u32,Y_u32));
#else
    return (SrvB_JDPCut2Asm_DivMod_U32U32_U64_inline(X_u32,Y_u32));
#endif
}
#endif


/*
 ***********************************************************************************************************************
 *
 *
 *
 * ARITHMETIC DIVISION with 32 Bit return value.
 *
 *
 *
 ***********************************************************************************************************************
 */

/**
 ***********************************************************************************************************************
 * SrvB_Div_U64U32_U32
 *
 * \brief uint64 uint32 division with uint32 saturation and check on divide by zero.
 *
 * Divide an unsigned 64-bit variable by a unsigned 32-bit variable and return the result as unsigned 32-bit varaible.
 * The result is limited to MAXUINT32 (MINUINT32) to prevent overflow (underflow).
 * Note, this function is used in all other 64bit divisor variants.
 *
 * \param   uint64   X_u64                      Operand 1, unsigned 64-bit variable
 * \param   sint32   Y_u32                      Operand 2, unsigned 32-bit variable
 * \return  uint32   (X_s64 / Y_u32)            Result,  unsigned 32-bit variable
 *
 ***********************************************************************************************************************
 */
LOCAL_INLINE uint32 SrvB_Div_U64U32_U32_inline(uint64 X_u64, uint32 Y_u32)
{
#if (SRVB_CFG_OPTIMIZATION == SRVB_CFG_TC27XX)
    return (SrvB_TC27Asm_Div_U64U32_U32_inline(X_u64,Y_u32));
#elif (SRVB_CFG_OPTIMIZATION == SRVB_CFG_MPCCOMMON)
    return (SrvB_JDPAsm_Div_U64U32_U32_inline(X_u64,Y_u32)); 
#elif (SRVB_CFG_OPTIMIZATION == SRVB_CFG_MPCCUT2)
    return (SrvB_JDPCut2Asm_Div_U64U32_U32_inline(X_u64,Y_u32)); 
#else

    /* MISRA RULE 18.4 VIOLATION: Union is used for efficient implementation */
	uint64u tmp_u64s;
    uint64  res_u64 = 0;
    uint32  tmp_u32;
    uint    i = 0;

    /* create union */
    tmp_u64s.u64 = X_u64;


    /* avoid zero divisor  */
    if(Y_u32 == 0ul)
    {
        /* limitation of result in case of a zero divisor */
        res_u64 = MAXUINT32;
    }
    else if (Y_u32 > 0x7FFFFFFFul)
    {
        /* calculate the interim result */
        tmp_u32 = tmp_u64s.u64s.h;
        res_u64 = ((uint64) tmp_u32);

        /* calculate the rest */
        tmp_u64s.u64 -= ((uint64) tmp_u32) * ((uint64) Y_u32);

        /* as long as the high Bytes are filled */
        while (tmp_u64s.u64s.h > 0)
        {
            /* calculate the interim result */
            tmp_u32 = tmp_u64s.u64s.h;
            res_u64 += ((uint64) tmp_u32);

            /* calculate the rest */
            tmp_u64s.u64 -= ((uint64) tmp_u32) * ((uint64) Y_u32);
        }
        tmp_u32 = tmp_u64s.u64s.l / Y_u32;
        res_u64 += ((uint64) tmp_u32);

        /* limitation  */
        res_u64 = ( (res_u64 > ((uint64)MAXUINT32)) ? ((uint64)MAXUINT32) : res_u64 );
    }
    else
    {
        /* divide the high bytes */
        tmp_u32 = tmp_u64s.u64s.h / Y_u32;

        /* calculate the interim result */
        res_u64 = res_u64 + tmp_u32;

        /* calculate the rest */
        tmp_u64s.u64s.h -= tmp_u32 * Y_u32;

        if ( res_u64 < ((uint64)MAXUINT32) )
        {
            while (i < 32)
            {
                /* go just one bit to the right */
                res_u64      <<= 1U;
                tmp_u64s.u64 <<= 1U;

                /* modulo */
                tmp_u32  = tmp_u64s.u64s.h / Y_u32;

                /*  oddment  */
                tmp_u64s.u64s.h -= tmp_u32 * Y_u32;

                /* new interim result */
                res_u64  = res_u64 + ((uint64)tmp_u32);

                /* limit your further efforts in case of maximum value */
                if ( res_u64 >= ((uint64)MAXUINT32) )
                {
                    i = 32;
                }
                i++;
            }
        }
        /* limitation  */
        res_u64 = ( (res_u64 > ((uint64)MAXUINT32)) ? ((uint64)MAXUINT32) : res_u64 );
    }

    return( (uint32) res_u64 );

#endif
}


/**
 ***********************************************************************************************************************
 * SrvB_Div_U64S32_S32
 *
 * \brief Uint64 sint32 division with sint32 saturation and check on divide by zero.
 *
 * Divide an unsigned 64-bit variable by a signed 32-bit variable and return the result as signed 32-bit variable.
 * The result is limited to MAXSINT32 (MINSINT32)  to prevent overflow (underflow).
 *
 * \param   uint64   X_u64                       Operand 1, unsigned 64-bit variable
 * \param   sint32   Y_s32                       Operand 2, signed 32-bit variable
 * \return   sint32   (X_u64 / Y_s32)            Result, signed 32-bit variable
 *
 ***********************************************************************************************************************
 */
LOCAL_INLINE sint32 SrvB_Div_U64S32_S32_inline(uint64 X_u64, sint32 Y_s32)
{
#if (SRVB_CFG_OPTIMIZATION == SRVB_CFG_TC27XX)
    return (SrvB_TC27Asm_Div_U64S32_S32_inline(X_u64,Y_s32));
#elif (SRVB_CFG_OPTIMIZATION == SRVB_CFG_MPCCOMMON)
    return (SrvB_JDPAsm_Div_U64S32_S32_inline(X_u64,Y_s32));  
#elif (SRVB_CFG_OPTIMIZATION == SRVB_CFG_MPCCUT2)
    return (SrvB_JDPCut2Asm_Div_U64S32_S32_inline(X_u64,Y_s32)); 
#else

    uint32  tmp_u32;
    uint32  div_u32;
    sint32  res_s32 = 1L;


    /* convert the divisor to uint32, calculate the sign of the result */
    /* convert the divisor to uint32, calculate the sign of the result */
    if (Y_s32 < 0L)
    {
        div_u32   = ( (Y_s32 == MINSINT32) ? 0x80000000UL : ((uint32) -Y_s32) );
        res_s32   *= -1L;
    }
    else
    {
        div_u32  = ((uint32) Y_s32 );
    }

    /* 64 bit  uint division, zeroo divisor protection is dane by SrvB_Div_U64U32_U32   */
    tmp_u32 = SrvB_Div_U64U32_U32(X_u64, div_u32);

    if ( tmp_u32 > (uint32) MAXSINT32 )
    {
        res_s32  = ( (res_s32 == -1L) ? MINSINT32 : MAXSINT32 ) ;
    }
    else
    {
        res_s32 *= ((sint32) tmp_u32);
    }

    return( res_s32 );

#endif
}

/**
***********************************************************************************************************************
* SrvB_Div_U64S32_U32
*
* \brief unsint64 sint32 division with uint32 saturation and check on divide by zero.
*
* Divide an unsigned 64-bit variable by a signed 32-bit variable and return the result as unsigned 32-bit. variable
* The result is limited to MAXUINT32  (MINUINT32) to  prevent overflow (underflow).
*
* \param   uint64   X_u64                      Operand 1, unsigned 64-bit variable
* \param   sint32   Y_s32                      Operand 2, signed 32-bit variable
* \return  uint32   (X_u64 / Y_s32)            Result,  unsigned 32-bit variable
*
***********************************************************************************************************************
*/
LOCAL_INLINE uint32 SrvB_Div_U64S32_U32_inline(uint64 X_u64, sint32 Y_s32)
{
#if (SRVB_CFG_OPTIMIZATION == SRVB_CFG_TC27XX)
    return (SrvB_TC27Asm_Div_U64S32_U32_inline(X_u64,Y_s32));
#elif (SRVB_CFG_OPTIMIZATION == SRVB_CFG_MPCCOMMON)
    return (SrvB_JDPAsm_Div_U64S32_U32_inline(X_u64,Y_s32));
#elif (SRVB_CFG_OPTIMIZATION == SRVB_CFG_MPCCUT2)
    return (SrvB_JDPCut2Asm_Div_U64S32_U32_inline(X_u64,Y_s32)); 
#else

    uint32  res_u32;


    /* calculate if the result will be  > MAXUINT321 = 0 */
    if(Y_s32 < 0L)
    {
        res_u32 = 0L;
    }
    else
    {
        /* 64 bit  uint division */
        res_u32 = SrvB_Div_U64U32_U32( X_u64 , (uint32) Y_s32  );
    }

    return( res_u32 );

#endif
}

/**
 ***********************************************************************************************************************
 * SrvB_Div_U64U32_S32
 *
 * \brief unsint64 uint32 division with sint32 saturation and check on divide by zero.
 *
 * Divide an unsigned 64-bit variable by a unsigned 32-bit variable and return the result as signed 32-bit varaible.
 * The result is limited to MAXSINT32 (MINSINT32) to  prevent overflow (underflow).
 *
 * \param   uint64   X_u64                      Operand 1, unsigned 64-bit variable
 * \param   sint32   Y_u32                      Operand 2, unsigned 32-bit variable
 * \return  sint32   (X_s64 / Y_u32)            Result,  signed 32-bit variable
 *
  ***********************************************************************************************************************
 */
LOCAL_INLINE sint32 SrvB_Div_U64U32_S32_inline(uint64 X_u64, uint32 Y_u32)
{
#if (SRVB_CFG_OPTIMIZATION == SRVB_CFG_TC27XX)
    return (SrvB_TC27Asm_Div_U64U32_S32_inline(X_u64,Y_u32));
#elif (SRVB_CFG_OPTIMIZATION == SRVB_CFG_MPCCOMMON)
    return (SrvB_JDPAsm_Div_U64U32_S32_inline(X_u64,Y_u32)); 
#elif (SRVB_CFG_OPTIMIZATION == SRVB_CFG_MPCCUT2)
    return (SrvB_JDPCut2Asm_Div_U64U32_S32_inline(X_u64,Y_u32)); 
#else
    return SrvB_TypeLimiter_U32_S32_inline(SrvB_Div_U64U32_U32_inline(X_u64, Y_u32));
#endif
}


/**
 ***********************************************************************************************************************
 * SrvB_Div_S64S32_S32
 *
 * \brief sint64 sint32 division with sint32 saturation and check on divide by zero.
 *
 * Divide a signed 64-bit variable by a signed 32-bit variable and return the result as signed 32-bit variable.
 * The result is limited to MAXSINT32 (MINSINT32)  to prevent overflow (underflow).
 *
 * \param   sint64   X_s64                      Operand 1, signed   64-bit variable
 * \param   sint32   Y_s32                      Operand 2, signed   32-bit variable
 * \return   sint32   (X_s64 / Y_s32)           Result, signed 32-bit variable
 *
 * \f[ Res_{s32} = \frac{X_{s64}}{Y_{s32}}  \f]
 *
 * \image html https://inside-ws.bosch.com/FIRSTspiritWeb/wcms/wcms_c/media/de/system/layout/logos/bosch_logo~1.gif
 *
 ***********************************************************************************************************************
 */
LOCAL_INLINE sint32 SrvB_Div_S64S32_S32_inline(sint64 X_s64, sint32 Y_s32)
{
#if (SRVB_CFG_OPTIMIZATION == SRVB_CFG_TC27XX)
    return(SrvB_TC27Asm_Div_S64S32_S32_inline(X_s64, Y_s32));
#elif (SRVB_CFG_OPTIMIZATION == SRVB_CFG_MPCCOMMON)
    return(SrvB_JDPAsm_Div_S64S32_S32_inline(X_s64, Y_s32));
#elif (SRVB_CFG_OPTIMIZATION == SRVB_CFG_MPCCUT2)
    return(SrvB_JDPCut2Asm_Div_S64S32_S32_inline(X_s64, Y_s32));
#else
    /* MISRA RULE 18.4 VIOLATION: Union is used for efficient implementation */
	uint64  tmp_u64;
    uint32  tmp_u32;
    uint32  div_u32;
    sint32  res_s32 = 1L;


    /* convert the dividend  to uint64,  calculate the sign of the result */
    if (X_s64 < 0LL)
    {
        tmp_u64   = ((X_s64 < - MAXSINT64) ?  0x8000000000000000ULL :  ((uint64) -X_s64) );
        res_s32   *= -1L;
    }
    else
    {
        tmp_u64  = ((uint64) (X_s64));
    }

    /* convert the divisor to uint32, calculate the sign of the result */
    if (Y_s32 < 0L)
    {
        div_u32   = ((Y_s32 == MINSINT32) ? 0x80000000UL : ((uint32) -Y_s32));
        res_s32   *= -1L;
    }
    else
    {
        div_u32  = ((uint32) (Y_s32));
    }

    /* 64 bit  uint division, zero divisor is avoided by the SrvB_Div_U64U32_U32 routine  */
    tmp_u32 = SrvB_Div_U64U32_U32(tmp_u64, div_u32);

    if (tmp_u32 > ((uint32) MAXSINT32))
    {
        res_s32  = ((res_s32 == -1L) ? MINSINT32 : MAXSINT32);
    }
    else
    {
        res_s32 *= ((sint32) (tmp_u32));
    }

    return( res_s32 );
#endif
}


/*
 ***********************************************************************************************************************
 *
 *
 *
 * ARITHMETIC MODULO DIVISION
 *
 *
 *
 ***********************************************************************************************************************
 */

/**
 **********************************************************************************************************************
 * SrvB_Mod_U32U32_U16
 *
 * \brief Calculates X modulo Y. Checks if Y is zero. In this case the function returns zero.
 *
 * \param           X_u32   Value that will be divided by Y
 * \param           Y_u32   Divisor, that devides X
 * \return          Returns the remainder of the divions X / Y
 **********************************************************************************************************************
 */
LOCAL_INLINE uint16 SrvB_Mod_U32U32_U16_inline (uint32 X_u32, uint32 Y_u32)
{
#if (SRVB_CFG_OPTIMIZATION == SRVB_CFG_NOOPTIMIZATION)

    return (SrvB_TypeLimiter_U32_U16_inline((Y_u32 == 0UL) ? 0UL : (X_u32 % Y_u32)));

#else

    /* MISRA RULE 18.4 VIOLATION: Union is used in Tricore/Hightec specific code. Here union handling is correct.  */
    uint64u temp; /* quotient and remainder */
    uint16 Result_u16;

    temp = SrvB_DivMod_U32U32_U64_inline(X_u32, Y_u32);
    Result_u16 = SrvB_TypeLimiter_U32_U16_inline((uint32)temp.u64s.h);

    return Result_u16;

/* (SRVB_CFG_OPTIMIZATION == SRVB_CFG_NOOPTIMIZATION) */
#endif
}

/**
 **********************************************************************************************************************
 * SrvB_Mod_S32S32_S16
 *
 * \brief Calculates X modulo Y. Checks if Y is zero. In this case the function returns zero.
 *
 * \param           X_s32   Value that will be divided by Y
 * \param           Y_s32   Divisor, that devides X
 * \return          Remainder of the divions X / Y. The sign of the result is the same as X.
 **********************************************************************************************************************
 */
LOCAL_INLINE sint16 SrvB_Mod_S32S32_S16_inline (sint32 X_s32, sint32 Y_s32)
{
#if (SRVB_CFG_OPTIMIZATION == SRVB_CFG_NOOPTIMIZATION)

    return (SrvB_TypeLimiter_S32_S16_inline((Y_s32 == 0UL) ? 0L : (X_s32 % Y_s32)));

#else

    /* MISRA RULE 18.4 VIOLATION: Union is used in Tricore/Hightec specific code. Here union handling is correct.  */
    sint64u temp; /* quotient and remainder */
    sint16 Result_s16;

    temp = SrvB_DivMod_S32S32_S64_inline(X_s32, Y_s32);
    Result_s16 = SrvB_TypeLimiter_S32_S16_inline((sint32)temp.s64s.h);

    return Result_s16;

/* (SRVB_CFG_OPTIMIZATION == SRVB_CFG_NOOPTIMIZATION) */
#endif
}

/**
 **********************************************************************************************************************
 * SrvB_Mod_U32U32_U8
 *
 * \brief Calculates X modulo Y. Checks if Y is zero. In this case the function returns zero.
 *
 * \param           X_u32   Value that will be divided by Y
 * \param           Y_u32   Divisor, that devides X
 * \return          Returns the remainder of the divions X / Y
 **********************************************************************************************************************
 */
LOCAL_INLINE uint8 SrvB_Mod_U32U32_U8_inline (uint32 X_u32, uint32 Y_u32)
{
#if (SRVB_CFG_OPTIMIZATION == SRVB_CFG_NOOPTIMIZATION)

    return (SrvB_TypeLimiter_U32_U8_inline((Y_u32 == 0UL) ? 0UL : (X_u32 % Y_u32)));

#else

    /* MISRA RULE 18.4 VIOLATION: Union is used in Tricore/Hightec specific code. Here union handling is correct.  */
    uint64u temp; /* quotient and remainder */
    uint8 Result_u8;

    temp = SrvB_DivMod_U32U32_U64_inline(X_u32, Y_u32);
    Result_u8 = SrvB_TypeLimiter_U32_U8_inline((uint32)temp.u64s.h);

    return Result_u8;

/* (SRVB_CFG_OPTIMIZATION == SRVB_CFG_NOOPTIMIZATION) */
#endif
}

/**
 **********************************************************************************************************************
 * SrvB_Mod_S32S32_S8
 *
 * \brief Calculates X modulo Y. Checks if Y is zero. In this case the function returns zero.
 *
 * \param           X_s32   Value that will be divided by Y
 * \param           Y_s32   Divisor, that devides X
 * \return          Returns the remainder of the divions X / Y. The sign of the result is the same as X.
 **********************************************************************************************************************
 */
LOCAL_INLINE sint8 SrvB_Mod_S32S32_S8_inline (sint32 X_s32, sint32 Y_s32)
{
#if (SRVB_CFG_OPTIMIZATION == SRVB_CFG_NOOPTIMIZATION)

    return (SrvB_TypeLimiter_S32_S8_inline((Y_s32 == 0UL) ? 0L : (X_s32 % Y_s32)));

#else

    /* MISRA RULE 18.4 VIOLATION: Union is used in Tricore/Hightec specific code. Here union handling is correct.  */
    sint64u temp; /* quotient and remainder */
    sint8 Result_s8;

    temp = SrvB_DivMod_S32S32_S64_inline(X_s32, Y_s32);
    Result_s8 = SrvB_TypeLimiter_S32_S8_inline((sint32)temp.s64s.h);

    return Result_s8;

/* (SRVB_CFG_OPTIMIZATION == SRVB_CFG_NOOPTIMIZATION) */
#endif
}


/* _SRVB_DIV_INL_H */
#endif

