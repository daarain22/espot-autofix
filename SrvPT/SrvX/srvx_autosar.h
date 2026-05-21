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

#ifndef _SRVX_AUTOSAR_H
#define _SRVX_AUTOSAR_H


/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
 */

#include "Efx.h"
#include "Ifx.h"

/*
 **********************************************************************************************************************
 * Adapter DGS --> AUTOSAR
 **********************************************************************************************************************
 */
#define SrvX_CalcTeQApp_S32(T1rec,dT)                                               Efx_CalcTeQApp_s32((T1rec),(dT))
#define SrvX_IpoCurve_S16_S16(Xin,N,X,Val)                                          Ifx_IntIpoCur_s16_s16((Xin),(N),(X),(Val))
#define SrvX_IpoCurve_S16_S8(Xin,N,X,Val)                                           Ifx_IntIpoCur_s16_s8((Xin),(N),(X),(Val))
#define SrvX_IpoCurve_S16_U16(Xin,N,X,Val)                                          Ifx_IntIpoCur_s16_u16((Xin),(N),(X),(Val))
#define SrvX_IpoCurve_S16_U8(Xin,N,X,Val)                                           Ifx_IntIpoCur_s16_u8((Xin),(N),(X),(Val))
#define SrvX_IpoCurve_S8_S16(Xin,N,X,Val)                                           Ifx_IntIpoCur_s8_s16((Xin),(N),(X),(Val))
#define SrvX_IpoCurve_S8_S8(Xin,N,X,Val)                                            Ifx_IntIpoCur_s8_s8((Xin),(N),(X),(Val))
#define SrvX_IpoCurve_S8_U16(Xin,N,X,Val)                                           Ifx_IntIpoCur_s8_u16((Xin),(N),(X),(Val))
#define SrvX_IpoCurve_S8_U8(Xin,N,X,Val)                                            Ifx_IntIpoCur_s8_u8((Xin),(N),(X),(Val))
#define SrvX_IpoCurve_U16_S16(Xin,N,X,Val)                                          Ifx_IntIpoCur_u16_s16((Xin),(N),(X),(Val))
#define SrvX_IpoCurve_U16_S8(Xin,N,X,Val)                                           Ifx_IntIpoCur_u16_s8((Xin),(N),(X),(Val))
#define SrvX_IpoCurve_U16_U16(Xin,N,X,Val)                                          Ifx_IntIpoCur_u16_u16((Xin),(N),(X),(Val))
#define SrvX_IpoCurve_U16_U8(Xin,N,X,Val)                                           Ifx_IntIpoCur_u16_u8((Xin),(N),(X),(Val))
#define SrvX_IpoCurve_U8_S16(Xin,N,X,Val)                                           Ifx_IntIpoCur_u8_s16((Xin),(N),(X),(Val))
#define SrvX_IpoCurve_U8_S8(Xin,N,X,Val)                                            Ifx_IntIpoCur_u8_s8((Xin),(N),(X),(Val))
#define SrvX_IpoCurve_U8_U16(Xin,N,X,Val)                                           Ifx_IntIpoCur_u8_u16((Xin),(N),(X),(Val))
#define SrvX_IpoCurve_U8_U8(Xin,N,X,Val)                                            Ifx_IntIpoCur_u8_u8((Xin),(N),(X),(Val))
#define SrvX_IpoFixCurve_S16_S16(Xin,N,Val,Offset,Shift)                            Ifx_IntIpoFixCur_s16_s16((Xin),(N),(Val),(Offset),(Shift))
#define SrvX_IpoFixCurve_S8_S8(Xin,N,Val,Offset,Shift)                              Ifx_IntIpoFixCur_s8_s8((Xin),(N),(Val),(Offset),(Shift))
#define SrvX_IpoFixCurve_U16_U16(Xin,N,Val,Offset,Shift)                            Ifx_IntIpoFixCur_u16_u16((Xin),(N),(Val),(Offset),(Shift))
#define SrvX_IpoFixCurve_U8_U8(Xin,N,Val,Offset,Shift)                              Ifx_IntIpoFixCur_u8_u8((Xin),(N),(Val),(Offset),(Shift))
#define SrvX_IpoFixCurveI_S16_S16(Xin,N,Val,Offset,Intv)                            Ifx_IntIpoFixICur_s16_s16((Xin),(N),(Val),(Offset),(Intv))
#define SrvX_IpoFixCurveI_S8_S8(Xin,N,Val,Offset,Intv)                              Ifx_IntIpoFixICur_s8_s8((Xin),(N),(Val),(Offset),(Intv))
#define SrvX_IpoFixCurveI_U16_U16(Xin,N,Val,Offset,Intv)                            Ifx_IntIpoFixICur_u16_u16((Xin),(N),(Val),(Offset),(Intv))
#define SrvX_IpoFixCurveI_U8_U8(Xin,N,Val,Offset,Intv)                              Ifx_IntIpoFixICur_u8_u8((Xin),(N),(Val),(Offset),(Intv))
#define SrvX_IpoFixMap_S16S16_S16(Xin,Yin,Nx,Ny,Val,OffsetX,ShiftX,OffsetY,ShiftY)  Ifx_IntIpoFixMap_s16s16_s16((Xin),(Yin),(Nx),(Ny),(Val),(OffsetX),(ShiftX),(OffsetY),(ShiftY))
#define SrvX_IpoFixMap_S8S8_S8(Xin,Yin,Nx,Ny,Val,OffsetX,ShiftX,OffsetY,ShiftY)     Ifx_IntIpoFixMap_s8s8_s8((Xin),(Yin),(Nx),(Ny),(Val),(OffsetX),(ShiftX),(OffsetY),(ShiftY))
#define SrvX_IpoFixMap_U16U16_U16(Xin,Yin,Nx,Ny,Val,OffsetX,ShiftX,OffsetY,ShiftY)  Ifx_IntIpoFixMap_u16u16_u16((Xin),(Yin),(Nx),(Ny),(Val),(OffsetX),(ShiftX),(OffsetY),(ShiftY))
#define SrvX_IpoFixMap_U8U8_U8(Xin,Yin,Nx,Ny,Val,OffsetX,ShiftX,OffsetY,ShiftY)     Ifx_IntIpoFixMap_u8u8_u8((Xin),(Yin),(Nx),(Ny),(Val),(OffsetX),(ShiftX),(OffsetY),(ShiftY))
#define SrvX_IpoFixMapI_S16S16_S16(Xin,Yin,Nx,Ny,Val,OffsetX,IntvX,OffsetY,IntvY)   Ifx_IntIpoFixIMap_s16s16_s16((Xin),(Yin),(Nx),(Ny),(Val),(OffsetX),(IntvX),(OffsetY),(IntvY))
#define SrvX_IpoFixMapI_S8S8_S8(Xin,Yin,Nx,Ny,Val,OffsetX,IntvX,OffsetY,IntvY)      Ifx_IntIpoFixIMap_s8s8_s8((Xin),(Yin),(Nx),(Ny),(Val),(OffsetX),(IntvX),(OffsetY),(IntvY))
#define SrvX_IpoFixMapI_U16U16_U16(Xin,Yin,Nx,Ny,Val,OffsetX,IntvX,OffsetY,IntvY)   Ifx_IntIpoFixIMap_u16u16_u16((Xin),(Yin),(Nx),(Ny),(Val),(OffsetX),(IntvX),(OffsetY),(IntvY))
#define SrvX_IpoFixMapI_U8U8_U8(Xin,Yin,Nx,Ny,Val,OffsetX,IntvX,OffsetY,IntvY)      Ifx_IntIpoFixIMap_u8u8_u8((Xin),(Yin),(Nx),(Ny),(Val),(OffsetX),(IntvX),(OffsetY),(IntvY))
#define SrvX_IpoMap_S16S16_S16(Xin,Yin,Nx,Ny,X,Y,Val)                               Ifx_IntIpoMap_s16s16_s16((Xin),(Yin),(Nx),(Ny),(X),(Y),(Val))
#define SrvX_IpoMap_S16S16_S8(Xin,Yin,Nx,Ny,X,Y,Val)                                Ifx_IntIpoMap_s16s16_s8((Xin),(Yin),(Nx),(Ny),(X),(Y),(Val))
#define SrvX_IpoMap_S16S16_U16(Xin,Yin,Nx,Ny,X,Y,Val)                               Ifx_IntIpoMap_s16s16_u16((Xin),(Yin),(Nx),(Ny),(X),(Y),(Val))
#define SrvX_IpoMap_S16S16_U8(Xin,Yin,Nx,Ny,X,Y,Val)                                Ifx_IntIpoMap_s16s16_u8((Xin),(Yin),(Nx),(Ny),(X),(Y),(Val))
#define SrvX_IpoMap_S16S8_S16(Xin,Yin,Nx,Ny,X,Y,Val)                                Ifx_IntIpoMap_s16s8_s16((Xin),(Yin),(Nx),(Ny),(X),(Y),(Val))
#define SrvX_IpoMap_S16S8_S8(Xin,Yin,Nx,Ny,X,Y,Val)                                 Ifx_IntIpoMap_s16s8_s8((Xin),(Yin),(Nx),(Ny),(X),(Y),(Val))
#define SrvX_IpoMap_S16S8_U16(Xin,Yin,Nx,Ny,X,Y,Val)                                Ifx_IntIpoMap_s16s8_u16((Xin),(Yin),(Nx),(Ny),(X),(Y),(Val))
#define SrvX_IpoMap_S16S8_U8(Xin,Yin,Nx,Ny,X,Y,Val)                                 Ifx_IntIpoMap_s16s8_u8((Xin),(Yin),(Nx),(Ny),(X),(Y),(Val))
#define SrvX_IpoMap_S16U8_S16(Xin,Yin,Nx,Ny,X,Y,Val)                                Ifx_IntIpoMap_s16u8_s16((Xin),(Yin),(Nx),(Ny),(X),(Y),(Val))
#define SrvX_IpoMap_S16U8_S8(Xin,Yin,Nx,Ny,X,Y,Val)                                 Ifx_IntIpoMap_s16u8_s8((Xin),(Yin),(Nx),(Ny),(X),(Y),(Val))
#define SrvX_IpoMap_S16U8_U16(Xin,Yin,Nx,Ny,X,Y,Val)                                Ifx_IntIpoMap_s16u8_u16((Xin),(Yin),(Nx),(Ny),(X),(Y),(Val))
#define SrvX_IpoMap_S16U8_U8(Xin,Yin,Nx,Ny,X,Y,Val)                                 Ifx_IntIpoMap_s16u8_u8((Xin),(Yin),(Nx),(Ny),(X),(Y),(Val))
#define SrvX_IpoMap_S8S8_S16(Xin,Yin,Nx,Ny,X,Y,Val)                                 Ifx_IntIpoMap_s8s8_s16((Xin),(Yin),(Nx),(Ny),(X),(Y),(Val))
#define SrvX_IpoMap_S8S8_S8(Xin,Yin,Nx,Ny,X,Y,Val)                                  Ifx_IntIpoMap_s8s8_s8((Xin),(Yin),(Nx),(Ny),(X),(Y),(Val))
#define SrvX_IpoMap_S8S8_U16(Xin,Yin,Nx,Ny,X,Y,Val)                                 Ifx_IntIpoMap_s8s8_u16((Xin),(Yin),(Nx),(Ny),(X),(Y),(Val))
#define SrvX_IpoMap_S8S8_U8(Xin,Yin,Nx,Ny,X,Y,Val)                                  Ifx_IntIpoMap_s8s8_u8((Xin),(Yin),(Nx),(Ny),(X),(Y),(Val))
#define SrvX_IpoMap_U16S16_S16(Xin,Yin,Nx,Ny,X,Y,Val)                               Ifx_IntIpoMap_u16s16_s16((Xin),(Yin),(Nx),(Ny),(X),(Y),(Val))
#define SrvX_IpoMap_U16S16_S8(Xin,Yin,Nx,Ny,X,Y,Val)                                Ifx_IntIpoMap_u16s16_s8((Xin),(Yin),(Nx),(Ny),(X),(Y),(Val))
#define SrvX_IpoMap_U16S16_U16(Xin,Yin,Nx,Ny,X,Y,Val)                               Ifx_IntIpoMap_u16s16_u16((Xin),(Yin),(Nx),(Ny),(X),(Y),(Val))
#define SrvX_IpoMap_U16S16_U8(Xin,Yin,Nx,Ny,X,Y,Val)                                Ifx_IntIpoMap_u16s16_u8((Xin),(Yin),(Nx),(Ny),(X),(Y),(Val))
#define SrvX_IpoMap_U16S8_S16(Xin,Yin,Nx,Ny,X,Y,Val)                                Ifx_IntIpoMap_u16s8_s16((Xin),(Yin),(Nx),(Ny),(X),(Y),(Val))
#define SrvX_IpoMap_U16S8_S8(Xin,Yin,Nx,Ny,X,Y,Val)                                 Ifx_IntIpoMap_u16s8_s8((Xin),(Yin),(Nx),(Ny),(X),(Y),(Val))
#define SrvX_IpoMap_U16S8_U16(Xin,Yin,Nx,Ny,X,Y,Val)                                Ifx_IntIpoMap_u16s8_u16((Xin),(Yin),(Nx),(Ny),(X),(Y),(Val))
#define SrvX_IpoMap_U16S8_U8(Xin,Yin,Nx,Ny,X,Y,Val)                                 Ifx_IntIpoMap_u16s8_u8((Xin),(Yin),(Nx),(Ny),(X),(Y),(Val))
#define SrvX_IpoMap_U16U16_S16(Xin,Yin,Nx,Ny,X,Y,Val)                               Ifx_IntIpoMap_u16u16_s16((Xin),(Yin),(Nx),(Ny),(X),(Y),(Val))
#define SrvX_IpoMap_U16U16_S8(Xin,Yin,Nx,Ny,X,Y,Val)                                Ifx_IntIpoMap_u16u16_s8((Xin),(Yin),(Nx),(Ny),(X),(Y),(Val))
#define SrvX_IpoMap_U16U16_U16(Xin,Yin,Nx,Ny,X,Y,Val)                               Ifx_IntIpoMap_u16u16_u16((Xin),(Yin),(Nx),(Ny),(X),(Y),(Val))
#define SrvX_IpoMap_U16U16_U8(Xin,Yin,Nx,Ny,X,Y,Val)                                Ifx_IntIpoMap_u16u16_u8((Xin),(Yin),(Nx),(Ny),(X),(Y),(Val))
#define SrvX_IpoMap_U16U8_S16(Xin,Yin,Nx,Ny,X,Y,Val)                                Ifx_IntIpoMap_u16u8_s16((Xin),(Yin),(Nx),(Ny),(X),(Y),(Val))
#define SrvX_IpoMap_U16U8_S8(Xin,Yin,Nx,Ny,X,Y,Val)                                 Ifx_IntIpoMap_u16u8_s8((Xin),(Yin),(Nx),(Ny),(X),(Y),(Val))
#define SrvX_IpoMap_U16U8_U16(Xin,Yin,Nx,Ny,X,Y,Val)                                Ifx_IntIpoMap_u16u8_u16((Xin),(Yin),(Nx),(Ny),(X),(Y),(Val))
#define SrvX_IpoMap_U16U8_U8(Xin,Yin,Nx,Ny,X,Y,Val)                                 Ifx_IntIpoMap_u16u8_u8((Xin),(Yin),(Nx),(Ny),(X),(Y),(Val))
#define SrvX_IpoMap_U8S8_S16(Xin,Yin,Nx,Ny,X,Y,Val)                                 Ifx_IntIpoMap_u8s8_s16((Xin),(Yin),(Nx),(Ny),(X),(Y),(Val))
#define SrvX_IpoMap_U8S8_S8(Xin,Yin,Nx,Ny,X,Y,Val)                                  Ifx_IntIpoMap_u8s8_s8((Xin),(Yin),(Nx),(Ny),(X),(Y),(Val))
#define SrvX_IpoMap_U8S8_U16(Xin,Yin,Nx,Ny,X,Y,Val)                                 Ifx_IntIpoMap_u8s8_u16((Xin),(Yin),(Nx),(Ny),(X),(Y),(Val))
#define SrvX_IpoMap_U8S8_U8(Xin,Yin,Nx,Ny,X,Y,Val)                                  Ifx_IntIpoMap_u8s8_u8((Xin),(Yin),(Nx),(Ny),(X),(Y),(Val))
#define SrvX_IpoMap_U8U8_S16(Xin,Yin,Nx,Ny,X,Y,Val)                                 Ifx_IntIpoMap_u8u8_s16((Xin),(Yin),(Nx),(Ny),(X),(Y),(Val))
#define SrvX_IpoMap_U8U8_S8(Xin,Yin,Nx,Ny,X,Y,Val)                                  Ifx_IntIpoMap_u8u8_s8((Xin),(Yin),(Nx),(Ny),(X),(Y),(Val))
#define SrvX_IpoMap_U8U8_U16(Xin,Yin,Nx,Ny,X,Y,Val)                                 Ifx_IntIpoMap_u8u8_u16((Xin),(Yin),(Nx),(Ny),(X),(Y),(Val))
#define SrvX_IpoMap_U8U8_U8(Xin,Yin,Nx,Ny,X,Y,Val)                                  Ifx_IntIpoMap_u8u8_u8((Xin),(Yin),(Nx),(Ny),(X),(Y),(Val))
#define SrvX_LkUpCurve_S16_S16(Xin,N,X,Val)                                         Ifx_IntLkUpCur_s16_s16((Xin),(N),(X),(Val))
#define SrvX_LkUpCurve_S16_S8(Xin,N,X,Val)                                          Ifx_IntLkUpCur_s16_s8((Xin),(N),(X),(Val))
#define SrvX_LkUpCurve_S16_U16(Xin,N,X,Val)                                         Ifx_IntLkUpCur_s16_u16((Xin),(N),(X),(Val))
#define SrvX_LkUpCurve_S16_U8(Xin,N,X,Val)                                          Ifx_IntLkUpCur_s16_u8((Xin),(N),(X),(Val))
#define SrvX_LkUpCurve_S8_S16(Xin,N,X,Val)                                          Ifx_IntLkUpCur_s8_s16((Xin),(N),(X),(Val))
#define SrvX_LkUpCurve_S8_S8(Xin,N,X,Val)                                           Ifx_IntLkUpCur_s8_s8((Xin),(N),(X),(Val))
#define SrvX_LkUpCurve_S8_U16(Xin,N,X,Val)                                          Ifx_IntLkUpCur_s8_u16((Xin),(N),(X),(Val))
#define SrvX_LkUpCurve_S8_U8(Xin,N,X,Val)                                           Ifx_IntLkUpCur_s8_u8((Xin),(N),(X),(Val))
#define SrvX_LkUpCurve_U16_S16(Xin,N,X,Val)                                         Ifx_IntLkUpCur_u16_s16((Xin),(N),(X),(Val))
#define SrvX_LkUpCurve_U16_S8(Xin,N,X,Val)                                          Ifx_IntLkUpCur_u16_s8((Xin),(N),(X),(Val))
#define SrvX_LkUpCurve_U16_U16(Xin,N,X,Val)                                         Ifx_IntLkUpCur_u16_u16((Xin),(N),(X),(Val))
#define SrvX_LkUpCurve_U16_U8(Xin,N,X,Val)                                          Ifx_IntLkUpCur_u16_u8((Xin),(N),(X),(Val))
#define SrvX_LkUpCurve_U8_S16(Xin,N,X,Val)                                          Ifx_IntLkUpCur_u8_s16((Xin),(N),(X),(Val))
#define SrvX_LkUpCurve_U8_S8(Xin,N,X,Val)                                           Ifx_IntLkUpCur_u8_s8((Xin),(N),(X),(Val))
#define SrvX_LkUpCurve_U8_U16(Xin,N,X,Val)                                          Ifx_IntLkUpCur_u8_u16((Xin),(N),(X),(Val))
#define SrvX_LkUpCurve_U8_U8(Xin,N,X,Val)                                           Ifx_IntLkUpCur_u8_u8((Xin),(N),(X),(Val))
#define SrvX_LkUpFixCurve_S16_S16(Xin,N,Val,Offset,Shift)                           Ifx_IntLkUpFixCur_s16_s16((Xin),(N),(Val),(Offset),(Shift))
#define SrvX_LkUpFixCurve_S8_S8(Xin,N,Val,Offset,Shift)                             Ifx_IntLkUpFixCur_s8_s8((Xin),(N),(Val),(Offset),(Shift))
#define SrvX_LkUpFixCurve_U16_U16(Xin,N,Val,Offset,Shift)                           Ifx_IntLkUpFixCur_u16_u16((Xin),(N),(Val),(Offset),(Shift))
#define SrvX_LkUpFixCurve_U8_U8(Xin,N,Val,Offset,Shift)                             Ifx_IntLkUpFixCur_u8_u8((Xin),(N),(Val),(Offset),(Shift))
#define SrvX_LkUpFixCurveI_S16_S16(Xin,N,Val,Offset,Intv)                           Ifx_IntLkUpFixICur_s16_s16((Xin),(N),(Val),(Offset),(Intv))
#define SrvX_LkUpFixCurveI_S8_S8(Xin,N,Val,Offset,Intv)                             Ifx_IntLkUpFixICur_s8_s8((Xin),(N),(Val),(Offset),(Intv))
#define SrvX_LkUpFixCurveI_U16_U16(Xin,N,Val,Offset,Intv)                           Ifx_IntLkUpFixICur_u16_u16((Xin),(N),(Val),(Offset),(Intv))
#define SrvX_LkUpFixCurveI_U8_U8(Xin,N,Val,Offset,Intv)                             Ifx_IntLkUpFixICur_u8_u8((Xin),(N),(Val),(Offset),(Intv))
#define SrvX_LkUpFixMap_S16S16_S16(Xin,Yin,Nx,Ny,Val,OffsetX,ShiftX,OffsetY,ShiftY) Ifx_IntLkUpFixMap_s16s16_s16((Xin),(Yin),(Nx),(Ny),(Val),(OffsetX),(ShiftX),(OffsetY),(ShiftY))
#define SrvX_LkUpFixMap_S8S8_S8(Xin,Yin,Nx,Ny,Val,OffsetX,ShiftX,OffsetY,ShiftY)    Ifx_IntLkUpFixMap_s8s8_s8((Xin),(Yin),(Nx),(Ny),(Val),(OffsetX),(ShiftX),(OffsetY),(ShiftY))
#define SrvX_LkUpFixMap_U16U16_U16(Xin,Yin,Nx,Ny,Val,OffsetX,ShiftX,OffsetY,ShiftY) Ifx_IntLkUpFixMap_u16u16_u16((Xin),(Yin),(Nx),(Ny),(Val),(OffsetX),(ShiftX),(OffsetY),(ShiftY))
#define SrvX_LkUpFixMap_U8U8_U8(Xin,Yin,Nx,Ny,Val,OffsetX,ShiftX,OffsetY,ShiftY)    Ifx_IntLkUpFixMap_u8u8_u8((Xin),(Yin),(Nx),(Ny),(Val),(OffsetX),(ShiftX),(OffsetY),(ShiftY))
#define SrvX_LkUpFixMapI_S16S16_S16(Xin,Yin,Nx,Ny,Val,OffsetX,IntvX,OffsetY,IntvY)  Ifx_IntLkUpFixIMap_s16s16_s16((Xin),(Yin),(Nx),(Ny),(Val),(OffsetX),(IntvX),(OffsetY),(IntvY))
#define SrvX_LkUpFixMapI_S8S8_S8(Xin,Yin,Nx,Ny,Val,OffsetX,IntvX,OffsetY,IntvY)     Ifx_IntLkUpFixIMap_s8s8_s8((Xin),(Yin),(Nx),(Ny),(Val),(OffsetX),(IntvX),(OffsetY),(IntvY))
#define SrvX_LkUpFixMapI_U16U16_U16(Xin,Yin,Nx,Ny,Val,OffsetX,IntvX,OffsetY,IntvY)  Ifx_IntLkUpFixIMap_u16u16_u16((Xin),(Yin),(Nx),(Ny),(Val),(OffsetX),(IntvX),(OffsetY),(IntvY))
#define SrvX_LkUpFixMapI_U8U8_U8(Xin,Yin,Nx,Ny,Val,OffsetX,IntvX,OffsetY,IntvY)     Ifx_IntLkUpFixIMap_u8u8_u8((Xin),(Yin),(Nx),(Ny),(Val),(OffsetX),(IntvX),(OffsetY),(IntvY))

