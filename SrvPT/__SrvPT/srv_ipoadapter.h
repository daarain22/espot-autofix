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

/**
 ***********************************************************************************************************************
 * \moduledescription
 *                        Interpolation module for curve and map interpolation
 *
 * \scope                 API
 ***********************************************************************************************************************
 */
#ifndef _ADAPTER_ADS_CALC_
#define _ADAPTER_ADS_CALC_
#ifndef _IPOADAPTER_H_
#define _IPOADAPTER_H_	/* use adapter and calculate from one pointer to curve */

/*
 ***********************************************************************************************************************
 *
 *  INTERPOLATION CURVES NO GAPS ARE CREATED
 *
 ***********************************************************************************************************************
 */

LOCAL_INLINE sint8 SrvX_IpoCurve_U8_S8_AdsCalc(uint8 X, uint8 N, const uint8 *XDIST, const sint8 *VAL)
{
    (void)(*VAL);
    
    return (SrvX_IpoCurve_U8_S8(X,N,(XDIST),((const sint8*)(XDIST) + *(XDIST-1))));
}

LOCAL_INLINE uint8 SrvX_IpoCurve_S8_U8_AdsCalc(sint8 X, sint8 N, const sint8 *XDIST, const uint8 *VAL)
{
    (void)(*VAL);
    
    return (SrvX_IpoCurve_S8_U8(X,N,(XDIST),((const uint8*)(XDIST) + *(XDIST-1))));
}

LOCAL_INLINE sint8 SrvX_IpoCurve_S8_S8_AdsCalc(sint8 X, sint8 N, const sint8 *XDIST, const sint8 *VAL)
{
    (void)(*VAL);
    
    return (SrvX_IpoCurve_S8_S8(X,N,(XDIST),((XDIST) + *(XDIST-1))));
}

LOCAL_INLINE uint8 SrvX_IpoCurve_U8_U8_AdsCalc(uint8 X, uint8 N, const uint8 *XDIST, const uint8 *VAL)
{
    (void)(*VAL);
    
    return (SrvX_IpoCurve_U8_U8(X,N,(XDIST),((XDIST) + *(XDIST-1))));
}

LOCAL_INLINE sint16 SrvX_IpoCurve_U16_S16_AdsCalc(uint16 X, uint16 N, const uint16 *XDIST, const sint16 *VAL)
{
    (void)(*VAL);
    
    return (SrvX_IpoCurve_U16_S16(X,N,(XDIST),((const sint16*)(XDIST) + *(XDIST-1))));
}

LOCAL_INLINE uint16 SrvX_IpoCurve_S16_U16_AdsCalc(sint16 X, sint16 N, const sint16 *XDIST, const uint16 *VAL)
{
    (void)(*VAL);
    
    return (SrvX_IpoCurve_S16_U16(X,N,(XDIST),((const uint16*)(XDIST) + *(XDIST-1))));
}

LOCAL_INLINE sint16 SrvX_IpoCurve_S16_S16_AdsCalc(sint16 X, sint16 N, const sint16 *XDIST, const sint16 *VAL)
{
    (void)(*VAL);
    
    return (SrvX_IpoCurve_S16_S16(X,N,(XDIST),((XDIST) + *(XDIST-1))));
}

LOCAL_INLINE uint16 SrvX_IpoCurve_U16_U16_AdsCalc(uint16 X, uint16 N, const uint16 *XDIST, const uint16 *VAL)
{
    (void)(*VAL);
    
    return (SrvX_IpoCurve_U16_U16(X,N,(XDIST),((XDIST) + *(XDIST-1))));
}

LOCAL_INLINE uint8 SrvX_IpoCurve_U16_U8_AdsCalc(uint16 X, uint16 N, const uint16 *XDIST, const uint8 *VAL)
{
    (void)(*VAL);
    
    return (SrvX_IpoCurve_U16_U8(X,N,(XDIST),(const uint8*)((XDIST) + *(XDIST-1))));
}

LOCAL_INLINE sint8 SrvX_IpoCurve_S16_S8_AdsCalc(sint16 X, sint16 N, const sint16 *XDIST, const sint8 *VAL)
{
    (void)(*VAL);
    
    return (SrvX_IpoCurve_S16_S8(X,N,(XDIST),(const sint8*)((XDIST) + *(XDIST-1))));
}

LOCAL_INLINE uint8 SrvX_IpoCurve_S16_U8_AdsCalc(sint16 X, sint16 N, const sint16 *XDIST, const uint8 *VAL)
{
    (void)(*VAL);
    
    return (SrvX_IpoCurve_S16_U8(X,N,(XDIST),(const uint8*)((XDIST) + *(XDIST-1))));
}
	
LOCAL_INLINE sint8 SrvX_IpoCurve_U16_S8_AdsCalc(uint16 X, uint16 N, const uint16 *XDIST, const sint8 *VAL)
{
    (void)(*VAL);
    
    return (SrvX_IpoCurve_U16_S8(X,N,(XDIST),(const sint8*)((XDIST) + *(XDIST-1))));
}

LOCAL_INLINE sint8 SrvX_LkUpCurve_U8_S8_AdsCalc(uint8 X, uint8 N, const uint8 *XDIST, const sint8 *VAL)
{
    (void)(*VAL);
    
    return (SrvX_LkUpCurve_U8_S8(X,N,(XDIST),((const sint8*)(XDIST) + *(XDIST-1))));
}

LOCAL_INLINE uint8 SrvX_LkUpCurve_S8_U8_AdsCalc(sint8 X, sint8 N, const sint8 *XDIST, const uint8 *VAL)
{
    (void)(*VAL);
    
    return (SrvX_LkUpCurve_S8_U8(X,N,(XDIST),((const uint8*)(XDIST) + *(XDIST-1))));
}

LOCAL_INLINE sint8 SrvX_LkUpCurve_S8_S8_AdsCalc(sint8 X, sint8 N, const sint8 *XDIST, const sint8 *VAL)
{
    (void)(*VAL);
    
    return (SrvX_LkUpCurve_S8_S8(X,N,(XDIST),((XDIST) + *(XDIST-1))));
}

LOCAL_INLINE uint8 SrvX_LkUpCurve_U8_U8_AdsCalc(uint8 X, uint8 N, const uint8 *XDIST, const uint8 *VAL)
{
    (void)(*VAL);
    
    return (SrvX_LkUpCurve_U8_U8(X,N,(XDIST),((XDIST) + *(XDIST-1))));
}

LOCAL_INLINE sint16 SrvX_LkUpCurve_U16_S16_AdsCalc(uint16 X, uint16 N, const uint16 *XDIST, const sint16 *VAL)
{
    (void)(*VAL);
    
    return (SrvX_LkUpCurve_U16_S16(X,N,(XDIST),((const sint16*)(XDIST) + *(XDIST-1))));
}

LOCAL_INLINE uint16 SrvX_LkUpCurve_S16_U16_AdsCalc(sint16 X, sint16 N, const sint16 *XDIST, const uint16 *VAL)
{
    (void)(*VAL);
    
    return (SrvX_LkUpCurve_S16_U16(X,N,(XDIST),((const uint16*)(XDIST) + *(XDIST-1))));
}

LOCAL_INLINE sint16 SrvX_LkUpCurve_S16_S16_AdsCalc(sint16 X, sint16 N, const sint16 *XDIST, const sint16 *VAL)
{
    (void)(*VAL);
    
    return (SrvX_LkUpCurve_S16_S16(X,N,(XDIST),((XDIST) + *(XDIST-1))));
}

LOCAL_INLINE uint16 SrvX_LkUpCurve_U16_U16_AdsCalc(uint16 X, uint16 N, const uint16 *XDIST, const uint16 *VAL)
{
    (void)(*VAL);
    
    return (SrvX_LkUpCurve_U16_U16(X,N,(XDIST),((XDIST) + *(XDIST-1))));
}

LOCAL_INLINE sint8 SrvX_LkUpCurve_U16_S8_AdsCalc(uint16 X, uint16 N, const uint16 *XDIST, const sint8 *VAL)
{
    (void)(*VAL);
    
    return (SrvX_LkUpCurve_U16_S8(X,N,(XDIST),(const sint8*)((XDIST) + *(XDIST-1))));
}

LOCAL_INLINE uint8 SrvX_LkUpCurve_U16_U8_AdsCalc(uint16 X, uint16 N, const uint16 *XDIST, const uint8 *VAL)
{
    (void)(*VAL);
    
    return (SrvX_LkUpCurve_U16_U8(X,N,(XDIST),(const uint8*)((XDIST) + *(XDIST-1))));
}

LOCAL_INLINE sint8 SrvX_LkUpCurve_S16_S8_AdsCalc(sint16 X, sint16 N, const sint16 *XDIST, const sint8 *VAL)
{
    (void)(*VAL);
    
    return (SrvX_LkUpCurve_S16_S8(X,N,(XDIST),(const sint8*)((XDIST) + *(XDIST-1))));
}

LOCAL_INLINE uint8 SrvX_LkUpCurve_S16_U8_AdsCalc(sint16 X, sint16 N, const sint16 *XDIST, const uint8 *VAL)
{
    (void)(*VAL);
    
    return (SrvX_LkUpCurve_S16_U8(X,N,(XDIST),(const uint8*)((XDIST) + *(XDIST-1))));
}

/*
 ***********************************************************************************************************************
 *
 *  INTERPOLATION CURVES NO GAPS ARE CREATED - MIXED DATA TYPE INTERPOLATION FUNCTIONALITIES
 *
 ***********************************************************************************************************************
 */

LOCAL_INLINE uint16 SrvF_IpoCurve_R32_U16_AdsCalc(real32 X, uint32 N, const real32* XDIST, const uint16* VAL)
{
    (void)(*VAL);
    const uint32 *X_DIST = (const void*)XDIST;
    
    return (SrvF_IpoCurve_R32_U16(X,N,(XDIST),((const uint16*)(const void*)((XDIST) + *(X_DIST-1)))));
}

LOCAL_INLINE sint16 SrvF_IpoCurve_R32_S16_AdsCalc(real32 X, uint32 N, const real32* XDIST, const sint16* VAL)
{
    (void)(*VAL);
    const uint32 *X_DIST = (const void*)XDIST;
    
    return (SrvF_IpoCurve_R32_S16(X,N,(XDIST),((const sint16*)(const void*)((XDIST) + *(X_DIST-1)))));
}

LOCAL_INLINE uint8 SrvF_IpoCurve_R32_U8_AdsCalc(real32 X, uint32 N, const real32* XDIST, const uint8* VAL)
{
    (void)(*VAL);
    const uint32 *X_DIST = (const void*)XDIST;
    
    return (SrvF_IpoCurve_R32_U8(X,N,(XDIST),((const uint8*)(const void*)((XDIST) + *(X_DIST-1)))));
}

