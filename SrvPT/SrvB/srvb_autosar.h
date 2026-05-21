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

#ifndef _SRVB_AUTOSAR_H
#define _SRVB_AUTOSAR_H


/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
 */

#include "Mfx.h"
#include "Efx.h"
#include "Bfx.h"


/*
 **********************************************************************************************************************
 * Adapter DGS --> AUTOSAR
 **********************************************************************************************************************
 */

#define SrvB_Abs_S32_S16(X)                                Mfx_Abs_s32_s16((X))
#define SrvB_Abs_S32_S32(X)                                Mfx_Abs_s32_s32((X))
#define SrvB_Abs_S32_S8(X)                                 Mfx_Abs_s32_s8((X))
#define SrvB_Abs_S32_U16(X)                                Mfx_Abs_s32_u16((X))
#define SrvB_Abs_S32_U32(X)                                Mfx_Abs_s32_u32((X))
#define SrvB_Abs_S32_U8(X)                                 Mfx_Abs_s32_u8((X))
#define SrvB_AbsDiff_S32S32_S16(X,Y)                       Mfx_AbsDiff_s32s32_s16((X),(Y))
#define SrvB_AbsDiff_S32S32_S32(X,Y)                       Mfx_AbsDiff_s32s32_s32((X),(Y))
#define SrvB_AbsDiff_S32S32_S8(X,Y)                        Mfx_AbsDiff_s32s32_s8((X),(Y))
#define SrvB_AbsDiff_S32S32_U16(X,Y)                       Mfx_AbsDiff_s32s32_u16((X),(Y))
#define SrvB_AbsDiff_S32S32_U32(X,Y)                       Mfx_AbsDiff_s32s32_u32((X),(Y))
#define SrvB_AbsDiff_S32S32_U8(X,Y)                        Mfx_AbsDiff_s32s32_u8((X),(Y))
#define SrvB_AbsDiff_U32S32_U16(X,Y)                       Mfx_AbsDiff_u32s32_u16((X),(Y))
#define SrvB_AbsDiff_U32S32_U32(X,Y)                       Mfx_AbsDiff_u32s32_u32((X),(Y))
#define SrvB_AbsDiff_U32S32_U8(X,Y)                        Mfx_AbsDiff_u32s32_u8((X),(Y))
#define SrvB_AbsDiff_U32U32_U16(X,Y)                       Mfx_AbsDiff_u32u32_u16((X),(Y))
#define SrvB_AbsDiff_U32U32_U32(X,Y)                       Mfx_AbsDiff_u32u32_u32((X),(Y))
#define SrvB_AbsDiff_U32U32_U8(X,Y)                        Mfx_AbsDiff_u32u32_u8((X),(Y))
#define SrvB_Add_S32S32_S16(X,Y)                           Mfx_Add_s32s32_s16((X),(Y))
#define SrvB_Add_S32S32_S32(X,Y)                           Mfx_Add_s32s32_s32((X),(Y))
#define SrvB_Add_S32S32_S8(X,Y)                            Mfx_Add_s32s32_s8((X),(Y))
#define SrvB_Add_S32S32_U16(X,Y)                           Mfx_Add_s32s32_u16((X),(Y))
#define SrvB_Add_S32S32_U32(X,Y)                           Mfx_Add_s32s32_u32((X),(Y))
#define SrvB_Add_S32S32_U8(X,Y)                            Mfx_Add_s32s32_u8((X),(Y))
#define SrvB_Add_U32S32_S16(X,Y)                           Mfx_Add_u32s32_s16((X),(Y))
#define SrvB_Add_U32S32_S32(X,Y)                           Mfx_Add_u32s32_s32((X),(Y))
#define SrvB_Add_U32S32_S8(X,Y)                            Mfx_Add_u32s32_s8((X),(Y))
#define SrvB_Add_U32S32_U16(X,Y)                           Mfx_Add_u32s32_u16((X),(Y))
#define SrvB_Add_U32S32_U32(X,Y)                           Mfx_Add_u32s32_u32((X),(Y))
#define SrvB_Add_U32S32_U8(X,Y)                            Mfx_Add_u32s32_u8((X),(Y))
#define SrvB_Add_U32U32_S16(X,Y)                           Mfx_Add_u32u32_s16((X),(Y))
#define SrvB_Add_U32U32_S32(X,Y)                           Mfx_Add_u32u32_s32((X),(Y))
#define SrvB_Add_U32U32_S8(X,Y)                            Mfx_Add_u32u32_s8((X),(Y))
#define SrvB_Add_U32U32_U16(X,Y)                           Mfx_Add_u32u32_u16((X),(Y))
#define SrvB_Add_U32U32_U32(X,Y)                           Mfx_Add_u32u32_u32((X),(Y))
#define SrvB_Add_U32U32_U8(X,Y)                            Mfx_Add_u32u32_u8((X),(Y))
#define SrvB_Average_S32S32_S32(X,Y)                       Efx_Average_s32_s32((X),(Y))
#define SrvB_AverageArray_S16(Array,N)                     Efx_Array_Average_s16_s16((Array),(N))
#define SrvB_AverageArray_S32(Array,N)                     Efx_Array_Average_s32_s32((Array),(N))
#define SrvB_ClrBitMaskU16(Base,Mask)                      Bfx_ClrBitMask_u16u16((Base),(Mask))
#define SrvB_ClrBitMaskU32(Base,Mask)                      Bfx_ClrBitMask_u32u32((Base),(Mask))
#define SrvB_ClrBitMaskU8(Base,Mask)                       Bfx_ClrBitMask_u8u8((Base),(Mask))
#define SrvB_ClrBitU16(Base,Pos)                           Bfx_ClrBit_u16u8((Base),(uint8)(Pos))
#define SrvB_ClrBitU32(Base,Pos)                           Bfx_ClrBit_u32u8((Base),(uint8)(Pos))
#define SrvB_ClrBitU8(Base,Pos)                            Bfx_ClrBit_u8u8((Base),(uint8)(Pos))
#define SrvB_CopyBitU32(Dest,DestPos,Src,SrcPos)           Bfx_CopyBit_u32u8u32u8((Dest),(uint8)(DestPos),(Src),(uint8)(SrcPos))
#define SrvB_Counter_U16(Counter)                          Efx_Counter_u16_u16((Counter))
#define SrvB_Counter_U32(Counter)                          Efx_Counter_u32_u32((Counter))
#define SrvB_Counter_U8(Counter)                           Efx_Counter_u8_u8((Counter))
#define SrvB_Div_S32S32_S16(X,Y)                           Mfx_Div_s32s32_s16((X),(Y))
#define SrvB_Div_S32S32_S32(X,Y)                           Mfx_Div_s32s32_s32((X),(Y))
#define SrvB_Div_S32S32_S8(X,Y)                            Mfx_Div_s32s32_s8((X),(Y))
#define SrvB_Div_S32S32_U16(X,Y)                           Mfx_Div_s32s32_u16((X),(Y))
#define SrvB_Div_S32S32_U32(X,Y)                           Mfx_Div_s32s32_u32((X),(Y))
#define SrvB_Div_S32S32_U8(X,Y)                            Mfx_Div_s32s32_u8((X),(Y))
#define SrvB_Div_S32U32_S16(X,Y)                           Mfx_Div_s32u32_s16((X),(Y))
#define SrvB_Div_S32U32_S32(X,Y)                           Mfx_Div_s32u32_s32((X),(Y))
#define SrvB_Div_S32U32_S8(X,Y)                            Mfx_Div_s32u32_s8((X),(Y))
#define SrvB_Div_S32U32_U16(X,Y)                           Mfx_Div_s32u32_u16((X),(Y))
#define SrvB_Div_S32U32_U32(X,Y)                           Mfx_Div_s32u32_u32((X),(Y))
#define SrvB_Div_S32U32_U8(X,Y)                            Mfx_Div_s32u32_u8((X),(Y))
#define SrvB_Div_S64S32_S32(X,Y)                           Efx_Div_s64s32_s32((X),(Y))
#define SrvB_Div_S64S32_U32(X,Y)                           Efx_Div_s64s32_u32((X),(Y))
#define SrvB_Div_S64U32_S32(X,Y)                           Efx_Div_s64u32_s32((X),(Y))
#define SrvB_Div_S64U32_U32(X,Y)                           Efx_Div_s64u32_u32((X),(Y))
#define SrvB_Div_U32S32_S16(X,Y)                           Mfx_Div_u32s32_s16((X),(Y))
#define SrvB_Div_U32S32_S32(X,Y)                           Mfx_Div_u32s32_s32((X),(Y))
#define SrvB_Div_U32S32_S8(X,Y)                            Mfx_Div_u32s32_s8((X),(Y))
#define SrvB_Div_U32S32_U16(X,Y)                           Mfx_Div_u32s32_u16((X),(Y))
#define SrvB_Div_U32S32_U32(X,Y)                           Mfx_Div_u32s32_u32((X),(Y))
#define SrvB_Div_U32S32_U8(X,Y)                            Mfx_Div_u32s32_u8((X),(Y))
#define SrvB_Div_U32U32_S16(X,Y)                           Mfx_Div_u32u32_s16((X),(Y))
#define SrvB_Div_U32U32_S32(X,Y)                           Mfx_Div_u32u32_s32((X),(Y))
#define SrvB_Div_U32U32_S8(X,Y)                            Mfx_Div_u32u32_s8((X),(Y))
#define SrvB_Div_U32U32_U16(X,Y)                           Mfx_Div_u32u32_u16((X),(Y))
#define SrvB_Div_U32U32_U32(X,Y)                           Mfx_Div_u32u32_u32((X),(Y))
#define SrvB_Div_U32U32_U8(X,Y)                            Mfx_Div_u32u32_u8((X),(Y))
#define SrvB_EdgeBipol_B(Inp,Old)                          Efx_EdgeBipol_u8_u8((Inp),(Old))
#define SrvB_EdgeFalling_B(Inp,Old)                        Efx_EdgeFalling_u8_u8((Inp),(Old))
#define SrvB_EdgeRising_B(Inp,Old)                         Efx_EdgeRising_u8_u8((Inp),(Old))
#define SrvB_GetBitFieldU16(Base,Pos,Len)                  Bfx_GetBits_u16u8u8_u16((Base),(uint8)(Pos),(uint8)(Len))
#define SrvB_GetBitFieldU32(Base,Pos,Len)                  Bfx_GetBits_u32u8u8_u32((Base),(uint8)(Pos),(uint8)(Len))
#define SrvB_GetBitFieldU8(Base,Pos,Len)                   Bfx_GetBits_u8u8u8_u8((Base),(uint8)(Pos),(uint8)(Len))
#define SrvB_GetBitU16_B(Base,Pos)                         Bfx_GetBit_u16u8_u8((Base),(uint8)(Pos))
#define SrvB_GetBitU32_B(Base,Pos)                         Bfx_GetBit_u32u8_u8((Base),(uint8)(Pos))
#define SrvB_GetBitU8_B(Base,Pos)                          Bfx_GetBit_u8u8_u8((Base),(uint8)(Pos))
#define SrvB_IntervalClosed_S32_B(Min,X,Max)               Efx_IntervalClosed_s32_u8((Min),(X),(Max))
#define SrvB_IntervalClosed_U32_B(Min,X,Max)               Efx_IntervalClosed_u32_u8((Min),(X),(Max))
#define SrvB_IntervalLeftOpen_S32_B(Min,X,Max)             Efx_IntervalLeftOpen_s32_u8((Min),(X),(Max))
#define SrvB_IntervalLeftOpen_U32_B(Min,X,Max)             Efx_IntervalLeftOpen_u32_u8((Min),(X),(Max))
#define SrvB_IntervalOpen_S32_B(Min,X,Max)                 Efx_IntervalOpen_s32_u8((Min),(X),(Max))
#define SrvB_IntervalOpen_U32_B(Min,X,Max)                 Efx_IntervalOpen_u32_u8((Min),(X),(Max))
#define SrvB_IntervalRhOpen_S32_B(Min,X,Max)               Efx_IntervalRightOpen_s32_u8((Min),(X),(Max))
#define SrvB_IntervalRhOpen_U32_B(Min,X,Max)               Efx_IntervalRightOpen_u32_u8((Min),(X),(Max))
#define SrvB_Max_S16(X,Y)                                  Mfx_Max_s16((X),(Y))
#define SrvB_Max_S32(X,Y)                                  Mfx_Max_s32((X),(Y))
#define SrvB_Max_S8(X,Y)                                   Mfx_Max_s8((X),(Y))
#define SrvB_Max_U16(X,Y)                                  Mfx_Max_u16((X),(Y))
#define SrvB_Max_U32(X,Y)                                  Mfx_Max_u32((X),(Y))
#define SrvB_Max_U8(X,Y)                                   Mfx_Max_u8((X),(Y))
#define SrvB_Median_S16(Array,N)                           Efx_MedianSort_s16_s16((Array),(N))
#define SrvB_Median_S32(Array,N)                           Efx_MedianSort_s32_s32((Array),(N))
#define SrvB_Median_S8(Array,N)                            Efx_MedianSort_s8_s8((Array),(N))
#define SrvB_Median_U16(Array,N)                           Efx_MedianSort_u16_u16((Array),(N))
#define SrvB_Median_U32(Array,N)                           Efx_MedianSort_u32_u32((Array),(N))
#define SrvB_Median_U8(Array,N)                            Efx_MedianSort_u8_u8((Array),(N))
#define SrvB_Min_S16(X,Y)                                  Mfx_Min_s16((X),(Y))
#define SrvB_Min_S32(X,Y)                                  Mfx_Min_s32((X),(Y))
#define SrvB_Min_S8(X,Y)                                   Mfx_Min_s8((X),(Y))
#define SrvB_Min_U16(X,Y)                                  Mfx_Min_u16((X),(Y))
#define SrvB_Min_U32(X,Y)                                  Mfx_Min_u32((X),(Y))
#define SrvB_Min_U8(X,Y)                                   Mfx_Min_u8((X),(Y))
#define SrvB_Mod_S32S32_S32(X,Y)                           Mfx_Mod_s32((X),(Y))
#define SrvB_Mod_U32U32_U32(X,Y)                           Mfx_Mod_u32((X),(Y))
#define SrvB_Mul_S32S32_S16(X,Y)                           Mfx_Mul_s32s32_s16((X),(Y))
#define SrvB_Mul_S32S32_S32(X,Y)                           Mfx_Mul_s32s32_s32((X),(Y))
#define SrvB_Mul_S32S32_S8(X,Y)                            Mfx_Mul_s32s32_s8((X),(Y))
#define SrvB_Mul_S32S32_U16(X,Y)                           Mfx_Mul_s32s32_u16((X),(Y))
#define SrvB_Mul_S32S32_U32(X,Y)                           Mfx_Mul_s32s32_u32((X),(Y))
#define SrvB_Mul_S32S32_U8(X,Y)                            Mfx_Mul_s32s32_u8((X),(Y))
#define SrvB_Mul_U32S32_S16(X,Y)                           Mfx_Mul_u32s32_s16((X),(Y))
#define SrvB_Mul_U32S32_S32(X,Y)                           Mfx_Mul_u32s32_s32((X),(Y))
#define SrvB_Mul_U32S32_S8(X,Y)                            Mfx_Mul_u32s32_s8((X),(Y))
#define SrvB_Mul_U32S32_U16(X,Y)                           Mfx_Mul_u32s32_u16((X),(Y))
#define SrvB_Mul_U32S32_U32(X,Y)                           Mfx_Mul_u32s32_u32((X),(Y))
#define SrvB_Mul_U32S32_U8(X,Y)                            Mfx_Mul_u32s32_u8((X),(Y))
#define SrvB_Mul_U32U32_S16(X,Y)                           Mfx_Mul_u32u32_s16((X),(Y))
#define SrvB_Mul_U32U32_S32(X,Y)                           Mfx_Mul_u32u32_s32((X),(Y))
#define SrvB_Mul_U32U32_S8(X,Y)                            Mfx_Mul_u32u32_s8((X),(Y))
#define SrvB_Mul_U32U32_U16(X,Y)                           Mfx_Mul_u32u32_u16((X),(Y))
#define SrvB_Mul_U32U32_U32(X,Y)                           Mfx_Mul_u32u32_u32((X),(Y))
#define SrvB_Mul_U32U32_U8(X,Y)                            Mfx_Mul_u32u32_u8((X),(Y))
#define SrvB_MulDiv_S32S32S32_S16(X,Y,Z)                   Mfx_MulDiv_s32s32s32_s16((X),(Y),(Z))
#define SrvB_MulDiv_S32S32S32_S32(X,Y,Z)                   Mfx_MulDiv_s32s32s32_s32((X),(Y),(Z))
#define SrvB_MulDiv_S32S32S32_U16(X,Y,Z)                   Mfx_MulDiv_s32s32s32_u16((X),(Y),(Z))
#define SrvB_MulDiv_U32U32U32_U16(X,Y,Z)                   Mfx_MulDiv_u32u32u32_u16((X),(Y),(Z))
#define SrvB_MulDiv_U32U32U32_U32(X,Y,Z)                   Mfx_MulDiv_u32u32u32_u32((X),(Y),(Z))
#define SrvB_MulShRight_S32S32_S16(X,Y,N)                  Mfx_MulShRight_s32s32u8_s16((X),(Y),(N))
#define SrvB_MulShRight_S32S32_S32(X,Y,N)                  Mfx_MulShRight_s32s32u8_s32((X),(Y),(N))
#define SrvB_MulShRight_S32S32_S8(X,Y,N)                   Mfx_MulShRight_s32s32u8_s8((X),(Y),(N))
#define SrvB_MulShRight_S32S32_U16(X,Y,N)                  Mfx_MulShRight_s32s32u8_u16((X),(Y),(N))
#define SrvB_MulShRight_S32S32_U32(X,Y,N)                  Mfx_MulShRight_s32s32u8_u32((X),(Y),(N))
#define SrvB_MulShRight_S32S32_U8(X,Y,N)                   Mfx_MulShRight_s32s32u8_u8((X),(Y),(N))
#define SrvB_MulShRight_U32S32_S16(X,Y,N)                  Mfx_MulShRight_u32s32u8_s16((X),(Y),(N))
#define SrvB_MulShRight_U32S32_S32(X,Y,N)                  Mfx_MulShRight_u32s32u8_s32((X),(Y),(N))
#define SrvB_MulShRight_U32S32_S8(X,Y,N)                   Mfx_MulShRight_u32s32u8_s8((X),(Y),(N))
#define SrvB_MulShRight_U32S32_U16(X,Y,N)                  Mfx_MulShRight_u32s32u8_u16((X),(Y),(N))
#define SrvB_MulShRight_U32S32_U32(X,Y,N)                  Mfx_MulShRight_u32s32u8_u32((X),(Y),(N))
#define SrvB_MulShRight_U32S32_U8(X,Y,N)                   Mfx_MulShRight_u32s32u8_u8((X),(Y),(N))
#define SrvB_MulShRight_U32U32_S16(X,Y,N)                  Mfx_MulShRight_u32u32u8_s16((X),(Y),(N))
#define SrvB_MulShRight_U32U32_S32(X,Y,N)                  Mfx_MulShRight_u32u32u8_s32((X),(Y),(N))
#define SrvB_MulShRight_U32U32_S8(X,Y,N)                   Mfx_MulShRight_u32u32u8_s8((X),(Y),(N))
#define SrvB_MulShRight_U32U32_U16(X,Y,N)                  Mfx_MulShRight_u32u32u8_u16((X),(Y),(N))
#define SrvB_MulShRight_U32U32_U32(X,Y,N)                  Mfx_MulShRight_u32u32u8_u32((X),(Y),(N))
#define SrvB_MulShRight_U32U32_U8(X,Y,N)                   Mfx_MulShRight_u32u32u8_u8((X),(Y),(N))
#define SrvB_PutBitMaskU16(Base,Mask,Val)                  Bfx_PutBitsMask_u16u16u16((Base),(Mask),(Val))
#define SrvB_PutBitMaskU32(Base,Mask,Val)                  Bfx_PutBitsMask_u32u32u32((Base),(Mask),(Val))
#define SrvB_PutBitMaskU8(Base,Mask,Val)                   Bfx_PutBitsMask_u8u8u8((Base),(Mask),(Val))
#define SrvB_RangeLimiter_S16(X,Min,Max)                   Mfx_Limit_s16((X),(Min),(Max))
#define SrvB_RangeLimiter_S32(X,Min,Max)                   Mfx_Limit_s32((X),(Min),(Max))
#define SrvB_RangeLimiter_S8(X,Min,Max)                    Mfx_Limit_s8((X),(Min),(Max))
#define SrvB_RangeLimiter_U16(X,Min,Max)                   Mfx_Limit_u16((X),(Min),(Max))
#define SrvB_RangeLimiter_U32(X,Min,Max)                   Mfx_Limit_u32((X),(Min),(Max))
#define SrvB_RangeLimiter_U8(X,Min,Max)                    Mfx_Limit_u8((X),(Min),(Max))
#define SrvB_RSFF_B(R,S,State)                             Efx_RSFlipFlop((R),(S),(State))
#define SrvB_SetBitMaskU16(Base,Mask)                      Bfx_SetBitMask_u16u16((Base),(Mask))
#define SrvB_SetBitMaskU32(Base,Mask)                      Bfx_SetBitMask_u32u32((Base),(Mask))
#define SrvB_SetBitMaskU8(Base,Mask)                       Bfx_SetBitMask_u8u8((Base),(Mask))
#define SrvB_SetBitU16(Base,Pos)                           Bfx_SetBit_u16u8((Base),(uint8)(Pos))
#define SrvB_SetBitU32(Base,Pos)                           Bfx_SetBit_u32u8((Base),(uint8)(Pos))
#define SrvB_SetBitU8(Base,Pos)                            Bfx_SetBit_u8u8((Base),(uint8)(Pos))
#define SrvB_SortAscS16(Array,N)                           Efx_SortAscend_s16((Array),(N))
#define SrvB_SortAscS32(Array,N)                           Efx_SortAscend_s32((Array),(N))
#define SrvB_SortAscS8(Array,N)                            Efx_SortAscend_s8((Array),(N))
#define SrvB_SortAscU16(Array,N)                           Efx_SortAscend_u16((Array),(N))
#define SrvB_SortAscU32(Array,N)                           Efx_SortAscend_u32((Array),(N))
#define SrvB_SortAscU8(Array,N)                            Efx_SortAscend_u8((Array),(N))
#define SrvB_SortDescS16(Array,N)                          Efx_SortDescend_s16((Array),(N))
#define SrvB_SortDescS32(Array,N)                          Efx_SortDescend_s32((Array),(N))
#define SrvB_SortDescS8(Array,N)                           Efx_SortDescend_s8((Array),(N))
#define SrvB_SortDescU16(Array,N)                          Efx_SortDescend_u16((Array),(N))
#define SrvB_SortDescU32(Array,N)                          Efx_SortDescend_u32((Array),(N))
#define SrvB_SortDescU8(Array,N)                           Efx_SortDescend_u8((Array),(N))
#define SrvB_Sub_S32S32_S16(X,Y)                           Mfx_Sub_s32s32_s16((X),(Y))
#define SrvB_Sub_S32S32_S32(X,Y)                           Mfx_Sub_s32s32_s32((X),(Y))
#define SrvB_Sub_S32S32_S8(X,Y)                            Mfx_Sub_s32s32_s8((X),(Y))
#define SrvB_Sub_S32S32_U16(X,Y)                           Mfx_Sub_s32s32_u16((X),(Y))
#define SrvB_Sub_S32S32_U32(X,Y)                           Mfx_Sub_s32s32_u32((X),(Y))
#define SrvB_Sub_S32S32_U8(X,Y)                            Mfx_Sub_s32s32_u8((X),(Y))
#define SrvB_Sub_S32U32_S16(X,Y)                           Mfx_Sub_s32u32_s16((X),(Y))
#define SrvB_Sub_S32U32_S32(X,Y)                           Mfx_Sub_s32u32_s32((X),(Y))
#define SrvB_Sub_S32U32_S8(X,Y)                            Mfx_Sub_s32u32_s8((X),(Y))
#define SrvB_Sub_S32U32_U16(X,Y)                           Mfx_Sub_s32u32_u16((X),(Y))
#define SrvB_Sub_S32U32_U32(X,Y)                           Mfx_Sub_s32u32_u32((X),(Y))
#define SrvB_Sub_S32U32_U8(X,Y)                            Mfx_Sub_s32u32_u8((X),(Y))
#define SrvB_Sub_U32S32_S16(X,Y)                           Mfx_Sub_u32s32_s16((X),(Y))
#define SrvB_Sub_U32S32_S32(X,Y)                           Mfx_Sub_u32s32_s32((X),(Y))
#define SrvB_Sub_U32S32_S8(X,Y)                            Mfx_Sub_u32s32_s8((X),(Y))
#define SrvB_Sub_U32S32_U16(X,Y)                           Mfx_Sub_u32s32_u16((X),(Y))
#define SrvB_Sub_U32S32_U32(X,Y)                           Mfx_Sub_u32s32_u32((X),(Y))
#define SrvB_Sub_U32S32_U8(X,Y)                            Mfx_Sub_u32s32_u8((X),(Y))
#define SrvB_Sub_U32U32_S16(X,Y)                           Mfx_Sub_u32u32_s16((X),(Y))
#define SrvB_Sub_U32U32_S32(X,Y)                           Mfx_Sub_u32u32_s32((X),(Y))
#define SrvB_Sub_U32U32_S8(X,Y)                            Mfx_Sub_u32u32_s8((X),(Y))
#define SrvB_Sub_U32U32_U16(X,Y)                           Mfx_Sub_u32u32_u16((X),(Y))
#define SrvB_Sub_U32U32_U32(X,Y)                           Mfx_Sub_u32u32_u32((X),(Y))
#define SrvB_Sub_U32U32_U8(X,Y)                            Mfx_Sub_u32u32_u8((X),(Y))
#define SrvB_SwitchHystCHD_S32_B(X,Center,HalfDelta,State) Efx_HystCenterHalfDelta_s32_u8((X),(Center),(HalfDelta),(State))
#define SrvB_SwitchHystCHD_U32_B(X,Center,HalfDelta,State) Efx_HystCenterHalfDelta_u32_u8((X),(Center),(HalfDelta),(State))
#define SrvB_SwitchHystDR_S32_B(X,Delta,Rsp,State)         Efx_HystDeltaRight_s32_u8((X),(Delta),(Rsp),(State))
#define SrvB_SwitchHystDR_U32_B(X,Delta,Rsp,State)         Efx_HystDeltaRight_u32_u8((X),(Delta),(Rsp),(State))
#define SrvB_SwitchHystLD_S32_B(X,Lsp,Delta,State)         Efx_HystLeftDelta_s32_u8((X),(Lsp),(Delta),(State))
#define SrvB_SwitchHystLD_U32_B(X,Lsp,Delta,State)         Efx_HystLeftDelta_u32_u8((X),(Lsp),(Delta),(State))
#define SrvB_SwitchHystLR_S32_B(X,Lsp,Rsp,State)           Efx_HystLeftRight_s32_u8((X),(Lsp),(Rsp),(State))
#define SrvB_SwitchHystLR_U32_B(X,Lsp,Rsp,State)           Efx_HystLeftRight_u32_u8((X),(Lsp),(Rsp),(State))
#define SrvB_TstBitInMaskU16_B(Base,Mask)                  Bfx_TstBitLnMask_u16u16_u8((Base),(Mask))
#define SrvB_TstBitInMaskU32_B(Base,Mask)                  Bfx_TstBitLnMask_u32u32_u8((Base),(Mask))
#define SrvB_TstBitInMaskU8_B(Base,Mask)                   Bfx_TstBitLnMask_u8u8_u8((Base),(Mask))
#define SrvB_TstBitMaskU16_B(Base,Mask)                    Bfx_TstBitMask_u16u16_u8((Base),(Mask))
#define SrvB_TstBitMaskU32_B(Base,Mask)                    Bfx_TstBitMask_u32u32_u8((Base),(Mask))
#define SrvB_TstBitMaskU8_B(Base,Mask)                     Bfx_TstBitMask_u8u8_u8((Base),(Mask))