#define SrvX_PCalc(X0,State,Kp)                                                     Efx_PCalc((X0),(State),(Kp))
#define SrvX_POut_S16(State)                                                        Efx_POut_s16((State))
#define SrvX_POut_S8(State)                                                         Efx_POut_s8((State))
#define SrvX_PSetState(State,Y0)                                                    Efx_PSetState((State),(Y0))

/*
 ***********************************************************************************************************************
 *
 * Mapping of Macros to Inline Functions... To Enforce parameter Type Validation.
 *
 ***********************************************************************************************************************
*/
LOCAL_INLINE sint16 SrvX_LkUpMap_S16S16_S16(sint16 Xin_s16, sint16 Yin_s16, sint16 Nx_s16, sint16 Ny_s16,
        const sint16 *X_pcs16, const sint16 *Y_pcs16, const sint16 *Val_pcs16)
{
    return (Ifx_IntLkUpBaseMap_s16s16_s16(Xin_s16,Yin_s16,Nx_s16,Ny_s16,X_pcs16,Y_pcs16,Val_pcs16));
}

LOCAL_INLINE sint8 SrvX_LkUpMap_S8S8_S8(sint8 Xin_s8, sint8 Yin_s8, sint8 Nx_s8, sint8 Ny_s8,
        const sint8 *X_pcs8, const sint8 *Y_pcs8, const sint8 *Val_pcs8)
{
    return (Ifx_IntLkUpBaseMap_s8s8_s8(Xin_s8,Yin_s8,Nx_s8,Ny_s8,X_pcs8,Y_pcs8,Val_pcs8));
}