LOCAL_INLINE sint8 SrvF_IpoCurve_R32_S8_AdsCalc(real32 X, uint32 N, const real32* XDIST, const sint8* VAL)
{
    (void)(*VAL);
    const uint32 *X_DIST = (const void*)XDIST;
    
    return (SrvF_IpoCurve_R32_S8(X,N,(XDIST),((const sint8*)(const void*)((XDIST) + *(X_DIST-1)))));
}


/*
 ***********************************************************************************************************************
 *
 *  INTERPOLATION CURVES CREATION OF GAPS
 *
 ***********************************************************************************************************************
 */

LOCAL_INLINE uint16 SrvX_IpoCurve_U8_U16_AdsCalc(uint8 X, uint8 N, const uint8 *XDIST, const uint16 *VAL)
{
    (void)(*VAL);
    
    return (SrvX_IpoCurve_U8_U16(X,N,(XDIST),((const uint16*)(const void*)(XDIST-1)) + (((*(XDIST-1)) + 2) / 2)));
}

LOCAL_INLINE uint16 SrvX_LkUpCurve_U8_U16_AdsCalc(uint8 X, uint8 N, const uint8 *XDIST, const uint16 *VAL)
{
    (void)(*VAL);
    
    return (SrvX_LkUpCurve_U8_U16(X,N,(XDIST),((const uint16*)(const void*)(XDIST-1)) + (((*(XDIST-1)) + 2) / 2)));
}

LOCAL_INLINE sint16 SrvX_IpoCurve_U8_S16_AdsCalc(uint8 X, uint8 N, const uint8 *XDIST, const sint16 *VAL)
{
    (void)(*VAL);
    
    return (SrvX_IpoCurve_U8_S16(X,N,(XDIST),((const sint16*)(const void*)(XDIST-1)) + (((*(XDIST-1)) + 2) / 2)));
}

LOCAL_INLINE sint16 SrvX_LkUpCurve_U8_S16_AdsCalc(uint8 X, uint8 N, const uint8 *XDIST, const sint16 *VAL)
{
    (void)(*VAL);
    
    return (SrvX_LkUpCurve_U8_S16(X,N,(XDIST),((const sint16*)(const void*)(XDIST-1)) + (((*(XDIST-1)) + 2) / 2)));
}

LOCAL_INLINE uint16 SrvX_IpoCurve_S8_U16_AdsCalc(sint8 X, sint8 N, const sint8 *XDIST, const uint16 *VAL)
{
    (void)(*VAL);
    
    return (SrvX_IpoCurve_S8_U16(X,N,(XDIST),((const uint16*)(const void*)(XDIST-1))+ (((*(XDIST-1)) + 2) / 2)));
}

LOCAL_INLINE uint16 SrvX_LkUpCurve_S8_U16_AdsCalc(sint8 X, sint8 N, const sint8 *XDIST, const uint16 *VAL)
{
    (void)(*VAL);
    
    return (SrvX_LkUpCurve_S8_U16(X,N,(XDIST),((const uint16*)(const void*)(XDIST-1)) + (((*(XDIST-1)) + 2) / 2)));
}

LOCAL_INLINE sint16 SrvX_IpoCurve_S8_S16_AdsCalc(sint8 X, sint8 N, const sint8 *XDIST, const sint16 *VAL)
{
    (void)(*VAL);
    
    return (SrvX_IpoCurve_S8_S16(X,N,(XDIST),((const sint16*)(const void*)(XDIST-1)) + (((*(XDIST-1)) + 2) / 2)));
}

LOCAL_INLINE sint16 SrvX_LkUpCurve_S8_S16_AdsCalc(sint8 X, sint8 N, const sint8 *XDIST, const sint16 *VAL)
{
    (void)(*VAL);
    
    return (SrvX_LkUpCurve_S8_S16(X,N,(XDIST),((const sint16*)(const void*)(XDIST-1)) + (((*(XDIST-1)) + 2) / 2)));
}

  /*
 ***********************************************************************************************************************
 *
 *  INTERPOLATION CURVES - CREATION OF GAPS - 32-bit functionalities
 *
 ***********************************************************************************************************************
 */
LOCAL_INLINE sint32 SrvX_IpoCurve_S16_S32_AdsCalc(sint16 X, sint16 N, const sint16 *XDIST, const sint32 *VAL) 
{
    (void)(*VAL);
    
    return (SrvX_IpoCurve_S16_S32( X,N,(XDIST),(const sint32*)(const void*)((XDIST) + ((*(XDIST-1)) + (((*(XDIST-1)) & 1L) ^ 1L)))));
}
 
   /*
 ***********************************************************************************************************************
 *
 *  INTERPOLATION CURVES - CREATION OF GAPS - 32-bit Mixed data type functionalities
 *
 ***********************************************************************************************************************
 */
 

LOCAL_INLINE real32 SrvF_IpoCurve_S16_R32_AdsCalc(sint16 X, sint16 N, const sint16* XDIST, const real32* VAL)
{
    (void)(*VAL);
    
    return (SrvF_IpoCurve_S16_R32(X,N,(XDIST),(const real32*)(const void*)((XDIST) + ((*(XDIST-1)) + (((*(XDIST-1)) & 1L) ^ 1L)))));
}

LOCAL_INLINE real32 SrvF_IpoCurve_U16_R32_AdsCalc(uint16 X, uint16 N, const uint16* XDIST, const real32* VAL)
{
    (void)(*VAL);
    
    return (SrvF_IpoCurve_U16_R32(X,N,(XDIST),(const real32*)(const void*)((XDIST) + ((*(XDIST-1)) + (((*(XDIST-1)) & 1L) ^ 1L)))));
}

LOCAL_INLINE real32 SrvF_IpoCurve_S8_R32_AdsCalc(sint8 X, sint8 N, const sint8* XDIST, const real32* VAL)
{
    (void)(*VAL);
    
    return (SrvF_IpoCurve_S8_R32(X,N,(XDIST),(const real32*)(const void*)((XDIST-1) + (((*(XDIST-1)) + 4L) & (~3L)))));
}

LOCAL_INLINE real32 SrvF_IpoCurve_U8_R32_AdsCalc(uint8 X, uint8 N, const uint8* XDIST, const real32* VAL)
{
    (void)(*VAL);
    
    return (SrvF_IpoCurve_U8_R32(X,N,(XDIST),(const real32*)(const void*)((XDIST-1) + (((*(XDIST-1)) + 4L) & (~3L)))));
}
/*
 ***********************************************************************************************************************
 *
 *  INTERPOLATION MAPS - NO GAPS ARE CREATED
 *
 ***********************************************************************************************************************
 */

LOCAL_INLINE uint8 SrvX_IpoMap_U8U8_U8_AdsCalc(uint8 X, uint8 Y, uint8 Nx, uint8 Ny, 
												const uint8 *XDIST, const uint8 *YDIST, const uint8 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);    
    
    return (SrvX_IpoMap_U8U8_U8(X,Y,Nx,Ny,(XDIST),((XDIST) + *(XDIST-2)),((XDIST) + (*(XDIST-2) + *(XDIST-1)))));
}

LOCAL_INLINE sint8 SrvX_IpoMap_U8U8_S8_AdsCalc(uint8 X, uint8 Y, uint8 Nx, uint8 Ny, 
												const uint8 *XDIST, const uint8 *YDIST, const sint8 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);    
    
    return (SrvX_IpoMap_U8U8_S8(X,Y,Nx,Ny,(XDIST),((XDIST) + *(XDIST-2)),(const sint8*)((XDIST) + (*(XDIST-2) + *(XDIST-1)))));
}

LOCAL_INLINE uint8 SrvX_IpoMap_U8S8_U8_AdsCalc(uint8 X, sint8 Y, uint8 Nx, uint8 Ny, 
												const uint8 *XDIST, const sint8 *YDIST, const uint8 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);    
    
    return (SrvX_IpoMap_U8S8_U8(X,Y,Nx,Ny,(XDIST),(const sint8*)((XDIST) + *(XDIST-2)),((XDIST) + (*(XDIST-2) + *(XDIST-1)))));
}

LOCAL_INLINE sint8 SrvX_IpoMap_U8S8_S8_AdsCalc(uint8 X, sint8 Y, uint8 Nx, uint8 Ny, 
												const uint8 *XDIST, const sint8 *YDIST, const sint8 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);    
    
    return (SrvX_IpoMap_U8S8_S8(X,Y,Nx,Ny,(XDIST),(const sint8*)((XDIST) + *(XDIST-2)),(const sint8*)((XDIST) + (*(XDIST-2) + *(XDIST-1)))));
}

LOCAL_INLINE sint8 SrvX_IpoMap_S8S8_S8_AdsCalc(sint8 X, sint8 Y, sint8 Nx, sint8 Ny, 
												const sint8 *XDIST, const sint8 *YDIST, const sint8 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);    
    
    return (SrvX_IpoMap_S8S8_S8(X,Y,Nx,Ny,(XDIST),((XDIST) + *(XDIST-2)),((XDIST) + (*(XDIST-2) + *(XDIST-1)))));
}

LOCAL_INLINE uint8 SrvX_IpoMap_S8S8_U8_AdsCalc(sint8 X, sint8 Y, sint8 Nx, sint8 Ny, 
												const sint8 *XDIST, const sint8 *YDIST, const uint8 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);    
    
    return (SrvX_IpoMap_S8S8_U8(X,Y,Nx,Ny,(XDIST),((XDIST) + *(XDIST-2)),(const uint8*)((XDIST) + (*(XDIST-2) + *(XDIST-1)))));
}


LOCAL_INLINE uint16 SrvX_IpoMap_U16U16_U16_AdsCalc(uint16 X, uint16 Y, uint16 Nx, uint16 Ny, 
													const uint16 *XDIST, const uint16 *YDIST, const uint16 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);    
    
    return (SrvX_IpoMap_U16U16_U16(X,Y,Nx,Ny,(XDIST),((XDIST) + *(XDIST-2)),((XDIST) + (*(XDIST-2) + *(XDIST-1)))));
}

LOCAL_INLINE sint16 SrvX_IpoMap_U16U16_S16_AdsCalc(uint16 X, uint16 Y, uint16 Nx, uint16 Ny, 
													const uint16 *XDIST, const uint16 *YDIST, const sint16 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);    
    
    return (SrvX_IpoMap_U16U16_S16(X,Y,Nx,Ny,(XDIST),((XDIST) + *(XDIST-2)),(const sint16*)((XDIST) + (*(XDIST-2) + *(XDIST-1)))));
}

LOCAL_INLINE uint16 SrvX_IpoMap_U16S16_U16_AdsCalc(uint16 X, sint16 Y, uint16 Nx, uint16 Ny, const uint16 *XDIST, const sint16 *YDIST, const uint16 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);    
    
    return (SrvX_IpoMap_U16S16_U16(X,Y,Nx,Ny,(XDIST),(const sint16*)((XDIST) + *(XDIST-2)),((XDIST) + (*(XDIST-2) + *(XDIST-1)))));
}