#define SrvB_TypeLimiter_S32_S16(X)                        Efx_TypeLimiter_s32_s16((X))  
#define SrvB_TypeLimiter_S32_S8(X)                         Efx_TypeLimiter_s32_s8((X))   
#define SrvB_TypeLimiter_S32_U16(X)                        Efx_TypeLimiter_s32_u16((X))  
#define SrvB_TypeLimiter_S32_U32(X)                        Efx_TypeLimiter_s32_u32((X))  
#define SrvB_TypeLimiter_S32_U8(X)                         Efx_TypeLimiter_s32_u8((X))   
#define SrvB_TypeLimiter_U32_S16(X)                        Efx_TypeLimiter_u32_s16((X))  
#define SrvB_TypeLimiter_U32_S32(X)                        Efx_TypeLimiter_u32_s32((X))  
#define SrvB_TypeLimiter_U32_S8(X)                         Efx_TypeLimiter_u32_s8((X))   
#define SrvB_TypeLimiter_U32_U16(X)                        Efx_TypeLimiter_u32_u16((X))  
#define SrvB_TypeLimiter_U32_U8(X)                         Efx_TypeLimiter_u32_u8((X)) 

/* used in SrvB_Mod_XXXX_XX*/ 
#define SrvB_TypeLimiter_S32_S16_inline(X)                 Efx_TypeLimiter_s32_s16((X))  
#define SrvB_TypeLimiter_S32_S8_inline(X)                  Efx_TypeLimiter_s32_s8((X))   
#define SrvB_TypeLimiter_S32_U16_inline(X)                 Efx_TypeLimiter_s32_u16((X))  
#define SrvB_TypeLimiter_S32_U32_inline(X)                 Efx_TypeLimiter_s32_u32((X))  
#define SrvB_TypeLimiter_S32_U8_inline(X)                  Efx_TypeLimiter_s32_u8((X))   
#define SrvB_TypeLimiter_U32_S16_inline(X)                 Efx_TypeLimiter_u32_s16((X))  
#define SrvB_TypeLimiter_U32_S32_inline(X)                 Efx_TypeLimiter_u32_s32((X))  
#define SrvB_TypeLimiter_U32_S8_inline(X)                  Efx_TypeLimiter_u32_s8((X))   
#define SrvB_TypeLimiter_U32_U16_inline(X)                 Efx_TypeLimiter_u32_u16((X))  
#define SrvB_TypeLimiter_U32_U8_inline(X)                  Efx_TypeLimiter_u32_u8((X)) 

