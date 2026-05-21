/*
********************************************************************************************************************** 
*
* COPYRIGHT RESERVED, 2016 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
********************************************************************************************************************** 
*/

#ifndef IFX_CFG_H
#define IFX_CFG_H

/*
 **********************************************************************************************************************
 * GetVersionInfo
 **********************************************************************************************************************
 */

/* Availability and activity of GetVersionInfo function */
#define IFX_VERSIONINFOAPI           STD_ON

/*
 **********************************************************************************************************************
 * Memory Configuration
 **********************************************************************************************************************
 */

/* Macro for code location           */
/* Do not change these macros        */
#define IFX_CFG_LOCATION_NORMAL      1
#define IFX_CFG_LOCATION_FAST        2
#define IFX_CFG_LOCATION_SLOW        3
#define IFX_CFG_LOCATION_INLINE      4

/*
 **********************************************************************************************************************
 * Switches for Optimizations 
 **********************************************************************************************************************
 */

/* Defines for optimization switches */
/* Do not change these macros        */
#define IFX_CFG_NOOPTIMIZATION       0
#define IFX_CFG_TCCOMMON             1
#define IFX_CFG_TC27XX               2
#define IFX_CFG_MPCCOMMON            3
#define IFX_CFG_MPCCUT2              4

/* Activation of specific optimization */
#define IFX_CFG_OPTIMIZATION          IFX_CFG_TC27XX

/*********************************************************************************************************************/

/* Modification of location of services                              */
/* values:     IFX_CFG_LOCATION_NORMAL                               */
/*                                 -  Location in normal flash       */
/*             IFX_CFG_LOCATION_FAST                                 */
/*                                 -  Location in fast flash         */
/*             IFX_CFG_LOCATION_SLOW                                 */
/*                                 -  Location in slow flash         */
/*             IFX_CFG_LOCATION_INLINE                               */
/*                                 -  Service is inlined             */

#define IFX_CFG_DPSEARCH_S16_LOCATION                      IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_DPSEARCH_S8_LOCATION                       IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_DPSEARCH_U16_LOCATION                      IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_DPSEARCH_U8_LOCATION                       IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOCUR_S16_S16_LOCATION                 IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOCUR_S16_S8_LOCATION                  IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOCUR_S16_U16_LOCATION                 IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOCUR_S16_U8_LOCATION                  IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOCUR_S8_S16_LOCATION                  IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOCUR_S8_S8_LOCATION                   IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOCUR_S8_U16_LOCATION                  IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOCUR_S8_U8_LOCATION                   IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOCUR_U16_S16_LOCATION                 IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOCUR_U16_S8_LOCATION                  IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOCUR_U16_U16_LOCATION                 IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOCUR_U16_U8_LOCATION                  IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOCUR_U8_S16_LOCATION                  IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOCUR_U8_S8_LOCATION                   IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOCUR_U8_U16_LOCATION                  IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOCUR_U8_U8_LOCATION                   IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOFIXCUR_S16_S16_LOCATION              IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOFIXCUR_S8_S8_LOCATION                IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOFIXCUR_U16_U16_LOCATION              IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOFIXCUR_U8_U8_LOCATION                IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOFIXICUR_S16_S16_LOCATION             IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOFIXICUR_S8_S8_LOCATION               IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOFIXICUR_U16_U16_LOCATION             IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOFIXICUR_U8_U8_LOCATION               IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOFIXIMAP_S16S16_S16_LOCATION          IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOFIXIMAP_S8S8_S8_LOCATION             IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOFIXIMAP_U16U16_U16_LOCATION          IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOFIXIMAP_U8U8_U8_LOCATION             IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOFIXMAP_S16S16_S16_LOCATION           IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOFIXMAP_S8S8_S8_LOCATION              IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOFIXMAP_U16U16_U16_LOCATION           IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOFIXMAP_U8U8_U8_LOCATION              IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOMAP_S16S16_S16_LOCATION              IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOMAP_S16S16_S8_LOCATION               IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOMAP_S16S16_U16_LOCATION              IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOMAP_S16S16_U8_LOCATION               IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOMAP_S16S8_S16_LOCATION               IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOMAP_S16S8_S8_LOCATION                IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOMAP_S16S8_U16_LOCATION               IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOMAP_S16S8_U8_LOCATION                IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOMAP_S16U8_S16_LOCATION               IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOMAP_S16U8_S8_LOCATION                IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOMAP_S16U8_U16_LOCATION               IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOMAP_S16U8_U8_LOCATION                IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOMAP_S8S8_S16_LOCATION                IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOMAP_S8S8_S8_LOCATION                 IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOMAP_S8S8_U16_LOCATION                IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOMAP_S8S8_U8_LOCATION                 IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOMAP_U16S16_S16_LOCATION              IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOMAP_U16S16_S8_LOCATION               IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOMAP_U16S16_U16_LOCATION              IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOMAP_U16S16_U8_LOCATION               IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOMAP_U16S8_S16_LOCATION               IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOMAP_U16S8_S8_LOCATION                IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOMAP_U16S8_U16_LOCATION               IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOMAP_U16S8_U8_LOCATION                IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOMAP_U16U16_S16_LOCATION              IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOMAP_U16U16_S8_LOCATION               IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOMAP_U16U16_U16_LOCATION              IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOMAP_U16U16_U8_LOCATION               IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOMAP_U16U8_S16_LOCATION               IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOMAP_U16U8_S8_LOCATION                IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOMAP_U16U8_U16_LOCATION               IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOMAP_U16U8_U8_LOCATION                IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOMAP_U8S8_S16_LOCATION                IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOMAP_U8S8_S8_LOCATION                 IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOMAP_U8S8_U16_LOCATION                IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOMAP_U8S8_U8_LOCATION                 IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOMAP_U8U8_S16_LOCATION                IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOMAP_U8U8_S8_LOCATION                 IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOMAP_U8U8_U16_LOCATION                IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTIPOMAP_U8U8_U8_LOCATION                 IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTLKUPBASEMAP_S16S16_S16_LOCATION         IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTLKUPBASEMAP_S8S8_S8_LOCATION            IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTLKUPBASEMAP_U16U16_U16_LOCATION         IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTLKUPBASEMAP_U8U8_U8_LOCATION            IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTLKUPCUR_S16_S16_LOCATION                IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTLKUPCUR_S16_S8_LOCATION                 IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTLKUPCUR_S16_U16_LOCATION                IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTLKUPCUR_S16_U8_LOCATION                 IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTLKUPCUR_S8_S16_LOCATION                 IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTLKUPCUR_S8_S8_LOCATION                  IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTLKUPCUR_S8_U16_LOCATION                 IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTLKUPCUR_S8_U8_LOCATION                  IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTLKUPCUR_U16_S16_LOCATION                IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTLKUPCUR_U16_S8_LOCATION                 IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTLKUPCUR_U16_U16_LOCATION                IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTLKUPCUR_U16_U8_LOCATION                 IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTLKUPCUR_U8_S16_LOCATION                 IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTLKUPCUR_U8_S8_LOCATION                  IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTLKUPCUR_U8_U16_LOCATION                 IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTLKUPCUR_U8_U8_LOCATION                  IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTLKUPFIXBASEMAP_S16S16_S16_LOCATION      IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTLKUPFIXBASEMAP_S8S8_S8_LOCATION         IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTLKUPFIXBASEMAP_U16U16_U16_LOCATION      IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTLKUPFIXBASEMAP_U8U8_U8_LOCATION         IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTLKUPFIXCUR_S16_S16_LOCATION             IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTLKUPFIXCUR_S8_S8_LOCATION               IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTLKUPFIXCUR_U16_U16_LOCATION             IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTLKUPFIXCUR_U8_U8_LOCATION               IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTLKUPFIXIBASEMAP_S16S16_S16_LOCATION     IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTLKUPFIXIBASEMAP_S8S8_S8_LOCATION        IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTLKUPFIXIBASEMAP_U16U16_U16_LOCATION     IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTLKUPFIXIBASEMAP_U8U8_U8_LOCATION        IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTLKUPFIXICUR_S16_S16_LOCATION            IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTLKUPFIXICUR_S8_S8_LOCATION              IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTLKUPFIXICUR_U16_U16_LOCATION            IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTLKUPFIXICUR_U8_U8_LOCATION              IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTLKUPFIXIMAP_S16S16_S16_LOCATION         IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTLKUPFIXIMAP_S8S8_S8_LOCATION            IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTLKUPFIXIMAP_U16U16_U16_LOCATION         IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTLKUPFIXIMAP_U8U8_U8_LOCATION            IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTLKUPFIXMAP_S16S16_S16_LOCATION          IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTLKUPFIXMAP_S8S8_S8_LOCATION             IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTLKUPFIXMAP_U16U16_U16_LOCATION          IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTLKUPFIXMAP_U8U8_U8_LOCATION             IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTLKUPMAP_S16S16_S16_LOCATION             IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTLKUPMAP_S8S8_S8_LOCATION                IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTLKUPMAP_U16U16_U16_LOCATION             IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_INTLKUPMAP_U8U8_U8_LOCATION                IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_IPOCUR_S16_LOCATION                        IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_IPOCUR_S8_LOCATION                         IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_IPOCUR_U16_LOCATION                        IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_IPOCUR_U8_LOCATION                         IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_IPOMAP_S16_LOCATION                        IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_IPOMAP_S8_LOCATION                         IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_IPOMAP_U16_LOCATION                        IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_IPOMAP_U8_LOCATION                         IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_LKUPBASEMAP_S16_LOCATION                   IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_LKUPBASEMAP_S8_LOCATION                    IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_LKUPBASEMAP_U16_LOCATION                   IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_LKUPBASEMAP_U8_LOCATION                    IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_LKUPCUR_S16_LOCATION                       IFX_CFG_LOCATION_INLINE
#define IFX_CFG_LKUPCUR_S8_LOCATION                        IFX_CFG_LOCATION_INLINE
#define IFX_CFG_LKUPCUR_U16_LOCATION                       IFX_CFG_LOCATION_INLINE
#define IFX_CFG_LKUPCUR_U8_LOCATION                        IFX_CFG_LOCATION_INLINE
#define IFX_CFG_LKUPMAP_S16_LOCATION                       IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_LKUPMAP_S8_LOCATION                        IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_LKUPMAP_U16_LOCATION                       IFX_CFG_LOCATION_NORMAL
#define IFX_CFG_LKUPMAP_U8_LOCATION                        IFX_CFG_LOCATION_NORMAL