LOCAL_INLINE sint16 SrvX_IpoMap_U16S16_S16_AdsCalc(uint16 X, sint16 Y, uint16 Nx, uint16 Ny, const uint16 *XDIST, const sint16 *YDIST, const sint16 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);    
    
    return (SrvX_IpoMap_U16S16_S16(X,Y,Nx,Ny,(XDIST),(const sint16*)((XDIST) + *(XDIST-2)),(const sint16*)((XDIST) + (*(XDIST-2) + *(XDIST-1)))));
}

LOCAL_INLINE sint16 SrvX_IpoMap_S16S16_S16_AdsCalc(sint16 X, sint16 Y, sint16 Nx, sint16 Ny,const sint16 *XDIST, const sint16 *YDIST, const sint16 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);    
    
    return (SrvX_IpoMap_S16S16_S16(X,Y,Nx,Ny,(XDIST),((XDIST) + *(XDIST-2)),((XDIST) + (*(XDIST-2) + *(XDIST-1)))));
}

LOCAL_INLINE uint16 SrvX_IpoMap_S16S16_U16_AdsCalc(sint16 X, sint16 Y, sint16 Nx, sint16 Ny, const sint16 *XDIST, const sint16 *YDIST, const uint16 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);    
    
    return (SrvX_IpoMap_S16S16_U16(X,Y,Nx,Ny,(XDIST),((XDIST) + *(XDIST-2)),(const uint16*)((XDIST) + (*(XDIST-2) + *(XDIST-1)))));
}



LOCAL_INLINE uint8 SrvX_IpoMap_U16U16_U8_AdsCalc(uint16 X, uint16 Y, uint16 Nx, uint16 Ny, const uint16 *XDIST, const uint16 *YDIST, const uint8 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);    
    
    return (SrvX_IpoMap_U16U16_U8(X,Y,Nx,Ny,(XDIST),((XDIST) + *(XDIST-2)),(const uint8*)((XDIST) + (*(XDIST-2) + *(XDIST-1)))));
}

LOCAL_INLINE sint8 SrvX_IpoMap_U16U16_S8_AdsCalc(uint16 X, uint16 Y, uint16 Nx, uint16 Ny, const uint16 *XDIST, const uint16 *YDIST, const sint8 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);    
    
    return (SrvX_IpoMap_U16U16_S8(X,Y,Nx,Ny,(XDIST),((XDIST) + *(XDIST-2)),(const sint8*)((XDIST) + (*(XDIST-2) + *(XDIST-1)))));
}

LOCAL_INLINE uint8 SrvX_IpoMap_U16S16_U8_AdsCalc(uint16 X, sint16 Y, uint16 Nx, uint16 Ny, const uint16 *XDIST, const sint16 *YDIST, const uint8 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);    
    
    return (SrvX_IpoMap_U16S16_U8(X,Y,Nx,Ny,(XDIST),(const sint16*)((XDIST) + *(XDIST-2)),(const uint8*)((XDIST) + (*(XDIST-2) + *(XDIST-1)))));
}

LOCAL_INLINE sint8 SrvX_IpoMap_U16S16_S8_AdsCalc(uint16 X, sint16 Y, uint16 Nx, uint16 Ny, const uint16 *XDIST, const sint16 *YDIST, const sint8 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);    
    
    return (SrvX_IpoMap_U16S16_S8(X,Y,Nx,Ny,(XDIST),(const sint16*)((XDIST) + *(XDIST-2)),(const sint8*)((XDIST) + (*(XDIST-2) + *(XDIST-1)))));
}

LOCAL_INLINE sint8 SrvX_IpoMap_S16S16_S8_AdsCalc(sint16 X, sint16 Y, sint16 Nx, sint16 Ny, const sint16 *XDIST, const sint16 *YDIST, const sint8 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);    
    
    return (SrvX_IpoMap_S16S16_S8(X,Y,Nx,Ny,(XDIST),((XDIST) + *(XDIST-2)),(const sint8*)((XDIST) + (*(XDIST-2) + *(XDIST-1)))));
}

LOCAL_INLINE uint8 SrvX_IpoMap_S16S16_U8_AdsCalc(sint16 X, sint16 Y, sint16 Nx, sint16 Ny, const sint16 *XDIST, const sint16 *YDIST, const uint8 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);    
    
    return (SrvX_IpoMap_S16S16_U8(X,Y,Nx,Ny,(XDIST),((XDIST) + *(XDIST-2)),(const uint8*)((XDIST) + (*(XDIST-2) + *(XDIST-1)))));
}



LOCAL_INLINE uint8 SrvX_IpoMap_U16U8_U8_AdsCalc(uint16 X, uint8 Y, uint16 Nx, uint16 Ny, const uint16 *XDIST, const uint8 *YDIST, const uint8 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);    
    
    return (SrvX_IpoMap_U16U8_U8(X,Y,Nx,Ny,(XDIST),(const uint8*)((XDIST) + *(XDIST-2)),((const uint8*)((XDIST)+( *(XDIST-2))) + *(XDIST-1))));
}

LOCAL_INLINE sint8 SrvX_IpoMap_U16U8_S8_AdsCalc(uint16 X, uint8 Y, uint16 Nx, uint16 Ny, const uint16 *XDIST, const uint8 *YDIST, const sint8 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);    
    
    return (SrvX_IpoMap_U16U8_S8(X,Y,Nx,Ny,(XDIST),(const uint8*)((XDIST) + *(XDIST-2)),((const sint8*)((XDIST)+( *(XDIST-2))) + *(XDIST-1))));
}

LOCAL_INLINE uint8 SrvX_IpoMap_U16S8_U8_AdsCalc(uint16 X, sint8 Y, uint16 Nx, uint16 Ny, const uint16 *XDIST, const sint8 *YDIST, const uint8 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);    
    
    return (SrvX_IpoMap_U16S8_U8(X,Y,Nx,Ny,(XDIST),(const sint8*)((XDIST) + *(XDIST-2)),((const uint8*)((XDIST)+( *(XDIST-2))) + *(XDIST-1))));
}

LOCAL_INLINE sint8 SrvX_IpoMap_U16S8_S8_AdsCalc(uint16 X, sint8 Y, uint16 Nx, uint16 Ny, const uint16 *XDIST, const sint8 *YDIST, const sint8 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);    
    
    return (SrvX_IpoMap_U16S8_S8(X,Y,Nx,Ny,(XDIST),(const sint8*)((XDIST) + *(XDIST-2)),((const sint8*)((XDIST)+( *(XDIST-2))) + *(XDIST-1))));
}

LOCAL_INLINE uint8 SrvX_IpoMap_S16U8_U8_AdsCalc(sint16 X, uint8 Y, sint16 Nx, sint16 Ny, const sint16 *XDIST, const uint8 *YDIST, const uint8 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);    
    
    return (SrvX_IpoMap_S16U8_U8(X,Y,Nx,Ny,(XDIST),(const uint8*)((XDIST) + *(XDIST-2)),((const uint8*)((XDIST)+( *(XDIST-2))) + *(XDIST-1))));
}

LOCAL_INLINE sint8 SrvX_IpoMap_S16U8_S8_AdsCalc(sint16 X, uint8 Y, sint16 Nx, sint16 Ny, const sint16 *XDIST, const uint8 *YDIST, const sint8 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);    
    
    return (SrvX_IpoMap_S16U8_S8(X,Y,Nx,Ny,(XDIST),(const uint8*)((XDIST) + *(XDIST-2)),((const sint8*)((XDIST)+( *(XDIST-2))) + *(XDIST-1))));
}

LOCAL_INLINE uint8 SrvX_IpoMap_S16S8_U8_AdsCalc(sint16 X, sint8 Y, sint16 Nx, sint16 Ny, const sint16 *XDIST, const sint8 *YDIST, const uint8 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);    
    
    return (SrvX_IpoMap_S16S8_U8(X,Y,Nx,Ny,(XDIST),(const sint8*)((XDIST) + *(XDIST-2)),((const uint8*)((XDIST)+( *(XDIST-2))) + *(XDIST-1))));
}

LOCAL_INLINE sint8 SrvX_IpoMap_S16S8_S8_AdsCalc(sint16 X, sint8 Y, sint16 Nx, sint16 Ny, const sint16 *XDIST, const sint8 *YDIST, const sint8 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);    
    
    return (SrvX_IpoMap_S16S8_S8(X,Y,Nx,Ny,(XDIST),(const sint8*)((XDIST) + *(XDIST-2)),((const sint8*)((XDIST)+( *(XDIST-2))) + *(XDIST-1))));
}

/*
 ***********************************************************************************************************************
 *
 *  INTERPOLATION MAPS - NO GAPS ARE CREATED ---- SWAPPED FUNTIONALITIES
 *
 ***********************************************************************************************************************
 */
LOCAL_INLINE uint8 SrvX_IpoMap_S8U8_U8_AdsCalc(sint8 X, uint8 Y, sint8 Nx, sint8 Ny, const sint8 *XDIST, const uint8 *YDIST, const uint8 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);	
	
	return (SrvX_IpoMap_U8S8_U8(Y,X,(uint8)Ny,(uint8)Nx,(((const uint8*)(XDIST)) + *(XDIST-2) ),(XDIST),(((const uint8*)(XDIST)) + *(XDIST-2) + *(XDIST-1) )));
}

LOCAL_INLINE sint8 SrvX_IpoMap_S8U8_S8_AdsCalc(sint8 X, uint8 Y, sint8 Nx, sint8 Ny, const sint8 *XDIST, const uint8 *YDIST, const sint8 *VAL)
{
	(void)(*YDIST);
    (void)(*VAL);	
	
	return (SrvX_IpoMap_U8S8_S8(Y,X,(uint8)Ny,(uint8)Nx,(((const uint8*)(XDIST)) + *(XDIST-2)),(XDIST),((XDIST) + *(XDIST-2) + *(XDIST-1))));
}


LOCAL_INLINE uint16 SrvX_IpoMap_S16U16_U16_AdsCalc(sint16 X, uint16 Y, sint16 Nx, sint16 Ny, const sint16 *XDIST, const uint16 *YDIST, const uint16 *VAL)
{
	(void)(*YDIST);
    (void)(*VAL);	
	return (SrvX_IpoMap_U16S16_U16(Y,X,(uint16)Ny,(uint16)Nx,(((const uint16*)(XDIST)) + *(XDIST-2) ),(XDIST),(((const uint16*)(XDIST)) + *(XDIST-2) + *(XDIST-1) )));
}