/* Following inline services are used in service library. */
/* Depending on availability of optimized implementations different AUTOSAR inline impolementations are used. */
#if ((MFX_CFG_OPTIMIZATION == MFX_CFG_TCCOMMON) || (MFX_CFG_OPTIMIZATION == MFX_CFG_TC27XX))
    #define SrvB_Add_S32S32_S8_inline(X,Y)                     rba_MfxTCCommon_Prv_Add_s32s32_s8_Inl((X),(Y))
    #define SrvB_Add_S32S32_S32_inline(X,Y)                    rba_MfxTCCommon_Prv_Add_s32s32_s32_Inl((X),(Y))
    #define SrvB_Add_S32S32_S16_inline(X,Y)                    rba_MfxTCCommon_Prv_Add_s32s32_s16_Inl((X),(Y))
    #define SrvB_Add_U32U32_U8_inline(X,Y)                     rba_MfxTCCommon_Prv_Add_u32u32_u8_Inl((X),(Y))
    #define SrvB_Add_U32U32_U32_inline(X,Y)                    rba_MfxTCCommon_Prv_Add_u32u32_u32_Inl((X),(Y))
    #define SrvB_Add_U32U32_U16_inline(X,Y)                    rba_MfxTCCommon_Prv_Add_u32u32_u16_Inl((X),(Y))
    #define SrvB_Add_U32S32_U32_inline(X,Y)                    rba_MfxTCCommon_Prv_Add_u32s32_u32_Inl((X),(Y))
    #define SrvB_Add_U32S32_S32_inline(X,Y)                    rba_MfxTCCommon_Prv_Add_u32s32_s32_Inl((X),(Y))
    #define SrvB_Mul_S32S32_S32_inline(X,Y)                    rba_MfxTCCommon_Prv_Mul_s32s32_s32_Inl((X),(Y))
    #define SrvB_Mul_U32U32_U32_inline(X,Y)                    rba_MfxTCCommon_Prv_Mul_u32u32_u32_Inl((X),(Y))
    #define SrvB_MulDiv_U32U32U32_U16_inline(X,Y,Z)            rba_MfxTCCommon_Prv_MulDiv_u32u32u32_u16_Inl((X),(Y),(Z))
    #define SrvB_MulShRight_S32S32_S32_inline(X,Y,N)           rba_MfxTCCommon_Prv_MulShRight_s32s32u8_s32_Inl((X),(Y),(N))
    #define SrvB_MulShRight_U32U32_U32_inline(X,Y,N)           rba_MfxTCCommon_Prv_MulShRight_u32u32u8_u32_Inl((X),(Y),(N))
    #define SrvB_MulShRight_S32S32_U16_inline(X,Y,N)           rba_MfxTCCommon_Prv_MulShRight_s32s32u8_u16_Inl((X),(Y),(N))
    #define SrvB_MulShRight_U32U32_U16_inline(X,Y,N)           rba_MfxTCCommon_Prv_MulShRight_u32u32u8_u16_Inl((X),(Y),(N))
    #define SrvB_Sub_S32S32_S32_inline(X,Y)                    rba_MfxTCCommon_Prv_Sub_s32s32_s32_Inl((X),(Y))
    #define SrvB_Sub_U32U32_U32_inline(X,Y)                    rba_MfxTCCommon_Prv_Sub_u32u32_u32_Inl((X),(Y))
    #define SrvB_Sub_U32U32_U16_inline(X,Y)                    rba_MfxTCCommon_Prv_Sub_u32u32_u16_Inl((X),(Y))
    /* Div Function */
    #if (MFX_CFG_OPTIMIZATION == MFX_CFG_TCCOMMON)
        #define SrvB_Div_U32U32_U16_inline(X,Y)                    rba_MfxTCCommon_Prv_Div_u32u32_u16_Inl((X),(Y))
        #define SrvB_Div_S32U32_S16_inline(X,Y)                    rba_MfxTCCommon_Prv_Div_s32u32_s16_Inl((X),(Y))
        #define SrvB_Div_S32S32_S16_inline(X,Y)                    rba_MfxTCCommon_Prv_Div_s32s32_s16_Inl((X),(Y))
        #define SrvB_Div_S32U32_S32_inline(X,Y)                    rba_MfxTCCommon_Prv_Div_s32u32_s32_Inl((X),(Y))
    #else
        #define SrvB_Div_U32U32_U16_inline(X,Y)                    rba_MfxTC27xx_Prv_Div_u32u32_u16_Inl((X),(Y))
        #define SrvB_Div_S32U32_S16_inline(X,Y)                    rba_MfxTC27xx_Prv_Div_s32u32_s16_Inl((X),(Y))
        #define SrvB_Div_S32S32_S16_inline(X,Y)                    rba_MfxTC27xx_Prv_Div_s32s32_s16_Inl((X),(Y))
        #define SrvB_Div_S32U32_S32_inline(X,Y)                    rba_MfxTC27xx_Prv_Div_s32u32_s32_Inl((X),(Y))
    #endif
