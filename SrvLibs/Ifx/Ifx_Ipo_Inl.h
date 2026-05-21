/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\Ifx$
 * $Class_____:H$
 * $Name______:Ifx_Ipo_Inl$
 * $Variant___:AR40.10.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/


#ifndef IFX_IPO_INL_H
#define IFX_IPO_INL_H


/*
 **********************************************************************************************************************
 *
 * List of services
*
 * Ifx_Prv_IntIpoCur_s16_s16_Inl
* Ifx_Prv_IntIpoCur_s16_s8_Inl
* Ifx_Prv_IntIpoCur_s16_u16_Inl
* Ifx_Prv_IntIpoCur_s16_u8_Inl
* Ifx_Prv_IntIpoCur_s8_s16_Inl
* Ifx_Prv_IntIpoCur_s8_s8_Inl
* Ifx_Prv_IntIpoCur_s8_u16_Inl
* Ifx_Prv_IntIpoCur_s8_u8_Inl
* Ifx_Prv_IntIpoCur_u16_s16_Inl
* Ifx_Prv_IntIpoCur_u16_s8_Inl
* Ifx_Prv_IntIpoCur_u16_u16_Inl
* Ifx_Prv_IntIpoCur_u16_u8_Inl
* Ifx_Prv_IntIpoCur_u8_s16_Inl
* Ifx_Prv_IntIpoCur_u8_s8_Inl
* Ifx_Prv_IntIpoCur_u8_u16_Inl
* Ifx_Prv_IntIpoCur_u8_u8_Inl
* Ifx_Prv_IntIpoMap_s16s16_s16_Inl
* Ifx_Prv_IntIpoMap_s16s16_s8_Inl
* Ifx_Prv_IntIpoMap_s16s16_u16_Inl
* Ifx_Prv_IntIpoMap_s16s16_u8_Inl
* Ifx_Prv_IntIpoMap_s16u8_s16_Inl
* Ifx_Prv_IntIpoMap_s16u8_u16_Inl
* Ifx_Prv_IntIpoMap_s16u8_u8_Inl
* Ifx_Prv_IntIpoMap_s8s8_s8_Inl
* Ifx_Prv_IntIpoMap_s8s8_u8_Inl
* Ifx_Prv_IntIpoMap_u16s16_s16_Inl
* Ifx_Prv_IntIpoMap_u16s16_s8_Inl
* Ifx_Prv_IntIpoMap_u16s16_u16_Inl
* Ifx_Prv_IntIpoMap_u16s16_u8_Inl
* Ifx_Prv_IntIpoMap_u16u16_s16_Inl
* Ifx_Prv_IntIpoMap_u16u16_s8_Inl
* Ifx_Prv_IntIpoMap_u16u16_u16_Inl
* Ifx_Prv_IntIpoMap_u16u16_u8_Inl
* Ifx_Prv_IntIpoMap_u16u8_s16_Inl
* Ifx_Prv_IntIpoMap_u16u8_u8_Inl
* Ifx_Prv_IntIpoMap_u8s8_s8_Inl
* Ifx_Prv_IntIpoMap_u8s8_u8_Inl
* Ifx_Prv_IntIpoMap_u8u8_s8_Inl
* Ifx_Prv_IntIpoMap_u8u8_u8_Inl
* Ifx_Prv_IntLkUpCur_s16_s16_Inl
* Ifx_Prv_IntLkUpCur_s16_s8_Inl
* Ifx_Prv_IntLkUpCur_s16_u16_Inl
* Ifx_Prv_IntLkUpCur_s16_u8_Inl
* Ifx_Prv_IntLkUpCur_s8_s16_Inl
* Ifx_Prv_IntLkUpCur_s8_s8_Inl
* Ifx_Prv_IntLkUpCur_s8_u16_Inl
* Ifx_Prv_IntLkUpCur_s8_u8_Inl
* Ifx_Prv_IntLkUpCur_u16_s16_Inl
* Ifx_Prv_IntLkUpCur_u16_s8_Inl
* Ifx_Prv_IntLkUpCur_u16_u16_Inl
* Ifx_Prv_IntLkUpCur_u16_u8_Inl
* Ifx_Prv_IntLkUpCur_u8_s16_Inl
* Ifx_Prv_IntLkUpCur_u8_s8_Inl
* Ifx_Prv_IntLkUpCur_u8_u16_Inl
* Ifx_Prv_IntLkUpCur_u8_u8_Inl
* Ifx_Prv_IntLkUpFixCur_s16_s16_Inl
* Ifx_Prv_IntLkUpFixCur_u16_u16_Inl
* Ifx_Prv_IntLkUpFixICur_s16_s16_Inl
* Ifx_Prv_IntLkUpFixICur_u16_u16_Inl
* Ifx_Prv_IpoCur_s16_Inl
* Ifx_Prv_IpoCur_s8_Inl
* Ifx_Prv_IpoCur_u16_Inl
* Ifx_Prv_IpoCur_u8_Inl
* Ifx_Prv_IpoMap_s16_Inl
* Ifx_Prv_IpoMap_s8_Inl
* Ifx_Prv_IpoMap_u16_Inl
* Ifx_Prv_IpoMap_u8_Inl
* Ifx_Prv_LkUpBaseMap_s16_Inl
* Ifx_Prv_LkUpBaseMap_s8_Inl
* Ifx_Prv_LkUpBaseMap_u16_Inl
* Ifx_Prv_LkUpBaseMap_u8_Inl
* Ifx_Prv_LkUpCur_s16_Inl
* Ifx_Prv_LkUpCur_s8_Inl
* Ifx_Prv_LkUpCur_u16_Inl
* Ifx_Prv_LkUpCur_u8_Inl
* Ifx_Prv_LkUpMap_s16_Inl
* Ifx_Prv_LkUpMap_s8_Inl
* Ifx_Prv_LkUpMap_u16_Inl
* Ifx_Prv_LkUpMap_u8_Inl
*
 **********************************************************************************************************************
 */

/*
 **********************************************************************************************************************
 * Prototypes
 **********************************************************************************************************************
 */

LOCAL_INLINE sint16 Ifx_Prv_IntIpoCur_s16_s16_Inl(sint16 Xin, sint16 N, const sint16* X_array, const sint16* Val_array);
LOCAL_INLINE sint8 Ifx_Prv_IntIpoCur_s16_s8_Inl(sint16 Xin, sint16 N, const sint16* X_array, const sint8* Val_array);
LOCAL_INLINE uint16 Ifx_Prv_IntIpoCur_s16_u16_Inl(sint16 Xin, sint16 N, const sint16* X_array, const uint16* Val_array);
LOCAL_INLINE uint8 Ifx_Prv_IntIpoCur_s16_u8_Inl(sint16 Xin, sint16 N, const sint16* X_array, const uint8* Val_array);
LOCAL_INLINE sint16 Ifx_Prv_IntIpoCur_s8_s16_Inl(sint8 Xin, sint8 N, const sint8* X_array, const sint16* Val_array);
LOCAL_INLINE sint8 Ifx_Prv_IntIpoCur_s8_s8_Inl(sint8 Xin, sint8 N, const sint8* X_array, const sint8* Val_array);
LOCAL_INLINE uint16 Ifx_Prv_IntIpoCur_s8_u16_Inl(sint8 Xin, sint8 N, const sint8* X_array, const uint16* Val_array);
LOCAL_INLINE uint8 Ifx_Prv_IntIpoCur_s8_u8_Inl(sint8 Xin, sint8 N, const sint8* X_array, const uint8* Val_array);
LOCAL_INLINE sint16 Ifx_Prv_IntIpoCur_u16_s16_Inl(uint16 Xin, uint16 N, const uint16* X_array, const sint16* Val_array);
LOCAL_INLINE sint8 Ifx_Prv_IntIpoCur_u16_s8_Inl(uint16 Xin, uint16 N, const uint16* X_array, const sint8* Val_array);
LOCAL_INLINE uint16 Ifx_Prv_IntIpoCur_u16_u16_Inl(uint16 Xin, uint16 N, const uint16* X_array, const uint16* Val_array);
LOCAL_INLINE uint8 Ifx_Prv_IntIpoCur_u16_u8_Inl(uint16 Xin, uint16 N, const uint16* X_array, const uint8* Val_array);
LOCAL_INLINE sint16 Ifx_Prv_IntIpoCur_u8_s16_Inl(uint8 Xin, uint8 N, const uint8* X_array, const sint16* Val_array);
LOCAL_INLINE sint8 Ifx_Prv_IntIpoCur_u8_s8_Inl(uint8 Xin, uint8 N, const uint8* X_array, const sint8* Val_array);
LOCAL_INLINE uint16 Ifx_Prv_IntIpoCur_u8_u16_Inl(uint8 Xin, uint8 N, const uint8* X_array, const uint16* Val_array);
LOCAL_INLINE uint8 Ifx_Prv_IntIpoCur_u8_u8_Inl(uint8 Xin, uint8 N, const uint8* X_array, const uint8* Val_array);
LOCAL_INLINE sint16 Ifx_Prv_IntIpoMap_s16s16_s16_Inl(sint16 Xin, sint16 Yin, sint16 Nx, sint16 Ny, 
                                                     const sint16* X_array, const sint16* Y_array, 
                                                     const sint16* Val_array);
LOCAL_INLINE sint8 Ifx_Prv_IntIpoMap_s16s16_s8_Inl(sint16 Xin, sint16 Yin, sint16 Nx, sint16 Ny, const sint16* X_array, 
                                                   const sint16* Y_array, const sint8* Val_array);
LOCAL_INLINE uint16 Ifx_Prv_IntIpoMap_s16s16_u16_Inl(sint16 Xin, sint16 Yin, sint16 Nx, sint16 Ny, 
                                                     const sint16* X_array, const sint16* Y_array, 
                                                     const uint16* Val_array);
LOCAL_INLINE uint8 Ifx_Prv_IntIpoMap_s16s16_u8_Inl(sint16 Xin, sint16 Yin, sint16 Nx, sint16 Ny, const sint16* X_array, 
                                                   const sint16* Y_array, const uint8* Val_array);
LOCAL_INLINE sint16 Ifx_Prv_IntIpoMap_s16u8_s16_Inl(sint16 Xin, uint8 Yin, sint16 Nx, sint16 Ny, const sint16* X_array, 
                                                    const uint8* Y_array, const sint16* Val_array);
LOCAL_INLINE uint16 Ifx_Prv_IntIpoMap_s16u8_u16_Inl(sint16 Xin, uint8 Yin, sint16 Nx, sint16 Ny, const sint16* X_array, 
                                                    const uint8* Y_array, const uint16* Val_array);
LOCAL_INLINE uint8 Ifx_Prv_IntIpoMap_s16u8_u8_Inl(sint16 Xin, uint8 Yin, sint16 Nx, sint16 Ny, const sint16* X_array, 
                                                  const uint8* Y_array, const uint8* Val_array);
LOCAL_INLINE sint8 Ifx_Prv_IntIpoMap_s8s8_s8_Inl(sint8 Xin, sint8 Yin, sint8 Nx, sint8 Ny, const sint8* X_array, 
                                                 const sint8* Y_array, const sint8* Val_array);
LOCAL_INLINE uint8 Ifx_Prv_IntIpoMap_s8s8_u8_Inl(sint8 Xin, sint8 Yin, sint8 Nx, sint8 Ny, const sint8* X_array, 
                                                 const sint8* Y_array, const uint8* Val_array);
LOCAL_INLINE sint16 Ifx_Prv_IntIpoMap_u16s16_s16_Inl(uint16 Xin, sint16 Yin, uint16 Nx, uint16 Ny, 
                                                     const uint16* X_array, const sint16* Y_array, 
                                                     const sint16* Val_array);
LOCAL_INLINE sint8 Ifx_Prv_IntIpoMap_u16s16_s8_Inl(uint16 Xin, sint16 Yin, uint16 Nx, uint16 Ny, const uint16* X_array, 
                                                   const sint16* Y_array, const sint8* Val_array);
LOCAL_INLINE uint16 Ifx_Prv_IntIpoMap_u16s16_u16_Inl(uint16 Xin, sint16 Yin, uint16 Nx, uint16 Ny, 
                                                     const uint16* X_array, const sint16* Y_array, 
                                                     const uint16* Val_array);
LOCAL_INLINE uint8 Ifx_Prv_IntIpoMap_u16s16_u8_Inl(uint16 Xin, sint16 Yin, uint16 Nx, uint16 Ny, const uint16* X_array, 
                                                   const sint16* Y_array, const uint8* Val_array);
LOCAL_INLINE sint16 Ifx_Prv_IntIpoMap_u16u16_s16_Inl(uint16 Xin, uint16 Yin, uint16 Nx, uint16 Ny, 
                                                     const uint16* X_array, const uint16* Y_array, 
                                                     const sint16* Val_array);
LOCAL_INLINE sint8 Ifx_Prv_IntIpoMap_u16u16_s8_Inl(uint16 Xin, uint16 Yin, uint16 Nx, uint16 Ny, const uint16* X_array, 
                                                   const uint16* Y_array, const sint8* Val_array);
LOCAL_INLINE uint16 Ifx_Prv_IntIpoMap_u16u16_u16_Inl(uint16 Xin, uint16 Yin, uint16 Nx, uint16 Ny, 
                                                     const uint16* X_array, const uint16* Y_array, 
                                                     const uint16* Val_array);
LOCAL_INLINE uint8 Ifx_Prv_IntIpoMap_u16u16_u8_Inl(uint16 Xin, uint16 Yin, uint16 Nx, uint16 Ny, const uint16* X_array, 
                                                   const uint16* Y_array, const uint8* Val_array);
LOCAL_INLINE sint16 Ifx_Prv_IntIpoMap_u16u8_s16_Inl(uint16 Xin, uint8 Yin, uint16 Nx, uint16 Ny, const uint16* X_array, 
                                                    const uint8* Y_array, const sint16* Val_array);
LOCAL_INLINE uint8 Ifx_Prv_IntIpoMap_u16u8_u8_Inl(uint16 Xin, uint8 Yin, uint16 Nx, uint16 Ny, const uint16* X_array, 
                                                  const uint8* Y_array, const uint8* Val_array);
LOCAL_INLINE sint8 Ifx_Prv_IntIpoMap_u8s8_s8_Inl(uint8 Xin, sint8 Yin, uint8 Nx, uint8 Ny, const uint8* X_array, 
                                                 const sint8* Y_array, const sint8* Val_array);
LOCAL_INLINE uint8 Ifx_Prv_IntIpoMap_u8s8_u8_Inl(uint8 Xin, sint8 Yin, uint8 Nx, uint8 Ny, const uint8* X_array, 
                                                 const sint8* Y_array, const uint8* Val_array);
LOCAL_INLINE sint8 Ifx_Prv_IntIpoMap_u8u8_s8_Inl(uint8 Xin, uint8 Yin, uint8 Nx, uint8 Ny, const uint8* X_array, 
                                                 const uint8* Y_array, const sint8* Val_array);
LOCAL_INLINE uint8 Ifx_Prv_IntIpoMap_u8u8_u8_Inl(uint8 Xin, uint8 Yin, uint8 Nx, uint8 Ny, const uint8* X_array, 
                                                 const uint8* Y_array, const uint8* Val_array);
LOCAL_INLINE sint16 Ifx_Prv_IntLkUpCur_s16_s16_Inl(sint16 Xin, sint16 N, const sint16* X_array, 
                                                   const sint16* Val_array);
LOCAL_INLINE sint8 Ifx_Prv_IntLkUpCur_s16_s8_Inl(sint16 Xin, sint16 N, const sint16* X_array, const sint8* Val_array);
LOCAL_INLINE uint16 Ifx_Prv_IntLkUpCur_s16_u16_Inl(sint16 Xin, sint16 N, const sint16* X_array, 
                                                   const uint16* Val_array);
LOCAL_INLINE uint8 Ifx_Prv_IntLkUpCur_s16_u8_Inl(sint16 Xin, sint16 N, const sint16* X_array, const uint8* Val_array);
LOCAL_INLINE sint16 Ifx_Prv_IntLkUpCur_s8_s16_Inl(sint8 Xin, sint8 N, const sint8* X_array, const sint16* Val_array);
LOCAL_INLINE sint8 Ifx_Prv_IntLkUpCur_s8_s8_Inl(sint8 Xin, sint8 N, const sint8* X_array, const sint8* Val_array);
LOCAL_INLINE uint16 Ifx_Prv_IntLkUpCur_s8_u16_Inl(sint8 Xin, sint8 N, const sint8* X_array, const uint16* Val_array);
LOCAL_INLINE uint8 Ifx_Prv_IntLkUpCur_s8_u8_Inl(sint8 Xin, sint8 N, const sint8* X_array, const uint8* Val_array);
LOCAL_INLINE sint16 Ifx_Prv_IntLkUpCur_u16_s16_Inl(uint16 Xin, uint16 N, const uint16* X_array, 
                                                   const sint16* Val_array);
LOCAL_INLINE sint8 Ifx_Prv_IntLkUpCur_u16_s8_Inl(uint16 Xin, uint16 N, const uint16* X_array, const sint8* Val_array);
LOCAL_INLINE uint16 Ifx_Prv_IntLkUpCur_u16_u16_Inl(uint16 Xin, uint16 N, const uint16* X_array, 
                                                   const uint16* Val_array);
LOCAL_INLINE uint8 Ifx_Prv_IntLkUpCur_u16_u8_Inl(uint16 Xin, uint16 N, const uint16* X_array, const uint8* Val_array);
LOCAL_INLINE sint16 Ifx_Prv_IntLkUpCur_u8_s16_Inl(uint8 Xin, uint8 N, const uint8* X_array, const sint16* Val_array);
LOCAL_INLINE sint8 Ifx_Prv_IntLkUpCur_u8_s8_Inl(uint8 Xin, uint8 N, const uint8* X_array, const sint8* Val_array);
LOCAL_INLINE uint16 Ifx_Prv_IntLkUpCur_u8_u16_Inl(uint8 Xin, uint8 N, const uint8* X_array, const uint16* Val_array);
LOCAL_INLINE uint8 Ifx_Prv_IntLkUpCur_u8_u8_Inl(uint8 Xin, uint8 N, const uint8* X_array, const uint8* Val_array);
LOCAL_INLINE sint16 Ifx_Prv_IntLkUpFixCur_s16_s16_Inl(sint16 Xin, sint16 N, const sint16* Val_array, sint16 Offset, 
                                                      sint16 Shift);
LOCAL_INLINE uint16 Ifx_Prv_IntLkUpFixCur_u16_u16_Inl(uint16 Xin, uint16 N, const uint16* Val_array, uint16 Offset, 
                                                      uint16 Shift);
LOCAL_INLINE sint16 Ifx_Prv_IntLkUpFixICur_s16_s16_Inl(sint16 Xin, sint16 N, const sint16* Val_array, sint16 Offset, 
                                                       sint16 Interval);
LOCAL_INLINE uint16 Ifx_Prv_IntLkUpFixICur_u16_u16_Inl(uint16 Xin, uint16 N, const uint16* Val_array, uint16 Offset, 
                                                       uint16 Interval);
LOCAL_INLINE sint16 Ifx_Prv_IpoCur_s16_Inl(const Ifx_DPResultU16_Type* const dpResult, const sint16* Val_array);
LOCAL_INLINE sint8 Ifx_Prv_IpoCur_s8_Inl(const Ifx_DPResultU16_Type* const dpResult, const sint8* Val_array);
LOCAL_INLINE uint16 Ifx_Prv_IpoCur_u16_Inl(const Ifx_DPResultU16_Type* const dpResult, const uint16* Val_array);
LOCAL_INLINE uint8 Ifx_Prv_IpoCur_u8_Inl(const Ifx_DPResultU16_Type* const dpResult, const uint8* Val_array);
LOCAL_INLINE sint16 Ifx_Prv_IpoMap_s16_Inl(const Ifx_DPResultU16_Type* const dpResultX, 
                                           const Ifx_DPResultU16_Type* const dpResultY, uint16 num_value, 
                                           const sint16* Val_array);
LOCAL_INLINE sint8 Ifx_Prv_IpoMap_s8_Inl(const Ifx_DPResultU16_Type* const dpResultX, 
                                         const Ifx_DPResultU16_Type* const dpResultY, uint16 num_value, 
                                         const sint8* Val_array);
LOCAL_INLINE uint16 Ifx_Prv_IpoMap_u16_Inl(const Ifx_DPResultU16_Type* const dpResultX, 
                                           const Ifx_DPResultU16_Type* const dpResultY, uint16 num_value, 
                                           const uint16* Val_array);
LOCAL_INLINE uint8 Ifx_Prv_IpoMap_u8_Inl(const Ifx_DPResultU16_Type* const dpResultX, 
                                         const Ifx_DPResultU16_Type* const dpResultY, uint16 num_value, 
                                         const uint8* Val_array);
LOCAL_INLINE sint16 Ifx_Prv_LkUpBaseMap_s16_Inl(const Ifx_DPResultU16_Type* const dpResultX, 
                                                const Ifx_DPResultU16_Type* const dpResultY, uint16 num_value, 
                                                const sint16* Val_array);
LOCAL_INLINE sint8 Ifx_Prv_LkUpBaseMap_s8_Inl(const Ifx_DPResultU16_Type* const dpResultX, 
                                              const Ifx_DPResultU16_Type* const dpResultY, uint16 num_value, 
                                              const sint8* Val_array);
LOCAL_INLINE uint16 Ifx_Prv_LkUpBaseMap_u16_Inl(const Ifx_DPResultU16_Type* const dpResultX, 
                                                const Ifx_DPResultU16_Type* const dpResultY, uint16 num_value, 
                                                const uint16* Val_array);
LOCAL_INLINE uint8 Ifx_Prv_LkUpBaseMap_u8_Inl(const Ifx_DPResultU16_Type* const dpResultX, 
                                              const Ifx_DPResultU16_Type* const dpResultY, uint16 num_value, 
                                              const uint8* Val_array);
LOCAL_INLINE sint16 Ifx_Prv_LkUpCur_s16_Inl(const Ifx_DPResultU16_Type* const dpResult, const sint16* Val_array);
LOCAL_INLINE sint8 Ifx_Prv_LkUpCur_s8_Inl(const Ifx_DPResultU16_Type* const dpResult, const sint8* Val_array);
LOCAL_INLINE uint16 Ifx_Prv_LkUpCur_u16_Inl(const Ifx_DPResultU16_Type* const dpResult, const uint16* Val_array);
LOCAL_INLINE uint8 Ifx_Prv_LkUpCur_u8_Inl(const Ifx_DPResultU16_Type* const dpResult, const uint8* Val_array);
LOCAL_INLINE sint16 Ifx_Prv_LkUpMap_s16_Inl(const Ifx_DPResultU16_Type* const dpResultX, 
                                            const Ifx_DPResultU16_Type* const dpResultY, uint16 num_value, 
                                            const sint16* Val_array);
LOCAL_INLINE sint8 Ifx_Prv_LkUpMap_s8_Inl(const Ifx_DPResultU16_Type* const dpResultX, 
                                          const Ifx_DPResultU16_Type* const dpResultY, uint16 num_value, 
                                          const sint8* Val_array);
LOCAL_INLINE uint16 Ifx_Prv_LkUpMap_u16_Inl(const Ifx_DPResultU16_Type* const dpResultX, 
                                            const Ifx_DPResultU16_Type* const dpResultY, uint16 num_value, 
                                            const uint16* Val_array);
LOCAL_INLINE uint8 Ifx_Prv_LkUpMap_u8_Inl(const Ifx_DPResultU16_Type* const dpResultX, 
                                          const Ifx_DPResultU16_Type* const dpResultY, uint16 num_value, 
                                           const uint8* Val_array);
LOCAL_INLINE sint32 Ifx_Prv_IpoCalc_S32_Inl(sint32 V0_s32, sint32 V1_s32, sint32 Ratio_s32);
LOCAL_INLINE uint16_least Ifx_Prv_LkUpMapCalcIndex_Inl(const Ifx_DPResultU16_Type* const dpResultX,
                                                       const Ifx_DPResultU16_Type* const dpResultY,
                                                       uint16 num_value);
LOCAL_INLINE uint16_least Ifx_Prv_LkUpBaseMapCalcIndex_Inl(const Ifx_DPResultU16_Type* const dpResultX,
                                                           const Ifx_DPResultU16_Type* const dpResultY,
                                                           uint16 num_value);

/*
 **********************************************************************************************************************
 * Implementations
 **********************************************************************************************************************
 */

/**
 **********************************************************************************************************************
 * Ifx_IntIpoCur_s16_s16
 *
 * \brief Interpolation of an sint16 curve with a sint16 distrubution at a given position.
 *
 * Interpolates linear between two samples of a curve with distribution X and values Val at position Xin.
 * The input Xin and the number of samples must be given as value variable.
 * The distribution X and the values Val must be given as pointer variable.
 * If the input Xin is out of range, the result value is satured.
 * The usecase of this function is the linear interpolation of a single curve.
 *
 * Calculation:
 *   Result = Val[0] + ((Val[1]-Val[0]) * (Xin-X[0])) / (X[1]-X[0]))        if: X[min] <= Xin <= X[max]
 *   Result = Val[0]                                                        if: Xin <= X[min]
 *   Result = Val[1]                                                        if: Xin >= X[max]
 *
 *   Legend:
 *   X[0]:   position before Xin (setpoint)     Xin:    input position
 *   X[1]:   position after Xin                 X[min]: first position
 *   Val[0]: value at X[0]                      X[max]: last position
 *   Val[1]: value at X[1]
 *
 * Record-Layout: RlyCurve_S16_S16
 *
 * Restrictions:
 *   - Negative values and null are not allowed for number of samples N. Behaviour is not specified.
 *   - The minimum allowed value of N is 1. The maximum allowed value of N is 32767.
 *   - Due to integer divisions the calculated output can differ by +-1 from expected result.
 *
 * Dependencies:
 *   - Calls function Ifx_DPSearch_s16
 *   - Calls function Ifx_IpoCur_s16
 *
 * Resources:
 *   - Minimum memory-usage of one curve: 2 bytes + 4 bytes * N
 *     e.g. if N=10 then a minimum of 42 bytes are used; can be more depending on memory alignment
 *
 * \param       sint16          Xin         Input to distribution
 * \param       sint16          N           Number of samples
 * \param       const sint16 *  X_array     Pointer to array with distribution
 * \param       const sint16 *  Val_array   Pointer to array with values
 * \return      sint16                      Interpolated value
 **********************************************************************************************************************
 */
LOCAL_INLINE sint16 Ifx_Prv_IntIpoCur_s16_s16_Inl(sint16 Xin, sint16 N, const sint16* X_array, const sint16* Val_array)
{
    Ifx_DPResultU16_Type TmpSRes_st;
    Ifx_DPSearch_s16(&TmpSRes_st, Xin, N, X_array);

    return Ifx_IpoCur_s16(&TmpSRes_st, Val_array);
}

/**
 **********************************************************************************************************************
 * Ifx_IntIpoCur_s16_s8
 *
 * \brief Interpolation of an sint8 curve with a sint16 distrubution at a given position.
 *
 * Interpolates linear between two samples of a curve with distribution X and values Val at position Xin.
 * The input Xin and the number of samples must be given as value variable.
 * The distribution X and the values Val must be given as pointer variable.
 * If the input Xin is out of range, the result value is satured.
 * The usecase of this function is the linear interpolation of a single curve.
 *
 * Calculation:
 *   Result = Val[0] + ((Val[1]-Val[0]) * (Xin-X[0])) / (X[1]-X[0]))        if: X[min] <= Xin <= X[max]
 *   Result = Val[0]                                                        if: Xin <= X[min]
 *   Result = Val[1]                                                        if: Xin >= X[max]
 *
 *   Legend:
 *   X[0]:   position before Xin (setpoint)     Xin:    input position
 *   X[1]:   position after Xin                 X[min]: first position
 *   Val[0]: value at X[0]                      X[max]: last position
 *   Val[1]: value at X[1]
 *
 * Record-Layout: RlyCurve_S16_S8
 *
 * Restrictions:
 *   - Negative values and null are not allowed for number of samples N. Behaviour is not specified.
 *   - The minimum allowed value of N is 1. The maximum allowed value of N is 32767.
 *   - Due to integer divisions the calculated output can differ by +-1 from expected result.
 *
 * Dependencies:
 *   - Calls function Ifx_DPSearch_s16
 *   - Calls function Ifx_IpoCur_s8
 *
 * Resources:
 *   - Minimum memory-usage of one curve: 2 bytes + 4 bytes * N
 *     e.g. if N=10 then a minimum of 42 bytes are used; can be more depending on memory alignment
 *
 * \param       sint16          Xin         Input to distribution
 * \param       sint16          N           Number of samples
 * \param       const sint16 *  X_array     Pointer to array with distribution
 * \param       const sint8 *   Val_array   Pointer to array with values
 * \return      sint8                       Interpolated value
 **********************************************************************************************************************
 */
LOCAL_INLINE sint8 Ifx_Prv_IntIpoCur_s16_s8_Inl(sint16 Xin, sint16 N, const sint16* X_array, const sint8* Val_array)
{
    Ifx_DPResultU16_Type TmpSRes_st;
    Ifx_DPSearch_s16(&TmpSRes_st, Xin, N, X_array);

    return Ifx_IpoCur_s8(&TmpSRes_st, Val_array);
}

