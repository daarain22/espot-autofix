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

#ifndef _DIABAS_BUFACS_H
#define _DIABAS_BUFACS_H

__PRAGMA_USE__CODE__diabas__HighSpeed__START

extern uint8 DiaBas_GetU8FromByteBuffer(const uint8* myBufMSB);
extern uint16 DiaBas_GetU16FromByteBuffer(const uint8* myBufMSB);
extern uint32 DiaBas_GetU32FromByteBuffer(const uint8* myBufMSB);
extern sint8 DiaBas_GetS8FromByteBuffer(const uint8* myBufMSB);
extern sint16 DiaBas_GetS16FromByteBuffer(const uint8* myBufMSB);
extern sint32 DiaBas_GetS32FromByteBuffer(const uint8* myBufMSB);
extern void DiaBas_GetU8Array1DFromByteBuffer(const uint8* myBufMSB, uint8* DestArrAdd_pu8, uint8 NumColmns_u8);
extern void DiaBas_GetU16Array1DFromByteBuffer(const uint8* myBufMSB, uint16* DestArrAdd_pu16, uint8 NumColmns_u8);
extern void DiaBas_GetU32Array1DFromByteBuffer(const uint8* myBufMSB, uint32* DestArrAdd_pu32, uint8 NumColmns_u8);
extern void DiaBas_GetS8Array1DFromByteBuffer(const uint8* myBufMSB, sint8* DestArrAdd_ps8, uint8 NumColmns_u8);
extern void DiaBas_GetS16Array1DFromByteBuffer(const uint8* myBufMSB, sint16* DestArrAdd_ps16, uint8 NumColmns_u8);
extern void DiaBas_GetS32Array1DFromByteBuffer(const uint8* myBufMSB, sint32* DestArrAdd_ps32, uint8 NumColmns_u8);
extern void DiaBas_GetU8Array2DFromByteBuffer(const uint8* myBufMSB, uint8 (*DestArrAdd_pau8)[], uint8 NumRows_u8, uint8 NumColmns_u8);
extern void DiaBas_GetU16Array2DFromByteBuffer(const uint8* myBufMSB, uint16 (*DestArrAdd_pau16)[], uint8 NumRows_u8, uint8 NumColmns_u8);
extern void DiaBas_GetU32Array2DFromByteBuffer(const uint8* myBufMSB, uint32 (*DestArrAdd_pau32)[], uint8 NumRows_u8, uint8 NumColmns_u8);
extern void DiaBas_GetS8Array2DFromByteBuffer(const uint8* myBufMSB, sint8 (*DestArrAdd_pas8)[], uint8 NumRows_u8, uint8 NumColmns_u8);
extern void DiaBas_GetS16Array2DFromByteBuffer(const uint8* myBufMSB, sint16 (*DestArrAdd_pas16)[], uint8 NumRows_u8, uint8 NumColmns_u8);
extern void DiaBas_GetS32Array2DFromByteBuffer(const uint8* myBufMSB, sint32 (*DestArrAdd_pas32)[], uint8 NumRows_u8, uint8 NumColmns_u8);
extern void DiaBas_SetU8ToByteBuffer(uint8* myBufMSB, uint8 myData_u8);
extern void DiaBas_SetU16ToByteBuffer(uint8* myBufMSB, uint16 myData_u16);
extern void DiaBas_SetU32ToByteBuffer(uint8* myBufMSB, uint32 myData_u32);
extern void DiaBas_SetS8ToByteBuffer(uint8* myBufMSB, sint8 myData_s8);
extern void DiaBas_SetS16ToByteBuffer(uint8* myBufMSB, sint16 myData_s16);
extern void DiaBas_SetS32ToByteBuffer(uint8* myBufMSB, sint32 myData_s32);
extern void DiaBas_SetU8Array1DToByteBuffer(uint8* myBufMSB, const uint8* SrcArrAdd_pu8, uint8 NumColmns_u8);
extern void DiaBas_SetU16Array1DToByteBuffer(uint8* myBufMSB, const uint16* SrcArrAdd_pu16, uint8 NumColmns_u8);
extern void DiaBas_SetU32Array1DToByteBuffer(uint8* myBufMSB, const uint32* SrcArrAdd_pu32, uint8 NumColmns_u8);
extern void DiaBas_SetS8Array1DToByteBuffer(uint8* myBufMSB, const sint8* SrcArrAdd_ps8, uint8 NumColmns_u8);
extern void DiaBas_SetS16Array1DToByteBuffer(uint8* myBufMSB, const sint16* SrcArrAdd_ps16, uint8 NumColmns_u8);
extern void DiaBas_SetS32Array1DToByteBuffer(uint8* myBufMSB, const sint32* SrcArrAdd_ps32, uint8 NumColmns_u8);
extern void DiaBas_SetU8Array2DToByteBuffer(uint8* myBufMSB, uint8 (*const SrcArrAdd_pau8)[], uint8 NumRows_u8, uint8 NumColmns_u8);
extern void DiaBas_SetU16Array2DToByteBuffer(uint8* myBufMSB, uint16 (*const SrcArrAdd_pau16)[], uint8 NumRows_u8, uint8 NumColmns_u8);
extern void DiaBas_SetU32Array2DToByteBuffer(uint8* myBufMSB, uint32 (*const SrcArrAdd_pau32)[], uint8 NumRows_u8, uint8 NumColmns_u8);
extern void DiaBas_SetS8Array2DToByteBuffer(uint8* myBufMSB, sint8 (*const SrcArrAdd_pas8)[], uint8 NumRows_u8, uint8 NumColmns_u8);
extern void DiaBas_SetS16Array2DToByteBuffer(uint8* myBufMSB, sint16 (*const SrcArrAdd_pas16)[], uint8 NumRows_u8, uint8 NumColmns_u8);
extern void DiaBas_SetS32Array2DToByteBuffer(uint8* myBufMSB, sint32 (*const SrcArrAdd_pas32)[], uint8 NumRows_u8, uint8 NumColmns_u8);
extern void DiaBas_SwapBytes16(uint8 *xValue_pu8);
extern void DiaBas_SwapBytes32(uint8 *xValue_pu8);
extern real32 DiaBas_GetR32FromByteBuffer(const uint8* myBufMSB);
extern void DiaBas_GetR32Array1DFromByteBuffer(const uint8* myBufMSB, real32* DestArrAdd_pr32, uint8 NumColmns_u8);
extern void DiaBas_GetR32Array2DFromByteBuffer(const uint8* myBufMSB, real32 (*DestArrAdd_par32)[], uint8 NumRows_u8, uint8 NumColmns_u8);
extern void DiaBas_SetR32ToByteBuffer(uint8* myBufMSB, real32 myData_r32);
extern void DiaBas_SetR32Array1DToByteBuffer(uint8* myBufMSB, const real32* SrcArrAdd_pr32, uint8 NumColmns_u8);
extern void DiaBas_SetR32Array2DToByteBuffer(uint8* myBufMSB, real32 (*const SrcArrAdd_par32)[], uint8 NumRows_u8, uint8 NumColmns_u8);

__PRAGMA_USE__CODE__diabas__HighSpeed__END

#endif

