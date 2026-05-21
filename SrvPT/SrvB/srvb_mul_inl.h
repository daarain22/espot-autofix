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

#ifndef _SRVB_MUL_INL_H
#define _SRVB_MUL_INL_H

/*
 ***********************************************************************************************************************
 *
 * List of Functions
 *
 * SrvB_MulAdd_S32S32S32_S16    SrvB_MulAdd_U32U32U32_U16
 * SrvB_MulAdd_S32S32S32_S32    SrvB_MulAdd_U32U32U32_U32
 *
 ***********************************************************************************************************************
 */


/*
 ***********************************************************************************************************************
 *
 *
 *
 * MUL ADD FUNCTIONS
 *
 *
 *
 ***********************************************************************************************************************
 */

/**
 ***********************************************************************************************************************
 * SrvB_MulAdd_U32U32U32_U16
 *
 * \brief Multiplies two uint32 variables, adds a third one and limits the result to an uint16
 *
 * \param    uint32 X_u32
 * \param    uint32 Y_u32
 * \param    uint32 Z_u32
 * \return   uint16
 * \retval   ((X_u32 * Y_u32) + Z_u32 )saturated to uint16
 *
 ***********************************************************************************************************************
 */
LOCAL_INLINE uint16 SrvB_MulAdd_U32U32U32_U16_inline(uint32 X_u32, uint32 Y_u32, uint32 Z_u32)
{
#if (SRVB_CFG_OPTIMIZATION == SRVB_CFG_TC27XX)
    return (SrvB_TC27Asm_MulAdd_U32U32U32_U16_inline(X_u32,Y_u32,Z_u32));
#elif (SRVB_CFG_OPTIMIZATION == SRVB_CFG_MPCCOMMON)
    return (SrvB_JDPAsm_MulAdd_U32U32U32_U16_inline(X_u32,Y_u32,Z_u32)); 
#elif (SRVB_CFG_OPTIMIZATION == SRVB_CFG_MPCCUT2)
    return (SrvB_JDPCut2Asm_MulAdd_U32U32U32_U16_inline(X_u32,Y_u32,Z_u32)); 
#else

    uint64  res1_u64;
    uint64  res2_u64;

    /* interim res */
    res1_u64 = (((uint64)X_u32) * ((uint64)Y_u32));
    res2_u64 = res1_u64 + ((uint64)Z_u32);

    /* limitation */
    res2_u64 = ((res2_u64 >= ((uint64)MAXUINT16)) ? ((sint64)MAXUINT16) : res2_u64);

    return ((uint16)res2_u64);

#endif
}

/**
 ***********************************************************************************************************************
 * SrvB_MulAdd_S32S32S32_S16
 *
 * \brief Multiplies two sint32 variables, adds a third one and limits the result to a sint16
 *
 * \param    sint32 X_s32
 * \param    sint32 Y_s32
 * \param    sint32 Z_s32
 * \return   sint16
 * \retval   ((X_s32 * Y_s32) + Z_s32 )saturated to sint16
 *
 ***********************************************************************************************************************
 */
LOCAL_INLINE sint16 SrvB_MulAdd_S32S32S32_S16_inline(sint32 X_s32, sint32 Y_s32, sint32 Z_s32)
{
#if (SRVB_CFG_OPTIMIZATION == SRVB_CFG_TC27XX)
    return (SrvB_TC27Asm_MulAdd_S32S32S32_S16_inline(X_s32,Y_s32,Z_s32));
#elif (SRVB_CFG_OPTIMIZATION == SRVB_CFG_MPCCOMMON)
    return (SrvB_JDPAsm_MulAdd_S32S32S32_S16_inline(X_s32,Y_s32,Z_s32));
#elif (SRVB_CFG_OPTIMIZATION == SRVB_CFG_MPCCUT2)
    return (SrvB_JDPCut2Asm_MulAdd_S32S32S32_S16_inline(X_s32,Y_s32,Z_s32));
#else

    sint64 res1_s64;
    sint64 res2_s64;

    /* interim res */
    res1_s64 = (sint64)X_s32 * Y_s32;
    res2_s64 = res1_s64 + ((sint64) Z_s32);

    /* limitation */
    res2_s64 = ((res2_s64 >= ((sint64)MAXSINT16)) ? ((sint64)MAXSINT16)
                : ((res2_s64 <= ((sint64)MINSINT16)) ? ((sint64)MINSINT16)
                   : res2_s64));


    return ((sint16)res2_s64);

#endif

}


