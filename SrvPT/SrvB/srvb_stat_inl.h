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

#ifndef _SRVB_STAT_INL_H
#define _SRVB_STAT_INL_H

/*
 ***********************************************************************************************************************
 *
 *  List of functions:
 *
 * SrvB_AverageSliding_S16_inline   SrvB_AverageSliding_S32_inline
 
 * SrvB_Neg_S32_S16            SrvB_Neg_S32_S32             SrvB_Neg_S32_S8
 * SrvB_Neg_S32_U16            SrvB_Neg_S32_U32             SrvB_Neg_S32_U8
 * SrvB_Neg_U32_S16            SrvB_Neg_U32_S32             SrvB_Neg_U32_S8
 *
 ***********************************************************************************************************************
 */




 /*
 *********************************************************************************************************************
 *
 *  SrvB_AverageSliding_S16
 *
 * \brief The function calculates the new average of listed values, after a swap of one defined value.
 *
 * \param  SrvB_AvrgsldngS16_t*     Struct_pst      pointer to an Array of sint16 operands X[i]
 * \param   sint16                  Inp_s16         value of a defined operand to swap
 * \return  sint16
 * \retval  sum(X[i])/n                             average of the listed sint16 operands past swap
 ***********************************************************************************************************************
 */
LOCAL_INLINE sint16 SrvB_AverageSliding_S16_inline(SrvB_AvrgsldngS16_t *const Struct_cpst, sint16 Inp_s16)
{

     sint32 tmp_s32;

     /* calculate the new sum */
     Struct_cpst->sum_s32     = ((Struct_cpst->sum_s32 - ((sint32) (*(Struct_cpst->act_ps16)))) + ((sint32) (Inp_s16)));

     /* swap the actual value (act) against the new one (Inp) */
     *Struct_cpst->act_ps16   = Inp_s16;

     /* compare references */
     if( Struct_cpst->act_ps16 == Struct_cpst->end_ps16 )
     {
         /* close the  memory loop */
         Struct_cpst->act_ps16 = Struct_cpst->beg_ps16;
     }
     else
     {
         /* actualize actual reference */
         (Struct_cpst->act_ps16)++;
     }

     tmp_s32 = (Struct_cpst->sum_s32 / ((sint32)(Struct_cpst->N_u8)));

     return ((sint16)(tmp_s32));

}


/*
 ***********************************************************************************************************************
 *
 * SrvB_AverageSliding_S32
 *
 * \brief The function calculates the new average of listed values, after a swap of one defined value. *     .
 *
 *
 * \param   SrvB_AvrgsldngS32_t*        Struct_cpst      pointer to an Array of sint16 operands
 * \param   sint32                      Inp_s32          value of a defined operand to swap
 * \return
 * \retval  sum(X[i])/n,                                 average of the listed sint32 operands past swap
 ***********************************************************************************************************************
*/
LOCAL_INLINE sint32 SrvB_AverageSliding_S32_inline(SrvB_AvrgsldngS32_t *const Struct_cpst, sint32 Inp_s32)
{

     /* calculate the new sum */
     Struct_cpst->sum_s64      = ((Struct_cpst->sum_s64 - ((sint64) (*(Struct_cpst->act_ps32)))) + ((sint64) (Inp_s32)));

     /* swap the actual value (act) against the new one (Inp) */
     *Struct_cpst->act_ps32    = Inp_s32;

     /* compare references */
     if( Struct_cpst->act_ps32 == Struct_cpst->end_ps32 )
     {
         /* close the  memory loop */
         Struct_cpst->act_ps32 = Struct_cpst->beg_ps32;
     }
     else
     {
         /* actualize actual reference */
         (Struct_cpst->act_ps32)++;
     }

     return (SrvB_Div_S64S32_S32(Struct_cpst->sum_s64, (sint32)Struct_cpst->N_u8));

}


 /*
 **********************************************************************************************************************
 *
 *
 *
 * NEGATION FUNCTIONS
 *
 *
 *
 **********************************************************************************************************************
 */
 
/**
 **********************************************************************************************************************
 * SrvB_Neg_S32_S32
 *
 * \brief Invert the sign of a sint32 number.
 *
 * The output is satured to prevent under/overflows.
 * Foumlua: b = -1 * a
 * Examle 1:  a = 5 -> b = -5
 * Examle 2:  a = MINSINT32 -> b = MAXSINT32
 *
 * Warning: Users of assembler implementation must not input MINSINT32!
 *
 * \param   sint32  X_s32    Input value
 * \return  sint32  Input value with inverted sign, satured
 **********************************************************************************************************************
 */