LOCAL_INLINE sint16 SrvX_IpoMap_S16U16_S16_AdsCalc(sint16 X, uint16 Y, sint16 Nx, sint16 Ny, const sint16 *XDIST, const uint16 *YDIST, const sint16 *VAL)
{
	(void)(*YDIST);
    (void)(*VAL);	
	return (SrvX_IpoMap_U16S16_S16(Y,X,(uint16)Ny,(uint16)Nx,(((const uint16*)(XDIST)) + *(XDIST-2)),(XDIST),((XDIST) +*(XDIST-2) +*(XDIST-1))));
}


LOCAL_INLINE uint8 SrvX_IpoMap_S16U16_U8_AdsCalc(sint16 X, uint16 Y, sint16 Nx, sint16 Ny, const sint16 *XDIST, const uint16 *YDIST, const uint8 *VAL)
{
	(void)(*YDIST);
    (void)(*VAL);	
	return (SrvX_IpoMap_U16S16_U8(Y,X,(uint16)Ny,(uint16)Nx,(((const uint16*)(XDIST)) + *(XDIST-2) ),(XDIST),((const uint8*)((XDIST) + *(XDIST-2) + *(XDIST-1)))));
}

LOCAL_INLINE sint8 SrvX_IpoMap_S16U16_S8_AdsCalc(sint16 X, uint16 Y, sint16 Nx, sint16 Ny, const sint16 *XDIST, const uint16 *YDIST, const sint8 *VAL)
{
	(void)(*YDIST);
    (void)(*VAL);	
	return (SrvX_IpoMap_U16S16_S8(Y,X,(uint16)Ny,(uint16)Nx,(((const uint16*)(XDIST)) + *(XDIST-2)),(XDIST),((const sint8*)((XDIST) + *(XDIST-2) + *(XDIST-1)))));
}

LOCAL_INLINE sint16 SrvX_IpoMap_S16U16S8_S16_AdsCalc(sint16 X, uint16 Y, sint16 Nx, sint16 Ny, const sint16 *XDIST, const uint16 *YDIST, const sint8 *VAL)
{
	(void)(*YDIST);
    (void)(*VAL);	
	return (SrvX_IpoMap_U16S16S8_S16(Y,X,(uint16)Ny,(uint16)Nx,(((const uint16*)(XDIST)) + *(XDIST-2)),(XDIST),((const sint8*)((XDIST) + *(XDIST-2) + *(XDIST-1)))));
}
/*
 ***********************************************************************************************************************
 *
 *  INTERPOLATION MAPS - CREATION OF GAPS
 *
 ***********************************************************************************************************************
 */
LOCAL_INLINE uint16 SrvX_IpoMap_U16U8_U16_AdsCalc(uint16 X, uint8 Y, uint16 Nx, uint16 Ny, const uint16 *XDIST, const uint8 *YDIST, const uint16 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);    
    
    return (SrvX_IpoMap_U16U8_U16( X,Y,Nx,Ny,(XDIST),(const uint8*)((XDIST-2)+ ((*(XDIST-2)) +( 2))),((const uint16*)(XDIST-2) + (((*(XDIST-2)) + (((*(XDIST-1)) + 5)/2))))));
}

LOCAL_INLINE sint16 SrvX_IpoMap_U16U8_S16_AdsCalc(uint16 X, uint8 Y, uint16 Nx, uint16 Ny, const uint16 *XDIST, const uint8 *YDIST, const sint16 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);    
    
    return (SrvX_IpoMap_U16U8_S16( X,Y,Nx,Ny,(XDIST),(const uint8*)((XDIST-2)+ ((*(XDIST-2)) +( 2))),((const sint16*)(XDIST-2) + (((*(XDIST-2)) + (((*(XDIST-1)) + 5)/2))))));
}

LOCAL_INLINE uint16 SrvX_IpoMap_U16S8_U16_AdsCalc(uint16 X, sint8 Y, uint16 Nx, uint16 Ny, const uint16 *XDIST, const sint8 *YDIST, const uint16 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);    
    
    return (SrvX_IpoMap_U16S8_U16( X,Y,Nx,Ny,(XDIST),(const sint8*)((XDIST-2)+ ((*(XDIST-2)) +( 2))),((const uint16*)(XDIST-2) + (((*(XDIST-2)) + (((*(XDIST-1)) + 5)/2))))));
}

LOCAL_INLINE sint16 SrvX_IpoMap_U16S8_S16_AdsCalc(uint16 X, sint8 Y, uint16 Nx, uint16 Ny, const uint16 *XDIST, const sint8 *YDIST, const sint16 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);    
    
    return (SrvX_IpoMap_U16S8_S16( X,Y,Nx,Ny,(XDIST),(const sint8*)((XDIST-2)+ ((*(XDIST-2)) +( 2))),((const sint16*)(XDIST-2) + (((*(XDIST-2)) + (((*(XDIST-1)) + 5)/2))))));
}

LOCAL_INLINE uint16 SrvX_IpoMap_S16S8_U16_AdsCalc(sint16 X, sint8 Y, sint16 Nx, sint16 Ny, const sint16 *XDIST, const sint8 *YDIST, const uint16 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);    
    
    return (SrvX_IpoMap_S16S8_U16( X,Y,Nx,Ny,(XDIST),(const sint8*)((XDIST-2)+ ((*(XDIST-2)) +( 2))),((const uint16*)(XDIST-2) + (((*(XDIST-2)) + (((*(XDIST-1)) + 5)/2))))));
}

LOCAL_INLINE sint16 SrvX_IpoMap_S16S8_S16_AdsCalc(sint16 X, sint8 Y, sint16 Nx, sint16 Ny, const sint16 *XDIST, const sint8 *YDIST, const sint16 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);    
    
    return (SrvX_IpoMap_S16S8_S16( X,Y,Nx,Ny,(XDIST),(const sint8*)((XDIST-2)+ ((*(XDIST-2)) +( 2))),((const sint16*)(XDIST-2) + (((*(XDIST-2)) + (((*(XDIST-1)) + 5)/2))))));
}

LOCAL_INLINE uint16 SrvX_IpoMap_S16U8_U16_AdsCalc(sint16 X, uint8 Y, sint16 Nx, sint16 Ny, const sint16 *XDIST, const uint8 *YDIST, const uint16 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);    
    
    return (SrvX_IpoMap_S16U8_U16( X,Y,Nx,Ny,(XDIST),(const uint8*)((XDIST-2)+ ((*(XDIST-2)) +( 2))),((const uint16*)(XDIST-2) + (((*(XDIST-2)) + (((*(XDIST-1)) + 5)/2))))));
}

LOCAL_INLINE sint16 SrvX_IpoMap_S16U8_S16_AdsCalc(sint16 X, uint8 Y, sint16 Nx, sint16 Ny, const sint16 *XDIST, const uint8 *YDIST, const sint16 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);    
    
    return (SrvX_IpoMap_S16U8_S16( X,Y,Nx,Ny,(XDIST),(const uint8*)((XDIST-2)+ ((*(XDIST-2)) +( 2))),((const sint16*)(XDIST-2) + (((*(XDIST-2)) + (((*(XDIST-1)) + 5)/2))))));
}


LOCAL_INLINE uint16 SrvX_IpoMap_S8S8_U16_AdsCalc(sint8 X, sint8 Y, sint8 Nx, sint8 Ny, const sint8 *XDIST, const sint8 *YDIST, const uint16 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);    
    
    return (SrvX_IpoMap_S8S8_U16(X,Y,Nx,Ny,(XDIST),((XDIST-2)+((*(XDIST-2)) + 2)),((const uint16*)(const void*)(XDIST-2) + (((*(XDIST-2)) + (*(XDIST-1)) +3)/2))));
}

LOCAL_INLINE sint16 SrvX_IpoMap_S8S8_S16_AdsCalc(sint8 X, sint8 Y, sint8 Nx, sint8 Ny, const sint8 *XDIST, const sint8 *YDIST, const sint16 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);    
    
    return (SrvX_IpoMap_S8S8_S16(X,Y,Nx,Ny,(XDIST),((XDIST-2)+((*(XDIST-2)) + 2)),((const sint16*)(const void*)(XDIST-2) + (((*(XDIST-2)) + (*(XDIST-1)) +3)/2))));
}

LOCAL_INLINE uint16 SrvX_IpoMap_U8S8_U16_AdsCalc(uint8 X, sint8 Y, uint8 Nx, uint8 Ny, const uint8 *XDIST, const sint8 *YDIST, const uint16 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);    
    
    return (SrvX_IpoMap_U8S8_U16(X,Y,Nx,Ny,(XDIST),((const sint8*)((XDIST-2)+((*(XDIST-2)) + 2))),((const uint16*)(const void*)(XDIST-2) + (((*(XDIST-2)) + (*(XDIST-1)) +3)/2))));
}

LOCAL_INLINE sint16 SrvX_IpoMap_U8S8_S16_AdsCalc(uint8 X, sint8 Y, uint8 Nx, uint8 Ny, const uint8 *XDIST, const sint8 *YDIST, const sint16 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);    
    
    return (SrvX_IpoMap_U8S8_S16(X,Y,Nx,Ny,(XDIST),((const sint8*)((XDIST-2)+((*(XDIST-2)) + 2))),((const sint16*)(const void*)(XDIST-2) + (((*(XDIST-2)) + (*(XDIST-1)) +3)/2))));
}

LOCAL_INLINE uint16 SrvX_IpoMap_U8U8_U16_AdsCalc(uint8 X, uint8 Y, uint8 Nx, uint8 Ny, const uint8 *XDIST, const uint8 *YDIST, const uint16 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);    
    
    return (SrvX_IpoMap_U8U8_U16(X,Y,Nx,Ny,(XDIST),((XDIST-2)+((*(XDIST-2)) + 2)),((const uint16*)(const void*)(XDIST-2) + (((*(XDIST-2)) + (*(XDIST-1)) +3)/2))));
}

LOCAL_INLINE sint16 SrvX_IpoMap_U8U8_S16_AdsCalc(uint8 X, uint8 Y, uint8 Nx, uint8 Ny, const uint8 *XDIST, const uint8 *YDIST, const sint16 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);    
    
    return (SrvX_IpoMap_U8U8_S16(X,Y,Nx,Ny,(XDIST),((XDIST-2)+((*(XDIST-2)) + 2)),((const sint16*)(const void*)(XDIST-2) + (((*(XDIST-2)) + (*(XDIST-1)) +3)/2))));
}


/*
 ***********************************************************************************************************************
 *
 *  INTERPOLATION MAPS - CREATION OF GAPS - SWAPPED FUNTIONALITIES
 *
 ***********************************************************************************************************************
 */

LOCAL_INLINE uint16 SrvX_IpoMap_S8U8_U16_AdsCalc(sint8 X, uint8 Y, sint8 Nx, sint8 Ny, const sint8 *XDIST, const uint8 *YDIST, const uint16 *VAL)
{
	(void)(*YDIST);
    (void)(*VAL);	
	return (SrvX_IpoMap_U8S8_U16(Y,X,(uint8)Ny,(uint8)Nx,((const uint8*)((XDIST-2)+((*(XDIST-2)) + 2))),(XDIST),((const uint16*)(const void*)(XDIST-2) + (((*(XDIST-2)) + (*(XDIST-1)) +3)/2))));
}

