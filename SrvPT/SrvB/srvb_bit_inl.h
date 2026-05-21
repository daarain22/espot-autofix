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

#ifndef _SRVB_BIT_INL_H
#define _SRVB_BIT_INL_H


/*
 **********************************************************************************************************************
 *
 * List of functions:
 *
 * SrvB_SetBitAtmcU32           SrvB_SetBitAtmcNearU32
 *
 * SrvB_ClrBitAtmcU32           SrvB_ClrBitAtmcNearU32
 *
 * SrvB_PutBitAtmcU32           SrvB_PutBitAtmcNearU32
 *
 * SrvB_PutBitFieldU32          SrvB_PutBitFieldU16         SrvB_PutBitFieldU8
 *
 * SrvB_LeadingOnes_U32_S32     SrvB_LeadingZeros_U32_S32   SrvB_LeadingSigns_S32_S32
 * SrvB_BitPosLSBU32            SrvB_BitPosMSBU32
 *
 * SrvB_ParityOdd_U32_B         SrvB_ParityOdd_S32_B
 * SrvB_ParityEven_U32_B        SrvB_ParityEven_S32_B
 *
 **********************************************************************************************************************
 */

/*
 **********************************************************************************************************************
 *
 *
 *
 * BIT MANIPULATION FUNCTIONS
 *
 *
 *
 **********************************************************************************************************************
 */

/**
 **********************************************************************************************************************
 * SrvB_PutBitFieldU32
 *
 * \brief Inside the variable Base_pu32 a welldefined segment of the bitfield Val_u32 will be insertet.
 * Starting from the LSB, the segment of Val_u32 to insert, is described by the length Len_u32.
 * Insertion in Base_pu32 starts at the position Pos_u32.
 *
 * \param   uint32  Base_pu32  pointer to a 32 bit-variable, within the bitfield to be replaced
 * \param   uint32  Pos_u32    position of the first bit to be replaced.
 * \param   uint32  Len_u32    number of bits to insert
 * \param   uint32  Val_u32    variavle within the bitsequence to insert
 * \return  void
 **********************************************************************************************************************
*/
LOCAL_INLINE void SrvB_PutBitFieldU32_inline(uint32* Base_pu32, uint32 Pos_u32, uint32 Len_u32,
                                                        uint32 Val_u32)
{
    /* MISRA RULE 43 VIOLATION: False interpretation of the operator ~ */
    *Base_pu32 = (((uint32)( ~ ((MAXUINT32 >> (32UL - Len_u32)) << Pos_u32))) & *Base_pu32 )
                 | (((MAXUINT32 >> (32UL - Len_u32)) & Val_u32) << Pos_u32);
}


/**
 **********************************************************************************************************************
 * SrvB_PutBitFieldU16
 *
 * \brief Inside the variable Base_pu16 a welldefined segment of the bitfield Val_u16 will be insertet.
 * Starting from the LSB, the segment of Val_u16 to insert, is described by the length Len_u32.
 * Insertion in Base_pu16 starts at the position Pos_u32.
 *
 * \param   uint16  Base_pu16  pointer to a 32 bit-variable, within the bitfield to be replaced
 * \param   uint32  Pos_u32    position of the first bit to be replaced.
 * \param   uint32  Len_u32    number of bits to insert
 * \param   uint16  Val_u16    variavle within the bitsequence to insert
 * \return  void
 **********************************************************************************************************************
*/
LOCAL_INLINE void SrvB_PutBitFieldU16_inline(uint16* Base_pu16, uint32 Pos_u32, uint32 Len_u32,
                                                        uint16 Val_u16)
{
    uint16 temp_u16;
    temp_u16 = ((uint16)65535 >> (16UL - Len_u32));
    /* MISRA RULE 37,43 VIOLATION: False interpretation of the operator ~ */
    *Base_pu16 = (( ~ (temp_u16 << Pos_u32)) & *Base_pu16)
               | ((temp_u16 & Val_u16) << Pos_u32);
}


