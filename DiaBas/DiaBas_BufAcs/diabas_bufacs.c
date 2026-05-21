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

/* Includes */

#include "common.h"
#include "diabas_bufacs.h"

#ifndef CPU_BYTE_ORDER
#error >>>> 'CPU_BYTE_ORDER' undefined. This value needs to be defined for this file to compile!
#endif

#ifndef HIGH_BYTE_FIRST
#error >>>> 'HIGH_BYTE_FIRST' undefined. This value needs to be defined for this file to compile!
#endif


__PRAGMA_USE__CODE__diabas__HighSpeed__START

uint8 DiaBas_GetU8FromByteBuffer(const uint8* myBufMSB)
{
    return *myBufMSB;
}

uint16 DiaBas_GetU16FromByteBuffer(const uint8* myBufMSB)
{
    uint16 ResVal_u16 = 0;
    ResVal_u16 = (((uint16)(*myBufMSB)) << 8);
    ResVal_u16 |= (uint16)(((uint8)(*(myBufMSB+1)))); // this line contains extra (uint8) typecasting!
    return ResVal_u16;
}

uint32 DiaBas_GetU32FromByteBuffer(const uint8* myBufMSB)
{
    uint32 ResVal_u32 = 0;
    ResVal_u32 = (((uint32)(*myBufMSB)) << 24);
    ResVal_u32 |= (((uint32)(*(myBufMSB+1))) << 16);
    ResVal_u32 |= (((uint32)(*(myBufMSB+2))) << 8);
    ResVal_u32 |= (uint32)(*(myBufMSB+3));
    return ResVal_u32;
}

sint8 DiaBas_GetS8FromByteBuffer(const uint8* myBufMSB)
{
    sint8 ResVal_s8 = 0;
    ResVal_s8 = (sint8)(*myBufMSB);
    return ResVal_s8;
}

sint16 DiaBas_GetS16FromByteBuffer(const uint8* myBufMSB)
{
    sint16 ResVal_s16 = 0;
    ResVal_s16 = (sint16)(((uint16)(*myBufMSB)) << 8);
    ResVal_s16 = (sint16)(((uint16)ResVal_s16) |((uint16)(*(myBufMSB+1))));
    return ResVal_s16;
}

sint32 DiaBas_GetS32FromByteBuffer(const uint8* myBufMSB)
{
    sint32 ResVal_s32;
    ResVal_s32 = (sint32)(((uint32)(*myBufMSB)) << 24);
    ResVal_s32 = (sint32)(((uint32)ResVal_s32) | (((uint32)(*(myBufMSB+1))) << 16));
    ResVal_s32 = (sint32)(((uint32)ResVal_s32) | (((uint32)(*(myBufMSB+2))) << 8));
    ResVal_s32 = (sint32)(((uint32)ResVal_s32) | ((uint32)(*(myBufMSB+3))));
    return ResVal_s32;
}

void DiaBas_GetU8Array1DFromByteBuffer(const uint8* myBufMSB, uint8* DestArrAdd_pu8, uint8 NumColmns_u8)
{
    uint8 idx_u8;
    for(idx_u8 = 0; idx_u8 < NumColmns_u8; idx_u8++)
    {
        (*DestArrAdd_pu8) = DiaBas_GetU8FromByteBuffer(myBufMSB);
        myBufMSB++;
        DestArrAdd_pu8++;
    }
}

void DiaBas_GetU16Array1DFromByteBuffer(const uint8* myBufMSB, uint16* DestArrAdd_pu16, uint8 NumColmns_u8)
{
    uint8 idx_u8;
    for(idx_u8 = 0; idx_u8 < NumColmns_u8; idx_u8++)
    {
        (*DestArrAdd_pu16) = DiaBas_GetU16FromByteBuffer(myBufMSB);
        myBufMSB += 2;
        DestArrAdd_pu16++;
    }
}