LOCAL_INLINE sint16 SrvX_IpoMap_S8U8_S16_AdsCalc(sint8 X, uint8 Y, sint8 Nx, sint8 Ny, const sint8 *XDIST, const uint8 *YDIST, const sint16 *VAL)
{
	(void)(*YDIST);
    (void)(*VAL);	
	return (SrvX_IpoMap_U8S8_S16(Y,X,(uint8)Ny,(uint8)Nx,((const uint8*)((XDIST-2)+((*(XDIST-2)) + 2))),(XDIST),((const sint16*)(const void*)(XDIST-2) + (((*(XDIST-2)) + (*(XDIST-1)) +3)/2))));
}

LOCAL_INLINE uint16 SrvX_IpoMap_U8U16_U16_AdsCalc(uint8 X, uint16 Y, uint8 Nx, uint8 Ny, const uint8 *XDIST, const uint16 *YDIST, const uint16 *VAL)
{
	(void)(*YDIST);
    (void)(*VAL);	
	return (SrvX_IpoMap_U16U8_U16(Y,X,(uint16)Ny,(uint16)Nx,(((const uint16*)(const void*)(XDIST-2))+(((*(XDIST-2)) + 3) /2)),(XDIST),((const uint16*)(const void*)(XDIST-2) + (((*(XDIST-2)) + (2*(*(XDIST-1))) + 2 + ((*(XDIST-2)) &( 0x01)))/2))));
}

LOCAL_INLINE sint16 SrvX_IpoMap_U8U16_S16_AdsCalc(uint8 X, uint16 Y, uint8 Nx, uint8 Ny, const uint8 *XDIST, const uint16 *YDIST, const sint16 *VAL)
{
	(void)(*YDIST);
    (void)(*VAL);	
	return (SrvX_IpoMap_U16U8_S16(Y,X,(uint16)Ny,(uint16)Nx,(((const uint16*)(const void*)(XDIST-2))+(((*(XDIST-2)) + 3) /2)),(XDIST),((const sint16*)(const void*)(XDIST-2) + (((*(XDIST-2)) + (2*(*(XDIST-1))) + 2 + ((*(XDIST-2)) &( 0x01)))/2))));
}

LOCAL_INLINE uint16 SrvX_IpoMap_S8U16_U16_AdsCalc(sint8 X, uint16 Y, sint8 Nx, sint8 Ny, const sint8 *XDIST, const uint16 *YDIST, const uint16 *VAL)
{
	(void)(*YDIST);
    (void)(*VAL);	
	return (SrvX_IpoMap_U16S8_U16(Y,X,(uint16)Ny,(uint16)Nx,(((const uint16*)(const void*)(XDIST-2))+(((*(XDIST-2)) + 3) /2)),(XDIST),((const uint16*)(const void*)(XDIST-2) + (((*(XDIST-2)) + (2*(*(XDIST-1))) + 2 + ((*(XDIST-2)) &( 0x01)))/2))));
}

LOCAL_INLINE sint16 SrvX_IpoMap_S8U16_S16_AdsCalc(sint8 X, uint16 Y, sint8 Nx, sint8 Ny, const sint8 *XDIST, const uint16 *YDIST, const sint16 *VAL)
{
	(void)(*YDIST);
    (void)(*VAL);	
	return (SrvX_IpoMap_U16S8_S16(Y,X,(uint16)Ny,(uint16)Nx,(((const uint16*)(const void*)(XDIST-2))+(((*(XDIST-2)) + 3) /2)),(XDIST),((const sint16*)(const void*)(XDIST-2) + (((*(XDIST-2)) + (2*(*(XDIST-1))) + 2 + ((*(XDIST-2)) &( 0x01)))/2))));
}

LOCAL_INLINE uint16 SrvX_IpoMap_U8S16_U16_AdsCalc(uint8 X, sint16 Y, uint8 Nx, uint8 Ny, const uint8 *XDIST, const sint16 *YDIST, const uint16 *VAL)
{
	(void)(*YDIST);
    (void)(*VAL);	
	return (SrvX_IpoMap_S16U8_U16(Y,X,(sint16)Ny,(sint16)Nx,(((const sint16*)(const void*)(XDIST-2))+(((*(XDIST-2)) + 3) /2)),(XDIST),((const uint16*)(const void*)(XDIST-2) + (((*(XDIST-2)) + (2*(*(XDIST-1))) + 2 + ((*(XDIST-2)) &( 0x01)))/2))));
}

LOCAL_INLINE sint16 SrvX_IpoMap_U8S16_S16_AdsCalc(uint8 X, sint16 Y, uint8 Nx, uint8 Ny, const uint8 *XDIST, const sint16 *YDIST, const sint16 *VAL)
{
	(void)(*YDIST);
    (void)(*VAL);	
	return (SrvX_IpoMap_S16U8_S16(Y,X,(sint16)Ny,(sint16)Nx,(((const sint16*)(const void*)(XDIST-2))+(((*(XDIST-2)) + 3) /2)),(XDIST),((const sint16*)(const void*)(XDIST-2) + (((*(XDIST-2)) + (2*(*(XDIST-1))) + 2 + ((*(XDIST-2)) &( 0x01)))/2))));
}

LOCAL_INLINE uint16 SrvX_IpoMap_S8S16_U16_AdsCalc(sint8 X, sint16 Y, sint8 Nx, sint8 Ny, const sint8 *XDIST, const sint16 *YDIST, const uint16 *VAL)
{
	(void)(*YDIST);
    (void)(*VAL);	
	return (SrvX_IpoMap_S16S8_U16(Y,X,(sint16)Ny,(sint16)Nx,(((const sint16*)(const void*)(XDIST-2))+(((*(XDIST-2)) + 3) /2)),(XDIST),((const uint16*)(const void*)(XDIST-2) + (((*(XDIST-2)) + (2*(*(XDIST-1))) + 2 + ((*(XDIST-2)) &( 0x01)))/2))));
}

LOCAL_INLINE sint16 SrvX_IpoMap_S8S16_S16_AdsCalc(sint8 X, sint16 Y, sint8 Nx, sint8 Ny, const sint8 *XDIST, const sint16 *YDIST, const sint16 *VAL)
{
	(void)(*YDIST);
    (void)(*VAL);	
	return (SrvX_IpoMap_S16S8_S16(Y,X,(sint16)Ny,(sint16)Nx,(((const sint16*)(const void*)(XDIST-2))+(((*(XDIST-2)) + 3) /2)),(XDIST),((const sint16*)(const void*)(XDIST-2) + (((*(XDIST-2)) + (2*(*(XDIST-1))) + 2 + ((*(XDIST-2)) &( 0x01)))/2))));
}

LOCAL_INLINE uint8 SrvX_IpoMap_U8U16_U8_AdsCalc(uint8 X, uint16 Y, uint8 Nx, uint8 Ny, const uint8 *XDIST, const uint16 *YDIST, const uint8 *VAL)
{
	(void)(*YDIST);
    (void)(*VAL);	
	return (SrvX_IpoMap_U16U8_U8(Y,X,(uint16)Ny,(uint16)Nx,(((const uint16*)(const void*)(XDIST-2))+(((*(XDIST-2)) + 3) /2)),(XDIST),((const uint8*)(XDIST-2) + (((*(XDIST-2)) + (2*(*(XDIST-1))) + 2 + ((*(XDIST-2)) &( 0x01)))))));
}

LOCAL_INLINE sint8 SrvX_IpoMap_U8U16_S8_AdsCalc(uint8 X, uint16 Y, uint8 Nx, uint8 Ny, const uint8 *XDIST, const uint16 *YDIST, const sint8 *VAL)
{
	(void)(*YDIST);
    (void)(*VAL);	
	return (SrvX_IpoMap_U16U8_S8(Y,X,(uint16)Ny,(uint16)Nx,(((const uint16*)(const void*)(XDIST-2))+(((*(XDIST-2)) + 3) /2)),(XDIST),((const sint8*)(XDIST-2) + (((*(XDIST-2)) + (2*(*(XDIST-1))) + 2 + ((*(XDIST-2)) &( 0x01)))))));
}

LOCAL_INLINE uint8 SrvX_IpoMap_S8U16_U8_AdsCalc(sint8 X, uint16 Y, sint8 Nx, sint8 Ny, const sint8 *XDIST, const uint16 *YDIST, const uint8 *VAL)
{
	(void)(*YDIST);
    (void)(*VAL);	
	return (SrvX_IpoMap_U16S8_U8(Y,X,(uint16)Ny,(uint16)Nx,(((const uint16*)(const void*)(XDIST-2))+(((*(XDIST-2)) + 3) /2)),(XDIST),((const uint8*)(XDIST-2) + (((*(XDIST-2)) + (2*(*(XDIST-1))) + 2 + ((*(XDIST-2)) &( 0x01)))))));
}

LOCAL_INLINE sint8 SrvX_IpoMap_S8U16_S8_AdsCalc(sint8 X, uint16 Y, sint8 Nx, sint8 Ny, const sint8 *XDIST, const uint16 *YDIST, const sint8 *VAL)
{
	(void)(*YDIST);
    (void)(*VAL);	
	return (SrvX_IpoMap_U16S8_S8(Y,X,(uint16)Ny,(uint16)Nx,(((const uint16*)(const void*)(XDIST-2))+(((*(XDIST-2)) + 3) /2)),(XDIST),((const sint8*)(XDIST-2) + (((*(XDIST-2)) + (2*(*(XDIST-1))) + 2 + ((*(XDIST-2)) &( 0x01)))))));
}

LOCAL_INLINE uint8 SrvX_IpoMap_U8S16_U8_AdsCalc(uint8 X, sint16 Y, uint8 Nx, uint8 Ny, const uint8 *XDIST, const sint16 *YDIST, const uint8 *VAL)
{
	(void)(*YDIST);
    (void)(*VAL);	
	return (SrvX_IpoMap_S16U8_U8(Y,X,Ny,Nx,(((const sint16*)(const void*)(XDIST-2))+(((*(XDIST-2)) + 3) /2)),(XDIST),((const uint8*)(XDIST-2) + (((*(XDIST-2)) + (2*(*(XDIST-1))) + 2 + ((*(XDIST-2)) &( 0x01)))))));
}

LOCAL_INLINE sint8 SrvX_IpoMap_U8S16_S8_AdsCalc(uint8 X, sint16 Y, uint8 Nx, uint8 Ny, const uint8 *XDIST, const sint16 *YDIST, const sint8 *VAL)
{
	(void)(*YDIST);
    (void)(*VAL);	
	return (SrvX_IpoMap_S16U8_S8(Y,X,Ny,Nx,(((const sint16*)(const void*)(XDIST-2))+(((*(XDIST-2)) + 3) /2)),(XDIST),((const sint8*)(XDIST-2) + (((*(XDIST-2)) + (2*(*(XDIST-1))) + 2 + ((*(XDIST-2)) &( 0x01)))))));
}