/**
 **********************************************************************************************************************
 * Ifx_IntIpoCur_s16_u16
 *
 * \brief Interpolation of an uint16 curve with a sint16 distrubution at a given position.
 *
 * Interpolates linear between two samples of a curve with distribution X and values Val at position Xin.
 * The input Xin and the number of samples must be given as value variable.
 * The distribution X and the values Val must be given as pointer variable.
 * If the input Xin is out of range, the result value is satured.
 * The usecase of this function is the linear interpolation of a single curve.
 *
 * Calculation:
 *   Result = Val[0] + ((Val[1]-Val[0]) * (Xin-X[0])) / (X[1]-X[0]))        if: X[min] <= Xin <= X[max]
 *   Result = Val[0]                                                        if: Xin <= X[min]
 *   Result = Val[1]                                                        if: Xin >= X[max]
 *
 *   Legend:
 *   X[0]:   position before Xin (setpoint)     Xin:    input position
 *   X[1]:   position after Xin                 X[min]: first position
 *   Val[0]: value at X[0]                      X[max]: last position
 *   Val[1]: value at X[1]
 *
 * Record-Layout: RlyCurve_S16_U16
 *
 * Restrictions:
 *   - Negative values and null are not allowed for number of samples N. Behaviour is not specified.
 *   - The minimum allowed value of N is 1. The maximum allowed value of N is 32767.
 *   - Due to integer divisions the calculated output can differ by +-1 from expected result.
 *
 * Dependencies:
 *   - Calls function Ifx_DPSearch_s16
 *   - Calls function Ifx_IpoCur_s16
 *
 * Resources:
 *   - Minimum memory-usage of one curve: 2 bytes + 4 bytes * N
 *     e.g. if N=10 then a minimum of 42 bytes are used; can be more depending on memory alignment
 *
 * \param       sint16          Xin         Input to distribution
 * \param       sint16          N           Number of samples
 * \param       const sint16 *  X_array     Pointer to array with distribution
 * \param       const uint16 *  Val_array   Pointer to array with values
 * \return      uint16                      Interpolated value
 **********************************************************************************************************************
 */
LOCAL_INLINE uint16 Ifx_Prv_IntIpoCur_s16_u16_Inl(sint16 Xin, sint16 N, const sint16* X_array, const uint16* Val_array)
{
    Ifx_DPResultU16_Type TmpSRes_st;
    Ifx_DPSearch_s16(&TmpSRes_st, Xin, N, X_array);

    return Ifx_IpoCur_u16(&TmpSRes_st, Val_array);
}

/**
 **********************************************************************************************************************
 * Ifx_IntIpoCur_s16_u8
 *
 * \brief Interpolation of an uint8 curve with a sint16 distrubution at a given position.
 *
 * Interpolates linear between two samples of a curve with distribution X and values Val at position Xin.
 * The input Xin and the number of samples must be given as value variable.
 * The distribution X and the values Val must be given as pointer variable.
 * If the input Xin is out of range, the result value is satured.
 * The usecase of this function is the linear interpolation of a single curve.
 *
 * Calculation:
 *   Result = Val[0] + ((Val[1]-Val[0]) * (Xin-X[0])) / (X[1]-X[0]))        if: X[min] <= Xin <= X[max]
 *   Result = Val[0]                                                        if: Xin <= X[min]
 *   Result = Val[1]                                                        if: Xin >= X[max]
 *
 *   Legend:
 *   X[0]:   position before Xin (setpoint)     Xin:    input position
 *   X[1]:   position after Xin                 X[min]: first position
 *   Val[0]: value at X[0]                      X[max]: last position
 *   Val[1]: value at X[1]
 *
 * Record-Layout: RlyCurve_S16_U8
 *
 * Restrictions:
 *   - Negative values and null are not allowed for number of samples N. Behaviour is not specified.
 *   - The minimum allowed value of N is 1. The maximum allowed value of N is 32767.
 *   - Due to integer divisions the calculated output can differ by +-1 from expected result.
 *
 * Dependencies:
 *   - Calls function Ifx_DPSearch_s16
 *   - Calls function Ifx_IpoCur_u8
 *
 * Resources:
 *   - Minimum memory-usage of one curve: 2 bytes + 4 bytes * N
 *     e.g. if N=10 then a minimum of 42 bytes are used; can be more depending on memory alignment
 *
 * \param       sint16          Xin         Input to distribution
 * \param       sint16          N           Number of samples
 * \param       const sint16 *  X_array     Pointer to array with distribution
 * \param       const uint8 *   Val_array   Pointer to array with values
 * \return      uint8                       Interpolated value
 **********************************************************************************************************************
 */
LOCAL_INLINE uint8 Ifx_Prv_IntIpoCur_s16_u8_Inl(sint16 Xin, sint16 N, const sint16* X_array, const uint8* Val_array)
{
    Ifx_DPResultU16_Type TmpSRes_st;
    Ifx_DPSearch_s16(&TmpSRes_st, Xin, N, X_array);

    return Ifx_IpoCur_u8(&TmpSRes_st, Val_array);
}

/**
 **********************************************************************************************************************
 * Ifx_IntIpoCur_s8_s16
 *
 * \brief Interpolation of an sint16 curve with a sint8 distrubution at a given position.
 *
 * Interpolates linear between two samples of a curve with distribution X and values Val at position Xin.
 * The input Xin and the number of samples must be given as value variable.
 * The distribution X and the values Val must be given as pointer variable.
 * If the input Xin is out of range, the result value is satured.
 * The usecase of this function is the linear interpolation of a single curve.
 *
 * Calculation:
 *   Result = Val[0] + ((Val[1]-Val[0]) * (Xin-X[0])) / (X[1]-X[0]))        if: X[min] <= Xin <= X[max]
 *   Result = Val[0]                                                        if: Xin <= X[min]
 *   Result = Val[1]                                                        if: Xin >= X[max]
 *
 *   Legend:
 *   X[0]:   position before Xin (setpoint)     Xin:    input position
 *   X[1]:   position after Xin                 X[min]: first position
 *   Val[0]: value at X[0]                      X[max]: last position
 *   Val[1]: value at X[1]
 *
 * Record-Layout: Curve_S8_S16
 *
 * Restrictions:
 *   - Negative values and null are not allowed for number of samples N. Behaviour is not specified.
 *   - The minimum allowed value of N is 1. The maximum allowed value of N is 127.
 *   - Due to integer divisions the calculated output can differ by +-1 from expected result.
 *
 * Dependencies:
 *   - Calls function Ifx_DPSearch_s8
 *   - Calls function Ifx_IpoCur_s16
 *
 * Resources:
 *   - Minimum memory-usage of one curve: 1 bytes + 2 bytes * N
 *     e.g. if N=10 then a minimum of 21 bytes are used; can be more depending on memory alignment
 *
 * \param       sint8           Xin         Input to distribution
 * \param       sint8           N           Number of samples
 * \param       const sint8 *   X_array     Pointer to array with distribution
 * \param       const sint16 *  Val_array   Pointer to array with values
 * \return      sint16                      Interpolated value
 ***************************************************************************************************
 */
LOCAL_INLINE sint16 Ifx_Prv_IntIpoCur_s8_s16_Inl(sint8 Xin, sint8 N, const sint8* X_array, const sint16* Val_array)
{
    Ifx_DPResultU16_Type TmpSRes_st;
    Ifx_DPSearch_s8(&TmpSRes_st, Xin, N, X_array);

    return Ifx_IpoCur_s16(&TmpSRes_st, Val_array);
}

/**
 **********************************************************************************************************************
 * Ifx_IntIpoCur_s8_s8
 *
 * \brief Interpolation of an sint8 curve with a sint8 distrubution at a given position.
 *
 * Interpolates linear between two samples of a curve with distribution X and values Val at position Xin.
 * The input Xin and the number of samples must be given as value variable.
 * The distribution X and the values Val must be given as pointer variable.
 * If the input Xin is out of range, the result value is satured.
 * The usecase of this function is the linear interpolation of a single curve.
 *
 * Calculation:
 *   Result = Val[0] + ((Val[1]-Val[0]) * (Xin-X[0])) / (X[1]-X[0]))        if: X[min] <= Xin <= X[max]
 *   Result = Val[0]                                                        if: Xin <= X[min]
 *   Result = Val[1]                                                        if: Xin >= X[max]
 *
 *   Legend:
 *   X[0]:   position before Xin (setpoint)     Xin:    input position
 *   X[1]:   position after Xin                 X[min]: first position
 *   Val[0]: value at X[0]                      X[max]: last position
 *   Val[1]: value at X[1]
 *
 * Record-Layout: Curve_S8_S8
 *
 * Restrictions:
 *   - Negative values and null are not allowed for number of samples N. Behaviour is not specified.
 *   - The minimum allowed value of N is 1. The maximum allowed value of N is 127.
 *   - Due to integer divisions the calculated output can differ by +-1 from expected result.
 *
 * Dependencies:
 *   - Calls function Ifx_DPSearch_s8
 *   - Calls function Ifx_IpoCur_s8
 *
 * Resources:
 *   - Minimum memory-usage of one curve: 1 bytes + 2 bytes * N
 *     e.g. if N=10 then a minimum of 21 bytes are used; can be more depending on memory alignment
 *
 * \param       sint8           Xin         Input to distribution
 * \param       sint8           N           Number of samples
 * \param       const sint8 *   X_array     Pointer to array with distribution
 * \param       const sint8 *   Val_array   Pointer to array with values
 * \return      sint8                       Interpolated value
 **********************************************************************************************************************
 */
LOCAL_INLINE sint8 Ifx_Prv_IntIpoCur_s8_s8_Inl(sint8 Xin, sint8 N, const sint8* X_array, const sint8* Val_array)
{
    Ifx_DPResultU16_Type TmpSRes_st;
    Ifx_DPSearch_s8(&TmpSRes_st, Xin, N, X_array);

    return Ifx_IpoCur_s8(&TmpSRes_st, Val_array);
}

/**
 **********************************************************************************************************************
 * Ifx_IntIpoCur_s8_u16
 *
 * \brief Interpolation of an uint16 curve with a sint8 distrubution at a given position.
 *
 * Interpolates linear between two samples of a curve with distribution X and values Val at position Xin.
 * The input Xin and the number of samples must be given as value variable.
 * The distribution X and the values Val must be given as pointer variable.
 * If the input Xin is out of range, the result value is satured.
 * The usecase of this function is the linear interpolation of a single curve.
 *
 * Calculation:
 *   Result = Val[0] + ((Val[1]-Val[0]) * (Xin-X[0])) / (X[1]-X[0]))        if: X[min] <= Xin <= X[max]
 *   Result = Val[0]                                                        if: Xin <= X[min]
 *   Result = Val[1]                                                        if: Xin >= X[max]
 *
 *   Legend:
 *   X[0]:   position before Xin (setpoint)     Xin:    input position
 *   X[1]:   position after Xin                 X[min]: first position
 *   Val[0]: value at X[0]                      X[max]: last position
 *   Val[1]: value at X[1]
 *
 * Record-Layout: Curve_S8_U16
 *
 * Restrictions:
 *   - Negative values and null are not allowed for number of samples N. Behaviour is not specified.
 *   - The minimum allowed value of N is 1. The maximum allowed value of N is 127.
 *   - Due to integer divisions the calculated output can differ by +-1 from expected result.
 *
 * Dependencies:
 *   - Calls function Ifx_DPSearch_s8
 *   - Calls function Ifx_IpoCur_u16
 *
 * Resources:
 *   - Minimum memory-usage of one curve: 1 bytes + 2 bytes * N
 *     e.g. if N=10 then a minimum of 21 bytes are used; can be more depending on memory alignment
 *
 * \param       sint8           Xin         Input value where the interpolation will be calculated at
 * \param       sint8           N           Number of samples in distribution and data
 * \param       const sint8 *   X_array     Pointer to array with axis distribution
 * \param       const uint16 *  Val_array   Pointer to array with data
 * \return      uint16                      Result of interpolation
 **********************************************************************************************************************
 */
LOCAL_INLINE uint16 Ifx_Prv_IntIpoCur_s8_u16_Inl(sint8 Xin, sint8 N, const sint8* X_array, const uint16* Val_array)
{
    Ifx_DPResultU16_Type TmpSRes_st;
    Ifx_DPSearch_s8(&TmpSRes_st, Xin, N, X_array);

    return Ifx_IpoCur_u16(&TmpSRes_st, Val_array);
}

/**
 **********************************************************************************************************************
 * Ifx_IntIpoCur_s8_u8
 *
 * \brief Interpolation of an uint8 curve with a sint8 distrubution at a given position.
 *
 * Interpolates linear between two samples of a curve with distribution X and values Val at position Xin.
 * The input Xin and the number of samples must be given as value variable.
 * The distribution X and the values Val must be given as pointer variable.
 * If the input Xin is out of range, the result value is satured.
 * The usecase of this function is the linear interpolation of a single curve.
 *
 * Calculation:
 *   Result = Val[0] + ((Val[1]-Val[0]) * (Xin-X[0])) / (X[1]-X[0]))        if: X[min] <= Xin <= X[max]
 *   Result = Val[0]                                                        if: Xin <= X[min]
 *   Result = Val[1]                                                        if: Xin >= X[max]
 *
 *   Legend:
 *   X[0]:   position before Xin (setpoint)     Xin:    input position
 *   X[1]:   position after Xin                 X[min]: first position
 *   Val[0]: value at X[0]                      X[max]: last position
 *   Val[1]: value at X[1]
 *
 * Record-Layout: Curve_S8_U8
 *
 * Restrictions:
 *   - Negative values and null are not allowed for number of samples N. Behaviour is not specified.
 *   - The minimum allowed value of N is 1. The maximum allowed value of N is 127.
 *   - Due to integer divisions the calculated output can differ by +-1 from expected result.
 *
 * Dependencies:
 *   - Calls function Ifx_DPSearch_s8
 *   - Calls function Ifx_IpoCur_u8
 *
 * Resources:
 *   - Minimum memory-usage of one curve: 1 bytes + 2 bytes * N
 *     e.g. if N=10 then a minimum of 21 bytes are used; can be more depending on memory alignment
 *
 * \param       sint8           Xin         Input value where the interpolation will be calculated at
 * \param       sint8           N           Number of samples in distribution and data
 * \param       const sint8 *   X_array     Pointer to array with axis distribution
 * \param       const uint8 *   Val_array   Pointer to array with data
 * \return      uint8                       Result of interpolation
 **********************************************************************************************************************
 */
LOCAL_INLINE uint8 Ifx_Prv_IntIpoCur_s8_u8_Inl(sint8 Xin, sint8 N, const sint8* X_array, const uint8* Val_array)
{
    Ifx_DPResultU16_Type TmpSRes_st;
    Ifx_DPSearch_s8(&TmpSRes_st, Xin, N, X_array);

    return Ifx_IpoCur_u8(&TmpSRes_st, Val_array);
}

/**
 **********************************************************************************************************************
 * Ifx_IntIpoCur_u16_s16
 *
 * \brief Interpolation of an sint16 curve with a uint16 distrubution at a given position.
 *
 * Interpolates linear between two samples of a curve with distribution X and values Val at position Xin.
 * The input Xin and the number of samples must be given as value variable.
 * The distribution X and the values Val must be given as pointer variable.
 * If the input Xin is out of range, the result value is satured.
 * The usecase of this function is the linear interpolation of a single curve.
 *
 * Calculation:
 *   Result = Val[0] + ((Val[1]-Val[0]) * (Xin-X[0])) / (X[1]-X[0]))        if: X[min] <= Xin <= X[max]
 *   Result = Val[0]                                                        if: Xin <= X[min]
 *   Result = Val[1]                                                        if: Xin >= X[max]
 *
 *   Legend:
 *   X[0]:   position before Xin (setpoint)     Xin:    input position
 *   X[1]:   position after Xin                 X[min]: first position
 *   Val[0]: value at X[0]                      X[max]: last position
 *   Val[1]: value at X[1]
 *
 * Record-Layout: RlyCurve_U16_S16
 *
 * Restrictions:
 *   - Null is not allowed for number of samples N. Behaviour is not specified.
 *   - The minimum allowed value of N is 1. The maximum allowed value of N is 65535.
 *   - Due to integer divisions the calculated output can differ by +-1 from expected result.
 *
 * Dependencies:
 *   - Calls function Ifx_DPSearch_u16
 *   - Calls function Ifx_IpoCur_s16
 *
 * Resources:
 *   - Minimum memory-usage of one curve: 2 bytes + 4 bytes * N
 *     e.g. if N=10 then a minimum of 42 bytes are used; can be more depending on memory alignment
 *
 * \param       uint16          Xin         Input to distribution
 * \param       uint16          N           Number of samples
 * \param       const uint16 *  X_array     Pointer to array with distribution
 * \param       const sint16 *  Val_array   Pointer to array with values
 * \return      sint16                      Interpolated value
 **********************************************************************************************************************
 */
LOCAL_INLINE sint16 Ifx_Prv_IntIpoCur_u16_s16_Inl(uint16 Xin, uint16 N, const uint16* X_array, const sint16* Val_array)
{
    Ifx_DPResultU16_Type TmpSRes_st;
    Ifx_DPSearch_u16(&TmpSRes_st, Xin, N, X_array);

    return Ifx_IpoCur_s16(&TmpSRes_st, Val_array);
}

/**
 **********************************************************************************************************************
 * Ifx_IntIpoCur_u16_s8
 *
 * \brief Interpolation of an sint8 curve with a uint16 distrubution at a given position.
 *
 * Interpolates linear between two samples of a curve with distribution X and values Val at position Xin.
 * The input Xin and the number of samples must be given as value variable.
 * The distribution X and the values Val must be given as pointer variable.
 * If the input Xin is out of range, the result value is satured.
 * The usecase of this function is the linear interpolation of a single curve.
 *
 * Calculation:
 *   Result = Val[0] + ((Val[1]-Val[0]) * (Xin-X[0])) / (X[1]-X[0]))        if: X[min] <= Xin <= X[max]
 *   Result = Val[0]                                                        if: Xin <= X[min]
 *   Result = Val[1]                                                        if: Xin >= X[max]
 *
 *   Legend:
 *   X[0]:   position before Xin (setpoint)     Xin:    input position
 *   X[1]:   position after Xin                 X[min]: first position
 *   Val[0]: value at X[0]                      X[max]: last position
 *   Val[1]: value at X[1]
 *
 * Record-Layout: RlyCurve_U16_S8
 *
 * Restrictions:
 *   - Null is not allowed for number of samples N. Behaviour is not specified.
 *   - The minimum allowed value of N is 1. The maximum allowed value of N is 65535.
 *   - Due to integer divisions the calculated output can differ by +-1 from expected result.
 *
 * Dependencies:
 *   - Calls function Ifx_DPSearch_u16
 *   - Calls function Ifx_IpoCur_s8
 *
 * Resources:
 *   - Minimum memory-usage of one curve: 2 bytes + 4 bytes * N
 *     e.g. if N=10 then a minimum of 42 bytes are used; can be more depending on memory alignment
 *
 * \param       uint16          Xin         Input to distribution
 * \param       uint16          N           Number of samples
 * \param       const uint16 *  X_array     Pointer to array with distribution
 * \param       const sint8 *   Val_array   Pointer to array with values
 * \return      sint8                       Interpolated value
 **********************************************************************************************************************
 */
LOCAL_INLINE sint8 Ifx_Prv_IntIpoCur_u16_s8_Inl(uint16 Xin, uint16 N, const uint16* X_array, const sint8* Val_array)
{
    Ifx_DPResultU16_Type TmpSRes_st;
    Ifx_DPSearch_u16(&TmpSRes_st, Xin, N, X_array);

    return Ifx_IpoCur_s8(&TmpSRes_st, Val_array);
}

/**
 **********************************************************************************************************************
 * Ifx_IntIpoCur_u16_u16
 *
 * \brief Interpolation of an uint16 curve with a uint16 distrubution at a given position.
 *
 * Interpolates linear between two samples of a curve with distribution X and values Val at position Xin.
 * The input Xin and the number of samples must be given as value variable.
 * The distribution X and the values Val must be given as pointer variable.
 * If the input Xin is out of range, the result value is satured.
 * The usecase of this function is the linear interpolation of a single curve.
 *
 * Calculation:
 *   Result = Val[0] + ((Val[1]-Val[0]) * (Xin-X[0])) / (X[1]-X[0]))        if: X[min] <= Xin <= X[max]
 *   Result = Val[0]                                                        if: Xin <= X[min]
 *   Result = Val[1]                                                        if: Xin >= X[max]
 *
 *   Legend:
 *   X[0]:   position before Xin (setpoint)     Xin:    input position
 *   X[1]:   position after Xin                 X[min]: first position
 *   Val[0]: value at X[0]                      X[max]: last position
 *   Val[1]: value at X[1]
 *
 * Record-Layout: RlyCurve_U16_U16
 *
 * Restrictions:
 *   - Null is not allowed for number of samples N. Behaviour is not specified.
 *   - The minimum allowed value of N is 1. The maximum allowed value of N is 65535.
 *   - Due to integer divisions the calculated output can differ by +-1 from expected result.
 *
 * Dependencies:
 *   - Calls function Ifx_DPSearch_u16
 *   - Calls function Ifx_IpoCur_u16
 *
 * Resources:
 *   - Minimum memory-usage of one curve: 2 bytes + 4 bytes * N
 *     e.g. if N=10 then a minimum of 42 bytes are used; can be more depending on memory alignment
 *
 * \param       uint16          Xin         Input to distribution
 * \param       uint16          N           Number of samples
 * \param       const uint16 *  X_array     Pointer to array with distribution
 * \param       const uint16 *  Val_array   Pointer to array with values
 * \return      uint16                      Interpolated value
 **********************************************************************************************************************
 */
LOCAL_INLINE uint16 Ifx_Prv_IntIpoCur_u16_u16_Inl(uint16 Xin, uint16 N, const uint16* X_array, const uint16* Val_array)
{
    Ifx_DPResultU16_Type TmpSRes_st;
    Ifx_DPSearch_u16(&TmpSRes_st, Xin, N, X_array);

    return Ifx_IpoCur_u16(&TmpSRes_st, Val_array);
}

/**
 **********************************************************************************************************************
 * Ifx_IntIpoCur_u16_u8
 *
 * \brief Interpolation of an uint8 curve with a uint16 distrubution at a given position.
 *
 * Interpolates linear between two samples of a curve with distribution X and values Val at position Xin.
 * The input Xin and the number of samples must be given as value variable.
 * The distribution X and the values Val must be given as pointer variable.
 * If the input Xin is out of range, the result value is satured.
 * The usecase of this function is the linear interpolation of a single curve.
 *
 * Calculation:
 *   Result = Val[0] + ((Val[1]-Val[0]) * (Xin-X[0])) / (X[1]-X[0]))        if: X[min] <= Xin <= X[max]
 *   Result = Val[0]                                                        if: Xin <= X[min]
 *   Result = Val[1]                                                        if: Xin >= X[max]
 *
 *   Legend:
 *   X[0]:   position before Xin (setpoint)     Xin:    input position
 *   X[1]:   position after Xin                 X[min]: first position
 *   Val[0]: value at X[0]                      X[max]: last position
 *   Val[1]: value at X[1]
 *
 * Record-Layout: RlyCurve_U16_U8
 *
 * Restrictions:
 *   - Null is not allowed for number of samples N. Behaviour is not specified.
 *   - The minimum allowed value of N is 1. The maximum allowed value of N is 65535.
 *   - Due to integer divisions the calculated output can differ by +-1 from expected result.
 *
 * Dependencies:
 *   - Calls function Ifx_DPSearch_u16
 *   - Calls function Ifx_IpoCur_u8
 *
 * Resources:
 *   - Minimum memory-usage of one curve: 2 bytes + 4 bytes * N
 *     e.g. if N=10 then a minimum of 42 bytes are used; can be more depending on memory alignment
 *
 * \param       uint16          Xin         Input to distribution
 * \param       uint16          N           Number of samples
 * \param       const uint16 *  X_array     Pointer to array with distribution
 * \param       const uint8 *   Val_array   Pointer to array with values
 * \return      uint8                       Interpolated value
 **********************************************************************************************************************
 */
LOCAL_INLINE uint8 Ifx_Prv_IntIpoCur_u16_u8_Inl(uint16 Xin, uint16 N, const uint16* X_array, const uint8* Val_array)
{
    Ifx_DPResultU16_Type TmpSRes_st;
    Ifx_DPSearch_u16(&TmpSRes_st, Xin, N, X_array);

    return Ifx_IpoCur_u8(&TmpSRes_st, Val_array);
}

/**
 **********************************************************************************************************************
 * Ifx_IntIpoCur_u8_s16
 *
 * \brief Interpolation of an sint16 curve with a uint8 distrubution at a given position.
 *
 * Interpolates linear between two samples of a curve with distribution X and values Val at position Xin.
 * The input Xin and the number of samples must be given as value variable.
 * The distribution X and the values Val must be given as pointer variable.
 * If the input Xin is out of range, the result value is satured.
 * The usecase of this function is the linear interpolation of a single curve.
 *
 * Calculation:
 *   Result = Val[0] + ((Val[1]-Val[0]) * (Xin-X[0])) / (X[1]-X[0]))        if: X[min] <= Xin <= X[max]
 *   Result = Val[0]                                                        if: Xin <= X[min]
 *   Result = Val[1]                                                        if: Xin >= X[max]
 *
 *   Legend:
 *   X[0]:   position before Xin (setpoint)     Xin:    input position
 *   X[1]:   position after Xin                 X[min]: first position
 *   Val[0]: value at X[0]                      X[max]: last position
 *   Val[1]: value at X[1]
 *
 * Record-Layout: RlyCurve_U8_S16
 *
 * Restrictions:
 *   - Null is not allowed for number of samples N. Behaviour is not specified.
 *   - The minimum allowed value of N is 1. The maximum allowed value of N is 255.
 *   - Due to integer divisions the calculated output can differ by +-1 from expected result.
 *
 * Dependencies:
 *   - Calls function Ifx_DPSearch_u8
 *   - Calls function Ifx_IpoCur_s16
 *
 * Resources:
 *   - Minimum memory-usage of one curve: 1 bytes + 2 bytes * N
 *     e.g. if N=10 then a minimum of 21 bytes are used; can be more depending on memory alignment
 *
 * \param       uint8           Xin         Input to distribution
 * \param       uint8           N           Number of samples
 * \param       const uint8 *   X_array     Pointer to array with distribution
 * \param       const sint16 *  Val_array   Pointer to array with values
 * \return      sint16                      Interpolated value
 **********************************************************************************************************************
 */
LOCAL_INLINE sint16 Ifx_Prv_IntIpoCur_u8_s16_Inl(uint8 Xin, uint8 N, const uint8* X_array, const sint16* Val_array)
{
    Ifx_DPResultU16_Type TmpSRes_st;
    Ifx_DPSearch_u8(&TmpSRes_st, Xin, N, X_array);

    return Ifx_IpoCur_s16(&TmpSRes_st, Val_array);
}

/**
 **********************************************************************************************************************
 * Ifx_IntIpoCur_u8_s8
 *
 * \brief Interpolation of an sint8 curve with a uint8 distrubution at a given position.
 *
 * Interpolates linear between two samples of a curve with distribution X and values Val at position Xin.
 * The input Xin and the number of samples must be given as value variable.
 * The distribution X and the values Val must be given as pointer variable.
 * If the input Xin is out of range, the result value is satured.
 * The usecase of this function is the linear interpolation of a single curve.
 *
 * Calculation:
 *   Result = Val[0] + ((Val[1]-Val[0]) * (Xin-X[0])) / (X[1]-X[0]))        if: X[min] <= Xin <= X[max]
 *   Result = Val[0]                                                        if: Xin <= X[min]
 *   Result = Val[1]                                                        if: Xin >= X[max]
 *
 *   Legend:
 *   X[0]:   position before Xin (setpoint)     Xin:    input position
 *   X[1]:   position after Xin                 X[min]: first position
 *   Val[0]: value at X[0]                      X[max]: last position
 *   Val[1]: value at X[1]
 *
 * Record-Layout: RlyCurve_U8_S8
 *
 * Restrictions:
 *   - Null is not allowed for number of samples N. Behaviour is not specified.
 *   - The minimum allowed value of N is 1. The maximum allowed value of N is 255.
 *   - Due to integer divisions the calculated output can differ by +-1 from expected result.
 *
 * Dependencies:
 *   - Calls function Ifx_DPSearch_u8
 *   - Calls function Ifx_IpoCur_s8
 *
 * Resources:
 *   - Minimum memory-usage of one curve: 1 bytes + 2 bytes * N
 *     e.g. if N=10 then a minimum of 21 bytes are used; can be more depending on memory alignment
 *
 * \param       uint8           Xin         Input to distribution
 * \param       uint8           N           Number of samples
 * \param       const uint8 *   X_array     Pointer to array with distribution
 * \param       const sint8 *   Val_array   Pointer to array with values
 * \return      sint8                       Interpolated value
 **********************************************************************************************************************
 */
LOCAL_INLINE sint8 Ifx_Prv_IntIpoCur_u8_s8_Inl(uint8 Xin, uint8 N, const uint8* X_array, const sint8* Val_array)
{
    Ifx_DPResultU16_Type TmpSRes_st;
    Ifx_DPSearch_u8(&TmpSRes_st, Xin, N, X_array);

    return Ifx_IpoCur_s8(&TmpSRes_st, Val_array);
}