/**
 **********************************************************************************************************************
 * SrvB_PutBitFieldU8
 *
 * \brief Inside the variable Base_pu8 a well defined segment of the bitfield Val_u8 will be inserted.
 * Starting from the LSB, the segment of Val_u8 to insert, is described by the length Len_u32.
 * Insertion in Base_pu8 starts at the position Pos_u32.
 *
 * \param   uint8   Base_pu8   pointer to a 32 bit-variable, within the bitfield to be replaced
 * \param   uint32  Pos_u32    position of the first bit to be replaced.
 * \param   uint32  Len_u32    number of bits to insert
 * \param   uint8   Val_u8     variable within the bit sequence to insert
 * \return  void
 **********************************************************************************************************************
*/
LOCAL_INLINE void SrvB_PutBitFieldU8_inline(uint8 *Base_pu8, uint32 Pos_u32, uint32 Len_u32, uint8 Val_u8)
{
    uint8 temp_u8;
    temp_u8 = (255U >> (8UL - Len_u32));
    /* MISRA RULE 37,43 VIOLATION: False interpretation of the operator ~ */
    *Base_pu8 = (( ~ (temp_u8 << Pos_u32)) & *Base_pu8)
                | ((temp_u8 & Val_u8) << Pos_u32);
}


/**
 **********************************************************************************************************************
 * SrvB_LeadingOnes_U32_S32
 *
 * \brief Count the sequence of ones, starting at the MSB.
 *
 * \param       Base_u32  variable to examined
 * \return      sint32
 **********************************************************************************************************************
 */
LOCAL_INLINE sint32 SrvB_LeadingOnes_U32_S32_inline(uint32 Base_u32)
{
#if (SRVB_CFG_OPTIMIZATION == SRVB_CFG_TC27XX)
    return(SrvB_TC27Asm_LeadingOnes_U32_S32_inline(Base_u32));
#elif ((SRVB_CFG_OPTIMIZATION == SRVB_CFG_MPCCOMMON) || (SRVB_CFG_OPTIMIZATION == SRVB_CFG_MPCCUT2)) 
    return(SrvB_JDPAsm_LeadingOnes_U32_S32_inline(Base_u32));
#else

    sint32 res_s32;
    uint32 mask_tmp;


    /* start from bit number 31 */
    mask_tmp = (1UL << 31U);

    /* initialise the counter */
    res_s32 = 0;

    while (Base_u32 & mask_tmp)
    {
        /* the current bit is set: increment the counter */
        res_s32++;
        /* shift the mask, for the next test */
        mask_tmp = mask_tmp >> 1U;
    }

    return (res_s32);

#endif
}


/**
 **********************************************************************************************************************
 * SrvB_LeadingZeros_U32_S32
 *
 * \brief Count the number of consecutives zeros from the MSB.
 *
 * \param       base    Base address
 * \return      sint32
 **********************************************************************************************************************
 */
LOCAL_INLINE sint32 SrvB_LeadingZeros_U32_S32_inline(uint32 Base_u32)
{
#if (SRVB_CFG_OPTIMIZATION == SRVB_CFG_TC27XX)
    return(SrvB_TC27Asm_LeadingZeros_U32_S32_inline(Base_u32));
#elif ((SRVB_CFG_OPTIMIZATION == SRVB_CFG_MPCCOMMON) || (SRVB_CFG_OPTIMIZATION == SRVB_CFG_MPCCUT2)) 
    return(SrvB_JDPAsm_LeadingZeros_U32_S32_inline(Base_u32));
#else

    sint32 res_s32;
    uint32 base_tmp;
    uint32 mask_tmp;


    /* initialisation: complement the base */
    base_tmp = ~((uint32)Base_u32);

    /* start from bit number 31 */
    mask_tmp = (1UL << 31U);

    /* initialise the counter */
    res_s32 = 0;

    while (base_tmp & mask_tmp)
    {
        /* the current bit is set: increment the counter */
        res_s32++;

        /* shift the mask, for the next test */
        mask_tmp = mask_tmp >> 1U;
    }

    return (res_s32);

#endif
}


/**
 **********************************************************************************************************************
 * SrvB_LeadingSigns_S32_S32
 *
 * \brief Count the number of consecutives identical bits from the MSB.
 * Case Base_s32 <0, the consecutive ones are counted, else the consecutive zeros are counted.
 *
 * \param       Base_s32    variable to examine
 * \return      sint32
 **********************************************************************************************************************
 */