void DiaBas_GetU32Array1DFromByteBuffer(const uint8* myBufMSB, uint32* DestArrAdd_pu32, uint8 NumColmns_u8)
{
    uint8 idx_u8;
    for(idx_u8 = 0; idx_u8 < NumColmns_u8; idx_u8++)
    {
        (*DestArrAdd_pu32) = DiaBas_GetU32FromByteBuffer(myBufMSB);
        myBufMSB += 4;
        DestArrAdd_pu32++;
    }
}

void DiaBas_GetS8Array1DFromByteBuffer(const uint8* myBufMSB, sint8* DestArrAdd_ps8, uint8 NumColmns_u8)
{
    uint8 idx_u8;
    for(idx_u8 = 0; idx_u8 < NumColmns_u8; idx_u8++)
    {
        (*DestArrAdd_ps8) = DiaBas_GetS8FromByteBuffer(myBufMSB);
        myBufMSB++;
        DestArrAdd_ps8++;
    }
}

void DiaBas_GetS16Array1DFromByteBuffer(const uint8* myBufMSB, sint16* DestArrAdd_ps16, uint8 NumColmns_u8)
{
    uint8 idx_u8;
    for(idx_u8 = 0; idx_u8 < NumColmns_u8; idx_u8++)
    {
        (*DestArrAdd_ps16) = DiaBas_GetS16FromByteBuffer(myBufMSB);
        myBufMSB +=2;
        DestArrAdd_ps16++;
    }
}

void DiaBas_GetS32Array1DFromByteBuffer(const uint8* myBufMSB, sint32* DestArrAdd_ps32, uint8 NumColmns_u8)
{
    uint8 idx_u8;
    for(idx_u8 = 0; idx_u8 < NumColmns_u8; idx_u8++)
    {
        (*DestArrAdd_ps32) = DiaBas_GetS32FromByteBuffer(myBufMSB);
        myBufMSB +=4;
        DestArrAdd_ps32++;
    }
}

void DiaBas_GetU8Array2DFromByteBuffer(const uint8* myBufMSB, uint8 (*DestArrAdd_pau8)[], uint8 NumRows_u8, uint8 NumColmns_u8)
{
    void* tmpPtr_pv;
    uint8 idxR_u8;
    for(idxR_u8 = 0; idxR_u8 < NumRows_u8; idxR_u8++)
    {
        tmpPtr_pv = (((uint8*)(void*)DestArrAdd_pau8) + (idxR_u8*NumColmns_u8));
        DiaBas_GetU8Array1DFromByteBuffer(myBufMSB, tmpPtr_pv, NumColmns_u8);
        myBufMSB += (NumColmns_u8 * 1);
    }
}

void DiaBas_GetU16Array2DFromByteBuffer(const uint8* myBufMSB, uint16 (*DestArrAdd_pau16)[], uint8 NumRows_u8, uint8 NumColmns_u8)
{
    void* tmpPtr_pv;
    uint8 idxR_u8;
    for(idxR_u8 = 0; idxR_u8 < NumRows_u8; idxR_u8++)
    {
        tmpPtr_pv = (((uint16*)(void*)DestArrAdd_pau16) + (idxR_u8*NumColmns_u8));
        DiaBas_GetU16Array1DFromByteBuffer(myBufMSB, tmpPtr_pv, NumColmns_u8);
        myBufMSB += (NumColmns_u8 * 2);
    }
}

void DiaBas_GetU32Array2DFromByteBuffer(const uint8* myBufMSB, uint32 (*DestArrAdd_pau32)[], uint8 NumRows_u8, uint8 NumColmns_u8)
{
    void* tmpPtr_pv;
    uint8 idxR_u8;
    for(idxR_u8 = 0; idxR_u8 < NumRows_u8; idxR_u8++)
    {
        tmpPtr_pv = (((uint32*)(void*)DestArrAdd_pau32) + (idxR_u8*NumColmns_u8));
        DiaBas_GetU32Array1DFromByteBuffer(myBufMSB, tmpPtr_pv, NumColmns_u8);
        myBufMSB += (NumColmns_u8 * 4);
    }
}