/**
 **********************************************************************************************************************
 * Ifx_IntIpoCur_u8_u16
 *
 * \brief Interpolation of an uint16 curve with a uint8 distrubution at a given position.
 *
 * Interpolates linear between two samples of a curve with distribution X and values Val at position Xin.
 * The input Xin and the number of samples must be given as value variable.
 * The distribution X and the values Val must be given as pointer variable.
 * If the input Xin is out of range, the result value is satured.
 * The usecase of this function is the linear interpolation of a single curve.
 *
 * Calculation:
 *   Result = Val[0] + ((Val[1]-Val[0]) * (Xin-X[0])) / (X[1]-X[0]))        if: X[min] <= Xin <= X[max]
 *   Result = Val[0]                                                        if: Xin <= X[min]
 *   Result = Val[1]                                                        if: Xin >= X[max]
 *
 *   Legend:
 *   X[0]:   position before Xin (setpoint)     Xin:    input position
 *   X[1]:   position after Xin                 X[min]: first position
 *   Val[0]: value at X[0]                      X[max]: last position
 *   Val[1]: value at X[1]
 *
 * Record-Layout: RlyCurve_U8_U16
 *
 * Restrictions:
 *   - Null is not allowed for number of samples N. Behaviour is not specified.
 *   - The minimum allowed value of N is 1. The maximum allowed value of N is 255.
 *   - Due to integer divisions the calculated output can differ by +-1 from expected result.
 *
 * Dependencies:
 *   - Calls function Ifx_DPSearch_u8
 *   - Calls function Ifx_IpoCur_u16
 *
 * Resources:
 *   - Minimum memory-usage of one curve: 1 bytes + 2 bytes * N
 *     e.g. if N=10 then a minimum of 21 bytes are used; can be more depending on memory alignment
 *
 * \param       uint8           Xin         Input to distribution
 * \param       uint8           N           Number of samples
 * \param       const uint8 *   X_array     Pointer to array with distribution
 * \param       const uint16 *  Val_array   Pointer to array with values
 * \return      uint16                      Interpolated value
 **********************************************************************************************************************
 */
LOCAL_INLINE uint16 Ifx_Prv_IntIpoCur_u8_u16_Inl(uint8 Xin, uint8 N, const uint8* X_array, const uint16* Val_array)
{
    Ifx_DPResultU16_Type TmpSRes_st;
    Ifx_DPSearch_u8(&TmpSRes_st, Xin, N, X_array);

    return Ifx_IpoCur_u16(&TmpSRes_st, Val_array);
}

/**
 **********************************************************************************************************************
 * Ifx_IntIpoCur_u8_u8
 *
 * \brief Interpolation of an uint8 curve with a uint8 distrubution at a given position.
 *
 * Interpolates linear between two samples of a curve with distribution X and values Val at position Xin.
 * The input Xin and the number of samples must be given as value variable.
 * The distribution X and the values Val must be given as pointer variable.
 * If the input Xin is out of range, the result value is satured.
 * The usecase of this function is the linear interpolation of a single curve.
 *
 * Calculation:
 *   Result = Val[0] + ((Val[1]-Val[0]) * (Xin-X[0])) / (X[1]-X[0]))        if: X[min] <= Xin <= X[max]
 *   Result = Val[0]                                                        if: Xin <= X[min]
 *   Result = Val[1]                                                        if: Xin >= X[max]
 *
 *   Legend:
 *   X[0]:   position before Xin (setpoint)     Xin:    input position
 *   X[1]:   position after Xin                 X[min]: first position
 *   Val[0]: value at X[0]                      X[max]: last position
 *   Val[1]: value at X[1]
 *
 * Record-Layout: RlyCurve_U8_U8
 *
 * Restrictions:
 *   - Null is not allowed for number of samples N. Behaviour is not specified.
 *   - The minimum allowed value of N is 1. The maximum allowed value of N is 255.
 *   - Due to integer divisions the calculated output can differ by +-1 from expected result.
 *
 * Dependencies:
 *   - Calls function Ifx_DPSearch_u8
 *   - Calls function Ifx_IpoCur_u8
 *
 * Resources:
 *   - Minimum memory-usage of one curve: 1 bytes + 2 bytes * N
 *     e.g. if N=10 then a minimum of 21 bytes are used; can be more depending on memory alignment
 *
 * \param       uint8           Xin         Input to distribution
 * \param       uint8           N           Number of samples
 * \param       const uint8 *   X_array     Pointer to array with distribution
 * \param       const uint8 *   Val_array   Pointer to array with values
 * \return      uint8                       Interpolated value
 **********************************************************************************************************************
 */
LOCAL_INLINE uint8 Ifx_Prv_IntIpoCur_u8_u8_Inl(uint8 Xin, uint8 N, const uint8* X_array, const uint8* Val_array)
{
    Ifx_DPResultU16_Type TmpSRes_st;
    Ifx_DPSearch_u8(&TmpSRes_st, Xin, N, X_array);

    return Ifx_IpoCur_u8(&TmpSRes_st, Val_array);
}

/**
 **********************************************************************************************************************
 * Ifx_IntIpoMap_s16s16_s16
 *
 * \brief Interpolation of an sint16 map with sint16 and sint16 distrubutions at a given position.
 *
 * Interpolates linear between four samples of a map with distribution X, distruibution Y
 * and values Val at position Xin and Yin.
 * The input Xin, Yin and the number of samples must be given as value variable.
 * The distribution X, Y and the values Val must be given as pointer variable.
 * If the input Xin, Yin is out of range, the result value is satured.
 * The usecase of this function is the linear interpolation of a single map.
 *
 * Calculation:
 *  if: X[min] <= Xin <= X[max] and Y[min] <= Yin <= Y[max]
 *   VP1    = Val[0] + ((Val[1]-Val[0]) * (Yin-Y[0])) / (Y[1]-Y[0]))
 *   VP2    = Val[2] + ((Val[3]-Val[2]) * (Yin-Y[0])) / (Y[1]-Y[0]))
 *   Result = VP1    + ((VP2-VP1)       * (Xin-X[0])) / (X[1]-X[0]))
 *
 *  if: input X,Y is below/over X[min],Y[min]/X[max],Y[max] then the Result is satured to the edge-values of the map.
 *
 *   Legend:
 *   X[0]:   position before Xin (x-setpoint)   Xin:    input position on x-axis
 *   X[1]:   position after Xin                 X[min]: first position      Y[max]: last position
 *
 *   Y[0]:   position before Yin (y-setpoint)   Yin:    input position on x-axis
 *   Y[1]:   position after Yin                 Y[min]: first position      Y[max]: last position
 *
 *   Val[1]: value at X[0],Y[1]                 Val[3]: value at X[1],Y[1]
 *   Val[0]: value at X[0],Y[0]                 Val[2]: value at X[1],Y[0]
 *
 *   VP1, VP2: virtual point value 1,2
 *
 * Record-Layout: Map_S16S16_S16
 *
 * Restrictions:
 *   - Negative values and null are not allowed for number of samples Nx,Ny. Behaviour is not specified.
 *   - The minimum allowed value of Nx,Ny is 1. The maximum allowed value of Nx,Ny is 32767.
 *   - Due to integer divisions the calculated output can differ by +-2 from expected result.
 *
 * Dependencies:
 *   - Calls function Ifx_DPSearch_s16
 *   - Calls function Ifx_IpoMap_s16
 *
 * Resources:
 *   - Minimum memory-usage of one map: 4 bytes + 2 bytes * Nx + 2 bytes * Ny + 2 bytes * Nx *Ny
 *     e.g. if Nx=10, Ny=10 then a minimum of 244 bytes are used; can be more depending on memory alignment
 *
 * \param           sint16 Xin               Input to X distribution
 * \param           sint16 Yin               Input to Y distribution
 * \param           sint16 Nx                Number of X distribution samples
 * \param           sint16 Ny                Number of Y distribution samples
 * \param           const sint16* X_array    Pointer to array withX distribution
 * \param           const sint16* Y_array    Pointer to array withY distribution
 * \param           const sint16* Val_array  Pointer to array with values of the (Nx,Ny)-map
 * \return          sint16                   Interpolated value
 **********************************************************************************************************************
 */
LOCAL_INLINE sint16 Ifx_Prv_IntIpoMap_s16s16_s16_Inl(sint16 Xin, sint16 Yin, sint16 Nx, sint16 Ny, 
                                                     const sint16* X_array, const sint16* Y_array, 
                                                     const sint16* Val_array)
{
    Ifx_DPResultU16_Type TmpSResX_st, TmpSResY_st;
    Ifx_DPSearch_s16(&TmpSResX_st, Xin, Nx, X_array);
    Ifx_DPSearch_s16(&TmpSResY_st, Yin, Ny, Y_array);

    return(Ifx_IpoMap_s16(&TmpSResX_st, &TmpSResY_st, (uint16)Ny, Val_array));
}

/**
 **********************************************************************************************************************
 * Ifx_IntIpoMap_s16s16_s8
 *
 * \brief Interpolation of an sint8 map with sint16 and sint16 distrubutions at a given position.
 *
 * Interpolates linear between four samples of a map with distribution X, distruibution Y
 * and values Val at position Xin and Yin.
 * The input Xin, Yin and the number of samples must be given as value variable.
 * The distribution X, Y and the values Val must be given as pointer variable.
 * If the input Xin, Yin is out of range, the result value is satured.
 * The usecase of this function is the linear interpolation of a single map.
 *
 * Calculation:
 *  if: X[min] <= Xin <= X[max] and Y[min] <= Yin <= Y[max]
 *   VP1    = Val[0] + ((Val[1]-Val[0]) * (Yin-Y[0])) / (Y[1]-Y[0]))
 *   VP2    = Val[2] + ((Val[3]-Val[2]) * (Yin-Y[0])) / (Y[1]-Y[0]))
 *   Result = VP1    + ((VP2-VP1)       * (Xin-X[0])) / (X[1]-X[0]))
 *
 *  if: input X,Y is below/over X[min],Y[min]/X[max],Y[max] then the Result is satured to the edge-values of the map.
 *
 *   Legend:
 *   X[0]:   position before Xin (x-setpoint)   Xin:    input position on x-axis
 *   X[1]:   position after Xin                 X[min]: first position      Y[max]: last position
 *
 *   Y[0]:   position before Yin (y-setpoint)   Yin:    input position on x-axis
 *   Y[1]:   position after Yin                 Y[min]: first position      Y[max]: last position
 *
 *   Val[1]: value at X[0],Y[1]                 Val[3]: value at X[1],Y[1]
 *   Val[0]: value at X[0],Y[0]                 Val[2]: value at X[1],Y[0]
 *
 *   VP1, VP2: virtual point value 1,2
 *
 * Record-Layout: Map_S16S16_S8
 *
 * Restrictions:
 *   - Negative values and null are not allowed for number of samples Nx,Ny. Behaviour is not specified.
 *   - The minimum allowed value of Nx,Ny is 1. The maximum allowed value of Nx,Ny is 32767.
 *   - Due to integer divisions the calculated output can differ by +-2 from expected result.
 *
 * Dependencies:
 *   - Calls function Ifx_DPSearch_s16
 *   - Calls function Ifx_IpoMap_s8
 *
 * Resources:
 *   - Minimum memory-usage of one map: 4 bytes + 2 bytes * Nx + 2 bytes * Ny + 2 bytes * Nx *Ny
 *     e.g. if Nx=10, Ny=10 then a minimum of 244 bytes are used; can be more depending on memory alignment
 *
 * \param           sint16 Xin               Input to X distribution
 * \param           sint16 Yin               Input to Y distribution
 * \param           sint16 Nx                Number of X distribution samples
 * \param           sint16 Ny                Number of Y distribution samples
 * \param           const sint16* X_array    Pointer to array withX distribution
 * \param           const sint16* Y_array    Pointer to array withY distribution
 * \param           const sint8*  Val_array  Pointer to array with values of the (Nx,Ny)-map
 * \return          sint8                    Interpolated value
 **********************************************************************************************************************
 */
LOCAL_INLINE sint8 Ifx_Prv_IntIpoMap_s16s16_s8_Inl(sint16 Xin, sint16 Yin, sint16 Nx, sint16 Ny, const sint16* X_array, 
                                                   const sint16* Y_array, const sint8* Val_array)
{
    Ifx_DPResultU16_Type TmpSResX_st, TmpSResY_st;
    Ifx_DPSearch_s16(&TmpSResX_st, Xin, Nx, X_array);
    Ifx_DPSearch_s16(&TmpSResY_st, Yin, Ny, Y_array);

    return(Ifx_IpoMap_s8(&TmpSResX_st, &TmpSResY_st, (uint16)Ny, Val_array));
}

/**
 **********************************************************************************************************************
 * Ifx_IntIpoMap_s16s16_u16
 *
 * \brief Interpolation of an uint16 map with sint16 and sint16 distrubutions at a given position.
 *
 * Interpolates linear between four samples of a map with distribution X, distruibution Y
 * and values Val at position Xin and Yin.
 * The input Xin, Yin and the number of samples must be given as value variable.
 * The distribution X, Y and the values Val must be given as pointer variable.
 * If the input Xin, Yin is out of range, the result value is satured.
 * The usecase of this function is the linear interpolation of a single map.
 *
 * Calculation:
 *  if: X[min] <= Xin <= X[max] and Y[min] <= Yin <= Y[max]
 *   VP1    = Val[0] + ((Val[1]-Val[0]) * (Yin-Y[0])) / (Y[1]-Y[0]))
 *   VP2    = Val[2] + ((Val[3]-Val[2]) * (Yin-Y[0])) / (Y[1]-Y[0]))
 *   Result = VP1    + ((VP2-VP1)       * (Xin-X[0])) / (X[1]-X[0]))
 *
 *  if: input X,Y is below/over X[min],Y[min]/X[max],Y[max] then the Result is satured to the edge-values of the map.
 *
 *   Legend:
 *   X[0]:   position before Xin (x-setpoint)   Xin:    input position on x-axis
 *   X[1]:   position after Xin                 X[min]: first position      Y[max]: last position
 *
 *   Y[0]:   position before Yin (y-setpoint)   Yin:    input position on x-axis
 *   Y[1]:   position after Yin                 Y[min]: first position      Y[max]: last position
 *
 *   Val[1]: value at X[0],Y[1]                 Val[3]: value at X[1],Y[1]
 *   Val[0]: value at X[0],Y[0]                 Val[2]: value at X[1],Y[0]
 *
 *   VP1, VP2: virtual point value 1,2
 *
 * Record-Layout: Map_S16S16_U16
 *
 * Restrictions:
 *   - Negative values and null are not allowed for number of samples Nx,Ny. Behaviour is not specified.
 *   - The minimum allowed value of Nx,Ny is 1. The maximum allowed value of Nx,Ny is 32767.
 *   - Due to integer divisions the calculated output can differ by +-2 from expected result.
 *
 * Dependencies:
 *   - Calls function Ifx_DPSearch_s16
 *   - Calls function Ifx_IpoMap_u16
 *
 * Resources:
 *   - Minimum memory-usage of one map: 4 bytes + 2 bytes * Nx + 2 bytes * Ny + 2 bytes * Nx *Ny
 *     e.g. if Nx=10, Ny=10 then a minimum of 244 bytes are used; can be more depending on memory alignment
 *
 * \param           sint16 Xin               Input to X distribution
 * \param           sint16 Yin               Input to Y distribution
 * \param           sint16 Nx                Number of X distribution samples
 * \param           sint16 Ny                Number of Y distribution samples
 * \param           const sint16* X_array    Pointer to array withX distribution
 * \param           const sint16* Y_array    Pointer to array withY distribution
 * \param           const uint16* Val_array  Pointer to array with values of the (Nx,Ny)-map
 * \return          uint16                   Interpolated value
 **********************************************************************************************************************
 */
LOCAL_INLINE uint16 Ifx_Prv_IntIpoMap_s16s16_u16_Inl(sint16 Xin, sint16 Yin, sint16 Nx, sint16 Ny, 
                                                     const sint16* X_array, const sint16* Y_array, 
                                                     const uint16* Val_array)
{
    Ifx_DPResultU16_Type TmpSResX_st, TmpSResY_st;
    Ifx_DPSearch_s16(&TmpSResX_st, Xin, Nx, X_array);
    Ifx_DPSearch_s16(&TmpSResY_st, Yin, Ny, Y_array);

    return(Ifx_IpoMap_u16(&TmpSResX_st, &TmpSResY_st, (uint16)Ny, Val_array));
}

/**
 **********************************************************************************************************************
 * Ifx_IntIpoMap_s16s16_u8
 *
 * \brief Interpolation of an uint8 map with sint16 and sint16 distrubutions at a given position.
 *
 * Interpolates linear between four samples of a map with distribution X, distruibution Y
 * and values Val at position Xin and Yin.
 * The input Xin, Yin and the number of samples must be given as value variable.
 * The distribution X, Y and the values Val must be given as pointer variable.
 * If the input Xin, Yin is out of range, the result value is satured.
 * The usecase of this function is the linear interpolation of a single map.
 *
 * Calculation:
 *  if: X[min] <= Xin <= X[max] and Y[min] <= Yin <= Y[max]
 *   VP1    = Val[0] + ((Val[1]-Val[0]) * (Yin-Y[0])) / (Y[1]-Y[0]))
 *   VP2    = Val[2] + ((Val[3]-Val[2]) * (Yin-Y[0])) / (Y[1]-Y[0]))
 *   Result = VP1    + ((VP2-VP1)       * (Xin-X[0])) / (X[1]-X[0]))
 *
 *  if: input X,Y is below/over X[min],Y[min]/X[max],Y[max] then the Result is satured to the edge-values of the map.
 *
 *   Legend:
 *   X[0]:   position before Xin (x-setpoint)   Xin:    input position on x-axis
 *   X[1]:   position after Xin                 X[min]: first position      Y[max]: last position
 *
 *   Y[0]:   position before Yin (y-setpoint)   Yin:    input position on x-axis
 *   Y[1]:   position after Yin                 Y[min]: first position      Y[max]: last position
 *
 *   Val[1]: value at X[0],Y[1]                 Val[3]: value at X[1],Y[1]
 *   Val[0]: value at X[0],Y[0]                 Val[2]: value at X[1],Y[0]
 *
 *   VP1, VP2: virtual point value 1,2
 *
 * Record-Layout: Map_S16S16_U8
 *
 * Restrictions:
 *   - Negative values and null are not allowed for number of samples Nx,Ny. Behaviour is not specified.
 *   - The minimum allowed value of Nx,Ny is 1. The maximum allowed value of Nx,Ny is 32767.
 *   - Due to integer divisions the calculated output can differ by +-2 from expected result.
 *
 * Dependencies:
 *   - Calls function Ifx_DPSearch_s16
 *   - Calls function Ifx_IpoMap_u8
 *
 * Resources:
 *   - Minimum memory-usage of one map: 4 bytes + 2 bytes * Nx + 2 bytes * Ny + 2 bytes * Nx *Ny
 *     e.g. if Nx=10, Ny=10 then a minimum of 244 bytes are used; can be more depending on memory alignment
 *
 * \param           sint16 Xin               Input to X distribution
 * \param           sint16 Yin               Input to Y distribution
 * \param           sint16 Nx                Number of X distribution samples
 * \param           sint16 Ny                Number of Y distribution samples
 * \param           const sint16* X_array    Pointer to array withX distribution
 * \param           const sint16* Y_array    Pointer to array withY distribution
 * \param           const uint8*  Val_array  Pointer to array with values of the (Nx,Ny)-map
 * \return          uint8                    Interpolated value
 **********************************************************************************************************************
 */
LOCAL_INLINE uint8 Ifx_Prv_IntIpoMap_s16s16_u8_Inl(sint16 Xin, sint16 Yin, sint16 Nx, sint16 Ny, const sint16* X_array, 
                                                   const sint16* Y_array, const uint8* Val_array)
{
    Ifx_DPResultU16_Type TmpSResX_st, TmpSResY_st;
    Ifx_DPSearch_s16(&TmpSResX_st, Xin, Nx, X_array);
    Ifx_DPSearch_s16(&TmpSResY_st, Yin, Ny, Y_array);

    return(Ifx_IpoMap_u8(&TmpSResX_st, &TmpSResY_st, (uint16)Ny, Val_array));
}

/**
 **********************************************************************************************************************
 * Ifx_IntIpoMap_s16u8_s16
 *
 * \brief Interpolation of an sint16 map with sint16 and uint8 distrubutions at a given position.
 *
 * Interpolates linear between four samples of a map with distribution X, distruibution Y
 * and values Val at position Xin and Yin.
 * The input Xin, Yin and the number of samples must be given as value variable.
 * The distribution X, Y and the values Val must be given as pointer variable.
 * If the input Xin, Yin is out of range, the result value is satured.
 * The usecase of this function is the linear interpolation of a single map.
 *
 * Calculation:
 *  if: X[min] <= Xin <= X[max] and Y[min] <= Yin <= Y[max]
 *   VP1    = Val[0] + ((Val[1]-Val[0]) * (Yin-Y[0])) / (Y[1]-Y[0]))
 *   VP2    = Val[2] + ((Val[3]-Val[2]) * (Yin-Y[0])) / (Y[1]-Y[0]))
 *   Result = VP1    + ((VP2-VP1)       * (Xin-X[0])) / (X[1]-X[0]))
 *
 *  if: input X,Y is below/over X[min],Y[min]/X[max],Y[max] then the Result is satured to the edge-values of the map.
 *
 *   Legend:
 *   X[0]:   position before Xin (x-setpoint)   Xin:    input position on x-axis
 *   X[1]:   position after Xin                 X[min]: first position      Y[max]: last position
 *
 *   Y[0]:   position before Yin (y-setpoint)   Yin:    input position on x-axis
 *   Y[1]:   position after Yin                 Y[min]: first position      Y[max]: last position
 *
 *   Val[1]: value at X[0],Y[1]                 Val[3]: value at X[1],Y[1]
 *   Val[0]: value at X[0],Y[0]                 Val[2]: value at X[1],Y[0]
 *
 *   VP1, VP2: virtual point value 1,2
 *
 * Record-Layout: Map_S16U8_S16
 *
 * Restrictions:
 *   - Negative values and null are not allowed for number of samples Nx,Ny. Behaviour is not specified.
 *   - The minimum allowed value of Nx,Ny is 1. The maximum allowed value of Nx/Ny is 32767/256.
 *   - Due to integer divisions the calculated output can differ by +-2 from expected result.
 *
 * Dependencies:
 *   - Calls function Ifx_DPSearch_u8/S16
 *   - Calls function Ifx_IpoMap_s16
 *
 * Resources:
 *   - Minimum memory-usage of one map: 4 bytes + 2 bytes * Nx + 1 bytes * Ny + 2 bytes * Nx *Ny
 *     e.g. if Nx=10, Ny=10 then a minimum of 234 bytes are used; can be more depending on memory alignment
 *
 * \param           sint16          Xin         Input to X distribution
 * \param           uint8           Yin         Input to Y distribution
 * \param           sint16          Nx          Number of X distribution samples
 * \param           sint16          Ny          Number of Y distribution samples
 * \param           const sint16*   X_array     Pointer to array withX distribution
 * \param           const uint8 *   Y_array     Pointer to array withY distribution
 * \param           const sint16*   Val_array   Pointer to array with values of the (Nx,Ny)-map
 * \return          sint16                      Interpolated value
 **********************************************************************************************************************
 */
LOCAL_INLINE sint16 Ifx_Prv_IntIpoMap_s16u8_s16_Inl(sint16 Xin, uint8 Yin, sint16 Nx, sint16 Ny, const sint16* X_array, 
                                                    const uint8* Y_array, const sint16* Val_array)
{
    Ifx_DPResultU16_Type TmpSResX_st, TmpSResY_st;
    Ifx_DPSearch_s16(&TmpSResX_st, Xin, Nx, X_array);
    Ifx_DPSearch_u8(&TmpSResY_st, Yin, (uint8)Ny, Y_array);

    return(Ifx_IpoMap_s16(&TmpSResX_st, &TmpSResY_st, (uint16)Ny, Val_array));
}

/**
 **********************************************************************************************************************
 * Ifx_IntIpoMap_s16u8_u16
 *
 * \brief Interpolation of an uint16 map with sint16 and uint8 distrubutions at a given position.
 *
 * Interpolates linear between four samples of a map with distribution X, distruibution Y
 * and values Val at position Xin and Yin.
 * The input Xin, Yin and the number of samples must be given as value variable.
 * The distribution X, Y and the values Val must be given as pointer variable.
 * If the input Xin, Yin is out of range, the result value is satured.
 * The usecase of this function is the linear interpolation of a single map.
 *
 * Calculation:
 *  if: X[min] <= Xin <= X[max] and Y[min] <= Yin <= Y[max]
 *   VP1    = Val[0] + ((Val[1]-Val[0]) * (Yin-Y[0])) / (Y[1]-Y[0]))
 *   VP2    = Val[2] + ((Val[3]-Val[2]) * (Yin-Y[0])) / (Y[1]-Y[0]))
 *   Result = VP1    + ((VP2-VP1)       * (Xin-X[0])) / (X[1]-X[0]))
 *
 *  if: input X,Y is below/over X[min],Y[min]/X[max],Y[max] then the Result is satured to the edge-values of the map.
 *
 *   Legend:
 *   X[0]:   position before Xin (x-setpoint)   Xin:    input position on x-axis
 *   X[1]:   position after Xin                 X[min]: first position      Y[max]: last position
 *
 *   Y[0]:   position before Yin (y-setpoint)   Yin:    input position on x-axis
 *   Y[1]:   position after Yin                 Y[min]: first position      Y[max]: last position
 *
 *   Val[1]: value at X[0],Y[1]                 Val[3]: value at X[1],Y[1]
 *   Val[0]: value at X[0],Y[0]                 Val[2]: value at X[1],Y[0]
 *
 *   VP1, VP2: virtual point value 1,2
 *
 * Record-Layout: Map_S16U8_U16
 *
 * Restrictions:
 *   - Negative values and null are not allowed for number of samples Nx,Ny. Behaviour is not specified.
 *   - The minimum allowed value of Nx,Ny is 1. The maximum allowed value of Nx/Ny is 32767/256.
 *   - Due to integer divisions the calculated output can differ by +-2 from expected result.
 *
 * Dependencies:
 *   - Calls function Ifx_DPSearch_u8/S16
 *   - Calls function Ifx_IpoMap_u16
 *
 * Resources:
 *   - Minimum memory-usage of one map: 4 bytes + 2 bytes * Nx + 1 bytes * Ny + 2 bytes * Nx *Ny
 *     e.g. if Nx=10, Ny=10 then a minimum of 234 bytes are used; can be more depending on memory alignment
 *
 * \param           sint16          Xin         Input to X distribution
 * \param           uint8           Yin         Input to Y distribution
 * \param           sint16          Nx          Number of X distribution samples
 * \param           sint16          Ny          Number of Y distribution samples
 * \param           const sint16*   X_array     Pointer to array withX distribution
 * \param           const uint8 *   Y_array     Pointer to array withY distribution
 * \param           const uint16*   Val_array   Pointer to array with values of the (Nx,Ny)-map
 * \return          uint16                      Interpolated value
 **********************************************************************************************************************
 */
LOCAL_INLINE uint16 Ifx_Prv_IntIpoMap_s16u8_u16_Inl(sint16 Xin, uint8 Yin, sint16 Nx, sint16 Ny, const sint16* X_array, 
                                                    const uint8* Y_array, const uint16* Val_array)
{
    Ifx_DPResultU16_Type TmpSResX_st, TmpSResY_st;
    Ifx_DPSearch_s16(&TmpSResX_st, Xin, Nx, X_array);
    Ifx_DPSearch_u8(&TmpSResY_st, Yin, (uint8)Ny, Y_array);

    return(Ifx_IpoMap_u16(&TmpSResX_st, &TmpSResY_st, (uint16)Ny, Val_array));
}