LOCAL_INLINE uint16 SrvX_LkUpMap_U16U16_U16(uint16 Xin_u16, uint16 Yin_u16, uint16 Nx_u16, uint16 Ny_u16,
        const uint16 *X_pcu16, const uint16 *Y_pcu16, const uint16 *Val_pcu16)
{
    return (Ifx_IntLkUpBaseMap_u16u16_u16(Xin_u16,Yin_u16,Nx_u16,Ny_u16,X_pcu16,Y_pcu16,Val_pcu16));
}

LOCAL_INLINE uint8 SrvX_LkUpMap_U8U8_U8(uint8 Xin_u8, uint8 Yin_u8, uint8 Nx_u8, uint8 Ny_u8,
        const uint8 *X_pcu8, const uint8 *Y_pcu8, const uint8 *Val_pcu8)
{
    return (Ifx_IntLkUpBaseMap_u8u8_u8(Xin_u8,Yin_u8,Nx_u8,Ny_u8,X_pcu8,Y_pcu8,Val_pcu8));
}

LOCAL_INLINE sint8 SrvX_LkUpNearMap_S8S8_S8(sint8 Xin_s8, sint8 Yin_s8, sint8 Nx_s8, sint8 Ny_s8,
        const sint8 *X_pcs8, const sint8 *Y_pcs8, const sint8 *Val_pcs8)
{
    return (Ifx_IntLkUpMap_s8s8_s8(Xin_s8,Yin_s8,Nx_s8,Ny_s8,X_pcs8,Y_pcs8,Val_pcs8));
}