void DiaBas_GetS8Array2DFromByteBuffer(const uint8* myBufMSB, sint8 (*DestArrAdd_pas8)[], uint8 NumRows_u8, uint8 NumColmns_u8)
{
    void* tmpPtr_pv;
    uint8 idxR_u8;
    for(idxR_u8 = 0; idxR_u8 < NumRows_u8; idxR_u8++)
    {
        tmpPtr_pv = (((sint8*)(void*)DestArrAdd_pas8) + (idxR_u8*NumColmns_u8));
        DiaBas_GetS8Array1DFromByteBuffer(myBufMSB, tmpPtr_pv, NumColmns_u8);
        myBufMSB += (NumColmns_u8 * 1);
    }
}

void DiaBas_GetS16Array2DFromByteBuffer(const uint8* myBufMSB, sint16 (*DestArrAdd_pas16)[], uint8 NumRows_u8, uint8 NumColmns_u8)
{
    void* tmpPtr_pv;
    uint8 idxR_u8;
    for(idxR_u8 = 0; idxR_u8 < NumRows_u8; idxR_u8++)
    {
        tmpPtr_pv = (((sint16*)(void*)DestArrAdd_pas16) + (idxR_u8*NumColmns_u8));
        DiaBas_GetS16Array1DFromByteBuffer(myBufMSB, tmpPtr_pv, NumColmns_u8);
        myBufMSB += (NumColmns_u8 * 2);
    }
}

void DiaBas_GetS32Array2DFromByteBuffer(const uint8* myBufMSB, sint32 (*DestArrAdd_pas32)[], uint8 NumRows_u8, uint8 NumColmns_u8)
{
    void* tmpPtr_pv;
    uint8 idxR_u8;
    for(idxR_u8 = 0; idxR_u8 < NumRows_u8; idxR_u8++)
    {
        tmpPtr_pv = (((sint32*)(void*)DestArrAdd_pas32) + (idxR_u8*NumColmns_u8));
        DiaBas_GetS32Array1DFromByteBuffer(myBufMSB, tmpPtr_pv, NumColmns_u8);
        myBufMSB += (NumColmns_u8 * 4);
    }
}

void DiaBas_SetU8ToByteBuffer(uint8* myBufMSB, uint8 myData_u8)
{
    myBufMSB[0] = (myData_u8);
}

void DiaBas_SetU16ToByteBuffer(uint8* myBufMSB, uint16 myData_u16)
{
    myBufMSB[0] = (uint8)((myData_u16 & 0xFF00) >> 8);
    myBufMSB[1] = (uint8)(myData_u16 & 0x00FF);
}

void DiaBas_SetU32ToByteBuffer(uint8* myBufMSB, uint32 myData_u32)
{
    myBufMSB[0] = (uint8)((myData_u32 & 0xFF000000) >> 24);
    myBufMSB[1] = (uint8)((myData_u32 & 0x00FF0000) >> 16);
    myBufMSB[2] = (uint8)((myData_u32 & 0x0000FF00) >> 8);
    myBufMSB[3] = (uint8)(myData_u32 & 0x000000FF);
}

void DiaBas_SetS8ToByteBuffer(uint8* myBufMSB, sint8 myData_s8)
{
    myBufMSB[0] = (uint8)(myData_s8);
}

void DiaBas_SetS16ToByteBuffer(uint8* myBufMSB, sint16 myData_s16)
{
    myBufMSB[0] = (uint8)((((uint16)myData_s16) & 0xFF00) >> 8);
    myBufMSB[1] = (uint8)(((uint16)myData_s16) & 0x00FF);
}

void DiaBas_SetS32ToByteBuffer(uint8* myBufMSB, sint32 myData_s32)
{
    myBufMSB[0] = (uint8)((((uint32)myData_s32) & 0xFF000000) >> 24);
    myBufMSB[1] = (uint8)((((uint32)myData_s32) & 0x00FF0000) >> 16);
    myBufMSB[2] = (uint8)((((uint32)myData_s32) & 0x0000FF00) >> 8);
    myBufMSB[3] = (uint8)(((uint32)myData_s32) & 0x000000FF);
}