/**
 **********************************************************************************************************************
 * Ifx_IntIpoMap_s16u8_u8
 *
 * \brief Interpolation of an uint8 map with sint16 and uint8 distrubutions at a given position.
 *
 * Interpolates linear between four samples of a map with distribution X, distruibution Y
 * and values Val at position Xin and Yin.
 * The input Xin, Yin and the number of samples must be given as value variable.
 * The distribution X, Y and the values Val must be given as pointer variable.
 * If the input Xin, Yin is out of range, the result value is satured.
 * The usecase of this function is the linear interpolation of a single map.
 *
 * Calculation:
 *  if: X[min] <= Xin <= X[max] and Y[min] <= Yin <= Y[max]
 *   VP1    = Val[0] + ((Val[1]-Val[0]) * (Yin-Y[0])) / (Y[1]-Y[0]))
 *   VP2    = Val[2] + ((Val[3]-Val[2]) * (Yin-Y[0])) / (Y[1]-Y[0]))
 *   Result = VP1    + ((VP2-VP1)       * (Xin-X[0])) / (X[1]-X[0]))
 *
 *  if: input X,Y is below/over X[min],Y[min]/X[max],Y[max] then the Result is satured to the edge-values of the map.
 *
 *   Legend:
 *   X[0]:   position before Xin (x-setpoint)   Xin:    input position on x-axis
 *   X[1]:   position after Xin                 X[min]: first position      Y[max]: last position
 *
 *   Y[0]:   position before Yin (y-setpoint)   Yin:    input position on x-axis
 *   Y[1]:   position after Yin                 Y[min]: first position      Y[max]: last position
 *
 *   Val[1]: value at X[0],Y[1]                 Val[3]: value at X[1],Y[1]
 *   Val[0]: value at X[0],Y[0]                 Val[2]: value at X[1],Y[0]
 *
 *   VP1, VP2: virtual point value 1,2
 *
 * Record-Layout: Map_S16U8_U8
 *
 * Restrictions:
 *   - Negative values and null are not allowed for number of samples Nx,Ny. Behaviour is not specified.
 *   - The minimum allowed value of Nx,Ny is 1. The maximum allowed value of Nx/Ny is 32767/256.
 *   - Due to integer divisions the calculated output can differ by +-2 from expected result.
 *
 * Dependencies:
 *   - Calls function Ifx_DPSearch_u8/S16
 *   - Calls function Ifx_IpoMap_u8
 *
 * Resources:
 *   - Minimum memory-usage of one map: 4 bytes + 2 bytes * Nx + 1 bytes * Ny + 1 bytes * Nx *Ny
 *     e.g. if Nx=10, Ny=10 then a minimum of 134 bytes are used; can be more depending on memory alignment
 *
 * \param           sint16          Xin         Input to X distribution
 * \param           uint8           Yin         Input to Y distribution
 * \param           sint16          Nx          Number of X distribution samples
 * \param           sint16          Ny          Number of Y distribution samples
 * \param           const sint16*   X_array     Pointer to array withX distribution
 * \param           const uint8 *   Y_array     Pointer to array withY distribution
 * \param           const uint8 *   Val_array   Pointer to array with values of the (Nx,Ny)-map
 * \return          uint8                       Interpolated value
 **********************************************************************************************************************
 */
LOCAL_INLINE uint8 Ifx_Prv_IntIpoMap_s16u8_u8_Inl(sint16 Xin, uint8 Yin, sint16 Nx, sint16 Ny, const sint16* X_array, 
                                                  const uint8* Y_array, const uint8* Val_array)
{
    Ifx_DPResultU16_Type TmpSResX_st, TmpSResY_st;
    Ifx_DPSearch_s16(&TmpSResX_st, Xin, Nx, X_array);
    Ifx_DPSearch_u8(&TmpSResY_st, Yin, (uint8)Ny, Y_array);

    return(Ifx_IpoMap_u8(&TmpSResX_st, &TmpSResY_st, (uint16)Ny, Val_array));
}

/**
 **********************************************************************************************************************
 * Ifx_IntIpoMap_s8s8_s8
 *
 * \brief Interpolation of an sint8 map with sint8 and sint8 distrubutions at a given position.
 *
 * Interpolates linear between four samples of a map with distribution X, distruibution Y
 * and values Val at position Xin and Yin.
 * The input Xin, Yin and the number of samples must be given as value variable.
 * The distribution X, Y and the values Val must be given as pointer variable.
 * If the input Xin, Yin is out of range, the result value is satured.
 * The usecase of this function is the linear interpolation of a single map.
 *
 * Calculation:
 *  if: X[min] <= Xin <= X[max] and Y[min] <= Yin <= Y[max]
 *   VP1    = Val[0] + ((Val[1]-Val[0]) * (Yin-Y[0])) / (Y[1]-Y[0]))
 *   VP2    = Val[2] + ((Val[3]-Val[2]) * (Yin-Y[0])) / (Y[1]-Y[0]))
 *   Result = VP1    + ((VP2-VP1)       * (Xin-X[0])) / (X[1]-X[0]))
 *
 *  if: input X,Y is below/over X[min],Y[min]/X[max],Y[max] then the Result is satured to the edge-values of the map.
 *
 *   Legend:
 *   X[0]:   position before Xin (x-setpoint)   Xin:    input position on x-axis
 *   X[1]:   position after Xin                 X[min]: first position      Y[max]: last position
 *
 *   Y[0]:   position before Yin (y-setpoint)   Yin:    input position on x-axis
 *   Y[1]:   position after Yin                 Y[min]: first position      Y[max]: last position
 *
 *   Val[1]: value at X[0],Y[1]                 Val[3]: value at X[1],Y[1]
 *   Val[0]: value at X[0],Y[0]                 Val[2]: value at X[1],Y[0]
 *
 *   VP1, VP2: virtual point value 1,2
 *
 * Record-Layout: Map_S8S8_S8
 *
 * Restrictions:
 *   - Negative values and null are not allowed for number of samples Nx,Ny. Behaviour is not specified.
 *   - The minimum allowed value of Nx,Ny is 1. The maximum allowed value of Nx,Ny is 127.
 *   - Due to integer divisions the calculated output can differ by +-2 from expected result.
 *
 * Dependencies:
 *   - Calls function Ifx_DPSearch_s8
 *   - Calls function Ifx_IpoMap_s8
 *
 * Resources:
 *   - Minimum memory-usage of one map: 2 bytes + 1 bytes * Nx + 1 bytes * Ny + 1 bytes * Nx *Ny
 *     e.g. if Nx=10, Ny=10 then a minimum of 122 bytes are used; can be more depending on memory alignment
 *
 * \param           sint8 Xin                Input to X distribution
 * \param           sint8 Yin                Input to Y distribution
 * \param           sint8 Nx                 Number of X distribution samples
 * \param           sint8 Ny                 Number of Y distribution samples
 * \param           const sint8 *X_array     Pointer to array withX distribution
 * \param           const sint8 *Y_array     Pointer to array withY distribution
 * \param           const sint8 *Val_array   Pointer to array with values of the (Nx,Ny)-map
 * \return          sint8                    Interpolated value
 **********************************************************************************************************************
 */
LOCAL_INLINE sint8 Ifx_Prv_IntIpoMap_s8s8_s8_Inl(sint8 Xin, sint8 Yin, sint8 Nx, sint8 Ny, const sint8* X_array, 
                                                 const sint8* Y_array, const sint8* Val_array)
{
    Ifx_DPResultU16_Type TmpSResX_st, TmpSResY_st;
    Ifx_DPSearch_s8(&TmpSResX_st, Xin, Nx, X_array);
    Ifx_DPSearch_s8(&TmpSResY_st, Yin, Ny, Y_array);

    return(Ifx_IpoMap_s8(&TmpSResX_st, &TmpSResY_st, (uint16)Ny, Val_array));
}

/**
 **********************************************************************************************************************
 * Ifx_IntIpoMap_s8s8_u8
 *
 * \brief Interpolation of an uint8 map with sint8 and sint8 distrubutions at a given position.
 *
 * Interpolates linear between four samples of a map with distribution X, distruibution Y
 * and values Val at position Xin and Yin.
 * The input Xin, Yin and the number of samples must be given as value variable.
 * The distribution X, Y and the values Val must be given as pointer variable.
 * If the input Xin, Yin is out of range, the result value is satured.
 * The usecase of this function is the linear interpolation of a single map.
 *
 * Calculation:
 *  if: X[min] <= Xin <= X[max] and Y[min] <= Yin <= Y[max]
 *   VP1    = Val[0] + ((Val[1]-Val[0]) * (Yin-Y[0])) / (Y[1]-Y[0]))
 *   VP2    = Val[2] + ((Val[3]-Val[2]) * (Yin-Y[0])) / (Y[1]-Y[0]))
 *   Result = VP1    + ((VP2-VP1)       * (Xin-X[0])) / (X[1]-X[0]))
 *
 *  if: input X,Y is below/over X[min],Y[min]/X[max],Y[max] then the Result is satured to the edge-values of the map.
 *
 *   Legend:
 *   X[0]:   position before Xin (x-setpoint)   Xin:    input position on x-axis
 *   X[1]:   position after Xin                 X[min]: first position      Y[max]: last position
 *
 *   Y[0]:   position before Yin (y-setpoint)   Yin:    input position on x-axis
 *   Y[1]:   position after Yin                 Y[min]: first position      Y[max]: last position
 *
 *   Val[1]: value at X[0],Y[1]                 Val[3]: value at X[1],Y[1]
 *   Val[0]: value at X[0],Y[0]                 Val[2]: value at X[1],Y[0]
 *
 *   VP1, VP2: virtual point value 1,2
 *
 * Record-Layout: Map_S8S8_U8
 *
 * Restrictions:
 *   - Negative values and null are not allowed for number of samples Nx,Ny. Behaviour is not specified.
 *   - The minimum allowed value of Nx,Ny is 1. The maximum allowed value of Nx,Ny is 127.
 *   - Due to integer divisions the calculated output can differ by +-2 from expected result.
 *
 * Dependencies:
 *   - Calls function Ifx_DPSearch_s8
 *   - Calls function Ifx_IpoMap_u8
 *
 * Resources:
 *   - Minimum memory-usage of one map: 2 bytes + 1 bytes * Nx + 1 bytes * Ny + 1 bytes * Nx *Ny
 *     e.g. if Nx=10, Ny=10 then a minimum of 122 bytes are used; can be more depending on memory alignment
 *
 * \param           sint8 Xin                Input to X distribution
 * \param           sint8 Yin                Input to Y distribution
 * \param           sint8 Nx                 Number of X distribution samples
 * \param           sint8 Ny                 Number of Y distribution samples
 * \param           const sint8 * X_array    Pointer to array withX distribution
 * \param           const sint8 * Y_array    Pointer to array withY distribution
 * \param           const uint8 * Val_array  Pointer to array with values of the (Nx,Ny)-map
 * \return          uint8                    Interpolated value
 **********************************************************************************************************************
 */
LOCAL_INLINE uint8 Ifx_Prv_IntIpoMap_s8s8_u8_Inl(sint8 Xin, sint8 Yin, sint8 Nx, sint8 Ny, const sint8* X_array, 
                                                 const sint8* Y_array, const uint8* Val_array)
{
    Ifx_DPResultU16_Type TmpSResX_st, TmpSResY_st;
    Ifx_DPSearch_s8(&TmpSResX_st, Xin, Nx, X_array);
    Ifx_DPSearch_s8(&TmpSResY_st, Yin, Ny, Y_array);

    return(Ifx_IpoMap_u8(&TmpSResX_st, &TmpSResY_st, (uint16)Ny, Val_array));
}

/**
 **********************************************************************************************************************
 * Ifx_IntIpoMap_u16s16_s16
 *
 * \brief Interpolation of an sint16 map with uint16 and sint16 distrubutions at a given position.
 *
 * Interpolates linear between four samples of a map with distribution X, distruibution Y
 * and values Val at position Xin and Yin.
 * The input Xin, Yin and the number of samples must be given as value variable.
 * The distribution X, Y and the values Val must be given as pointer variable.
 * If the input Xin, Yin is out of range, the result value is satured.
 * The usecase of this function is the linear interpolation of a single map.
 *
 * Calculation:
 *  if: X[min] <= Xin <= X[max] and Y[min] <= Yin <= Y[max]
 *   VP1    = Val[0] + ((Val[1]-Val[0]) * (Yin-Y[0])) / (Y[1]-Y[0]))
 *   VP2    = Val[2] + ((Val[3]-Val[2]) * (Yin-Y[0])) / (Y[1]-Y[0]))
 *   Result = VP1    + ((VP2-VP1)       * (Xin-X[0])) / (X[1]-X[0]))
 *
 *  if: input X,Y is below/over X[min],Y[min]/X[max],Y[max] then the Result is satured to the edge-values of the map.
 *
 *   Legend:
 *   X[0]:   position before Xin (x-setpoint)   Xin:    input position on x-axis
 *   X[1]:   position after Xin                 X[min]: first position      Y[max]: last position
 *
 *   Y[0]:   position before Yin (y-setpoint)   Yin:    input position on x-axis
 *   Y[1]:   position after Yin                 Y[min]: first position      Y[max]: last position
 *
 *   Val[1]: value at X[0],Y[1]                 Val[3]: value at X[1],Y[1]
 *   Val[0]: value at X[0],Y[0]                 Val[2]: value at X[1],Y[0]
 *
 *   VP1, VP2: virtual point value 1,2
 *
 * Record-Layout: Map_U16S16_S16
 *
 * Restrictions:
 *   - Null is not allowed for number of samples Nx,Ny. Behaviour is not specified.
 *   - The minimum allowed value of Nx,Ny is 1. The maximum allowed value of Nx,Ny is 65535.
 *   - Due to integer divisions the calculated output can differ by +-2 from expected result.
 *
 * Dependencies:
 *   - Calls function Ifx_DPSearch_s16/U16
 *   - Calls function Ifx_IpoMap_s16
 *
 * Resources:
 *   - Minimum memory-usage of one map: 4 bytes + 2 bytes * Nx + 2 bytes * Ny + 2 bytes * Nx *Ny
 *     e.g. if Nx=10, Ny=10 then a minimum of 244 bytes are used; can be more depending on memory alignment
 *
 * \param           uint16          Xin         Input to X distribution
 * \param           sint16          Yin         Input to Y distribution
 * \param           uint16          Nx          Number of X distribution samples
 * \param           uint16          Ny          Number of Y distribution samples
 * \param           const uint16*   X_array     Pointer to array withX distribution
 * \param           const sint16*   Y_array     Pointer to array withY distribution
 * \param           const sint16*   Val_array   Pointer to array with values of the (Nx,Ny)-map
 * \return          sint16                      Interpolated value
 **********************************************************************************************************************
 */
LOCAL_INLINE sint16 Ifx_Prv_IntIpoMap_u16s16_s16_Inl(uint16 Xin, sint16 Yin, uint16 Nx, uint16 Ny, 
                                                     const uint16* X_array, const sint16* Y_array, 
                                                     const sint16* Val_array)
{
    Ifx_DPResultU16_Type TmpSResX_st, TmpSResY_st;
    Ifx_DPSearch_u16(&TmpSResX_st, Xin, Nx, X_array);
    Ifx_DPSearch_s16(&TmpSResY_st, Yin, (sint16)Ny, Y_array);

    return(Ifx_IpoMap_s16(&TmpSResX_st, &TmpSResY_st, (uint16)Ny, Val_array));
}

/**
 **********************************************************************************************************************
 * Ifx_IntIpoMap_u16s16_s8
 *
 * \brief Interpolation of an sint8 map with uint16 and sint16 distrubutions at a given position.
 *
 * Interpolates linear between four samples of a map with distribution X, distruibution Y
 * and values Val at position Xin and Yin.
 * The input Xin, Yin and the number of samples must be given as value variable.
 * The distribution X, Y and the values Val must be given as pointer variable.
 * If the input Xin, Yin is out of range, the result value is satured.
 * The usecase of this function is the linear interpolation of a single map.
 *
 * Calculation:
 *  if: X[min] <= Xin <= X[max] and Y[min] <= Yin <= Y[max]
 *   VP1    = Val[0] + ((Val[1]-Val[0]) * (Yin-Y[0])) / (Y[1]-Y[0]))
 *   VP2    = Val[2] + ((Val[3]-Val[2]) * (Yin-Y[0])) / (Y[1]-Y[0]))
 *   Result = VP1    + ((VP2-VP1)       * (Xin-X[0])) / (X[1]-X[0]))
 *
 *  if: input X,Y is below/over X[min],Y[min]/X[max],Y[max] then the Result is satured to the edge-values of the map.
 *
 *   Legend:
 *   X[0]:   position before Xin (x-setpoint)   Xin:    input position on x-axis
 *   X[1]:   position after Xin                 X[min]: first position      Y[max]: last position
 *
 *   Y[0]:   position before Yin (y-setpoint)   Yin:    input position on x-axis
 *   Y[1]:   position after Yin                 Y[min]: first position      Y[max]: last position
 *
 *   Val[1]: value at X[0],Y[1]                 Val[3]: value at X[1],Y[1]
 *   Val[0]: value at X[0],Y[0]                 Val[2]: value at X[1],Y[0]
 *
 *   VP1, VP2: virtual point value 1,2
 *
 * Record-Layout: Map_U16S16_S8
 *
 * Restrictions:
 *   - Null is not allowed for number of samples Nx,Ny. Behaviour is not specified.
 *   - The minimum allowed value of Nx,Ny is 1. The maximum allowed value of Nx,Ny is 65535.
 *   - Due to integer divisions the calculated output can differ by +-2 from expected result.
 *
 * Dependencies:
 *   - Calls function Ifx_DPSearch_s16/U16
 *   - Calls function Ifx_IpoMap_s8
 *
 * Resources:
 *   - Minimum memory-usage of one map: 4 bytes + 2 bytes * Nx + 2 bytes * Ny + 1 bytes * Nx *Ny
 *     e.g. if Nx=10, Ny=10 then a minimum of 144 bytes are used; can be more depending on memory alignment
 *
 * \param           uint16          Xin         Input to X distribution
 * \param           sint16          Yin         Input to Y distribution
 * \param           uint16          Nx          Number of X distribution samples
 * \param           uint16          Ny          Number of Y distribution samples
 * \param           const uint16*   X_array     Pointer to array withX distribution
 * \param           const sint16*   Y_array     Pointer to array withY distribution
 * \param           const sint8 *   Val_array   Pointer to array with values of the (Nx,Ny)-map
 * \return          sint8                       Interpolated value
 **********************************************************************************************************************
 */
LOCAL_INLINE sint8 Ifx_Prv_IntIpoMap_u16s16_s8_Inl(uint16 Xin, sint16 Yin, uint16 Nx, uint16 Ny, const uint16* X_array, 
                                                   const sint16* Y_array, const sint8* Val_array)
{
    Ifx_DPResultU16_Type TmpSResX_st, TmpSResY_st;
    Ifx_DPSearch_u16(&TmpSResX_st, Xin, Nx, X_array);
    Ifx_DPSearch_s16(&TmpSResY_st, Yin, (sint16)Ny, Y_array);

    return(Ifx_IpoMap_s8(&TmpSResX_st, &TmpSResY_st, (uint16)Ny, Val_array));
}

/**
 **********************************************************************************************************************
 * Ifx_IntIpoMap_u16s16_u16
 *
 * \brief Interpolation of an uint16 map with uint16 and sint16 distrubutions at a given position.
 *
 * Interpolates linear between four samples of a map with distribution X, distruibution Y
 * and values Val at position Xin and Yin.
 * The input Xin, Yin and the number of samples must be given as value variable.
 * The distribution X, Y and the values Val must be given as pointer variable.
 * If the input Xin, Yin is out of range, the result value is satured.
 * The usecase of this function is the linear interpolation of a single map.
 *
 * Calculation:
 *  if: X[min] <= Xin <= X[max] and Y[min] <= Yin <= Y[max]
 *   VP1    = Val[0] + ((Val[1]-Val[0]) * (Yin-Y[0])) / (Y[1]-Y[0]))
 *   VP2    = Val[2] + ((Val[3]-Val[2]) * (Yin-Y[0])) / (Y[1]-Y[0]))
 *   Result = VP1    + ((VP2-VP1)       * (Xin-X[0])) / (X[1]-X[0]))
 *
 *  if: input X,Y is below/over X[min],Y[min]/X[max],Y[max] then the Result is satured to the edge-values of the map.
 *
 *   Legend:
 *   X[0]:   position before Xin (x-setpoint)   Xin:    input position on x-axis
 *   X[1]:   position after Xin                 X[min]: first position      Y[max]: last position
 *
 *   Y[0]:   position before Yin (y-setpoint)   Yin:    input position on x-axis
 *   Y[1]:   position after Yin                 Y[min]: first position      Y[max]: last position
 *
 *   Val[1]: value at X[0],Y[1]                 Val[3]: value at X[1],Y[1]
 *   Val[0]: value at X[0],Y[0]                 Val[2]: value at X[1],Y[0]
 *
 *   VP1, VP2: virtual point value 1,2
 *
 * Record-Layout: Map_U16S16_U16
 *
 * Restrictions:
 *   - Null is not allowed for number of samples Nx,Ny. Behaviour is not specified.
 *   - The minimum allowed value of Nx,Ny is 1. The maximum allowed value of Nx,Ny is 65535.
 *   - Due to integer divisions the calculated output can differ by +-2 from expected result.
 *
 * Dependencies:
 *   - Calls function Ifx_DPSearch_s16/U16
 *   - Calls function Ifx_IpoMap_u16
 *
 * Resources:
 *   - Minimum memory-usage of one map: 4 bytes + 2 bytes * Nx + 2 bytes * Ny + 2 bytes * Nx *Ny
 *     e.g. if Nx=10, Ny=10 then a minimum of 244 bytes are used; can be more depending on memory alignment
 *
 * \param           uint16          Xin         Input to X distribution
 * \param           sint16          Yin         Input to Y distribution
 * \param           uint16          Nx          Number of X distribution samples
 * \param           uint16          Ny          Number of Y distribution samples
 * \param           const uint16*   X_array     Pointer to array withX distribution
 * \param           const sint16*   Y_array     Pointer to array withY distribution
 * \param           const uint16*   Val_array   Pointer to array with values of the (Nx,Ny)-map
 * \return          uint16                      Interpolated value
 **********************************************************************************************************************
 */
LOCAL_INLINE uint16 Ifx_Prv_IntIpoMap_u16s16_u16_Inl(uint16 Xin, sint16 Yin, uint16 Nx, uint16 Ny, 
                                                     const uint16* X_array, const sint16* Y_array, 
                                                     const uint16* Val_array)
{
    Ifx_DPResultU16_Type TmpSResX_st, TmpSResY_st;
    Ifx_DPSearch_u16(&TmpSResX_st, Xin, Nx, X_array);
    Ifx_DPSearch_s16(&TmpSResY_st, Yin, (sint16)Ny, Y_array);

    return(Ifx_IpoMap_u16(&TmpSResX_st, &TmpSResY_st, (uint16)Ny, Val_array));
}

/**
 **********************************************************************************************************************
 * Ifx_IntIpoMap_u16s16_u8
 *
 * \brief Interpolation of an uint8 map with uint16 and sint16 distrubutions at a given position.
 *
 * Interpolates linear between four samples of a map with distribution X, distruibution Y
 * and values Val at position Xin and Yin.
 * The input Xin, Yin and the number of samples must be given as value variable.
 * The distribution X, Y and the values Val must be given as pointer variable.
 * If the input Xin, Yin is out of range, the result value is satured.
 * The usecase of this function is the linear interpolation of a single map.
 *
 * Calculation:
 *  if: X[min] <= Xin <= X[max] and Y[min] <= Yin <= Y[max]
 *   VP1    = Val[0] + ((Val[1]-Val[0]) * (Yin-Y[0])) / (Y[1]-Y[0]))
 *   VP2    = Val[2] + ((Val[3]-Val[2]) * (Yin-Y[0])) / (Y[1]-Y[0]))
 *   Result = VP1    + ((VP2-VP1)       * (Xin-X[0])) / (X[1]-X[0]))
 *
 *  if: input X,Y is below/over X[min],Y[min]/X[max],Y[max] then the Result is satured to the edge-values of the map.
 *
 *   Legend:
 *   X[0]:   position before Xin (x-setpoint)   Xin:    input position on x-axis
 *   X[1]:   position after Xin                 X[min]: first position      Y[max]: last position
 *
 *   Y[0]:   position before Yin (y-setpoint)   Yin:    input position on x-axis
 *   Y[1]:   position after Yin                 Y[min]: first position      Y[max]: last position
 *
 *   Val[1]: value at X[0],Y[1]                 Val[3]: value at X[1],Y[1]
 *   Val[0]: value at X[0],Y[0]                 Val[2]: value at X[1],Y[0]
 *
 *   VP1, VP2: virtual point value 1,2
 *
 * Record-Layout: Map_U16S16_U8
 *
 * Restrictions:
 *   - Null is not allowed for number of samples Nx,Ny. Behaviour is not specified.
 *   - The minimum allowed value of Nx,Ny is 1. The maximum allowed value of Nx,Ny is 65535.
 *   - Due to integer divisions the calculated output can differ by +-2 from expected result.
 *
 * Dependencies:
 *   - Calls function Ifx_DPSearch_s16/U16
 *   - Calls function Ifx_IpoMap_u8
 *
 * Resources:
 *   - Minimum memory-usage of one map: 4 bytes + 2 bytes * Nx + 2 bytes * Ny + 1 bytes * Nx *Ny
 *     e.g. if Nx=10, Ny=10 then a minimum of 144 bytes are used; can be more depending on memory alignment
 *
 * \param           uint16          Xin         Input to X distribution
 * \param           sint16          Yin         Input to Y distribution
 * \param           uint16          Nx          Number of X distribution samples
 * \param           uint16          Ny          Number of Y distribution samples
 * \param           const uint16*   X_array     Pointer to array withX distribution
 * \param           const sint16*   Y_array     Pointer to array withY distribution
 * \param           const uint8 *   Val_array   Pointer to array with values of the (Nx,Ny)-map
 * \return          uint8                       Interpolated value
 **********************************************************************************************************************
 */
LOCAL_INLINE uint8 Ifx_Prv_IntIpoMap_u16s16_u8_Inl(uint16 Xin, sint16 Yin, uint16 Nx, uint16 Ny, const uint16* X_array, 
                                                   const sint16* Y_array, const uint8* Val_array)
{
    Ifx_DPResultU16_Type TmpSResX_st, TmpSResY_st;
    Ifx_DPSearch_u16(&TmpSResX_st, Xin, Nx, X_array);
    Ifx_DPSearch_s16(&TmpSResY_st, Yin, (sint16)Ny, Y_array);

    return(Ifx_IpoMap_u8(&TmpSResX_st, &TmpSResY_st, (uint16)Ny, Val_array));
}

/**
 **********************************************************************************************************************
 * Ifx_IntIpoMap_u16u16_s16
 *
 * \brief Interpolation of an sint16 map with uint16 and uint16 distrubutions at a given position.
 *
 * Interpolates linear between four samples of a map with distribution X, distruibution Y
 * and values Val at position Xin and Yin.
 * The input Xin, Yin and the number of samples must be given as value variable.
 * The distribution X, Y and the values Val must be given as pointer variable.
 * If the input Xin, Yin is out of range, the result value is satured.
 * The usecase of this function is the linear interpolation of a single map.
 *
 * Calculation:
 *  if: X[min] <= Xin <= X[max] and Y[min] <= Yin <= Y[max]
 *   VP1    = Val[0] + ((Val[1]-Val[0]) * (Yin-Y[0])) / (Y[1]-Y[0]))
 *   VP2    = Val[2] + ((Val[3]-Val[2]) * (Yin-Y[0])) / (Y[1]-Y[0]))
 *   Result = VP1    + ((VP2-VP1)       * (Xin-X[0])) / (X[1]-X[0]))
 *
 *  if: input X,Y is below/over X[min],Y[min]/X[max],Y[max] then the Result is satured to the edge-values of the map.
 *
 *   Legend:
 *   X[0]:   position before Xin (x-setpoint)   Xin:    input position on x-axis
 *   X[1]:   position after Xin                 X[min]: first position      Y[max]: last position
 *
 *   Y[0]:   position before Yin (y-setpoint)   Yin:    input position on x-axis
 *   Y[1]:   position after Yin                 Y[min]: first position      Y[max]: last position
 *
 *   Val[1]: value at X[0],Y[1]                 Val[3]: value at X[1],Y[1]
 *   Val[0]: value at X[0],Y[0]                 Val[2]: value at X[1],Y[0]
 *
 *   VP1, VP2: virtual point value 1,2
 *
 * Record-Layout: Map_U16U16_S16
 *
 * Restrictions:
 *   - Null is not allowed for number of samples Nx,Ny. Behaviour is not specified.
 *   - The minimum allowed value of Nx,Ny is 1. The maximum allowed value of Nx,Ny is 65535.
 *   - Due to integer divisions the calculated output can differ by +-2 from expected result.
 *
 * Dependencies:
 *   - Calls function Ifx_DPSearch_u16
 *   - Calls function Ifx_IpoMap_s16
 *
 * Resources:
 *   - Minimum memory-usage of one map: 4 bytes + 2 bytes * Nx + 2 bytes * Ny + 2 bytes * Nx *Ny
 *     e.g. if Nx=10, Ny=10 then a minimum of 244 bytes are used; can be more depending on memory alignment
 *
 * \param           uint16          Xin         Input to X distribution
 * \param           uint16          Yin         Input to Y distribution
 * \param           uint16          Nx          Number of X distribution samples
 * \param           uint16          Ny          Number of Y distribution samples
 * \param           const uint16*   X_array     Pointer to array withX distribution
 * \param           const uint16*   Y_array     Pointer to array withY distribution
 * \param           const sint16*   Val_array   Pointer to array with values of the (Nx,Ny)-map
 * \return          sint16                      Interpolated value
 **********************************************************************************************************************
 */
LOCAL_INLINE sint16 Ifx_Prv_IntIpoMap_u16u16_s16_Inl(uint16 Xin, uint16 Yin, uint16 Nx, uint16 Ny, 
                                                     const uint16* X_array, const uint16* Y_array, 
                                                     const sint16* Val_array)
{
    Ifx_DPResultU16_Type TmpSResX_st, TmpSResY_st;
    Ifx_DPSearch_u16(&TmpSResX_st, Xin, Nx, X_array);
    Ifx_DPSearch_u16(&TmpSResY_st, Yin, Ny, Y_array);

    return(Ifx_IpoMap_s16(&TmpSResX_st, &TmpSResY_st, (uint16)Ny, Val_array));
}