/*
 **********************************************************************************************************************
 * Implementation
 **********************************************************************************************************************
 */

/* Patch to speed up the run of QAC tool */
#if (!defined(__QACDF__) || (defined(__QACDF__) && defined(__SRVLIBS__)))

/* Normal code section ***********************************************************************************************/

#define IFX_START_SEC_CODE
#include "Ifx_MemMap.h"
    extern void Ifx_DPSearch_s16(Ifx_DPResultU16_Type* const dpResult, sint16 Xin, sint16 N, const sint16* X_array);
    extern void Ifx_DPSearch_s8(Ifx_DPResultU16_Type* const dpResult, sint8 Xin, sint8 N, const sint8*  X_array);
    extern void Ifx_DPSearch_u16(Ifx_DPResultU16_Type* const dpResult, uint16 Xin, uint16 N, const uint16* X_array);
    extern void Ifx_DPSearch_u8(Ifx_DPResultU16_Type* const dpResult, uint8 Xin, uint8 N, const uint8*  X_array);
    extern sint16 Ifx_IntIpoCur_s16_s16(sint16 Xin, sint16 N, const sint16* X_array, const sint16* Val_array);
    extern sint8 Ifx_IntIpoCur_s16_s8(sint16 Xin, sint16 N, const sint16* X_array, const sint8* Val_array);
    extern uint16 Ifx_IntIpoCur_s16_u16(sint16 Xin, sint16 N, const sint16* X_array, const uint16* Val_array);
    extern uint8 Ifx_IntIpoCur_s16_u8(sint16 Xin, sint16 N, const sint16* X_array, const uint8* Val_array);
    extern sint16 Ifx_IntIpoCur_s8_s16(sint8 Xin, sint8 N, const sint8* X_array, const sint16* Val_array);
    extern sint8 Ifx_IntIpoCur_s8_s8(sint8 Xin, sint8 N, const sint8* X_array, const sint8* Val_array);
    extern uint16 Ifx_IntIpoCur_s8_u16(sint8 Xin, sint8 N, const sint8* X_array, const uint16* Val_array);
    extern uint8 Ifx_IntIpoCur_s8_u8(sint8 Xin, sint8 N, const sint8* X_array, const uint8* Val_array);
    extern sint16 Ifx_IntIpoCur_u16_s16(uint16 Xin, uint16 N, const uint16* X_array, const sint16* Val_array);
    extern sint8 Ifx_IntIpoCur_u16_s8(uint16 Xin, uint16 N, const uint16* X_array, const sint8* Val_array);
    extern uint16 Ifx_IntIpoCur_u16_u16(uint16 Xin, uint16 N, const uint16* X_array, const uint16* Val_array);
    extern uint8 Ifx_IntIpoCur_u16_u8(uint16 Xin, uint16 N, const uint16* X_array, const uint8* Val_array);
    extern sint16 Ifx_IntIpoCur_u8_s16(uint8 Xin, uint8 N, const uint8* X_array, const sint16* Val_array);
    extern sint8 Ifx_IntIpoCur_u8_s8(uint8 Xin, uint8 N, const uint8* X_array, const sint8* Val_array);
    extern uint16 Ifx_IntIpoCur_u8_u16(uint8 Xin, uint8 N, const uint8* X_array, const uint16* Val_array);
    extern uint8 Ifx_IntIpoCur_u8_u8(uint8 Xin, uint8 N, const uint8* X_array, const uint8* Val_array);
    extern sint16 Ifx_IntIpoFixCur_s16_s16(sint16 Xin, sint16 N, const sint16* Val_array, sint16 Offset, sint16 Shift);
    extern sint8 Ifx_IntIpoFixCur_s8_s8(sint8 Xin, sint8 N, const sint8* Val_array, sint8 Offset, sint8 Shift);
    extern uint16 Ifx_IntIpoFixCur_u16_u16(uint16 Xin, uint16 N, const uint16* Val_array, uint16 Offset, uint16 Shift);
    extern uint8 Ifx_IntIpoFixCur_u8_u8(uint8 Xin, uint8 N, const uint8* Val_array, uint8 Offset, uint8 Shift);
    extern sint16 Ifx_IntIpoFixICur_s16_s16(sint16 Xin, sint16 N, const sint16* Val_array, sint16 Offset, sint16 Interval);
    extern sint8 Ifx_IntIpoFixICur_s8_s8(sint8 Xin, sint8 N, const sint8* Val_array, sint8 Offset, sint8 Interval);
    extern uint16 Ifx_IntIpoFixICur_u16_u16(uint16 Xin, uint16 N, const uint16* Val_array, uint16 Offset, uint16 Interval);
    extern uint8 Ifx_IntIpoFixICur_u8_u8(uint8 Xin, uint8 N, const uint8* Val_array, uint8 Offset, uint8 Interval);
    extern sint16 Ifx_IntIpoFixIMap_s16s16_s16(sint16 Xin, sint16 Yin, sint16 Nx, sint16 Ny, const sint16* Val_array, sint16 OffsetX, sint16 IntervalX, sint16 OffsetY, sint16 IntervalY);
    extern sint8 Ifx_IntIpoFixIMap_s8s8_s8(sint8 Xin, sint8 Yin, sint8 Nx, sint8 Ny, const sint8* Val_array, sint8 OffsetX, sint8 IntervalX, sint8 OffsetY, sint8 IntervalY);
    extern uint16 Ifx_IntIpoFixIMap_u16u16_u16(uint16 Xin, uint16 Yin, uint16 Nx, uint16 Ny, const uint16* Val_array, uint16 OffsetX, uint16 IntervalX, uint16 OffsetY, uint16 IntervalY);
    extern uint8 Ifx_IntIpoFixIMap_u8u8_u8(uint8 Xin, uint8 Yin, uint8 Nx, uint8 Ny, const uint8* Val_array, uint8 OffsetX, uint8 IntervalX, uint8 OffsetY, uint8 IntervalY);
    extern sint16 Ifx_IntIpoFixMap_s16s16_s16(sint16 Xin, sint16 Yin, sint16 Nx, sint16 Ny, const sint16* Val_array, sint16 OffsetX, sint16 ShiftX, sint16 OffsetY, sint16 ShiftY);
    extern sint8 Ifx_IntIpoFixMap_s8s8_s8(sint8 Xin, sint8 Yin, sint8 Nx, sint8 Ny, const sint8* Val_array, sint8 OffsetX, sint8 ShiftX, sint8 OffsetY, sint8 ShiftY);
    extern uint16 Ifx_IntIpoFixMap_u16u16_u16(uint16 Xin, uint16 Yin, uint16 Nx, uint16 Ny, const uint16* Val_array, uint16 OffsetX, uint16 ShiftX, uint16 OffsetY, uint16 ShiftY);
    extern uint8 Ifx_IntIpoFixMap_u8u8_u8(uint8 Xin, uint8 Yin, uint8 Nx, uint8 Ny, const uint8* Val_array, uint8 OffsetX, uint8 ShiftX, uint8 OffsetY, uint8 ShiftY);
    extern sint16 Ifx_IntIpoMap_s16s16_s16(sint16 Xin, sint16 Yin, sint16 Nx, sint16 Ny, const sint16* X_array, const sint16* Y_array, const sint16* Val_array);
    extern sint8 Ifx_IntIpoMap_s16s16_s8(sint16 Xin, sint16 Yin, sint16 Nx, sint16 Ny, const sint16* X_array, const sint16* Y_array, const sint8* Val_array);
    extern uint16 Ifx_IntIpoMap_s16s16_u16(sint16 Xin, sint16 Yin, sint16 Nx, sint16 Ny, const sint16* X_array, const sint16* Y_array, const uint16* Val_array);
    extern uint8 Ifx_IntIpoMap_s16s16_u8(sint16 Xin, sint16 Yin, sint16 Nx, sint16 Ny, const sint16* X_array, const sint16* Y_array, const uint8* Val_array);
    extern sint16 Ifx_IntIpoMap_s16s8_s16(sint16 Xin, sint8 Yin, sint16 Nx, sint16 Ny, const sint16* X_array, const sint8* Y_array, const sint16* Val_array);
    extern sint8 Ifx_IntIpoMap_s16s8_s8(sint16 Xin, sint8 Yin, sint16 Nx, sint16 Ny, const sint16* X_array, const sint8* Y_array, const sint8* Val_array);
    extern uint16 Ifx_IntIpoMap_s16s8_u16(sint16 Xin, sint8 Yin, sint16 Nx, sint16 Ny, const sint16* X_array, const sint8* Y_array, const uint16* Val_array);
    extern uint8 Ifx_IntIpoMap_s16s8_u8(sint16 Xin, sint8 Yin, sint16 Nx, sint16 Ny, const sint16* X_array, const sint8* Y_array, const uint8* Val_array);
    extern sint16 Ifx_IntIpoMap_s16u8_s16(sint16 Xin, uint8 Yin, sint16 Nx, sint16 Ny, const sint16* X_array, const uint8* Y_array, const sint16* Val_array);
    extern sint8 Ifx_IntIpoMap_s16u8_s8(sint16 Xin, uint8 Yin, sint16 Nx, sint16 Ny, const sint16* X_array, const uint8* Y_array, const sint8* Val_array);
    extern uint16 Ifx_IntIpoMap_s16u8_u16(sint16 Xin, uint8 Yin, sint16 Nx, sint16 Ny, const sint16* X_array, const uint8* Y_array, const uint16* Val_array);
    extern uint8 Ifx_IntIpoMap_s16u8_u8(sint16 Xin, uint8 Yin, sint16 Nx, sint16 Ny, const sint16* X_array, const uint8* Y_array, const uint8* Val_array);
    extern sint16 Ifx_IntIpoMap_s8s8_s16(sint8 Xin, sint8 Yin, sint8 Nx, sint8 Ny, const sint8* X_array, const sint8* Y_array, const sint16* Val_array);
    extern sint8 Ifx_IntIpoMap_s8s8_s8(sint8 Xin, sint8 Yin, sint8 Nx, sint8 Ny, const sint8* X_array, const sint8* Y_array, const sint8* Val_array);
    extern uint16 Ifx_IntIpoMap_s8s8_u16(sint8 Xin, sint8 Yin, sint8 Nx, sint8 Ny, const sint8* X_array, const sint8* Y_array, const uint16* Val_array);
    extern uint8 Ifx_IntIpoMap_s8s8_u8(sint8 Xin, sint8 Yin, sint8 Nx, sint8 Ny, const sint8* X_array, const sint8* Y_array, const uint8* Val_array);
    extern sint16 Ifx_IntIpoMap_u16s16_s16(uint16 Xin, sint16 Yin, uint16 Nx, uint16 Ny, const uint16* X_array, const sint16* Y_array, const sint16* Val_array);
    extern sint8 Ifx_IntIpoMap_u16s16_s8(uint16 Xin, sint16 Yin, uint16 Nx, uint16 Ny, const uint16* X_array, const sint16* Y_array, const sint8* Val_array);
    extern uint16 Ifx_IntIpoMap_u16s16_u16(uint16 Xin, sint16 Yin, uint16 Nx, uint16 Ny, const uint16* X_array, const sint16* Y_array, const uint16* Val_array);
    extern uint8 Ifx_IntIpoMap_u16s16_u8(uint16 Xin, sint16 Yin, uint16 Nx, uint16 Ny, const uint16* X_array, const sint16* Y_array, const uint8* Val_array);
    extern sint16 Ifx_IntIpoMap_u16s8_s16(uint16 Xin, sint8 Yin, uint16 Nx, uint16 Ny, const uint16* X_array, const sint8* Y_array, const sint16* Val_array);
    extern sint8 Ifx_IntIpoMap_u16s8_s8(uint16 Xin, sint8 Yin, uint16 Nx, uint16 Ny, const uint16* X_array, const sint8* Y_array, const sint8* Val_array);
    extern uint16 Ifx_IntIpoMap_u16s8_u16(uint16 Xin, sint8 Yin, uint16 Nx, uint16 Ny, const uint16* X_array, const sint8* Y_array, const uint16* Val_array);
    extern uint8 Ifx_IntIpoMap_u16s8_u8(uint16 Xin, sint8 Yin, uint16 Nx, uint16 Ny, const uint16* X_array, const sint8* Y_array, const uint8* Val_array);
    extern sint16 Ifx_IntIpoMap_u16u16_s16(uint16 Xin, uint16 Yin, uint16 Nx, uint16 Ny, const uint16* X_array, const uint16* Y_array, const sint16* Val_array);
    extern sint8 Ifx_IntIpoMap_u16u16_s8(uint16 Xin, uint16 Yin, uint16 Nx, uint16 Ny, const uint16* X_array, const uint16* Y_array, const sint8* Val_array);
    extern uint16 Ifx_IntIpoMap_u16u16_u16(uint16 Xin, uint16 Yin, uint16 Nx, uint16 Ny, const uint16* X_array, const uint16* Y_array, const uint16* Val_array);
    extern uint8 Ifx_IntIpoMap_u16u16_u8(uint16 Xin, uint16 Yin, uint16 Nx, uint16 Ny, const uint16* X_array, const uint16* Y_array, const uint8* Val_array);
    extern sint16 Ifx_IntIpoMap_u16u8_s16(uint16 Xin, uint8 Yin, uint16 Nx, uint16 Ny, const uint16* X_array, const uint8* Y_array, const sint16* Val_array);
    extern sint8 Ifx_IntIpoMap_u16u8_s8(uint16 Xin, uint8 Yin, uint16 Nx, uint16 Ny, const uint16* X_array, const uint8* Y_array, const sint8* Val_array);
    extern uint16 Ifx_IntIpoMap_u16u8_u16(uint16 Xin, uint8 Yin, uint16 Nx, uint16 Ny, const uint16* X_array, const uint8* Y_array, const uint16* Val_array);
    extern uint8 Ifx_IntIpoMap_u16u8_u8(uint16 Xin, uint8 Yin, uint16 Nx, uint16 Ny, const uint16* X_array, const uint8* Y_array, const uint8* Val_array);
    extern sint16 Ifx_IntIpoMap_u8s8_s16(uint8 Xin, sint8 Yin, uint8 Nx, uint8 Ny, const uint8* X_array, const sint8* Y_array, const sint16* Val_array);
    extern sint8 Ifx_IntIpoMap_u8s8_s8(uint8 Xin, sint8 Yin, uint8 Nx, uint8 Ny, const uint8* X_array, const sint8* Y_array, const sint8* Val_array);
    extern uint16 Ifx_IntIpoMap_u8s8_u16(uint8 Xin, sint8 Yin, uint8 Nx, uint8 Ny, const uint8* X_array, const sint8* Y_array, const uint16* Val_array);
    extern uint8 Ifx_IntIpoMap_u8s8_u8(uint8 Xin, sint8 Yin, uint8 Nx, uint8 Ny, const uint8* X_array, const sint8* Y_array, const uint8* Val_array);
    extern sint16 Ifx_IntIpoMap_u8u8_s16(uint8 Xin, uint8 Yin, uint8 Nx, uint8 Ny, const uint8* X_array, const uint8* Y_array, const sint16* Val_array);
    extern sint8 Ifx_IntIpoMap_u8u8_s8(uint8 Xin, uint8 Yin, uint8 Nx, uint8 Ny, const uint8* X_array, const uint8* Y_array, const sint8* Val_array);
    extern uint16 Ifx_IntIpoMap_u8u8_u16(uint8 Xin, uint8 Yin, uint8 Nx, uint8 Ny, const uint8* X_array, const uint8* Y_array, const uint16* Val_array);
    extern uint8 Ifx_IntIpoMap_u8u8_u8(uint8 Xin, uint8 Yin, uint8 Nx, uint8 Ny, const uint8* X_array, const uint8* Y_array, const uint8* Val_array);
    extern sint16 Ifx_IntLkUpBaseMap_s16s16_s16(sint16 Xin, sint16 Yin, sint16 Nx, sint16 Ny, const sint16* X_array, const sint16* Y_array, const sint16* Val_array);
    extern sint8 Ifx_IntLkUpBaseMap_s8s8_s8(sint8 Xin, sint8 Yin, sint8 Nx, sint8 Ny, const sint8* X_array, const sint8* Y_array, const sint8* Val_array);
    extern uint16 Ifx_IntLkUpBaseMap_u16u16_u16(uint16 Xin, uint16 Yin, uint16 Nx, uint16 Ny, const uint16* X_array, const uint16* Y_array, const uint16* Val_array);
    extern uint8 Ifx_IntLkUpBaseMap_u8u8_u8(uint8 Xin, uint8 Yin, uint8 Nx, uint8 Ny, const uint8* X_array, const uint8* Y_array, const uint8* Val_array);
    extern sint16 Ifx_IntLkUpCur_s16_s16(sint16 Xin, sint16 N, const sint16* X_array, const sint16* Val_array);
    extern sint8 Ifx_IntLkUpCur_s16_s8(sint16 Xin, sint16 N, const sint16* X_array, const sint8* Val_array);
    extern uint16 Ifx_IntLkUpCur_s16_u16(sint16 Xin, sint16 N, const sint16* X_array, const uint16* Val_array);
    extern uint8 Ifx_IntLkUpCur_s16_u8(sint16 Xin, sint16 N, const sint16* X_array, const uint8* Val_array);
    extern sint16 Ifx_IntLkUpCur_s8_s16(sint8 Xin, sint8 N, const sint8* X_array, const sint16* Val_array);
    extern sint8 Ifx_IntLkUpCur_s8_s8(sint8 Xin, sint8 N, const sint8* X_array, const sint8* Val_array);
    extern uint16 Ifx_IntLkUpCur_s8_u16(sint8 Xin, sint8 N, const sint8* X_array, const uint16* Val_array);
    extern uint8 Ifx_IntLkUpCur_s8_u8(sint8 Xin, sint8 N, const sint8* X_array, const uint8* Val_array);
    extern sint16 Ifx_IntLkUpCur_u16_s16(uint16 Xin, uint16 N, const uint16* X_array, const sint16* Val_array);
    extern sint8 Ifx_IntLkUpCur_u16_s8(uint16 Xin, uint16 N, const uint16* X_array, const sint8* Val_array);
    extern uint16 Ifx_IntLkUpCur_u16_u16(uint16 Xin, uint16 N, const uint16* X_array, const uint16* Val_array);
    extern uint8 Ifx_IntLkUpCur_u16_u8(uint16 Xin, uint16 N, const uint16* X_array, const uint8* Val_array);
    extern sint16 Ifx_IntLkUpCur_u8_s16(uint8 Xin, uint8 N, const uint8* X_array, const sint16* Val_array);
    extern sint8 Ifx_IntLkUpCur_u8_s8(uint8 Xin, uint8 N, const uint8* X_array, const sint8* Val_array);
    extern uint16 Ifx_IntLkUpCur_u8_u16(uint8 Xin, uint8 N, const uint8* X_array, const uint16* Val_array);
    extern uint8 Ifx_IntLkUpCur_u8_u8(uint8 Xin, uint8 N, const uint8* X_array, const uint8* Val_array);
    extern sint16 Ifx_IntLkUpFixBaseMap_s16s16_s16(sint16 Xin, sint16 Yin, sint16 Nx, sint16 Ny, const sint16* Val_array, sint16 OffsetX, sint16 ShiftX, sint16 OffsetY, sint16 ShiftY);
    extern sint8 Ifx_IntLkUpFixBaseMap_s8s8_s8(sint8 Xin, sint8 Yin, sint8 Nx, sint8 Ny, const sint8* Val_array, sint8 OffsetX, sint8 ShiftX, sint8 OffsetY, sint8 ShiftY);
    extern uint16 Ifx_IntLkUpFixBaseMap_u16u16_u16(uint16 Xin, uint16 Yin, uint16 Nx, uint16 Ny, const uint16* Val_array, uint16 OffsetX, uint16 ShiftX, uint16 OffsetY, uint16 ShiftY);
    extern uint8 Ifx_IntLkUpFixBaseMap_u8u8_u8(uint8 Xin, uint8 Yin, uint8 Nx, uint8 Ny, const uint8* Val_array, uint8 OffsetX, uint8 ShiftX, uint8 OffsetY, uint8 ShiftY);
    extern sint16 Ifx_IntLkUpFixCur_s16_s16(sint16 Xin, sint16 N, const sint16* Val_array, sint16 Offset, sint16 Shift);
    extern sint8 Ifx_IntLkUpFixCur_s8_s8(sint8 Xin, sint8 N, const sint8* Val_array, sint8 Offset, sint8 Shift);
    extern uint16 Ifx_IntLkUpFixCur_u16_u16(uint16 Xin, uint16 N, const uint16* Val_array, uint16 Offset, uint16 Shift);
    extern uint8 Ifx_IntLkUpFixCur_u8_u8(uint8 Xin, uint8 N, const uint8* Val_array, uint8 Offset, uint8 Shift);
    extern sint16 Ifx_IntLkUpFixIBaseMap_s16s16_s16(sint16 Xin, sint16 Yin, sint16 Nx, sint16 Ny, const sint16* Val_array, sint16 OffsetX, sint16 IntervalX, sint16 OffsetY, sint16 IntervalY);
    extern sint8 Ifx_IntLkUpFixIBaseMap_s8s8_s8(sint8 Xin, sint8 Yin, sint8 Nx, sint8 Ny, const sint8* Val_array, sint8 OffsetX, sint8 IntervalX, sint8 OffsetY, sint8 IntervalY);
    extern uint16 Ifx_IntLkUpFixIBaseMap_u16u16_u16(uint16 Xin, uint16 Yin, uint16 Nx, uint16 Ny, const uint16* Val_array, uint16 OffsetX, uint16 IntervalX, uint16 OffsetY, uint16 IntervalY);
    extern uint8 Ifx_IntLkUpFixIBaseMap_u8u8_u8(uint8 Xin, uint8 Yin, uint8 Nx, uint8 Ny, const uint8* Val_array, uint8 OffsetX, uint8 IntervalX, uint8 OffsetY, uint8 IntervalY);
    extern sint16 Ifx_IntLkUpFixICur_s16_s16(sint16 Xin, sint16 N, const sint16* Val_array, sint16 Offset, sint16 Interval);
    extern sint8 Ifx_IntLkUpFixICur_s8_s8(sint8 Xin, sint8 N, const sint8* Val_array, sint8 Offset, sint8 Interval);
    extern uint16 Ifx_IntLkUpFixICur_u16_u16(uint16 Xin, uint16 N, const uint16* Val_array, uint16 Offset, uint16 Interval);
    extern uint8 Ifx_IntLkUpFixICur_u8_u8(uint8 Xin, uint8 N, const uint8* Val_array, uint8 Offset, uint8 Interval);
    extern sint16 Ifx_IntLkUpFixIMap_s16s16_s16(sint16 Xin, sint16 Yin, sint16 Nx, sint16 Ny, const sint16* Val_array, sint16 OffsetX, sint16 IntervalX, sint16 OffsetY, sint16 IntervalY);
    extern sint8 Ifx_IntLkUpFixIMap_s8s8_s8(sint8 Xin, sint8 Yin, sint8 Nx, sint8 Ny, const sint8* Val_array, sint8 OffsetX, sint8 IntervalX, sint8 OffsetY, sint8 IntervalY);
    extern uint16 Ifx_IntLkUpFixIMap_u16u16_u16(uint16 Xin, uint16 Yin, uint16 Nx, uint16 Ny, const uint16* Val_array, uint16 OffsetX, uint16 IntervalX, uint16 OffsetY, uint16 IntervalY);
    extern uint8 Ifx_IntLkUpFixIMap_u8u8_u8(uint8 Xin, uint8 Yin, uint8 Nx, uint8 Ny, const uint8* Val_array, uint8 OffsetX, uint8 IntervalX, uint8 OffsetY, uint8 IntervalY);
    extern sint16 Ifx_IntLkUpFixMap_s16s16_s16(sint16 Xin, sint16 Yin, sint16 Nx, sint16 Ny, const sint16* Val_array, sint16 OffsetX, sint16 ShiftX, sint16 OffsetY, sint16 ShiftY);
    extern sint8 Ifx_IntLkUpFixMap_s8s8_s8(sint8 Xin, sint8 Yin, sint8 Nx, sint8 Ny, const sint8* Val_array, sint8 OffsetX, sint8 ShiftX, sint8 OffsetY, sint8 ShiftY);
    extern uint16 Ifx_IntLkUpFixMap_u16u16_u16(uint16 Xin, uint16 Yin, uint16 Nx, uint16 Ny, const uint16* Val_array, uint16 OffsetX, uint16 ShiftX, uint16 OffsetY, uint16 ShiftY);
    extern uint8 Ifx_IntLkUpFixMap_u8u8_u8(uint8 Xin, uint8 Yin, uint8 Nx, uint8 Ny, const uint8* Val_array, uint8 OffsetX, uint8 ShiftX, uint8 OffsetY, uint8 ShiftY);
    extern sint16 Ifx_IntLkUpMap_s16s16_s16(sint16 Xin, sint16 Yin, sint16 Nx, sint16 Ny, const sint16* X_array, const sint16* Y_array, const sint16* Val_array);
    extern sint8 Ifx_IntLkUpMap_s8s8_s8(sint8 Xin, sint8 Yin, sint8 Nx, sint8 Ny, const sint8* X_array, const sint8* Y_array, const sint8* Val_array);
    extern uint16 Ifx_IntLkUpMap_u16u16_u16(uint16 Xin, uint16 Yin, uint16 Nx, uint16 Ny, const uint16* X_array, const uint16* Y_array, const uint16* Val_array);
    extern uint8 Ifx_IntLkUpMap_u8u8_u8(uint8 Xin, uint8 Yin, uint8 Nx, uint8 Ny, const uint8* X_array, const uint8* Y_array, const uint8* Val_array);
    extern sint16 Ifx_IpoCur_s16(const Ifx_DPResultU16_Type* const dpResult, const sint16* Val_array);
    extern sint8 Ifx_IpoCur_s8(const Ifx_DPResultU16_Type* const dpResult, const sint8* Val_array);
    extern uint16 Ifx_IpoCur_u16(const Ifx_DPResultU16_Type* const dpResult, const uint16* Val_array);
    extern uint8 Ifx_IpoCur_u8(const Ifx_DPResultU16_Type* const dpResult, const uint8* Val_array);
    extern sint16 Ifx_IpoMap_s16(const Ifx_DPResultU16_Type* const dpResultX, const Ifx_DPResultU16_Type* const dpResultY, uint16 num_value, const sint16* Val_array);
    extern sint8 Ifx_IpoMap_s8(const Ifx_DPResultU16_Type* const dpResultX, const Ifx_DPResultU16_Type* const dpResultY, uint16 num_value, const sint8* Val_array);
    extern uint16 Ifx_IpoMap_u16(const Ifx_DPResultU16_Type* const dpResultX, const Ifx_DPResultU16_Type* const dpResultY, uint16 num_value, const uint16* Val_array);
    extern uint8 Ifx_IpoMap_u8(const Ifx_DPResultU16_Type* const dpResultX, const Ifx_DPResultU16_Type* const dpResultY, uint16 num_value, const uint8* Val_array);
    extern sint16 Ifx_LkUpBaseMap_s16(const Ifx_DPResultU16_Type* const dpResultX, const Ifx_DPResultU16_Type* const dpResultY, uint16 num_value, const sint16* Val_array);
    extern sint8 Ifx_LkUpBaseMap_s8(const Ifx_DPResultU16_Type* const dpResultX, const Ifx_DPResultU16_Type* const dpResultY, uint16 num_value, const sint8* Val_array);
    extern uint16 Ifx_LkUpBaseMap_u16(const Ifx_DPResultU16_Type* const dpResultX, const Ifx_DPResultU16_Type* const dpResultY, uint16 num_value, const uint16* Val_array);
    extern uint8 Ifx_LkUpBaseMap_u8(const Ifx_DPResultU16_Type* const dpResultX, const Ifx_DPResultU16_Type* const dpResultY, uint16 num_value, const uint8* Val_array);
    extern sint16 Ifx_LkUpMap_s16(const Ifx_DPResultU16_Type* const dpResultX, const Ifx_DPResultU16_Type* const dpResultY, uint16 num_value, const sint16* Val_array);
    extern sint8 Ifx_LkUpMap_s8(const Ifx_DPResultU16_Type* const dpResultX, const Ifx_DPResultU16_Type* const dpResultY, uint16 num_value, const sint8* Val_array);
    extern uint16 Ifx_LkUpMap_u16(const Ifx_DPResultU16_Type* const dpResultX, const Ifx_DPResultU16_Type* const dpResultY, uint16 num_value, const uint16* Val_array);
    extern uint8 Ifx_LkUpMap_u8(const Ifx_DPResultU16_Type* const dpResultX, const Ifx_DPResultU16_Type* const dpResultY, uint16 num_value, const uint8* Val_array);