void DiaBas_SetU8Array1DToByteBuffer(uint8* myBufMSB, const uint8* SrcArrAdd_pu8, uint8 NumColmns_u8)
{
    uint8 idx_u8;
    for(idx_u8 = 0; idx_u8 < NumColmns_u8; idx_u8++)
    {
        DiaBas_SetU8ToByteBuffer(myBufMSB, *SrcArrAdd_pu8);
        myBufMSB++;
        SrcArrAdd_pu8++;
    }
}

void DiaBas_SetU16Array1DToByteBuffer(uint8* myBufMSB, const uint16* SrcArrAdd_pu16, uint8 NumColmns_u8)
{
    uint8 idx_u8;
    for(idx_u8 = 0; idx_u8 < NumColmns_u8; idx_u8++)
    {
        DiaBas_SetU16ToByteBuffer(myBufMSB, *SrcArrAdd_pu16);
        myBufMSB += 2;
        SrcArrAdd_pu16++;
    }
}

void DiaBas_SetU32Array1DToByteBuffer(uint8* myBufMSB, const uint32* SrcArrAdd_pu32, uint8 NumColmns_u8)
{
    uint8 idx_u8;
    for(idx_u8 = 0; idx_u8 < NumColmns_u8; idx_u8++)
    {
        DiaBas_SetU32ToByteBuffer(myBufMSB, *SrcArrAdd_pu32);
        myBufMSB += 4;
        SrcArrAdd_pu32++;
    }
}

void DiaBas_SetS8Array1DToByteBuffer(uint8* myBufMSB, const sint8* SrcArrAdd_ps8, uint8 NumColmns_u8)
{
    uint8 idx_u8;
    for(idx_u8 = 0; idx_u8 < NumColmns_u8; idx_u8++)
    {
        DiaBas_SetS8ToByteBuffer(myBufMSB, *SrcArrAdd_ps8);
        myBufMSB++;
        SrcArrAdd_ps8++;
    }
}

void DiaBas_SetS16Array1DToByteBuffer(uint8* myBufMSB, const sint16* SrcArrAdd_ps16, uint8 NumColmns_u8)
{
    uint8 idx_u8;
    for(idx_u8 = 0; idx_u8 < NumColmns_u8; idx_u8++)
    {
        DiaBas_SetS16ToByteBuffer(myBufMSB, *SrcArrAdd_ps16);
        myBufMSB += 2;
        SrcArrAdd_ps16++;
    }
}

void DiaBas_SetS32Array1DToByteBuffer(uint8* myBufMSB, const sint32* SrcArrAdd_ps32, uint8 NumColmns_u8)
{
    uint8 idx_u8;
    for(idx_u8 = 0; idx_u8 < NumColmns_u8; idx_u8++)
    {
        DiaBas_SetS32ToByteBuffer(myBufMSB, *SrcArrAdd_ps32);
        myBufMSB += 4;
        SrcArrAdd_ps32++;
    }
}

void DiaBas_SetU8Array2DToByteBuffer(uint8* myBufMSB, uint8 (*const SrcArrAdd_pau8)[], uint8 NumRows_u8, uint8 NumColmns_u8)
{
    void* tmpPtr_pv;
    uint8 idxR_u8;
    for(idxR_u8 = 0; idxR_u8 < NumRows_u8; idxR_u8++)
    {
        tmpPtr_pv = (((uint8*)(void*)SrcArrAdd_pau8) + (idxR_u8*NumColmns_u8));
        DiaBas_SetU8Array1DToByteBuffer(myBufMSB, tmpPtr_pv, NumColmns_u8);
        myBufMSB += (NumColmns_u8 * 1);
    }
}