/**
 **********************************************************************************************************************
 * Ifx_IntIpoMap_u16u16_s8
 *
 * \brief Interpolation of an sint8 map with uint16 and uint16 distrubutions at a given position.
 *
 * Interpolates linear between four samples of a map with distribution X, distruibution Y
 * and values Val at position Xin and Yin.
 * The input Xin, Yin and the number of samples must be given as value variable.
 * The distribution X, Y and the values Val must be given as pointer variable.
 * If the input Xin, Yin is out of range, the result value is satured.
 * The usecase of this function is the linear interpolation of a single map.
 *
 * Calculation:
 *  if: X[min] <= Xin <= X[max] and Y[min] <= Yin <= Y[max]
 *   VP1    = Val[0] + ((Val[1]-Val[0]) * (Yin-Y[0])) / (Y[1]-Y[0]))
 *   VP2    = Val[2] + ((Val[3]-Val[2]) * (Yin-Y[0])) / (Y[1]-Y[0]))
 *   Result = VP1    + ((VP2-VP1)       * (Xin-X[0])) / (X[1]-X[0]))
 *
 *  if: input X,Y is below/over X[min],Y[min]/X[max],Y[max] then the Result is satured to the edge-values of the map.
 *
 *   Legend:
 *   X[0]:   position before Xin (x-setpoint)   Xin:    input position on x-axis
 *   X[1]:   position after Xin                 X[min]: first position      Y[max]: last position
 *
 *   Y[0]:   position before Yin (y-setpoint)   Yin:    input position on x-axis
 *   Y[1]:   position after Yin                 Y[min]: first position      Y[max]: last position
 *
 *   Val[1]: value at X[0],Y[1]                 Val[3]: value at X[1],Y[1]
 *   Val[0]: value at X[0],Y[0]                 Val[2]: value at X[1],Y[0]
 *
 *   VP1, VP2: virtual point value 1,2
 *
 * Record-Layout: Map_U16U16_S8
 *
 * Restrictions:
 *   - Null is not allowed for number of samples Nx,Ny. Behaviour is not specified.
 *   - The minimum allowed value of Nx,Ny is 1. The maximum allowed value of Nx,Ny is 65535.
 *   - Due to integer divisions the calculated output can differ by +-2 from expected result.
 *
 * Dependencies:
 *   - Calls function Ifx_DPSearch_u16
 *   - Calls function Ifx_IpoMap_s8
 *
 * Resources:
 *   - Minimum memory-usage of one map: 4 bytes + 2 bytes * Nx + 2 bytes * Ny + 1 bytes * Nx *Ny
 *     e.g. if Nx=10, Ny=10 then a minimum of 144 bytes are used; can be more depending on memory alignment
 *
 * \param           uint16          Xin         Input to X distribution
 * \param           uint16          Yin         Input to Y distribution
 * \param           uint16          Nx          Number of X distribution samples
 * \param           uint16          Ny          Number of Y distribution samples
 * \param           const uint16*   X_array     Pointer to array withX distribution
 * \param           const uint16*   Y_array     Pointer to array withY distribution
 * \param           const sint8 *   Val_array   Pointer to array with values of the (Nx,Ny)-map
 * \return          sint8                       Interpolated value
 **********************************************************************************************************************
 */
LOCAL_INLINE sint8 Ifx_Prv_IntIpoMap_u16u16_s8_Inl(uint16 Xin, uint16 Yin, uint16 Nx, uint16 Ny, const uint16* X_array, 
                                                   const uint16* Y_array, const sint8* Val_array)
{
    Ifx_DPResultU16_Type TmpSResX_st, TmpSResY_st;
    Ifx_DPSearch_u16(&TmpSResX_st, Xin, Nx, X_array);
    Ifx_DPSearch_u16(&TmpSResY_st, Yin, Ny, Y_array);

    return(Ifx_IpoMap_s8(&TmpSResX_st, &TmpSResY_st, (uint16)Ny, Val_array));
}
/**
 **********************************************************************************************************************
 * Ifx_IntIpoMap_u16u16_u16
 *
 * \brief Interpolation of an uint16 map with uint16 and uint16 distrubutions at a given position.
 *
 * Interpolates linear between four samples of a map with distribution X, distruibution Y
 * and values Val at position Xin and Yin.
 * The input Xin, Yin and the number of samples must be given as value variable.
 * The distribution X, Y and the values Val must be given as pointer variable.
 * If the input Xin, Yin is out of range, the result value is satured.
 * The usecase of this function is the linear interpolation of a single map.
 *
 * Calculation:
 *  if: X[min] <= Xin <= X[max] and Y[min] <= Yin <= Y[max]
 *   VP1    = Val[0] + ((Val[1]-Val[0]) * (Yin-Y[0])) / (Y[1]-Y[0]))
 *   VP2    = Val[2] + ((Val[3]-Val[2]) * (Yin-Y[0])) / (Y[1]-Y[0]))
 *   Result = VP1    + ((VP2-VP1)       * (Xin-X[0])) / (X[1]-X[0]))
 *
 *  if: input X,Y is below/over X[min],Y[min]/X[max],Y[max] then the Result is satured to the edge-values of the map.
 *
 *   Legend:
 *   X[0]:   position before Xin (x-setpoint)   Xin:    input position on x-axis
 *   X[1]:   position after Xin                 X[min]: first position      Y[max]: last position
 *
 *   Y[0]:   position before Yin (y-setpoint)   Yin:    input position on x-axis
 *   Y[1]:   position after Yin                 Y[min]: first position      Y[max]: last position
 *
 *   Val[1]: value at X[0],Y[1]                 Val[3]: value at X[1],Y[1]
 *   Val[0]: value at X[0],Y[0]                 Val[2]: value at X[1],Y[0]
 *
 *   VP1, VP2: virtual point value 1,2
 *
 * Record-Layout: Map_U16U16_U16
 *
 * Restrictions:
 *   - Null is not allowed for number of samples Nx,Ny. Behaviour is not specified.
 *   - The minimum allowed value of Nx,Ny is 1. The maximum allowed value of Nx,Ny is 65535.
 *   - Due to integer divisions the calculated output can differ by +-2 from expected result.
 *
 * Dependencies:
 *   - Calls function Ifx_DPSearch_u16
 *   - Calls function Ifx_IpoMap_u16
 *
 * Resources:
 *   - Minimum memory-usage of one map: 4 bytes + 2 bytes * Nx + 2 bytes * Ny + 2 bytes * Nx *Ny
 *     e.g. if Nx=10, Ny=10 then a minimum of 244 bytes are used; can be more depending on memory alignment
 *
 * \param           uint16          Xin         Input to X distribution
 * \param           uint16          Yin         Input to Y distribution
 * \param           uint16          Nx          Number of X distribution samples
 * \param           uint16          Ny          Number of Y distribution samples
 * \param           const uint16*   X_array     Pointer to array withX distribution
 * \param           const uint16*   Y_array     Pointer to array withY distribution
 * \param           const uint16*   Val_array   Pointer to array with values of the (Nx,Ny)-map
 * \return          uint16                      Interpolated value
 **********************************************************************************************************************
 */
LOCAL_INLINE uint16 Ifx_Prv_IntIpoMap_u16u16_u16_Inl(uint16 Xin, uint16 Yin, uint16 Nx, uint16 Ny, 
                                                     const uint16* X_array, const uint16* Y_array, 
                                                     const uint16* Val_array)
{
    Ifx_DPResultU16_Type TmpSResX_st, TmpSResY_st;
    Ifx_DPSearch_u16(&TmpSResX_st, Xin, Nx, X_array);
    Ifx_DPSearch_u16(&TmpSResY_st, Yin, Ny, Y_array);

    return(Ifx_IpoMap_u16(&TmpSResX_st, &TmpSResY_st, (uint16)Ny, Val_array));
}

/**
 **********************************************************************************************************************
 * Ifx_IntIpoMap_u16u16_u8
 *
 * \brief Interpolation of an uint8 map with uint16 and uint16 distrubutions at a given position.
 *
 * Interpolates linear between four samples of a map with distribution X, distruibution Y
 * and values Val at position Xin and Yin.
 * The input Xin, Yin and the number of samples must be given as value variable.
 * The distribution X, Y and the values Val must be given as pointer variable.
 * If the input Xin, Yin is out of range, the result value is satured.
 * The usecase of this function is the linear interpolation of a single map.
 *
 * Calculation:
 *  if: X[min] <= Xin <= X[max] and Y[min] <= Yin <= Y[max]
 *   VP1    = Val[0] + ((Val[1]-Val[0]) * (Yin-Y[0])) / (Y[1]-Y[0]))
 *   VP2    = Val[2] + ((Val[3]-Val[2]) * (Yin-Y[0])) / (Y[1]-Y[0]))
 *   Result = VP1    + ((VP2-VP1)       * (Xin-X[0])) / (X[1]-X[0]))
 *
 *  if: input X,Y is below/over X[min],Y[min]/X[max],Y[max] then the Result is satured to the edge-values of the map.
 *
 *   Legend:
 *   X[0]:   position before Xin (x-setpoint)   Xin:    input position on x-axis
 *   X[1]:   position after Xin                 X[min]: first position      Y[max]: last position
 *
 *   Y[0]:   position before Yin (y-setpoint)   Yin:    input position on x-axis
 *   Y[1]:   position after Yin                 Y[min]: first position      Y[max]: last position
 *
 *   Val[1]: value at X[0],Y[1]                 Val[3]: value at X[1],Y[1]
 *   Val[0]: value at X[0],Y[0]                 Val[2]: value at X[1],Y[0]
 *
 *   VP1, VP2: virtual point value 1,2
 *
 * Record-Layout: Map_U16U16_U8
 *
 * Restrictions:
 *   - Null is not allowed for number of samples Nx,Ny. Behaviour is not specified.
 *   - The minimum allowed value of Nx,Ny is 1. The maximum allowed value of Nx,Ny is 65535.
 *   - Due to integer divisions the calculated output can differ by +-2 from expected result.
 *
 * Dependencies:
 *   - Calls function Ifx_DPSearch_u16
 *   - Calls function Ifx_IpoMap_u8
 *
 * Resources:
 *   - Minimum memory-usage of one map: 4 bytes + 2 bytes * Nx + 2 bytes * Ny + 1 bytes * Nx *Ny
 *     e.g. if Nx=10, Ny=10 then a minimum of 144 bytes are used; can be more depending on memory alignment
 *
 * \param           uint16          Xin         Input to X distribution
 * \param           uint16          Yin         Input to Y distribution
 * \param           uint16          Nx          Number of X distribution samples
 * \param           uint16          Ny          Number of Y distribution samples
 * \param           const uint16*   X_array     Pointer to array withX distribution
 * \param           const uint16*   Y_array     Pointer to array withY distribution
 * \param           const uint8 *   Val_array   Pointer to array with values of the (Nx,Ny)-map
 * \return          uint8                       Interpolated value
 **********************************************************************************************************************
 */
LOCAL_INLINE uint8 Ifx_Prv_IntIpoMap_u16u16_u8_Inl(uint16 Xin, uint16 Yin, uint16 Nx, uint16 Ny, const uint16* X_array, 
                                                   const uint16* Y_array, const uint8* Val_array)
{
    Ifx_DPResultU16_Type TmpSResX_st, TmpSResY_st;
    Ifx_DPSearch_u16(&TmpSResX_st, Xin, Nx, X_array);
    Ifx_DPSearch_u16(&TmpSResY_st, Yin, Ny, Y_array);

    return(Ifx_IpoMap_u8(&TmpSResX_st, &TmpSResY_st, (uint16)Ny, Val_array));
}

/**
 **********************************************************************************************************************
 * Ifx_IntIpoMap_u16u8_s16
 *
 * \brief Interpolation of an sint16 map with uint16 and uint8 distrubutions at a given position.
 *
 * Interpolates linear between four samples of a map with distribution X, distruibution Y
 * and values Val at position Xin and Yin.
 * The input Xin, Yin and the number of samples must be given as value variable.
 * The distribution X, Y and the values Val must be given as pointer variable.
 * If the input Xin, Yin is out of range, the result value is satured.
 * The usecase of this function is the linear interpolation of a single map.
 *
 * Calculation:
 *  if: X[min] <= Xin <= X[max] and Y[min] <= Yin <= Y[max]
 *   VP1    = Val[0] + ((Val[1]-Val[0]) * (Yin-Y[0])) / (Y[1]-Y[0]))
 *   VP2    = Val[2] + ((Val[3]-Val[2]) * (Yin-Y[0])) / (Y[1]-Y[0]))
 *   Result = VP1    + ((VP2-VP1)       * (Xin-X[0])) / (X[1]-X[0]))
 *
 *  if: input X,Y is below/over X[min],Y[min]/X[max],Y[max] then the Result is satured to the edge-values of the map.
 *
 *   Legend:
 *   X[0]:   position before Xin (x-setpoint)   Xin:    input position on x-axis
 *   X[1]:   position after Xin                 X[min]: first position      Y[max]: last position
 *
 *   Y[0]:   position before Yin (y-setpoint)   Yin:    input position on x-axis
 *   Y[1]:   position after Yin                 Y[min]: first position      Y[max]: last position
 *
 *   Val[1]: value at X[0],Y[1]                 Val[3]: value at X[1],Y[1]
 *   Val[0]: value at X[0],Y[0]                 Val[2]: value at X[1],Y[0]
 *
 *   VP1, VP2: virtual point value 1,2
 *
 * Record-Layout: Map_U16U8_S16
 *
 * Restrictions:
 *   - Null is not allowed for number of samples Nx,Ny. Behaviour is not specified.
 *   - The minimum allowed value of Nx,Ny is 1. The maximum allowed value of Nx/Ny is 65535/256.
 *   - Due to integer divisions the calculated output can differ by +-2 from expected result.
 *
 * Dependencies:
 *   - Calls function Ifx_DPSearch_u8/U16
 *   - Calls function Ifx_IpoMap_s16
 *
 * Resources:
 *   - Minimum memory-usage of one map: 4 bytes + 2 bytes * Nx + 1 bytes * Ny + 2 bytes * Nx *Ny
 *     e.g. if Nx=10, Ny=10 then a minimum of 234 bytes are used; can be more depending on memory alignment
 *
 * \param           uint16          Xin         Input to X distribution
 * \param           uint8           Yin         Input to Y distribution
 * \param           uint16          Nx          Number of X distribution samples
 * \param           uint16          Ny          Number of Y distribution samples
 * \param           const uint16*   X_array     Pointer to array withX distribution
 * \param           const uint8 *   Y_array     Pointer to array withY distribution
 * \param           const sint16*   Val_array   Pointer to array with values of the (Nx,Ny)-map
 * \return          sint16                      Interpolated value
 **********************************************************************************************************************
 */
LOCAL_INLINE sint16 Ifx_Prv_IntIpoMap_u16u8_s16_Inl(uint16 Xin, uint8 Yin, uint16 Nx, uint16 Ny, const uint16* X_array, 
                                                    const uint8* Y_array, const sint16* Val_array)
{
    Ifx_DPResultU16_Type TmpSResX_st, TmpSResY_st;
    Ifx_DPSearch_u16(&TmpSResX_st, Xin, Nx, X_array);
    Ifx_DPSearch_u8(&TmpSResY_st, Yin, (uint8)Ny, Y_array);

    return(Ifx_IpoMap_s16(&TmpSResX_st, &TmpSResY_st, (uint16)Ny, Val_array));
}

/**
 **********************************************************************************************************************
 * Ifx_IntIpoMap_u16u8_u8
 *
 * \brief Interpolation of an uint8 map with uint16 and uint8 distrubutions at a given position.
 *
 * Interpolates linear between four samples of a map with distribution X, distruibution Y
 * and values Val at position Xin and Yin.
 * The input Xin, Yin and the number of samples must be given as value variable.
 * The distribution X, Y and the values Val must be given as pointer variable.
 * If the input Xin, Yin is out of range, the result value is satured.
 * The usecase of this function is the linear interpolation of a single map.
 *
 * Calculation:
 *  if: X[min] <= Xin <= X[max] and Y[min] <= Yin <= Y[max]
 *   VP1    = Val[0] + ((Val[1]-Val[0]) * (Yin-Y[0])) / (Y[1]-Y[0]))
 *   VP2    = Val[2] + ((Val[3]-Val[2]) * (Yin-Y[0])) / (Y[1]-Y[0]))
 *   Result = VP1    + ((VP2-VP1)       * (Xin-X[0])) / (X[1]-X[0]))
 *
 *  if: input X,Y is below/over X[min],Y[min]/X[max],Y[max] then the Result is satured to the edge-values of the map.
 *
 *   Legend:
 *   X[0]:   position before Xin (x-setpoint)   Xin:    input position on x-axis
 *   X[1]:   position after Xin                 X[min]: first position      Y[max]: last position
 *
 *   Y[0]:   position before Yin (y-setpoint)   Yin:    input position on x-axis
 *   Y[1]:   position after Yin                 Y[min]: first position      Y[max]: last position
 *
 *   Val[1]: value at X[0],Y[1]                 Val[3]: value at X[1],Y[1]
 *   Val[0]: value at X[0],Y[0]                 Val[2]: value at X[1],Y[0]
 *
 *   VP1, VP2: virtual point value 1,2
 *
 * Record-Layout: Map_U16U8_U8
 *
 * Restrictions:
 *   - Null is not allowed for number of samples Nx,Ny. Behaviour is not specified.
 *   - The minimum allowed value of Nx,Ny is 1. The maximum allowed value of Nx/Ny is 65535/256.
 *   - Due to integer divisions the calculated output can differ by +-2 from expected result.
 *
 * Dependencies:
 *   - Calls function Ifx_DPSearch_u8/U16
 *   - Calls function Ifx_IpoMap_u8
 *
 * Resources:
 *   - Minimum memory-usage of one map: 4 bytes + 2 bytes * Nx + 1 bytes * Ny + 1 bytes * Nx *Ny
 *     e.g. if Nx=10, Ny=10 then a minimum of 134 bytes are used; can be more depending on memory alignment
 *
 * \param           uint16          Xin         Input to X distribution
 * \param           uint8           Yin         Input to Y distribution
 * \param           uint16          Nx          Number of X distribution samples
 * \param           uint16          Ny          Number of Y distribution samples
 * \param           const uint16*   X_array     Pointer to array withX distribution
 * \param           const uint8 *   Y_array     Pointer to array withY distribution
 * \param           const uint8 *   Val_array   Pointer to array with values of the (Nx,Ny)-map
 * \return          uint8                       Interpolated value
 **********************************************************************************************************************
 */
LOCAL_INLINE uint8 Ifx_Prv_IntIpoMap_u16u8_u8_Inl(uint16 Xin, uint8 Yin, uint16 Nx, uint16 Ny, const uint16* X_array, 
                                                  const uint8* Y_array, const uint8* Val_array)
{
    Ifx_DPResultU16_Type TmpSResX_st, TmpSResY_st;
    Ifx_DPSearch_u16(&TmpSResX_st, Xin, Nx, X_array);
    Ifx_DPSearch_u8(&TmpSResY_st, Yin, (uint8)Ny, Y_array);

    return(Ifx_IpoMap_u8(&TmpSResX_st, &TmpSResY_st, (uint16)Ny, Val_array));
}

/**
 **********************************************************************************************************************
 * Ifx_IntIpoMap_u8s8_s8
 *
 * \brief Interpolation of an sint8 map with uint8 and sint8 distrubutions at a given position.
 *
 * Interpolates linear between four samples of a map with distribution X, distruibution Y
 * and values Val at position Xin and Yin.
 * The input Xin, Yin and the number of samples must be given as value variable.
 * The distribution X, Y and the values Val must be given as pointer variable.
 * If the input Xin, Yin is out of range, the result value is satured.
 * The usecase of this function is the linear interpolation of a single map.
 *
 * Calculation:
 *  if: X[min] <= Xin <= X[max] and Y[min] <= Yin <= Y[max]
 *   VP1    = Val[0] + ((Val[1]-Val[0]) * (Yin-Y[0])) / (Y[1]-Y[0]))
 *   VP2    = Val[2] + ((Val[3]-Val[2]) * (Yin-Y[0])) / (Y[1]-Y[0]))
 *   Result = VP1    + ((VP2-VP1)       * (Xin-X[0])) / (X[1]-X[0]))
 *
 *  if: input X,Y is below/over X[min],Y[min]/X[max],Y[max] then the Result is satured to the edge-values of the map.
 *
 *   Legend:
 *   X[0]:   position before Xin (x-setpoint)   Xin:    input position on x-axis
 *   X[1]:   position after Xin                 X[min]: first position      Y[max]: last position
 *
 *   Y[0]:   position before Yin (y-setpoint)   Yin:    input position on x-axis
 *   Y[1]:   position after Yin                 Y[min]: first position      Y[max]: last position
 *
 *   Val[1]: value at X[0],Y[1]                 Val[3]: value at X[1],Y[1]
 *   Val[0]: value at X[0],Y[0]                 Val[2]: value at X[1],Y[0]
 *
 *   VP1, VP2: virtual point value 1,2
 *
 * Record-Layout: Map_U8S8_S8
 *
 * Restrictions:
 *   - Null is not allowed for number of samples Nx,Ny. Behaviour is not specified.
 *   - The minimum allowed value of Nx,Ny is 1. The maximum allowed value of Nx,Ny is 255.
 *   - Due to integer divisions the calculated output can differ by +-2 from expected result.
 *
 * Dependencies:
 *   - Calls function Ifx_DPSearch_s8/U8
 *   - Calls function Ifx_IpoMap_s8
 *
 * Resources:
 *   - Minimum memory-usage of one map: 2 bytes + 1 bytes * Nx + 1 bytes * Ny + 1 bytes * Nx *Ny
 *     e.g. if Nx=10, Ny=10 then a minimum of 122 bytes are used; can be more depending on memory alignment
 *
 * \param           uint8 Xin                Input to X distribution
 * \param           sint8 Yin                Input to Y distribution
 * \param           uint8 Nx                 Number of X distribution samples
 * \param           uint8 Ny                 Number of Y distribution samples
 * \param           const uint8 *X_array     Pointer to array withX distribution
 * \param           const sint8 *Y_array     Pointer to array withY distribution
 * \param           const sint8 *Val_array   Pointer to array with values of the (Nx,Ny)-map
 * \return          sint8                    Interpolated value
 **********************************************************************************************************************
 */
LOCAL_INLINE sint8 Ifx_Prv_IntIpoMap_u8s8_s8_Inl(uint8 Xin, sint8 Yin, uint8 Nx, uint8 Ny, const uint8* X_array, 
                                                 const sint8* Y_array, const sint8* Val_array)
{
    Ifx_DPResultU16_Type TmpSResX_st, TmpSResY_st;
    Ifx_DPSearch_u8(&TmpSResX_st, Xin, Nx, X_array);
    Ifx_DPSearch_s8(&TmpSResY_st, Yin, (sint8)Ny, Y_array);

    return(Ifx_IpoMap_s8(&TmpSResX_st, &TmpSResY_st, (uint16)Ny, Val_array));
}

/**
 **********************************************************************************************************************
 * Ifx_IntIpoMap_u8s8_u8
 *
 * \brief Interpolation of an uint8 map with uint8 and sint8 distrubutions at a given position.
 *
 * Interpolates linear between four samples of a map with distribution X, distruibution Y
 * and values Val at position Xin and Yin.
 * The input Xin, Yin and the number of samples must be given as value variable.
 * The distribution X, Y and the values Val must be given as pointer variable.
 * If the input Xin, Yin is out of range, the result value is satured.
 * The usecase of this function is the linear interpolation of a single map.
 *
 * Calculation:
 *  if: X[min] <= Xin <= X[max] and Y[min] <= Yin <= Y[max]
 *   VP1    = Val[0] + ((Val[1]-Val[0]) * (Yin-Y[0])) / (Y[1]-Y[0]))
 *   VP2    = Val[2] + ((Val[3]-Val[2]) * (Yin-Y[0])) / (Y[1]-Y[0]))
 *   Result = VP1    + ((VP2-VP1)       * (Xin-X[0])) / (X[1]-X[0]))
 *
 *  if: input X,Y is below/over X[min],Y[min]/X[max],Y[max] then the Result is satured to the edge-values of the map.
 *
 *   Legend:
 *   X[0]:   position before Xin (x-setpoint)   Xin:    input position on x-axis
 *   X[1]:   position after Xin                 X[min]: first position      Y[max]: last position
 *
 *   Y[0]:   position before Yin (y-setpoint)   Yin:    input position on x-axis
 *   Y[1]:   position after Yin                 Y[min]: first position      Y[max]: last position
 *
 *   Val[1]: value at X[0],Y[1]                 Val[3]: value at X[1],Y[1]
 *   Val[0]: value at X[0],Y[0]                 Val[2]: value at X[1],Y[0]
 *
 *   VP1, VP2: virtual point value 1,2
 *
 * Record-Layout: Map_U8S8_U8
 *
 * Restrictions:
 *   - Null is not allowed for number of samples Nx,Ny. Behaviour is not specified.
 *   - The minimum allowed value of Nx,Ny is 1. The maximum allowed value of Nx,Ny is 255.
 *   - Due to integer divisions the calculated output can differ by +-2 from expected result.
 *
 * Dependencies:
 *   - Calls function Ifx_DPSearch_s8/U8
 *   - Calls function Ifx_IpoMap_u8
 *
 * Resources:
 *   - Minimum memory-usage of one map: 2 bytes + 1 bytes * Nx + 1 bytes * Ny + 1 bytes * Nx *Ny
 *     e.g. if Nx=10, Ny=10 then a minimum of 122 bytes are used; can be more depending on memory alignment
 *
 * \param           uint8 Xin                Input to X distribution
 * \param           sint8 Yin                Input to Y distribution
 * \param           uint8 Nx                 Number of X distribution samples
 * \param           uint8 Ny                 Number of Y distribution samples
 * \param           const uint8 *X_array     Pointer to array withX distribution
 * \param           const sint8 *Y_array     Pointer to array withY distribution
 * \param           const uint8 *Val_array   Pointer to array with values of the (Nx,Ny)-map
 * \return          uint8                    Interpolated value
 **********************************************************************************************************************
 */
LOCAL_INLINE uint8 Ifx_Prv_IntIpoMap_u8s8_u8_Inl(uint8 Xin, sint8 Yin, uint8 Nx, uint8 Ny, const uint8* X_array, 
                                                 const sint8* Y_array, const uint8* Val_array)
{
    Ifx_DPResultU16_Type TmpSResX_st, TmpSResY_st;
    Ifx_DPSearch_u8(&TmpSResX_st, Xin, Nx, X_array);
    Ifx_DPSearch_s8(&TmpSResY_st, Yin, (sint8)Ny, Y_array);

    return(Ifx_IpoMap_u8(&TmpSResX_st, &TmpSResY_st, (uint16)Ny, Val_array));
}

/**
 **********************************************************************************************************************
 * Ifx_IntIpoMap_u8u8_s8
 *
 * \brief Interpolation of an sint8 map with uint8 and uint8 distrubutions at a given position.
 *
 * Interpolates linear between four samples of a map with distribution X, distruibution Y
 * and values Val at position Xin and Yin.
 * The input Xin, Yin and the number of samples must be given as value variable.
 * The distribution X, Y and the values Val must be given as pointer variable.
 * If the input Xin, Yin is out of range, the result value is satured.
 * The usecase of this function is the linear interpolation of a single map.
 *
 * Calculation:
 *  if: X[min] <= Xin <= X[max] and Y[min] <= Yin <= Y[max]
 *   VP1    = Val[0] + ((Val[1]-Val[0]) * (Yin-Y[0])) / (Y[1]-Y[0]))
 *   VP2    = Val[2] + ((Val[3]-Val[2]) * (Yin-Y[0])) / (Y[1]-Y[0]))
 *   Result = VP1    + ((VP2-VP1)       * (Xin-X[0])) / (X[1]-X[0]))
 *
 *  if: input X,Y is below/over X[min],Y[min]/X[max],Y[max] then the Result is satured to the edge-values of the map.
 *
 *   Legend:
 *   X[0]:   position before Xin (x-setpoint)   Xin:    input position on x-axis
 *   X[1]:   position after Xin                 X[min]: first position      Y[max]: last position
 *
 *   Y[0]:   position before Yin (y-setpoint)   Yin:    input position on x-axis
 *   Y[1]:   position after Yin                 Y[min]: first position      Y[max]: last position
 *
 *   Val[1]: value at X[0],Y[1]                 Val[3]: value at X[1],Y[1]
 *   Val[0]: value at X[0],Y[0]                 Val[2]: value at X[1],Y[0]
 *
 *   VP1, VP2: virtual point value 1,2
 *
 * Record-Layout: Map_U8U8_S8
 *
 * Restrictions:
 *   - Null is not allowed for number of samples Nx,Ny. Behaviour is not specified.
 *   - The minimum allowed value of Nx,Ny is 1. The maximum allowed value of Nx,Ny is 255.
 *   - Due to integer divisions the calculated output can differ by +-2 from expected result.
 *
 * Dependencies:
 *   - Calls function Ifx_DPSearch_u8
 *   - Calls function Ifx_IpoMap_s8
 *
 * Resources:
 *   - Minimum memory-usage of one map: 2 bytes + 1 bytes * Nx + 1 bytes * Ny + 1 bytes * Nx *Ny
 *     e.g. if Nx=10, Ny=10 then a minimum of 122 bytes are used; can be more depending on memory alignment
 *
 * \param           uint8 Xin                Input to X distribution
 * \param           uint8 Yin                Input to Y distribution
 * \param           uint8 Nx                 Number of X distribution samples
 * \param           uint8 Ny                 Number of Y distribution samples
 * \param           const uint8  *X_array    Pointer to array withX distribution
 * \param           const uint8  *Y_array    Pointer to array withY distribution
 * \param           const sint8  *Val_array  Pointer to array with values of the (Nx,Ny)-map
 * \return          sint8                    Interpolated value
 **********************************************************************************************************************
 */