#elif ((MFX_CFG_OPTIMIZATION == MFX_CFG_MPCCOMMON) || (MFX_CFG_OPTIMIZATION == MFX_CFG_MPCCUT2))
    #define SrvB_Add_U32S32_S32_inline(X,Y)                    rba_MfxMPCCommon_Prv_Add_u32s32_s32_Inl((X),(Y))
    #define SrvB_MulShRight_U32U32_U32_inline(X,Y,N)           rba_MfxMPCCommon_Prv_MulShRight_u32u32u8_u32_Inl((X),(Y),(N))
    /* Optimization for cut1 and cut2 JDP device */
    #if (MFX_CFG_OPTIMIZATION == MFX_CFG_MPCCOMMON)
        #define SrvB_Add_S32S32_S8_inline(X,Y)                     rba_MfxMPCCommon_Prv_Add_s32s32_s8_Inl((X),(Y))
        #define SrvB_Add_S32S32_S32_inline(X,Y)                    rba_MfxMPCCommon_Prv_Add_s32s32_s32_Inl((X),(Y))
        #define SrvB_Add_S32S32_S16_inline(X,Y)                    rba_MfxMPCCommon_Prv_Add_s32s32_s16_Inl((X),(Y))
        #define SrvB_Add_U32U32_U8_inline(X,Y)                     rba_MfxMPCCommon_Prv_Add_u32u32_u8_Inl((X),(Y))
        #define SrvB_Add_U32U32_U32_inline(X,Y)                    rba_MfxMPCCommon_Prv_Add_u32u32_u32_Inl((X),(Y))
        #define SrvB_Add_U32U32_U16_inline(X,Y)                    rba_MfxMPCCommon_Prv_Add_u32u32_u16_Inl((X),(Y))
        #define SrvB_Add_U32S32_U32_inline(X,Y)                    rba_MfxMPCCommon_Prv_Add_u32s32_u32_Inl((X),(Y))
        #define SrvB_Div_U32U32_U16_inline(X,Y)                    rba_MfxMPCCommon_Prv_Div_u32u32_u16_Inl((X),(Y))
        #define SrvB_Div_S32U32_S16_inline(X,Y)                    rba_MfxMPCCommon_Prv_Div_s32u32_s16_Inl((X),(Y))
        #define SrvB_Div_S32S32_S16_inline(X,Y)                    rba_MfxMPCCommon_Prv_Div_s32s32_s16_Inl((X),(Y))
        #define SrvB_Div_S32U32_S32_inline(X,Y)                    rba_MfxMPCCommon_Prv_Div_s32u32_s32_Inl((X),(Y))
        #define SrvB_Mul_S32S32_S32_inline(X,Y)                    rba_MfxMPCCommon_Prv_Mul_s32s32_s32_Inl((X),(Y))
        #define SrvB_Mul_U32U32_U32_inline(X,Y)                    rba_MfxMPCCommon_Prv_Mul_u32u32_u32_Inl((X),(Y))
        #define SrvB_MulDiv_U32U32U32_U16_inline(X,Y,Z)            rba_MfxMPCCommon_Prv_MulDiv_u32u32u32_u16_Inl((X),(Y),(Z))
        #define SrvB_MulShRight_S32S32_S32_inline(X,Y,N)           rba_MfxMPCCommon_Prv_MulShRight_s32s32u8_s32_Inl((X),(Y),(N))
        #define SrvB_MulShRight_S32S32_U16_inline(X,Y,N)           rba_MfxMPCCommon_Prv_MulShRight_s32s32u8_u16_Inl((X),(Y),(N))
        #define SrvB_MulShRight_U32U32_U16_inline(X,Y,N)           rba_MfxMPCCommon_Prv_MulShRight_u32u32u8_u16_Inl((X),(Y),(N))
        #define SrvB_Sub_S32S32_S32_inline(X,Y)                    rba_MfxMPCCommon_Prv_Sub_s32s32_s32_Inl((X),(Y))
        #define SrvB_Sub_U32U32_U32_inline(X,Y)                    rba_MfxMPCCommon_Prv_Sub_u32u32_u32_Inl((X),(Y))
        #define SrvB_Sub_U32U32_U16_inline(X,Y)                    rba_MfxMPCCommon_Prv_Sub_u32u32_u16_Inl((X),(Y))
    #else
        #define SrvB_Add_S32S32_S8_inline(X,Y)                     rba_MfxMPCCut2_Prv_Add_s32s32_s8_Inl((X),(Y))
        #define SrvB_Add_S32S32_S32_inline(X,Y)                    rba_MfxMPCCut2_Prv_Add_s32s32_s32_Inl((X),(Y))
        #define SrvB_Add_S32S32_S16_inline(X,Y)                    rba_MfxMPCCut2_Prv_Add_s32s32_s16_Inl((X),(Y))
        #define SrvB_Add_U32U32_U8_inline(X,Y)                     rba_MfxMPCCut2_Prv_Add_u32u32_u8_Inl((X),(Y))
        #define SrvB_Add_U32U32_U32_inline(X,Y)                    rba_MfxMPCCut2_Prv_Add_u32u32_u32_Inl((X),(Y))
        #define SrvB_Add_U32U32_U16_inline(X,Y)                    rba_MfxMPCCut2_Prv_Add_u32u32_u16_Inl((X),(Y))
        #define SrvB_Add_U32S32_U32_inline(X,Y)                    rba_MfxMPCCut2_Prv_Add_u32s32_u32_Inl((X),(Y))
        #define SrvB_Div_U32U32_U16_inline(X,Y)                    rba_MfxMPCCut2_Prv_Div_u32u32_u16_Inl((X),(Y))
        #define SrvB_Div_S32U32_S16_inline(X,Y)                    rba_MfxMPCCut2_Prv_Div_s32u32_s16_Inl((X),(Y))
        #define SrvB_Div_S32S32_S16_inline(X,Y)                    rba_MfxMPCCut2_Prv_Div_s32s32_s16_Inl((X),(Y))
        #define SrvB_Div_S32U32_S32_inline(X,Y)                    rba_MfxMPCCut2_Prv_Div_s32u32_s32_Inl((X),(Y))
        #define SrvB_Mul_S32S32_S32_inline(X,Y)                    rba_MfxMPCCut2_Prv_Mul_s32s32_s32_Inl((X),(Y))
        #define SrvB_Mul_U32U32_U32_inline(X,Y)                    rba_MfxMPCCut2_Prv_Mul_u32u32_u32_Inl((X),(Y))
        #define SrvB_MulDiv_U32U32U32_U16_inline(X,Y,Z)            rba_MfxMPCCut2_Prv_MulDiv_u32u32u32_u16_Inl((X),(Y),(Z))
        #define SrvB_MulShRight_S32S32_S32_inline(X,Y,N)           rba_MfxMPCCut2_Prv_MulShRight_s32s32u8_s32_Inl((X),(Y),(N))
        #define SrvB_MulShRight_S32S32_U16_inline(X,Y,N)           rba_MfxMPCCut2_Prv_MulShRight_s32s32u8_u16_Inl((X),(Y),(N))
        #define SrvB_MulShRight_U32U32_U16_inline(X,Y,N)           rba_MfxMPCCut2_Prv_MulShRight_u32u32u8_u16_Inl((X),(Y),(N))
        #define SrvB_Sub_S32S32_S32_inline(X,Y)                    rba_MfxMPCCut2_Prv_Sub_s32s32_s32_Inl((X),(Y))
        #define SrvB_Sub_U32U32_U32_inline(X,Y)                    rba_MfxMPCCut2_Prv_Sub_u32u32_u32_Inl((X),(Y))
        #define SrvB_Sub_U32U32_U16_inline(X,Y)                    rba_MfxMPCCut2_Prv_Sub_u32u32_u16_Inl((X),(Y))
    #endif