LOCAL_INLINE sint32 SrvB_LeadingSigns_S32_S32_inline(sint32 Base_s32)
{
#if (SRVB_CFG_OPTIMIZATION == SRVB_CFG_TC27XX)
    return(SrvB_TC27Asm_LeadingSigns_S32_S32_inline(Base_s32));
#elif ((SRVB_CFG_OPTIMIZATION == SRVB_CFG_MPCCOMMON) || (SRVB_CFG_OPTIMIZATION == SRVB_CFG_MPCCUT2)) 
    return(SrvB_JDPAsm_LeadingSigns_S32_S32_inline(Base_s32));
#else

    sint32 res_s32;
    uint32 base_tmp;
    uint32 mask_tmp;


    /* get the sign bit, Base_s32 >= 0, sign bit is 0 */
    if (Base_s32 >= 0)
    {
        base_tmp = ~((uint32)Base_s32);
    }
    else
    {
        /* MISRA RULE 21.1 VIOLATION: The cast ist intended here, the negative value has to be converted */
        base_tmp = (uint32)Base_s32;
    }

    /* initialisation */

    res_s32 = 0;

    /* Start from the bit number 30 */
    mask_tmp = (1UL << 30U);

    while (base_tmp & mask_tmp)
    {
        res_s32++;
        mask_tmp = mask_tmp >> 1U;
    }

    return (res_s32);

#endif
}


/**
 **********************************************************************************************************************
 * SrvB_BitPosLSBU32_inline
 *
 * \brief returns the position of the rightmost '1' or '0' in a 32-bit variable Base_u32, with respect to the value
 * of HiLo_b.
 *
 * \param    uint32   X_u32
 * \param    bool     HiLo_b
 * \return   uint8
 **********************************************************************************************************************
 */
LOCAL_INLINE uint8 SrvB_BitPosLSBU32_inline(uint32 Base_u32, bool HiLo_b)
{
    uint32 base_tmp;
    uint8  pos_u8;


    base_tmp = ( (HiLo_b) ? Base_u32 : ((uint32) ~Base_u32) );
    pos_u8   = 0u;

    if((base_tmp & 0xFFFFUL) == 0UL)
    {
        base_tmp >>= 16U;
        pos_u8 += 16U;
    }
    if((base_tmp & 0xFFUL) == 0UL)
    {
        base_tmp >>= 8U;
        pos_u8 += 8U;
    }
    if((base_tmp & 0xFUL) == 0UL)
    {
        base_tmp >>= 4U;
        pos_u8 += 4U;
    }
    if((base_tmp & 0x3UL) == 0UL)
    {
        base_tmp >>= 2U;
        pos_u8 += 2U;
    }
    if((base_tmp & 0x1UL) == 0UL)
    {
        if((base_tmp & 0x2UL) == 0UL)
        {
            pos_u8 = 0xFFU;
        }
        else
        {
            pos_u8++;
        }
    }

    return(pos_u8);
}


/**
 **********************************************************************************************************************
 * SrvB_BitPosMSBU32_inline
 *
 * \brief returns the position of the leftmost '1' or '0' in a 32-bit variable Base_u32, with respect to the value
 * of HiLo_b.
 *
 * \param    uint32   Base_u32
 * \param    bool     HiLo_b
 * \return   uint8
 **********************************************************************************************************************
 */
LOCAL_INLINE uint8 SrvB_BitPosMSBU32_inline(uint32 Base_u32, bool HiLo_b)
{
    uint32 base_tmp;
    uint8  pos_u8;


    base_tmp = ( (HiLo_b) ? Base_u32 : ((uint32) ~Base_u32) );

    pos_u8   = 31U;

    if((base_tmp & 0xFFFF0000UL) == 0UL)
    {
        base_tmp <<= 16U;
        pos_u8 -= 16U;
    }
    if((base_tmp & 0xFF000000UL) == 0UL)
    {
        base_tmp <<= 8U;
        pos_u8 -= 8U;
    }
    if((base_tmp & 0xF0000000UL) == 0UL)
    {
        base_tmp <<= 4U;
        pos_u8 -= 4U;
    }
    if((base_tmp & 0xC0000000UL) == 0UL)
    {
        base_tmp <<= 2U;
        pos_u8 -= 2U;
    }
    if((base_tmp & 0x80000000UL) == 0UL)
    {
        if((base_tmp & 0x40000000UL) == 0UL)
        {
            pos_u8 = 0xFFU;
        }
        else
        {
            pos_u8--;
        }
    }

    return(pos_u8);
}