LOCAL_INLINE sint8 Ifx_Prv_IntIpoMap_u8u8_s8_Inl(uint8 Xin, uint8 Yin, uint8 Nx, uint8 Ny, const uint8* X_array, 
                                                 const uint8* Y_array, const sint8* Val_array)
{
    Ifx_DPResultU16_Type TmpSResX_st, TmpSResY_st;
    Ifx_DPSearch_u8(&TmpSResX_st, Xin, Nx, X_array);
    Ifx_DPSearch_u8(&TmpSResY_st, Yin, Ny, Y_array);

    return(Ifx_IpoMap_s8(&TmpSResX_st, &TmpSResY_st, (uint16)Ny, Val_array));
}

/**
 **********************************************************************************************************************
 * Ifx_IntIpoMap_u8u8_u8
 *
 * \brief Interpolation of an uint8 map with uint8 and uint8 distrubutions at a given position.
 *
 * Interpolates linear between four samples of a map with distribution X, distruibution Y
 * and values Val at position Xin and Yin.
 * The input Xin, Yin and the number of samples must be given as value variable.
 * The distribution X, Y and the values Val must be given as pointer variable.
 * If the input Xin, Yin is out of range, the result value is satured.
 * The usecase of this function is the linear interpolation of a single map.
 *
 * Calculation:
 *  if: X[min] <= Xin <= X[max] and Y[min] <= Yin <= Y[max]
 *   VP1    = Val[0] + ((Val[1]-Val[0]) * (Yin-Y[0])) / (Y[1]-Y[0]))
 *   VP2    = Val[2] + ((Val[3]-Val[2]) * (Yin-Y[0])) / (Y[1]-Y[0]))
 *   Result = VP1    + ((VP2-VP1)       * (Xin-X[0])) / (X[1]-X[0]))
 *
 *  if: input X,Y is below/over X[min],Y[min]/X[max],Y[max] then the Result is satured to the edge-values of the map.
 *
 *   Legend:
 *   X[0]:   position before Xin (x-setpoint)   Xin:    input position on x-axis
 *   X[1]:   position after Xin                 X[min]: first position      Y[max]: last position
 *
 *   Y[0]:   position before Yin (y-setpoint)   Yin:    input position on x-axis
 *   Y[1]:   position after Yin                 Y[min]: first position      Y[max]: last position
 *
 *   Val[1]: value at X[0],Y[1]                 Val[3]: value at X[1],Y[1]
 *   Val[0]: value at X[0],Y[0]                 Val[2]: value at X[1],Y[0]
 *
 *   VP1, VP2: virtual point value 1,2
 *
 * Record-Layout: Map_U8U8_U8
 *
 * Restrictions:
 *   - Null is not allowed for number of samples Nx,Ny. Behaviour is not specified.
 *   - The minimum allowed value of Nx,Ny is 1. The maximum allowed value of Nx,Ny is 255.
 *   - Due to integer divisions the calculated output can differ by +-2 from expected result.
 *
 * Dependencies:
 *   - Calls function Ifx_DPSearch_u8
 *   - Calls function Ifx_IpoMap_u8
 *
 * Resources:
 *   - Minimum memory-usage of one map: 2 bytes + 1 bytes * Nx + 1 bytes * Ny + 1 bytes * Nx *Ny
 *     e.g. if Nx=10, Ny=10 then a minimum of 122 bytes are used; can be more depending on memory alignment
 *
 * \param           uint8 Xin                Input to X distribution
 * \param           uint8 Yin                Input to Y distribution
 * \param           uint8 Nx                 Number of X distribution samples
 * \param           uint8 Ny                 Number of Y distribution samples
 * \param           const uint8  *X_array    Pointer to array withX distribution
 * \param           const uint8  *Y_array    Pointer to array withY distribution
 * \param           const uint8  *Val_array  Pointer to array with values of the (Nx,Ny)-map
 * \return          uint8                    Interpolated value
 **********************************************************************************************************************
 */
LOCAL_INLINE uint8 Ifx_Prv_IntIpoMap_u8u8_u8_Inl(uint8 Xin, uint8 Yin, uint8 Nx, uint8 Ny, const uint8* X_array, 
                                                 const uint8* Y_array, const uint8* Val_array)
{
    Ifx_DPResultU16_Type TmpSResX_st, TmpSResY_st;
    Ifx_DPSearch_u8(&TmpSResX_st, Xin, Nx, X_array);
    Ifx_DPSearch_u8(&TmpSResY_st, Yin, Ny, Y_array);

    return(Ifx_IpoMap_u8(&TmpSResX_st, &TmpSResY_st, (uint16)Ny, Val_array));
}

/**
 **********************************************************************************************************************
 * Ifx_IntLkUpCur_s16_s16
 *
 * \brief Lookup of an sint16 curve with a sint16 distrubution at a given position.
 *
 * Looks-up the setpoint between two samples of a curve with distribution X and values Val at position Xin.
 * The input Xin and the number of samples must be given as value variable.
 * The distribution X and the values Val must be given as pointer variable.
 * If the input Xin is out of range, the result value is satured.
 * The usecase of this function is the return of the exact samples of a single curve without any interpolation.
 *
 * Calculation:
 *   Result = Val[0]    if: X[min] <= Xin <= X[max]
 *   Result = Val[1]    if: Xin <= X[min]
 *   Result = Val[0]    if: Xin >= X[max]
 *
 *   Legend:
 *   X[0]:   position before Xin (setpoint)     Xin:    input position
 *   X[1]:   position after Xin                 X[min]: first position
 *   Val[0]: value at X[0]                      X[max]: last position
 *   Val[1]: value at X[1]
 *
 * Record-Layout: RlyCurve_S16_S16
 *
 * Restrictions:
 *   - Negative values and null are not allowed for number of samples N. Behaviour is not specified.
 *   - The minimum allowed value of N is 1. The maximum allowed value of N is 32767.
 *   - Due to integer divisions the calculated output can differ by +-1 from expected result.
 *
 * Dependencies:
 *   - Calls function Ifx_DPSearch_s16
 *   - Calls function Ifx_IpoCur_s16
 *
 * Resources:
 *   - Minimum memory-usage of one curve: 2 bytes + 4 bytes * N
 *     e.g. if N=10 then a minimum of 42 bytes are used; can be more depending on memory alignment
 *
 * \param       sint16          Xin         Input to distribution
 * \param       sint16          N           Number of samples
 * \param       const sint16 *  X_array     Pointer to array with distribution
 * \param       const sint16 *  Val_array   Pointer to array with values
 * \return      sint16                      Looked-up value
 **********************************************************************************************************************
 */
LOCAL_INLINE sint16 Ifx_Prv_IntLkUpCur_s16_s16_Inl(sint16 Xin, sint16 N, const sint16* X_array, 
                                                   const sint16* Val_array)
{
    Ifx_DPResultU16_Type TmpSRes_st;
    Ifx_DPSearch_s16(&TmpSRes_st, Xin, N, X_array);

    return Ifx_LkUpCur_s16(&TmpSRes_st, Val_array);
}

/**
 **********************************************************************************************************************
 * Ifx_IntLkUpCur_s16_s8
 *
 * \brief Lookup of an sint8 curve with a sint16 distrubution at a given position.
 *
 * Looks-up the setpoint between two samples of a curve with distribution X and values Val at position Xin.
 * The input Xin and the number of samples must be given as value variable.
 * The distribution X and the values Val must be given as pointer variable.
 * If the input Xin is out of range, the result value is satured.
 * The usecase of this function is the return of the exact samples of a single curve without any interpolation.
 *
 * Calculation:
 *   Result = Val[0]    if: X[min] <= Xin <= X[max]
 *   Result = Val[1]    if: Xin <= X[min]
 *   Result = Val[0]    if: Xin >= X[max]
 *
 *   Legend:
 *   X[0]:   position before Xin (setpoint)     Xin:    input position
 *   X[1]:   position after Xin                 X[min]: first position
 *   Val[0]: value at X[0]                      X[max]: last position
 *   Val[1]: value at X[1]
 *
 * Record-Layout: RlyCurve_S16_S8
 *
 * Restrictions:
 *   - Negative values and null are not allowed for number of samples N. Behaviour is not specified.
 *   - The minimum allowed value of N is 1. The maximum allowed value of N is 32767.
 *   - Due to integer divisions the calculated output can differ by +-1 from expected result.
 *
 * Dependencies:
 *   - Calls function Ifx_DPSearch_s16
 *   - Calls function Ifx_IpoCur_s8
 *
 * Resources:
 *   - Minimum memory-usage of one curve: 2 bytes + 4 bytes * N
 *     e.g. if N=10 then a minimum of 42 bytes are used; can be more depending on memory alignment
 *
 * \param       sint16          Xin         Input to distribution
 * \param       sint16          N           Number of samples
 * \param       const sint16 *  X_array     Pointer to array with distribution
 * \param       const sint8 *   Val_array   Pointer to array with values
 * \return      sint8                       Looked-up value
 **********************************************************************************************************************
 */
LOCAL_INLINE sint8 Ifx_Prv_IntLkUpCur_s16_s8_Inl(sint16 Xin, sint16 N, const sint16* X_array, const sint8* Val_array)
{
    Ifx_DPResultU16_Type TmpSRes_st;
    Ifx_DPSearch_s16(&TmpSRes_st, Xin, N, X_array);

    return Ifx_LkUpCur_s8(&TmpSRes_st, Val_array);
}

/**
 **********************************************************************************************************************
 * Ifx_IntLkUpCur_s16_u16
 *
 * \brief Lookup of an uint16 curve with a sint16 distrubution at a given position.
 *
 * Looks-up the setpoint between two samples of a curve with distribution X and values Val at position Xin.
 * The input Xin and the number of samples must be given as value variable.
 * The distribution X and the values Val must be given as pointer variable.
 * If the input Xin is out of range, the result value is satured.
 * The usecase of this function is the return of the exact samples of a single curve without any interpolation.
 *
 * Calculation:
 *   Result = Val[0]    if: X[min] <= Xin <= X[max]
 *   Result = Val[1]    if: Xin <= X[min]
 *   Result = Val[0]    if: Xin >= X[max]
 *
 *   Legend:
 *   X[0]:   position before Xin (setpoint)     Xin:    input position
 *   X[1]:   position after Xin                 X[min]: first position
 *   Val[0]: value at X[0]                      X[max]: last position
 *   Val[1]: value at X[1]
 *
 * Record-Layout: RlyCurve_S16_U16
 *
 * Restrictions:
 *   - Negative values and null are not allowed for number of samples N. Behaviour is not specified.
 *   - The minimum allowed value of N is 1. The maximum allowed value of N is 32767.
 *   - Due to integer divisions the calculated output can differ by +-1 from expected result.
 *
 * Dependencies:
 *   - Calls function Ifx_DPSearch_s16
 *   - Calls function Ifx_IpoCur_u16
 *
 * Resources:
 *   - Minimum memory-usage of one curve: 2 bytes + 4 bytes * N
 *     e.g. if N=10 then a minimum of 42 bytes are used; can be more depending on memory alignment
 *
 * \param       sint16          Xin         Input to distribution
 * \param       sint16          N           Number of samples
 * \param       const sint16 *  X_array     Pointer to array with distribution
 * \param       const uint16 *  Val_array   Pointer to array with values
 * \return      uint16                      Looked-up value
 **********************************************************************************************************************
 */
LOCAL_INLINE uint16 Ifx_Prv_IntLkUpCur_s16_u16_Inl(sint16 Xin, sint16 N, const sint16* X_array, 
                                                   const uint16* Val_array)
{
    Ifx_DPResultU16_Type TmpSRes_st;
    Ifx_DPSearch_s16(&TmpSRes_st, Xin, N, X_array);

    return Ifx_LkUpCur_u16(&TmpSRes_st, Val_array);
}

/**
 **********************************************************************************************************************
 * Ifx_IntLkUpCur_s16_u8
 *
 * \brief Lookup of an uint8 curve with a sint16 distrubution at a given position.
 *
 * Looks-up the setpoint between two samples of a curve with distribution X and values Val at position Xin.
 * The input Xin and the number of samples must be given as value variable.
 * The distribution X and the values Val must be given as pointer variable.
 * If the input Xin is out of range, the result value is satured.
 * The usecase of this function is the return of the exact samples of a single curve without any interpolation.
 *
 * Calculation:
 *   Result = Val[0]    if: X[min] <= Xin <= X[max]
 *   Result = Val[1]    if: Xin <= X[min]
 *   Result = Val[0]    if: Xin >= X[max]
 *
 *   Legend:
 *   X[0]:   position before Xin (setpoint)     Xin:    input position
 *   X[1]:   position after Xin                 X[min]: first position
 *   Val[0]: value at X[0]                      X[max]: last position
 *   Val[1]: value at X[1]
 *
 * Record-Layout: RlyCurve_S16_U8
 *
 * Restrictions:
 *   - Negative values and null are not allowed for number of samples N. Behaviour is not specified.
 *   - The minimum allowed value of N is 1. The maximum allowed value of N is 32767.
 *   - Due to integer divisions the calculated output can differ by +-1 from expected result.
 *
 * Dependencies:
 *   - Calls function Ifx_DPSearch_s16
 *   - Calls function Ifx_IpoCur_u8
 *
 * Resources:
 *   - Minimum memory-usage of one curve: 2 bytes + 4 bytes * N
 *     e.g. if N=10 then a minimum of 42 bytes are used; can be more depending on memory alignment
 *
 * \param       sint16          Xin         Input to distribution
 * \param       sint16          N           Number of samples
 * \param       const sint16 *  X_array     Pointer to array with distribution
 * \param       const uint8 *   Val_array   Pointer to array with values
 * \return      uint8                       Looked-up value
 **********************************************************************************************************************
 */
LOCAL_INLINE uint8 Ifx_Prv_IntLkUpCur_s16_u8_Inl(sint16 Xin, sint16 N, const sint16* X_array, const uint8* Val_array)
{
    Ifx_DPResultU16_Type TmpSRes_st;
    Ifx_DPSearch_s16(&TmpSRes_st, Xin, N, X_array);

    return Ifx_LkUpCur_u8(&TmpSRes_st, Val_array);
}

/**
 **********************************************************************************************************************
 * Ifx_IntLkUpCur_s8_s16
 *
 * \brief Lookup of an sint16 curve with a sint8 distrubution at a given position.
 *
 * Looks-up the setpoint between two samples of a curve with distribution X and values Val at position Xin.
 * The input Xin and the number of samples must be given as value variable.
 * The distribution X and the values Val must be given as pointer variable.
 * If the input Xin is out of range, the result value is satured.
 * The usecase of this function is the return of the exact samples of a single curve without any interpolation.
 *
 * Calculation:
 *   Result = Val[0]    if: X[min] <= Xin <= X[max]
 *   Result = Val[1]    if: Xin <= X[min]
 *   Result = Val[0]    if: Xin >= X[max]
 *
 *   Legend:
 *   X[0]:   position before Xin (setpoint)     Xin:    input position
 *   X[1]:   position after Xin                 X[min]: first position
 *   Val[0]: value at X[0]                      X[max]: last position
 *   Val[1]: value at X[1]
 *
 * Record-Layout: RlyCurve_S8_S16
 *
 * Restrictions:
 *   - Negative values and null are not allowed for number of samples N. Behaviour is not specified.
 *   - The minimum allowed value of N is 1. The maximum allowed value of N is 127.
 *
 * Dependencies:
 *   - Calls function Ifx_DPSearch_s8
 *   - Calls function Ifx_IpoCur_s16
 *
 * Resources:
 *   - Minimum memory-usage of one curve: 1 bytes + 2 bytes * N
 *     e.g. if N=10 then a minimum of 21 bytes are used; can be more depending on memory alignment
 *
 * \param       sint8           Xin         Input to distribution
 * \param       sint8           N           Number of samples
 * \param       const sint8 *   X_array     Pointer to array with distribution
 * \param       const sint16 *  Val_array   Pointer to array with values
 * \return      sint16                      Looked-up value
 **********************************************************************************************************************
 */
LOCAL_INLINE sint16 Ifx_Prv_IntLkUpCur_s8_s16_Inl(sint8 Xin, sint8 N, const sint8* X_array, const sint16* Val_array)
{
    Ifx_DPResultU16_Type TmpSRes_st;
    Ifx_DPSearch_s8(&TmpSRes_st, Xin, N, X_array);

    return Ifx_LkUpCur_s16(&TmpSRes_st, Val_array);
}

/**
 **********************************************************************************************************************
 * Ifx_IntLkUpCur_s8_s8
 *
 * \brief Lookup of an sint8 curve with a sint8 distrubution at a given position.
 *
 * Looks-up the setpoint between two samples of a curve with distribution X and values Val at position Xin.
 * The input Xin and the number of samples must be given as value variable.
 * The distribution X and the values Val must be given as pointer variable.
 * If the input Xin is out of range, the result value is satured.
 * The usecase of this function is the return of the exact samples of a single curve without any interpolation.
 *
 * Calculation:
 *   Result = Val[0]    if: X[min] <= Xin <= X[max]
 *   Result = Val[1]    if: Xin <= X[min]
 *   Result = Val[0]    if: Xin >= X[max]
 *
 *   Legend:
 *   X[0]:   position before Xin (setpoint)     Xin:    input position
 *   X[1]:   position after Xin                 X[min]: first position
 *   Val[0]: value at X[0]                      X[max]: last position
 *   Val[1]: value at X[1]
 *
 * Record-Layout: RlyCurve_S8_S8
 *
 * Restrictions:
 *   - Negative values and null are not allowed for number of samples N. Behaviour is not specified.
 *   - The minimum allowed value of N is 1. The maximum allowed value of N is 127.
 *
 * Dependencies:
 *   - Calls function Ifx_DPSearch_s8
 *   - Calls function Ifx_IpoCur_s8
 *
 * Resources:
 *   - Minimum memory-usage of one curve: 1 bytes + 2 bytes * N
 *     e.g. if N=10 then a minimum of 21 bytes are used; can be more depending on memory alignment
 *
 * \param       sint8           Xin         Input to distribution
 * \param       sint8           N           Number of samples
 * \param       const sint8 *   X_array     Pointer to array with distribution
 * \param       const sint8 *   Val_array   Pointer to array with values
 * \return      sint8                       Looked-up value
 **********************************************************************************************************************
 */
LOCAL_INLINE sint8 Ifx_Prv_IntLkUpCur_s8_s8_Inl(sint8 Xin, sint8 N, const sint8* X_array, const sint8* Val_array)
{
    Ifx_DPResultU16_Type TmpSRes_st;
    Ifx_DPSearch_s8(&TmpSRes_st, Xin, N, X_array);

    return Ifx_LkUpCur_s8(&TmpSRes_st, Val_array);
}

LOCAL_INLINE uint16 Ifx_Prv_IntLkUpCur_s8_u16_Inl(sint8 Xin, sint8 N, const sint8* X_array, const uint16* Val_array)
{
    Ifx_DPResultU16_Type TmpSRes_st;
    Ifx_Prv_IndexCalc_s8_Inl(&TmpSRes_st, Xin, N, X_array);

    return Ifx_LkUpCur_u16(&TmpSRes_st, Val_array);
}

/**
 **********************************************************************************************************************
 * Ifx_IntLkUpCur_s8_u8
 *
 * \brief Lookup of an uint8 curve with a sint8 distrubution at a given position.
 *
 * Looks-up the setpoint between two samples of a curve with distribution X and values Val at position Xin.
 * The input Xin and the number of samples must be given as value variable.
 * The distribution X and the values Val must be given as pointer variable.
 * If the input Xin is out of range, the result value is satured.
 * The usecase of this function is the return of the exact samples of a single curve without any interpolation.
 *
 * Calculation:
 *   Result = Val[0]    if: X[min] <= Xin <= X[max]
 *   Result = Val[1]    if: Xin <= X[min]
 *   Result = Val[0]    if: Xin >= X[max]
 *
 *   Legend:
 *   X[0]:   position before Xin (setpoint)     Xin:    input position
 *   X[1]:   position after Xin                 X[min]: first position
 *   Val[0]: value at X[0]                      X[max]: last position
 *   Val[1]: value at X[1]
 *
 * Record-Layout: RlyCurve_S8_U8
 *
 * Restrictions:
 *   - Negative values and null are not allowed for number of samples N. Behaviour is not specified.
 *   - The minimum allowed value of N is 1. The maximum allowed value of N is 127.
 *
 * Dependencies:
 *   - Calls function Ifx_DPSearch_s8
 *   - Calls function Ifx_IpoCur_u8
 *
 * Resources:
 *   - Minimum memory-usage of one curve: 1 bytes + 2 bytes * N
 *     e.g. if N=10 then a minimum of 21 bytes are used; can be more depending on memory alignment
 *
 * \param       sint8           Xin         Input to distribution
 * \param       sint8           N           Number of samples
 * \param       const sint8 *   X_array     Pointer to array with distribution
 * \param       const uint8 *   Val_array   Pointer to array with values
 * \return      uint8                       Looked-up value
 **********************************************************************************************************************
 */
LOCAL_INLINE uint8 Ifx_Prv_IntLkUpCur_s8_u8_Inl(sint8 Xin, sint8 N, const sint8* X_array, const uint8* Val_array)
{
    Ifx_DPResultU16_Type TmpSRes_st;
    Ifx_DPSearch_s8(&TmpSRes_st, Xin, N, X_array);

    return Ifx_LkUpCur_u8(&TmpSRes_st, Val_array);
}

/**
 **********************************************************************************************************************
 * Ifx_IntLkUpCur_u16_s16
 *
 * \brief Lookup of an sint16 curve with a uint16 distrubution at a given position.
 *
 * Looks-up the setpoint between two samples of a curve with distribution X and values Val at position Xin.
 * The input Xin and the number of samples must be given as value variable.
 * The distribution X and the values Val must be given as pointer variable.
 * If the input Xin is out of range, the result value is satured.
 * The usecase of this function is the return of the exact samples of a single curve without any interpolation.
 *
 * Calculation:
 *   Result = Val[0]    if: X[min] <= Xin <= X[max]
 *   Result = Val[1]    if: Xin <= X[min]
 *   Result = Val[0]    if: Xin >= X[max]
 *
 *   Legend:
 *   X[0]:   position before Xin (setpoint)     Xin:    input position
 *   X[1]:   position after Xin                 X[min]: first position
 *   Val[0]: value at X[0]                      X[max]: last position
 *   Val[1]: value at X[1]
 *
 * Record-Layout: RlyCurve_U16_S16
 *
 * Restrictions:
 *   - Null is not allowed for number of samples N. Behaviour is not specified.
 *   - The minimum allowed value of N is 1. The maximum allowed value of N is 65535.
 *   - Due to integer divisions the calculated output can differ by +-1 from expected result.
 *
 * Dependencies:
 *   - Calls function Ifx_DPSearch_u16
 *   - Calls function Ifx_IpoCur_s16
 *
 * Resources:
 *   - Minimum memory-usage of one curve: 2 bytes + 4 bytes * N
 *     e.g. if N=10 then a minimum of 42 bytes are used; can be more depending on memory alignment
 *
 * \param       uint16          Xin         Input to distribution
 * \param       uint16          N           Number of samples
 * \param       const uint16 *  X_array     Pointer to array with distribution
 * \param       const sint16 *  Val_array   Pointer to array with values
 * \return      sint16                      Looked-up value
 **********************************************************************************************************************
 */
LOCAL_INLINE sint16 Ifx_Prv_IntLkUpCur_u16_s16_Inl(uint16 Xin, uint16 N, const uint16* X_array, 
                                                   const sint16* Val_array)
{
    Ifx_DPResultU16_Type TmpSRes_st;
    Ifx_DPSearch_u16(&TmpSRes_st, Xin, N, X_array);

    return Ifx_LkUpCur_s16(&TmpSRes_st, Val_array);
}


/**
 **********************************************************************************************************************
 * Ifx_IntLkUpCur_u16_s8
 *
 * \brief Lookup of an sint8 curve with a uint16 distrubution at a given position.
 *
 * Looks-up the setpoint between two samples of a curve with distribution X and values Val at position Xin.
 * The input Xin and the number of samples must be given as value variable.
 * The distribution X and the values Val must be given as pointer variable.
 * If the input Xin is out of range, the result value is satured.
 * The usecase of this function is the return of the exact samples of a single curve without any interpolation.
 *
 * Calculation:
 *   Result = Val[0]    if: X[min] <= Xin <= X[max]
 *   Result = Val[1]    if: Xin <= X[min]
 *   Result = Val[0]    if: Xin >= X[max]
 *
 *   Legend:
 *   X[0]:   position before Xin (setpoint)     Xin:    input position
 *   X[1]:   position after Xin                 X[min]: first position
 *   Val[0]: value at X[0]                      X[max]: last position
 *   Val[1]: value at X[1]
 *
 * Record-Layout: RlyCurve_U16_S8
 *
 * Restrictions:
 *   - Null is not allowed for number of samples N. Behaviour is not specified.
 *   - The minimum allowed value of N is 1. The maximum allowed value of N is 65535.
 *   - Due to integer divisions the calculated output can differ by +-1 from expected result.
 *
 * Dependencies:
 *   - Calls function Ifx_DPSearch_u16
 *   - Calls function Ifx_IpoCur_s8
 *
 * Resources:
 *   - Minimum memory-usage of one curve: 2 bytes + 4 bytes * N
 *     e.g. if N=10 then a minimum of 42 bytes are used; can be more depending on memory alignment
 *
 * \param       uint16          Xin         Input to distribution
 * \param       uint16          N           Number of samples
 * \param       const uint16 *  X_array     Pointer to array with distribution
 * \param       const sint8 *   Val_array   Pointer to array with values
 * \return      sint8                       Looked-up value
 **********************************************************************************************************************
 */
LOCAL_INLINE sint8 Ifx_Prv_IntLkUpCur_u16_s8_Inl(uint16 Xin, uint16 N, const uint16* X_array, const sint8* Val_array)
{
    Ifx_DPResultU16_Type TmpSRes_st;
    Ifx_DPSearch_u16(&TmpSRes_st, Xin, N, X_array);

    return Ifx_LkUpCur_s8(&TmpSRes_st, Val_array);
}

/**
 **********************************************************************************************************************
 * Ifx_IntLkUpCur_u16_u16
 *
 * \brief Lookup of an uint16 curve with a uint16 distrubution at a given position.
 *
 * Looks-up the setpoint between two samples of a curve with distribution X and values Val at position Xin.
 * The input Xin and the number of samples must be given as value variable.
 * The distribution X and the values Val must be given as pointer variable.
 * If the input Xin is out of range, the result value is satured.
 * The usecase of this function is the return of the exact samples of a single curve without any interpolation.
 *
 * Calculation:
 *   Result = Val[0]    if: X[min] <= Xin <= X[max]
 *   Result = Val[1]    if: Xin <= X[min]
 *   Result = Val[0]    if: Xin >= X[max]
 *
 *   Legend:
 *   X[0]:   position before Xin (setpoint)     Xin:    input position
 *   X[1]:   position after Xin                 X[min]: first position
 *   Val[0]: value at X[0]                      X[max]: last position
 *   Val[1]: value at X[1]
 *
 * Record-Layout: RlyCurve_U16_U16
 *
 * Restrictions:
 *   - Null is not allowed for number of samples N. Behaviour is not specified.
 *   - The minimum allowed value of N is 1. The maximum allowed value of N is 65535.
 *   - Due to integer divisions the calculated output can differ by +-1 from expected result.
 *
 * Dependencies:
 *   - Calls function Ifx_DPSearch_u16
 *   - Calls function Ifx_IpoCur_u16
 *
 * Resources:
 *   - Minimum memory-usage of one curve: 2 bytes + 4 bytes * N
 *     e.g. if N=10 then a minimum of 42 bytes are used; can be more depending on memory alignment
 *
 * \param       uint16          Xin         Input to distribution
 * \param       uint16          N           Number of samples
 * \param       const uint16 *  X_array     Pointer to array with distribution
 * \param       const uint16 *  Val_array   Pointer to array with values
 * \return      uint16                      Looked-up value
 **********************************************************************************************************************
 */
LOCAL_INLINE uint16 Ifx_Prv_IntLkUpCur_u16_u16_Inl(uint16 Xin, uint16 N, const uint16* X_array, 
                                                   const uint16* Val_array)
{
    Ifx_DPResultU16_Type TmpSRes_st;
    Ifx_DPSearch_u16(&TmpSRes_st, Xin, N, X_array);

    return Ifx_LkUpCur_u16(&TmpSRes_st, Val_array);
}