LOCAL_INLINE sint16 SrvX_LkUpNearMap_S16S16_S16(sint16 Xin_s16, sint16 Yin_s16, sint16 Nx_s16, sint16 Ny_s16,
        const sint16 *X_pcs16, const sint16 *Y_pcs16, const sint16 *Val_pcs16)
{
    return (Ifx_IntLkUpMap_s16s16_s16(Xin_s16,Yin_s16,Nx_s16,Ny_s16,X_pcs16,Y_pcs16,Val_pcs16));
}

LOCAL_INLINE uint8 SrvX_LkUpNearMap_U8U8_U8(uint8 Xin_u8, uint8 Yin_u8, uint8 Nx_u8, uint8 Ny_u8,
        const uint8 *X_pcu8, const uint8 *Y_pcu8, const uint8 *Val_pcu8)
{
    return (Ifx_IntLkUpMap_u8u8_u8(Xin_u8,Yin_u8,Nx_u8,Ny_u8,X_pcu8,Y_pcu8,Val_pcu8));
}

LOCAL_INLINE uint16 SrvX_LkUpNearMap_U16U16_U16(uint16 Xin_u16, uint16 Yin_u16, uint16 Nx_u16, uint16 Ny_u16,
        const uint16 *X_pcu16, const uint16 *Y_pcu16, const uint16 *Val_pcu16)
{
    return (Ifx_IntLkUpMap_u16u16_u16(Xin_u16,Yin_u16,Nx_u16,Ny_u16,X_pcu16,Y_pcu16,Val_pcu16));
}