#define IFX_STOP_SEC_CODE
#include "Ifx_MemMap.h"


/* Inlining **********************************************************************************************************/

#define Ifx_LkUpCur_s16                          Ifx_Prv_LkUpCur_s16_Inl
#define Ifx_LkUpCur_s8                           Ifx_Prv_LkUpCur_s8_Inl
#define Ifx_LkUpCur_u16                          Ifx_Prv_LkUpCur_u16_Inl
#define Ifx_LkUpCur_u8                           Ifx_Prv_LkUpCur_u8_Inl

#else
    extern void Ifx_DPSearch_s16(Ifx_DPResultU16_Type* const dpResult, sint16 Xin, sint16 N, const sint16* X_array);
    extern void Ifx_DPSearch_s8(Ifx_DPResultU16_Type* const dpResult, sint8 Xin, sint8 N, const sint8*  X_array);
    extern void Ifx_DPSearch_u16(Ifx_DPResultU16_Type* const dpResult, uint16 Xin, uint16 N, const uint16* X_array);
    extern void Ifx_DPSearch_u8(Ifx_DPResultU16_Type* const dpResult, uint8 Xin, uint8 N, const uint8*  X_array);
    extern sint16 Ifx_IntIpoCur_s16_s16(sint16 Xin, sint16 N, const sint16* X_array, const sint16* Val_array);
    extern sint8 Ifx_IntIpoCur_s16_s8(sint16 Xin, sint16 N, const sint16* X_array, const sint8* Val_array);
    extern uint16 Ifx_IntIpoCur_s16_u16(sint16 Xin, sint16 N, const sint16* X_array, const uint16* Val_array);
    extern uint8 Ifx_IntIpoCur_s16_u8(sint16 Xin, sint16 N, const sint16* X_array, const uint8* Val_array);
    extern sint16 Ifx_IntIpoCur_s8_s16(sint8 Xin, sint8 N, const sint8* X_array, const sint16* Val_array);
    extern sint8 Ifx_IntIpoCur_s8_s8(sint8 Xin, sint8 N, const sint8* X_array, const sint8* Val_array);
    extern uint16 Ifx_IntIpoCur_s8_u16(sint8 Xin, sint8 N, const sint8* X_array, const uint16* Val_array);
    extern uint8 Ifx_IntIpoCur_s8_u8(sint8 Xin, sint8 N, const sint8* X_array, const uint8* Val_array);
    extern sint16 Ifx_IntIpoCur_u16_s16(uint16 Xin, uint16 N, const uint16* X_array, const sint16* Val_array);
    extern sint8 Ifx_IntIpoCur_u16_s8(uint16 Xin, uint16 N, const uint16* X_array, const sint8* Val_array);
    extern uint16 Ifx_IntIpoCur_u16_u16(uint16 Xin, uint16 N, const uint16* X_array, const uint16* Val_array);
    extern uint8 Ifx_IntIpoCur_u16_u8(uint16 Xin, uint16 N, const uint16* X_array, const uint8* Val_array);
    extern sint16 Ifx_IntIpoCur_u8_s16(uint8 Xin, uint8 N, const uint8* X_array, const sint16* Val_array);
    extern sint8 Ifx_IntIpoCur_u8_s8(uint8 Xin, uint8 N, const uint8* X_array, const sint8* Val_array);
    extern uint16 Ifx_IntIpoCur_u8_u16(uint8 Xin, uint8 N, const uint8* X_array, const uint16* Val_array);
    extern uint8 Ifx_IntIpoCur_u8_u8(uint8 Xin, uint8 N, const uint8* X_array, const uint8* Val_array);
    extern sint16 Ifx_IntIpoFixCur_s16_s16(sint16 Xin, sint16 N, const sint16* Val_array, sint16 Offset, sint16 Shift);
    extern sint8 Ifx_IntIpoFixCur_s8_s8(sint8 Xin, sint8 N, const sint8* Val_array, sint8 Offset, sint8 Shift);
    extern uint16 Ifx_IntIpoFixCur_u16_u16(uint16 Xin, uint16 N, const uint16* Val_array, uint16 Offset, uint16 Shift);
    extern uint8 Ifx_IntIpoFixCur_u8_u8(uint8 Xin, uint8 N, const uint8* Val_array, uint8 Offset, uint8 Shift);
    extern sint16 Ifx_IntIpoFixICur_s16_s16(sint16 Xin, sint16 N, const sint16* Val_array, sint16 Offset, sint16 Interval);
    extern sint8 Ifx_IntIpoFixICur_s8_s8(sint8 Xin, sint8 N, const sint8* Val_array, sint8 Offset, sint8 Interval);
    extern uint16 Ifx_IntIpoFixICur_u16_u16(uint16 Xin, uint16 N, const uint16* Val_array, uint16 Offset, uint16 Interval);
    extern uint8 Ifx_IntIpoFixICur_u8_u8(uint8 Xin, uint8 N, const uint8* Val_array, uint8 Offset, uint8 Interval);
    extern sint16 Ifx_IntIpoFixIMap_s16s16_s16(sint16 Xin, sint16 Yin, sint16 Nx, sint16 Ny, const sint16* Val_array, sint16 OffsetX, sint16 IntervalX, sint16 OffsetY, sint16 IntervalY);
    extern sint8 Ifx_IntIpoFixIMap_s8s8_s8(sint8 Xin, sint8 Yin, sint8 Nx, sint8 Ny, const sint8* Val_array, sint8 OffsetX, sint8 IntervalX, sint8 OffsetY, sint8 IntervalY);
    extern uint16 Ifx_IntIpoFixIMap_u16u16_u16(uint16 Xin, uint16 Yin, uint16 Nx, uint16 Ny, const uint16* Val_array, uint16 OffsetX, uint16 IntervalX, uint16 OffsetY, uint16 IntervalY);
    extern uint8 Ifx_IntIpoFixIMap_u8u8_u8(uint8 Xin, uint8 Yin, uint8 Nx, uint8 Ny, const uint8* Val_array, uint8 OffsetX, uint8 IntervalX, uint8 OffsetY, uint8 IntervalY);
    extern sint16 Ifx_IntIpoFixMap_s16s16_s16(sint16 Xin, sint16 Yin, sint16 Nx, sint16 Ny, const sint16* Val_array, sint16 OffsetX, sint16 ShiftX, sint16 OffsetY, sint16 ShiftY);
    extern sint8 Ifx_IntIpoFixMap_s8s8_s8(sint8 Xin, sint8 Yin, sint8 Nx, sint8 Ny, const sint8* Val_array, sint8 OffsetX, sint8 ShiftX, sint8 OffsetY, sint8 ShiftY);
    extern uint16 Ifx_IntIpoFixMap_u16u16_u16(uint16 Xin, uint16 Yin, uint16 Nx, uint16 Ny, const uint16* Val_array, uint16 OffsetX, uint16 ShiftX, uint16 OffsetY, uint16 ShiftY);
    extern uint8 Ifx_IntIpoFixMap_u8u8_u8(uint8 Xin, uint8 Yin, uint8 Nx, uint8 Ny, const uint8* Val_array, uint8 OffsetX, uint8 ShiftX, uint8 OffsetY, uint8 ShiftY);
    extern sint16 Ifx_IntIpoMap_s16s16_s16(sint16 Xin, sint16 Yin, sint16 Nx, sint16 Ny, const sint16* X_array, const sint16* Y_array, const sint16* Val_array);
    extern sint8 Ifx_IntIpoMap_s16s16_s8(sint16 Xin, sint16 Yin, sint16 Nx, sint16 Ny, const sint16* X_array, const sint16* Y_array, const sint8* Val_array);
    extern uint16 Ifx_IntIpoMap_s16s16_u16(sint16 Xin, sint16 Yin, sint16 Nx, sint16 Ny, const sint16* X_array, const sint16* Y_array, const uint16* Val_array);
    extern uint8 Ifx_IntIpoMap_s16s16_u8(sint16 Xin, sint16 Yin, sint16 Nx, sint16 Ny, const sint16* X_array, const sint16* Y_array, const uint8* Val_array);
    extern sint16 Ifx_IntIpoMap_s16s8_s16(sint16 Xin, sint8 Yin, sint16 Nx, sint16 Ny, const sint16* X_array, const sint8* Y_array, const sint16* Val_array);
    extern sint8 Ifx_IntIpoMap_s16s8_s8(sint16 Xin, sint8 Yin, sint16 Nx, sint16 Ny, const sint16* X_array, const sint8* Y_array, const sint8* Val_array);
    extern uint16 Ifx_IntIpoMap_s16s8_u16(sint16 Xin, sint8 Yin, sint16 Nx, sint16 Ny, const sint16* X_array, const sint8* Y_array, const uint16* Val_array);
    extern uint8 Ifx_IntIpoMap_s16s8_u8(sint16 Xin, sint8 Yin, sint16 Nx, sint16 Ny, const sint16* X_array, const sint8* Y_array, const uint8* Val_array);
    extern sint16 Ifx_IntIpoMap_s16u8_s16(sint16 Xin, uint8 Yin, sint16 Nx, sint16 Ny, const sint16* X_array, const uint8* Y_array, const sint16* Val_array);
    extern sint8 Ifx_IntIpoMap_s16u8_s8(sint16 Xin, uint8 Yin, sint16 Nx, sint16 Ny, const sint16* X_array, const uint8* Y_array, const sint8* Val_array);
    extern uint16 Ifx_IntIpoMap_s16u8_u16(sint16 Xin, uint8 Yin, sint16 Nx, sint16 Ny, const sint16* X_array, const uint8* Y_array, const uint16* Val_array);
    extern uint8 Ifx_IntIpoMap_s16u8_u8(sint16 Xin, uint8 Yin, sint16 Nx, sint16 Ny, const sint16* X_array, const uint8* Y_array, const uint8* Val_array);
    extern sint16 Ifx_IntIpoMap_s8s8_s16(sint8 Xin, sint8 Yin, sint8 Nx, sint8 Ny, const sint8* X_array, const sint8* Y_array, const sint16* Val_array);
    extern sint8 Ifx_IntIpoMap_s8s8_s8(sint8 Xin, sint8 Yin, sint8 Nx, sint8 Ny, const sint8* X_array, const sint8* Y_array, const sint8* Val_array);
    extern uint16 Ifx_IntIpoMap_s8s8_u16(sint8 Xin, sint8 Yin, sint8 Nx, sint8 Ny, const sint8* X_array, const sint8* Y_array, const uint16* Val_array);
    extern uint8 Ifx_IntIpoMap_s8s8_u8(sint8 Xin, sint8 Yin, sint8 Nx, sint8 Ny, const sint8* X_array, const sint8* Y_array, const uint8* Val_array);
    extern sint16 Ifx_IntIpoMap_u16s16_s16(uint16 Xin, sint16 Yin, uint16 Nx, uint16 Ny, const uint16* X_array, const sint16* Y_array, const sint16* Val_array);
    extern sint8 Ifx_IntIpoMap_u16s16_s8(uint16 Xin, sint16 Yin, uint16 Nx, uint16 Ny, const uint16* X_array, const sint16* Y_array, const sint8* Val_array);
    extern uint16 Ifx_IntIpoMap_u16s16_u16(uint16 Xin, sint16 Yin, uint16 Nx, uint16 Ny, const uint16* X_array, const sint16* Y_array, const uint16* Val_array);
    extern uint8 Ifx_IntIpoMap_u16s16_u8(uint16 Xin, sint16 Yin, uint16 Nx, uint16 Ny, const uint16* X_array, const sint16* Y_array, const uint8* Val_array);
    extern sint16 Ifx_IntIpoMap_u16s8_s16(uint16 Xin, sint8 Yin, uint16 Nx, uint16 Ny, const uint16* X_array, const sint8* Y_array, const sint16* Val_array);
    extern sint8 Ifx_IntIpoMap_u16s8_s8(uint16 Xin, sint8 Yin, uint16 Nx, uint16 Ny, const uint16* X_array, const sint8* Y_array, const sint8* Val_array);
    extern uint16 Ifx_IntIpoMap_u16s8_u16(uint16 Xin, sint8 Yin, uint16 Nx, uint16 Ny, const uint16* X_array, const sint8* Y_array, const uint16* Val_array);
    extern uint8 Ifx_IntIpoMap_u16s8_u8(uint16 Xin, sint8 Yin, uint16 Nx, uint16 Ny, const uint16* X_array, const sint8* Y_array, const uint8* Val_array);
    extern sint16 Ifx_IntIpoMap_u16u16_s16(uint16 Xin, uint16 Yin, uint16 Nx, uint16 Ny, const uint16* X_array, const uint16* Y_array, const sint16* Val_array);
    extern sint8 Ifx_IntIpoMap_u16u16_s8(uint16 Xin, uint16 Yin, uint16 Nx, uint16 Ny, const uint16* X_array, const uint16* Y_array, const sint8* Val_array);
    extern uint16 Ifx_IntIpoMap_u16u16_u16(uint16 Xin, uint16 Yin, uint16 Nx, uint16 Ny, const uint16* X_array, const uint16* Y_array, const uint16* Val_array);
    extern uint8 Ifx_IntIpoMap_u16u16_u8(uint16 Xin, uint16 Yin, uint16 Nx, uint16 Ny, const uint16* X_array, const uint16* Y_array, const uint8* Val_array);
    extern sint16 Ifx_IntIpoMap_u16u8_s16(uint16 Xin, uint8 Yin, uint16 Nx, uint16 Ny, const uint16* X_array, const uint8* Y_array, const sint16* Val_array);
    extern sint8 Ifx_IntIpoMap_u16u8_s8(uint16 Xin, uint8 Yin, uint16 Nx, uint16 Ny, const uint16* X_array, const uint8* Y_array, const sint8* Val_array);
    extern uint16 Ifx_IntIpoMap_u16u8_u16(uint16 Xin, uint8 Yin, uint16 Nx, uint16 Ny, const uint16* X_array, const uint8* Y_array, const uint16* Val_array);
    extern uint8 Ifx_IntIpoMap_u16u8_u8(uint16 Xin, uint8 Yin, uint16 Nx, uint16 Ny, const uint16* X_array, const uint8* Y_array, const uint8* Val_array);
    extern sint16 Ifx_IntIpoMap_u8s8_s16(uint8 Xin, sint8 Yin, uint8 Nx, uint8 Ny, const uint8* X_array, const sint8* Y_array, const sint16* Val_array);
    extern sint8 Ifx_IntIpoMap_u8s8_s8(uint8 Xin, sint8 Yin, uint8 Nx, uint8 Ny, const uint8* X_array, const sint8* Y_array, const sint8* Val_array);
    extern uint16 Ifx_IntIpoMap_u8s8_u16(uint8 Xin, sint8 Yin, uint8 Nx, uint8 Ny, const uint8* X_array, const sint8* Y_array, const uint16* Val_array);
    extern uint8 Ifx_IntIpoMap_u8s8_u8(uint8 Xin, sint8 Yin, uint8 Nx, uint8 Ny, const uint8* X_array, const sint8* Y_array, const uint8* Val_array);
    extern sint16 Ifx_IntIpoMap_u8u8_s16(uint8 Xin, uint8 Yin, uint8 Nx, uint8 Ny, const uint8* X_array, const uint8* Y_array, const sint16* Val_array);
    extern sint8 Ifx_IntIpoMap_u8u8_s8(uint8 Xin, uint8 Yin, uint8 Nx, uint8 Ny, const uint8* X_array, const uint8* Y_array, const sint8* Val_array);
    extern uint16 Ifx_IntIpoMap_u8u8_u16(uint8 Xin, uint8 Yin, uint8 Nx, uint8 Ny, const uint8* X_array, const uint8* Y_array, const uint16* Val_array);
    extern uint8 Ifx_IntIpoMap_u8u8_u8(uint8 Xin, uint8 Yin, uint8 Nx, uint8 Ny, const uint8* X_array, const uint8* Y_array, const uint8* Val_array);
    extern sint16 Ifx_IntLkUpBaseMap_s16s16_s16(sint16 Xin, sint16 Yin, sint16 Nx, sint16 Ny, const sint16* X_array, const sint16* Y_array, const sint16* Val_array);
    extern sint8 Ifx_IntLkUpBaseMap_s8s8_s8(sint8 Xin, sint8 Yin, sint8 Nx, sint8 Ny, const sint8* X_array, const sint8* Y_array, const sint8* Val_array);
    extern uint16 Ifx_IntLkUpBaseMap_u16u16_u16(uint16 Xin, uint16 Yin, uint16 Nx, uint16 Ny, const uint16* X_array, const uint16* Y_array, const uint16* Val_array);
    extern uint8 Ifx_IntLkUpBaseMap_u8u8_u8(uint8 Xin, uint8 Yin, uint8 Nx, uint8 Ny, const uint8* X_array, const uint8* Y_array, const uint8* Val_array);
    extern sint16 Ifx_IntLkUpCur_s16_s16(sint16 Xin, sint16 N, const sint16* X_array, const sint16* Val_array);
    extern sint8 Ifx_IntLkUpCur_s16_s8(sint16 Xin, sint16 N, const sint16* X_array, const sint8* Val_array);
    extern uint16 Ifx_IntLkUpCur_s16_u16(sint16 Xin, sint16 N, const sint16* X_array, const uint16* Val_array);
    extern uint8 Ifx_IntLkUpCur_s16_u8(sint16 Xin, sint16 N, const sint16* X_array, const uint8* Val_array);
    extern sint16 Ifx_IntLkUpCur_s8_s16(sint8 Xin, sint8 N, const sint8* X_array, const sint16* Val_array);
    extern sint8 Ifx_IntLkUpCur_s8_s8(sint8 Xin, sint8 N, const sint8* X_array, const sint8* Val_array);
    extern uint16 Ifx_IntLkUpCur_s8_u16(sint8 Xin, sint8 N, const sint8* X_array, const uint16* Val_array);
    extern uint8 Ifx_IntLkUpCur_s8_u8(sint8 Xin, sint8 N, const sint8* X_array, const uint8* Val_array);
    extern sint16 Ifx_IntLkUpCur_u16_s16(uint16 Xin, uint16 N, const uint16* X_array, const sint16* Val_array);
    extern sint8 Ifx_IntLkUpCur_u16_s8(uint16 Xin, uint16 N, const uint16* X_array, const sint8* Val_array);
    extern uint16 Ifx_IntLkUpCur_u16_u16(uint16 Xin, uint16 N, const uint16* X_array, const uint16* Val_array);
    extern uint8 Ifx_IntLkUpCur_u16_u8(uint16 Xin, uint16 N, const uint16* X_array, const uint8* Val_array);
    extern sint16 Ifx_IntLkUpCur_u8_s16(uint8 Xin, uint8 N, const uint8* X_array, const sint16* Val_array);
    extern sint8 Ifx_IntLkUpCur_u8_s8(uint8 Xin, uint8 N, const uint8* X_array, const sint8* Val_array);
    extern uint16 Ifx_IntLkUpCur_u8_u16(uint8 Xin, uint8 N, const uint8* X_array, const uint16* Val_array);
    extern uint8 Ifx_IntLkUpCur_u8_u8(uint8 Xin, uint8 N, const uint8* X_array, const uint8* Val_array);
    extern sint16 Ifx_IntLkUpFixBaseMap_s16s16_s16(sint16 Xin, sint16 Yin, sint16 Nx, sint16 Ny, const sint16* Val_array, sint16 OffsetX, sint16 ShiftX, sint16 OffsetY, sint16 ShiftY);
    extern sint8 Ifx_IntLkUpFixBaseMap_s8s8_s8(sint8 Xin, sint8 Yin, sint8 Nx, sint8 Ny, const sint8* Val_array, sint8 OffsetX, sint8 ShiftX, sint8 OffsetY, sint8 ShiftY);
    extern uint16 Ifx_IntLkUpFixBaseMap_u16u16_u16(uint16 Xin, uint16 Yin, uint16 Nx, uint16 Ny, const uint16* Val_array, uint16 OffsetX, uint16 ShiftX, uint16 OffsetY, uint16 ShiftY);
    extern uint8 Ifx_IntLkUpFixBaseMap_u8u8_u8(uint8 Xin, uint8 Yin, uint8 Nx, uint8 Ny, const uint8* Val_array, uint8 OffsetX, uint8 ShiftX, uint8 OffsetY, uint8 ShiftY);
    extern sint16 Ifx_IntLkUpFixCur_s16_s16(sint16 Xin, sint16 N, const sint16* Val_array, sint16 Offset, sint16 Shift);
    extern sint8 Ifx_IntLkUpFixCur_s8_s8(sint8 Xin, sint8 N, const sint8* Val_array, sint8 Offset, sint8 Shift);
    extern uint16 Ifx_IntLkUpFixCur_u16_u16(uint16 Xin, uint16 N, const uint16* Val_array, uint16 Offset, uint16 Shift);
    extern uint8 Ifx_IntLkUpFixCur_u8_u8(uint8 Xin, uint8 N, const uint8* Val_array, uint8 Offset, uint8 Shift);
    extern sint16 Ifx_IntLkUpFixIBaseMap_s16s16_s16(sint16 Xin, sint16 Yin, sint16 Nx, sint16 Ny, const sint16* Val_array, sint16 OffsetX, sint16 IntervalX, sint16 OffsetY, sint16 IntervalY);
    extern sint8 Ifx_IntLkUpFixIBaseMap_s8s8_s8(sint8 Xin, sint8 Yin, sint8 Nx, sint8 Ny, const sint8* Val_array, sint8 OffsetX, sint8 IntervalX, sint8 OffsetY, sint8 IntervalY);
    extern uint16 Ifx_IntLkUpFixIBaseMap_u16u16_u16(uint16 Xin, uint16 Yin, uint16 Nx, uint16 Ny, const uint16* Val_array, uint16 OffsetX, uint16 IntervalX, uint16 OffsetY, uint16 IntervalY);
    extern uint8 Ifx_IntLkUpFixIBaseMap_u8u8_u8(uint8 Xin, uint8 Yin, uint8 Nx, uint8 Ny, const uint8* Val_array, uint8 OffsetX, uint8 IntervalX, uint8 OffsetY, uint8 IntervalY);
    extern sint16 Ifx_IntLkUpFixICur_s16_s16(sint16 Xin, sint16 N, const sint16* Val_array, sint16 Offset, sint16 Interval);
    extern sint8 Ifx_IntLkUpFixICur_s8_s8(sint8 Xin, sint8 N, const sint8* Val_array, sint8 Offset, sint8 Interval);
    extern uint16 Ifx_IntLkUpFixICur_u16_u16(uint16 Xin, uint16 N, const uint16* Val_array, uint16 Offset, uint16 Interval);
    extern uint8 Ifx_IntLkUpFixICur_u8_u8(uint8 Xin, uint8 N, const uint8* Val_array, uint8 Offset, uint8 Interval);
    extern sint16 Ifx_IntLkUpFixIMap_s16s16_s16(sint16 Xin, sint16 Yin, sint16 Nx, sint16 Ny, const sint16* Val_array, sint16 OffsetX, sint16 IntervalX, sint16 OffsetY, sint16 IntervalY);
    extern sint8 Ifx_IntLkUpFixIMap_s8s8_s8(sint8 Xin, sint8 Yin, sint8 Nx, sint8 Ny, const sint8* Val_array, sint8 OffsetX, sint8 IntervalX, sint8 OffsetY, sint8 IntervalY);
    extern uint16 Ifx_IntLkUpFixIMap_u16u16_u16(uint16 Xin, uint16 Yin, uint16 Nx, uint16 Ny, const uint16* Val_array, uint16 OffsetX, uint16 IntervalX, uint16 OffsetY, uint16 IntervalY);
    extern uint8 Ifx_IntLkUpFixIMap_u8u8_u8(uint8 Xin, uint8 Yin, uint8 Nx, uint8 Ny, const uint8* Val_array, uint8 OffsetX, uint8 IntervalX, uint8 OffsetY, uint8 IntervalY);
    extern sint16 Ifx_IntLkUpFixMap_s16s16_s16(sint16 Xin, sint16 Yin, sint16 Nx, sint16 Ny, const sint16* Val_array, sint16 OffsetX, sint16 ShiftX, sint16 OffsetY, sint16 ShiftY);
    extern sint8 Ifx_IntLkUpFixMap_s8s8_s8(sint8 Xin, sint8 Yin, sint8 Nx, sint8 Ny, const sint8* Val_array, sint8 OffsetX, sint8 ShiftX, sint8 OffsetY, sint8 ShiftY);
    extern uint16 Ifx_IntLkUpFixMap_u16u16_u16(uint16 Xin, uint16 Yin, uint16 Nx, uint16 Ny, const uint16* Val_array, uint16 OffsetX, uint16 ShiftX, uint16 OffsetY, uint16 ShiftY);
    extern uint8 Ifx_IntLkUpFixMap_u8u8_u8(uint8 Xin, uint8 Yin, uint8 Nx, uint8 Ny, const uint8* Val_array, uint8 OffsetX, uint8 ShiftX, uint8 OffsetY, uint8 ShiftY);
    extern sint16 Ifx_IntLkUpMap_s16s16_s16(sint16 Xin, sint16 Yin, sint16 Nx, sint16 Ny, const sint16* X_array, const sint16* Y_array, const sint16* Val_array);
    extern sint8 Ifx_IntLkUpMap_s8s8_s8(sint8 Xin, sint8 Yin, sint8 Nx, sint8 Ny, const sint8* X_array, const sint8* Y_array, const sint8* Val_array);
    extern uint16 Ifx_IntLkUpMap_u16u16_u16(uint16 Xin, uint16 Yin, uint16 Nx, uint16 Ny, const uint16* X_array, const uint16* Y_array, const uint16* Val_array);
    extern uint8 Ifx_IntLkUpMap_u8u8_u8(uint8 Xin, uint8 Yin, uint8 Nx, uint8 Ny, const uint8* X_array, const uint8* Y_array, const uint8* Val_array);
    extern sint16 Ifx_IpoCur_s16(const Ifx_DPResultU16_Type* const dpResult, const sint16* Val_array);
    extern sint8 Ifx_IpoCur_s8(const Ifx_DPResultU16_Type* const dpResult, const sint8* Val_array);
    extern uint16 Ifx_IpoCur_u16(const Ifx_DPResultU16_Type* const dpResult, const uint16* Val_array);
    extern uint8 Ifx_IpoCur_u8(const Ifx_DPResultU16_Type* const dpResult, const uint8* Val_array);
    extern sint16 Ifx_IpoMap_s16(const Ifx_DPResultU16_Type* const dpResultX, const Ifx_DPResultU16_Type* const dpResultY, uint16 num_value, const sint16* Val_array);
    extern sint8 Ifx_IpoMap_s8(const Ifx_DPResultU16_Type* const dpResultX, const Ifx_DPResultU16_Type* const dpResultY, uint16 num_value, const sint8* Val_array);
    extern uint16 Ifx_IpoMap_u16(const Ifx_DPResultU16_Type* const dpResultX, const Ifx_DPResultU16_Type* const dpResultY, uint16 num_value, const uint16* Val_array);
    extern uint8 Ifx_IpoMap_u8(const Ifx_DPResultU16_Type* const dpResultX, const Ifx_DPResultU16_Type* const dpResultY, uint16 num_value, const uint8* Val_array);
    extern sint16 Ifx_LkUpBaseMap_s16(const Ifx_DPResultU16_Type* const dpResultX, const Ifx_DPResultU16_Type* const dpResultY, uint16 num_value, const sint16* Val_array);
    extern sint8 Ifx_LkUpBaseMap_s8(const Ifx_DPResultU16_Type* const dpResultX, const Ifx_DPResultU16_Type* const dpResultY, uint16 num_value, const sint8* Val_array);
    extern uint16 Ifx_LkUpBaseMap_u16(const Ifx_DPResultU16_Type* const dpResultX, const Ifx_DPResultU16_Type* const dpResultY, uint16 num_value, const uint16* Val_array);
    extern uint8 Ifx_LkUpBaseMap_u8(const Ifx_DPResultU16_Type* const dpResultX, const Ifx_DPResultU16_Type* const dpResultY, uint16 num_value, const uint8* Val_array);
    extern sint16 Ifx_LkUpCur_s16(const Ifx_DPResultU16_Type* const dpResult, const sint16* Val_array);
    extern sint8 Ifx_LkUpCur_s8(const Ifx_DPResultU16_Type* const dpResult, const sint8* Val_array);
    extern uint16 Ifx_LkUpCur_u16(const Ifx_DPResultU16_Type* const dpResult, const uint16* Val_array);
    extern uint8 Ifx_LkUpCur_u8(const Ifx_DPResultU16_Type* const dpResult, const uint8* Val_array);
    extern sint16 Ifx_LkUpMap_s16(const Ifx_DPResultU16_Type* const dpResultX, const Ifx_DPResultU16_Type* const dpResultY, uint16 num_value, const sint16* Val_array);
    extern sint8 Ifx_LkUpMap_s8(const Ifx_DPResultU16_Type* const dpResultX, const Ifx_DPResultU16_Type* const dpResultY, uint16 num_value, const sint8* Val_array);
    extern uint16 Ifx_LkUpMap_u16(const Ifx_DPResultU16_Type* const dpResultX, const Ifx_DPResultU16_Type* const dpResultY, uint16 num_value, const uint16* Val_array);
    extern uint8 Ifx_LkUpMap_u8(const Ifx_DPResultU16_Type* const dpResultX, const Ifx_DPResultU16_Type* const dpResultY, uint16 num_value, const uint8* Val_array);
#endif
/* IFX_CFG_H_ */
#endif