/**
 ***********************************************************************************************************************
 * SrvB_MulAdd_U32U32U32_U32
 *
 * \brief Multiplies two uint32 variables, adds a third one and limits the result to an uint32
 *
 * \param    uint32 X_u32
 * \param    uint32 Y_u32
 * \param    uint32 Z_u32
 * \return   uint32
 * \retval   ((X_u32 * Y_u32) + Z_u32 )saturated to uint32
 *
 ***********************************************************************************************************************
 */
LOCAL_INLINE uint32 SrvB_MulAdd_U32U32U32_U32_inline(uint32 X_u32, uint32 Y_u32, uint32 Z_u32)
{
#if (SRVB_CFG_OPTIMIZATION == SRVB_CFG_TC27XX)
    return (SrvB_TC27Asm_MulAdd_U32U32U32_U32_inline(X_u32,Y_u32,Z_u32));
#elif (SRVB_CFG_OPTIMIZATION == SRVB_CFG_MPCCOMMON)
    return (SrvB_JDPAsm_MulAdd_U32U32U32_U32_inline(X_u32,Y_u32,Z_u32));
#elif (SRVB_CFG_OPTIMIZATION == SRVB_CFG_MPCCUT2)
    return (SrvB_JDPCut2Asm_MulAdd_U32U32U32_U32_inline(X_u32,Y_u32,Z_u32));
#else

    uint64  res1_u64;
    uint64  res2_u64;

    /* interim res */
    res1_u64 = (((uint64)X_u32) * ((uint64)Y_u32));
    res2_u64 = res1_u64 + ((uint64)Z_u32);

    /* limitation */
    res2_u64 = ((res2_u64 >= ((sint64)MAXUINT32)) ? ((sint64)MAXUINT32) : res2_u64);

    return( (uint32)res2_u64);

#endif
}

/**
 ***********************************************************************************************************************
 * SrvB_MulAdd_S32S32S32_S32
 *
 * \brief Multiplies two sint32 variables, adds a third one and limits the result to a sint32
 *
 * \param    sint32 X_s32
 * \param    sint32 Y_s32
 * \param    sint32 Z_s32
 * \return   sint32
 * \retval   ((X_s32 * Y_s32) + Z_s32 )saturated to sint32
 *
 ***********************************************************************************************************************
 */
LOCAL_INLINE sint32 SrvB_MulAdd_S32S32S32_S32_inline(sint32 X_s32, sint32 Y_s32, sint32 Z_s32)
{
#if (SRVB_CFG_OPTIMIZATION == SRVB_CFG_TC27XX)
    return (SrvB_TC27Asm_MulAdd_S32S32S32_S32_inline(X_s32,Y_s32,Z_s32));
#elif (SRVB_CFG_OPTIMIZATION == SRVB_CFG_MPCCOMMON)
    return (SrvB_JDPAsm_MulAdd_S32S32S32_S32_inline(X_s32,Y_s32,Z_s32)); 
#elif (SRVB_CFG_OPTIMIZATION == SRVB_CFG_MPCCUT2)
    return (SrvB_JDPCut2Asm_MulAdd_S32S32S32_S32_inline(X_s32,Y_s32,Z_s32)); 
#else

    sint64  res1_s64;
    sint64  res2_s64;

    /* interim res */
    res1_s64 = (((sint64)X_s32) * ((sint64)Y_s32));
    res2_s64 = res1_s64 + ((sint64)Z_s32);

    /* limitation */
    res2_s64 = ((res2_s64 >= ((sint64)MAXSINT32)) ? ((sint64)MAXSINT32)
                : ((res2_s64 <= ((sint64)MINSINT32)) ? ((sint64)MINSINT32)
                   : res2_s64));

    return ((sint32)res2_s64);

#endif
}

/* SRVB_MUL_INL_H */
#endif