LOCAL_INLINE void SrvX_CtrlPT1SetState(SrvX_StatePT1_t *const State_cpst, sint32 X1_s32, sint16 Y1_s16)
{
	Efx_PT1SetState((Efx_StatePT1_Type* const)(void* const)(State_cpst),(X1_s32),(Y1_s16));
}

LOCAL_INLINE void SrvX_CtrlSetLimit(SrvX_Limits_t *const Limits_cpst, sint32 Min_s32, sint32 Max_s32)
{
	Efx_CtrlSetLimit((Efx_Limits_Type* const)(void* const)(Limits_cpst),(Min_s32),(Max_s32));
}

LOCAL_INLINE void SrvX_DT1Typ1Calc(sint32 X0_s32, SrvX_StateDT1Typ1_t *const State_cpst, sint32 Kd_s32, sint32 TeQ_s32, sint32 dT_s32)
{
	Efx_DT1Typ1Calc(X0_s32,(Efx_StateDT1Typ1_Type* const)(void* const)(State_cpst),Kd_s32,TeQ_s32,dT_s32);
}

LOCAL_INLINE sint16 SrvX_DT1Typ1Out_S16(const SrvX_StateDT1Typ1_t *const State_cpcst)
{
	return(Efx_DT1Typ1Out_s16((const Efx_StateDT1Typ1_Type* const)(const void* const)(State_cpcst)));
}

LOCAL_INLINE sint8 SrvX_DT1Typ1Out_S8(const SrvX_StateDT1Typ1_t *const State_cpcst)
{
	return(Efx_DT1Typ1Out_s8((const Efx_StateDT1Typ1_Type* const)(const void* const)(State_cpcst)));
}

LOCAL_INLINE void SrvX_DT1Typ1SetState(SrvX_StateDT1Typ1_t *const State_cpst , sint32 X1_s32, sint32 X2_s32, sint16 Y1_s16)
{
	Efx_DT1Typ1SetState((Efx_StateDT1Typ1_Type* const)(void* const)(State_cpst),(X1_s32),(X2_s32),(Y1_s16));
}

LOCAL_INLINE void SrvX_DT1Typ2Calc(sint32 X0_s32, SrvX_StateDT1Typ2_t *const State_cpst, sint32 Kd_s32, sint32 TeQ_s32, sint32 dT_s32)
{
	Efx_DT1Typ2Calc((X0_s32),(Efx_StateDT1Typ2_Type* const)(void* const)(State_cpst),(Kd_s32),(TeQ_s32),(dT_s32));
}

LOCAL_INLINE sint16 SrvX_DT1Typ2Out_S16(const SrvX_StateDT1Typ2_t *const State_cpcst)
{
	return(Efx_DT1Typ2Out_s16((const Efx_StateDT1Typ2_Type* const)(const void* const)(State_cpcst)));
}

LOCAL_INLINE sint8 SrvX_DT1Typ2Out_S8(const SrvX_StateDT1Typ2_t *const State_cpcst)
{
	return(Efx_DT1Typ2Out_s8((const Efx_StateDT1Typ2_Type* const)(const void* const)(State_cpcst)));
}

LOCAL_INLINE void SrvX_DT1Typ2SetState(SrvX_StateDT1Typ2_t *const State_cpst , sint32 X1_s32, sint16 Y1_s16)
{
	Efx_DT1Typ2SetState((Efx_StateDT1Typ2_Type* const)(void* const)(State_cpst),(X1_s32),(Y1_s16));
}

LOCAL_INLINE void SrvX_ICalc(sint32 X0_s32, SrvX_StateI_t *const State_cpst, sint32 Ki_s32, sint32 dT_s32)
{
	Efx_ICalc((X0_s32),(Efx_StateI_Type* const)(void* const)(State_cpst),(Ki_s32),(dT_s32));
}

LOCAL_INLINE void SrvX_ILimCalc(sint32 X0_s32, SrvX_StateI_t *const State_cpst, sint32 Ki_s32,const SrvX_Limits_t *const Limits_cpcst, sint32 dT_s32)
{
	Efx_ILimCalc((X0_s32),(Efx_StateI_Type* const)(void* const)(State_cpst),(Ki_s32),(const Efx_Limits_Type* const)(const void* const)(Limits_cpcst),(dT_s32));
}

LOCAL_INLINE sint16 SrvX_IOut_S16(const SrvX_StateI_t *const State_cpcst)
{
	return(Efx_IOut_s16((const Efx_StateI_Type* const)(const void* const)(State_cpcst)));
}

LOCAL_INLINE sint8  SrvX_IOut_S8(const SrvX_StateI_t *const State_cpcst)
{
	return(Efx_IOut_s8((const Efx_StateI_Type* const)(const void* const)(State_cpcst)));
}

LOCAL_INLINE sint16 SrvX_IpoCurveGroup_S16(const SrvX_SearchResultU16_t* const SRes_cpcst, const sint16 *Val_pcs16)
{
	return(Ifx_IpoCur_s16((const Ifx_DPResultU16_Type* const)(const void* const)(SRes_cpcst),(Val_pcs16)));
}

LOCAL_INLINE sint8 SrvX_IpoCurveGroup_S8(const SrvX_SearchResultU16_t* const SRes_cpcst, const sint8 *Val_pcs8)
{
	return(Ifx_IpoCur_s8((const Ifx_DPResultU16_Type* const)(const void* const)(SRes_cpcst),(Val_pcs8)));
}

LOCAL_INLINE uint16 SrvX_IpoCurveGroup_U16(const SrvX_SearchResultU16_t* const SRes_cpcst, const uint16 *Val_pcu16)
{
	return(Ifx_IpoCur_u16((const Ifx_DPResultU16_Type* const)(const void* const)(SRes_cpcst),(Val_pcu16)));
}

LOCAL_INLINE uint8 SrvX_IpoCurveGroup_U8(const SrvX_SearchResultU16_t* const SRes_cpcst, const uint8 *Val_pcu8)
{
	return(Ifx_IpoCur_u8((const Ifx_DPResultU16_Type* const)(const void* const)(SRes_cpcst),(Val_pcu8)));
}