LOCAL_INLINE sint32 SrvB_Neg_S32_S32_inline(sint32 X_s32)
{
#if (SRVB_CFG_OPTIMIZATION == SRVB_CFG_TC27XX)
    return (SrvB_TC27Asm_Neg_S32_S32_inline(X_s32));
#elif (SRVB_CFG_OPTIMIZATION == SRVB_CFG_MPCCOMMON) 
    return (SrvB_JDPAsm_Neg_S32_S32_inline(X_s32));
#elif (SRVB_CFG_OPTIMIZATION == SRVB_CFG_MPCCUT2)
    return (SrvB_JDPCut2Asm_Neg_S32_S32_inline(X_s32)); 
#else

    X_s32 = ((sint32) ~((uint32) X_s32));
    return ( (X_s32 != MAXSINT32) ? (X_s32 + 1) : (X_s32) );
    
#endif
}


/**
**********************************************************************************************************************
* SrvB_Neg_S32_S16
*
* \brief Invert the sign of a sint32 number.
*
* The output is satured to prevent under/overflows.
* Foumlua: b = -1 * a
* Examle 1:  a = 5 -> b = -5
* Examle 2:  a = MINSINT32 -> b = MAXSINT16
*
* \param   sint32  X_s32    Input value
* \return  sint16  Input value with inverted sign, satured
**********************************************************************************************************************
*/
LOCAL_INLINE sint16 SrvB_Neg_S32_S16_inline(sint32 X_s32)
{
    X_s32 = SrvB_Neg_S32_S32_inline(X_s32);
    return ( (sint16) SrvB_TypeLimiter_S32_S16_inline(X_s32) );
}


/**
**********************************************************************************************************************
* SrvB_Neg_S32_S8
*
* \brief Invert the sign of a sint32 number.
*
* The output is satured to prevent under/overflows.
* Foumlua: b = -1 * a
* Examle 1:  a = 5 -> b = -5
* Examle 2:  a = MINSINT32 -> b = MAXSINT8
*
* \param   sint32  X_s32    Input value
* \return  sint8  Input value with inverted sign, satured
**********************************************************************************************************************
*/
LOCAL_INLINE sint8 SrvB_Neg_S32_S8_inline(sint32 X_s32)
{
    X_s32 = SrvB_Neg_S32_S32_inline(X_s32);
    return ( (sint8) SrvB_TypeLimiter_S32_S8_inline(X_s32) );
}


/**
**********************************************************************************************************************
* SrvB_Neg_S32_U16
*
* \brief Invert the sign of a sint32 number.
*
* The output is satured to prevent under/overflows.
* Foumlua: b = -1 * a
* Examle 1:  a = 5 -> b = -5
* Examle 2:  a = MINSINT32 -> b = MAXUINT16
*
* \param   sint32  X_s32    Input value
* \return  uint16  Input value with inverted sign, satured
**********************************************************************************************************************
*/
LOCAL_INLINE uint16 SrvB_Neg_S32_U16_inline(sint32 X_s32)
{
    X_s32 = SrvB_Neg_S32_S32_inline(X_s32);
    return ( (uint16) SrvB_TypeLimiter_S32_U16_inline(X_s32) );
}


/**
**********************************************************************************************************************
* SrvB_Neg_S32_U32
*
* \brief Invert the sign of a sint32 number.
*
* The output is satured to prevent under/overflows.
* Foumlua: b = -1 * a
* Examle 1:  a = 5 -> b = -5
* Examle 2:  a = MINSINT32 -> b = MAXSINT32+1
*
* \param   sint32  X_s32    Input value
* \return  uint32  Input value with inverted sign, satured
**********************************************************************************************************************
*/
LOCAL_INLINE uint32 SrvB_Neg_S32_U32_inline(sint32 X_s32)
{
#if (SRVB_CFG_OPTIMIZATION == SRVB_CFG_TC27XX)
    return (SrvB_TC27Asm_Neg_S32_U32_inline(X_s32));
#elif ((SRVB_CFG_OPTIMIZATION == SRVB_CFG_MPCCOMMON) || (SRVB_CFG_OPTIMIZATION == SRVB_CFG_MPCCUT2)) 
    return (SrvB_JDPAsm_Neg_S32_U32_inline(X_s32));
#else

    /* normal case */
    if(X_s32!=MINSINT32)
    {
        X_s32 = SrvB_Neg_S32_S32_inline(X_s32);
        return ( (uint32) SrvB_TypeLimiter_S32_U32_inline(X_s32) );
    }
    /* special case */
    else
    {
        return ( ((uint32) MAXSINT32) + 1 );
    }
    
#endif
}