#else
    #define SrvB_Add_S32S32_S8_inline(X,Y)                     Mfx_Prv_Add_s32s32_s8_Inl((X),(Y))
    #define SrvB_Add_S32S32_S32_inline(X,Y)                    Mfx_Prv_Add_s32s32_s32_Inl((X),(Y))
    #define SrvB_Add_S32S32_S16_inline(X,Y)                    Mfx_Prv_Add_s32s32_s16_Inl((X),(Y))
    #define SrvB_Add_U32U32_U8_inline(X,Y)                     Mfx_Prv_Add_u32u32_u8_Inl((X),(Y))
    #define SrvB_Add_U32U32_U32_inline(X,Y)                    Mfx_Prv_Add_u32u32_u32_Inl((X),(Y))
    #define SrvB_Add_U32U32_U16_inline(X,Y)                    Mfx_Prv_Add_u32u32_u16_Inl((X),(Y))
    #define SrvB_Add_U32S32_U32_inline(X,Y)                    Mfx_Prv_Add_u32s32_u32_Inl((X),(Y))
    #define SrvB_Add_U32S32_S32_inline(X,Y)                    Mfx_Prv_Add_u32s32_s32_Inl((X),(Y))
    #define SrvB_Div_U32U32_U16_inline(X,Y)                    Mfx_Prv_Div_u32u32_u16_Inl((X),(Y))
    #define SrvB_Div_S32U32_S16_inline(X,Y)                    Mfx_Prv_Div_s32u32_s16_Inl((X),(Y))
    #define SrvB_Div_S32S32_S16_inline(X,Y)                    Mfx_Prv_Div_s32u32_s16_Inl((X),(Y))
    #define SrvB_Div_S32U32_S32_inline(X,Y)                    Mfx_Prv_Div_s32u32_s32_Inl((X),(Y))
    #define SrvB_Mul_S32S32_S32_inline(X,Y)                    Mfx_Prv_Mul_s32s32_s32_Inl((X),(Y))
    #define SrvB_Mul_U32U32_U32_inline(X,Y)                    Mfx_Prv_Mul_u32u32_u32_Inl((X),(Y))
    #define SrvB_MulDiv_U32U32U32_U16_inline(X,Y,Z)            Mfx_Prv_MulDiv_u32u32u32_u16_Inl((X),(Y),(Z))
    #define SrvB_MulShRight_S32S32_S32_inline(X,Y,N)           Mfx_Prv_MulShRight_s32s32u8_s32_Inl((X),(Y),(N))
    #define SrvB_MulShRight_U32U32_U32_inline(X,Y,N)           Mfx_Prv_MulShRight_u32u32u8_u32_Inl((X),(Y),(N))
    #define SrvB_MulShRight_S32S32_U16_inline(X,Y,N)           Mfx_Prv_MulShRight_s32s32u8_u16_Inl((X),(Y),(N))
    #define SrvB_MulShRight_U32U32_U16_inline(X,Y,N)           Mfx_Prv_MulShRight_u32u32u8_u16_Inl((X),(Y),(N))
    #define SrvB_Sub_S32S32_S32_inline(X,Y)                    Mfx_Prv_Sub_s32s32_s32_Inl((X),(Y))
    #define SrvB_Sub_U32U32_U32_inline(X,Y)                    Mfx_Prv_Sub_u32u32_u32_Inl((X),(Y))
    #define SrvB_Sub_U32U32_U16_inline(X,Y)                    Mfx_Prv_Sub_u32u32_u16_Inl((X),(Y))