LOCAL_INLINE sint16 SrvX_IpoMapGroup_S16(const SrvX_SearchResultU16_t* const SResX_cpcst, const SrvX_SearchResultU16_t* const SResY_cpcst, uint16 N_u16, const sint16 *Val_pcs16)
{
	return(Ifx_IpoMap_s16((const Ifx_DPResultU16_Type* const)(const void* const)(SResX_cpcst),(const Ifx_DPResultU16_Type* const)(const void* const)(SResY_cpcst),(N_u16),(Val_pcs16)));
}

LOCAL_INLINE sint8 SrvX_IpoMapGroup_S8(const SrvX_SearchResultU16_t* const SResX_cpcst, const SrvX_SearchResultU16_t* const SResY_cpcst, uint16 N_u16, const sint8 *Val_pcs8)
{
	return(Ifx_IpoMap_s8((const Ifx_DPResultU16_Type* const)(const void* const)(SResX_cpcst),(const Ifx_DPResultU16_Type* const)(const void* const)(SResY_cpcst),(N_u16),(Val_pcs8)));
}

LOCAL_INLINE uint16 SrvX_IpoMapGroup_U16(const SrvX_SearchResultU16_t* const SResX_cpcst, const SrvX_SearchResultU16_t* const SResY_cpcst, uint16 N_u16, const uint16 *Val_pcu16)
{
	return(Ifx_IpoMap_u16((const Ifx_DPResultU16_Type* const)(const void* const)(SResX_cpcst),(const Ifx_DPResultU16_Type* const)(const void* const)(SResY_cpcst),(N_u16),(Val_pcu16)));
}

LOCAL_INLINE uint8 SrvX_IpoMapGroup_U8(const SrvX_SearchResultU16_t* const SResX_cpcst, const SrvX_SearchResultU16_t* const SResY_cpcst, uint16 N_u16, const uint8 *Val_pcu8)
{
	return(Ifx_IpoMap_u8((const Ifx_DPResultU16_Type* const)(const void* const)(SResX_cpcst),(const Ifx_DPResultU16_Type* const)(const void* const)(SResY_cpcst),(N_u16),(Val_pcu8)));
}

LOCAL_INLINE void SrvX_ISetState(SrvX_StateI_t *const State_cpst, sint32 X1_s32, sint16 Y1_s16)
{
	Efx_ISetState((Efx_StateI_Type* const)(void* const)(State_cpst),(X1_s32),(Y1_s16));
}

LOCAL_INLINE sint16 SrvX_LkUpCurveGroup_S16(const SrvX_SearchResultU16_t* const SRes_cpcst, const sint16 *Val_pcs16)
{
	return(Ifx_LkUpCur_s16((const Ifx_DPResultU16_Type* const)(const void* const)(SRes_cpcst),(Val_pcs16)));
}

LOCAL_INLINE sint8 SrvX_LkUpCurveGroup_S8(const SrvX_SearchResultU16_t* const SRes_cpcst, const sint8 *Val_pcs8)
{
	return(Ifx_LkUpCur_s8((const Ifx_DPResultU16_Type* const)(const void* const)(SRes_cpcst),(Val_pcs8)));
}

LOCAL_INLINE uint16 SrvX_LkUpCurveGroup_U16(const SrvX_SearchResultU16_t* const SRes_cpcst, const uint16 *Val_pcu16)
{
	return(Ifx_LkUpCur_u16((const Ifx_DPResultU16_Type* const)(const void* const)(SRes_cpcst),(Val_pcu16)));
}

LOCAL_INLINE uint8 SrvX_LkUpCurveGroup_U8(const SrvX_SearchResultU16_t* const SRes_cpcst, const uint8 *Val_pcu8)
{
	return(Ifx_LkUpCur_u8((const Ifx_DPResultU16_Type* const)(const void* const)(SRes_cpcst),(Val_pcu8)));
}

LOCAL_INLINE sint16 SrvX_LkUpNearMapGroup_S16(const SrvX_SearchResultU16_t* const SResX_cpcst, const SrvX_SearchResultU16_t* const SResY_cpcst, uint16 N_u16, const sint16 *Val_pcs16)
{
	return(Ifx_LkUpMap_s16((const Ifx_DPResultU16_Type* const)(const void* const)(SResX_cpcst),(const Ifx_DPResultU16_Type* const)(const void* const)(SResY_cpcst),(N_u16),(Val_pcs16)));
}

LOCAL_INLINE sint8 SrvX_LkUpNearMapGroup_S8(const SrvX_SearchResultU16_t* const SResX_cpcst, const SrvX_SearchResultU16_t* const SResY_cpcst, uint16 N_u16, const sint8 *Val_pcs8)
{
	return(Ifx_LkUpMap_s8((const Ifx_DPResultU16_Type* const)(const void* const)(SResX_cpcst),(const Ifx_DPResultU16_Type* const)(const void* const)(SResY_cpcst),(N_u16),(Val_pcs8)));
}

LOCAL_INLINE uint16 SrvX_LkUpNearMapGroup_U16(const SrvX_SearchResultU16_t* const SResX_cpcst, const SrvX_SearchResultU16_t* const SResY_cpcst, uint16 N_u16, const uint16 *Val_pcu16)
{
	return(Ifx_LkUpMap_u16((const Ifx_DPResultU16_Type* const)(const void* const)(SResX_cpcst),(const Ifx_DPResultU16_Type* const)(const void* const)(SResY_cpcst),(N_u16),(Val_pcu16)));
}

LOCAL_INLINE uint8 SrvX_LkUpNearMapGroup_U8(const SrvX_SearchResultU16_t* const SResX_cpcst, const SrvX_SearchResultU16_t* const SResY_cpcst, uint16 N_u16, const uint8 *Val_pcu8)
{
	return(Ifx_LkUpMap_u8((const Ifx_DPResultU16_Type* const)(const void* const)(SResX_cpcst),(const Ifx_DPResultU16_Type* const)(const void* const)(SResY_cpcst),(N_u16),(Val_pcu8)));
}

LOCAL_INLINE sint16 SrvX_LkUpMapGroup_S16(const SrvX_SearchResultU16_t* const SResX_cpcst, const SrvX_SearchResultU16_t* const SResY_cpcst, uint16 N_u16, const sint16 *Val_pcs16)
{
    return(Ifx_LkUpBaseMap_s16((const Ifx_DPResultU16_Type* const)(const void* const)(SResX_cpcst),(const Ifx_DPResultU16_Type* const)(const void* const)(SResY_cpcst),(N_u16),(Val_pcs16)));
}

LOCAL_INLINE sint8 SrvX_LkUpMapGroup_S8(const SrvX_SearchResultU16_t* const SResX_cpcst, const SrvX_SearchResultU16_t* const SResY_cpcst, uint16 N_u16, const sint8 *Val_pcs8)
{
    return(Ifx_LkUpBaseMap_s8((const Ifx_DPResultU16_Type* const)(const void* const)(SResX_cpcst),(const Ifx_DPResultU16_Type* const)(const void* const)(SResY_cpcst),(N_u16),(Val_pcs8)));
}