/**
 **********************************************************************************************************************
 * SrvB_Neg_S32_U8
 *
 * \brief Invert the sign of a sint32 number.
 *
 * The output is satured to prevent under/overflows.
 * Foumlua: b = -1 * a
 * Examle 1:  a = 5 -> b = -5
 * Examle 2:  a = MINSINT32 -> b = MAXUINT8
 *
 * \param   sint32  X_s32    Input value
 * \return  uint8  Input value with inverted sign, satured
 **********************************************************************************************************************
 */
LOCAL_INLINE uint8 SrvB_Neg_S32_U8_inline(sint32 X_s32)
{
    X_s32 = SrvB_Neg_S32_S32_inline(X_s32);
    return ((uint8)SrvB_TypeLimiter_S32_U8_inline(X_s32));
}


/**
 **********************************************************************************************************************
 * SrvB_Neg_U32_S32
 *
 * \brief Invert the sign of a uint32 number.
 *
 * The output is satured to prevent under/overflows.
 * Foumlua: b = -1 * a
 * Examle 1:  a = 5 -> b = -5
 * Examle 2:  a = MINSINT32 -> b = MAXSINT32
 *
 * \param   uint32  X_u32    Input value
 * \return  sint32  Input value with inverted sign, satured
 **********************************************************************************************************************
 */
LOCAL_INLINE sint32 SrvB_Neg_U32_S32_inline(uint32 X_u32)
{
#if (SRVB_CFG_OPTIMIZATION == SRVB_CFG_TC27XX)
    return (SrvB_TC27Asm_Neg_U32_S32_inline(X_u32));
#elif ((SRVB_CFG_OPTIMIZATION == SRVB_CFG_MPCCOMMON) || (SRVB_CFG_OPTIMIZATION == SRVB_CFG_MPCCUT2)) 
    return (SrvB_JDPAsm_Neg_U32_S32_inline(X_u32));
#else

    sint32 temp_s32;
    /* in range */
    if( X_u32 < ( ((uint32) MAXSINT32) + 1 ) )
    {
        temp_s32 = SrvB_Neg_S32_S32_inline( (sint32) X_u32 );
    }
    /* out of range */
    else
    {
        temp_s32 = MINSINT32;
    }

    return (temp_s32);

#endif
}


/**
**********************************************************************************************************************
* SrvB_Neg_U32_S16
*
* \brief Invert the sign of a sint32 number.
*
* The output is satured to prevent under/overflows.
* Foumlua: b = -1 * a
* Examle 1:  a = 5 -> b = -5
* Examle 2:  a = MINSINT32 -> b = MAXSINT16
*
* \param   uint32  X_u32    Input value
* \return  sint16  Input value with inverted sign, satured
**********************************************************************************************************************
*/
LOCAL_INLINE sint16 SrvB_Neg_U32_S16_inline(uint32 X_u32)
{
    return ((sint16)SrvB_TypeLimiter_S32_S16_inline(SrvB_Neg_U32_S32_inline(X_u32)));
}


/**
**********************************************************************************************************************
* SrvB_Neg_U32_S8
*
* \brief Invert the sign of a sint32 number.
*
* The output is satured to prevent under/overflows.
* Foumlua: b = -1 * a
* Examle 1:  a = 5 -> b = -5
* Examle 2:  a = MINSINT32 -> b = MAXSINT8
*
* \param   uint32  X_u32    Input value
* \return  sint8   Input value with inverted sign, satured
**********************************************************************************************************************
*/
LOCAL_INLINE sint8 SrvB_Neg_U32_S8_inline(uint32 X_u32)
{
    return ((sint8)SrvB_TypeLimiter_S32_S8_inline(SrvB_Neg_U32_S32_inline(X_u32)));
}


/* SRVB_STAT_INL_H */
#endif