LOCAL_INLINE uint8 SrvX_IpoMap_S8S16_U8_AdsCalc(sint8 X, sint16 Y, sint8 Nx, sint8 Ny, const sint8 *XDIST, const sint16 *YDIST, const uint8 *VAL)
{
	(void)(*YDIST);
    (void)(*VAL);	
	return (SrvX_IpoMap_S16S8_U8(Y,X,Ny,Nx,(((const sint16*)(const void*)(XDIST-2))+(((*(XDIST-2)) + 3) /2)),(XDIST),((const uint8*)(XDIST-2) + (((*(XDIST-2)) + (2*(*(XDIST-1))) + 2 + ((*(XDIST-2)) &( 0x01)))))));
}

LOCAL_INLINE sint8 SrvX_IpoMap_S8S16_S8_AdsCalc(sint8 X, sint16 Y, sint8 Nx, sint8 Ny, const sint8 *XDIST, const sint16 *YDIST, const sint8 *VAL)
{
	(void)(*YDIST);
    (void)(*VAL);	
	return (SrvX_IpoMap_S16S8_S8(Y,X,Ny,Nx,(((const sint16*)(const void*)(XDIST-2))+(((*(XDIST-2)) + 3) /2)),(XDIST),((const sint8*)(XDIST-2) + (((*(XDIST-2)) + (2*(*(XDIST-1))) + 2 + ((*(XDIST-2)) &( 0x01)))))));
}

 /*
 ***********************************************************************************************************************
 *
 *  INTERPOLATION MAPS - CREATION OF GAPS - 32-bit functionalities
 *
 ***********************************************************************************************************************
 */
LOCAL_INLINE sint32 SrvX_IpoMap_S16S16_S32_AdsCalc(sint16 X, sint16 Y, sint16 Nx, sint16 Ny, const sint16 *XDIST, const sint16 *YDIST, const sint32 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);    
    
    return (SrvX_IpoMap_S16S16_S32(X,Y,Nx,Ny,(XDIST),(const sint16*)((XDIST) + (*(XDIST-2))),(const sint32*)(const void*)((XDIST) + (*(XDIST-2)) + (*(XDIST-1)) + (((*(XDIST-2)) + (*(XDIST-1))) & 1L))));
}

  /*
 ***********************************************************************************************************************
 *
 *  LOOKUP MAPS - NO GAP IS CREATED
 *
 ***********************************************************************************************************************
 */

LOCAL_INLINE uint8 SrvX_LkUpMap_U8U8_U8_AdsCalc(uint8 X, uint8 Y, uint8 Nx, uint8 Ny, const uint8 *XDIST, const uint8 *YDIST, const uint8 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);    
    
    return (SrvX_LkUpMap_U8U8_U8(X,Y,Nx,Ny,(XDIST),((XDIST) + (*(XDIST-2))),((XDIST) + ((*(XDIST-2)) + (*(XDIST-1))))));
}

LOCAL_INLINE sint8 SrvX_LkUpMap_S8S8_S8_AdsCalc(sint8 X, sint8 Y, sint8 Nx, sint8 Ny, const sint8 *XDIST, const sint8 *YDIST, const sint8 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);    
    
    return (SrvX_LkUpMap_S8S8_S8(X,Y,Nx,Ny,(XDIST),((XDIST) + (*(XDIST-2))),((XDIST) + ((*(XDIST-2)) + (*(XDIST-1))))));
}

LOCAL_INLINE uint16 SrvX_LkUpMap_U16U16_U16_AdsCalc(uint16 X, uint16 Y, uint16 Nx, uint16 Ny, const uint16 *XDIST, const uint16 *YDIST, const uint16 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);    
    
    return (SrvX_LkUpMap_U16U16_U16(X,Y,Nx,Ny,(XDIST),((XDIST) + (*(XDIST-2))),((XDIST) + ((*(XDIST-2)) + (*(XDIST-1))))));
}

LOCAL_INLINE sint16 SrvX_LkUpMap_S16S16_S16_AdsCalc(sint16 X, sint16 Y, sint16 Nx, sint16 Ny, const sint16 *XDIST, const sint16 *YDIST, const sint16 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);    
    
    return (SrvX_LkUpMap_S16S16_S16(X,Y,Nx,Ny,(XDIST),((XDIST) + (*(XDIST-2))),((XDIST) + ((*(XDIST-2)) + (*(XDIST-1))))));
}

 /*
 ***********************************************************************************************************************
 *
 *  LOOKUP NEAR MAPS - NO GAP IS CREATED
 *
 ***********************************************************************************************************************
 */
LOCAL_INLINE uint8 SrvX_LkUpNearMap_U8U8_U8_AdsCalc(uint8 X, uint8 Y, uint8 Nx, uint8 Ny, const uint8 *XDIST, const uint8 *YDIST, const uint8 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);    
    
    return (SrvX_LkUpNearMap_U8U8_U8(X,Y,Nx,Ny,(XDIST),((XDIST) + (*(XDIST-2))),((XDIST) + ((*(XDIST-2)) + (*(XDIST-1))))));
}

LOCAL_INLINE sint8 SrvX_LkUpNearMap_S8S8_S8_AdsCalc(sint8 X, sint8 Y, sint8 Nx, sint8 Ny, const sint8 *XDIST, const sint8 *YDIST, const sint8 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);    
    
    return (SrvX_LkUpNearMap_S8S8_S8(X,Y,Nx,Ny,(XDIST),((XDIST) + (*(XDIST-2))),((XDIST) + ((*(XDIST-2)) + (*(XDIST-1))))));
}

LOCAL_INLINE uint16 SrvX_LkUpNearMap_U16U16_U16_AdsCalc(uint16 X, uint16 Y, uint16 Nx, uint16 Ny, const uint16 *XDIST, const uint16 *YDIST, const uint16 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);    
    
    return (SrvX_LkUpNearMap_U16U16_U16(X,Y,Nx,Ny,(XDIST),((XDIST) + (*(XDIST-2))),((XDIST) + ((*(XDIST-2)) + (*(XDIST-1))))));
}

LOCAL_INLINE sint16 SrvX_LkUpNearMap_S16S16_S16_AdsCalc(sint16 X, sint16 Y, sint16 Nx, sint16 Ny,const sint16 *XDIST, const sint16 *YDIST, const sint16 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);    
    
    return (SrvX_LkUpNearMap_S16S16_S16(X,Y,Nx,Ny,(XDIST),((XDIST) + (*(XDIST-2))),((XDIST) + ((*(XDIST-2)) + (*(XDIST-1))))));
}


/*
 ***********************************************************************************************************************
 *
 *  INTERPOLATION CURVES NO GAPS ARE CREATED - Floating point
 *
 ***********************************************************************************************************************
 */
LOCAL_INLINE real32 SrvF_IpoCurve_R32_R32_AdsCalc(real32 X, uint32 N, const real32* XDIST, const real32* VAL)
{
    (void)(*VAL);
    const uint32 *X_DIST = (const void*)XDIST;    
    
    return (SrvF_IpoCurve_R32_R32(X,N,(XDIST),((XDIST) + *(X_DIST-1))));
}

/*
 ***********************************************************************************************************************
 *
 *  INTERPOLATION MAPS - NO GAPS ARE CREATED - Floating point
 *
 ***********************************************************************************************************************
 */

LOCAL_INLINE real32 SrvF_IpoMap_R32R32_R32_AdsCalc(real32 X, real32 Y, uint32 Nx, uint32 Ny, const real32 *XDIST,const real32 *YDIST, const real32 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);    
    const uint32 *X_DIST = (const void*)XDIST;
    
    return (SrvF_IpoMap_R32R32_R32(X,Y,Nx,Ny,(XDIST),((XDIST) + *(X_DIST-2)),((XDIST) + (*(X_DIST-2) + *(X_DIST-1)))));
}


/*
 ***********************************************************************************************************************
 *
 *  INTERPOLATION MAPS - MIXED DATATYPE IPO
 *
 ***********************************************************************************************************************
 */
LOCAL_INLINE real32 SrvF_IpoMap_U8U8_R32_AdsCalc(uint8 X, uint8 Y, uint8 Nx, uint8 Ny, const uint8 *XDIST,const uint8 *YDIST, const real32 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);    
    
    return (SrvF_IpoMap_U8U8_R32(X,Y,Nx,Ny,(XDIST),((XDIST) + (*(XDIST-2))),(const real32*)(const void*)((XDIST-2) + ((((*(XDIST-2)) + (*(XDIST-1))) + 5L) & (~3L)))));
}

LOCAL_INLINE real32 SrvF_IpoMap_S8S8_R32_AdsCalc(sint8 X, sint8 Y, sint8 Nx, sint8 Ny, const sint8 *XDIST,const sint8 *YDIST, const real32 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);    
    
    return (SrvF_IpoMap_S8S8_R32(X,Y,Nx,Ny,(XDIST),((XDIST) + (*(XDIST-2))),(const real32*)(const void*)((XDIST-2) + ((((*(XDIST-2)) + (*(XDIST-1))) + 5L) & (~3L)))));
}

LOCAL_INLINE real32 SrvF_IpoMap_U8S8_R32_AdsCalc(uint8 X, sint8 Y, uint8 Nx, uint8 Ny, const uint8 *XDIST,const sint8 *YDIST, const real32 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);    
    
    return (SrvF_IpoMap_U8S8_R32(X,Y,Nx,Ny,(XDIST),(const sint8*)(const void*)((XDIST) + (*(XDIST-2))),(const real32*)(const void*)((XDIST-2) + ((((*(XDIST-2)) + (*(XDIST-1))) + 5L) & (~3L)))));
}


LOCAL_INLINE real32 SrvF_IpoMap_S16S16_R32_AdsCalc(sint16 X, sint16 Y, sint16 Nx, sint16 Ny, const sint16 *XDIST,const sint16 *YDIST, const real32 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);    
    
    return (SrvF_IpoMap_S16S16_R32(X,Y,Nx,Ny,(XDIST),((XDIST) + (*(XDIST-2))),(const real32*)(const void*)((XDIST) + (*(XDIST-2)) + (*(XDIST-1)) + (((*(XDIST-2)) + (*(XDIST-1))) & 1L))));
}


LOCAL_INLINE real32 SrvF_IpoMap_U16U8_R32_AdsCalc(uint16 X, uint8 Y, uint16 Nx, uint16 Ny, const uint16 *XDIST,const uint8 *YDIST, const real32 *VAL)
{
	(void)(*YDIST);
    (void)(*VAL);	
	
    return SrvF_IpoMap_U16U8_R32((X),(Y),(Nx),(Ny),(XDIST),(const uint8*)(((XDIST))+((*(XDIST-2)))),(const real32*)(const void*)((const uint8*)(XDIST-2)+ ((( 2* (*(XDIST-2))) + (*(XDIST-1)) + 7L) & (~3L))));
}