LOCAL_INLINE uint16 SrvX_LkUpMapGroup_U16(const SrvX_SearchResultU16_t* const SResX_cpcst, const SrvX_SearchResultU16_t* const SResY_cpcst, uint16 N_u16, const uint16 *Val_pcu16)
{
    return(Ifx_LkUpBaseMap_u16((const Ifx_DPResultU16_Type* const)(const void* const)(SResX_cpcst),(const Ifx_DPResultU16_Type* const)(const void* const)(SResY_cpcst),(N_u16),(Val_pcu16)));
}

LOCAL_INLINE uint8 SrvX_LkUpMapGroup_U8(const SrvX_SearchResultU16_t* const SResX_cpcst, const SrvX_SearchResultU16_t* const SResY_cpcst, uint16 N_u16, const uint8 *Val_pcu8)
{
    return(Ifx_LkUpBaseMap_u8((const Ifx_DPResultU16_Type* const)(const void* const)(SResX_cpcst),(const Ifx_DPResultU16_Type* const)(const void* const)(SResY_cpcst),(N_u16),(Val_pcu8)));
}



LOCAL_INLINE void SrvX_PDCalc(sint32 X0_s32, SrvX_StatePD_t *const State_cpst, const SrvX_ParamPD_t *const Param_cpcst, sint32 dT_s32)
{
	Efx_PDCalc((X0_s32),(Efx_StatePD_Type* const)(void* const)(State_cpst),(const Efx_ParamPD_Type* const)(const void* const)(Param_cpcst),(dT_s32));
}

LOCAL_INLINE sint16 SrvX_PDOut_S16(const SrvX_StatePD_t *const State_cpcst)
{
	return(Efx_PDOut_s16((const Efx_StatePD_Type* const)(const void* const)(State_cpcst)));
}

LOCAL_INLINE sint8 SrvX_PDOut_S8(const SrvX_StatePD_t *const State_cpcst)
{
	return(Efx_PDOut_s8((const Efx_StatePD_Type* const)(const void* const)(State_cpcst)));
}


LOCAL_INLINE void SrvX_PDSetParam (SrvX_ParamPD_t *const Param_cpst, sint32 Kp_s32, sint32 Tv_s32)
{
	Efx_PDSetParam((Efx_ParamPD_Type* const)(void* const)(Param_cpst),(Kp_s32),(Tv_s32));
}


LOCAL_INLINE void SrvX_PDSetState (SrvX_StatePD_t *const State_cpst, sint32 X1_s32, sint16 Y1_s16)
{
	Efx_PDSetState((Efx_StatePD_Type* const)(void* const)(State_cpst),(X1_s32),(Y1_s16));
}


LOCAL_INLINE void SrvX_PIDLimTyp1Calc(sint32 X0_s32, SrvX_StatePID_t *const State_cpst, const SrvX_ParamPID_t *const Param_cpcst,
                                const SrvX_Limits_t *const Limits_cpcst, sint32 dT_s32)
{
	Efx_PIDTyp1LimCalc((X0_s32),(Efx_StatePID_Type* const)(void* const)(State_cpst),(const Efx_ParamPID_Type* const)(const void* const)(Param_cpcst),(const Efx_Limits_Type* const)(const void* const)(Limits_cpcst),(dT_s32));
}


LOCAL_INLINE void SrvX_PIDLimTyp2Calc(sint32 X0_s32, SrvX_StatePID_t *const State_cpst, const SrvX_ParamPID_t *const Param_cpcst,
                                const SrvX_Limits_t *const Limits_cpcst, sint32 dT_s32)
{
	Efx_PIDTyp2LimCalc((X0_s32),(Efx_StatePID_Type* const)(void* const)(State_cpst),(const Efx_ParamPID_Type* const)(const void* const)(Param_cpcst),(const Efx_Limits_Type* const)(const void* const)(Limits_cpcst),(dT_s32));
}


LOCAL_INLINE sint16 SrvX_PIDOut_S16(const SrvX_StatePID_t *const State_cpcst)
{
	return(Efx_PIDOut_s16((const Efx_StatePID_Type* const)(const void* const)(State_cpcst)));
}


LOCAL_INLINE sint8  SrvX_PIDOut_S8(const SrvX_StatePID_t *const State_cpcst)
{
	return(Efx_PIDOut_s8((const Efx_StatePID_Type* const)(const void* const)(State_cpcst)));
}


LOCAL_INLINE void SrvX_PIDSetParam(SrvX_ParamPID_t *const Param_cpst, sint32 Kp_s32, sint32 Tv_s32, sint32 Tn_s32)
{
	Efx_PIDSetParam((Efx_ParamPID_Type* const)(void* const)(Param_cpst),(Kp_s32),(Tv_s32),(Tn_s32));
}


LOCAL_INLINE void SrvX_PIDSetState(SrvX_StatePID_t *const State_cpst, sint32 X1_s32, sint32 X2_s32, sint16 Y1_s16)
{
	Efx_PIDSetState((Efx_StatePID_Type* const)(void* const)(State_cpst),(X1_s32),(X2_s32),(Y1_s16));
}


LOCAL_INLINE void SrvX_PIDTyp1Calc(sint32 X0_s32, SrvX_StatePID_t *const State_cpst, const SrvX_ParamPID_t *const Param_cpcst, sint32 dT_s32)
{
	Efx_PIDTyp1Calc((X0_s32),(Efx_StatePID_Type* const)(void* const)(State_cpst),(const Efx_ParamPID_Type* const)(const void* const)(Param_cpcst),(dT_s32));
}


LOCAL_INLINE void SrvX_PIDTyp2Calc   (sint32 X0_s32, SrvX_StatePID_t *const State_cpst, const SrvX_ParamPID_t *const Param_cpcst, sint32 dT_s32)
{
	Efx_PIDTyp2Calc((X0_s32),(Efx_StatePID_Type* const)(void* const)(State_cpst),(const Efx_ParamPID_Type* const)(const void* const)(Param_cpcst),(dT_s32));
}


LOCAL_INLINE void SrvX_PILimTyp1Calc (sint32 X0_s32, SrvX_StatePI_t *const State_cpst, const SrvX_ParamPI_t *const Param_cpcst,
                                const SrvX_Limits_t *const Limits_cpcst, sint32 dT_s32)
{
	Efx_PITyp1LimCalc((X0_s32),(Efx_StatePI_Type* const)(void* const)(State_cpst),(const Efx_ParamPI_Type* const)(const void* const)(Param_cpcst),(const Efx_Limits_Type* const)(const void* const)(Limits_cpcst),(dT_s32));
}


LOCAL_INLINE void SrvX_PILimTyp2Calc (sint32 X0_s32, SrvX_StatePI_t *const State_cpst, const SrvX_ParamPI_t *const Param_cpcst,
                                const SrvX_Limits_t *const Limits_cpcst, sint32 dT_s32)
{
	Efx_PITyp2LimCalc((X0_s32),(Efx_StatePI_Type* const)(void* const)(State_cpst),(const Efx_ParamPI_Type* const)(const void* const)(Param_cpcst),(const Efx_Limits_Type* const)(const void* const)(Limits_cpcst),(dT_s32));
}