/**
 **********************************************************************************************************************
 * Ifx_IntLkUpCur_u16_u8
 *
 * \brief Lookup of an uint8 curve with a uint16 distrubution at a given position.
 *
 * Looks-up the setpoint between two samples of a curve with distribution X and values Val at position Xin.
 * The input Xin and the number of samples must be given as value variable.
 * The distribution X and the values Val must be given as pointer variable.
 * If the input Xin is out of range, the result value is satured.
 * The usecase of this function is the return of the exact samples of a single curve without any interpolation.
 *
 * Calculation:
 *   Result = Val[0]    if: X[min] <= Xin <= X[max]
 *   Result = Val[1]    if: Xin <= X[min]
 *   Result = Val[0]    if: Xin >= X[max]
 *
 *   Legend:
 *   X[0]:   position before Xin (setpoint)     Xin:    input position
 *   X[1]:   position after Xin                 X[min]: first position
 *   Val[0]: value at X[0]                      X[max]: last position
 *   Val[1]: value at X[1]
 *
 * Record-Layout: RlyCurve_U16_U8
 *
 * Restrictions:
 *   - Null is not allowed for number of samples N. Behaviour is not specified.
 *   - The minimum allowed value of N is 1. The maximum allowed value of N is 65535.
 *   - Due to integer divisions the calculated output can differ by +-1 from expected result.
 *
 * Dependencies:
 *   - Calls function Ifx_DPSearch_u16
 *   - Calls function Ifx_IpoCur_u8
 *
 * Resources:
 *   - Minimum memory-usage of one curve: 2 bytes + 4 bytes * N
 *     e.g. if N=10 then a minimum of 42 bytes are used; can be more depending on memory alignment
 *
 * \param       uint16          Xin         Input to distribution
 * \param       uint16          N           Number of samples
 * \param       const uint16 *  X_array     Pointer to array with distribution
 * \param       const uint8 *   Val_array   Pointer to array with values
 * \return      uint8                       Looked-up value
 **********************************************************************************************************************
 */
LOCAL_INLINE uint8 Ifx_Prv_IntLkUpCur_u16_u8_Inl(uint16 Xin, uint16 N, const uint16* X_array, const uint8* Val_array)
{
    Ifx_DPResultU16_Type TmpSRes_st;
    Ifx_DPSearch_u16(&TmpSRes_st, Xin, N, X_array);

    return Ifx_LkUpCur_u8(&TmpSRes_st, Val_array);
}

/**
 **********************************************************************************************************************
 * Ifx_IntLkUpCur_u8_s16
 *
 * \brief Lookup of an sint16 curve with a uint8 distrubution at a given position.
 *
 * Looks-up the setpoint between two samples of a curve with distribution X and values Val at position Xin.
 * The input Xin and the number of samples must be given as value variable.
 * The distribution X and the values Val must be given as pointer variable.
 * If the input Xin is out of range, the result value is satured.
 * The usecase of this function is the return of the exact samples of a single curve without any interpolation.
 *
 * Calculation:
 *   Result = Val[0]    if: X[min] <= Xin <= X[max]
 *   Result = Val[1]    if: Xin <= X[min]
 *   Result = Val[0]    if: Xin >= X[max]
 *
 *   Legend:
 *   X[0]:   position before Xin (setpoint)     Xin:    input position
 *   X[1]:   position after Xin                 X[min]: first position
 *   Val[0]: value at X[0]                      X[max]: last position
 *   Val[1]: value at X[1]
 *
 * Record-Layout: RlyCurve_U8_S16
 *
 * Restrictions:
 *   - Null is not allowed for number of samples N. Behaviour is not specified.
 *   - The minimum allowed value of N is 1. The maximum allowed value of N is 255.
 *   - Due to integer divisions the calculated output can differ by +-1 from expected result.
 *
 * Dependencies:
 *   - Calls function Ifx_DPSearch_u8
 *   - Calls function Ifx_IpoCur_s16
 *
 * Resources:
 *   - Minimum memory-usage of one curve: 1 bytes + 2 bytes * N
 *     e.g. if N=10 then a minimum of 21 bytes are used; can be more depending on memory alignment
 *
 * \param       uint8           Xin         Input to distribution
 * \param       uint8           N           Number of samples
 * \param       const uint8 *   X_array     Pointer to array with distribution
 * \param       const sint16 *  Val_array   Pointer to array with values
 * \return      sint16                      Looked-up value
 **********************************************************************************************************************
 */
LOCAL_INLINE sint16 Ifx_Prv_IntLkUpCur_u8_s16_Inl(uint8 Xin, uint8 N, const uint8* X_array, const sint16* Val_array)
{
    Ifx_DPResultU16_Type TmpSRes_st;
    Ifx_DPSearch_u8(&TmpSRes_st, Xin, N, X_array);

    return Ifx_LkUpCur_s16(&TmpSRes_st, Val_array);
}

/**
 **********************************************************************************************************************
 * Ifx_IntLkUpCur_u8_s8
 *
 * \brief Lookup of an sint8 curve with a uint8 distrubution at a given position.
 *
 * Looks-up the setpoint between two samples of a curve with distribution X and values Val at position Xin.
 * The input Xin and the number of samples must be given as value variable.
 * The distribution X and the values Val must be given as pointer variable.
 * If the input Xin is out of range, the result value is satured.
 * The usecase of this function is the return of the exact samples of a single curve without any interpolation.
 *
 * Calculation:
 *   Result = Val[0]    if: X[min] <= Xin <= X[max]
 *   Result = Val[1]    if: Xin <= X[min]
 *   Result = Val[0]    if: Xin >= X[max]
 *
 *   Legend:
 *   X[0]:   position before Xin (setpoint)     Xin:    input position
 *   X[1]:   position after Xin                 X[min]: first position
 *   Val[0]: value at X[0]                      X[max]: last position
 *   Val[1]: value at X[1]
 *
 * Record-Layout: RlyCurve_U8_S8
 *
 * Restrictions:
 *   - Null is not allowed for number of samples N. Behaviour is not specified.
 *   - The minimum allowed value of N is 1. The maximum allowed value of N is 255.
 *   - Due to integer divisions the calculated output can differ by +-1 from expected result.
 *
 * Dependencies:
 *   - Calls function Ifx_DPSearch_u8
 *   - Calls function Ifx_IpoCur_s8
 *
 * Resources:
 *   - Minimum memory-usage of one curve: 1 bytes + 2 bytes * N
 *     e.g. if N=10 then a minimum of 21 bytes are used; can be more depending on memory alignment
 *
 * \param       uint8           Xin         Input to distribution
 * \param       uint8           N           Number of samples
 * \param       const uint8 *   X_array     Pointer to array with distribution
 * \param       const sint8 *   Val_array   Pointer to array with values
 * \return      sint8                       Looked-up value
 **********************************************************************************************************************
 */
LOCAL_INLINE sint8 Ifx_Prv_IntLkUpCur_u8_s8_Inl(uint8 Xin, uint8 N, const uint8* X_array, const sint8* Val_array)
{
    Ifx_DPResultU16_Type TmpSRes_st;
    Ifx_DPSearch_u8(&TmpSRes_st, Xin, N, X_array);

    return Ifx_LkUpCur_s8(&TmpSRes_st, Val_array);
}

/**
 **********************************************************************************************************************
 * Ifx_IntLkUpCur_u8_u16
 *
 * \brief Lookup of an uint16 curve with a uint8 distrubution at a given position.
 *
 * Looks-up the setpoint between two samples of a curve with distribution X and values Val at position Xin.
 * The input Xin and the number of samples must be given as value variable.
 * The distribution X and the values Val must be given as pointer variable.
 * If the input Xin is out of range, the result value is satured.
 * The usecase of this function is the return of the exact samples of a single curve without any interpolation.
 *
 * Calculation:
 *   Result = Val[0]    if: X[min] <= Xin <= X[max]
 *   Result = Val[1]    if: Xin <= X[min]
 *   Result = Val[0]    if: Xin >= X[max]
 *
 *   Legend:
 *   X[0]:   position before Xin (setpoint)     Xin:    input position
 *   X[1]:   position after Xin                 X[min]: first position
 *   Val[0]: value at X[0]                      X[max]: last position
 *   Val[1]: value at X[1]
 *
 * Record-Layout: RlyCurve_U8_U16
 *
 * Restrictions:
 *   - Null is not allowed for number of samples N. Behaviour is not specified.
 *   - The minimum allowed value of N is 1. The maximum allowed value of N is 255.
 *   - Due to integer divisions the calculated output can differ by +-1 from expected result.
 *
 * Dependencies:
 *   - Calls function Ifx_DPSearch_u8
 *   - Calls function Ifx_IpoCur_u16
 *
 * Resources:
 *   - Minimum memory-usage of one curve: 1 bytes + 2 bytes * N
 *     e.g. if N=10 then a minimum of 21 bytes are used; can be more depending on memory alignment
 *
 * \param       uint8           Xin         Input to distribution
 * \param       uint8           N           Number of samples
 * \param       const uint8 *   X_array     Pointer to array with distribution
 * \param       const uint16 *  Val_array   Pointer to array with values
 * \return      uint16                      Looked-up value
 **********************************************************************************************************************
 */
LOCAL_INLINE uint16 Ifx_Prv_IntLkUpCur_u8_u16_Inl(uint8 Xin, uint8 N, const uint8* X_array, const uint16* Val_array)
{
    Ifx_DPResultU16_Type TmpSRes_st;
    Ifx_DPSearch_u8(&TmpSRes_st, Xin, N, X_array);

    return Ifx_LkUpCur_u16(&TmpSRes_st, Val_array);
}

LOCAL_INLINE uint8 Ifx_Prv_IntLkUpCur_u8_u8_Inl(uint8 Xin, uint8 N, const uint8* X_array, const uint8* Val_array)
{
    Ifx_DPResultU16_Type TmpSRes_st;
    Ifx_Prv_IndexCalc_u8_Inl(&TmpSRes_st, Xin, N, X_array);

    return Ifx_LkUpCur_u8(&TmpSRes_st, Val_array);
}

/**
 **********************************************************************************************************************
 * Ifx_IntLkUpFixCur_s16_s16
 *
 * \brief Lookup of an sint16 curve with equidistant samples.
 *
 * Lookup of an curve with equidistant samples. The cure is given by a sint16 array.
 * The x-axis begins at Offset and has N samples in intervals of Intv.
 * Example: N = 5, Offset = 20, Shift = 2 then x-axis = {20, 24, 28, 32, 36}
 *
 * \param   sint16          Xin         Input x-axis-point
 * \param   sint16          N           Number of samples
 * \param   const sint16*   Val_array   Pointer to array with curve data
 * \param   sint16          Offset      Begin of the x-axis
 * \param   sint16          Shift       Shift of Interval between two samples
 * \return  sint16                      Result of interpolation
 **********************************************************************************************************************
 */
 LOCAL_INLINE sint16 Ifx_Prv_IntLkUpFixCur_s16_s16_Inl(sint16 Xin, sint16 N, const sint16* Val_array, sint16 Offset, 
                                                      sint16 Shift)
{
    uint16 temp_u16;
    temp_u16 = (1u << (uint16)Shift);
    return (Ifx_IntLkUpFixICur_s16_s16(Xin, N, Val_array, Offset, (sint16)(temp_u16)));
}

/**
 **********************************************************************************************************************
 * Ifx_IntLkUpFixCur_u16_u16
 *
 * \brief Lookup of an uint16 curve with equidistant samples.
 *
 * Lookup of an curve with equidistant samples. The cure is given by a uint16 array.
 * The x-axis begins at Offset and has N samples in intervals of Intv.
 * Example: N = 5, Offset = 20, Shift = 2 then x-axis = {20, 24, 28, 32, 36}
 *
 * \param   uint16          Xin         Input x-axis-point
 * \param   uint16          N           Number of samples
 * \param   const sint16*   Val_array   Pointer to array with curve data
 * \param   uint16          Offset      Begin of the x-axis
 * \param   uint16          Shift       Shift of Interval between two samples
 * \return  uint16                      Result of interpolation
 **********************************************************************************************************************
 */
LOCAL_INLINE uint16 Ifx_Prv_IntLkUpFixCur_u16_u16_Inl(uint16 Xin, uint16 N, const uint16* Val_array, uint16 Offset, 
                                                      uint16 Shift)
{
    return (Ifx_IntLkUpFixICur_u16_u16(Xin, N, Val_array, Offset, (uint16)(1uL << Shift)));
}

/**
 **********************************************************************************************************************
 * Ifx_IntLkUpFixICur_s16_s16
 *
 * \brief Lookup of an sint16 curve with equidistant samples.
 *
 * Lookup of an curve with equidistant samples. The cure is given by a sint16 array.
 * The x-axis begins at Offset and has N samples in intervals of Intv.
 * Example: N = 5, Offset = 20, Intv = 10 then x-axis = {20, 30, 40, 50, 60}
 *
 * \param   sint16          Xin         Input x-axis-point
 * \param   sint16          N           Number of samples
 * \param   const sint16*   Val_array   Pointer to array with curve data
 * \param   sint16          Offset      Begin of the x-axis
 * \param   sint16          Interval    Interval between two samples
 * \return  sint16                      Result of interpolation
 **********************************************************************************************************************
 */
LOCAL_INLINE sint16 Ifx_Prv_IntLkUpFixICur_s16_s16_Inl(sint16 Xin, sint16 N, const sint16* Val_array, sint16 Offset, 
                                                       sint16 Interval)
{
    sint16_least i = 0;
    sint32 PointX_s32 = (sint32)Offset;
    sint16 result_s16 = Val_array[0];

    /* check if input is below the x-axis begin */
    if(Xin > Offset)
    {
        while((sint32)Xin >= PointX_s32)
        {
            i++;
            PointX_s32 += (sint32)Interval;
        }

        /* check if input is above the x-axis end */
        N--;
        if(i > (sint16_least)N)
        {
            result_s16 = Val_array[N];
        }
        else
        {
            result_s16 = Val_array[i - 1];
        }
    }

    return (result_s16);
}

/**
 **********************************************************************************************************************
 * Ifx_IntLkUpFixICur_u16_u16
 *
 * \brief Lookup of an uint16 curve with equidistant samples.
 *
 * Lookup of an curve with equidistant samples. The cure is given by a uint16 array.
 * The x-axis begins at Offset and has N samples in intervals of Intv.
 * Example: N = 5, Offset = 20, Intv = 10 then x-axis = {20, 30, 40, 50, 60}
 *
 * \param   uint16          Xin         Input x-axis-point
 * \param   uint16          N           Number of samples
 * \param   const uint16*   Val_array   Pointer to array with curve data
 * \param   uint16          Offset      Begin of the x-axis
 * \param   uint16          Interval    Interval between two samples
 * \return  uint16                      Result of interpolation
 **********************************************************************************************************************
 */
LOCAL_INLINE uint16 Ifx_Prv_IntLkUpFixICur_u16_u16_Inl(uint16 Xin, uint16 N, const uint16* Val_array, uint16 Offset, 
                                                       uint16 Interval)
{
    uint16_least i = 0;
    sint32 PointX_s32 = (sint32)Offset;
    uint16 result_u16 = Val_array[0];

    /* check if input is below the x-axis begin */
    if(Xin > Offset)
    {
        while((sint32)Xin >= PointX_s32)
        {
            i++;
            PointX_s32 += (sint32)Interval;
        }

        /* check if input is above the x-axis end */
        N--;
        if(i > (uint16_least)N)
        {
            result_u16 = Val_array[N];
        }
        else
        {
            result_u16 = Val_array[i - 1u];
        }
    }

    return (result_u16);
}

/**
 **********************************************************************************************************************
 * Ifx_IpoCur_s16
 *
 * \brief Interpolation of an sint16 curve with input from distribution search.
 *
 * Interpolation of an sint16 curve with input from previous search.
 * The search result contains index and ratio in a given distribution.
 * The searchresult is not modified by this function.
 * The searchresult can be used multiple for a groups of curves.
 *
 * Record-Layout: RlyCurve_S16
 *
 * Restrictions:
 *   - Only the Ifx_DPSearch_s8/U8/S16U16 functions are allowed to get a vaild searchresult
 *     which is passed to this function. Do not fill up the search result manually.
 *   - Due to integer divisions the calculated output can differ by +-1 from expected result.
 *
 * Dependencies:
 *   - Uses structure Ifx_DPResultU16_Type
 *
 * \param   const Ifx_DPResultU16_Type* const dpResult        Pointer to searchresult in x distribution
 * \param   const sint16 *                    Val_array       Pointer to values of curve
 * \return  sint16                                            Result of interpolation
 **********************************************************************************************************************
 */
LOCAL_INLINE sint16 Ifx_Prv_IpoCur_s16_Inl(const Ifx_DPResultU16_Type* const dpResult, const sint16* Val_array)
{
    Ifx_DPResultU16_Type dpResultCopy;

    sint16 Val_s16;

    /* 32bit copy action of 32bit aligned structure is required for data consistency */
    /* MR12 RULE 11.5 VIOLATION: Pointer to void to a pointer to object type is required. */
    Ifx_Prv_Copy32((void*)&dpResultCopy, (const void*)dpResult);

    Val_s16 = Val_array[dpResultCopy.Index];
    
    /* check if calculation is needed and avoid access violation */
    if(dpResultCopy.Ratio != 0)
    {
        Val_s16 = (sint16)Ifx_Prv_IpoCalc_S32_Inl((sint32)Val_s16, (sint32)Val_array[dpResultCopy.Index + 1u], 
                                                  (sint32)dpResultCopy.Ratio);
    }

    return Val_s16;
}

/**
 **********************************************************************************************************************
 * Ifx_IpoCur_s8
 *
 * \brief Interpolation of an sint8 curve with input from distribution search.
 *
 * Interpolation of an sint8 curve with input from previous search.
 * The search result contains index and ratio in a given distribution.
 * The searchresult is not modified by this function.
 * The searchresult can be used multiple for a groups of curves.
 *
 * Record-Layout: RlyCurve_S8
 *
 * Restrictions:
 *   - Only the Ifx_DPSearch_s8/U8/S8U16 functions are allowed to get a vaild searchresult
 *     which is passed to this function. Do not fill up the search result manually.
 *   - Due to integer divisions the calculated output can differ by +-1 from expected result.
 *
 * Dependencies:
 *   - Uses structure Ifx_DPResultU16_Type
 *
 * \param   const Ifx_DPResultU16_Type* const dpResult      Pointer to searchresult in x distribution
 * \param   const sint8 *                     Val_array     Pointer to values of curve
 * \return  sint8                                           Result of interpolation
 **********************************************************************************************************************
 */
LOCAL_INLINE sint8 Ifx_Prv_IpoCur_s8_Inl(const Ifx_DPResultU16_Type* const dpResult, const sint8* Val_array)
{
    Ifx_DPResultU16_Type dpResultCopy;
    
    sint8 Val_s8;
    
    /* 32bit copy action of 32bit aligned structure is required for data consistency */
    /* MR12 RULE 11.5 VIOLATION: Pointer to void to a pointer to object type is required. */
    Ifx_Prv_Copy32((void*)&dpResultCopy, (const void*)dpResult); 
    
    Val_s8 = Val_array[dpResultCopy.Index];

    /* check if calculation is needed and avoid access violation */
    if(dpResultCopy.Ratio != 0)
    {
        Val_s8 = (sint8)Ifx_Prv_IpoCalc_S32_Inl((sint32)Val_s8, (sint32)Val_array[dpResultCopy.Index + 1u], 
                                                (sint32)dpResultCopy.Ratio);
    }

    return Val_s8;
}

/**
 **********************************************************************************************************************
 * Ifx_IpoCur_u16
 *
 * \brief Interpolation of an uint16 curve with input from distribution search.
 *
 * Interpolation of an uint16 curve with input from previous search.
 * The search result contains index and ratio in a given distribution.
 * The searchresult is not modified by this function.
 * The searchresult can be used multiple for a groups of curves.
 *
 * Record-Layout: RlyCurve_U16
 *
 * Restrictions:
 *   - Only the Ifx_DPSearch_s8/U8/U16U16 functions are allowed to get a vaild searchresult
 *     which is passed to this function. Do not fill up the search result manually.
 *   - Due to integer divisions the calculated output can differ by +-1 from expected result.
 *
 * Dependencies:
 *   - Uses structure Ifx_DPResultU16_Type
 *
 * \param   const Ifx_DPResultU16_Type* const dpResult      Pointer to searchresult in x distribution
 * \param   const uint16 *                    Val_array     Pointer to values of curve
 * \return  uint16                                          Result of interpolation
 **********************************************************************************************************************
 */
LOCAL_INLINE uint16 Ifx_Prv_IpoCur_u16_Inl(const Ifx_DPResultU16_Type* const dpResult, const uint16* Val_array)
{
    Ifx_DPResultU16_Type dpResultCopy;

    uint16 Val_u16;
    
    /* 32bit copy action of 32bit aligned structure is required for data consistency */
    /* MR12 RULE 11.5 VIOLATION: Pointer to void to a pointer to object type is required. */
    Ifx_Prv_Copy32((void*)&dpResultCopy, (const void*)dpResult);
    
    Val_u16 = Val_array[dpResultCopy.Index];

    /* check if calculation is needed and avoid access violation */
    if(dpResultCopy.Ratio != 0)
    {
        Val_u16 = (uint16)Ifx_Prv_IpoCalc_S32_Inl((sint32)Val_u16, (sint32)Val_array[dpResultCopy.Index + 1u], 
                                                  (sint32)dpResultCopy.Ratio);
    }

    return Val_u16;
}

/**
 **********************************************************************************************************************
 * Ifx_IpoCur_u8
 *
 * \brief Interpolation of an uint8 curve with input from distribution search.
 *
 * Interpolation of an uint8 curve with input from previous search.
 * The search result contains index and ratio in a given distribution.
 * The searchresult is not modified by this function.
 * The searchresult can be used multiple for a groups of curves.
 *
 * Record-Layout: RlyCurve_U8
 *
 * Restrictions:
 *   - Only the Ifx_DPSearch_s8/U8/U8U16 functions are allowed to get a vaild searchresult
 *     which is passed to this function. Do not fill up the search result manually.
 *   - Due to integer divisions the calculated output can differ by +-1 from expected result.
 *
 * Dependencies:
 *   - Uses structure Ifx_DPResultU16_Type
 *
 * \param   const Ifx_DPResultU16_Type* const dpResult      Pointer to searchresult in x distribution
 * \param   const uint8 *                     Val_array     Pointer to values of curve
 * \return  uint8                                           Result of interpolation
 **********************************************************************************************************************
 */
LOCAL_INLINE uint8 Ifx_Prv_IpoCur_u8_Inl(const Ifx_DPResultU16_Type* const dpResult, const uint8* Val_array)
{
    Ifx_DPResultU16_Type dpResultCopy;

    uint8 Val_u8;

    /* 32bit copy action of 32bit aligned structure is required for data consistency */
    /* MR12 RULE 11.5 VIOLATION: Pointer to void to a pointer to object type is required. */
    Ifx_Prv_Copy32((void*)&dpResultCopy, (const void*)dpResult);

    Val_u8 = Val_array[dpResultCopy.Index];
    
    /* check if calculation is needed and avoid access violation */
    if(dpResultCopy.Ratio != 0)
    {
        Val_u8 = (uint8)Ifx_Prv_IpoCalc_S32_Inl((sint32)Val_u8, (sint32)Val_array[dpResultCopy.Index + 1u], 
                                                (sint32)dpResultCopy.Ratio);
    }

    return Val_u8;
}

/**
 **********************************************************************************************************************
 * Ifx_IpoMap_s16
 *
 * \brief Interpolation of an sint16 map with inputs from distribution search.
 *
 * Interpolation of an sint16 map with input
 * from previous search of index and ratio of two given distributions.
 * The searchresult is not modified by this function.
 *
 * Record-Layout: RB_MapGroup_S16
 *
 * Restrictions:
 *   - Only the Ifx_DPSearch_s8/U8/S16U16 functions are allowed to get a vaild searchresult
 *     which is passed to this function.
 *   - Negative values and Null are not allowed for number of samples num_value. Behaviour is not specified.
 *
 * Dependencies:
 *   - Calls function Ifx_IpoCur_s16
 *
 * \param       const Ifx_DPResultU16_Type* const dpResultX     Pointer to searchresult in x distribution
 * \param       const Ifx_DPResultU16_Type* const dpResultY     Pointer to Searchresult in y distribution
 * \param       uint16                            num_value     Number of y samples
 * \param       const sint16*                     Val_array     Pointer to values of map
 * \return      sint16                                          Interpolated value
 **********************************************************************************************************************
 */
LOCAL_INLINE sint16 Ifx_Prv_IpoMap_s16_Inl(const Ifx_DPResultU16_Type* const dpResultX, 
                                           const Ifx_DPResultU16_Type* const dpResultY, uint16 num_value, 
                                           const sint16* Val_array)
{
    Ifx_DPResultU16_Type dpResultCopyX;
    Ifx_DPResultU16_Type dpResultCopyY;
    
    sint16 TmpVal_s16[2];
    Ifx_DPResultU16_Type TmpSRes_st = { 0,0 };
    
    /* 32bit copy action of 32bit aligned structure is required for data consistency */
    /* MR12 RULE 11.5 VIOLATION: Pointer to void to a pointer to object type is required. */
    Ifx_Prv_Copy32((void*)&dpResultCopyX, (const void*)dpResultX);
    
    /* 32bit copy action of 32bit aligned structure is required for data consistency */
    /* MR12 RULE 11.5 VIOLATION: Pointer to void to a pointer to object type is required. */
    Ifx_Prv_Copy32((void*)&dpResultCopyY, (const void*)dpResultY);
    
    /* first fetch 2 virtual points on one X between two Y */
    TmpVal_s16[0] = Ifx_IpoCur_s16(&dpResultCopyY, &Val_array[ (dpResultCopyX.Index    * num_value)]);
    TmpVal_s16[1] = Ifx_IpoCur_s16(&dpResultCopyY, &Val_array[((dpResultCopyX.Index+1) * num_value)]);

    /* fill up auxillary search result */
    TmpSRes_st.Ratio = dpResultCopyX.Ratio;

    /* interpolate between the 2 virtual points and return result */
    return (Ifx_IpoCur_s16(&TmpSRes_st, &TmpVal_s16[0]));
}

/**
 **********************************************************************************************************************
 * Ifx_IpoMap_s8
 *
 * \brief Interpolation of an sint8 map with inputs from distribution search.
 *
 * Interpolation of an sint8 map with input
 * from previous search of index and ratio of two given distributions.
 * The searchresult is not modified by this function.
 *
 * Record-Layout: RB_MapGroup_S8
 *
 * Restrictions:
 *   - Only the Ifx_DPSearch_s8/U8/S16/U16 functions are allowed to get a vaild searchresult
 *     which is passed to this function.
 *   - Negative values and Null are not allowed for number of samples num_value. Behaviour is not specified.
 *
 * Dependencies:
 *   - Calls function Ifx_IpoCur_s8
 *
 * \param       const Ifx_DPResultU16_Type* const dpResultX     Pointer to searchresult in x distribution
 * \param       const Ifx_DPResultU16_Type* const dpResultY     Pointer to Searchresult in y distribution
 * \param       uint16                            num_value     Number of y samples
 * \param       const sint8*                      Val_array     Pointer to values of map
 * \return      sint8                                           Interpolated value
 **********************************************************************************************************************
 */
LOCAL_INLINE sint8 Ifx_Prv_IpoMap_s8_Inl(const Ifx_DPResultU16_Type* const dpResultX, 
                                         const Ifx_DPResultU16_Type* const dpResultY, uint16 num_value, 
                                         const sint8* Val_array)
{
    Ifx_DPResultU16_Type dpResultCopyX;
    Ifx_DPResultU16_Type dpResultCopyY;
    
    sint8 TmpVal_s8[2];
    Ifx_DPResultU16_Type TmpSRes_st = { 0,0 };
    
    /* 32bit copy action of 32bit aligned structure is required for data consistency */
    /* MR12 RULE 11.5 VIOLATION: Pointer to void to a pointer to object type is required. */
    Ifx_Prv_Copy32((void*)&dpResultCopyX, (const void*)dpResultX);
    
    /* 32bit copy action of 32bit aligned structure is required for data consistency */
    /* MR12 RULE 11.5 VIOLATION: Pointer to void to a pointer to object type is required. */
    Ifx_Prv_Copy32((void*)&dpResultCopyY, (const void*)dpResultY);

    /* first fetch 2 virtual points on one X between two Y */
    TmpVal_s8[0] = Ifx_IpoCur_s8(&dpResultCopyY, &Val_array[ (dpResultCopyX.Index    * num_value)]);
    TmpVal_s8[1] = Ifx_IpoCur_s8(&dpResultCopyY, &Val_array[((dpResultCopyX.Index+1) * num_value)]);

    /* fill up auxillary search result */
    TmpSRes_st.Ratio = dpResultCopyX.Ratio;

    /* interpolate between the 2 virtual points and return result */
    return (Ifx_IpoCur_s8(&TmpSRes_st, &TmpVal_s8[0]));
}

/**
 **********************************************************************************************************************
 * Ifx_IpoMap_u16
 *
 * \brief Interpolation of an uint16 map with inputs from distribution search.
 *
 * Interpolation of an uint16 map with input
 * from previous search of index and ratio of two given distributions.
 * The searchresult is not modified by this function.
 *
 * Record-Layout: RB_MapGroup_U16
 *
 * Restrictions:
 *   - Only the Ifx_DPSearch_s8/U8/S16U16 functions are allowed to get a vaild searchresult
 *     which is passed to this function.
 *   - Null is not allowed for number of samples num_value. Behaviour is not specified.
 *
 * Dependencies:
 *   - Calls function Ifx_IpoCur_u16
 *
 * \param       const Ifx_DPResultU16_Type* const dpResultX     Pointer to searchresult in x distribution
 * \param       const Ifx_DPResultU16_Type* const dpResultY     Pointer to Searchresult in y distribution
 * \param       uint16                            num_value     Number of y samples
 * \param       const uint16*                     Val_array     Pointer to values of map
 * \return      uint16                                          Interpolated value
 **********************************************************************************************************************
 */