LOCAL_INLINE real32 SrvF_IpoMap_U16S8_R32_AdsCalc(uint16 X, sint8 Y, uint16 Nx, uint16 Ny, const uint16 *XDIST,const sint8 *YDIST, const real32 *VAL)
{
	(void)(*YDIST);
    (void)(*VAL);
		
	return (SrvF_IpoMap_U16S8_R32( X,Y,Nx,Ny,XDIST,(const sint8*)(XDIST + (*(XDIST-2))),(const real32*)(const void*)((const uint8*)(XDIST - 2)+ ((( 2* (*(XDIST-2))) + (*(XDIST-1)) + 7L) & (~3L)))));
}

LOCAL_INLINE real32 SrvF_IpoMap_S16U8_R32_AdsCalc(sint16 X, uint8 Y, sint16 Nx, sint16 Ny, const sint16 *XDIST,const uint8 *YDIST, const real32 *VAL)
{
	(void)(*YDIST);
    (void)(*VAL);	
	
	return (SrvF_IpoMap_S16U8_R32( X,Y,Nx,Ny,XDIST,(const uint8*)(XDIST + (*(XDIST-2))),(const real32*)(const void*)((const uint8*)(XDIST-2)+ ((( 2* (*(XDIST-2))) + (*(XDIST-1)) + 7L) & (~3L)))));
}

LOCAL_INLINE real32 SrvF_IpoMap_S16S8_R32_AdsCalc(sint16 X, sint8 Y, sint16 Nx, sint16 Ny, const sint16 *XDIST,const sint8 *YDIST, const real32 *VAL)
{
	(void)(*YDIST);
    (void)(*VAL);	
	
	return (SrvF_IpoMap_S16S8_R32( X,Y,Nx,Ny,(XDIST),(const sint8*)(XDIST + (*(XDIST-2))),(const real32*)(const void*)((const uint8*)(XDIST-2)+ ((( 2* (*(XDIST-2))) + (*(XDIST-1)) + 7L) & (~3L)))));
}


LOCAL_INLINE uint16 SrvF_IpoMap_R32U8_U16_AdsCalc(real32 X, uint8 Y, uint32 Nx, uint32 Ny, const real32 *XDIST,const uint8 *YDIST, const uint16 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);  
    const uint32 *X_DIST = (const void*)XDIST;
    
    return (SrvF_IpoMap_R32U8_U16(X,Y,Nx,Ny,(XDIST),(const uint8*)(const void*)(XDIST + (*(X_DIST-2))),((const uint16*)(const void*)(((const uint8*)((XDIST + (*(X_DIST-2))))) + (*(X_DIST-1)) + ((*(X_DIST-1)) & 1L)))));
}

LOCAL_INLINE uint16 SrvF_IpoMap_R32S8_U16_AdsCalc(real32 X, sint8 Y, uint32 Nx, uint32 Ny, const real32 *XDIST,const sint8 *YDIST, const uint16 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);
    const uint32 *X_DIST = (const void*)XDIST;    
    
    return (SrvF_IpoMap_R32S8_U16(X,Y,Nx,Ny,(XDIST),(const sint8*)(const void*)((XDIST) + (*(X_DIST-2))),((const uint16*)(const void*)(((const uint8*)(((XDIST) + (*(X_DIST-2))))) + (*(X_DIST-1)) + ((*(X_DIST-1)) & 1L)))));
}


LOCAL_INLINE uint16 SrvF_IpoMap_R32U16_U16_AdsCalc(real32 X, uint16 Y, uint32 Nx, uint32 Ny, const real32 *XDIST,const uint16 *YDIST, const uint16 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);  
    const uint32 *X_DIST = (const void*)XDIST;
    
    return (SrvF_IpoMap_R32U16_U16(X,Y,Nx,Ny,(XDIST),(const uint16*)(const void*)(XDIST + (*(X_DIST-2))),((const uint16*)(const void*)(XDIST + (*(X_DIST-2)))) + (*(X_DIST-1))));
}

LOCAL_INLINE uint16 SrvF_IpoMap_R32S16_U16_AdsCalc(real32 X, sint16 Y, uint32 Nx, uint32 Ny, const real32 *XDIST,const sint16 *YDIST, const uint16 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);
    const uint32 *X_DIST = (const void*)XDIST;
    
    return (SrvF_IpoMap_R32S16_U16(X,Y,Nx,Ny,(XDIST),(const sint16*)(const void*)((XDIST) + (*(X_DIST-2))),(((const uint16*)(const void*)(((XDIST) + (*(X_DIST-2))))) + (*(X_DIST-1)))));
}


LOCAL_INLINE sint8 SrvF_IpoMap_R32R32_S8_AdsCalc(real32 X, real32 Y, uint32 Nx, uint32 Ny, const real32 *XDIST,const real32 *YDIST, const sint8 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL); 
    const uint32 *X_DIST = (const void*)XDIST;
    
    return (SrvF_IpoMap_R32R32_S8 (X,Y,Nx,Ny,(XDIST),((XDIST) + (*(X_DIST-2))),(const sint8*) ((XDIST) + ((*(X_DIST-2)) + (*(X_DIST-1))))));
}

LOCAL_INLINE uint8 SrvF_IpoMap_R32R32_U8_AdsCalc(real32 X, real32 Y, uint32 Nx, uint32 Ny, const real32 *XDIST,const real32 *YDIST, const uint8 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL); 
    const uint32 *X_DIST = (const void*)XDIST;
    
    return (SrvF_IpoMap_R32R32_U8 (X,Y,Nx,Ny,(XDIST),((XDIST) + (*(X_DIST-2))),(const uint8*) ((XDIST) + ((*(X_DIST-2)) + (*(X_DIST-1))))));
}

LOCAL_INLINE uint16 SrvF_IpoMap_R32R32_U16_AdsCalc(real32 X, real32 Y, uint32 Nx, uint32 Ny, const real32 *XDIST,const real32 *YDIST, const uint16 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL); 
    const uint32 *X_DIST = (const void*)XDIST;
    
    return (SrvF_IpoMap_R32R32_U16(X,Y,Nx,Ny,(XDIST),((XDIST) + (*(X_DIST-2))),(const uint16*)((XDIST) + ((*(X_DIST-2)) + (*(X_DIST-1))))));
}

LOCAL_INLINE sint16 SrvF_IpoMap_R32R32_S16_AdsCalc(real32 X, real32 Y, uint32 Nx, uint32 Ny, const real32 *XDIST,const real32 *YDIST, const sint16 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL); 
    const uint32 *X_DIST = (const void*)XDIST;
    
    return (SrvF_IpoMap_R32R32_S16(X,Y,Nx,Ny,(XDIST),((XDIST) + (*(X_DIST-2))),(const sint16*)((XDIST) + ((*(X_DIST-2)) + (*(X_DIST-1))))));
}


LOCAL_INLINE real32 SrvF_IpoMap_U16U16_R32_AdsCalc(uint16 X, uint16 Y, uint16 Nx, uint16 Ny, const uint16 *XDIST,const uint16 *YDIST, const real32 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);    
    
    return (SrvF_IpoMap_U16U16_R32(X,Y,Nx,Ny,(XDIST),(const uint16*)((XDIST) + (*(XDIST-2))),(const real32*)(const void*)((XDIST) + (*(XDIST-2)) + (*(XDIST-1)) + (((*(XDIST-2)) + (*(XDIST-1))) & 1L))));
}

LOCAL_INLINE real32 SrvF_IpoMap_U16S16_R32_AdsCalc(uint16 X, sint16 Y, uint16 Nx, uint16 Ny, const uint16 *XDIST,const sint16 *YDIST, const real32 *VAL)
{
	(void)(*YDIST);
    (void)(*VAL);	
	
	return (SrvF_IpoMap_U16S16_R32(X,Y,Nx,Ny,(XDIST),(const sint16*)((XDIST) + (*(XDIST-2))),(const real32*)(const void*)((XDIST) + (*(XDIST-2)) + (*(XDIST-1)) + (((*(XDIST-2)) + (*(XDIST-1))) & 1L))));
}


LOCAL_INLINE sint16 SrvF_IpoMap_R32U8_S16_AdsCalc(real32 X, uint8 Y, uint32 Nx, uint32 Ny, const real32 *XDIST,const uint8 *YDIST, const sint16 *VAL)
{
	(void)(*YDIST);
    (void)(*VAL);
    const uint32 *X_DIST = (const void*)XDIST;
		
	return (SrvF_IpoMap_R32U8_S16(X,Y,Nx,Ny,(&(XDIST[0])),((const uint8*)((&(XDIST[0]))+(*(X_DIST-2)))),((const sint16*)(const void*) (((const uint8*)(const void*)(((XDIST) + (*(X_DIST-2))))) + (*(X_DIST-1)) + ((*(X_DIST-1)) & 1L)))));
}

LOCAL_INLINE sint16 SrvF_IpoMap_R32S8_S16_AdsCalc(real32 X, sint8 Y, uint32 Nx, uint32 Ny, const real32 *XDIST,const sint8 *YDIST, const sint16 *VAL)
{
	(void)(*YDIST);
    (void)(*VAL);
    const uint32 *X_DIST = (const void*)XDIST;
	
	return (SrvF_IpoMap_R32S8_S16(X,Y,Nx,Ny,(&(XDIST[0])),((const sint8*)((&(XDIST[0]))+(*(X_DIST-2)))),((const sint16*)(const void*) (((const sint8*)(const void*)(((XDIST) + (*(X_DIST-2))))) + (*(X_DIST-1)) + ((*(X_DIST-1)) & 1L)))));
}

LOCAL_INLINE sint16 SrvF_IpoMap_R32U16_S16_AdsCalc(real32 X, uint16 Y, uint32 Nx, uint32 Ny, const real32 *XDIST,const uint16 *YDIST, const sint16 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);  
    const uint32 *X_DIST = (const void*)XDIST;
    
    return (SrvF_IpoMap_R32U16_S16(X,Y,Nx,Ny,(XDIST),((const uint16*)((XDIST) + (*(X_DIST-2)))),(((const sint16*)((XDIST) + (*(X_DIST-2)))) + (*(X_DIST-1)))));
}

LOCAL_INLINE sint16 SrvF_IpoMap_R32S16_S16_AdsCalc(real32 X, sint16 Y, uint32 Nx, uint32 Ny, const real32 *XDIST,const sint16 *YDIST, const sint16 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL);  
    const uint32 *X_DIST = (const void*)XDIST;
    
    return (SrvF_IpoMap_R32S16_S16(X,Y,Nx,Ny,(XDIST),((const sint16*)((XDIST) + (*(X_DIST-2)))),(((const sint16*)((XDIST) + (*(X_DIST-2)))) + (*(X_DIST-1)))));
}


