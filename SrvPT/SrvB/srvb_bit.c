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
#include "srvb_inf.h"


/*
 **********************************************************************************************************************
 *
 *
 *
 * PUTBIT
 *
 *
 *
 **********************************************************************************************************************
 */

#if (SRVB_PUTBITFIELDU8_LOCATION != SRVB_LOCATION_INLINE)
void SrvB_PutBitFieldU8(uint8 *Base_pu8, uint32 Pos_u32, uint32 Len_u32, uint8 Val_u8)
{
    SrvB_PutBitFieldU8_inline(Base_pu8, Pos_u32, Len_u32, Val_u8);
}
/* SRVB_PUTBITFIELDU8_LOCATION != SRVB_LOCATION_INLINE */
#endif

#if (SRVB_PUTBITFIELDU16_LOCATION != SRVB_LOCATION_INLINE)
void SrvB_PutBitFieldU16(uint16* Base_pu16, uint32 Pos_u32, uint32 Len_u32, uint16 Val_u16)
{
    SrvB_PutBitFieldU16_inline(Base_pu16, Pos_u32, Len_u32, Val_u16);
}
/* SRVB_PUTBITFIELDU16_LOCATION != SRVB_LOCATION_INLINE */
#endif

#if (SRVB_PUTBITFIELDU32_LOCATION != SRVB_LOCATION_INLINE)
void SrvB_PutBitFieldU32(uint32* Base_pu32, uint32 Pos_u32, uint32 Len_u32, uint32 Val_u32)
{
    SrvB_PutBitFieldU32_inline(Base_pu32, Pos_u32, Len_u32, Val_u32);
}
/* SRVB_PUTBITFIELDU32_LOCATION != SRVB_LOCATION_INLINE */
#endif


/*
 **********************************************************************************************************************
 *
 *
 *
 * BITPOS and LEADING
 *
 *
 *
 **********************************************************************************************************************
 */

#if (SRVB_BITPOSLSBU32_LOCATION != SRVB_LOCATION_INLINE)
uint8 SrvB_BitPosLSBU32(uint32 Base_u32, bool HiLo_b)
{
    return SrvB_BitPosLSBU32_inline(Base_u32, HiLo_b);
}
/* SRVB_BITPOSLSBU32_LOCATION != SRVB_LOCATION_INLINE */
#endif

#if (SRVB_BITPOSMSBU32_LOCATION != SRVB_LOCATION_INLINE)
uint8 SrvB_BitPosMSBU32(uint32 Base_u32, bool HiLo_b)
{
    return SrvB_BitPosMSBU32_inline(Base_u32, HiLo_b);
}
/* SRVB_BITPOSMSBU32_LOCATION != SRVB_LOCATION_INLINE */
#endif

#if (SRVB_LEADINGONES_U32_S32_LOCATION != SRVB_LOCATION_INLINE)
sint32 SrvB_LeadingOnes_U32_S32(uint32 Base_u32)
{
    return SrvB_LeadingOnes_U32_S32_inline(Base_u32);
}
/* SRVB_LEADINGONES_U32_S32_LOCATION != SRVB_LOCATION_INLINE */
#endif

#if (SRVB_LEADINGSIGNS_S32_S32_LOCATION != SRVB_LOCATION_INLINE)
sint32 SrvB_LeadingSigns_S32_S32(sint32 Base_s32)
{
    return SrvB_LeadingSigns_S32_S32_inline(Base_s32);
}
/* SRVB_LEADINGSIGNS_S32_S32_LOCATION != SRVB_LOCATION_INLINE */
#endif

#if (SRVB_LEADINGZEROS_U32_S32_LOCATION != SRVB_LOCATION_INLINE)
sint32 SrvB_LeadingZeros_U32_S32(uint32 Base_u32)
{
    return SrvB_LeadingZeros_U32_S32_inline(Base_u32);
}
/* SRVB_LEADINGZEROS_U32_S32_LOCATION != SRVB_LOCATION_INLINE */
#endif