LOCAL_INLINE uint16 Ifx_Prv_IpoMap_u16_Inl(const Ifx_DPResultU16_Type* const dpResultX, 
                                           const Ifx_DPResultU16_Type* const dpResultY, uint16 num_value, 
                                           const uint16* Val_array)
{
    Ifx_DPResultU16_Type dpResultCopyX;
    Ifx_DPResultU16_Type dpResultCopyY;
    
    uint16 TmpVal_u16[2];
    Ifx_DPResultU16_Type TmpSRes_st = { 0,0 };

    /* 32bit copy action of 32bit aligned structure is required for data consistency */
    /* MR12 RULE 11.5 VIOLATION: Pointer to void to a pointer to object type is required. */
    Ifx_Prv_Copy32((void*)&dpResultCopyX, (const void*)dpResultX);
    
    /* 32bit copy action of 32bit aligned structure is required for data consistency */
    /* MR12 RULE 11.5 VIOLATION: Pointer to void to a pointer to object type is required. */
    Ifx_Prv_Copy32((void*)&dpResultCopyY, (const void*)dpResultY);
    
    /* first fetch 2 virtual points on one X between two Y */
    TmpVal_u16[0] = Ifx_IpoCur_u16(&dpResultCopyY, &Val_array[ (dpResultCopyX.Index    * num_value)]);
    TmpVal_u16[1] = Ifx_IpoCur_u16(&dpResultCopyY, &Val_array[((dpResultCopyX.Index+1) * num_value)]);

    /* fill up auxillary search result */
    TmpSRes_st.Ratio = dpResultCopyX.Ratio;

    /* interpolate between the 2 virtual points and return result */
    return (Ifx_IpoCur_u16(&TmpSRes_st, &TmpVal_u16[0]));
}

/**
 **********************************************************************************************************************
 * Ifx_IpoMap_u8
 *
 * \brief Interpolation of an uint8 map with inputs from distribution search.
 *
 * Interpolation of an uint8 map with input
 * from previous search of index and ratio of two given distributions.
 * The searchresult is not modified by this function.
 *
 * Record-Layout: RB_MapGroup_U8
 *
 * Restrictions:
 *   - Only the Ifx_DPSearch_s8/U8/S16U16 functions are allowed to get a vaild searchresult
 *     which is passed to this function.
 *   - Null is not allowed for number of samples num_value. Behaviour is not specified.
 *
 * Dependencies:
 *   - Calls function Ifx_IpoCur_u8
 *
 * Resources:
 *   -
 *
 * \param       const Ifx_DPResultU16_Type* const dpResultX     Pointer to searchresult in x distribution
 * \param       const Ifx_DPResultU16_Type* const dpResultY     Pointer to Searchresult in y distribution
 * \param       uint16                            num_value     Number of y samples
 * \param       const uint8*                      Val_array     Pointer to values of map
 * \return      uint8                                           Interpolated value
 **********************************************************************************************************************
 */
LOCAL_INLINE uint8 Ifx_Prv_IpoMap_u8_Inl(const Ifx_DPResultU16_Type* const dpResultX, 
                                         const Ifx_DPResultU16_Type* const dpResultY, uint16 num_value, 
                                         const uint8* Val_array)
{
    Ifx_DPResultU16_Type dpResultCopyX;
    Ifx_DPResultU16_Type dpResultCopyY;
    
    uint8 TmpVal_u8[2];
    Ifx_DPResultU16_Type TmpSRes_st = { 0,0 };

    /* 32bit copy action of 32bit aligned structure is required for data consistency */
    /* MR12 RULE 11.5 VIOLATION: Pointer to void to a pointer to object type is required. */
    Ifx_Prv_Copy32((void*)&dpResultCopyX, (const void*)dpResultX);
    
    /* 32bit copy action of 32bit aligned structure is required for data consistency */
    /* MR12 RULE 11.5 VIOLATION: Pointer to void to a pointer to object type is required. */
    Ifx_Prv_Copy32((void*)&dpResultCopyY, (const void*)dpResultY);
    
    
    /* first fetch 2 virtual points on one X between two Y */
    TmpVal_u8[0] = Ifx_IpoCur_u8(&dpResultCopyY, &Val_array[ (dpResultCopyX.Index    * num_value)]);
    TmpVal_u8[1] = Ifx_IpoCur_u8(&dpResultCopyY, &Val_array[((dpResultCopyX.Index+1) * num_value)]);

    /* fill up auxillary search result */
    TmpSRes_st.Ratio = dpResultCopyX.Ratio;

    /* interpolate between the 2 virtual points and return result */
    return (Ifx_IpoCur_u8(&TmpSRes_st, &TmpVal_u8[0]));
}

/**
 **********************************************************************************************************************
 * Ifx_LkUpBaseMap_s16
 *
 * \brief Lookup of an sint16 map with input from distribution search.
 *
 * Lookup of an sint16 two dimensional array with input from previous search of index 
 *
 * The searchresult is not modified by this function.
 *
 * Record-Layout: RB_MapGroup_S16
 *
 * Restrictions:
 *   - Only the Ifx_DPSearch_s8/U8/S16/U16 functions are allowed to get a vaild searchresult
 *     which is passed to this function.
 *   - Null is not allowed for number of samples num_value. Behaviour is not specified.
 *
 * \param       const Ifx_DPResultU16_Type* const dpResultX     Pointer to searchresult in x distribution
 * \param       const Ifx_DPResultU16_Type* const dpResultY     Pointer to Searchresult in y distribution
 * \param       uint16                            num_value     Number of y entries
 * \param       const sint16*                     Val_array     Pointer to values of map
 * \return      sint16                                          Looked-up value
 **********************************************************************************************************************
 */
LOCAL_INLINE sint16 Ifx_Prv_LkUpBaseMap_s16_Inl(const Ifx_DPResultU16_Type* const dpResultX, 
                                                const Ifx_DPResultU16_Type* const dpResultY, uint16 num_value, 
                                                const sint16* Val_array)
{
    uint16_least TmpIndex;

    TmpIndex = Ifx_Prv_LkUpBaseMapCalcIndex_Inl(dpResultX, dpResultY, num_value);

    return (Val_array[TmpIndex]);
}

/**
 **********************************************************************************************************************
 * Ifx_LkUpBaseMap_s8
 *
 * \brief Lookup of an sint8 map with input from distribution search.
 *
 * Lookup of an sint8 two dimensional array with input from previous search of index 
 *
 * The searchresult is not modified by this function.
 *
 * Record-Layout: RB_MapGroup_S8
 *
 * Restrictions:
 *   - Only the Ifx_DPSearch_s8/U8/S16/U16 functions are allowed to get a vaild searchresult
 *     which is passed to this function.
 *   - Null is not allowed for number of samples num_value. Behaviour is not specified.
 *
 * \param       const Ifx_DPResultU16_Type* const dpResultX     Pointer to searchresult in x distribution
 * \param       const Ifx_DPResultU16_Type* const dpResultY     Pointer to Searchresult in y distribution
 * \param       uint16                            num_value     Number of y entries
 * \param       const sint8*                      Val_array     Pointer to values of map
 * \return      sint8                                           Looked-up value
 **********************************************************************************************************************
 */
LOCAL_INLINE sint8 Ifx_Prv_LkUpBaseMap_s8_Inl(const Ifx_DPResultU16_Type* const dpResultX, 
                                              const Ifx_DPResultU16_Type* const dpResultY, uint16 num_value, 
                                              const sint8* Val_array)
{
    uint16_least TmpIndex;

    TmpIndex = Ifx_Prv_LkUpBaseMapCalcIndex_Inl(dpResultX, dpResultY, num_value);

    return (Val_array[TmpIndex]);

}

/**
 **********************************************************************************************************************
 * Ifx_LkUpBaseMap_u16
 *
 * \brief Lookup of an uint16 map with input from distribution search.
 *
 * Lookup of an uint16 two dimensional array with input from previous search of index 
 *
 * The searchresult is not modified by this function.
 *
 * Record-Layout: RB_MapGroup_U16
 *
 * Restrictions:
 *   - Only the Ifx_DPSearch_s8/U8/S16/U16 functions are allowed to get a vaild searchresult
 *     which is passed to this function.
 *   - Null is not allowed for number of samples num_value. Behaviour is not specified.
 *
 * \param       const Ifx_DPResultU16_Type* const dpResultX     Pointer to searchresult in x distribution
 * \param       const Ifx_DPResultU16_Type* const dpResultY     Pointer to Searchresult in y distribution
 * \param       uint16                            num_value     Number of y entries
 * \param       const uint16*                     Val_array     Pointer to values of map
 * \return      uint16                                          Looked-up value
 **********************************************************************************************************************
 */
LOCAL_INLINE uint16 Ifx_Prv_LkUpBaseMap_u16_Inl(const Ifx_DPResultU16_Type* const dpResultX, 
                                                const Ifx_DPResultU16_Type* const dpResultY, uint16 num_value, 
                                                const uint16* Val_array)
{
    uint16_least TmpIndex;

    TmpIndex = Ifx_Prv_LkUpBaseMapCalcIndex_Inl(dpResultX, dpResultY, num_value);

    return (Val_array[TmpIndex]);

}

/**
 **********************************************************************************************************************
 * Ifx_LkUpBaseMap_u8
 *
 * \brief Lookup of an uint8 map with input from distribution search.
 *
 * Lookup of an uint8 two dimensional array with input from previous search of index 
 *
 * The searchresult is not modified by this function.
 *
 * Record-Layout: RB_MapGroup_U8
 *
 * Restrictions:
 *   - Only the Ifx_DPSearch_s8/U8/S16/U16 functions are allowed to get a vaild searchresult
 *     which is passed to this function.
 *   - Null is not allowed for number of samples num_value. Behaviour is not specified.
 *
 * \param       const Ifx_DPResultU16_Type* const dpResultX     Pointer to searchresult in x distribution
 * \param       const Ifx_DPResultU16_Type* const dpResultY     Pointer to Searchresult in y distribution
 * \param       uint16                            num_value     Number of y entries
 * \param       const uint8*                      Val_array     Pointer to values of map
 * \return      uint8                                           Looked-up value
 **********************************************************************************************************************
 */
LOCAL_INLINE uint8 Ifx_Prv_LkUpBaseMap_u8_Inl(const Ifx_DPResultU16_Type* const dpResultX, 
                                              const Ifx_DPResultU16_Type* const dpResultY, uint16 num_value, 
                                              const uint8* Val_array)
{
    uint16_least TmpIndex;

    TmpIndex = Ifx_Prv_LkUpBaseMapCalcIndex_Inl(dpResultX, dpResultY, num_value);

    return (Val_array[TmpIndex]);

}

/**
 **********************************************************************************************************************
 * Ifx_LkUpCur_s16
 *
 * \brief Lookup of an sint16 array with input from distribution search.
 *
 * Lookup of an sint16 curve with input from previous search.
 * The search result contains index and ratio in a given distribution.
 * The searchresult is not modified by this function.
 * The searchresult can be used multiple for a groups of curves.
 *
 * Record-Layout: RlyCurve_S16
 *
 * Restrictions:
 *   - Only the Ifx_DPSearch_s8/U8/S16U16 functions are allowed to get a vaild searchresult
 *     which is passed to this function.
 *
 * Dependencies:
 *   - Uses structure Ifx_DPResultU16_Type
 *
 * \param   const Ifx_DPResultU16_Type* const dpResult      Pointer to searchresult in x distribution
 * \param   const sint16 *                    Val_array     Pointer to values of curve
 * \return  sint16                                          Result of lookup
 **********************************************************************************************************************
 */
LOCAL_INLINE sint16 Ifx_Prv_LkUpCur_s16_Inl(const Ifx_DPResultU16_Type* const dpResult, const sint16* Val_array)
{
    return Val_array[dpResult->Index];
}

/**
 **********************************************************************************************************************
 * Ifx_LkUpCur_s8
 *
 * \brief Lookup of an sint8 array with input from distribution search.
 *
 * Lookup of an sint8 curve with input from previous search.
 * The search result contains index and ratio in a given distribution.
 * The searchresult is not modified by this function.        
 * The searchresult can be used multiple for a groups of curves.
 *
 * Record-Layout: RlyCurve_S8
 *
 * Restrictions:
 *   - Only the Ifx_DPSearch_s8/U8/S16U16 functions are allowed to get a vaild searchresult
 *     which is passed to this function.
 *
 * Dependencies:
 *   - Uses structure Ifx_DPResultU16_Type
 *
 * \param   const Ifx_DPResultU16_Type* const dpResult      Pointer to searchresult in x distribution
 * \param   const sint8 *                     Val_array     Pointer to values of curve
 * \return  sint8                                           Result of lookup
 **********************************************************************************************************************
 */
LOCAL_INLINE sint8 Ifx_Prv_LkUpCur_s8_Inl(const Ifx_DPResultU16_Type* const dpResult, const sint8* Val_array)
{
    return Val_array[dpResult->Index];
}

/**
 **********************************************************************************************************************
 * Ifx_LkUpCur_u16
 *
 * \brief Lookup of an uint16 curve with input from distribution search.
 *
 * Lookup of an uint16 curve with input from previous search.
 * The search result contains index and ratio in a given distribution.
 * The searchresult is not modified by this function.
 * The searchresult can be used multiple for a groups of curves.
 *
 * Record-Layout: RlyCurve_U16
 *
 * Restrictions:
 *   - Only the Ifx_DPSearch_s8/U8/S16U16 functions are allowed to get a vaild searchresult
 *     which is passed to this function.
 *
 * Dependencies:
 *   - Uses structure Ifx_DPResultU16_Type
 *
 * \param   const Ifx_DPResultU16_Type* const dpResult      Pointer to searchresult in x distribution
 * \param   const uint16 *                    Val_array     Pointer to values of curve
 * \return  uint16                                          Result of lookup
 **********************************************************************************************************************
 */
LOCAL_INLINE uint16 Ifx_Prv_LkUpCur_u16_Inl(const Ifx_DPResultU16_Type* const dpResult, const uint16* Val_array)
{
    return Val_array[dpResult->Index];
}

/**
 **********************************************************************************************************************
 * Ifx_LkUpCur_u8
 *
 * \brief Lookup of an uint8 array with input from distribution search.
 *
 * Lookup of an uint8 curve with input from previous search.
 * The search result contains index and ratio in a given distribution.
 * The searchresult is not modified by this function.
 * The searchresult can be used multiple for a groups of curves.
 *
 * Record-Layout: RlyCurve_U8
 *
 * Restrictions:
 *   - Only the Ifx_DPSearch_s8/U8/S16U16 functions are allowed to get a vaild searchresult
 *     which is passed to this function.
 *
 * Dependencies:
 *   - Uses structure Ifx_DPResultU16_Type
 *
 * \param   const Ifx_DPResultU16_Type* const dpResult      Pointer to searchresult in x distribution
 * \param   const uint8 *                     Val_array     Pointer to values of curve
 * \return  uint8                                           Result of lookup
 **********************************************************************************************************************
 */
LOCAL_INLINE uint8 Ifx_Prv_LkUpCur_u8_Inl(const Ifx_DPResultU16_Type* const dpResult, const uint8* Val_array)
{
    return Val_array[dpResult->Index];
}


/**
 **********************************************************************************************************************
 * Ifx_LkUpMap_s16
 *
 * \brief Lookup of an sint16 map with input from distribution search.
 *
 * Lookup of an sint16 two dimensional array with input
 * from previous search of index and ratio of two given distributions.
 *
 * Example:
 *  y
 *  |  C  D
 *  |
 *  |  A  B
 *  --------> x
 *
 *  Return value of Map where the inputs are nearest at:
 *  If x-ratio <  0,5 and y-ratio <  0,5 then return A.
 *  If x-ratio >= 0,5 and y-ratio <  0,5 then return B.
 *  If x-ratio <  0,5 and y-ratio >= 0,5 then return C.
 *  If x-ratio >= 0,5 and y-ratio >= 0,5 then return D.
 *
 * The searchresult is not modified by this function.
 *
 * Record-Layout: RB_MapGroup_S16
 *
 * Restrictions:
 *   - Only the Ifx_DPSearch_s8/U8/S16/U16 functions are allowed to get a vaild searchresult
 *     which is passed to this function.
 *   - Null is not allowed for number of samples num_value. Behaviour is not specified.
 *
 * \param       const Ifx_DPResultU16_Type* const dpResultX     Pointer to searchresult in x distribution
 * \param       const Ifx_DPResultU16_Type* const dpResultY     Pointer to Searchresult in y distribution
 * \param       uint16                            num_value     Number of y entries
 * \param       const sint16*                     Val_array     Pointer to values of map
 * \return      sint16                                          Looked-up value
 **********************************************************************************************************************
 */
LOCAL_INLINE sint16 Ifx_Prv_LkUpMap_s16_Inl(const Ifx_DPResultU16_Type* const dpResultX,
                                            const Ifx_DPResultU16_Type* const dpResultY,
                                            uint16 num_value, const sint16* Val_array)
{
    uint16_least TmpIndex;

    Ifx_DPResultU16_Type dpResultCopyX;
    Ifx_DPResultU16_Type dpResultCopyY;
    
    /* 32bit copy action of 32bit aligned structure is required for data consistency */
    /* MR12 RULE 11.5 VIOLATION: Pointer to void to a pointer to object type is required. */
    Ifx_Prv_Copy32((void*)&dpResultCopyX, (const void*)dpResultX);
    
    /* 32bit copy action of 32bit aligned structure is required for data consistency */
    /* MR12 RULE 11.5 VIOLATION: Pointer to void to a pointer to object type is required. */
    Ifx_Prv_Copy32((void*)&dpResultCopyY, (const void*)dpResultY);

    TmpIndex = Ifx_Prv_LkUpMapCalcIndex_Inl(&dpResultCopyX, &dpResultCopyY, num_value);

    return (Val_array[TmpIndex]);
}


/**
 **********************************************************************************************************************
 * Ifx_LkUpMap_s8
 *
 * \brief Lookup of an sint8 map with input from distribution search.
 *
 * Lookup of an sint8 two dimensional array with input
 * from previous search of index and ratio of two given distributions.
 *
 * Example:
 *  y
 *  |  C  D
 *  |
 *  |  A  B
 *  --------> x
 *
 *  Return value of Map where the inputs are nearest at:
 *  If x-ratio <  0,5 and y-ratio <  0,5 then return A.
 *  If x-ratio >= 0,5 and y-ratio <  0,5 then return B.
 *  If x-ratio <  0,5 and y-ratio >= 0,5 then return C.
 *  If x-ratio >= 0,5 and y-ratio >= 0,5 then return D.
 *
 * The searchresult is not modified by this function.
 *
 * Record-Layout: RB_MapGroup_S8
 *
 * Restrictions:
 *   - Only the Ifx_DPSearch_s8/U8/S16/U16 functions are allowed to get a vaild searchresult
 *     which is passed to this function.
 *   - Null is not allowed for number of samples num_value. Behaviour is not specified.
 *
 * \param       const Ifx_DPResultU16_Type* const dpResultX     Pointer to searchresult in x distribution
 * \param       const Ifx_DPResultU16_Type* const dpResultY     Pointer to Searchresult in y distribution
 * \param       uint16                            num_value     Number of y entries
 * \param       const sint8*                      Val_array     Pointer to values of map
 * \return      sint8                                           Looked-up value
 **********************************************************************************************************************
 */
LOCAL_INLINE sint8 Ifx_Prv_LkUpMap_s8_Inl(const Ifx_DPResultU16_Type* const dpResultX,
                                          const Ifx_DPResultU16_Type* const dpResultY,
                                          uint16 num_value, const sint8* Val_array)
{
    uint16_least TmpIndex;

    Ifx_DPResultU16_Type dpResultCopyX;
    Ifx_DPResultU16_Type dpResultCopyY;
    
    /* 32bit copy action of 32bit aligned structure is required for data consistency */
    /* MR12 RULE 11.5 VIOLATION: Pointer to void to a pointer to object type is required. */
    Ifx_Prv_Copy32((void*)&dpResultCopyX, (const void*)dpResultX);
    
    /* 32bit copy action of 32bit aligned structure is required for data consistency */
    /* MR12 RULE 11.5 VIOLATION: Pointer to void to a pointer to object type is required. */
    Ifx_Prv_Copy32((void*)&dpResultCopyY, (const void*)dpResultY);

    TmpIndex = Ifx_Prv_LkUpMapCalcIndex_Inl(&dpResultCopyX, &dpResultCopyY, num_value);

    return (Val_array[TmpIndex]);
}


/**
 **********************************************************************************************************************
 * Ifx_LkUpMap_u16
 *
 * \brief Lookup of an uint16 map with input from distribution search.
 *
 * Lookup of an uint16 two dimensional array with input
 * from previous search of index and ratio of two given distributions.
 *
 * Example:
 *  y
 *  |  C  D
 *  |
 *  |  A  B
 *  --------> x
 *
 *  Return value of Map where the inputs are nearest at:
 *  If x-ratio <  0,5 and y-ratio <  0,5 then return A.
 *  If x-ratio >= 0,5 and y-ratio <  0,5 then return B.
 *  If x-ratio <  0,5 and y-ratio >= 0,5 then return C.
 *  If x-ratio >= 0,5 and y-ratio >= 0,5 then return D.
 *
 * The searchresult is not modified by this function.
 *
 * Record-Layout: RB_MapGroup_U16
 *
 * Restrictions:
 *   - Only the Ifx_DPSearch_s8/U8/S16/U16 functions are allowed to get a vaild searchresult
 *     which is passed to this function.
 *   - Null is not allowed for number of samples num_value. Behaviour is not specified.
 *
 * \param       const Ifx_DPResultU16_Type* const dpResultX     Pointer to searchresult in x distribution
 * \param       const Ifx_DPResultU16_Type* const dpResultY     Pointer to Searchresult in y distribution
 * \param       uint16                            num_value     Number of y entries
 * \param       const uint16*                     Val_array     Pointer to values of map
 * \return      uint16                                          Looked-up value
 **********************************************************************************************************************
 */
LOCAL_INLINE uint16 Ifx_Prv_LkUpMap_u16_Inl(const Ifx_DPResultU16_Type* const dpResultX,
                                            const Ifx_DPResultU16_Type* const dpResultY,
                                            uint16 num_value, const uint16* Val_array)
{
    uint16_least TmpIndex;
    
    Ifx_DPResultU16_Type dpResultCopyX;
    Ifx_DPResultU16_Type dpResultCopyY;
    
    /* 32bit copy action of 32bit aligned structure is required for data consistency */
    /* MR12 RULE 11.5 VIOLATION: Pointer to void to a pointer to object type is required. */
    Ifx_Prv_Copy32((void*)&dpResultCopyX, (const void*)dpResultX);
    
    /* 32bit copy action of 32bit aligned structure is required for data consistency */
    /* MR12 RULE 11.5 VIOLATION: Pointer to void to a pointer to object type is required. */
    Ifx_Prv_Copy32((void*)&dpResultCopyY, (const void*)dpResultY);

    TmpIndex = Ifx_Prv_LkUpMapCalcIndex_Inl(&dpResultCopyX, &dpResultCopyY, num_value);

    return (Val_array[TmpIndex]);
}


/**
 **********************************************************************************************************************
 * Ifx_LkUpMap_u8
 *
 * \brief Lookup of an uint8 map with input from distribution search.
 *
 * Lookup of an uint8 two dimensional array with input
 * from previous search of index and ratio of two given distributions.
 *
 * Example:
 *  y
 *  |  C  D
 *  |
 *  |  A  B
 *  --------> x
 *
 *  Return value of Map where the inputs are nearest at:
 *  If x-ratio <  0,5 and y-ratio <  0,5 then return A.
 *  If x-ratio >= 0,5 and y-ratio <  0,5 then return B.
 *  If x-ratio <  0,5 and y-ratio >= 0,5 then return C.
 *  If x-ratio >= 0,5 and y-ratio >= 0,5 then return D.
 *
 * The searchresult is not modified by this function.
 *
 * Record-Layout: RB_MapGroup_U8
 *
 * Restrictions:
 *   - Only the Ifx_DPSearch_s8/U8/S16/U16 functions are allowed to get a vaild searchresult
 *     which is passed to this function.
 *   - Null is not allowed for number of samples num_value. Behaviour is not specified.
 *
 * \param       const Ifx_DPResultU16_Type* const dpResultX     Pointer to searchresult in x distribution
 * \param       const Ifx_DPResultU16_Type* const dpResultY     Pointer to Searchresult in y distribution
 * \param       uint16                            num_value     Number of y entries
 * \param       const uint8*                      Val_array     Pointer to values of map
 * \return      uint8                                           Looked-up value
 **********************************************************************************************************************
 */
LOCAL_INLINE uint8 Ifx_Prv_LkUpMap_u8_Inl(const Ifx_DPResultU16_Type* const dpResultX,
                                          const Ifx_DPResultU16_Type* const dpResultY,
                                          uint16 num_value, const uint8* Val_array)
{
    uint16_least TmpIndex;

    Ifx_DPResultU16_Type dpResultCopyX;
    Ifx_DPResultU16_Type dpResultCopyY;
    
    /* 32bit copy action of 32bit aligned structure is required for data consistency */
    /* MR12 RULE 11.5 VIOLATION: Pointer to void to a pointer to object type is required. */
    Ifx_Prv_Copy32((void*)&dpResultCopyX, (const void*)dpResultX);
    
    /* 32bit copy action of 32bit aligned structure is required for data consistency */
    /* MR12 RULE 11.5 VIOLATION: Pointer to void to a pointer to object type is required. */
    Ifx_Prv_Copy32((void*)&dpResultCopyY, (const void*)dpResultY);

    TmpIndex = Ifx_Prv_LkUpMapCalcIndex_Inl(&dpResultCopyX, &dpResultCopyY, num_value);

    return (Val_array[TmpIndex]);
}

/*********************************************************************************************************************/

/* Auxilary function to calc interpolation ratio */
LOCAL_INLINE sint32 Ifx_Prv_IpoCalc_S32_Inl(sint32 V0_s32, sint32 V1_s32, sint32 Ratio_s32)
{
    /* MISRA RULE 37 VIOLATION: right shift by N on signed is always deterministic for 32-N Bit context results */
    /* MR12 RULE 10.1 VIOLATION: The result of the expression will not go negative */
    return (V0_s32 + (((V1_s32 - V0_s32) * ((V0_s32 < V1_s32) ? (++Ratio_s32) : (Ratio_s32))) >> 16u));
}

/*********************************************************************************************************************/

/* Auxilary function to calc index for lookup maps */
LOCAL_INLINE uint16_least Ifx_Prv_LkUpMapCalcIndex_Inl(const Ifx_DPResultU16_Type* const dpResultX,
                                                       const Ifx_DPResultU16_Type* const dpResultY,
                                                       uint16 num_value)
{
    uint16_least  TmpRatioX;
    uint16_least  TmpRatioY;
    uint16_least  TmpIndex;

    /* pre-calc index */
    TmpIndex = (dpResultX->Index * num_value) + dpResultY->Index;

    /* extract ratio <> 0,5 */
    TmpRatioX = dpResultX->Ratio >> 15u;
    TmpRatioY = dpResultY->Ratio >> 15u;

    /* calc index */
    TmpIndex += (TmpRatioY > 0u) ? ((TmpRatioX > 0u) ? (num_value + 1u) : (1u)) : ((TmpRatioX > 0u) ? (num_value) : (0u));

    return TmpIndex;
}

/*********************************************************************************************************************/

/* Auxilary function to calc index for base lookup maps */
LOCAL_INLINE uint16_least Ifx_Prv_LkUpBaseMapCalcIndex_Inl(const Ifx_DPResultU16_Type* const dpResultX,
                                                           const Ifx_DPResultU16_Type* const dpResultY,
                                                           uint16 num_value)
{
    return (dpResultX->Index * num_value) + dpResultY->Index;
}

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.10.0.0; 0     26.07.2015 NDI1COB
 *   Updated for MISRA 2012 warnings
 * 
 * AR40.9.1.1; 0     30.06.2015 NDI1COB
 *   To provide atomicity while accessing global structures
 * 
 * AR40.9.1.0; 0     29.04.2015 NDI1COB
 *   updated for standalone JDP asm implementation
 * 
 * AR40.9.0.0; 0     28.01.2015 MRE1COB
 *   Tricore Optimization
 *   Software version Change
 * 
 * AR40.8.1.0; 0     25.08.2014 MRE1COB
 *   BMW Phase5 optimization
 * 
 * AR40.8.0.0; 0     18.07.2014 MRE1COB
 *   BMW Phase 3 Optimization
 * 
 * AR40.7.3.0; 0     20.06.2014 MRE1COB
 *   IntLkUpFixCur_s16_s16 and
 *   IntLkUpFixICur_s16_s16
 *   added in H file
 * 
 * AR40.7.2.0; 0     28.05.2014 MRE1COB
 *   Phase2 Delivery for BMW
 * 
 * AR40.7.1.0; 0     14.05.2014 MRE1COB
 *   FirstVersion for AR40.7.1.0
 * 
 * AR40.5.0.0; 0     14.12.2012 VKA2FE
 *   Fixed Point In-terpolation Routines Library
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:Ifx_Ipo_Inl$
 **********************************************************************************************************************
</BASDKey>*/

/* IFX_IPO_INL_H */
#endif