/*
 ***********************************************************************************************************************
 *
 *
 * PARITY FUNCTIONS
 *
 *
 ***********************************************************************************************************************
 */

/**
 ***********************************************************************************************************************
 * SrvB_ParityEven_U32_B
 *
 * \brief Gets the parity and returns TRUE if the number of bits set is even, otherwise FALSE
 *
 * \param       uint32      X_u32       Variable to check
 * \return      bool                    Parity
 ***********************************************************************************************************************
 */
LOCAL_INLINE bool SrvB_ParityEven_U32_B_inline(uint32 X_u32)
{
#if (SRVB_CFG_OPTIMIZATION == SRVB_CFG_TC27XX)
    return(SrvB_TC27Asm_ParityEven_U32_B_inline(X_u32));
#elif ((SRVB_CFG_OPTIMIZATION == SRVB_CFG_MPCCOMMON) || (SRVB_CFG_OPTIMIZATION == SRVB_CFG_MPCCUT2)) 
    return(SrvB_JDPAsm_ParityEven_U32_B_inline(X_u32));
#else

    uint32 tmp_u32 = X_u32;

    /* initialise with 1 in order to get the Even Parity */
    bool Parity_Bit = 1;

    /* this loop gets the parity and exit as soon as there isn't any ones */
    while (tmp_u32)
    {
        Parity_Bit ^= (bool)(0x1UL & (tmp_u32));
        tmp_u32    = tmp_u32 >> 1U;
    }

    return (Parity_Bit);

#endif
}


/**
 ***********************************************************************************************************************
 * SrvB_ParityEven_S32_B
 *
 * \brief Gets the parity and returns TRUE if the number of bits set is even, otherwise it returns FALSE
 *
 * \param       sint32      X_s32       Variable to check
 * \return      bool                    Parity
 ***********************************************************************************************************************
 */
LOCAL_INLINE bool SrvB_ParityEven_S32_B_inline(sint32 X_s32)
{
    return SrvB_ParityEven_U32_B_inline((uint32)X_s32);
}


/**
 ***********************************************************************************************************************
 * SrvB_ParityOdd_U32_B
 *
 * \brief Gets the parity and returns TRUE if the number of bits set is odd, otherwise FALSE
 *
 * \param       uint32      X_u32       Variable to check
 * \return      bool                    Parity
 ***********************************************************************************************************************
 */
LOCAL_INLINE bool SrvB_ParityOdd_U32_B_inline(uint32 X_u32)
{
#if (SRVB_CFG_OPTIMIZATION == SRVB_CFG_TC27XX)
    return(SrvB_TC27Asm_ParityOdd_U32_B_inline(X_u32));
#elif ((SRVB_CFG_OPTIMIZATION == SRVB_CFG_MPCCOMMON) || (SRVB_CFG_OPTIMIZATION == SRVB_CFG_MPCCUT2)) 
    return(SrvB_JDPAsm_ParityOdd_U32_B_inline(X_u32));
#else

  uint32 tmp_u32     = X_u32;

  /* initialise with 0 in order to get odd Parity */
  bool Parity_Bit     = 0;

  while (tmp_u32)
  {
      Parity_Bit ^= (bool)(0x1UL & (tmp_u32));
      tmp_u32    = tmp_u32 >> 1U;
  }

  return (Parity_Bit);

#endif
}


/**
 ***********************************************************************************************************************
 * SrvB_ParityOdd_S32_B
 *
 * \brief Gets the parity and returns TRUE if the number of bits set is odd, otherwise FALSE
 *
 * \param       sint32      X_s32       Variable to check
 * \return      bool                    Parity
 ***********************************************************************************************************************
 */
LOCAL_INLINE bool SrvB_ParityOdd_S32_B_inline(sint32 X_s32)
{
    return SrvB_ParityOdd_U32_B_inline((uint32)X_s32);
}


/* _SRVB_BIT_INL_H */
#endif