void DiaBas_SetU16Array2DToByteBuffer(uint8* myBufMSB, uint16 (*const SrcArrAdd_pau16)[], uint8 NumRows_u8, uint8 NumColmns_u8)
{
    void* tmpPtr_pv;
    uint8 idxR_u8;
    for(idxR_u8 = 0; idxR_u8 < NumRows_u8; idxR_u8++)
    {
        tmpPtr_pv = (((uint16*)(void*)SrcArrAdd_pau16) + (idxR_u8*NumColmns_u8));
        DiaBas_SetU16Array1DToByteBuffer(myBufMSB, tmpPtr_pv, NumColmns_u8);
        myBufMSB += (NumColmns_u8 * 2);
    }
}

void DiaBas_SetU32Array2DToByteBuffer(uint8* myBufMSB, uint32 (*const SrcArrAdd_pau32)[], uint8 NumRows_u8, uint8 NumColmns_u8)
{
    void* tmpPtr_pv;
    uint8 idxR_u8;
    for(idxR_u8 = 0; idxR_u8 < NumRows_u8; idxR_u8++)
    {
        tmpPtr_pv = (((uint32*)(void*)SrcArrAdd_pau32) + (idxR_u8*NumColmns_u8));
        DiaBas_SetU32Array1DToByteBuffer(myBufMSB, tmpPtr_pv, NumColmns_u8);
        myBufMSB += (NumColmns_u8 * 4);
    }
}

void DiaBas_SetS8Array2DToByteBuffer(uint8* myBufMSB, sint8 (*const SrcArrAdd_pas8)[], uint8 NumRows_u8, uint8 NumColmns_u8)
{
    void* tmpPtr_pv;
    uint8 idxR_u8;
    for(idxR_u8 = 0; idxR_u8 < NumRows_u8; idxR_u8++)
    {
        tmpPtr_pv = (((sint8*)(void*)SrcArrAdd_pas8) + (idxR_u8*NumColmns_u8));
        DiaBas_SetS8Array1DToByteBuffer(myBufMSB, tmpPtr_pv, NumColmns_u8);
        myBufMSB += (NumColmns_u8 * 1);
    }
}

void DiaBas_SetS16Array2DToByteBuffer(uint8* myBufMSB, sint16 (*const SrcArrAdd_pas16)[], uint8 NumRows_u8, uint8 NumColmns_u8)
{
    void* tmpPtr_pv;
    uint8 idxR_u8;
    for(idxR_u8 = 0; idxR_u8 < NumRows_u8; idxR_u8++)
    {
        tmpPtr_pv = (((sint16*)(void*)SrcArrAdd_pas16) + (idxR_u8*NumColmns_u8));
        DiaBas_SetS16Array1DToByteBuffer(myBufMSB, tmpPtr_pv, NumColmns_u8);
        myBufMSB += (NumColmns_u8 * 2);
    }
}

void DiaBas_SetS32Array2DToByteBuffer(uint8* myBufMSB, sint32 (*const SrcArrAdd_pas32)[], uint8 NumRows_u8, uint8 NumColmns_u8)
{
    void* tmpPtr_pv;
    uint8 idxR_u8;
    for(idxR_u8 = 0; idxR_u8 < NumRows_u8; idxR_u8++)
    {
        tmpPtr_pv = (((sint32*)(void*)SrcArrAdd_pas32) + (idxR_u8*NumColmns_u8));
        DiaBas_SetS32Array1DToByteBuffer(myBufMSB, tmpPtr_pv, NumColmns_u8);
        myBufMSB += (NumColmns_u8 * 4);
    }
}


void DiaBas_SwapBytes32(uint8 *xValue_pu8)
{
    uint8 temp_u8;

    /* swap bytes 0 <-> 3 */
    temp_u8 = xValue_pu8[0];
    xValue_pu8[0] = xValue_pu8[3];
    xValue_pu8[3] = temp_u8;
    /* swap bytes 1 <-> 2 */
    temp_u8 = xValue_pu8[1];
    xValue_pu8[1] = xValue_pu8[2];
    xValue_pu8[2] = temp_u8;
}

void DiaBas_SwapBytes16(uint8 *xValue_pu8)
{
    uint8 temp_u8;

    /* swap bytes 0 <-> 1 */
    temp_u8 = xValue_pu8[0];
    xValue_pu8[0] = xValue_pu8[1];
    xValue_pu8[1] = temp_u8;
}