LOCAL_INLINE sint16 SrvX_PIOut_S16(const SrvX_StatePI_t *const State_cpcst)
{
	return(Efx_PIOut_s16((const Efx_StatePI_Type* const)(const void* const)(State_cpcst)));
}


LOCAL_INLINE sint8 SrvX_PIOut_S8(const SrvX_StatePI_t *const State_cpcst)
{
	return(Efx_PIOut_s8((const Efx_StatePI_Type* const)(const void* const)(State_cpcst)));
}


LOCAL_INLINE void SrvX_PISetParam (SrvX_ParamPI_t *const Param_cpst, sint32 Kp_s32, sint32 Tn_s32)
{
	Efx_PISetParam((Efx_ParamPI_Type* const)(void* const)(Param_cpst),(Kp_s32),(Tn_s32));
}


LOCAL_INLINE void SrvX_PISetState (SrvX_StatePI_t *const State_cpst, sint32 X1_s32, sint16 Y1_s16)
{
	Efx_PISetState((Efx_StatePI_Type* const)(void* const)(State_cpst),(X1_s32),(Y1_s16));
}


LOCAL_INLINE void SrvX_PITyp1Calc (sint32 X0_s32, SrvX_StatePI_t *const State_cpst, const SrvX_ParamPI_t *const Param_cpcst, sint32 dT_s32)
{
	Efx_PITyp1Calc((X0_s32),(Efx_StatePI_Type* const)(void* const)(State_cpst),(const Efx_ParamPI_Type* const)(const void* const)(Param_cpcst),(dT_s32));
}


LOCAL_INLINE void SrvX_PITyp2Calc(sint32 X0_s32, SrvX_StatePI_t *const State_cpst, const SrvX_ParamPI_t *const Param_cpcst, sint32 dT_s32)
{
	Efx_PITyp2Calc((X0_s32),(Efx_StatePI_Type* const)(void* const)(State_cpst),(const Efx_ParamPI_Type* const)(const void* const)(Param_cpcst),(dT_s32));
}


LOCAL_INLINE void SrvX_PT1Calc (sint32 X0_s32, SrvX_StatePT1_t *const State_cpst, sint32 Kp_s32, sint32 TeQ_s32)
{
	Efx_PT1Calc((X0_s32),(Efx_StatePT1_Type* const)(void* const)(State_cpst),(Kp_s32),(TeQ_s32));
}


LOCAL_INLINE sint16 SrvX_PT1Out_S16(const SrvX_StatePT1_t *const State_cpcst)
{
	return(Efx_PT1Out_s16((const Efx_StatePT1_Type* const)(const void* const)(State_cpcst)));
}


LOCAL_INLINE sint8 SrvX_PT1Out_S8(const SrvX_StatePT1_t *const State_cpcst)
{
	return(Efx_PT1Out_s8((const Efx_StatePT1_Type* const)(const void* const)(State_cpcst)));
}


LOCAL_INLINE void SrvX_RampCalc(sint32 X_s32, SrvX_StateRamp_t* const State_cpst,
                              const SrvX_ParamRamp_t * const Param_cpcst, sint32 dT_s32)
{
	Efx_RampCalc((X_s32),(Efx_StateRamp_Type* const)(void* const)(State_cpst),(const Efx_ParamRamp_Type* const)(const void* const)(Param_cpcst),(dT_s32));
}


LOCAL_INLINE void SrvX_RampCalcJump(sint32 X_s32, SrvX_StateRamp_t* const State_cpst)
{
	Efx_RampCalcJump((X_s32),(Efx_StateRamp_Type* const)(void* const)(State_cpst));
}


LOCAL_INLINE sint32 SrvX_RampCalcSwitch_S32(sint32 Xa_s32, sint32 Xb_s32, bool Switch_b,
                                          SrvX_StateRamp_t * const State_cpst)
{
	return(Efx_RampCalcSwitch_s32((Xa_s32),(Xb_s32),(Switch_b),(Efx_StateRamp_Type* const)(void* const)(State_cpst)));
}


LOCAL_INLINE bool SrvX_RampCheckActivity(SrvX_StateRamp_t* const State_cpcst)
{
	return(Efx_RampCheckActivity((Efx_StateRamp_Type* const)(void* const)(State_cpcst)));
}


LOCAL_INLINE bool SrvX_RampGetSwitchPos(SrvX_StateRamp_t* const State_cpcst)
{
	return(Efx_RampGetSwitchPos((Efx_StateRamp_Type* const)(void* const)(State_cpcst)));
}


LOCAL_INLINE void SrvX_RampInitState(SrvX_StateRamp_t* const State_cpst, sint32 Val_s32)
{
	Efx_RampInitState((Efx_StateRamp_Type* const)(void* const)(State_cpst),(Val_s32));
}


LOCAL_INLINE sint32 SrvX_RampOut_S32(const SrvX_StateRamp_t* const State_cpst)
{
	return(Efx_RampOut_s32((const Efx_StateRamp_Type* const)(const void* const)(State_cpst)));
}


LOCAL_INLINE void SrvX_RampSetParam(SrvX_ParamRamp_t* const Param_pcst, uint32 SlopeValPos_u32, uint32 SlopeValNeg_u32)
{
	Efx_RampSetParam((Efx_ParamRamp_Type* const)(void* const)(Param_pcst),(SlopeValPos_u32),(SlopeValNeg_u32));
}


LOCAL_INLINE void SrvX_SearchDistr_S16(SrvX_SearchResultU16_t* const SRes_cpst, sint16 Xin_s16, sint16 N_s16, const sint16* X_pcs16)
{
	Ifx_DPSearch_s16((Ifx_DPResultU16_Type* const)(void* const)(SRes_cpst),(Xin_s16),(N_s16),(X_pcs16));
}


LOCAL_INLINE void SrvX_SearchDistr_S8(SrvX_SearchResultU16_t* const SRes_cpst, sint8 Xin_s8, sint8 N_s8, const sint8* X_pcs8)
{
	Ifx_DPSearch_s8((Ifx_DPResultU16_Type* const)(void* const)(SRes_cpst),(Xin_s8),(N_s8),(X_pcs8));
}


LOCAL_INLINE void SrvX_SearchDistr_U16(SrvX_SearchResultU16_t* const SRes_cpst, uint16 Xin_u16, uint16 N_u16, const uint16* X_pcu16)
{
	Ifx_DPSearch_u16((Ifx_DPResultU16_Type* const)(void* const)(SRes_cpst),(Xin_u16),(N_u16),(X_pcu16));
}


LOCAL_INLINE void SrvX_SearchDistr_U8(SrvX_SearchResultU16_t* const SRes_cpst, uint8 Xin_u8, uint8 N_u8, const uint8* X_pcu8)
{
	Ifx_DPSearch_u8((Ifx_DPResultU16_Type* const)(void* const) (SRes_cpst),(Xin_u8),(N_u8),(X_pcu8));
}

/* _SRVX_AUTOSAR_H */
#endif