LOCAL_INLINE uint8 SrvF_IpoMap_R32U8_U8_AdsCalc(real32 X, uint8 Y, uint32 Nx, uint32 Ny, const real32 *XDIST,const uint8 *YDIST, const uint8 *VAL)
{
	(void)(*YDIST);
    (void)(*VAL);
    const uint32 *X_DIST = (const void*)XDIST;
		
	return (SrvF_IpoMap_R32U8_U8(X,Y,Nx,Ny,(XDIST),(const uint8*)(((XDIST))+ (*(X_DIST-2))),(const uint8*) ((const uint8*)(((XDIST))+ (*(X_DIST-2)))+(*(X_DIST-1)))));
}

LOCAL_INLINE uint8 SrvF_IpoMap_R32S8_U8_AdsCalc(real32 X, sint8 Y, uint32 Nx, uint32 Ny, const real32 *XDIST,const sint8 *YDIST, const uint8 *VAL)
{
	(void)(*YDIST);
    (void)(*VAL);
    const uint32 *X_DIST = (const void*)XDIST;
		
	return (SrvF_IpoMap_R32S8_U8(X,Y,Nx,Ny,(XDIST),(const sint8*)(((XDIST))+ (*(X_DIST-2))),((const uint8*)(const void*)((const sint8*)((XDIST) + (*(X_DIST-2))) + (*(X_DIST-1))))));
}

LOCAL_INLINE uint8 SrvF_IpoMap_R32U16_U8_AdsCalc(real32 X, uint16 Y, uint32 Nx, uint32 Ny, const real32 *XDIST,const uint16 *YDIST, const uint8 *VAL)
{
	(void)(*YDIST);
    (void)(*VAL);
    const uint32 *X_DIST = (const void*)XDIST;
		
	return (SrvF_IpoMap_R32U16_U8(X,Y,Nx,Ny,(XDIST),(const uint16*)(((XDIST))+ (*(X_DIST-2))),((const uint8*)(const void*)((const uint16*)((XDIST)+(*(X_DIST-2)))+(*(X_DIST-1))))));
}

LOCAL_INLINE uint8 SrvF_IpoMap_R32S16_U8_AdsCalc(real32 X, sint16 Y, uint32 Nx, uint32 Ny, const real32 *XDIST,const sint16 *YDIST, const uint8 *VAL)
{
	(void)(*YDIST);
    (void)(*VAL);
    const uint32 *X_DIST = (const void*)XDIST;
		
	return (SrvF_IpoMap_R32S16_U8(X,Y,Nx,Ny,(XDIST),(const sint16*)(((XDIST))+ (*(X_DIST-2))),((const uint8*)(const void*)((const sint16*)((XDIST)+(*(X_DIST-2)))+(*(X_DIST-1))))));
}
  

LOCAL_INLINE sint8 SrvF_IpoMap_R32U8_S8_AdsCalc(real32 X, uint8 Y, uint32 Nx, uint32 Ny, const real32 *XDIST,const uint8 *YDIST, const sint8 *VAL)
{	
    (void)(*YDIST);
    (void)(*VAL);
    const uint32 *X_DIST = (const void*)XDIST;

	return (SrvF_IpoMap_R32U8_S8(X,Y,Nx,Ny,(XDIST),(const uint8*)(((XDIST))+ (*(X_DIST-2))),((const sint8*) ((const uint8*)(((XDIST))+ (*(X_DIST-2)))+(*(X_DIST-1))))));
}

LOCAL_INLINE sint8 SrvF_IpoMap_R32S8_S8_AdsCalc(real32 X, sint8 Y, uint32 Nx, uint32 Ny, const real32 *XDIST,const sint8 *YDIST, const sint8 *VAL)
{
	(void)(*YDIST);
    (void)(*VAL);
    const uint32 *X_DIST = (const void*)XDIST;
		
	return (SrvF_IpoMap_R32S8_S8(X,Y,Nx,Ny,(XDIST),(const sint8*)(((XDIST))+ (*(X_DIST-2))),((const sint8*) ((const sint8*)(((XDIST))+ (*(X_DIST-2)))+(*(X_DIST-1))))));
}

LOCAL_INLINE sint8 SrvF_IpoMap_R32U16_S8_AdsCalc(real32 X, uint16 Y, uint32 Nx, uint32 Ny, const real32 *XDIST,const uint16 *YDIST, const sint8 *VAL)
{
	(void)(*YDIST);
    (void)(*VAL);
    const uint32 *X_DIST = (const void*)XDIST;
		
	return (SrvF_IpoMap_R32U16_S8(X,Y,Nx,Ny,(XDIST),(const uint16*)(((XDIST))+ (*(X_DIST-2))),((const sint8*)(const void*)((const uint16*)((XDIST)+(*(X_DIST-2)))+(*(X_DIST-1))))));
}

LOCAL_INLINE sint8 SrvF_IpoMap_R32S16_S8_AdsCalc(real32 X, sint16 Y, uint32 Nx, uint32 Ny, const real32 *XDIST,const sint16 *YDIST, const sint8 *VAL)
{
	(void)(*YDIST);
    (void)(*VAL);
    const uint32 *X_DIST = (const void*)XDIST;
		
	return (SrvF_IpoMap_R32S16_S8(X,Y,Nx,Ny,(XDIST),(const sint16*)(((XDIST))+ (*(X_DIST-2))),((const sint8*)(const void*)((const sint16*)((XDIST)+(*(X_DIST-2)))+(*(X_DIST-1))))));
}


LOCAL_INLINE real32 SrvF_IpoMap_R32U8_R32_AdsCalc(real32 X, uint8 Y, uint32 Nx, uint32 Ny, const real32 *XDIST,const uint8 *YDIST, const real32 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL); 
    const uint32 *X_DIST = (const void*)XDIST;    
    
	return SrvF_IpoMap_R32U8_R32((X),(Y),(Nx),(Ny),(XDIST),((const uint8*)((XDIST) + (*(X_DIST-2)))),(const real32*)(const void*)(((const uint8*)((XDIST)+(*(X_DIST-2))))+(((*(X_DIST-1))+3) & (~3L)))) ;
}

LOCAL_INLINE real32 SrvF_IpoMap_R32S8_R32_AdsCalc(real32 X, sint8 Y, uint32 Nx, uint32 Ny, const real32 *XDIST,const sint8 *YDIST, const real32 *VAL)
{
    (void)(*YDIST);
    (void)(*VAL); 
    const uint32 *X_DIST = (const void*)XDIST;    
    
	return SrvF_IpoMap_R32S8_R32((X),(Y),(Nx),(Ny),(XDIST),((const sint8*)((XDIST) + (*(X_DIST-2)))),(const real32*)(const void*)(((const sint8*)((XDIST)+(*(X_DIST-2))))+(((*(X_DIST-1))+3) & (~3L)))) ;
}

LOCAL_INLINE real32 SrvF_IpoMap_R32U16_R32_AdsCalc(real32 X, uint16 Y, uint32 Nx, uint32 Ny, const real32 *XDIST,const uint16 *YDIST, const real32 *VAL)
{
	(void)(*YDIST);
    (void)(*VAL);
    const uint32 *X_DIST = (const void*)XDIST;
		
	return (SrvF_IpoMap_R32U16_R32(X,Y,Nx,Ny,(XDIST),(const uint16*)(((XDIST))+ (*(X_DIST-2))),((const real32*)(const void*)((((const uint16*)(((&XDIST)[0]) + (*(X_DIST-2)))) + (*(X_DIST-1)) +((*(X_DIST-1)) & 1L))))));
}

LOCAL_INLINE real32 SrvF_IpoMap_R32S16_R32_AdsCalc(real32 X, sint16 Y, uint32 Nx, uint32 Ny, const real32 *XDIST,const sint16 *YDIST, const real32 *VAL)
{
	(void)(*YDIST);
    (void)(*VAL);
    const uint32 *X_DIST = (const void*)XDIST;
		
	return (SrvF_IpoMap_R32S16_R32(X,Y,Nx,Ny,(XDIST),(const sint16*)(((XDIST))+ (*(X_DIST-2))),((const real32*)(const void*)((((const sint16*)(((&XDIST)[0]) + (*(X_DIST-2)))) + (*(X_DIST-1)) +((*(X_DIST-1)) & 1L))))));
}

/*
 ***********************************************************************************************************************
 *
 *  INTERPOLATION MAPS - Swapped X-Y interfaces
 *
 ***********************************************************************************************************************
 */

LOCAL_INLINE sint16 SrvF_IpoMap_S16R32_S16_AdsCalc(sint16 X, real32 Y, sint16 Nx, sint16 Ny, const sint16 *XDIST, const real32 *YDIST, const sint16 *VAL)
{
	(void)(*YDIST);
    (void)(*VAL);	
    
	return (SrvF_IpoMap_R32S16_S16(Y,X,(uint32)Ny,(uint32)Nx,(const real32*)(const void*)((XDIST) + ((*(XDIST-2)) + ((*(XDIST-2)) & 1L))),(XDIST),(const sint16*)(const void*)((const sint32*)(const void*)((XDIST) + ((*(XDIST-2)) + ((*(XDIST-2)) & 1L))) + (*(XDIST-1)))));
}

LOCAL_INLINE uint8 SrvF_IpoMap_S16R32_U8_AdsCalc(sint16 X, real32 Y, sint16 Nx, sint16 Ny, const sint16 *XDIST, const real32 *YDIST, const uint8 *VAL)
{
	(void)(*YDIST);
    (void)(*VAL);	
    
	return (SrvF_IpoMap_R32S16_U8(Y,X,(uint32)Ny,(uint32)Nx,(const real32*)(const void*)((XDIST) + ((*(XDIST-2)) + ((*(XDIST-2)) & 1L))),(XDIST),(const uint8*)(const void*)((const sint32*)(const void*)((XDIST) + ((*(XDIST-2)) + ((*(XDIST-2)) & 1L))) + (*(XDIST-1)))));
}

LOCAL_INLINE real32 SrvF_IpoMap_S16R32_R32_AdsCalc(sint16 X, real32 Y, sint16 Nx, sint16 Ny, const sint16 *XDIST, const real32 *YDIST, const real32 *VAL)
{
	(void)(*YDIST);
    (void)(*VAL);	
    
	return (SrvF_IpoMap_R32S16_R32(Y,X,(uint32)Ny,(uint32)Nx,(const real32*)(const void*)((XDIST) + ((*(XDIST-2)) + ((*(XDIST-2)) & 1L))),(XDIST),(const real32*)(const void*)((XDIST) + ((*(XDIST-2)) + ((*(XDIST-2)) & 1L))) + (*(XDIST-1))));
}





#endif
#endif