real32 DiaBas_GetR32FromByteBuffer(const uint8* myBufMSB)
{
    #if (CPU_BYTE_ORDER == HIGH_BYTE_FIRST)
    const real32* myTempPtr_pr32 = (const void*) myBufMSB;
    return *myTempPtr_pr32;
    #else
    /* Initialise myTemp_r32 to avoid MISRA warning about unset variable */
    real32 myTemp_r32 = 0.0f;
    uint8 * myTempPtr_pu8 = (void*)&myTemp_r32;
    uint8 idx_u8;
    for (idx_u8 = 0; idx_u8 < 4; idx_u8++)
    {
        myTempPtr_pu8[idx_u8] = myBufMSB[3 - idx_u8];
    }
    return myTemp_r32;
    #endif
}

void DiaBas_GetR32Array1DFromByteBuffer(const uint8* myBufMSB, real32* DestArrAdd_pr32, uint8 NumColmns_u8)
{
    uint8 idx_u8;
    for(idx_u8 = 0; idx_u8 < NumColmns_u8; idx_u8++)
    {
        (*DestArrAdd_pr32) = DiaBas_GetR32FromByteBuffer(myBufMSB);
        myBufMSB += 4;
        DestArrAdd_pr32++;
    }
}

void DiaBas_GetR32Array2DFromByteBuffer(const uint8* myBufMSB, real32 (*DestArrAdd_par32)[], uint8 NumRows_u8, uint8 NumColmns_u8)
{
    void* tmpPtr_pv;
    uint8 idxR_u8;
    for(idxR_u8 = 0; idxR_u8 < NumRows_u8; idxR_u8++)
    {
        tmpPtr_pv = (((real32*)(void*)DestArrAdd_par32) + (idxR_u8*NumColmns_u8));
        DiaBas_GetR32Array1DFromByteBuffer(myBufMSB, tmpPtr_pv, NumColmns_u8);
        myBufMSB += (NumColmns_u8 * 4);
    }
}

void DiaBas_SetR32ToByteBuffer(uint8* myBufMSB, real32 myData_r32)
{
    #if (CPU_BYTE_ORDER == HIGH_BYTE_FIRST)
    real32* myTempPtr_pr32 = (void*) myBufMSB;
    *myTempPtr_pr32 = myData_r32;
    #else
    uint8* myTempPtr_u8 = (void*) &myData_r32;
    uint8 idx_u8;
    for (idx_u8 = 0; idx_u8 < 4; idx_u8++)
    {
        myBufMSB[idx_u8] = myTempPtr_u8[3 - idx_u8];
    }
    #endif
}

void DiaBas_SetR32Array1DToByteBuffer(uint8* myBufMSB, const real32* SrcArrAdd_pr32, uint8 NumColmns_u8)
{
    uint8 idx_u8;
    for(idx_u8 = 0; idx_u8 < NumColmns_u8; idx_u8++)
    {
        DiaBas_SetR32ToByteBuffer(myBufMSB, *SrcArrAdd_pr32);
        myBufMSB += 4;
        SrcArrAdd_pr32++;
    }
}

void DiaBas_SetR32Array2DToByteBuffer(uint8* myBufMSB, real32 (*const SrcArrAdd_par32)[], uint8 NumRows_u8, uint8 NumColmns_u8)
{
    void* tmpPtr_pv;
    uint8 idxR_u8;
    for(idxR_u8 = 0; idxR_u8 < NumRows_u8; idxR_u8++)
    {
        tmpPtr_pv = (((real32*)(void*)SrcArrAdd_par32) + (idxR_u8*NumColmns_u8));
        DiaBas_SetR32Array1DToByteBuffer(myBufMSB, tmpPtr_pv, NumColmns_u8);
        myBufMSB += (NumColmns_u8 * 4);
    }
}

__PRAGMA_USE__CODE__diabas__HighSpeed__END