#endif

#define SrvB_RangeLimiter_S8_inline(X, Min, Max)           Mfx_Prv_Limit_s8_Inl((X),(Min),(Max))
#define SrvB_RangeLimiter_S16_inline(X, Min, Max)          Mfx_Prv_Limit_s16_Inl((X),(Min),(Max))
#define SrvB_RangeLimiter_S32_inline(X, Min, Max)          Mfx_Prv_Limit_s32_Inl((X),(Min),(Max))
#define SrvB_RangeLimiter_U8_inline(X, Min, Max)           Mfx_Prv_Limit_u8_Inl((X),(Min),(Max))
#define SrvB_RangeLimiter_U16_inline(X, Min, Max)          Mfx_Prv_Limit_u16_Inl((X),(Min),(Max))
#define SrvB_RangeLimiter_U32_inline(X, Min, Max)          Mfx_Prv_Limit_u32_Inl((X),(Min),(Max))

LOCAL_INLINE void SrvB_PutBitU16(uint16* Base_pu16, uint32 Pos_u32, uint32 Val_u32)
{
    bool Val;
    Val = ((Val_u32 > 0u) ? TRUE : FALSE);
	Bfx_PutBit_u16u8u8((Base_pu16),(uint8)(Pos_u32),(Val));
}

LOCAL_INLINE void SrvB_PutBitU32(uint32* Base_pu32, uint32 Pos_u32, uint32 Val_u32)
{
    bool Val;
    Val = ((Val_u32 > 0u) ? TRUE : FALSE);
	Bfx_PutBit_u32u8u8((Base_pu32),(uint8)(Pos_u32),(Val));
}

LOCAL_INLINE void SrvB_PutBitU8(uint8* Base_pu8, uint32 Pos_u32, uint32 Val_u32)
{
    bool Val;
    Val = ((Val_u32 > 0u) ? TRUE : FALSE);
	Bfx_PutBit_u8u8u8((Base_pu8),(uint8)(Pos_u32),(Val));
}

/* _SRVB_AUTOSAR_H */
#endif

