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
 * $Namespace_:\Comp\rba_IfxMPCCommon$
 * $Class_____:H$
 * $Name______:rba_IfxMPCCommon_Ipo_Inl$
 * $Variant___:AR40.10.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/


#ifndef RBA_IFXMPCCOMMON_IPO_INL_H
#define RBA_IFXMPCCOMMON_IPO_INL_H
/*
 **********************************************************************************************************************
 *
 * List of services
*
 * rba_IfxMPCCommon_Prv_IntIpoCur_s16_s16_Inl
* rba_IfxMPCCommon_Prv_IntIpoCur_s16_s8_Inl
* rba_IfxMPCCommon_Prv_IntIpoCur_s16_u16_Inl
* rba_IfxMPCCommon_Prv_IntIpoCur_s16_u8_Inl
* rba_IfxMPCCommon_Prv_IntIpoCur_s8_s16_Inl
* rba_IfxMPCCommon_Prv_IntIpoCur_s8_s8_Inl
* rba_IfxMPCCommon_Prv_IntIpoCur_s8_u16_Inl
* rba_IfxMPCCommon_Prv_IntIpoCur_s8_u8_Inl
* rba_IfxMPCCommon_Prv_IntIpoCur_u16_s16_Inl
* rba_IfxMPCCommon_Prv_IntIpoCur_u16_s8_Inl
* rba_IfxMPCCommon_Prv_IntIpoCur_u16_u16_Inl
* rba_IfxMPCCommon_Prv_IntIpoCur_u16_u8_Inl
* rba_IfxMPCCommon_Prv_IntIpoCur_u8_s16_Inl
* rba_IfxMPCCommon_Prv_IntIpoCur_u8_s8_Inl
* rba_IfxMPCCommon_Prv_IntIpoCur_u8_u16_Inl
* rba_IfxMPCCommon_Prv_IntIpoCur_u8_u8_Inl
* rba_IfxMPCCommon_Prv_IntIpoMap_s16s16_s16_Inl
* rba_IfxMPCCommon_Prv_IntIpoMap_s16s16_s8_Inl
* rba_IfxMPCCommon_Prv_IntIpoMap_s16s16_u16_Inl
* rba_IfxMPCCommon_Prv_IntIpoMap_s16s16_u8_Inl
* rba_IfxMPCCommon_Prv_IntIpoMap_s16u8_s16_Inl
* rba_IfxMPCCommon_Prv_IntIpoMap_s16u8_u16_Inl
* rba_IfxMPCCommon_Prv_IntIpoMap_s16u8_u8_Inl
* rba_IfxMPCCommon_Prv_IntIpoMap_s8s8_s8_Inl
* rba_IfxMPCCommon_Prv_IntIpoMap_s8s8_u8_Inl
* rba_IfxMPCCommon_Prv_IntIpoMap_u16s16_s16_Inl
* rba_IfxMPCCommon_Prv_IntIpoMap_u16s16_s8_Inl
* rba_IfxMPCCommon_Prv_IntIpoMap_u16s16_u16_Inl
* rba_IfxMPCCommon_Prv_IntIpoMap_u16s16_u8_Inl
* rba_IfxMPCCommon_Prv_IntIpoMap_u16u16_s16_Inl
* rba_IfxMPCCommon_Prv_IntIpoMap_u16u16_s8_Inl
* rba_IfxMPCCommon_Prv_IntIpoMap_u16u16_u16_Inl
* rba_IfxMPCCommon_Prv_IntIpoMap_u16u16_u8_Inl
* rba_IfxMPCCommon_Prv_IntIpoMap_u16u8_s16_Inl
* rba_IfxMPCCommon_Prv_IntIpoMap_u16u8_u8_Inl
* rba_IfxMPCCommon_Prv_IntIpoMap_u8s8_s8_Inl
* rba_IfxMPCCommon_Prv_IntIpoMap_u8s8_u8_Inl
* rba_IfxMPCCommon_Prv_IntIpoMap_u8u8_s8_Inl
* rba_IfxMPCCommon_Prv_IntIpoMap_u8u8_u8_Inl
* rba_IfxMPCCommon_Prv_IntLkUpCur_s16_s16_Inl
* rba_IfxMPCCommon_Prv_IntLkUpCur_s16_s8_Inl
* rba_IfxMPCCommon_Prv_IntLkUpCur_s16_u16_Inl
* rba_IfxMPCCommon_Prv_IntLkUpCur_s16_u8_Inl
* rba_IfxMPCCommon_Prv_IntLkUpCur_s8_s16_Inl
* rba_IfxMPCCommon_Prv_IntLkUpCur_s8_s8_Inl
* rba_IfxMPCCommon_Prv_IntLkUpCur_s8_u16_Inl
* rba_IfxMPCCommon_Prv_IntLkUpCur_s8_u8_Inl
* rba_IfxMPCCommon_Prv_IntLkUpCur_u16_s16_Inl
* rba_IfxMPCCommon_Prv_IntLkUpCur_u16_s8_Inl
* rba_IfxMPCCommon_Prv_IntLkUpCur_u16_u16_Inl
* rba_IfxMPCCommon_Prv_IntLkUpCur_u16_u8_Inl
* rba_IfxMPCCommon_Prv_IntLkUpCur_u8_s16_Inl
* rba_IfxMPCCommon_Prv_IntLkUpCur_u8_s8_Inl
* rba_IfxMPCCommon_Prv_IntLkUpCur_u8_u16_Inl
* rba_IfxMPCCommon_Prv_IntLkUpCur_u8_u8_Inl
* rba_IfxMPCCommon_Prv_IntLkUpFixCur_s16_s16_Inl
* rba_IfxMPCCommon_Prv_IntLkUpFixCur_u16_u16_Inl
* rba_IfxMPCCommon_Prv_IntLkUpFixICur_s16_s16_Inl
* rba_IfxMPCCommon_Prv_IntLkUpFixICur_u16_u16_Inl
* rba_IfxMPCCommon_Prv_IpoCur_s16_Inl
* rba_IfxMPCCommon_Prv_IpoCur_s8_Inl
* rba_IfxMPCCommon_Prv_IpoCur_u16_Inl
* rba_IfxMPCCommon_Prv_IpoCur_u8_Inl
* rba_IfxMPCCommon_Prv_IpoMap_s16_Inl
* rba_IfxMPCCommon_Prv_IpoMap_s8_Inl
* rba_IfxMPCCommon_Prv_IpoMap_u16_Inl
* rba_IfxMPCCommon_Prv_IpoMap_u8_Inl
*
 **********************************************************************************************************************
 */

/*
 **********************************************************************************************************************
 * Prototypes
**********************************************************************************************************************
 */

LOCAL_INLINE sint16 rba_IfxMPCCommon_Prv_IntIpoCur_s16_s16_Inl(sint16 Xin, sint16 N, const sint16* X_array,
                                                               const sint16* Val_array);
LOCAL_INLINE sint8 rba_IfxMPCCommon_Prv_IntIpoCur_s16_s8_Inl(sint16 Xin, sint16 N, const sint16* X_array, 
                                                             const sint8* Val_array);
LOCAL_INLINE uint16 rba_IfxMPCCommon_Prv_IntIpoCur_s16_u16_Inl(sint16 Xin, sint16 N, const sint16* X_array, 
                                                               const uint16* Val_array);
LOCAL_INLINE uint8 rba_IfxMPCCommon_Prv_IntIpoCur_s16_u8_Inl(sint16 Xin, sint16 N, const sint16* X_array, 
                                                             const uint8* Val_array);
LOCAL_INLINE sint16 rba_IfxMPCCommon_Prv_IntIpoCur_s8_s16_Inl(sint8 Xin, sint8 N, const sint8* X_array, 
                                                              const sint16* Val_array);
LOCAL_INLINE sint8 rba_IfxMPCCommon_Prv_IntIpoCur_s8_s8_Inl(sint8 Xin, sint8 N, const sint8* X_array, 
                                                            const sint8* Val_array);
LOCAL_INLINE uint16 rba_IfxMPCCommon_Prv_IntIpoCur_s8_u16_Inl(sint8 Xin, sint8 N, const sint8* X_array, 
                                                              const uint16* Val_array);
LOCAL_INLINE uint8 rba_IfxMPCCommon_Prv_IntIpoCur_s8_u8_Inl(sint8 Xin, sint8 N, const sint8* X_array, 
                                                            const uint8* Val_array);
LOCAL_INLINE sint16 rba_IfxMPCCommon_Prv_IntIpoCur_u16_s16_Inl(uint16 Xin, uint16 N, const uint16* X_array, 
                                                               const sint16* Val_array);
LOCAL_INLINE sint8 rba_IfxMPCCommon_Prv_IntIpoCur_u16_s8_Inl(uint16 Xin, uint16 N, const uint16* X_array, 
                                                             const sint8* Val_array);
LOCAL_INLINE uint16 rba_IfxMPCCommon_Prv_IntIpoCur_u16_u16_Inl(uint16 Xin, uint16 N, const uint16* X_array, 
                                                               const uint16* Val_array);
LOCAL_INLINE uint8 rba_IfxMPCCommon_Prv_IntIpoCur_u16_u8_Inl(uint16 Xin, uint16 N, const uint16* X_array, 
                                                             const uint8* Val_array);
LOCAL_INLINE sint16 rba_IfxMPCCommon_Prv_IntIpoCur_u8_s16_Inl(uint8 Xin, uint8 N, const uint8* X_array, 
                                                              const sint16* Val_array);
LOCAL_INLINE sint8 rba_IfxMPCCommon_Prv_IntIpoCur_u8_s8_Inl(uint8 Xin, uint8 N, const uint8* X_array, 
                                                            const sint8* Val_array);
LOCAL_INLINE uint16 rba_IfxMPCCommon_Prv_IntIpoCur_u8_u16_Inl(uint8 Xin, uint8 N, const uint8* X_array, 
                                                              const uint16* Val_array);
LOCAL_INLINE uint8 rba_IfxMPCCommon_Prv_IntIpoCur_u8_u8_Inl(uint8 Xin, uint8 N, const uint8* X_array, 
                                                            const uint8* Val_array);
LOCAL_INLINE sint16 rba_IfxMPCCommon_Prv_IntIpoMap_s16s16_s16_Inl(sint16 Xin, sint16 Yin, sint16 Nx, sint16 Ny, 
                                                                  const sint16* X_array, const sint16* Y_array, 
                                                                  const sint16* Val_array);
LOCAL_INLINE sint8 rba_IfxMPCCommon_Prv_IntIpoMap_s16s16_s8_Inl(sint16 Xin, sint16 Yin, sint16 Nx, sint16 Ny, 
                                                                const sint16* X_array, const sint16* Y_array, 
                                                                const sint8* Val_array);
LOCAL_INLINE uint16 rba_IfxMPCCommon_Prv_IntIpoMap_s16s16_u16_Inl(sint16 Xin, sint16 Yin, sint16 Nx, sint16 Ny, 
                                                                  const sint16* X_array, const sint16* Y_array, 
                                                                  const uint16* Val_array);
LOCAL_INLINE uint8 rba_IfxMPCCommon_Prv_IntIpoMap_s16s16_u8_Inl(sint16 Xin, sint16 Yin, sint16 Nx, sint16 Ny, 
                                                                const sint16* X_array, const sint16* Y_array, 
                                                                const uint8* Val_array);
LOCAL_INLINE sint16 rba_IfxMPCCommon_Prv_IntIpoMap_s16u8_s16_Inl(sint16 Xin, uint8 Yin, sint16 Nx, sint16 Ny, 
                                                                 const sint16* X_array, const uint8* Y_array, 
                                                                 const sint16* Val_array);
LOCAL_INLINE uint16 rba_IfxMPCCommon_Prv_IntIpoMap_s16u8_u16_Inl(sint16 Xin, uint8 Yin, sint16 Nx, sint16 Ny, 
                                                                 const sint16* X_array, const uint8* Y_array, 
                                                                 const uint16* Val_array);
LOCAL_INLINE uint8 rba_IfxMPCCommon_Prv_IntIpoMap_s16u8_u8_Inl(sint16 Xin, uint8 Yin, sint16 Nx, sint16 Ny, 
                                                               const sint16* X_array, const uint8* Y_array, 
                                                               const uint8* Val_array);
LOCAL_INLINE sint8 rba_IfxMPCCommon_Prv_IntIpoMap_s8s8_s8_Inl(sint8 Xin, sint8 Yin, sint8 Nx, sint8 Ny, 
                                                              const sint8* X_array, const sint8* Y_array, 
                                                              const sint8* Val_array);
LOCAL_INLINE uint8 rba_IfxMPCCommon_Prv_IntIpoMap_s8s8_u8_Inl(sint8 Xin, sint8 Yin, sint8 Nx, sint8 Ny, 
                                                              const sint8* X_array, const sint8* Y_array, 
                                                              const uint8* Val_array);
LOCAL_INLINE sint16 rba_IfxMPCCommon_Prv_IntIpoMap_u16s16_s16_Inl(uint16 Xin, sint16 Yin, uint16 Nx, uint16 Ny, 
                                                                  const uint16* X_array, const sint16* Y_array, 
                                                                  const sint16* Val_array);
LOCAL_INLINE sint8 rba_IfxMPCCommon_Prv_IntIpoMap_u16s16_s8_Inl(uint16 Xin, sint16 Yin, uint16 Nx, uint16 Ny, 
                                                                const uint16* X_array, const sint16* Y_array, 
                                                                const sint8* Val_array);
LOCAL_INLINE uint16 rba_IfxMPCCommon_Prv_IntIpoMap_u16s16_u16_Inl(uint16 Xin, sint16 Yin, uint16 Nx, uint16 Ny, 
                                                                  const uint16* X_array, const sint16* Y_array, 
                                                                  const uint16* Val_array);
LOCAL_INLINE uint8 rba_IfxMPCCommon_Prv_IntIpoMap_u16s16_u8_Inl(uint16 Xin, sint16 Yin, uint16 Nx, uint16 Ny, 
                                                                const uint16* X_array, const sint16* Y_array, 
                                                                const uint8* Val_array);
LOCAL_INLINE sint16 rba_IfxMPCCommon_Prv_IntIpoMap_u16u16_s16_Inl(uint16 Xin, uint16 Yin, uint16 Nx, uint16 Ny, 
                                                                  const uint16* X_array, const uint16* Y_array, 
                                                                  const sint16* Val_array);
LOCAL_INLINE sint8 rba_IfxMPCCommon_Prv_IntIpoMap_u16u16_s8_Inl(uint16 Xin, uint16 Yin, uint16 Nx, uint16 Ny, 
                                                                const uint16* X_array, const uint16* Y_array, 
                                                                const sint8* Val_array);
LOCAL_INLINE uint16 rba_IfxMPCCommon_Prv_IntIpoMap_u16u16_u16_Inl(uint16 Xin, uint16 Yin, uint16 Nx, uint16 Ny, 
                                                                  const uint16* X_array, const uint16* Y_array, 
                                                                  const uint16* Val_array);
LOCAL_INLINE uint8 rba_IfxMPCCommon_Prv_IntIpoMap_u16u16_u8_Inl(uint16 Xin, uint16 Yin, uint16 Nx, uint16 Ny, 
                                                                const uint16* X_array, const uint16* Y_array, 
                                                                const uint8* Val_array);
LOCAL_INLINE sint16 rba_IfxMPCCommon_Prv_IntIpoMap_u16u8_s16_Inl(uint16 Xin, uint8 Yin, uint16 Nx, uint16 Ny, 
                                                                 const uint16* X_array, const uint8* Y_array, 
                                                                 const sint16* Val_array);
LOCAL_INLINE uint8 rba_IfxMPCCommon_Prv_IntIpoMap_u16u8_u8_Inl(uint16 Xin, uint8 Yin, uint16 Nx, uint16 Ny, 
                                                               const uint16 * X_array, const uint8* Y_array, 
                                                               const uint8* Val_array);
LOCAL_INLINE sint8 rba_IfxMPCCommon_Prv_IntIpoMap_u8s8_s8_Inl(uint8 Xin, sint8 Yin, uint8 Nx, uint8 Ny, 
                                                              const uint8* X_array, const sint8* Y_array, 
                                                              const sint8* Val_array);
LOCAL_INLINE uint8 rba_IfxMPCCommon_Prv_IntIpoMap_u8s8_u8_Inl(uint8 Xin, sint8 Yin, uint8 Nx, uint8 Ny, 
                                                              const uint8* X_array, const sint8* Y_array, 
                                                              const uint8* Val_array);
LOCAL_INLINE sint8 rba_IfxMPCCommon_Prv_IntIpoMap_u8u8_s8_Inl(uint8 Xin, uint8 Yin, uint8 Nx, uint8 Ny, 
                                                              const uint8* X_array, const uint8* Y_array, 
                                                              const sint8* Val_array);
LOCAL_INLINE uint8 rba_IfxMPCCommon_Prv_IntIpoMap_u8u8_u8_Inl(uint8 Xin, uint8 Yin, uint8 Nx, uint8 Ny, 
                                                              const uint8* X_array, const uint8* Y_array, 
                                                              const uint8* Val_array);
LOCAL_INLINE sint16 rba_IfxMPCCommon_Prv_IntLkUpCur_s16_s16_Inl(sint16 Xin, sint16 N, const sint16* X_array, 
                                                                const sint16* Val_array);
LOCAL_INLINE sint8 rba_IfxMPCCommon_Prv_IntLkUpCur_s16_s8_Inl(sint16 Xin, sint16 N, const sint16* X_array, 
                                                              const sint8* Val_array);
LOCAL_INLINE uint16 rba_IfxMPCCommon_Prv_IntLkUpCur_s16_u16_Inl(sint16 Xin, sint16 N, const sint16* X_array, 
                                                                const uint16* Val_array);
LOCAL_INLINE uint8 rba_IfxMPCCommon_Prv_IntLkUpCur_s16_u8_Inl(sint16 Xin, sint16 N, const sint16* X_array, 
                                                              const uint8* Val_array);
LOCAL_INLINE sint16 rba_IfxMPCCommon_Prv_IntLkUpCur_s8_s16_Inl(sint8 Xin, sint8 N, const sint8* X_array, 
                                                               const sint16* Val_array);
LOCAL_INLINE sint8 rba_IfxMPCCommon_Prv_IntLkUpCur_s8_s8_Inl(sint8 Xin, sint8 N, const sint8* X_array, 
                                                             const sint8* Val_array);
LOCAL_INLINE uint16 rba_IfxMPCCommon_Prv_IntLkUpCur_s8_u16_Inl(sint8 Xin, sint8 N, const sint8* X_array, 
                                                               const uint16* Val_array);
LOCAL_INLINE uint8 rba_IfxMPCCommon_Prv_IntLkUpCur_s8_u8_Inl(sint8 Xin, sint8 N, const sint8* X_array, 
                                                             const uint8* Val_array);
LOCAL_INLINE sint16 rba_IfxMPCCommon_Prv_IntLkUpCur_u16_s16_Inl(uint16 Xin, uint16 N, const uint16* X_array, 
                                                                const sint16* Val_array);
LOCAL_INLINE sint8 rba_IfxMPCCommon_Prv_IntLkUpCur_u16_s8_Inl(uint16 Xin, uint16 N, const uint16* X_array, 
                                                              const sint8* Val_array);
LOCAL_INLINE uint16 rba_IfxMPCCommon_Prv_IntLkUpCur_u16_u16_Inl(uint16 Xin, uint16 N, const uint16* X_array, 
                                                                const uint16* Val_array);
LOCAL_INLINE uint8 rba_IfxMPCCommon_Prv_IntLkUpCur_u16_u8_Inl(uint16 Xin, uint16 N, const uint16* X_array, 
                                                              const uint8* Val_array);
LOCAL_INLINE sint16 rba_IfxMPCCommon_Prv_IntLkUpCur_u8_s16_Inl(uint8 Xin, uint8 N, const uint8* X_array,    
                                                               const sint16* Val_array);
LOCAL_INLINE sint8 rba_IfxMPCCommon_Prv_IntLkUpCur_u8_s8_Inl(uint8 Xin, uint8 N, const uint8* X_array, 
                                                             const sint8* Val_array);
LOCAL_INLINE uint16 rba_IfxMPCCommon_Prv_IntLkUpCur_u8_u16_Inl(uint8 Xin, uint8 N, const uint8* X_array, 
                                                               const uint16* Val_array);
LOCAL_INLINE uint8 rba_IfxMPCCommon_Prv_IntLkUpCur_u8_u8_Inl(uint8 Xin, uint8 N, const uint8* X_array, 
                                                             const uint8* Val_array);
LOCAL_INLINE sint16 rba_IfxMPCCommon_Prv_IntLkUpFixCur_s16_s16_Inl(sint16 Xin, sint16 N, const sint16* Val_array, 
                                                                   sint16 Offset, sint16 Shift);
LOCAL_INLINE uint16 rba_IfxMPCCommon_Prv_IntLkUpFixCur_u16_u16_Inl(uint16 Xin, uint16 N, const uint16* Val_array, 
                                                                   uint16 Offset, uint16 Shift);
LOCAL_INLINE sint16 rba_IfxMPCCommon_Prv_IntLkUpFixICur_s16_s16_Inl(sint16 Xin, sint16 N, const sint16* Val_array, 
                                                                    sint16 Offset, sint16 Interval);
LOCAL_INLINE uint16 rba_IfxMPCCommon_Prv_IntLkUpFixICur_u16_u16_Inl(uint16 Xin, uint16 N, const uint16* Val_array, 
                                                                    uint16 Offset, uint16 Interval);
LOCAL_INLINE sint16 rba_IfxMPCCommon_Prv_IpoCur_s16_Inl(const Ifx_DPResultU16_Type* const dpResult, 
                                                        const sint16* Val_array);
LOCAL_INLINE sint8 rba_IfxMPCCommon_Prv_IpoCur_s8_Inl(const Ifx_DPResultU16_Type* const dpResult,   
                                                      const sint8* Val_array);
LOCAL_INLINE uint16 rba_IfxMPCCommon_Prv_IpoCur_u16_Inl(const Ifx_DPResultU16_Type* const dpResult, 
                                                        const uint16* Val_array);
LOCAL_INLINE uint8 rba_IfxMPCCommon_Prv_IpoCur_u8_Inl(const Ifx_DPResultU16_Type* const dpResult, 
                                                      const uint8* Val_array);
LOCAL_INLINE sint16 rba_IfxMPCCommon_Prv_IpoMap_s16_Inl(const Ifx_DPResultU16_Type* const dpResultX, 
                                                        const Ifx_DPResultU16_Type* const dpResultY, uint16 num_value, 
                                                        const sint16* Val_array);
LOCAL_INLINE sint8 rba_IfxMPCCommon_Prv_IpoMap_s8_Inl(const Ifx_DPResultU16_Type* const dpResultX, 
                                                      const Ifx_DPResultU16_Type* const dpResultY, uint16 num_value, 
                                                      const sint8* Val_array);
LOCAL_INLINE uint16 rba_IfxMPCCommon_Prv_IpoMap_u16_Inl(const Ifx_DPResultU16_Type* const dpResultX, 
                                                        const Ifx_DPResultU16_Type* const dpResultY, uint16 num_value, 
                                                        const uint16* Val_array);
LOCAL_INLINE uint8 rba_IfxMPCCommon_Prv_IpoMap_u8_Inl(const Ifx_DPResultU16_Type* const dpResultX, 
                                                      const Ifx_DPResultU16_Type* const dpResultY, uint16 num_value, 
                                                      const uint8* Val_array);

/*
 **********************************************************************************************************************
 * Implementations
**********************************************************************************************************************
 */
 
/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE sint16 rba_IfxMPCCommon_Prv_IntIpoCur_s16_s16_Inl(sint16 Xin, sint16 N, const sint16* X_array,
                                                               const sint16* Val_array)
{
    sint32  Result_s32;                
    uint32  X0_u32;                    
    uint32  X1_u32;                    
    
    sint32  N_s32 = (sint32) N;         /* to avoid corruption of values at the higher bits */
    sint32  X_s32 = (sint32) Xin;       /* to avoid corruption of values at the higher bits */

    asm volatile (" lha     %[X0], 0(%[X_array])               # load X_array[0]                          \n\
                    cmpw    cr0, %[X], %[X0]                   # check if Xin <= X_array[0]               \n\
                    lha     %[Result], 0(%[Val_array])         # if yes return Val_array[0]               \n\
                    ble     L6F_%=                             # and exit                                 \n\
                    subi    %[Result], %[N], 1                 # obtain the maximum array index, N-1      \n\
                    slwi    %[Result], %[Result], 1            # obtain the double byte length            \n\
                    lhax    %[X1], %[X_array], %[Result]       # fetch biggest X_array, i.e. X_array[N-1] \n\
                    cmpw    cr0, %[X], %[X1]                   # check if Xin >= X_array[N-1]             \n\
                    bge     L5F_%=                             # fetch Val_array[n] and exit              \n\
                    sub     %[X1], %[X1], %[X0]                # X_array[N-1] - X_array[0]                \n\
                    sub     %[Result], %[X], %[X0]             # Xin - X_array[0]                         \n\
                    mullw   %[Result], %[Result], %[N]         # (Xin - X_array[0] ) * N                  \n\
                    divwu   %[Result], %[Result], %[X1]        # calculate approx index and call it as n  \n\
                    slwi    %[Result], %[Result], 1            # obtain the double byte length            \n\
                    lhaux   %[X1], %[X_array], %[Result]       # fetch X_array[n]                         \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n]               \n\
                    blt     L3F_%=                             # jump if lesser                           \n\
                    beq     L5F_%=                             # fetch Val_array[n] and exit              \n\
            L1B_%=:                                            # perform forward linear search            \n\
                    mr      %[X0], %[X1]                       # assign X_array[n] to X0                  \n\
                    lhau    %[X1], 2(%[X_array])               # fetch X_array[n+1]                       \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n+1]             \n\
                    blt     cr0, L4F_%=                        # branch out if it is lesser               \n\
                    addi    %[Result], %[Result], 2            # increment the index, n                   \n\
                    bgt       L1B_%=                           # loop through till it is greater          \n\
                    b        L5F_%=                            # fetch Val_array[n] and exit              \n\
            L2B_%=:                                            # perform backward linear search           \n\
                    mr      %[X1], %[X0]                       # assign X_array[n+1] to X1                \n\
            L3F_%=: subi    %[Result], %[Result], 2            # decrement the index, n                   \n\
                    lhau    %[X0], -2(%[X_array])              # fetch X_array[n-1]                       \n\
                    cmpw    cr0, %[X], %[X0]                   # compare Xin and X_array[n-1]             \n\
                    blt     cr0, L2B_%=                        # loop through till it is lesser           \n\
                    beq     L5F_%=                             # fetch Val_array[n] and exit              \n\
            L4F_%=:                                                                                       \n\
                    sub     %[X_array], %[X1], %[X0]           # Calculate x[n+1] - x[n]                  \n\
                    sub     %[X0], %[X], %[X0]                 # Calculate Xin - x[n]                     \n\
                    addi    %[X1], %[Result], 2                # prepare to fetch y[n+1]                  \n\
                    lhax    %[Result], %[Val_array], %[Result] # fetch y[n]                               \n\
                    lhax    %[X1], %[Val_array], %[X1]         # fetch y[n+1]                             \n\
                    subf.   %[X1], %[Result], %[X1]            # calculate y[n+1] - y[n]                  \n\
                    beq     cr0, L6F_%=                        # exit if y[n+1] - y[n] is zero            \n\
                    slwi    %[X0], %[X0], 16                   # else scale Xin - x[n] by 65536           \n\
                    divwu   %[X0], %[X0], %[X_array]           # calculate the ratio                      \n\
                    addi    %[X_array], %[X0], 1               # Round off factor calculation             \n\
                    iselgt  %[X0], %[X_array], %[X0]           # Choose Round off factor for rising curve \n\
                    mullw   %[X0], %[X0], %[X1]                # Multiply Ratio with y[n+1] - y[n]        \n\
                    srwi    %[X0], %[X0], 16                   # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X0]        # obtain the interpolated value            \n\
                    b       L6F_%=                             # and exit                                 \n\
            L5F_%=: lhax    %[Result], %[Val_array], %[Result] # if equal return Val_array[n]             \n\
            L6F_%=:                                                                                       \n\
                     ": [X0] "=&b" (X0_u32), [X1] "=&b" (X1_u32), [Result]  "=&b" (Result_s32) , 
                        [X_array] "+b" (X_array)
                      : [Val_array] "b" (Val_array), [N] "b" (N_s32), [X]  "b" (X_s32)
                      : "cc", "memory" );

    /* MISRA RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    /* MR12 RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    return (sint16) Result_s32;
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE sint8 rba_IfxMPCCommon_Prv_IntIpoCur_s16_s8_Inl(sint16 Xin, sint16 N, const sint16* X_array, 
                                                             const sint8* Val_array)
{
    sint32  Result_s32;                 
    uint32  X0_u32;                    
    uint32  X1_u32;                    
    
    sint32  X_s32 = (sint32) Xin;      /* to avoid corruption of values at the higher bits */
    sint32  N_s32 = (sint32) N;        /* to avoid corruption of values at the higher bits */

    asm volatile (" lha     %[X0], 0(%[X_array])               # load X_array[0]                          \n\
                    cmpw    cr0, %[X], %[X0]                   # check if Xin <= X_array[0]               \n\
                    lbz     %[Result], 0(%[Val_array])         # if yes return Val_array[0]               \n\
                    ble     L6F_%=                             # and exit                                 \n\
                    subi    %[Result], %[N], 1                 # obtain the maximum array index, N-1      \n\
                    slwi    %[X1], %[Result], 1                # obtain the double byte length            \n\
                    lhax    %[X1], %[X_array], %[X1]           # fetch biggest X_array, i.e. X_array[N-1] \n\
                    cmpw    cr0, %[X], %[X1]                   # check if Xin >= X_array[N-1]             \n\
                    bge     L5F_%=                             # fetch Val_array[n] and exit              \n\
                    sub     %[X1], %[X1], %[X0]                # X_array[N-1] - X_array[0]                \n\
                    sub     %[Result], %[X], %[X0]             # Xin - X_array[0]                         \n\
                    mullw   %[Result], %[Result], %[N]         # (Xin - X_array[0] ) * N                  \n\
                    divwu   %[Result], %[Result], %[X1]        # calculate approx index and call it as n  \n\
                    slwi    %[X1], %[Result], 1                # obtain the double byte length            \n\
                    lhaux   %[X1], %[X_array], %[X1]           # fetch X_array[n]                         \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n]               \n\
                    blt     L3F_%=                             # jump if lesser                           \n\
                    beq     L5F_%=                             # fetch Val_array[n] and exit              \n\
            L1B_%=:                                            # perform forward linear search            \n\
                    mr      %[X0], %[X1]                       # assign X_array[n] to X0                  \n\
                    lhau    %[X1], 2(%[X_array])               # fetch X_array[n+1]                       \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n+1]             \n\
                    blt     cr0, L4F_%=                        # branch out if it is lesser               \n\
                    addi    %[Result], %[Result], 1            # increment the index, n                   \n\
                    bgt     cr0, L1B_%=                        # loop through till it is greater          \n\
                    b       L5F_%=                             # fetch Val_array[n] and exit              \n\
            L2B_%=:                                            # perform backward linear search           \n\
                    mr      %[X1], %[X0]                       # assign X_array[n+1] to X1                \n\
            L3F_%=: subi    %[Result], %[Result], 1            # decrement the index, n                   \n\
                    lhau    %[X0], -2(%[X_array])              # fetch X_array[n-1]                       \n\
                    cmpw    cr0, %[X], %[X0]                   # compare Xin and X_array[n-1]             \n\
                    blt     cr0, L2B_%=                        # loop through till it is lesser           \n\
                    beq     cr0, L5F_%=                        # fetch Val_array[n] and exit              \n\
            L4F_%=:                                                                                       \n\
                    sub     %[X_array], %[X1], %[X0]           # Calculate x[n+1] - x[n]                  \n\
                    sub     %[X0], %[X], %[X0]                 # Calculate Xin - x[n]                     \n\
                    addi    %[X1], %[Result], 1                # prepare to fetch y[n+1]                  \n\
                    lbzx    %[Result], %[Val_array], %[Result] # fetch y[n]                               \n\
                    extsb   %[Result], %[Result]               # fetch y[n+1]                             \n\
                    lbzx    %[X1], %[Val_array], %[X1]         # calculate y[n+1] - y[n]                  \n\
                    extsb   %[X1], %[X1]                       # exit if y[n+1] - y[n] is zero            \n\
                    subf.   %[X1], %[Result], %[X1]            # else scale Xin - x[n] by 65536           \n\
                    beq     cr0, L6F_%=                        # calculate the ratio                      \n\
                    slwi    %[X0], %[X0], 16                   # Round off factor calculation             \n\
                    divwu   %[X0], %[X0], %[X_array]           # Choose Round off factor for rising curve \n\
                    addi    %[X_array], %[X0], 1               # Multiply Ratio with y[n+1] - y[n]        \n\
                    iselgt  %[X0], %[X_array], %[X0]           # unscale by 65536                         \n\
                    mullw   %[X0], %[X0], %[X1]                # obtain the interpolated value            \n\
                    srwi    %[X0], %[X0], 16                   # and exit                                 \n\
                    add     %[Result], %[Result], %[X0]        # if equal return Val_array[n]             \n\
                    b       L6F_%=                             # and exit                                 \n\
            L5F_%=: lbzx    %[Result], %[Val_array], %[Result] # if equal return Val_array[n]             \n\
            L6F_%=:                                                                                       \n\
                     ": [X0] "=&b" (X0_u32), [X1] "=&b" (X1_u32), [Result] "=&b" (Result_s32), [X_array] "+b" (X_array)
                      : [Val_array] "b" (Val_array), [N] "b" (N_s32), [X] "b" (X_s32)
                      : "cc", "memory" );  

    /* MISRA RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    /* MR12 RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    return (sint8) Result_s32;
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE uint16 rba_IfxMPCCommon_Prv_IntIpoCur_s16_u16_Inl(sint16 Xin, sint16 N, const sint16* X_array, 
                                                               const uint16* Val_array)
{
    uint32  Result_u32;
    uint32  X0_u32;
    uint32  X1_u32;
    
    sint32  N_s32 = (sint32) N;         /* to avoid corruption of values at the higher bits */
    sint32  X_s32 = (sint32) Xin;       /* to avoid corruption of values at the higher bits */

    asm volatile (" lha     %[X0], 0(%[X_array])               # load X_array[0]                          \n\
                    cmpw    cr0, %[X], %[X0]                   # check if Xin <= X_array[0]               \n\
                    lhz     %[Result], 0(%[Val_array])         # if yes return Val_array[0]               \n\
                    ble     cr0, L6F_%=                        # and exit                                 \n\
                    subi    %[Result], %[N], 1                 # obtain the maximum array index, N-1      \n\
                    slwi    %[Result], %[Result], 1            # obtain the double byte length            \n\
                    lhax    %[X1], %[X_array], %[Result]       # fetch biggest X_array, i.e. X_array[N-1] \n\
                    cmpw    cr0, %[X], %[X1]                   # check if Xin >= X_array[N-1]             \n\
                    bge     cr0, L5F_%=                        # fetch Val_array[n] and exit              \n\
                    sub     %[X1], %[X1], %[X0]                # X_array[N-1] - X_array[0]                \n\
                    sub     %[Result], %[X], %[X0]             # Xin - X_array[0]                         \n\
                    mullw   %[Result], %[Result], %[N]         # (Xin - X_array[0] ) * N                  \n\
                    divwu   %[Result], %[Result], %[X1]        # calculate approx index and call it as n  \n\
                    slwi    %[Result], %[Result], 1            # obtain the double byte length            \n\
                    lhaux   %[X1], %[X_array], %[Result]       # fetch X_array[n]                         \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n]               \n\
                    blt     L3F_%=                             # jump if lesser                           \n\
                    beq     cr0, L5F_%=                        # fetch Val_array[n] and exit              \n\
            L1B_%=:                                            # perform forward linear search            \n\
                    mr      %[X0], %[X1]                       # assign X_array[n] to X0                  \n\
                    lhau    %[X1], 2(%[X_array])               # fetch X_array[n+1]                       \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n+1]             \n\
                    blt     cr0, L4F_%=                        # branch out if it is lesser               \n\
                    addi    %[Result], %[Result], 2            # increment the index, n                   \n\
                    bgt     cr0, L1B_%=                        # loop through till it is greater          \n\
                    b       L5F_%=                             # fetch Val_array[n] and exit              \n\
            L2B_%=:                                            # perform backward linear search           \n\
                    mr      %[X1], %[X0]                       # assign X_array[n+1] to X1                \n\
            L3F_%=: subi    %[Result], %[Result], 2            # decrement the index, n                   \n\
                    lhau    %[X0], -2(%[X_array])              # fetch X_array[n-1]                       \n\
                    cmpw    cr0, %[X], %[X0]                   # compare Xin and X_array[n-1]             \n\
                    blt     cr0, L2B_%=                        # loop through till it is lesser           \n\
                    beq     cr0, L5F_%=                        # fetch Val_array[n] and exit              \n\
            L4F_%=:                                                                                       \n\
                    sub     %[X_array], %[X1], %[X0]           # Calculate x[n+1] - x[n]                  \n\
                    sub     %[X0], %[X], %[X0]                 # Calculate Xin - x[n]                     \n\
                    addi    %[X1], %[Result], 2                # prepare to fetch y[n+1]                  \n\
                    lhzx    %[Result], %[Val_array], %[Result] # fetch y[n]                               \n\
                    lhzx    %[X1], %[Val_array], %[X1]         # fetch y[n+1]                             \n\
                    subf.   %[X1], %[Result], %[X1]            # calculate y[n+1] - y[n]                  \n\
                    beq     cr0, L6F_%=                        # exit if y[n+1] - y[n] is zero            \n\
                    slwi    %[X0], %[X0], 16                   # else scale Xin - x[n] by 65536           \n\
                    divwu   %[X0], %[X0], %[X_array]           # calculate the ratio                      \n\
                    addi    %[X_array], %[X0], 1               # Round off factor calculation             \n\
                    iselgt  %[X0], %[X_array], %[X0]           # Choose Round off factor for rising curve \n\
                    mullw   %[X0], %[X0], %[X1]                # Multiply Ratio with y[n+1] - y[n]        \n\
                    srwi    %[X0], %[X0], 16                   # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X0]        # obtain the interpolated value            \n\
                    b       L6F_%=                             # and exit                                 \n\
            L5F_%=: lhzx    %[Result], %[Val_array], %[Result] # if equal return Val_array[n]             \n\
            L6F_%=:                                                                                       \n\
                     ": [X0] "=&b" (X0_u32), [X1] "=&b" (X1_u32), [Result] "=&b" (Result_u32),
                        [X_array] "+b" (X_array)
                      : [Val_array] "b" (Val_array), [N] "b" (N_s32), [X]  "b" (X_s32)
                      : "cc", "memory" );  

    /* MISRA RULE 9.1 VIOLATION: Variable Result_u32 is set in assembler code. */
    /* MR12 RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    return (uint16) Result_u32;
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE uint8 rba_IfxMPCCommon_Prv_IntIpoCur_s16_u8_Inl(sint16 Xin, sint16 N, const sint16* X_array, 
                                                             const uint8* Val_array)
{
    uint32  Result_u32;
    uint32  X0_u32;    
    uint32  X1_u32;    
    
    sint32  X_s32 = (sint32) Xin;       /* to avoid corruption of values at the higher bits */
    sint32  N_s32 = (sint32) N;         /* to avoid corruption of values at the higher bits */

    asm volatile (" lha     %[X0], 0(%[X_array])               # load X_array[0]                          \n\
                    cmpw    cr0, %[X], %[X0]                   # check if Xin <= X_array[0]               \n\
                    lbz     %[Result], 0(%[Val_array])         # if yes return Val_array[0]               \n\
                    ble     L6F_%=                             # and exit                                 \n\
                    subi    %[Result], %[N], 1                 # obtain the maximum array index, N-1      \n\
                    slwi    %[X1], %[Result], 1                # obtain the double byte length            \n\
                    lhax    %[X1], %[X_array], %[X1]           # fetch biggest X_array, i.e. X_array[N-1] \n\
                    cmpw    cr0, %[X], %[X1]                   # check if Xin >= X_array[N-1]             \n\
                    bge     L5F_%=                             # fetch Val_array[n] and exit              \n\
                    sub     %[X1], %[X1], %[X0]                # X_array[N-1] - X_array[0]                \n\
                    sub     %[Result], %[X], %[X0]             # Xin - X_array[0]                         \n\
                    mullw   %[Result], %[Result], %[N]         # (Xin - X_array[0] ) * N                  \n\
                    divwu   %[Result], %[Result], %[X1]        # calculate approx index and call it as n  \n\
                    slwi    %[X1], %[Result], 1                # obtain the double byte length            \n\
                    lhaux   %[X1], %[X_array], %[X1]           # fetch X_array[n]                         \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n]               \n\
                    blt     L3F_%=                             # jump if lesser                           \n\
                    beq     L5F_%=                             # fetch Val_array[n] and exit              \n\
            L1B_%=:                                            # perform forward linear search            \n\
                    mr      %[X0], %[X1]                       # assign X_array[n] to X0                  \n\
                    lhau    %[X1], 2(%[X_array])               # fetch X_array[n+1]                       \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n+1]             \n\
                    blt     cr0, L4F_%=                        # branch out if it is lesser               \n\
                    addi    %[Result], %[Result], 1            # increment the index, n                   \n\
                    bgt     cr0, L1B_%=                        # loop through till it is greater          \n\
                    b       L5F_%=                             # fetch Val_array[n] and exit              \n\
            L2B_%=:                                            # perform backward linear search           \n\
                    mr      %[X1], %[X0]                       # assign X_array[n+1] to X1                \n\
            L3F_%=: subi    %[Result], %[Result], 1            # decrement the index, n                   \n\
                    lhau    %[X0], -2(%[X_array])              # fetch X_array[n-1]                       \n\
                    cmpw    cr0, %[X], %[X0]                   # compare Xin and X_array[n-1]             \n\
                    blt     cr0, L2B_%=                        # loop through till it is lesser           \n\
                    beq     cr0, L5F_%=                        # fetch Val_array[n] and exit              \n\
            L4F_%=:                                                                                       \n\
                    sub     %[X_array], %[X1], %[X0]           # Calculate x[n+1] - x[n]                  \n\
                    sub     %[X0], %[X], %[X0]                 # Calculate Xin - x[n]                     \n\
                    addi    %[X1], %[Result], 1                # prepare to fetch y[n+1]                  \n\
                    lbzx    %[Result], %[Val_array], %[Result] # fetch y[n]                               \n\
                    lbzx    %[X1], %[Val_array], %[X1]         # fetch y[n+1]                             \n\
                    subf.   %[X1], %[Result], %[X1]            # calculate y[n+1] - y[n]                  \n\
                    beq     cr0, L6F_%=                        # exit if y[n+1] - y[n] is zero            \n\
                    slwi    %[X0], %[X0], 16                   # else scale Xin - x[n] by 65536           \n\
                    divwu   %[X0], %[X0], %[X_array]           # calculate the ratio                      \n\
                    addi    %[X_array], %[X0], 1               # Round off factor calculation             \n\
                    iselgt  %[X0], %[X_array], %[X0]           # Choose Round off factor for rising curve \n\
                    mullw   %[X0], %[X0], %[X1]                # Multiply Ratio with y[n+1] - y[n]        \n\
                    srwi    %[X0], %[X0], 16                   # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X0]        # obtain the interpolated value            \n\
                    b       L6F_%=                             # and exit                                 \n\
            L5F_%=: lbzx    %[Result], %[Val_array], %[Result] # if equal return Val_array[n]             \n\
            L6F_%=:                                                                                       \n\
                     ": [X0] "=&b" (X0_u32), [X1] "=&b" (X1_u32), [Result]  "=&b" (Result_u32) , 
                        [X_array] "+b" (X_array)
                      : [Val_array] "b" (Val_array), [X] "b" (X_s32), [N] "b" (N_s32)
                      : "cc", "memory" );  

    /* MISRA RULE 9.1 VIOLATION: Variable Result_u32 is set in assembler code. */
    /* MR12 RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    return (uint8) Result_u32;
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE sint16 rba_IfxMPCCommon_Prv_IntIpoCur_s8_s16_Inl(sint8 Xin, sint8 N, const sint8* X_array, 
                                                              const sint16* Val_array)
{
    sint32  Result_s32;
    uint32  X0_u32;    
    uint32  X1_u32;    
    
    sint32  N_s32 = (sint32) N;         /* to avoid corruption of values at the higher bits */
    sint32  X_s32 = (sint32) Xin;       /* to avoid corruption of values at the higher bits */

    asm volatile (" lbz     %[X0], 0(%[X_array])               # load X_array[0]                          \n\
                    extsb   %[X0], %[X0]                       # Sign extension                           \n\
                    cmpw    cr0, %[X], %[X0]                   # check if Xin <= X_array[0]               \n\
                    lha     %[Result], 0(%[Val_array])         # if yes return Val_array[0]               \n\
                    ble     L6F_%=                             # and exit                                 \n\
                    subi    %[Result], %[N], 1                 # obtain the maximum array index, N-1      \n\
                    lbzx    %[X1], %[X_array], %[Result]       # fetch biggest X_array, i.e. X_array[N-1] \n\
                    extsb   %[X1], %[X1]                       # Sign extension                           \n\
                    cmpw    cr0, %[X], %[X1]                   # check if Xin >= X_array[N-1]             \n\
                    slwi    %[Result], %[Result], 1            # obtain the double byte length            \n\
                    bge     L5F_%=                             # fetch Val_array[n] and exit              \n\
                    sub     %[X1], %[X1], %[X0]                # X_array[N-1] - X_array[0]                \n\
                    sub     %[Result], %[X], %[X0]             # Xin - X_array[0]                         \n\
                    mullw   %[Result], %[Result], %[N]         # (Xin - X_array[0] ) * N                  \n\
                    divwu   %[X1], %[Result], %[X1]            # calculate approx index and call it as n  \n\
                    slwi    %[Result], %[X1], 1                # obtain the double byte length            \n\
                    lbzux   %[X1], %[X_array], %[X1]           # fetch X_array[n]                         \n\
                    extsb   %[X1], %[X1]                       # Sign extension                           \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n]               \n\
                    blt     L3F_%=                             # jump if lesser                           \n\
                    beq     L5F_%=                             # fetch Val_array[n] and exit              \n\
            L1B_%=:                                            # perform forward linear search            \n\
                    mr      %[X0], %[X1]                       # assign X_array[n] to X0                  \n\
                    lbzu    %[X1], 1(%[X_array])               # fetch X_array[n+1]                       \n\
                    extsb   %[X1], %[X1]                       # Sign extension                           \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n+1]             \n\
                    blt     cr0, L4F_%=                        # branch out if it is lesser               \n\
                    addi    %[Result], %[Result], 2            # increment the index, n                   \n\
                    bgt     cr0, L1B_%=                        # loop through till it is greater          \n\
                    b       L5F_%=                             # fetch Val_array[n] and exit              \n\
            L2B_%=:                                            # perform backward linear search           \n\
                    mr      %[X1], %[X0]                       # assign X_array[n+1] to X1                \n\
            L3F_%=: subi    %[Result], %[Result], 2            # decrement the index, n                   \n\
                    lbzu    %[X0], -1(%[X_array])              # fetch X_array[n-1]                       \n\
                    extsb   %[X0], %[X0]                       # Sign extension                           \n\
                    cmpw    cr0, %[X], %[X0]                   # compare Xin and X_array[n-1]             \n\
                    blt     cr0, L2B_%=                        # loop through till it is lesser           \n\
                    beq     cr0, L5F_%=                        # fetch Val_array[n] and exit              \n\
            L4F_%=:                                                                                       \n\
                    sub     %[X_array], %[X1], %[X0]           # Calculate x[n+1] - x[n]                  \n\
                    sub     %[X0], %[X], %[X0]                 # Calculate Xin - x[n]                     \n\
                    addi    %[X1], %[Result], 2                # prepare to fetch y[n+1]                  \n\
                    lhax    %[Result], %[Val_array], %[Result] # fetch y[n]                               \n\
                    lhax    %[X1], %[Val_array], %[X1]         # fetch y[n+1]                             \n\
                    subf.   %[X1], %[Result], %[X1]            # calculate y[n+1] - y[n]                  \n\
                    beq     cr0, L6F_%=                        # exit if y[n+1] - y[n] is zero            \n\
                    slwi    %[X0], %[X0], 16                   # else scale Xin - x[n] by 65536           \n\
                    divwu   %[X0], %[X0], %[X_array]           # calculate the ratio                      \n\
                    addi    %[X_array], %[X0], 1               # Round off factor calculation             \n\
                    iselgt  %[X0], %[X_array], %[X0]           # Choose Round off factor for rising curve \n\
                    mullw   %[X0], %[X0], %[X1]                # Multiply Ratio with y[n+1] - y[n]        \n\
                    srwi    %[X0], %[X0], 16                   # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X0]        # obtain the interpolated value            \n\
                    b       L6F_%=                             # and exit                                 \n\
            L5F_%=: lhax    %[Result], %[Val_array], %[Result] # if equal return Val_array[n]             \n\
            L6F_%=:                                                                                       \n\
                     ": [X0] "=&b" (X0_u32), [X1] "=&b" (X1_u32), [Result]  "=&b" (Result_s32),
                        [X_array] "+b" (X_array)
                      : [Val_array] "b" (Val_array), [X] "b" (X_s32), [N] "b" (N_s32)
                      : "cc", "memory" );  

    /* MISRA RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    /* MR12 RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    return (sint16) Result_s32;
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE sint8 rba_IfxMPCCommon_Prv_IntIpoCur_s8_s8_Inl(sint8 Xin, sint8 N, const sint8* X_array, 
                                                            const sint8* Val_array)
{
    sint32  Result_s32;
    uint32  X0_u32;    
    uint32  X1_u32;    
    
    sint32  N_s32 = (sint32) N;         /* to avoid corruption of values at the higher bits */
    sint32  X_s32 = (sint32) Xin;       /* to avoid corruption of values at the higher bits */

    asm volatile (" lbz     %[X0], 0(%[X_array])               # load X_array[0]                          \n\
                    extsb   %[X0], %[X0]                       # Sign extension                           \n\
                    cmpw    cr0, %[X], %[X0]                   # check if Xin <= X_array[0]               \n\
                    lbz     %[Result], 0(%[Val_array])         # if yes return Val_array[0]               \n\
                    ble     cr0, L6F_%=                        # and exit                                 \n\
                    subi    %[Result], %[N], 1                 # obtain the maximum array index, N-1      \n\
                    lbzx    %[X1], %[X_array], %[Result]       # fetch biggest X_array, i.e. X_array[N-1] \n\
                    extsb   %[X1], %[X1]                       # Sign extension                           \n\
                    cmpw    cr0, %[X], %[X1]                   # check if Xin >= X_array[N-1]             \n\
                    bge     cr0, L5F_%=                        # fetch Val_array[n] and exit              \n\
                    sub     %[X1], %[X1], %[X0]                # X_array[N-1] - X_array[0]                \n\
                    sub     %[Result], %[X], %[X0]             # Xin - X_array[0]                         \n\
                    mullw   %[Result], %[Result], %[N]         # (Xin - X_array[0] ) * N                  \n\
                    divwu   %[Result], %[Result], %[X1]        # calculate approx index and call it as n  \n\
                    lbzux   %[X1], %[X_array], %[Result]       # fetch X_array[n]                         \n\
                    extsb   %[X1], %[X1]                       # Sign extension                           \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n]               \n\
                    blt     L3F_%=                             # jump if lesser                           \n\
                    beq     cr0, L5F_%=                        # fetch Val_array[n] and exit              \n\
            L1B_%=:                                            # perform forward linear search            \n\
                    mr      %[X0], %[X1]                       # assign X_array[n] to X0                  \n\
                    lbzu    %[X1], 1(%[X_array])               # fetch X_array[n+1]                       \n\
                    extsb   %[X1], %[X1]                       # Sign extension                           \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n+1]             \n\
                    blt     cr0, L4F_%=                        # branch out if it is lesser               \n\
                    addi    %[Result], %[Result], 1            # increment the index, n                   \n\
                    bgt     cr0, L1B_%=                        # loop through till it is greater          \n\
                    b       L5F_%=                             # fetch Val_array[n] and exit              \n\
            L2B_%=:                                            # perform backward linear search           \n\
                    mr      %[X1], %[X0]                       # assign X_array[n+1] to X1                \n\
            L3F_%=: subi    %[Result], %[Result], 1            # decrement the index, n                   \n\
                    lbzu    %[X0], -1(%[X_array])              # fetch X_array[n-1]                       \n\
                    extsb   %[X0], %[X0]                       # Sign extension                           \n\
                    cmpw    cr0, %[X], %[X0]                   # compare Xin and X_array[n-1]             \n\
                    blt     cr0, L2B_%=                        # loop through till it is lesser           \n\
                    beq     cr0, L5F_%=                        # fetch Val_array[n] and exit              \n\
            L4F_%=:                                                                                       \n\
                    sub     %[X_array], %[X1], %[X0]           # Calculate x[n+1] - x[n]                  \n\
                    sub     %[X0], %[X], %[X0]                 # Calculate Xin - x[n]                     \n\
                    addi    %[X1], %[Result], 1                # prepare to fetch y[n+1]                  \n\
                    lbzx    %[Result], %[Val_array], %[Result] # fetch y[n]                               \n\
                    extsb   %[Result], %[Result]               # Sign extension                           \n\
                    lbzx    %[X1], %[Val_array], %[X1]         # fetch y[n+1]                             \n\
                    extsb   %[X1], %[X1]                       # Sign extension                           \n\
                    subf.   %[X1], %[Result], %[X1]            # A = y[n+1] - y[n]                        \n\
                    beq     cr0, L6F_%=                        # exit if y[n+1] - y[n] is zero            \n\
                    slwi    %[X0], %[X0], 16                   # else scale Xin - x[n] by 65536           \n\
                    divwu   %[X0], %[X0], %[X_array]           # calculate the ratio                      \n\
                    addi    %[X_array], %[X0], 1               # Round off factor calculation             \n\
                    iselgt  %[X0], %[X_array], %[X0]           # Choose Round off factor for rising curve \n\
                    mullw   %[X0], %[X0], %[X1]                # Multiply Ratio with y[n+1] - y[n]        \n\
                    srwi    %[X0], %[X0], 16                   # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X0]        # obtain the interpolated value            \n\
                    b       L6F_%=                             # and exit                                 \n\
            L5F_%=: lbzx    %[Result], %[Val_array], %[Result] # if equal return Val_array[n]             \n\
            L6F_%=:                                                                                       \n\
                     ": [X0] "=&b" (X0_u32), [X1] "=&b" (X1_u32), [Result]  "=&b" (Result_s32),
                        [X_array] "+b" (X_array)
                      : [Val_array] "b" (Val_array), [X]  "b" (X_s32), [N] "b" (N_s32)
                      : "cc", "memory" );

    /* MISRA RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    /* MR12 RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    return (sint8) Result_s32;
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE uint16 rba_IfxMPCCommon_Prv_IntIpoCur_s8_u16_Inl(sint8 Xin, sint8 N, const sint8* X_array, 
                                                              const uint16* Val_array)
{
    uint32  Result_u32;
    uint32  X0_u32;    
    uint32  X1_u32;    
   
    sint32  N_s32 = (sint32) N;         /* to avoid corruption of values at the higher bits */
    sint32  X_s32 = (sint32) Xin;       /* to avoid corruption of values at the higher bits */

    asm volatile (" lbz     %[X0], 0(%[X_array])               # load X_array[0]                          \n\
                    extsb   %[X0], %[X0]                       # Sign extension                           \n\
                    cmpw    cr0, %[X], %[X0]                   # check if Xin <= X_array[0]               \n\
                    lhz     %[Result], 0(%[Val_array])         # if yes return Val_array[0]               \n\
                    ble     cr0,  L6F_%=                       # and exit                                 \n\
                    subi    %[Result], %[N], 1                 # obtain the maximum array index, N-1      \n\
                    lbzx    %[X1], %[X_array], %[Result]       # fetch biggest X_array, i.e. X_array[N-1] \n\
                    extsb   %[X1], %[X1]                       # Sign extension                           \n\
                    cmpw    cr0, %[X], %[X1]                   # check if Xin >= X_array[N-1]             \n\
                    slwi    %[Result], %[Result], 1            # obtain the double byte length            \n\
                    bge     cr0,  L5F_%=                       # fetch Val_array[n] and exit              \n\
                    sub     %[X1], %[X1], %[X0]                # X_array[N-1] - X_array[0]                \n\
                    sub     %[Result], %[X], %[X0]             # Xin - X_array[0]                         \n\
                    mullw   %[Result], %[Result], %[N]         # (Xin - X_array[0] ) * N                  \n\
                    divwu   %[X1], %[Result], %[X1]            # calculate approx index and call it as n  \n\
                    slwi    %[Result], %[X1], 1                # obtain the double byte length            \n\
                    lbzux   %[X1], %[X_array], %[X1]           # fetch X_array[n]                         \n\
                    extsb   %[X1], %[X1]                       # Sign extension                           \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n]               \n\
                    blt     cr0, L3F_%=                        # jump if lesser                           \n\
                    beq     cr0, L5F_%=                        # fetch Val_array[n] and exit              \n\
            L1B_%=:                                            # perform forward linear search            \n\
                    mr      %[X0], %[X1]                       # assign X_array[n] to X0                  \n\
                    lbzu    %[X1], 1(%[X_array])               # fetch X_array[n+1]                       \n\
                    extsb   %[X1], %[X1]                       # Sign extension                           \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n+1]             \n\
                    blt     cr0, L4F_%=                        # branch out if it is lesser               \n\
                    addi    %[Result], %[Result], 2            # increment the index, n                   \n\
                    bgt     cr0, L1B_%=                        # loop through till it is greater          \n\
                    b       L5F_%=                             # fetch Val_array[n] and exit              \n\
            L2B_%=:                                            # perform backward linear search           \n\
                    mr      %[X1], %[X0]                       # assign X_array[n+1] to X1                \n\
            L3F_%=: subi    %[Result], %[Result], 2            # decrement the index, n                   \n\
                    lbzu    %[X0], -1(%[X_array])              # fetch X_array[n-1]                       \n\
                    extsb   %[X0], %[X0]                       # Sign extension                           \n\
                    cmpw    cr0, %[X], %[X0]                   # compare Xin and X_array[n-1]             \n\
                    blt     cr0, L2B_%=                        # loop through till it is lesser           \n\
                    beq     cr0, L5F_%=                        # fetch Val_array[n] and exit              \n\
            L4F_%=:                                                                                       \n\
                    sub     %[X_array], %[X1], %[X0]           # Calculate x[n+1] - x[n]                  \n\
                    sub     %[X0], %[X], %[X0]                 # Calculate Xin - x[n]                     \n\
                    addi    %[X1], %[Result], 2                # prepare to fetch y[n+1]                  \n\
                    lhzx    %[Result], %[Val_array], %[Result] # fetch y[n]                               \n\
                    lhzx    %[X1], %[Val_array], %[X1]         # fetch y[n+1]                             \n\
                    subf.   %[X1], %[Result], %[X1]            # calculate y[n+1] - y[n]                  \n\
                    beq     cr0, L6F_%=                        # exit if y[n+1] - y[n] is zero            \n\
                    slwi    %[X0], %[X0], 16                   # else scale Xin - x[n] by 65536           \n\
                    divwu   %[X0], %[X0], %[X_array]           # calculate the ratio                      \n\
                    addi    %[X_array], %[X0], 1               # Round off factor calculation             \n\
                    iselgt  %[X0], %[X_array], %[X0]           # Choose Round off factor for rising curve \n\
                    mullw   %[X0], %[X0], %[X1]                # Multiply Ratio with y[n+1] - y[n]        \n\
                    srwi    %[X0], %[X0], 16                   # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X0]        # obtain the interpolated value            \n\
                    b       L6F_%=                             # and exit                                 \n\
            L5F_%=: lhzx    %[Result], %[Val_array], %[Result] # if equal return Val_array[n]             \n\
            L6F_%=:                                                                                       \n\
                     ": [X0] "=&b" (X0_u32), [X1] "=&b" (X1_u32), [Result]  "=&b" (Result_u32),
                        [X_array] "+b" (X_array)
                      : [Val_array] "b" (Val_array), [X]  "b" (X_s32), [N] "b" (N_s32)
                      : "cc", "memory" );

    /* MISRA RULE 9.1 VIOLATION: Variable Result_u32 is set in assembler code. */
    /* MR12 RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    return (uint16) Result_u32;
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE uint8 rba_IfxMPCCommon_Prv_IntIpoCur_s8_u8_Inl(sint8 Xin, sint8 N, const sint8* X_array, 
                                                            const uint8* Val_array)
{
    uint32  Result_u32;
    uint32  X0_u32;    
    uint32  X1_u32;    
    
    sint32  N_s32 = (sint32) N;         /* to avoid corruption of values at the higher bits */
    sint32  X_s32 = (sint32) Xin;       /* to avoid corruption of values at the higher bits */

    asm volatile (" lbz     %[X0], 0(%[X_array])               # load X_array[0]                          \n\
                    extsb   %[X0], %[X0]                       # Sign extension                           \n\
                    cmpw    cr0, %[X], %[X0]                   # check if Xin <= X_array[0]               \n\
                    lbz     %[Result], 0(%[Val_array])         # if yes return Val_array[0]               \n\
                    ble     cr0, L6F_%=                        # and exit                                 \n\
                    subi    %[Result], %[N], 1                 # obtain the maximum array index, N-1      \n\
                    lbzx    %[X1], %[X_array], %[Result]       # fetch biggest X_array, i.e. X_array[N-1] \n\
                    extsb   %[X1], %[X1]                       # Sign extension                           \n\
                    cmpw    cr0, %[X], %[X1]                   # check if Xin >= X_array[N-1]             \n\
                    bge     cr0, L5F_%=                        # fetch Val_array[n] and exit              \n\
                    sub     %[X1], %[X1], %[X0]                # X_array[N-1] - X_array[0]                \n\
                    sub     %[Result], %[X], %[X0]             # Xin - X_array[0]                         \n\
                    mullw   %[Result], %[Result], %[N]         # (Xin - X_array[0] ) * N                  \n\
                    divwu   %[Result], %[Result], %[X1]        # calculate approx index and call it as n  \n\
                    lbzux   %[X1], %[X_array], %[Result]       # fetch X_array[n]                         \n\
                    extsb   %[X1], %[X1]                       # Sign extension                           \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n]               \n\
                    blt     L3F_%=                             # jump if lesser                           \n\
                    beq     cr0, L5F_%=                        # fetch Val_array[n] and exit              \n\
            L1B_%=:                                            # perform forward linear search            \n\
                    mr      %[X0], %[X1]                       # assign X_array[n] to X0                  \n\
                    lbzu    %[X1], 1(%[X_array])               # fetch X_array[n+1]                       \n\
                    extsb   %[X1], %[X1]                       # Sign extension                           \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n+1]             \n\
                    blt     cr0, L4F_%=                        # branch out if it is lesser               \n\
                    addi    %[Result], %[Result], 1            # increment the index, n                   \n\
                    bgt     cr0, L1B_%=                        # loop through till it is greater          \n\
                    b       L5F_%=                             # fetch Val_array[n] and exit              \n\
            L2B_%=:                                            # perform backward linear search           \n\
                    mr      %[X1], %[X0]                       # assign X_array[n+1] to X1                \n\
            L3F_%=: subi    %[Result], %[Result], 1            # decrement the index, n                   \n\
                    lbzu    %[X0], -1(%[X_array])              # fetch X_array[n-1]                       \n\
                    extsb   %[X0], %[X0]                       # Sign extension                           \n\
                    cmpw    cr0, %[X], %[X0]                   # compare Xin and X_array[n-1]             \n\
                    blt     cr0, L2B_%=                        # loop through till it is lesser           \n\
                    beq     cr0, L5F_%=                        # fetch Val_array[n] and exit              \n\
            L4F_%=:                                                                                       \n\
                    sub     %[X_array], %[X1], %[X0]           # Calculate x[n+1] - x[n]                  \n\
                    sub     %[X0], %[X], %[X0]                 # Calculate Xin - x[n]                     \n\
                    addi    %[X1], %[Result], 1                # prepare to fetch y[n+1]                  \n\
                    lbzx    %[Result], %[Val_array], %[Result] # fetch y[n]                               \n\
                    lbzx    %[X1], %[Val_array], %[X1]         # fetch y[n+1]                             \n\
                    subf.   %[X1], %[Result], %[X1]            # calculate y[n+1] - y[n]                  \n\
                    beq     cr0, L6F_%=                        # exit if y[n+1] - y[n] is zero            \n\
                    slwi    %[X0], %[X0], 16                   # else scale Xin - x[n] by 65536           \n\
                    divwu   %[X0], %[X0], %[X_array]           # calculate the ratio                      \n\
                    addi    %[X_array], %[X0], 1               # Round off factor calculation             \n\
                    iselgt  %[X0], %[X_array], %[X0]           # Choose Round off factor for rising curve \n\
                    mullw   %[X0], %[X0], %[X1]                # Multiply Ratio with y[n+1] - y[n]        \n\
                    srwi    %[X0], %[X0], 16                   # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X0]        # obtain the interpolated value            \n\
                    b       L6F_%=                             # and exit                                 \n\
            L5F_%=: lbzx    %[Result], %[Val_array], %[Result] # if equal return Val_array[n]             \n\
            L6F_%=:                                                                                       \n\
                     ": [X0] "=&b" (X0_u32), [X1] "=&b" (X1_u32), [Result]  "=&b" (Result_u32),
                        [X_array] "+b" (X_array)
                      : [Val_array] "b" (Val_array), [X]  "b" (X_s32), [N] "b" (N_s32)
                      : "cc", "memory" );

    /* MISRA RULE 9.1 VIOLATION: Variable Result_u32 is set in assembler code. */
    /* MR12 RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    return (uint8) Result_u32;
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE sint16 rba_IfxMPCCommon_Prv_IntIpoCur_u16_s16_Inl(uint16 Xin, uint16 N, const uint16* X_array, 
                                                               const sint16* Val_array)
{
    sint32  Result_s32;
    uint32  X0_u32;    
    uint32  X1_u32;    
    
    uint32  X_u32 = (uint32)Xin;
    uint32  N_u32 = (uint32)N;

    asm volatile (" lhz     %[X0], 0(%[X_array])               # load X_array[0]                          \n\
                    cmpw    cr0, %[X], %[X0]                   # check if Xin <= X_array[0]               \n\
                    lha     %[Result], 0(%[Val_array])         # if yes return Val_array[0]               \n\
                    ble     cr0, L6F_%=                        # and exit                                 \n\
                    subi    %[Result], %[N], 1                 # obtain the maximum array index, N-1      \n\
                    slwi    %[Result], %[Result], 1            # obtain the double byte length            \n\
                    lhzx    %[X1], %[X_array], %[Result]       # fetch biggest X_array, i.e. X_array[N-1] \n\
                    cmpw    cr0, %[X], %[X1]                   # check if Xin >= X_array[N-1]             \n\
                    bge     L5F_%=                             # fetch Val_array[n] and exit              \n\
                    sub     %[X1], %[X1], %[X0]                # X_array[N-1] - X_array[0]                \n\
                    sub     %[Result], %[X], %[X0]             # Xin - X_array[0]                         \n\
                    mullw   %[Result], %[Result], %[N]         # (Xin - X_array[0] ) * N                  \n\
                    divwu   %[Result], %[Result], %[X1]        # calculate approx index and call it as n  \n\
                    slwi    %[Result], %[Result], 1            # obtain the double byte length            \n\
                    lhzux   %[X1], %[X_array], %[Result]       # fetch X_array[n]                         \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n]               \n\
                    blt     L3F_%=                             # jump if lesser                           \n\
                    beq     L5F_%=                             # fetch Val_array[n] and exit              \n\
            L1B_%=:                                            # perform forward linear search            \n\
                    mr      %[X0], %[X1]                       # assign X_array[n] to X0                  \n\
                    lhzu    %[X1], 2(%[X_array])               # fetch X_array[n+1]                       \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n+1]             \n\
                    blt     cr0, L4F_%=                        # branch out if it is lesser               \n\
                    addi    %[Result], %[Result], 2            # increment the index, n                   \n\
                    bgt     cr0, L1B_%=                        # loop through till it is greater          \n\
                    b       L5F_%=                             # fetch Val_array[n] and exit              \n\
            L2B_%=:                                            # perform backward linear search           \n\
                    mr      %[X1], %[X0]                       # assign X_array[n+1] to X1                \n\
            L3F_%=: subi    %[Result], %[Result], 2            # decrement the index, n                   \n\
                    lhzu    %[X0], -2(%[X_array])              # fetch X_array[n-1]                       \n\
                    cmpw    cr0, %[X], %[X0]                   # compare Xin and X_array[n-1]             \n\
                    blt     cr0, L2B_%=                        # loop through till it is lesser           \n\
                    beq     cr0, L5F_%=                        # fetch Val_array[n] and exit              \n\
            L4F_%=:                                                                                       \n\
                    sub     %[X_array], %[X1], %[X0]           # calculate x[n+1] - x[n]                  \n\
                    sub     %[X0], %[X], %[X0]                 # calculate Xin - x[n]                     \n\
                    addi    %[X1], %[Result], 2                # prepare to fetch y[n+1]                  \n\
                    lhax    %[Result], %[Val_array], %[Result] # fetch y[n]                               \n\
                    lhax    %[X1], %[Val_array], %[X1]         # fetch y[n+1]                             \n\
                    subf.   %[X1], %[Result], %[X1]            # calculate y[n+1] - y[n]                  \n\
                    beq     cr0, L6F_%=                        # exit if y[n+1] - y[n] is zero            \n\
                    slwi    %[X0], %[X0], 16                   # else scale Xin - x[n] by 65536           \n\
                    divwu   %[X0], %[X0], %[X_array]           # calculate the ratio                      \n\
                    addi    %[X_array], %[X0], 1               # round off factor calculation             \n\
                    iselgt  %[X0], %[X_array], %[X0]           # choose Round off factor for rising curve \n\
                    mullw   %[X0], %[X0], %[X1]                # multiply Ratio with y[n+1] - y[n]        \n\
                    srwi    %[X0], %[X0], 16                   # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X0]        # obtain the interpolated value            \n\
                    b       L6F_%=                             # and exit                                 \n\
            L5F_%=: lhax    %[Result], %[Val_array], %[Result] # if equal return Val_array[n]             \n\
            L6F_%=:                                                                                       \n\
                     ": [Result] "=&b" (Result_s32), [X0] "=&b" (X0_u32), [X1] "=&b" (X1_u32), 
                        [X_array] "+b" (X_array)
                      : [Val_array] "b" (Val_array), [X] "b" (X_u32), [N] "b" (N_u32)
                      : "cc", "memory" );

    /* MISRA RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    /* MR12 RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    return (sint16)Result_s32;
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE sint8 rba_IfxMPCCommon_Prv_IntIpoCur_u16_s8_Inl(uint16 Xin, uint16 N, const uint16* X_array, 
                                                             const sint8* Val_array)
{
    sint32  Result_s32;
    uint32  X0_u32;    
    uint32  X1_u32;    

    uint32  X_u32 = (uint32)Xin;
    uint32  N_u32 = (uint32)N;
    
    asm volatile (" lhz     %[X0], 0(%[X_array])               # load X_array[0]                          \n\
                    cmpw    cr0, %[X], %[X0]                   # check if Xin <= X_array[0]               \n\
                    lbz     %[Result], 0(%[Val_array])         # if yes return Val_array[0]               \n\
                    ble     cr0, L6F_%=                        # and exit                                 \n\
                    subi    %[Result], %[N], 1                 # obtain the maximum array index, N-1      \n\
                    slwi    %[X1], %[Result], 1                # obtain the double byte length            \n\
                    lhzx    %[X1], %[X_array], %[X1]           # fetch biggest X_array, i.e. X_array[N-1] \n\
                    cmpw    cr0, %[X], %[X1]                   # check if Xin >= X_array[N-1]             \n\
                    bge     cr0, L5F_%=                        # fetch Val_array[n] and exit              \n\
                    sub     %[X1], %[X1], %[X0]                # X_array[N-1] - X_array[0]                \n\
                    sub     %[Result], %[X], %[X0]             # Xin - X_array[0]                         \n\
                    mullw   %[Result], %[Result], %[N]         # (Xin - X_array[0] ) * N                  \n\
                    divwu   %[Result], %[Result], %[X1]        # calculate approx index and call it as n  \n\
                    slwi    %[X1], %[Result], 1                # obtain the double byte length            \n\
                    lhzux   %[X1], %[X_array], %[X1]           # fetch X_array[n]                         \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n]               \n\
                    blt     L3F_%=                             # jump if lesser                           \n\
                    beq     L5F_%=                             # fetch Val_array[n] and exit              \n\
            L1B_%=:                                            # perform forward linear search            \n\
                    mr      %[X0], %[X1]                       # assign X_array[n] to X0                  \n\
                    lhzu    %[X1], 2(%[X_array])               # fetch X_array[n+1]                       \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n+1]             \n\
                    blt     cr0, L4F_%=                        # branch out if it is lesser               \n\
                    addi    %[Result], %[Result], 1            # increment the index, n                   \n\
                    bgt     cr0, L1B_%=                        # loop through till it is greater          \n\
                    b       L5F_%=                             # fetch Val_array[n] and exit              \n\
            L2B_%=:                                            # perform backward linear search           \n\
                    mr      %[X1], %[X0]                       # assign X_array[n+1] to X1                \n\
            L3F_%=: subi    %[Result], %[Result], 1            # decrement the index, n                   \n\
                    lhzu    %[X0], -2(%[X_array])              # fetch X_array[n-1]                       \n\
                    cmpw    cr0, %[X], %[X0]                   # compare Xin and X_array[n-1]             \n\
                    blt     cr0, L2B_%=                        # loop through till it is lesser           \n\
                    beq     cr0, L5F_%=                        # fetch Val_array[n] and exit              \n\
            L4F_%=:                                                                                       \n\
                    sub     %[X_array], %[X1], %[X0]           # calculate x[n+1] - x[n]                  \n\
                    sub     %[X0], %[X], %[X0]                 # calculate Xin - x[n]                     \n\
                    addi    %[X1], %[Result], 1                # prepare to fetch y[n+1]                  \n\
                    lbzx    %[Result], %[Val_array], %[Result] # fetch y[n]                               \n\
                    extsb   %[Result], %[Result]               # extend sign                              \n\
                    lbzx    %[X1], %[Val_array], %[X1]         # fetch y[n+1]                             \n\
                    extsb   %[X1], %[X1]                       # extend sign                              \n\
                    subf.   %[X1], %[Result], %[X1]            # calculate y[n+1] - y[n]                  \n\
                    beq     cr0, L6F_%=                        # exit if y[n+1] - y[n] is zero            \n\
                    slwi    %[X0], %[X0], 16                   # else scale Xin - x[n] by 65536           \n\
                    divwu   %[X0], %[X0], %[X_array]           # calculate the ratio                      \n\
                    addi    %[X_array], %[X0], 1               # round off factor calculation             \n\
                    iselgt  %[X0], %[X_array], %[X0]           # choose Round off factor for rising curve \n\
                    mullw   %[X0], %[X0], %[X1]                # multiply Ratio with y[n+1] - y[n]        \n\
                    srwi    %[X0], %[X0], 16                   # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X0]        # obtain the interpolated value            \n\
                    b       L6F_%=                             # and exit                                 \n\
            L5F_%=: lbzx    %[Result], %[Val_array], %[Result] # if equal return Val_array[n]             \n\
            L6F_%=:                                                                                       \n\
                     ": [Result] "=&b" (Result_s32), [X0] "=&b" (X0_u32), [X1] "=&b" (X1_u32), 
                        [X_array] "+b" (X_array)
                      : [Val_array] "b" (Val_array), [X] "b" (X_u32), [N] "b" (N_u32)
                      : "cc", "memory" );

    /* MISRA RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    /* MR12 RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    return (sint8)Result_s32;
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE uint16 rba_IfxMPCCommon_Prv_IntIpoCur_u16_u16_Inl(uint16 Xin, uint16 N, const uint16* X_array, 
                                                               const uint16* Val_array)
{
    uint32  Result_u32;
    uint32  X0_u32;    
    uint32  X1_u32;    

    uint32  X_u32 = (uint32)Xin;
    uint32  N_u32 = (uint32)N;
    
    asm volatile (" lhz     %[X0], 0(%[X_array])               # load X_array[0]                          \n\
                    cmpw    cr0, %[X], %[X0]                   # check if Xin <= X_array[0]               \n\
                    lhz     %[Result], 0(%[Val_array])         # if yes return Val_array[0]               \n\
                    ble     cr0, L6F_%=                        # and exit                                 \n\
                    subi    %[Result], %[N], 1                 # obtain the maximum array index, N-1      \n\
                    slwi    %[Result], %[Result], 1            # obtain the double byte length            \n\
                    lhzx    %[X1], %[X_array], %[Result]       # fetch biggest X_array, i.e. X_array[N-1] \n\
                    cmpw    cr0, %[X], %[X1]                   # check if Xin >= X_array[N-1]             \n\
                    bge     cr0, L5F_%=                        # fetch Val_array[n] and exit              \n\
                    sub     %[X1], %[X1], %[X0]                # X_array[N-1] - X_array[0]                \n\
                    sub     %[Result], %[X], %[X0]             # Xin - X_array[0]                         \n\
                    mullw   %[Result], %[Result], %[N]         # (Xin - X_array[0] ) * N                  \n\
                    divwu   %[Result], %[Result], %[X1]        # calculate approx index and call it as n  \n\
                    slwi    %[Result], %[Result], 1            # obtain the double byte length            \n\
                    lhzux   %[X1], %[X_array], %[Result]       # fetch X_array[n]                         \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n]               \n\
                    blt     L3F_%=                             # jump if lesser                           \n\
                    beq     L5F_%=                             # fetch Val_array[n] and exit              \n\
            L1B_%=:                                            # perform forward linear search            \n\
                    mr      %[X0], %[X1]                       # assign X_array[n] to X0                  \n\
                    lhzu    %[X1], 2(%[X_array])               # fetch X_array[n+1]                       \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n+1]             \n\
                    blt     cr0, L4F_%=                        # branch out if it is lesser               \n\
                    addi    %[Result], %[Result], 2            # increment the index, n                   \n\
                    bgt     cr0, L1B_%=                        # loop through till it is greater          \n\
                    b       L5F_%=                             # fetch Val_array[n] and exit              \n\
            L2B_%=:                                            # perform backward linear search           \n\
                    mr      %[X1], %[X0]                       # assign X_array[n+1] to X1                \n\
            L3F_%=: subi    %[Result], %[Result], 2            # decrement the index, n                   \n\
                    lhzu    %[X0], -2(%[X_array])              # fetch X_array[n-1]                       \n\
                    cmpw    cr0, %[X], %[X0]                   # compare Xin and X_array[n-1]             \n\
                    blt     cr0, L2B_%=                        # loop through till it is lesser           \n\
                    beq     cr0, L5F_%=                        # fetch Val_array[n] and exit              \n\
            L4F_%=:                                                                                       \n\
                    sub     %[X_array], %[X1], %[X0]           # Calculate x[n+1] - x[n]                  \n\
                    sub     %[X0], %[X], %[X0]                 # Calculate Xin - x[n]                     \n\
                    addi    %[X1], %[Result], 2                # prepare to fetch y[n+1]                  \n\
                    lhzx    %[Result], %[Val_array], %[Result] # fetch y[n]                               \n\
                    lhzx    %[X1], %[Val_array], %[X1]         # fetch y[n+1]                             \n\
                    subf.   %[X1], %[Result], %[X1]            # calculate y[n+1] - y[n]                  \n\
                    beq     cr0, L6F_%=                        # exit if y[n+1] - y[n] is zero            \n\
                    slwi    %[X0], %[X0], 16                   # else scale Xin - x[n] by 65536           \n\
                    divwu   %[X0], %[X0], %[X_array]           # calculate the ratio                      \n\
                    addi    %[X_array], %[X0], 1               # Round off factor calculation             \n\
                    iselgt  %[X0], %[X_array], %[X0]           # Choose Round off factor for rising curve \n\
                    mullw   %[X0], %[X0], %[X1]                # Multiply Ratio with y[n+1] - y[n]        \n\
                    srwi    %[X0], %[X0], 16                   # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X0]        # obtain the interpolated value            \n\
                    b       L6F_%=                             # and exit                                 \n\
            L5F_%=: lhzx    %[Result], %[Val_array], %[Result] # if equal return Val_array[n]             \n\
            L6F_%=:                                                                                       \n\
                     ": [Result] "=&b" (Result_u32), [X0] "=&b" (X0_u32), [X1] "=&b" (X1_u32), 
                        [X_array] "+b" (X_array)
                      : [Val_array] "b" (Val_array), [X] "b" (X_u32), [N] "b" (N_u32)
                      : "cc", "memory" );

    /* MISRA RULE 9.1 VIOLATION: Variable Result_u32 is set in assembler code. */
    /* MR12 RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    return (uint16)Result_u32;
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE uint8 rba_IfxMPCCommon_Prv_IntIpoCur_u16_u8_Inl(uint16 Xin, uint16 N, const uint16* X_array, 
                                                             const uint8* Val_array)
{
    uint32  Result_u32;
    uint32  X0_u32;    
    uint32  X1_u32;    
    
    uint32  X_u32 = (uint32)Xin;
    uint32  N_u32 = (uint32)N;

    asm volatile (" lhz     %[X0], 0(%[X_array])               # load X_array[0]                          \n\
                    cmpw    cr0, %[X], %[X0]                   # check if Xin <= X_array[0]               \n\
                    lbz     %[Result], 0(%[Val_array])         # if yes return Val_array[0]               \n\
                    ble     cr0, L6F_%=                        # and exit                                 \n\
                    subi    %[Result], %[N], 1                 # obtain the maximum array index, N-1      \n\
                    slwi    %[X1], %[Result], 1                # obtain the double byte length            \n\
                    lhzx    %[X1], %[X_array], %[X1]           # fetch biggest X_array, i.e. X_array[N-1] \n\
                    cmpw    cr0, %[X], %[X1]                   # check if Xin >= X_array[N-1]             \n\
                    bge     cr0, L5F_%=                        # fetch Val_array[n] and exit              \n\
                    sub     %[X1], %[X1], %[X0]                # X_array[N-1] - X_array[0]                \n\
                    sub     %[Result], %[X], %[X0]             # Xin - X_array[0]                         \n\
                    mullw   %[Result], %[Result], %[N]         # (Xin - X_array[0] ) * N                  \n\
                    divwu   %[Result], %[Result], %[X1]        # calculate approx index and call it as n  \n\
                    slwi    %[X1], %[Result], 1                # obtain the double byte length            \n\
                    lhzux   %[X1], %[X_array], %[X1]           # fetch X_array[n]                         \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n]               \n\
                    blt     L3F_%=                             # jump if lesser                           \n\
                    beq     L5F_%=                             # fetch Val_array[n] and exit              \n\
            L1B_%=:                                            # perform forward linear search            \n\
                    mr      %[X0], %[X1]                       # assign X_array[n] to X0                  \n\
                    lhzu    %[X1], 2(%[X_array])               # fetch X_array[n+1]                       \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n+1]             \n\
                    blt     cr0, L4F_%=                        # branch out if it is lesser               \n\
                    addi    %[Result], %[Result], 1            # increment the index, n                   \n\
                    bgt     cr0, L1B_%=                        # loop through till it is greater          \n\
                    b       L5F_%=                             # fetch Val_array[n] and exit              \n\
            L2B_%=:                                            # perform backward linear search           \n\
                    mr      %[X1], %[X0]                       # assign X_array[n+1] to X1                \n\
            L3F_%=: subi    %[Result], %[Result], 1            # decrement the index, n                   \n\
                    lhzu    %[X0], -2(%[X_array])              # fetch X_array[n-1]                       \n\
                    cmpw    cr0, %[X], %[X0]                   # compare Xin and X_array[n-1]             \n\
                    blt     cr0, L2B_%=                        # loop through till it is lesser           \n\
                    beq     cr0, L5F_%=                        # fetch Val_array[n] and exit              \n\
            L4F_%=:                                                                                       \n\
                    sub     %[X_array], %[X1], %[X0]           # calculate x[n+1] - x[n]                  \n\
                    sub     %[X0], %[X], %[X0]                 # calculate Xin - x[n]                     \n\
                    addi    %[X1], %[Result], 1                # prepare to fetch y[n+1]                  \n\
                    lbzx    %[Result], %[Val_array], %[Result] # fetch y[n]                               \n\
                    lbzx    %[X1], %[Val_array], %[X1]         # fetch y[n+1]                             \n\
                    subf.   %[X1], %[Result], %[X1]            # calculate y[n+1] - y[n]                  \n\
                    beq     cr0, L6F_%=                        # exit if y[n+1] - y[n] is zero            \n\
                    slwi    %[X0], %[X0], 16                   # else scale Xin - x[n] by 65536           \n\
                    divwu   %[X0], %[X0], %[X_array]           # calculate the ratio                      \n\
                    addi    %[X_array], %[X0], 1               # round off factor calculation             \n\
                    iselgt  %[X0], %[X_array], %[X0]           # choose Round off factor for rising curve \n\
                    mullw   %[X0], %[X0], %[X1]                # multiply Ratio with y[n+1] - y[n]        \n\
                    srwi    %[X0], %[X0], 16                   # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X0]        # obtain the interpolated value            \n\
                    b       L6F_%=                             # and exit                                 \n\
            L5F_%=: lbzx    %[Result], %[Val_array], %[Result] # if equal return Val_array[n]             \n\
            L6F_%=:                                                                                       \n\
                     ": [Result] "=&b" (Result_u32), [X0] "=&b" (X0_u32), [X1] "=&b" (X1_u32),
                        [X_array] "+b" (X_array)
                      : [Val_array] "b" (Val_array), [X] "b" (X_u32), [N] "b" (N_u32)
                      : "cc", "memory" );

    /* MISRA RULE 9.1 VIOLATION: Variable Result_u32 is set in assembler code. */
    /* MR12 RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    return (uint8)Result_u32;
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE sint16 rba_IfxMPCCommon_Prv_IntIpoCur_u8_s16_Inl(uint8 Xin, uint8 N, const uint8* X_array, 
                                                              const sint16* Val_array)
{
    sint32  Result_s32;         
    uint32  X0_u32;             
    uint32  X1_u32;             
    
    uint32  X_u32 = (uint32)Xin;
    uint32  N_u32 = (uint32)N;

    asm volatile (" lbz     %[X0], 0(%[X_array])               # load X_array[0]                          \n\
                    cmpw    cr0, %[X], %[X0]                   # check if Xin <= X_array[0]               \n\
                    lha     %[Result], 0(%[Val_array])         # if yes return Val_array[0]               \n\
                    ble     cr0, L6F_%=                        # and exit                                 \n\
                    subi    %[Result], %[N], 1                 # obtain the maximum array index, N-1      \n\
                    lbzx    %[X1], %[X_array], %[Result]       # fetch biggest X_array, i.e. X_array[N-1] \n\
                    slwi    %[Result], %[Result], 1            # obtain the double byte length            \n\
                    cmpw    cr0, %[X], %[X1]                   # check if Xin >= X_array[N-1]             \n\
                    bge     cr0, L5F_%=                        # fetch Val_array[n] and exit              \n\
                    sub     %[X1], %[X1], %[X0]                # X_array[N-1] - X_array[0]                \n\
                    sub     %[Result], %[X], %[X0]             # Xin - X_array[0]                         \n\
                    mullw   %[Result], %[Result], %[N]         # (Xin - X_array[0] ) * N                  \n\
                    divwu   %[X1], %[Result], %[X1]            # calculate approx index and call it as n  \n\
                    slwi    %[Result], %[X1], 1                # obtain the double byte length            \n\
                    lbzux   %[X1], %[X_array], %[X1]           # fetch X_array[n]                         \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n]               \n\
                    blt     L3F_%=                             # jump if lesser                           \n\
                    beq     L5F_%=                             # fetch Val_array[n] and exit              \n\
            L1B_%=:                                            # perform forward linear search            \n\
                    mr      %[X0], %[X1]                       # assign X_array[n] to X0                  \n\
                    lbzu    %[X1], 1(%[X_array])               # fetch X_array[n+1]                       \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n+1]             \n\
                    blt     cr0, L4F_%=                        # branch out if it is lesser               \n\
                    addi    %[Result], %[Result], 2            # increment the index, n                   \n\
                    bgt     cr0, L1B_%=                        # loop through till it is greater          \n\
                    b       L5F_%=                             # fetch Val_array[n] and exit              \n\
            L2B_%=:                                            # perform backward linear search           \n\
                    mr      %[X1], %[X0]                       # assign X_array[n+1] to X1                \n\
            L3F_%=: subi    %[Result], %[Result], 2            # decrement the index, n                   \n\
                    lbzu    %[X0], -1(%[X_array])              # fetch X_array[n-1]                       \n\
                    cmpw    cr0, %[X], %[X0]                   # compare Xin and X_array[n-1]             \n\
                    blt     cr0, L2B_%=                        # loop through till it is lesser           \n\
                    beq     cr0, L5F_%=                        # fetch Val_array[n] and exit              \n\
            L4F_%=:                                                                                       \n\
                    sub     %[X_array], %[X1], %[X0]           # calculate x[n+1] - x[n]                  \n\
                    sub     %[X0], %[X], %[X0]                 # calculate Xin - x[n]                     \n\
                    addi    %[X1], %[Result], 2                # prepare to fetch y[n+1]                  \n\
                    lhax    %[Result], %[Val_array], %[Result] # fetch y[n]                               \n\
                    lhax    %[X1], %[Val_array], %[X1]         # fetch y[n+1]                             \n\
                    subf.   %[X1], %[Result], %[X1]            # calculate y[n+1] - y[n]                  \n\
                    beq     cr0, L6F_%=                        # exit if y[n+1] - y[n] is zero            \n\
                    slwi    %[X0], %[X0], 16                   # else scale Xin - x[n] by 65536           \n\
                    divwu   %[X0], %[X0], %[X_array]           # calculate the ratio                      \n\
                    addi    %[X_array], %[X0], 1               # round off factor calculation             \n\
                    iselgt  %[X0], %[X_array], %[X0]           # choose Round off factor for rising curve \n\
                    mullw   %[X0], %[X0], %[X1]                # multiply Ratio with y[n+1] - y[n]        \n\
                    srwi    %[X0], %[X0], 16                   # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X0]        # obtain the interpolated value            \n\
                    b       L6F_%=                             # and exit                                 \n\
            L5F_%=: lhax    %[Result], %[Val_array], %[Result] # if equal return Val_array[n]             \n\
            L6F_%=:                                                                                       \n\
                     ": [Result] "=&b" (Result_s32), [X0] "=&b" (X0_u32), [X1] "=&b" (X1_u32), 
                        [X_array] "+b" (X_array)
                      : [Val_array] "b" (Val_array), [X]  "b" (X_u32), [N] "b" (N_u32)
                      : "cc", "memory" );

    /* MISRA RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    /* MR12 RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    return (sint16)Result_s32;
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE sint8 rba_IfxMPCCommon_Prv_IntIpoCur_u8_s8_Inl(uint8 Xin, uint8 N, const uint8* X_array, 
                                                            const sint8* Val_array)
{
    sint32  Result_s32;         
    uint32  X0_u32;             
    uint32  X1_u32;             
    
    uint32  X_u32 = (uint32)Xin;
    uint32  N_u32 = (uint32)N;

    asm volatile (" lbz     %[X0], 0(%[X_array])               # load X_array[0]                          \n\
                    cmpw    cr0, %[X], %[X0]                   # check if Xin <= X_array[0]                \n\
                    lbz     %[Result], 0(%[Val_array])         # if yes return Val_array[0]                 \n\
                    ble     cr0, L6F_%=                        # and exit                              \n\
                    subi    %[Result], %[N], 1                 # obtain the maximum array index, N-1      \n\
                    lbzx    %[X1], %[X_array], %[Result]       # fetch biggest X_array, i.e. X_array[N-1] \n\
                    cmpw    cr0, %[X], %[X1]                   # check if Xin >= X_array[N-1]              \n\
                    bge     cr0, L5F_%=                        # if yes continue searching                \n\
                    sub     %[X1], %[X1], %[X0]                # X_array[N-1] - X_array[0]                \n\
                    sub     %[Result], %[X], %[X0]             # Xin - X_array[0]                         \n\
                    mullw   %[Result], %[Result], %[N]         # (Xin - X_array[0] ) * N                  \n\
                    divwu   %[Result], %[Result], %[X1]        # calculate approx index and call it as n  \n\
                    lbzux   %[X1], %[X_array], %[Result]       # fetch X_array[n]                         \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n]               \n\
                    blt     L3F_%=                             # jump if lesser                           \n\
                    beq     L5F_%=                             # fetch Val_array[n] and exit              \n\
            L1B_%=:                                            # perform forward linear search            \n\
                    mr      %[X0], %[X1]                       # assign X_array[n] to X0                  \n\
                    lbzu    %[X1], 1(%[X_array])               # fetch X_array[n+1]                       \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n+1]             \n\
                    blt     cr0, L4F_%=                        # branch out if it is lesser               \n\
                    addi    %[Result], %[Result], 1            # increment the index, n                   \n\
                    bgt     cr0, L1B_%=                        # loop through till it is greater          \n\
                    b       L5F_%=                             # fetch Val_array[n] and exit              \n\
            L2B_%=:                                            # perform backward linear search           \n\
                    mr      %[X1], %[X0]                       # assign X_array[n+1] to X1                \n\
            L3F_%=: subi    %[Result], %[Result], 1            # decrement the index, n                   \n\
                    lbzu    %[X0], -1(%[X_array])              # fetch X_array[n-1]                       \n\
                    cmpw    cr0, %[X], %[X0]                   # compare Xin and X_array[n-1]             \n\
                    blt     cr0, L2B_%=                        # loop through till it is lesser           \n\
                    beq     cr0, L5F_%=                        # fetch Val_array[n] and exit              \n\
            L4F_%=:                                                                                       \n\
                    sub     %[X_array], %[X1], %[X0]           # calculate x[n+1] - x[n]                  \n\
                    sub     %[X0], %[X], %[X0]                 # calculate Xin - x[n]                     \n\
                    addi    %[X1], %[Result], 1                # prepare to fetch y[n+1]                  \n\
                    lbzx    %[Result], %[Val_array], %[Result] # fetch y[n]                               \n\
                    extsb   %[Result], %[Result]               # extend sign                              \n\
                    lbzx    %[X1], %[Val_array], %[X1]         # fetch y[n+1]                             \n\
                    extsb   %[X1], %[X1]                       # extend sign                              \n\
                    subf.   %[X1], %[Result], %[X1]            # calculate y[n+1] - y[n]                  \n\
                    beq     cr0, L6F_%=                        # exit if y[n+1] - y[n] is zero            \n\
                    slwi    %[X0], %[X0], 16                   # else scale Xin - x[n] by 65536           \n\
                    divwu   %[X0], %[X0], %[X_array]           # calculate the ratio                      \n\
                    addi    %[X_array], %[X0], 1               # round off factor calculation             \n\
                    iselgt  %[X0], %[X_array], %[X0]           # choose Round off factor for rising curve \n\
                    mullw   %[X0], %[X0], %[X1]                # multiply Ratio with y[n+1] - y[n]        \n\
                    srwi    %[X0], %[X0], 16                   # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X0]        # obtain the interpolated value            \n\
                    b       L6F_%=                             # and exit                                 \n\
            L5F_%=: lbzx    %[Result], %[Val_array], %[Result] # if equal return Val_array[n]             \n\
            L6F_%=:                                                                                       \n\
                     ": [Result] "=&b" (Result_s32), [X0] "=&b" (X0_u32), [X1] "=&b" (X1_u32), 
                        [X_array] "+b" (X_array)
                      : [Val_array] "b" (Val_array), [X] "b" (X_u32), [N] "b" (N_u32)
                      : "cc", "memory" );

    /* MISRA RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    /* MR12 RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    return (sint8)Result_s32;
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE uint16 rba_IfxMPCCommon_Prv_IntIpoCur_u8_u16_Inl(uint8 Xin, uint8 N, const uint8* X_array, 
                                                              const uint16* Val_array)
{
    uint32  Result_u32;         
    uint32  X0_u32;             
    uint32  X1_u32;             
    
    uint32  X_u32 = (uint32)Xin;
    uint32  N_u32 = (uint32)N;
    
    asm volatile (" lbz     %[X0], 0(%[X_array])               # load X_array[0]                          \n\
                    cmpw    cr0, %[X], %[X0]                   # check if Xin <= X_array[0]               \n\
                    lhz     %[Result], 0(%[Val_array])         # if yes return Val_array[0]               \n\
                    ble     cr0, L6F_%=                        # and exit                                 \n\
                    subi    %[Result], %[N], 1                 # obtain the maximum array index, N-1      \n\
                    lbzx    %[X1], %[X_array], %[Result]       # fetch biggest X_array, i.e. X_array[N-1] \n\
                    slwi    %[Result], %[Result], 1            # obtain the double byte length            \n\
                    cmpw    cr0, %[X], %[X1]                   # check if Xin >= X_array[N-1]             \n\
                    bge     cr0, L5F_%=                        # fetch Val_array[n] and exit              \n\
                    sub     %[X1], %[X1], %[X0]                # X_array[N-1] - X_array[0]                \n\
                    sub     %[Result], %[X], %[X0]             # Xin - X_array[0]                         \n\
                    mullw   %[Result], %[Result], %[N]         # (Xin - X_array[0] ) * N                  \n\
                    divwu   %[X1], %[Result], %[X1]            # calculate approx index and call it as n  \n\
                    slwi    %[Result], %[X1], 1                # obtain the double byte length            \n\
                    lbzux   %[X1], %[X_array], %[X1]           # fetch X_array[n]                         \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n]               \n\
                    blt     L3F_%=                             # jump if lesser                           \n\
                    beq     L5F_%=                             # fetch Val_array[n] and exit              \n\
            L1B_%=:                                            # perform forward linear search            \n\
                    mr      %[X0], %[X1]                       # assign X_array[n] to X0                  \n\
                    lbzu    %[X1], 1(%[X_array])               # fetch X_array[n+1]                       \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n+1]             \n\
                    blt     cr0, L4F_%=                        # branch out if it is lesser               \n\
                    addi    %[Result], %[Result], 2            # increment the index, n                   \n\
                    bgt     cr0, L1B_%=                        # loop through till it is greater          \n\
                    b       L5F_%=                             # fetch Val_array[n] and exit              \n\
            L2B_%=:                                            # perform backward linear search           \n\
                    mr      %[X1], %[X0]                       # assign X_array[n+1] to X1                \n\
            L3F_%=: subi    %[Result], %[Result], 2            # decrement the index, n                   \n\
                    lbzu    %[X0], -1(%[X_array])              # fetch X_array[n-1]                       \n\
                    cmpw    cr0, %[X], %[X0]                   # compare Xin and X_array[n-1]             \n\
                    blt     cr0, L2B_%=                        # loop through till it is lesser           \n\
                    beq     cr0, L5F_%=                        # fetch Val_array[n] and exit              \n\
            L4F_%=:                                                                                       \n\
                    sub     %[X_array], %[X1], %[X0]           # calculate x[n+1] - x[n]                  \n\
                    sub     %[X0], %[X], %[X0]                 # calculate Xin - x[n]                     \n\
                    addi    %[X1], %[Result], 2                # prepare to fetch y[n+1]                  \n\
                    lhzx    %[Result], %[Val_array], %[Result] # fetch y[n]                               \n\
                    lhzx    %[X1], %[Val_array], %[X1]         # fetch y[n+1]                             \n\
                    subf.   %[X1], %[Result], %[X1]            # calculate y[n+1] - y[n]                  \n\
                    beq     cr0, L6F_%=                        # exit if y[n+1] - y[n] is zero            \n\
                    slwi    %[X0], %[X0], 16                   # else scale Xin - x[n] by 65536           \n\
                    divwu   %[X0], %[X0], %[X_array]           # calculate the ratio                      \n\
                    addi    %[X_array], %[X0], 1               # round off factor calculation             \n\
                    iselgt  %[X0], %[X_array], %[X0]           # choose Round off factor for rising curve \n\
                    mullw   %[X0], %[X0], %[X1]                # multiply Ratio with y[n+1] - y[n]        \n\
                    srwi    %[X0], %[X0], 16                   # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X0]        # obtain the interpolated value            \n\
                    b       L6F_%=                             # and exit                                 \n\
            L5F_%=: lhzx    %[Result], %[Val_array], %[Result] # if equal return Val_array[n]             \n\
            L6F_%=:                                                                                       \n\
                     ": [Result] "=&b" (Result_u32), [X0] "=&b" (X0_u32), [X1] "=&b" (X1_u32), 
                        [X_array] "+b" (X_array)
                      : [Val_array] "b" (Val_array), [X] "b" (X_u32), [N] "b" (N_u32)
                      : "cc", "memory" );

    /* MISRA RULE 9.1 VIOLATION: Variable Result_u32 is set in assembler code. */
    /* MR12 RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    return (uint16)Result_u32;
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE uint8 rba_IfxMPCCommon_Prv_IntIpoCur_u8_u8_Inl(uint8 Xin, uint8 N, const uint8* X_array, 
                                                            const uint8* Val_array)
{
    uint32  Result_u32;         
    uint32  X0_u32;             
    uint32  X1_u32;             
    
    uint32  X_u32 = (uint32)Xin;
    uint32  N_u32 = (uint32)N;

    asm volatile (" lbz     %[X0], 0(%[X_array])               # load X_array[0]                          \n\
                    cmpw    cr0, %[X], %[X0]                   # check if Xin > X_array[0]                \n\
                    lbz     %[Result], 0(%[Val_array])         # else return Val_array[0]                 \n\
                    ble     cr0, L6F_%=                        # if yes then make a jump                  \n\
                    subi    %[Result], %[N], 1                 # obtain the maximum array index, N-1      \n\
                    lbzx    %[X1], %[X_array], %[Result]       # fetch biggest X_array, i.e. X_array[N-1] \n\
                    cmpw    cr0, %[X], %[X1]                   # check if Xin < X_array[N-1]              \n\
                    bge     cr0, L5F_%=                        # if yes continue searching                \n\
                    sub     %[X1], %[X1], %[X0]                # X_array[N-1] - X_array[0]                \n\
                    sub     %[Result], %[X], %[X0]             # Xin - X_array[0]                         \n\
                    mullw   %[Result], %[Result], %[N]         # (Xin - X_array[0] ) * N                  \n\
                    divwu   %[Result], %[Result], %[X1]        # calculate approx index and call it as n  \n\
                    lbzux   %[X1], %[X_array], %[Result]       # fetch X_array[n]                         \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n]               \n\
                    blt     L3F_%=                             # jump if lesser                           \n\
                    beq     L5F_%=                             # and exit                                 \n\
            L1B_%=:                                            # perform forward linear search            \n\
                    mr      %[X0], %[X1]                       # assign X_array[n] to X0                  \n\
                    lbzu    %[X1], 1(%[X_array])               # fetch X_array[n+1]                       \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n+1]             \n\
                    blt     cr0, L4F_%=                        # branch out if it is lesser               \n\
                    addi    %[Result], %[Result], 1            # increment the index, n                   \n\
                    bgt     cr0, L1B_%=                        # loop through till it is greater          \n\
                    b       L5F_%=                             # and exit                                 \n\
            L2B_%=:                                            # perform backward linear search           \n\
                    mr      %[X1], %[X0]                       # assign X_array[n+1] to X1                \n\
            L3F_%=: subi    %[Result], %[Result], 1            # decrement the index, n                   \n\
                    lbzu    %[X0], -1(%[X_array])              # fetch X_array[n-1]                       \n\
                    cmpw    cr0, %[X], %[X0]                   # compare Xin and X_array[n-1]             \n\
                    blt     cr0, L2B_%=                        # loop through till it is lesser           \n\
                    beq     cr0, L5F_%=                        # branch out if it is greater              \n\
            L4F_%=:                                                                                       \n\
                    sub     %[X_array], %[X1], %[X0]           # calculate x[n+1] - x[n]                  \n\
                    sub     %[X0], %[X], %[X0]                 # calculate Xin - x[n]                     \n\
                    addi    %[X1], %[Result], 1                # prepare to fetch y[n+1]                  \n\
                    lbzx    %[Result], %[Val_array], %[Result] # fetch y[n]                               \n\
                    lbzx    %[X1], %[Val_array], %[X1]         # fetch y[n+1]                             \n\
                    subf.   %[X1], %[Result], %[X1]            # calculate y[n+1] - y[n]                  \n\
                    beq     cr0, L6F_%=                        # exit if y[n+1] - y[n] is zero            \n\
                    slwi    %[X0], %[X0], 16                   # else scale Xin - x[n] by 65536           \n\
                    divwu   %[X0], %[X0], %[X_array]           # calculate the ratio                      \n\
                    addi    %[X_array], %[X0], 1               # round off factor calculation             \n\
                    iselgt  %[X0], %[X_array], %[X0]           # choose Round off factor for rising curve \n\
                    mullw   %[X0], %[X0], %[X1]                # multiply Ratio with y[n+1] - y[n]        \n\
                    srwi    %[X0], %[X0], 16                   # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X0]        # obtain the interpolated value            \n\
                    b       L6F_%=                             # and exit                                 \n\
            L5F_%=: lbzx    %[Result], %[Val_array], %[Result] # if equal return Val_array[n]             \n\
            L6F_%=:                                                                                       \n\
                     ": [Result] "=&b" (Result_u32), [X0] "=&b" (X0_u32), [X1] "=&b" (X1_u32),
                        [X_array] "+b" (X_array)
                      : [Val_array] "b" (Val_array), [X] "b" (X_u32), [N] "b" (N_u32)
                      : "cc", "memory" );

    /* MISRA RULE 9.1 VIOLATION: Variable Result_u32 is set in assembler code. */
    /* MR12 RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    return (uint8)Result_u32;
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE sint16 rba_IfxMPCCommon_Prv_IntIpoMap_s16s16_s16_Inl(sint16 Xin, sint16 Yin, sint16 Nx, sint16 Ny, 
                                                                  const sint16* X_array, const sint16* Y_array, 
                                                                  const sint16* Val_array)
{
    uint32  X0_u32;     
    uint32  X1_u32;     
    uint32  Y0_u32;     
    uint32  Y1_u32;     
    uint32  temp_u32;   
    uint32  Address_u32;
    sint32  Result_s32; 

    sint32  X_s32 = (sint32)Xin;
    sint32  Y_s32 = (sint32)Yin;
    sint32  Nx_s32 = (sint32)Nx;
    sint32  Ny_s32 = (sint32)Ny;

    asm volatile (" lha     %[X0], 0(%[X_array])               # load X_array[0]                          \n\
                    cmpw    cr0, %[X], %[X0]                   # check if Xin <= X_array[0]               \n\
                    li      %[A], 0                            # make indexX as zero                      \n\
                    li      %[t], 0                            # reset the flag for special cases         \n\
                    ble     cr0, L10F_%=                       # if yes then make a jump                  \n\
                    subi    %[Y0], %[Nx], 1                    # obtain the maximum array index, Nx-1     \n\
                    slwi    %[A], %[Y0], 1                     # obtain the double byte length            \n\
                    lhax    %[X1], %[X_array], %[A]            # fetch biggest X_array, i.e. X_array[Nx-1]\n\
                    cmpw    cr0, %[X], %[X1]                   # check if Xin >= X_array[Nx-1]            \n\
                    bge     cr0, L9F_%=                        # if yes then make a jump                  \n\
                    sub     %[X1], %[X1], %[X0]                # X_array[Nx-1] - X_array[0]               \n\
                    sub     %[A], %[X], %[X0]                  # Xin - X_array[0]                         \n\
                    mullw   %[A], %[A], %[Nx]                  # (Xin - X_array[0] ) * Nx                 \n\
                    divwu   %[A], %[A], %[X1]                  # calculate approx index and call it as n  \n\
                    slwi    %[A], %[A], 1                      # obtain the double byte length            \n\
                    lhaux   %[X1], %[X_array], %[A]            # fetch X_array[n]                         \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n]               \n\
                    blt     L3F_%=                             # jump if lesser                           \n\
                    beq     L9F_%=                             # jump to search Yin in Y-array            \n\
            L1B_%=:                                            # perform forward linear search            \n\
                    mr      %[X0], %[X1]                       # assign X_array[n] to X0                  \n\
                    lhau    %[X1], 2(%[X_array])               # fetch X_array[n+1]                       \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n+1]             \n\
                    blt     cr0, L7F_%=                        # branch out if it is lesser               \n\
                    addi    %[A], %[A], 2                      # increment n to find indexX               \n\
                    bgt     cr0, L1B_%=                        # loop through till it is greater          \n\
                    beq     L9F_%=                             # jump to search Yin in Y-array            \n\
            L2B_%=:                                            # perform backward linear search           \n\
                    mr      %[X1], %[X0]                       # assign X_array[n+1] to X1                \n\
            L3F_%=: subi    %[A], %[A], 2                      # decrement n to find indexX               \n\
                    lhau    %[X0], -2(%[X_array])              # fetch X_array[n-1]                       \n\
                    cmpw    cr0, %[X], %[X0]                   # compare Xin and X_array[n-1]             \n\
                    blt     L2B_%=                             # loop through till it is lesser           \n\
            L7F_%=:                                                                                       \n\
                    sub     %[X1], %[X1], %[X0]                # dx10=X_array[indexX+1] - X_array[indexX] \n\
                    sub     %[t], %[X], %[X0]                  # find dX = Xin - X_array[indexX]          \n\
            L9F_%=: mullw   %[A], %[A], %[Ny]                  # calculate indexX * Ny                    \n\
            L10F_%=:lha     %[Y0], 0(%[Y_array])               # load Y_array[0]                          \n\
                    cmpw    cr0, %[Y], %[Y0]                   # check if Yin <= Y_array[0]               \n\
                    ble     cr0, L90F_%=                       # if yes then make a jump                  \n\
                    subi    %[Result], %[Ny], 1                # obtain the maximum array index, Ny-1     \n\
                    slwi    %[Result], %[Result], 1            # obtain the double byte length            \n\
                    lhax    %[Y1], %[Y_array], %[Result]       # fetch biggest Y_array, i.e. Y_array[Ny-1]\n\
                    cmpw    cr0, %[Y], %[Y1]                   # check if Yin < Y_array[Ny-1]             \n\
                    blt     cr0, L12F_%=                       # if yes continue searching                \n\
                    add     %[A], %[A], %[Result]              # calculate BaseIndex                      \n\
                    b       L90F_%=                            # make a jump to find the result           \n\
            L12F_%=:                                                                                      \n\
                    sub     %[Y1], %[Y1], %[Y0]                # Y_array[Ny-1] - Y_array[0]               \n\
                    sub     %[Result], %[Y], %[Y0]             # Yin - Y_array[0]                         \n\
                    mullw   %[Result], %[Result], %[Ny]        # (Yin - Y_array[0] ) * Ny                 \n\
                    divwu   %[Result], %[Result], %[Y1]        # calculate approx index and call it as n  \n\
                    slwi    %[Result], %[Result], 1            # obtain the double byte length            \n\
                    lhaux   %[Y1], %[Y_array], %[Result]       # fetch Y_array[n]                         \n\
                    add     %[A], %[A], %[Result]              # calculate BaseIndex                      \n\
                    cmpw    cr0, %[Y], %[Y1]                   # compare Yin and Y_array[n]               \n\
                    blt     cr0, L13F_%=                       # jump if lesser                           \n\
                    beq     L90F_%=                            # jump if equal                            \n\
            L15B_%=:                                           # perform forward linear search            \n\
                    mr      %[Y0], %[Y1]                       # assign Y_array[n] to Y0                  \n\
                    lhau    %[Y1], 2(%[Y_array])               # fetch Y_array[n+1]                       \n\
                    cmpw    cr0, %[Y], %[Y1]                   # compare Yin and Y_array[n+1]             \n\
                    blt     cr0, L17F_%=                       # branch out if it is lesser               \n\
                    addi    %[A], %[A], 2                      # increment n to find indexY               \n\
                    bgt     cr0, L15B_%=                       # loop through till it is greater          \n\
                    beq     cr0, L90F_%=                       # jump if equal                            \n\
            L13B_%=:                                           # perform backward linear search           \n\
                    mr      %[Y1], %[Y0]                       # assign Y_array[n+1] to Y1                \n\
            L13F_%=:subi    %[A], %[A], 2                      # decrement n to find indexY               \n\
                    lhau    %[Y0], -2(%[Y_array])              # fetch Y_array[n-1]                       \n\
                    cmpw    cr0, %[Y], %[Y0]                   # compare Yin and Y_array[n-1]             \n\
                    blt     cr0, L13B_%=                       # loop through till it is lesser           \n\
                    beq     L90F_%=                            # branch out if it is equal                \n\
            L17F_%=:                                           # LowerX calculation                       \n\
                    sub     %[Y1], %[Y1], %[Y0]                # dY10=Y_array[indexY+1] - Y_array[indexY] \n\
                    subf    %[Y0], %[Y0], %[Y]                 # find dY = Yin - Y_array[indexY]          \n\
                    slwi    %[Y0], %[Y0], 16                   # scale dY by 65536                        \n\
                    divwu   %[Y0], %[Y0], %[Y1]                # RatioY = dY / dY10                       \n\
                    addi    %[Y1], %[Y0], 1                    # Round off factor calculation for RatioY  \n\
                    lhaux   %[Result], %[Val_array], %[A]      # LowerY = Val_array[BaseIndex]            \n\
                    lha     %[A], 2(%[Val_array])              # UpperY = Val_array[BaseIndex+1]          \n\
                    subf.   %[A], %[Result], %[A]              # UpperY - LowerY                          \n\
                    beq     cr0, L18F_%=                       # if equal LowerX = LowerY                 \n\
                    iselgt  %[X_array], %[Y1], %[Y0]           # choose Round off factor for rising curve \n\
                    mullw   %[X_array], %[X_array], %[A]       # (UpperY - LowerY) * RatioY               \n\
                    srwi    %[X_array], %[X_array], 16         # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X_array]   # LowerX=LowerY + (UpperY-LowerY) * RatioY \n\
                    extsh   %[Result], %[Result]               # extend sign                              \n\
            L18F_%=:                                                                                      \n\
                    cmpwi   cr0, %[t], 0                       # check if flag is reset                   \n\
                    beq     cr0, L99F_%=                       # exit if yes since RatioX will be zero    \n\
                    slwi    %[X_array], %[Ny], 1               # obtain the double byte length of Ny      \n\
                    lhaux   %[Nx], %[Val_array], %[X_array]    # LowerY = Val_array[BaseIndex + Ny]       \n\
                    lha     %[Ny], 2(%[Val_array])             # UpperY = Val_array[BaseIndex + Ny + 1]   \n\
                    subf.   %[Ny], %[Nx], %[Ny]                # UpperY - LowerY                          \n\
                    beq     cr0, L19F_%=                       # if equal UpperX = LowerY                 \n\
                    iselgt  %[X_array], %[Y1], %[Y0]           # choose Round off factor for rising curve \n\
                    mullw   %[X_array], %[X_array], %[Ny]      # (UpperY - LowerY) * RatioY               \n\
                    srwi    %[X_array], %[X_array], 16         # unscale by 65536                         \n\
                    add     %[Nx], %[Nx], %[X_array]           # UpperX=LowerY + (UpperY-LowerY) * RatioY \n\
                    extsh   %[Nx], %[Nx]                       # extend sign                              \n\
            L19F_%=:                                                                                      \n\
                    subf.   %[A], %[Result], %[Nx]             # UpperX - LowerX                          \n\
                    beq     cr0, L99F_%=                       # if zero then Result = LowerX             \n\
                    b       L95F_%=                            # else find LowerX+(UpperX-LowerX)*RatioX  \n\
            L90F_%=:                                           # calculate Result                         \n\
                    lhaux   %[Result], %[Val_array], %[A]      # Result = Val_array[BaseIndex]            \n\
                    cmpwi   cr0, %[t], 0                       # check if flag is zero                    \n\
                    beq     cr0, L99F_%=                       # if yes then exit                         \n\
                                                    # else RatioY=0 && Y_array[0] <= Yin <= Y_array[Ny-1] \n\
                    slwi    %[Ny], %[Ny], 1                    # obtain the double byte length of Ny      \n\
                    lhax    %[A], %[Val_array], %[Ny]          # Z1=Val_array[BaseIndex+Ny]               \n\
                    subf.   %[A], %[Result], %[A]              # dX = Z1 - Result                         \n\
                    beq     cr0, L99F_%=                       # exit if dX=0                             \n\
            L95F_%=:slwi    %[X], %[t], 16                     # scale dX by 65536                        \n\
                    divwu   %[X], %[X], %[X1]                  # RatioX = dX / dX10                       \n\
                    addi    %[Y], %[X], 1                      # Round off factor calculation for RatioX  \n\
                    iselgt  %[X], %[Y], %[X]                   # choose Round off factor for rising curve \n\
                    mullw   %[X], %[X], %[A]                   # (UpperX - LowerX) * RatioX               \n\
                    srwi    %[X], %[X], 16                     # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X]         # Result=UpperX + (UpperX-LowerX) * RatioX \n\
            L99F_%=:                                                                                      \n\
                     ": [X0] "=b" (X0_u32), [X1] "=b" (X1_u32),
                        [Y0] "=b" (Y0_u32), [Y1] "=b" (Y1_u32), [t] "=b" (temp_u32),
                        [A] "=b" (Address_u32), [Result] "=b" (Result_s32),
                        [X_array] "+b" (X_array), [Y_array] "+b" (Y_array), [Val_array] "+b" (Val_array), 
                        [X] "+b" (X_s32), [Y] "+b" (Y_s32), [Nx] "+b" (Nx_s32), [Ny] "+b" (Ny_s32)
                      : 
                      : "cc", "memory" );

    /* MISRA RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    /* MR12 RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    return (sint16)Result_s32;
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE sint8 rba_IfxMPCCommon_Prv_IntIpoMap_s16s16_s8_Inl(sint16 Xin, sint16 Yin, sint16 Nx, sint16 Ny, 
                                                                const sint16* X_array, const sint16* Y_array, 
                                                                const sint8* Val_array)
{
    uint32  X0_u32;     
    uint32  X1_u32;     
    uint32  Y0_u32;     
    uint32  Y1_u32;     
    uint32  temp_u32;   
    uint32  Address_u32;
    sint32  Result_s32; 
    
    sint32  X_s32 = (sint32)Xin;
    sint32  Y_s32 = (sint32)Yin;
    sint32  Nx_s32 = (sint32)Nx;
    sint32  Ny_s32 = (sint32)Ny;

    asm volatile (" lha     %[X0], 0(%[X_array])               # load X_array[0]                          \n\
                    cmpw    cr0, %[X], %[X0]                   # check if Xin <= X_array[0]               \n\
                    li      %[A], 0                            # make indexX as zero                      \n\
                    li      %[t], 0                            # reset the flag for special cases         \n\
                    ble     cr0, L10F_%=                       # if yes then make a jump                  \n\
                    subi    %[A], %[Nx], 1                     # obtain the maximum array index, Nx-1     \n\
                    slwi    %[Y0], %[A], 1                     # obtain the double byte length            \n\
                    lhax    %[X1], %[X_array], %[Y0]           # fetch biggest X_array, i.e. X_array[Nx-1]\n\
                    cmpw    cr0, %[X], %[X1]                   # check if Xin >= X_array[Nx-1]            \n\
                    bge     cr0, L9F_%=                        # if yes then make a jump                  \n\
                    sub     %[X1], %[X1], %[X0]                # X_array[Nx-1] - X_array[0]               \n\
                    sub     %[A], %[X], %[X0]                  # Xin - X_array[0]                         \n\
                    mullw   %[A], %[A], %[Nx]                  # (Xin - X_array[0] ) * Nx                 \n\
                    divwu   %[A], %[A], %[X1]                  # calculate approx index and call it as n  \n\
                    slwi    %[Y0], %[A], 1                     # obtain the double byte length            \n\
                    lhaux   %[X1], %[X_array], %[Y0]           # fetch X_array[n]                         \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n]               \n\
                    blt     L3F_%=                             # jump if lesser                           \n\
                    beq     L9F_%=                             # jump to search Yin in Y-array            \n\
            L1B_%=:                                            # perform forward linear search            \n\
                    mr      %[X0], %[X1]                       # assign X_array[n] to X0                  \n\
                    lhau    %[X1], 2(%[X_array])               # fetch X_array[n+1]                       \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n+1]             \n\
                    blt     cr0, L7F_%=                        # branch out if it is lesser               \n\
                    addi    %[A], %[A], 1                      # increment n to find indexX               \n\
                    bgt     cr0, L1B_%=                        # loop through till it is greater          \n\
                    beq     L9F_%=                             # jump to search Yin in Y-array            \n\
            L2B_%=:                                            # perform backward linear search           \n\
                    mr      %[X1], %[X0]                       # assign X_array[n+1] to X1                \n\
            L3F_%=: subi    %[A], %[A], 1                      # decrement n to find indexX               \n\
                    lhau    %[X0], -2(%[X_array])              # fetch X_array[n-1]                       \n\
                    cmpw    cr0, %[X], %[X0]                   # compare Xin and X_array[n-1]             \n\
                    blt     L2B_%=                             # loop through till it is lesser           \n\
            L7F_%=:                                                                                       \n\
                    sub     %[X1], %[X1], %[X0]                # dx10=X_array[indexX+1] - X_array[indexX] \n\
                    sub     %[t], %[X], %[X0]                  # find dX = Xin - X_array[indexX]          \n\
            L9F_%=: mullw   %[A], %[A], %[Ny]                  # calculate indexX * Ny                    \n\
            L10F_%=:lha     %[Y0], 0(%[Y_array])               # load Y_array[0]                          \n\
                    cmpw    cr0, %[Y], %[Y0]                   # check if Yin <= Y_array[0]               \n\
                    ble     cr0, L90F_%=                       # if yes then make a jump                  \n\
                    subi    %[Result], %[Ny], 1                # obtain the maximum array index, Ny-1     \n\
                    slwi    %[X_array], %[Result], 1           # obtain the double byte length            \n\
                    lhax    %[Y1], %[Y_array], %[X_array]      # fetch biggest Y_array, i.e. Y_array[Ny-1]\n\
                    cmpw    cr0, %[Y], %[Y1]                   # check if Yin < Y_array[Ny-1]             \n\
                    blt     cr0, L12F_%=                       # if yes continue searching                \n\
                    add     %[A], %[A], %[Result]              # calculate BaseIndex                      \n\
                    b       L90F_%=                            # make a jump to find the result           \n\
            L12F_%=:                                                                                      \n\
                    sub     %[Y1], %[Y1], %[Y0]                # Y_array[Ny-1] - Y_array[0]               \n\
                    sub     %[Result], %[Y], %[Y0]             # Yin - Y_array[0]                         \n\
                    mullw   %[Result], %[Result], %[Ny]        # (Yin - Y_array[0] ) * Ny                 \n\
                    divwu   %[Result], %[Result], %[Y1]        # calculate approx index and call it as n  \n\
                    slwi    %[X_array], %[Result], 1           # obtain the double byte length            \n\
                    lhaux   %[Y1], %[Y_array], %[X_array]      # fetch Y_array[n]                         \n\
                    add     %[A], %[A], %[Result]              # calculate BaseIndex                      \n\
                    cmpw    cr0, %[Y], %[Y1]                   # compare Yin and Y_array[n]               \n\
                    blt     cr0, L13F_%=                       # jump if lesser                           \n\
                    beq     L90F_%=                            # jump if equal                            \n\
            L15B_%=:                                           # perform forward linear search            \n\
                    mr      %[Y0], %[Y1]                       # assign Y_array[n] to Y0                  \n\
                    lhau    %[Y1], 2(%[Y_array])               # fetch Y_array[n+1]                       \n\
                    cmpw    cr0, %[Y], %[Y1]                   # compare Yin and Y_array[n+1]             \n\
                    blt     cr0, L17F_%=                       # branch out if it is lesser               \n\
                    addi    %[A], %[A], 1                      # increment n to find indexY               \n\
                    bgt     cr0, L15B_%=                       # loop through till it is greater          \n\
                    beq     cr0, L90F_%=                       # jump if equal                            \n\
            L13B_%=:                                           # perform backward linear search           \n\
                    mr      %[Y1], %[Y0]                       # assign Y_array[n+1] to Y1                \n\
            L13F_%=:subi    %[A], %[A], 1                      # decrement n to find indexY               \n\
                    lhau    %[Y0], -2(%[Y_array])              # fetch Y_array[n-1]                       \n\
                    cmpw    cr0, %[Y], %[Y0]                   # compare Yin and Y_array[n-1]             \n\
                    blt     cr0, L13B_%=                       # loop through till it is lesser           \n\
                    beq     L90F_%=                            # branch out if it is equal                \n\
            L17F_%=:                                           # LowerX calculation                       \n\
                    sub     %[Y1], %[Y1], %[Y0]                # dY10=Y_array[indexY+1] - Y_array[indexY] \n\
                    subf    %[Y0], %[Y0], %[Y]                 # find dY = Yin - Y_array[indexY]          \n\
                    slwi    %[Y0], %[Y0], 16                   # scale dY by 65536                        \n\
                    divwu   %[Y0], %[Y0], %[Y1]                # RatioY = dY / dY10                       \n\
                    addi    %[Y1], %[Y0], 1                    # Round off factor calculation for RatioY  \n\
                    lbzux   %[Result], %[Val_array], %[A]      # LowerY = Val_array[BaseIndex]            \n\
                    extsb   %[Result], %[Result]               # extend sign                              \n\
                    lbz     %[A], 1(%[Val_array])              # UpperY = Val_array[BaseIndex+1]          \n\
                    extsb   %[A], %[A]                         # extend sign                              \n\
                    subf.   %[A], %[Result], %[A]              # UpperY - LowerY                          \n\
                    beq     cr0, L18F_%=                       # if equal LowerX = LowerY                 \n\
                    iselgt  %[X_array], %[Y1], %[Y0]           # choose Round off factor for rising curve \n\
                    mullw   %[X_array], %[X_array], %[A]       # (UpperY - LowerY) * RatioY               \n\
                    srwi    %[X_array], %[X_array], 16         # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X_array]   # LowerX=LowerY + (UpperY-LowerY) * RatioY \n\
                    extsb   %[Result], %[Result]               # extend sign                              \n\
            L18F_%=:                                                                                      \n\
                    cmpwi   cr0, %[t], 0                       # check if flag is reset                   \n\
                    beq     cr0, L99F_%=                       # exit if yes since RatioX will be zero    \n\
                    lbzux   %[Nx], %[Val_array], %[Ny]         # LowerY = Val_array[BaseIndex + Ny]       \n\
                    extsb   %[Nx], %[Nx]                       # extend sign                              \n\
                    lbz     %[Ny], 1(%[Val_array])             # UpperY = Val_array[BaseIndex + Ny + 1]   \n\
                    extsb   %[Ny], %[Ny]                       # extend sign                              \n\
                    subf.   %[Ny], %[Nx], %[Ny]                # UpperY - LowerY                          \n\
                    beq     cr0, L19F_%=                       # if equal UpperX = LowerY                 \n\
                    iselgt  %[X_array], %[Y1], %[Y0]           # choose Round off factor for rising curve \n\
                    mullw   %[X_array], %[X_array], %[Ny]      # (UpperY - LowerY) * RatioY               \n\
                    srwi    %[X_array], %[X_array], 16         # unscale by 65536                         \n\
                    add     %[Nx], %[Nx], %[X_array]           # UpperX=LowerY + (UpperY-LowerY) * RatioY \n\
                    extsb   %[Nx], %[Nx]                       # extend sign                              \n\
            L19F_%=:                                                                                      \n\
                    subf.   %[A], %[Result], %[Nx]             # UpperX - LowerX                          \n\
                    beq     cr0, L99F_%=                       # if zero then Result = LowerX             \n\
                    b       L95F_%=                            # else find LowerX+(UpperX-LowerX)*RatioX  \n\
            L90F_%=:                                           # Simplified Z-calculation (dY=0)          \n\
                    lbzux   %[Result], %[Val_array], %[A]      # Result = Val_array[BaseIndex]            \n\
                    extsb   %[Result], %[Result]               # extend sign                              \n\
                    cmpwi   cr0, %[t], 0                       # check if flag is zero                    \n\
                    beq     cr0, L99F_%=                       # if yes then exit                         \n\
                                                    # else RatioY=0 && Y_array[0] <= Yin <= Y_array[Ny-1] \n\
                    lbzx    %[A], %[Val_array], %[Ny]          # Z1=Val_array[BaseIndex+Ny]               \n\
                    extsb   %[A], %[A]                         # extend sign                              \n\
                    subf.   %[A], %[Result], %[A]              # dX = Z1 - Result                         \n\
                    beq     cr0, L99F_%=                       # exit if dX=0                             \n\
            L95F_%=:slwi    %[X], %[t], 16                     # scale dX by 65536                        \n\
                    divwu   %[X], %[X], %[X1]                  # RatioX = dX / dX10                       \n\
                    addi    %[Y], %[X], 1                      # Round off factor calculation for RatioX  \n\
                    iselgt  %[X], %[Y], %[X]                   # choose Round off factor for rising curve \n\
                    mullw   %[X], %[X], %[A]                   # (UpperX - LowerX) * RatioX               \n\
                    srwi    %[X], %[X], 16                     # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X]         # Result=UpperX + (UpperX-LowerX) * RatioX \n\
            L99F_%=:                                                                                      \n\
                     ": [X0] "=b" (X0_u32), [X1] "=b" (X1_u32),
                        [Y0] "=b" (Y0_u32), [Y1] "=b" (Y1_u32), [t] "=b" (temp_u32),
                        [A] "=b" (Address_u32), [Result] "=b" (Result_s32),
                        [X_array] "+b" (X_array), [Y_array] "+b" (Y_array), [Val_array] "+b" (Val_array), 
                        [X] "+b" (X_s32), [Y] "+b" (Y_s32), [Nx] "+b" (Nx_s32), [Ny] "+b" (Ny_s32)
                      : 
                      : "cc", "memory" );

    /* MISRA RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    /* MR12 RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    return (sint8)Result_s32;
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE uint16 rba_IfxMPCCommon_Prv_IntIpoMap_s16s16_u16_Inl(sint16 Xin, sint16 Yin, sint16 Nx, sint16 Ny, 
                                                                  const sint16* X_array, const sint16* Y_array, 
                                                                  const uint16* Val_array)
{
    uint32  X0_u32;     
    uint32  X1_u32;     
    uint32  Y0_u32;     
    uint32  Y1_u32;     
    uint32  temp_u32;  
    uint32  Address_u32;
    uint32  Result_u32; 
    
    sint32  X_s32 = (sint32)Xin;
    sint32  Y_s32 = (sint32)Yin;
    sint32  Nx_s32 = (sint32)Nx;
    sint32  Ny_s32 = (sint32)Ny;
    
    asm volatile (" lha     %[X0], 0(%[X_array])               # load X_array[0]                          \n\
                    cmpw    cr0, %[X], %[X0]                   # check if Xin <= X_array[0]               \n\
                    li      %[A], 0                            # make indexX as zero                      \n\
                    li      %[t], 0                            # reset the flag for special cases         \n\
                    ble     cr0, L10F_%=                       # if yes then make a jump                  \n\
                    subi    %[Y0], %[Nx], 1                    # obtain the maximum array index, Nx-1     \n\
                    slwi    %[A], %[Y0], 1                     # obtain the double byte length            \n\
                    lhax    %[X1], %[X_array], %[A]            # fetch biggest X_array, i.e. X_array[Nx-1]\n\
                    cmpw    cr0, %[X], %[X1]                   # check if Xin >= X_array[Nx-1]            \n\
                    bge     cr0, L9F_%=                        # if yes then make a jump                  \n\
                    sub     %[X1], %[X1], %[X0]                # X_array[Nx-1] - X_array[0]               \n\
                    sub     %[A], %[X], %[X0]                  # Xin - X_array[0]                         \n\
                    mullw   %[A], %[A], %[Nx]                  # (Xin - X_array[0] ) * Nx                 \n\
                    divwu   %[A], %[A], %[X1]                  # calculate approx index and call it as n  \n\
                    slwi    %[A], %[A], 1                      # obtain the double byte length            \n\
                    lhaux   %[X1], %[X_array], %[A]            # fetch X_array[n]                         \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n]               \n\
                    blt     L3F_%=                             # jump if lesser                           \n\
                    beq     L9F_%=                             # jump to search Yin in Y-array            \n\
            L1B_%=:                                            # perform forward linear search            \n\
                    mr      %[X0], %[X1]                       # assign X_array[n] to X0                  \n\
                    lhau    %[X1], 2(%[X_array])               # fetch X_array[n+1]                       \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n+1]             \n\
                    blt     cr0, L7F_%=                        # branch out if it is lesser               \n\
                    addi    %[A], %[A], 2                      # increment n to find indexX               \n\
                    bgt     cr0, L1B_%=                        # loop through till it is greater          \n\
                    beq     L9F_%=                             # jump to search Yin in Y-array            \n\
            L2B_%=:                                            # perform backward linear search           \n\
                    mr      %[X1], %[X0]                       # assign X_array[n+1] to X1                \n\
            L3F_%=: subi    %[A], %[A], 2                      # decrement n to find indexX               \n\
                    lhau    %[X0], -2(%[X_array])              # fetch X_array[n-1]                       \n\
                    cmpw    cr0, %[X], %[X0]                   # compare Xin and X_array[n-1]             \n\
                    blt     L2B_%=                             # loop through till it is lesser           \n\
            L7F_%=:                                                                                       \n\
                    sub     %[X1], %[X1], %[X0]                # dx10=X_array[indexX+1] - X_array[indexX] \n\
                    sub     %[t], %[X], %[X0]                  # find dX = Xin - X_array[indexX]          \n\
            L9F_%=:                                                                                       \n\
                    mullw   %[A], %[A], %[Ny]                  # calculate indexX * Ny                    \n\
            L10F_%=:lha     %[Y0], 0(%[Y_array])               # load Y_array[0]                          \n\
                    cmpw    cr0, %[Y], %[Y0]                   # check if Yin <= Y_array[0]               \n\
                    ble     cr0, L90F_%=                       # if yes then make a jump                  \n\
                    subi    %[Result], %[Ny], 1                # obtain the maximum array index, Ny-1     \n\
                    slwi    %[Result], %[Result], 1            # obtain the double byte length            \n\
                    lhax    %[Y1], %[Y_array], %[Result]       # fetch biggest Y_array, i.e. Y_array[Ny-1]\n\
                    cmpw    cr0, %[Y], %[Y1]                   # check if Yin < Y_array[Ny-1]             \n\
                    blt     cr0, L12F_%=                       # if yes continue searching                \n\
                    add     %[A], %[A], %[Result]              # calculate BaseIndex                      \n\
                    b       L90F_%=                            # make a jump to find the result           \n\
            L12F_%=:                                                                                      \n\
                    sub     %[Y1], %[Y1], %[Y0]                # Y_array[Ny-1] - Y_array[0]               \n\
                    sub     %[Result], %[Y], %[Y0]             # Yin - Y_array[0]                         \n\
                    mullw   %[Result], %[Result], %[Ny]        # (Yin - Y_array[0] ) * Ny                 \n\
                    divwu   %[Result], %[Result], %[Y1]        # calculate approx index and call it as n  \n\
                    slwi    %[Result], %[Result], 1            # obtain the double byte length            \n\
                    lhaux   %[Y1], %[Y_array], %[Result]       # fetch Y_array[n]                         \n\
                    add     %[A], %[A], %[Result]              # calculate BaseIndex                      \n\
                    cmpw    cr0, %[Y], %[Y1]                   # compare Yin and Y_array[n]               \n\
                    blt     cr0, L13F_%=                       # jump if lesser                           \n\
                    beq     L90F_%=                            # jump if equal                            \n\
            L15B_%=:                                           # perform forward linear search            \n\
                    mr      %[Y0], %[Y1]                       # assign Y_array[n] to Y0                  \n\
                    lhau    %[Y1], 2(%[Y_array])               # fetch Y_array[n+1]                       \n\
                    cmpw    cr0, %[Y], %[Y1]                   # compare Yin and Y_array[n+1]             \n\
                    blt     cr0, L17F_%=                       # branch out if it is lesser               \n\
                    addi    %[A], %[A], 2                      # increment n to find indexY               \n\
                    bgt     cr0, L15B_%=                       # loop through till it is greater          \n\
                    beq     cr0, L90F_%=                       # jump if equal                            \n\
            L13B_%=:                                           # perform backward linear search           \n\
                    mr      %[Y1], %[Y0]                       # assign Y_array[n+1] to Y1                \n\
            L13F_%=:subi    %[A], %[A], 2                      # decrement n to find indexY               \n\
                    lhau    %[Y0], -2(%[Y_array])              # fetch Y_array[n-1]                       \n\
                    cmpw    cr0, %[Y], %[Y0]                   # compare Yin and Y_array[n-1]             \n\
                    blt     cr0, L13B_%=                       # loop through till it is lesser           \n\
                    beq     L90F_%=                            # branch out if it is equal                \n\
            L17F_%=:                                           # LowerX calculation                       \n\
                    sub     %[Y1], %[Y1], %[Y0]                # dY10=Y_array[indexY+1] - Y_array[indexY] \n\
                    subf    %[Y0], %[Y0], %[Y]                 # find dY = Yin - Y_array[indexY]          \n\
                    slwi    %[Y0], %[Y0], 16                   # scale dY by 65536                        \n\
                    divwu   %[Y0], %[Y0], %[Y1]                # RatioY = dY / dY10                       \n\
                    addi    %[Y1], %[Y0], 1                    # Round off factor calculation for RatioY  \n\
                    lhzux   %[Result], %[Val_array], %[A]      # LowerY = Val_array[BaseIndex]            \n\
                    lhz     %[A], 2(%[Val_array])              # UpperY = Val_array[BaseIndex+1]          \n\
                    subf.   %[A], %[Result], %[A]              # UpperY - LowerY                          \n\
                    beq     cr0, L18F_%=                       # if equal LowerX = LowerY                 \n\
                    iselgt  %[X_array], %[Y1], %[Y0]           # choose Round off factor for rising curve \n\
                    mullw   %[X_array], %[X_array], %[A]       # (UpperY - LowerY) * RatioY               \n\
                    srwi    %[X_array], %[X_array], 16         # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X_array]   # LowerX=LowerY + (UpperY-LowerY) * RatioY \n\
            L18F_%=:                                                                                      \n\
                    cmpwi   cr0, %[t], 0                       # check if flag is reset                   \n\
                    beq     cr0, L99F_%=                       # exit if yes since RatioX will be zero    \n\
                    slwi    %[X_array], %[Ny], 1               # obtain the double byte length of Ny      \n\
                    lhzux   %[Nx], %[Val_array], %[X_array]    # LowerY = Val_array[BaseIndex + Ny]       \n\
                    lhz     %[Ny], 2(%[Val_array])             # UpperY = Val_array[BaseIndex + Ny + 1]   \n\
                    subf.   %[Ny], %[Nx], %[Ny]                # UpperY - LowerY                          \n\
                    beq     cr0, L19F_%=                       # if equal UpperX = LowerY                 \n\
                    iselgt  %[X_array], %[Y1], %[Y0]           # choose Round off factor for rising curve \n\
                    mullw   %[X_array], %[X_array], %[Ny]      # (UpperY - LowerY) * RatioY               \n\
                    srwi    %[X_array], %[X_array], 16         # unscale by 65536                         \n\
                    add     %[Nx], %[Nx], %[X_array]           # UpperX=LowerY + (UpperY-LowerY) * RatioY \n\
            L19F_%=:                                                                                      \n\
                    rlwinm  %[Nx], %[Nx], 0, 16, 31            # extract only uint16 interpolation value  \n\
                    rlwinm  %[Result], %[Result], 0, 16, 31    # extract only uint16 interpolation value  \n\
                    subf.   %[A], %[Result], %[Nx]             # UpperX - LowerX                          \n\
                    beq     cr0, L99F_%=                       # if zero then Result = LowerX             \n\
                    b       L95F_%=                            # else find LowerX+(UpperX-LowerX)*RatioX  \n\
            L90F_%=:                                           # calculate Result                         \n\
                    lhzux   %[Result], %[Val_array], %[A]      # Result = Val_array[BaseIndex]            \n\
                    cmpwi   cr0, %[t], 0                       # check if flag is zero                    \n\
                    beq     cr0, L99F_%=                       # if yes then exit                         \n\
                                                    # else RatioY=0 && Y_array[0] <= Yin <= Y_array[Ny-1] \n\
                    slwi    %[Ny], %[Ny], 1                    # obtain the double byte length of Ny      \n\
                    lhzx    %[A], %[Val_array], %[Ny]          # Z1=Val_array[BaseIndex+Ny]               \n\
                    subf.   %[A], %[Result], %[A]              # dX = Z1 - Result                         \n\
                    beq     cr0, L99F_%=                       # exit if dX=0                             \n\
            L95F_%=:slwi    %[X], %[t], 16                     # scale dX by 65536                        \n\
                    divwu   %[X], %[X], %[X1]                  # RatioX = dX / dX10                       \n\
                    addi    %[Y], %[X], 1                      # Round off factor calculation for RatioX  \n\
                    iselgt  %[X], %[Y], %[X]                   # choose Round off factor for rising curve \n\
                    mullw   %[X], %[X], %[A]                   # (UpperX - LowerX) * RatioX               \n\
                    srwi    %[X], %[X], 16                     # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X]         # Result=UpperX + (UpperX-LowerX) * RatioX \n\
            L99F_%=:                                                                                      \n\
                     ": [X0] "=b" (X0_u32), [X1] "=b" (X1_u32),
                        [Y0] "=b" (Y0_u32), [Y1] "=b" (Y1_u32), [t] "=b" (temp_u32), 
                        [A] "=b" (Address_u32), [Result] "=b" (Result_u32),
                        [X_array] "+b" (X_array), [Y_array] "+b" (Y_array), [Val_array] "+b" (Val_array), 
                        [X] "+b" (X_s32), [Y] "+b" (Y_s32), [Nx] "+b" (Nx_s32), [Ny] "+b" (Ny_s32)
                      : 
                      : "cc", "memory" );

    /* MISRA RULE 9.1 VIOLATION: Variable Result_u32 is set in assembler code. */
    /* MR12 RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    return (uint16)Result_u32;
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE uint8 rba_IfxMPCCommon_Prv_IntIpoMap_s16s16_u8_Inl(sint16 Xin, sint16 Yin, sint16 Nx, sint16 Ny, 
                                                                const sint16* X_array, const sint16* Y_array, 
                                                                const uint8* Val_array)
{
    uint32  X0_u32;     
    uint32  X1_u32;     
    uint32  Y0_u32;     
    uint32  Y1_u32;     
    uint32  temp_u32;   
    uint32  Address_u32;
    uint32  Result_u32; 
    
    sint32  X_s32 = (sint32)Xin;
    sint32  Y_s32 = (sint32)Yin;
    sint32  Nx_s32 = (sint32)Nx;
    sint32  Ny_s32 = (sint32)Ny;
    
    asm volatile (" lha     %[X0], 0(%[X_array])               # load X_array[0]                          \n\
                    cmpw    cr0, %[X], %[X0]                   # check if Xin <= X_array[0]               \n\
                    li      %[A], 0                            # make indexX as zero                      \n\
                    li      %[t], 0                            # reset the flag for special cases         \n\
                    ble     cr0, L10F_%=                       # if yes then make a jump                  \n\
                    subi    %[A], %[Nx], 1                     # obtain the maximum array index, Nx-1     \n\
                    slwi    %[Y0], %[A], 1                     # obtain the double byte length            \n\
                    lhax    %[X1], %[X_array], %[Y0]           # fetch biggest X_array, i.e. X_array[Nx-1]\n\
                    cmpw    cr0, %[X], %[X1]                   # check if Xin >= X_array[Nx-1]            \n\
                    bge     cr0, L9F_%=                        # if yes then make a jump                  \n\
                    sub     %[X1], %[X1], %[X0]                # X_array[Nx-1] - X_array[0]               \n\
                    sub     %[A], %[X], %[X0]                  # Xin - X_array[0]                         \n\
                    mullw   %[A], %[A], %[Nx]                  # (Xin - X_array[0] ) * Nx                 \n\
                    divwu   %[A], %[A], %[X1]                  # calculate approx index and call it as n  \n\
                    slwi    %[Y0], %[A], 1                     # obtain the double byte length            \n\
                    lhaux   %[X1], %[X_array], %[Y0]           # fetch X_array[n]                         \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n]               \n\
                    blt     L3F_%=                             # jump if lesser                           \n\
                    beq     L9F_%=                             # jump to search Yin in Y-array            \n\
            L1B_%=:                                            # perform forward linear search            \n\
                    mr      %[X0], %[X1]                       # assign X_array[n] to X0                  \n\
                    lhau    %[X1], 2(%[X_array])               # fetch X_array[n+1]                       \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n+1]             \n\
                    blt     cr0, L7F_%=                        # branch out if it is lesser               \n\
                    addi    %[A], %[A], 1                      # increment n to find indexX               \n\
                    bgt     cr0, L1B_%=                        # loop through till it is greater          \n\
                    beq     L9F_%=                             # jump to search Yin in Y-array            \n\
            L2B_%=:                                            # perform backward linear search           \n\
                    mr      %[X1], %[X0]                       # assign X_array[n+1] to X1                \n\
            L3F_%=: subi    %[A], %[A], 1                      # decrement n to find indexX               \n\
                    lhau    %[X0], -2(%[X_array])              # fetch X_array[n-1]                       \n\
                    cmpw    cr0, %[X], %[X0]                   # compare Xin and X_array[n-1]             \n\
                    blt     L2B_%=                             # loop through till it is lesser           \n\
            L7F_%=:                                                                                       \n\
                    sub     %[X1], %[X1], %[X0]                # dx10=X_array[indexX+1] - X_array[indexX] \n\
                    sub     %[t], %[X], %[X0]                  # find dX = Xin - X_array[indexX]          \n\
            L9F_%=:                                                                                       \n\
                    mullw   %[A], %[A], %[Ny]                  # calculate indexX * Ny                    \n\
            L10F_%=:lha     %[Y0], 0(%[Y_array])               # load Y_array[0]                          \n\
                    cmpw    cr0, %[Y], %[Y0]                   # check if Yin <= Y_array[0]               \n\
                    ble     cr0, L90F_%=                       # if yes then make a jump                  \n\
                    subi    %[Result], %[Ny], 1                # obtain the maximum array index, Ny-1     \n\
                    slwi    %[X_array], %[Result], 1           # obtain the double byte length            \n\
                    lhax    %[Y1], %[Y_array], %[X_array]      # fetch biggest Y_array, i.e. Y_array[Ny-1]\n\
                    cmpw    cr0, %[Y], %[Y1]                   # check if Yin < Y_array[Ny-1]             \n\
                    blt     cr0, L12F_%=                       # if yes continue searching                \n\
                    add     %[A], %[A], %[Result]              # calculate BaseIndex                      \n\
                    b       L90F_%=                            # make a jump to find the result           \n\
            L12F_%=:                                                                                      \n\
                    sub     %[Y1], %[Y1], %[Y0]                # Y_array[Ny-1] - Y_array[0]               \n\
                    sub     %[Result], %[Y], %[Y0]             # Yin - Y_array[0]                         \n\
                    mullw   %[Result], %[Result], %[Ny]        # (Yin - Y_array[0] ) * Ny                 \n\
                    divwu   %[Result], %[Result], %[Y1]        # calculate approx index and call it as n  \n\
                    slwi    %[X_array], %[Result], 1           # obtain the double byte length            \n\
                    lhaux   %[Y1], %[Y_array], %[X_array]      # fetch Y_array[n]                         \n\
                    add     %[A], %[A], %[Result]              # calculate BaseIndex                      \n\
                    cmpw    cr0, %[Y], %[Y1]                   # compare Yin and Y_array[n]               \n\
                    blt     cr0, L13F_%=                       # jump if lesser                           \n\
                    beq     L90F_%=                            # jump if equal                            \n\
            L15B_%=:                                           # perform forward linear search            \n\
                    mr      %[Y0], %[Y1]                       # assign Y_array[n] to Y0                  \n\
                    lhau    %[Y1], 2(%[Y_array])               # fetch Y_array[n+1]                       \n\
                    cmpw    cr0, %[Y], %[Y1]                   # compare Yin and Y_array[n+1]             \n\
                    blt     cr0, L17F_%=                       # branch out if it is lesser               \n\
                    addi    %[A], %[A], 1                      # increment n to find indexY               \n\
                    bgt     cr0, L15B_%=                       # loop through till it is greater          \n\
                    beq     cr0, L90F_%=                       # jump if equal                            \n\
            L13B_%=:                                           # perform backward linear search           \n\
                    mr      %[Y1], %[Y0]                       # assign Y_array[n+1] to Y1                \n\
            L13F_%=:subi    %[A], %[A], 1                      # decrement n to find indexY               \n\
                    lhau    %[Y0], -2(%[Y_array])              # fetch Y_array[n-1]                       \n\
                    cmpw    cr0, %[Y], %[Y0]                   # compare Yin and Y_array[n-1]             \n\
                    blt     cr0, L13B_%=                       # loop through till it is lesser           \n\
                    beq     L90F_%=                            # branch out if it is equal                \n\
            L17F_%=:                                           # LowerX calculation                       \n\
                    sub     %[Y1], %[Y1], %[Y0]                # dY10=Y_array[indexY+1] - Y_array[indexY] \n\
                    subf    %[Y0], %[Y0], %[Y]                 # find dY = Yin - Y_array[indexY]          \n\
                    slwi    %[Y0], %[Y0], 16                   # scale dY by 65536                        \n\
                    divwu   %[Y0], %[Y0], %[Y1]                # RatioY = dY / dY10                       \n\
                    addi    %[Y1], %[Y0], 1                    # Round off factor calculation for RatioY  \n\
                    lbzux   %[Result], %[Val_array], %[A]      # LowerY = Val_array[BaseIndex]            \n\
                    lbz     %[A], 1(%[Val_array])              # UpperY = Val_array[BaseIndex+1]          \n\
                    subf.   %[A], %[Result], %[A]              # UpperY - LowerY                          \n\
                    beq     cr0, L18F_%=                       # if equal LowerX = LowerY                 \n\
                    iselgt  %[X_array], %[Y1], %[Y0]           # choose Round off factor for rising curve \n\
                    mullw   %[X_array], %[X_array], %[A]       # (UpperY - LowerY) * RatioY               \n\
                    srwi    %[X_array], %[X_array], 16         # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X_array]   # LowerX=LowerY + (UpperY-LowerY) * RatioY \n\
            L18F_%=:                                                                                      \n\
                    cmpwi   cr0, %[t], 0                       # check if flag is reset                   \n\
                    beq     cr0, L99F_%=                       # exit if yes since RatioX will be zero    \n\
                    lbzux   %[Nx], %[Val_array], %[Ny]         # LowerY = Val_array[BaseIndex + Ny]       \n\
                    lbz     %[Ny], 1(%[Val_array])             # UpperY = Val_array[BaseIndex + Ny + 1]   \n\
                    subf.   %[Ny], %[Nx], %[Ny]                # UpperY - LowerY                          \n\
                    beq     cr0, L19F_%=                       # if equal UpperX = LowerY                 \n\
                    iselgt  %[X_array], %[Y1], %[Y0]           # choose Round off factor for rising curve \n\
                    mullw   %[X_array], %[X_array], %[Ny]      # (UpperY - LowerY) * RatioY               \n\
                    srwi    %[X_array], %[X_array], 16         # unscale by 65536                         \n\
                    add     %[Nx], %[Nx], %[X_array]           # UpperX=LowerY + (UpperY-LowerY) * RatioY \n\
            L19F_%=:                                                                                      \n\
                    rlwinm  %[Nx], %[Nx], 0, 24, 31            # extract only uint8 interpolation value   \n\
                    rlwinm  %[Result], %[Result], 0, 24, 31    # extract only uint8 interpolation value   \n\
                    subf.   %[A], %[Result], %[Nx]             # UpperX - LowerX                          \n\
                    beq     cr0, L99F_%=                       # if zero then Result = LowerX             \n\
                    b       L95F_%=                            # else find LowerX+(UpperX-LowerX)*RatioX  \n\
            L90F_%=:                                           # Simplified Z-calculation (dY=0)          \n\
                    lbzux   %[Result], %[Val_array], %[A]      # Result = Val_array[BaseIndex]            \n\
                    cmpwi   cr0, %[t], 0                       # check if flag is zero                    \n\
                    beq     cr0, L99F_%=                       # if yes then exit                         \n\
                                                    # else RatioY=0 && Y_array[0] <= Yin <= Y_array[Ny-1] \n\
                    lbzx    %[A], %[Val_array], %[Ny]          # Z1=Val_array[BaseIndex+Ny]               \n\
                    subf.   %[A], %[Result], %[A]              # dX = Z1 - Result                         \n\
                    beq     cr0, L99F_%=                       # exit if dX=0                             \n\
            L95F_%=:slwi    %[X], %[t], 16                     # scale dX by 65536                        \n\
                    divwu   %[X], %[X], %[X1]                  # RatioX = dX / dX10                       \n\
                    addi    %[Y], %[X], 1                      # Round off factor calculation for RatioX  \n\
                    iselgt  %[X], %[Y], %[X]                   # choose Round off factor for rising curve \n\
                    mullw   %[X], %[X], %[A]                   # (UpperX - LowerX) * RatioX               \n\
                    srwi    %[X], %[X], 16                     # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X]         # Result=UpperX + (UpperX-LowerX) * RatioX \n\
            L99F_%=:                                                                                      \n\
                     ": [X0] "=b" (X0_u32), [X1] "=b" (X1_u32),
                        [Y0] "=b" (Y0_u32), [Y1] "=b" (Y1_u32), [t] "=b" (temp_u32), 
                        [A] "=b" (Address_u32), [Result] "=b" (Result_u32),
                        [X_array] "+b" (X_array), [Y_array] "+b" (Y_array), [Val_array] "+b" (Val_array), 
                        [X] "+b" (X_s32), [Y] "+b" (Y_s32), [Nx] "+b" (Nx_s32), [Ny] "+b" (Ny_s32)
                      : 
                      : "cc", "memory" );

    /* MISRA RULE 9.1 VIOLATION: Variable Result_u32 is set in assembler code. */
    /* MR12 RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    return (uint8)Result_u32;
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE sint16 rba_IfxMPCCommon_Prv_IntIpoMap_s16u8_s16_Inl(sint16 Xin, uint8 Yin, sint16 Nx, sint16 Ny, 
                                                                 const sint16* X_array, const uint8* Y_array, 
                                                                 const sint16* Val_array)
{
    uint32  X0_u32;     
    uint32  X1_u32;     
    uint32  Y0_u32;     
    uint32  Y1_u32;     
    uint32  temp_u32;   
    uint32  Address_u32;
    sint32  Result_s32; 

    sint32  X_s32 = (sint32)Xin;
    uint32  Y_u32 = (uint32)Yin;
    sint32  Nx_s32 = (sint32)Nx;
    sint32  Ny_s32 = (sint32)Ny;

    asm volatile (" lha     %[X0], 0(%[X_array])               # load X_array[0]                          \n\
                    cmpw    cr0, %[X], %[X0]                   # check if Xin <= X_array[0]               \n\
                    li      %[A], 0                            # make indexX as zero                      \n\
                    li      %[t], 0                            # reset the flag for special cases         \n\
                    ble     cr0, L10F_%=                       # if yes then make a jump                  \n\
                    subi    %[Y0], %[Nx], 1                    # obtain the maximum array index, Nx-1     \n\
                    slwi    %[A], %[Y0], 1                     # obtain the double byte length            \n\
                    lhax    %[X1], %[X_array], %[A]            # fetch biggest X_array, i.e. X_array[Nx-1]\n\
                    cmpw    cr0, %[X], %[X1]                   # check if Xin >= X_array[Nx-1]            \n\
                    bge     cr0, L9F_%=                        # if yes then make a jump                  \n\
                    sub     %[X1], %[X1], %[X0]                # X_array[Nx-1] - X_array[0]               \n\
                    sub     %[A], %[X], %[X0]                  # Xin - X_array[0]                         \n\
                    mullw   %[A], %[A], %[Nx]                  # (Xin - X_array[0] ) * Nx                 \n\
                    divwu   %[A], %[A], %[X1]                  # calculate approx index and call it as n  \n\
                    slwi    %[A], %[A], 1                      # obtain the double byte length            \n\
                    lhaux   %[X1], %[X_array], %[A]            # fetch X_array[n]                         \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n]               \n\
                    blt     L3F_%=                             # jump if lesser                           \n\
                    beq     L9F_%=                             # jump to search Yin in Y-array            \n\
            L1B_%=:                                            # perform forward linear search            \n\
                    mr      %[X0], %[X1]                       # assign X_array[n] to X0                  \n\
                    lhau    %[X1], 2(%[X_array])               # fetch X_array[n+1]                       \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n+1]             \n\
                    blt     cr0, L7F_%=                        # branch out if it is lesser               \n\
                    addi    %[A], %[A], 2                      # increment n to find indexX               \n\
                    bgt     cr0, L1B_%=                        # loop through till it is greater          \n\
                    beq     L9F_%=                             # jump to search Yin in Y-array            \n\
            L2B_%=:                                            # perform backward linear search           \n\
                    mr      %[X1], %[X0]                       # assign X_array[n+1] to X1                \n\
            L3F_%=: subi    %[A], %[A], 2                      # decrement n to find indexX               \n\
                    lhau    %[X0], -2(%[X_array])              # fetch X_array[n-1]                       \n\
                    cmpw    cr0, %[X], %[X0]                   # compare Xin and X_array[n-1]             \n\
                    blt     L2B_%=                             # loop through till it is lesser           \n\
            L7F_%=:                                                                                       \n\
                    sub     %[X1], %[X1], %[X0]                # dx10=X_array[indexX+1] - X_array[indexX] \n\
                    sub     %[t], %[X], %[X0]                  # find dX = Xin - X_array[indexX]          \n\
            L9F_%=: mullw   %[A], %[A], %[Ny]                  # calculate indexX * Ny                    \n\
            L10F_%=:lbz     %[Y0], 0(%[Y_array])               # load Y_array[0]                          \n\
                    cmpw    cr0, %[Y], %[Y0]                   # check if Yin <= Y_array[0]               \n\
                    ble     cr0, L90F_%=                       # if yes then make a jump                  \n\
                    subi    %[Result], %[Ny], 1                # obtain the maximum array index, Ny-1     \n\
                    slwi    %[X_array], %[Result], 1           # obtain the double byte length            \n\
                    lbzx    %[Y1], %[Y_array], %[Result]       # fetch biggest Y_array, i.e. Y_array[Ny-1]\n\
                    cmpw    cr0, %[Y], %[Y1]                   # check if Yin < Y_array[Ny-1]             \n\
                    blt     cr0, L12F_%=                       # if yes continue searching                \n\
                    add     %[A], %[A], %[X_array]             # calculate BaseIndex                      \n\
                    b       L90F_%=                            # make a jump to find the result           \n\
            L12F_%=:                                                                                      \n\
                    sub     %[Y1], %[Y1], %[Y0]                # Y_array[Ny-1] - Y_array[0]               \n\
                    sub     %[Result], %[Y], %[Y0]             # Yin - Y_array[0]                         \n\
                    mullw   %[Result], %[Result], %[Ny]        # (Yin - Y_array[0] ) * Ny                 \n\
                    divwu   %[Result], %[Result], %[Y1]        # calculate approx index and call it as n  \n\
                    slwi    %[X_array], %[Result], 1           # obtain the double byte length            \n\
                    lbzux   %[Y1], %[Y_array], %[Result]       # fetch Y_array[n]                         \n\
                    add     %[A], %[A], %[X_array]             # calculate BaseIndex                      \n\
                    cmpw    cr0, %[Y], %[Y1]                   # compare Yin and Y_array[n]               \n\
                    blt     cr0, L13F_%=                       # jump if lesser                           \n\
                    beq     L90F_%=                            # jump if equal                            \n\
            L15B_%=:                                           # perform forward linear search            \n\
                    mr      %[Y0], %[Y1]                       # assign Y_array[n] to Y0                  \n\
                    lbzu    %[Y1], 1(%[Y_array])               # fetch Y_array[n+1]                       \n\
                    cmpw    cr0, %[Y], %[Y1]                   # compare Yin and Y_array[n+1]             \n\
                    blt     cr0, L17F_%=                       # branch out if it is lesser               \n\
                    addi    %[A], %[A], 2                      # increment n to find indexY               \n\
                    bgt     cr0, L15B_%=                       # loop through till it is greater          \n\
                    beq     cr0, L90F_%=                       # jump if equal                            \n\
            L13B_%=:                                           # perform backward linear search           \n\
                    mr      %[Y1], %[Y0]                       # assign Y_array[n+1] to Y1                \n\
            L13F_%=:subi    %[A], %[A], 2                      # decrement n to find indexY               \n\
                    lbzu    %[Y0], -1(%[Y_array])              # fetch Y_array[n-1]                       \n\
                    cmpw    cr0, %[Y], %[Y0]                   # compare Yin and Y_array[n-1]             \n\
                    blt     cr0, L13B_%=                       # loop through till it is lesser           \n\
                    beq     L90F_%=                            # branch out if it is equal                \n\
            L17F_%=:                                           # LowerX calculation                       \n\
                    sub     %[Y1], %[Y1], %[Y0]                # dY10=Y_array[indexY+1] - Y_array[indexY] \n\
                    subf    %[Y0], %[Y0], %[Y]                 # find dY = Yin - Y_array[indexY]          \n\
                    slwi    %[Y0], %[Y0], 16                   # scale dY by 65536                        \n\
                    divwu   %[Y0], %[Y0], %[Y1]                # RatioY = dY / dY10                       \n\
                    addi    %[Y1], %[Y0], 1                    # Round off factor calculation for RatioY  \n\
                    lhaux   %[Result], %[Val_array], %[A]      # LowerY = Val_array[BaseIndex]            \n\
                    lha     %[A], 2(%[Val_array])              # UpperY = Val_array[BaseIndex+1]          \n\
                    subf.   %[A], %[Result], %[A]              # UpperY - LowerY                          \n\
                    beq     cr0, L18F_%=                       # if equal LowerX = LowerY                 \n\
                    iselgt  %[X_array], %[Y1], %[Y0]           # choose Round off factor for rising curve \n\
                    mullw   %[X_array], %[X_array], %[A]       # (UpperY - LowerY) * RatioY               \n\
                    srwi    %[X_array], %[X_array], 16         # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X_array]   # LowerX=LowerY + (UpperY-LowerY) * RatioY \n\
                    extsh   %[Result], %[Result]               # extend sign                              \n\
            L18F_%=:                                                                                      \n\
                    cmpwi   cr0, %[t], 0                       # check if flag is reset                   \n\
                    beq     cr0, L99F_%=                       # exit if yes since RatioX will be zero    \n\
                    slwi    %[X_array], %[Ny], 1               # obtain the double byte length of Ny      \n\
                    lhaux   %[Nx], %[Val_array], %[X_array]    # LowerY = Val_array[BaseIndex + Ny]       \n\
                    lha     %[Ny], 2(%[Val_array])             # UpperY = Val_array[BaseIndex + Ny + 1]   \n\
                    subf.   %[Ny], %[Nx], %[Ny]                # UpperY - LowerY                          \n\
                    beq     cr0, L19F_%=                       # if equal UpperX = LowerY                 \n\
                    iselgt  %[X_array], %[Y1], %[Y0]           # choose Round off factor for rising curve \n\
                    mullw   %[X_array], %[X_array], %[Ny]      # (UpperY - LowerY) * RatioY               \n\
                    srwi    %[X_array], %[X_array], 16         # unscale by 65536                         \n\
                    add     %[Nx], %[Nx], %[X_array]           # UpperX=LowerY + (UpperY-LowerY) * RatioY \n\
                    extsh   %[Nx], %[Nx]                       # extend sign                              \n\
            L19F_%=:                                                                                      \n\
                    subf.   %[A], %[Result], %[Nx]             # UpperX - LowerX                          \n\
                    beq     cr0, L99F_%=                       # if zero then Result = LowerX             \n\
                    b       L95F_%=                            # else find LowerX+(UpperX-LowerX)*RatioX  \n\
            L90F_%=:                                           # calculate Result                         \n\
                    lhaux   %[Result], %[Val_array], %[A]      # Result = Val_array[BaseIndex]            \n\
                    cmpwi   cr0, %[t], 0                       # check if flag is zero                    \n\
                    beq     cr0, L99F_%=                       # if yes then exit                         \n\
                                                    # else RatioY=0 && Y_array[0] <= Yin <= Y_array[Ny-1] \n\
                    slwi    %[Ny], %[Ny], 1                    # obtain the double byte length of Ny      \n\
                    lhax    %[A], %[Val_array], %[Ny]          # Z1=Val_array[BaseIndex+Ny]               \n\
                    subf.   %[A], %[Result], %[A]              # dX = Z1 - Result                         \n\
                    beq     cr0, L99F_%=                       # exit if dX=0                             \n\
            L95F_%=:slwi    %[X], %[t], 16                     # scale dX by 65536                        \n\
                    divwu   %[X], %[X], %[X1]                  # RatioX = dX / dX10                       \n\
                    addi    %[Y], %[X], 1                      # Round off factor calculation for RatioX  \n\
                    iselgt  %[X], %[Y], %[X]                   # choose Round off factor for rising curve \n\
                    mullw   %[X], %[X], %[A]                   # (UpperX - LowerX) * RatioX               \n\
                    srwi    %[X], %[X], 16                     # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X]         # Result=UpperX + (UpperX-LowerX) * RatioX \n\
            L99F_%=:                                                                                      \n\
                     ": [X0] "=b" (X0_u32), [X1] "=b" (X1_u32),
                        [Y0] "=b" (Y0_u32), [Y1] "=b" (Y1_u32), [t] "=b" (temp_u32), 
                        [A] "=b" (Address_u32), [Result] "=b" (Result_s32),
                        [X_array] "+b" (X_array), [Y_array] "+b" (Y_array), [Val_array] "+b" (Val_array), 
                        [X] "+b" (X_s32), [Y] "+b" (Y_u32), [Nx] "+b" (Nx_s32), [Ny] "+b" (Ny_s32)
                      : 
                      : "cc", "memory" );

    /* MISRA RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    /* MR12 RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    return (sint16)Result_s32;
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE uint16 rba_IfxMPCCommon_Prv_IntIpoMap_s16u8_u16_Inl(sint16 Xin, uint8 Yin, sint16 Nx, sint16 Ny, 
                                                                 const sint16* X_array, const uint8* Y_array, 
                                                                 const uint16* Val_array)
{
    uint32  X0_u32;     
    uint32  X1_u32;     
    uint32  Y0_u32;     
    uint32  Y1_u32;     
    uint32  temp_u32;  
    uint32  Address_u32;
    uint32  Result_u32; 

    sint32  X_s32 = (sint32)Xin;
    uint32  Y_u32 = (uint32)Yin;
    sint32  Nx_s32 = (sint32)Nx;
    sint32  Ny_s32 = (sint32)Ny;

    asm volatile (" lha     %[X0], 0(%[X_array])               # load X_array[0]                          \n\
                    cmpw    cr0, %[X], %[X0]                   # check if Xin <= X_array[0]               \n\
                    li      %[A], 0                            # make indexX as zero                      \n\
                    li      %[t], 0                            # reset the flag for special cases         \n\
                    ble     cr0, L10F_%=                       # if yes then make a jump                  \n\
                    subi    %[Y0], %[Nx], 1                    # obtain the maximum array index, Nx-1     \n\
                    slwi    %[A], %[Y0], 1                     # obtain the double byte length            \n\
                    lhax    %[X1], %[X_array], %[A]            # fetch biggest X_array, i.e. X_array[Nx-1]\n\
                    cmpw    cr0, %[X], %[X1]                   # check if Xin >= X_array[Nx-1]            \n\
                    bge     cr0, L9F_%=                        # if yes then make a jump                  \n\
                    sub     %[X1], %[X1], %[X0]                # X_array[Nx-1] - X_array[0]               \n\
                    sub     %[A], %[X], %[X0]                  # Xin - X_array[0]                         \n\
                    mullw   %[A], %[A], %[Nx]                  # (Xin - X_array[0] ) * Nx                 \n\
                    divwu   %[A], %[A], %[X1]                  # calculate approx index and call it as n  \n\
                    slwi    %[A], %[A], 1                      # obtain the double byte length            \n\
                    lhaux   %[X1], %[X_array], %[A]            # fetch X_array[n]                         \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n]               \n\
                    blt     L3F_%=                             # jump if lesser                           \n\
                    beq     L9F_%=                             # jump to search Yin in Y-array            \n\
            L1B_%=:                                            # perform forward linear search            \n\
                    mr      %[X0], %[X1]                       # assign X_array[n] to X0                  \n\
                    lhau    %[X1], 2(%[X_array])               # fetch X_array[n+1]                       \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n+1]             \n\
                    blt     cr0, L7F_%=                        # branch out if it is lesser               \n\
                    addi    %[A], %[A], 2                      # increment n to find indexX               \n\
                    bgt     cr0, L1B_%=                        # loop through till it is greater          \n\
                    beq     L9F_%=                             # jump to search Yin in Y-array            \n\
            L2B_%=:                                            # perform backward linear search           \n\
                    mr      %[X1], %[X0]                       # assign X_array[n+1] to X1                \n\
            L3F_%=: subi    %[A], %[A], 2                      # decrement n to find indexX               \n\
                    lhau    %[X0], -2(%[X_array])              # fetch X_array[n-1]                       \n\
                    cmpw    cr0, %[X], %[X0]                   # compare Xin and X_array[n-1]             \n\
                    blt     L2B_%=                             # loop through till it is lesser           \n\
            L7F_%=:                                                                                       \n\
                    sub     %[X1], %[X1], %[X0]                # dx10=X_array[indexX+1] - X_array[indexX] \n\
                    sub     %[t], %[X], %[X0]                  # find dX = Xin - X_array[indexX]          \n\
            L9F_%=: mullw   %[A], %[A], %[Ny]                  # calculate indexX * Ny                    \n\
            L10F_%=:lbz     %[Y0], 0(%[Y_array])               # load Y_array[0]                          \n\
                    cmpw    cr0, %[Y], %[Y0]                   # check if Yin > Y_array[0]                \n\
                    ble     cr0, L90F_%=                       # if yes then make a jump                  \n\
                    subi    %[Result], %[Ny], 1                # obtain the maximum array index, Ny-1     \n\
                    slwi    %[X_array], %[Result], 1           # obtain the double byte length            \n\
                    lbzx    %[Y1], %[Y_array], %[Result]       # fetch biggest Y_array, i.e. Y_array[Ny-1]\n\
                    cmpw    cr0, %[Y], %[Y1]                   # check if Yin < Y_array[Ny-1]             \n\
                    blt     cr0, L12F_%=                       # if yes continue searching                \n\
                    add     %[A], %[A], %[X_array]             # calculate BaseIndex                      \n\
                    b       L90F_%=                            # make a jump to find the result           \n\
            L12F_%=:                                                                                      \n\
                    sub     %[Y1], %[Y1], %[Y0]                # Y_array[Ny-1] - Y_array[0]               \n\
                    sub     %[Result], %[Y], %[Y0]             # Yin - Y_array[0]                         \n\
                    mullw   %[Result], %[Result], %[Ny]        # (Yin - Y_array[0] ) * Ny                 \n\
                    divwu   %[Result], %[Result], %[Y1]        # calculate approx index and call it as n  \n\
                    slwi    %[X_array], %[Result], 1           # obtain the double byte length            \n\
                    lbzux   %[Y1], %[Y_array], %[Result]       # fetch Y_array[n]                         \n\
                    add     %[A], %[A], %[X_array]             # calculate BaseIndex                      \n\
                    cmpw    cr0, %[Y], %[Y1]                   # compare Yin and Y_array[n]               \n\
                    blt     cr0, L13F_%=                       # jump if lesser                           \n\
                    beq     L90F_%=                            # jump if equal                            \n\
            L15B_%=:                                           # perform forward linear search            \n\
                    mr      %[Y0], %[Y1]                       # assign Y_array[n] to Y0                  \n\
                    lbzu    %[Y1], 1(%[Y_array])               # fetch Y_array[n+1]                       \n\
                    cmpw    cr0, %[Y], %[Y1]                   # compare Yin and Y_array[n+1]             \n\
                    blt     cr0, L17F_%=                       # branch out if it is lesser               \n\
                    addi    %[A], %[A], 2                      # increment n to find indexY               \n\
                    bgt     cr0, L15B_%=                       # loop through till it is greater          \n\
                    beq     cr0, L90F_%=                       # jump if equal                            \n\
            L13B_%=:                                           # perform backward linear search           \n\
                    mr      %[Y1], %[Y0]                       # assign Y_array[n+1] to Y1                \n\
            L13F_%=:subi    %[A], %[A], 2                      # decrement n to find indexY               \n\
                    lbzu    %[Y0], -1(%[Y_array])              # fetch Y_array[n-1]                       \n\
                    cmpw    cr0, %[Y], %[Y0]                   # compare Yin and Y_array[n-1]             \n\
                    blt     cr0, L13B_%=                       # loop through till it is lesser           \n\
                    beq     L90F_%=                            # branch out if it is equal                \n\
            L17F_%=:                                           # LowerX calculation                       \n\
                    sub     %[Y1], %[Y1], %[Y0]                # dY10=Y_array[indexY+1] - Y_array[indexY] \n\
                    subf    %[Y0], %[Y0], %[Y]                 # find dY = Yin - Y_array[indexY]          \n\
                    slwi    %[Y0], %[Y0], 16                   # scale dY by 65536                        \n\
                    divwu   %[Y0], %[Y0], %[Y1]                # RatioY = dY / dY10                       \n\
                    addi    %[Y1], %[Y0], 1                    # Round off factor calculation for RatioY  \n\
                    lhzux   %[Result], %[Val_array], %[A]      # LowerY = Val_array[BaseIndex]            \n\
                    lhz     %[A], 2(%[Val_array])              # UpperY = Val_array[BaseIndex+1]          \n\
                    subf.   %[A], %[Result], %[A]              # UpperY - LowerY                          \n\
                    beq     cr0, L18F_%=                       # if equal LowerX = LowerY                 \n\
                    iselgt  %[X_array], %[Y1], %[Y0]           # choose Round off factor for rising curve \n\
                    mullw   %[X_array], %[X_array], %[A]       # (UpperY - LowerY) * RatioY               \n\
                    srwi    %[X_array], %[X_array], 16         # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X_array]   # LowerX=LowerY + (UpperY-LowerY) * RatioY \n\
                    extsh   %[Result], %[Result]               # extend sign                              \n\
            L18F_%=:                                                                                      \n\
                    cmpwi   cr0, %[t], 0                       # check if flag is reset                   \n\
                    beq     cr0, L99F_%=                       # exit if yes since RatioX will be zero    \n\
                    slwi    %[X_array], %[Ny], 1               # obtain the double byte length of Ny      \n\
                    lhzux   %[Nx], %[Val_array], %[X_array]    # LowerY = Val_array[BaseIndex + Ny]       \n\
                    lhz     %[Ny], 2(%[Val_array])             # UpperY = Val_array[BaseIndex + Ny + 1]   \n\
                    subf.   %[Ny], %[Nx], %[Ny]                # UpperY - LowerY                          \n\
                    beq     cr0, L19F_%=                       # if equal UpperX = LowerY                 \n\
                    iselgt  %[X_array], %[Y1], %[Y0]           # choose Round off factor for rising curve \n\
                    mullw   %[X_array], %[X_array], %[Ny]      # (UpperY - LowerY) * RatioY               \n\
                    srwi    %[X_array], %[X_array], 16         # unscale by 65536                         \n\
                    add     %[Nx], %[Nx], %[X_array]           # UpperX=LowerY + (UpperY-LowerY) * RatioY \n\
                    extsh   %[Nx], %[Nx]                       # extend sign                              \n\
            L19F_%=:                                                                                      \n\
                    rlwinm  %[Nx], %[Nx], 0, 16, 31            # extract only uint16 interpolation value  \n\
                    rlwinm  %[Result], %[Result], 0, 16, 31    # extract only uint16 interpolation value  \n\
                    subf.   %[A], %[Result], %[Nx]             # UpperX - LowerX                          \n\
                    beq     cr0, L99F_%=                       # if zero then Result = LowerX             \n\
                    b       L95F_%=                            # else find LowerX+(UpperX-LowerX)*RatioX  \n\
            L90F_%=:                                           # calculate Result                         \n\
                    lhzux   %[Result], %[Val_array], %[A]      # Result = Val_array[BaseIndex]            \n\
                    cmpwi   cr0, %[t], 0                       # check if flag is zero                    \n\
                    beq     cr0, L99F_%=                       # if yes then exit                         \n\
                                                    # else RatioY=0 && Y_array[0] <= Yin <= Y_array[Ny-1] \n\
                    slwi    %[Ny], %[Ny], 1                    # obtain the double byte length of Ny      \n\
                    lhzx    %[A], %[Val_array], %[Ny]          # Z1=Val_array[BaseIndex+Ny]               \n\
                    subf.   %[A], %[Result], %[A]              # dX = Z1 - Result                         \n\
                    beq     cr0, L99F_%=                       # exit if dX=0                             \n\
            L95F_%=:slwi    %[X], %[t], 16                     # scale dX by 65536                        \n\
                    divwu   %[X], %[X], %[X1]                  # RatioX = dX / dX10                       \n\
                    addi    %[Y], %[X], 1                      # Round off factor calculation for RatioX  \n\
                    iselgt  %[X], %[Y], %[X]                   # choose Round off factor for rising curve \n\
                    mullw   %[X], %[X], %[A]                   # (UpperX - LowerX) * RatioX               \n\
                    srwi    %[X], %[X], 16                     # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X]         # Result=UpperX + (UpperX-LowerX) * RatioX \n\
            L99F_%=:                                                                                      \n\
                     ": [X0] "=b" (X0_u32), [X1] "=b" (X1_u32),
                        [Y0] "=b" (Y0_u32), [Y1] "=b" (Y1_u32), [t] "=b" (temp_u32),
                        [A] "=b" (Address_u32), [Result] "=b" (Result_u32),
                        [X_array] "+b" (X_array), [Y_array] "+b" (Y_array), [Val_array] "+b" (Val_array), 
                        [X] "+b" (X_s32), [Y] "+b" (Y_u32), [Nx] "+b" (Nx_s32), [Ny] "+b" (Ny_s32)
                      : 
                      : "cc", "memory" );

    /* MISRA RULE 9.1 VIOLATION: Variable Result_u32 is set in assembler code. */
    /* MR12 RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    return (uint16)Result_u32;
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE uint8 rba_IfxMPCCommon_Prv_IntIpoMap_s16u8_u8_Inl(sint16 Xin, uint8 Yin, sint16 Nx, sint16 Ny, 
                                                               const sint16* X_array, const uint8* Y_array, 
                                                               const uint8* Val_array)
{
    uint32  X0_u32;     
    uint32  X1_u32;     
    uint32  Y0_u32;     
    uint32  Y1_u32;     
    uint32  temp_u32;  
    uint32  Address_u32;
    uint32  Result_u32; 
    
    sint32  X_s32 = (sint32)Xin;
    uint32  Y_u32 = (uint32)Yin;
    sint32  Nx_s32 = (sint32)Nx;
    sint32  Ny_s32 = (sint32)Ny;
    
    asm volatile (" lha     %[X0], 0(%[X_array])               # load X_array[0]                          \n\
                    cmpw    cr0, %[X], %[X0]                   # check if Xin <= X_array[0]               \n\
                    li      %[A], 0                            # make indexX as zero                      \n\
                    li      %[t], 0                            # reset the flag for special cases         \n\
                    ble     cr0, L10F_%=                       # if yes then make a jump                  \n\
                    subi    %[A], %[Nx], 1                     # obtain the maximum array index, Nx-1     \n\
                    slwi    %[Y0], %[A], 1                     # obtain the double byte length            \n\
                    lhax    %[X1], %[X_array], %[Y0]           # fetch biggest X_array, i.e. X_array[Nx-1]\n\
                    cmpw    cr0, %[X], %[X1]                   # check if Xin >= X_array[Nx-1]            \n\
                    bge     cr0, L9F_%=                        # if yes then make a jump                  \n\
                    sub     %[X1], %[X1], %[X0]                # X_array[Nx-1] - X_array[0]               \n\
                    sub     %[A], %[X], %[X0]                  # Xin - X_array[0]                         \n\
                    mullw   %[A], %[A], %[Nx]                  # (Xin - X_array[0] ) * Nx                 \n\
                    divwu   %[A], %[A], %[X1]                  # calculate approx index and call it as n  \n\
                    slwi    %[Y0], %[A], 1                     # obtain the double byte length            \n\
                    lhaux   %[X1], %[X_array], %[Y0]           # fetch X_array[n]                         \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n]               \n\
                    blt     L3F_%=                             # jump if lesser                           \n\
                    beq     L9F_%=                             # jump to search Yin in Y-array            \n\
            L1B_%=:                                            # perform forward linear search            \n\
                    mr      %[X0], %[X1]                       # assign X_array[n] to X0                  \n\
                    lhau    %[X1], 2(%[X_array])               # fetch X_array[n+1]                       \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n+1]             \n\
                    blt     cr0, L7F_%=                        # branch out if it is lesser               \n\
                    addi    %[A], %[A], 1                      # increment n to find indexX               \n\
                    bgt     cr0, L1B_%=                        # loop through till it is greater          \n\
                    beq     L9F_%=                             # jump to search Yin in Y-array            \n\
            L2B_%=:                                            # perform backward linear search           \n\
                    mr      %[X1], %[X0]                       # assign X_array[n+1] to X1                \n\
            L3F_%=: subi    %[A], %[A], 1                      # decrement n to find indexX               \n\
                    lhau    %[X0], -2(%[X_array])              # fetch X_array[n-1]                       \n\
                    cmpw    cr0, %[X], %[X0]                   # compare Xin and X_array[n-1]             \n\
                    blt     L2B_%=                             # loop through till it is lesser           \n\
            L7F_%=:                                                                                       \n\
                    sub     %[X1], %[X1], %[X0]                # dx10=X_array[indexX+1] - X_array[indexX] \n\
                    sub     %[t], %[X], %[X0]                  # find dX = Xin - X_array[indexX]          \n\
            L9F_%=: mullw   %[A], %[A], %[Ny]                  # calculate indexX * Ny                    \n\
            L10F_%=:lbz     %[Y0], 0(%[Y_array])               # load Y_array[0]                          \n\
                    cmpw    cr0, %[Y], %[Y0]                   # check if Yin <= Y_array[0]               \n\
                    ble     cr0, L90F_%=                       # if yes then make a jump                  \n\
                    subi    %[Result], %[Ny], 1                # obtain the maximum array index, Ny-1     \n\
                    lbzx    %[Y1], %[Y_array], %[Result]       # fetch biggest Y_array, i.e. Y_array[Ny-1]\n\
                    cmpw    cr0, %[Y], %[Y1]                   # check if Yin < Y_array[Ny-1]             \n\
                    blt     cr0, L12F_%=                       # if yes continue searching                \n\
                    add     %[A], %[A], %[Result]              # calculate BaseIndex                      \n\
                    b       L90F_%=                            # make a jump to find the result           \n\
            L12F_%=:                                                                                      \n\
                    sub     %[Y1], %[Y1], %[Y0]                # Y_array[Ny-1] - Y_array[0]               \n\
                    sub     %[Result], %[Y], %[Y0]             # Yin - Y_array[0]                         \n\
                    mullw   %[Result], %[Result], %[Ny]        # (Yin - Y_array[0] ) * Ny                 \n\
                    divwu   %[Result], %[Result], %[Y1]        # calculate approx index and call it as n  \n\
                    lbzux   %[Y1], %[Y_array], %[Result]       # fetch Y_array[n]                         \n\
                    add     %[A], %[A], %[Result]              # calculate BaseIndex                      \n\
                    cmpw    cr0, %[Y], %[Y1]                   # compare Yin and Y_array[n]               \n\
                    blt     cr0, L13F_%=                       # jump if lesser                           \n\
                    beq     L90F_%=                            # jump if equal                            \n\
            L15B_%=:                                           # perform forward linear search            \n\
                    mr      %[Y0], %[Y1]                       # assign Y_array[n] to Y0                  \n\
                    lbzu    %[Y1], 1(%[Y_array])               # fetch Y_array[n+1]                       \n\
                    cmpw    cr0, %[Y], %[Y1]                   # compare Yin and Y_array[n+1]             \n\
                    blt     cr0, L17F_%=                       # branch out if it is lesser               \n\
                    addi    %[A], %[A], 1                      # increment n to find indexY               \n\
                    bgt     cr0, L15B_%=                       # loop through till it is greater          \n\
                    beq     cr0, L90F_%=                       # jump if equal                            \n\
            L13B_%=:                                           # perform backward linear search           \n\
                    mr      %[Y1], %[Y0]                       # assign Y_array[n+1] to Y1                \n\
            L13F_%=:subi    %[A], %[A], 1                      # decrement n to find indexY               \n\
                    lbzu    %[Y0], -1(%[Y_array])              # fetch Y_array[n-1]                       \n\
                    cmpw    cr0, %[Y], %[Y0]                   # compare Yin and Y_array[n-1]             \n\
                    blt     cr0, L13B_%=                       # loop through till it is lesser           \n\
                    beq     L90F_%=                            # branch out if it is equal                \n\
            L17F_%=:                                           # LowerX calculation                       \n\
                    sub     %[Y1], %[Y1], %[Y0]                # dY10=Y_array[indexY+1] - Y_array[indexY] \n\
                    subf    %[Y0], %[Y0], %[Y]                 # find dY = Yin - Y_array[indexY]          \n\
                    slwi    %[Y0], %[Y0], 16                   # scale dY by 65536                        \n\
                    divwu   %[Y0], %[Y0], %[Y1]                # RatioY = dY / dY10                       \n\
                    addi    %[Y1], %[Y0], 1                    # Round off factor calculation for RatioY  \n\
                    lbzux   %[Result], %[Val_array], %[A]      # LowerY = Val_array[BaseIndex]            \n\
                    lbz     %[A], 1(%[Val_array])              # UpperY = Val_array[BaseIndex+1]          \n\
                    subf.   %[A], %[Result], %[A]              # UpperY - LowerY                          \n\
                    beq     cr0, L18F_%=                       # if equal LowerX = LowerY                 \n\
                    iselgt  %[X_array], %[Y1], %[Y0]           # choose Round off factor for rising curve \n\
                    mullw   %[X_array], %[X_array], %[A]       # (UpperY - LowerY) * RatioY               \n\
                    srwi    %[X_array], %[X_array], 16         # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X_array]   # LowerX=LowerY + (UpperY-LowerY) * RatioY \n\
            L18F_%=:                                                                                      \n\
                    cmpwi   cr0, %[t], 0                       # check if flag is reset                   \n\
                    beq     cr0, L99F_%=                       # exit if yes since RatioX will be zero    \n\
                    lbzux   %[Nx], %[Val_array], %[Ny]         # LowerY = Val_array[BaseIndex + Ny]       \n\
                    lbz     %[Ny], 1(%[Val_array])             # UpperY = Val_array[BaseIndex + Ny + 1]   \n\
                    subf.   %[Ny], %[Nx], %[Ny]                # UpperY - LowerY                          \n\
                    beq     cr0, L19F_%=                       # if equal UpperX = LowerY                 \n\
                    iselgt  %[X_array], %[Y1], %[Y0]           # choose Round off factor for rising curve \n\
                    mullw   %[X_array], %[X_array], %[Ny]      # (UpperY - LowerY) * RatioY               \n\
                    srwi    %[X_array], %[X_array], 16         # unscale by 65536                         \n\
                    add     %[Nx], %[Nx], %[X_array]           # UpperX=LowerY + (UpperY-LowerY) * RatioY \n\
            L19F_%=:                                                                                      \n\
                    rlwinm  %[Nx], %[Nx], 0, 24, 31            # extract only uint8 interpolation value   \n\
                    rlwinm  %[Result], %[Result], 0, 24, 31    # extract only uint8 interpolation value   \n\
                    subf.   %[A], %[Result], %[Nx]             # UpperX - LowerX                          \n\
                    beq     cr0, L99F_%=                       # if zero then Result = LowerX             \n\
                    b       L95F_%=                            # else find LowerX+(UpperX-LowerX)*RatioX  \n\
            L90F_%=:                                           # Simplified Z-calculation (dY=0)          \n\
                    lbzux   %[Result], %[Val_array], %[A]      # Result = Val_array[BaseIndex]            \n\
                    cmpwi   cr0, %[t], 0                       # check if flag is zero                    \n\
                    beq     cr0, L99F_%=                       # if yes then exit                         \n\
                                                    # else RatioY=0 && Y_array[0] <= Yin <= Y_array[Ny-1] \n\
                    lbzx    %[A], %[Val_array], %[Ny]          # Z1=Val_array[BaseIndex+Ny]               \n\
                    subf.   %[A], %[Result], %[A]              # dX = Z1 - Result                         \n\
                    beq     cr0, L99F_%=                       # exit if dX=0                             \n\
            L95F_%=:slwi    %[X], %[t], 16                     # scale dX by 65536                        \n\
                    divwu   %[X], %[X], %[X1]                  # RatioX = dX / dX10                       \n\
                    addi    %[Y], %[X], 1                      # Round off factor calculation for RatioX  \n\
                    iselgt  %[X], %[Y], %[X]                   # choose Round off factor for rising curve \n\
                    mullw   %[X], %[X], %[A]                   # (UpperX - LowerX) * RatioX               \n\
                    srwi    %[X], %[X], 16                     # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X]         # Result=UpperX + (UpperX-LowerX) * RatioX \n\
            L99F_%=:                                                                                      \n\
                     ": [X0] "=b" (X0_u32), [X1] "=b" (X1_u32),
                        [Y0] "=b" (Y0_u32), [Y1] "=b" (Y1_u32), [t] "=b" (temp_u32),
                        [A] "=b" (Address_u32), [Result] "=b" (Result_u32),
                        [X_array] "+b" (X_array), [Y_array] "+b" (Y_array), [Val_array] "+b" (Val_array), 
                        [X] "+b" (X_s32), [Y] "+b" (Y_u32), [Nx] "+b" (Nx_s32), [Ny] "+b" (Ny_s32)
                      : 
                      : "cc", "memory" );

    /* MISRA RULE 9.1 VIOLATION: Variable Result_u32 is set in assembler code. */
    /* MR12 RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    return (uint8)Result_u32;
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE sint8 rba_IfxMPCCommon_Prv_IntIpoMap_s8s8_s8_Inl(sint8 Xin, sint8 Yin, sint8 Nx, sint8 Ny, 
                                                              const sint8* X_array, const sint8* Y_array, 
                                                              const sint8* Val_array)
{
    sint32  Result_s32;  
    uint32  X0_u32;      
    uint32  X1_u32;      
    uint32  Y0_u32;      
    uint32  Y1_u32;      
    uint32  Address_u32; 
    uint32  X2_u32;
    sint32  X_s32  = (sint32) Xin;      /* to avoid corruption of values at the higher bits */
    sint32  Y_s32  = (sint32) Yin;      /* to avoid corruption of values at the higher bits */
    sint32  Nx_s32 = (sint32) Nx;       /* to avoid corruption of values at the higher bits */
    sint32  Ny_s32 = (sint32) Ny;       /* to avoid corruption of values at the higher bits */
    
    asm volatile (" lbz     %[X2], 0(%[X_array])               # load X_array[0]                          \n\
                    extsb   %[X2], %[X2]                       # Sign extension                           \n\
                    cmpw    cr0, %[X], %[X2]                   # check if Xin <= X_array[0]               \n\
                    li      %[A], 0                            # initialize                               \n\
                    li      %[X0], 0                           # initialize                               \n\
                    ble       L10F_%=                          # if yes then make a jump                  \n\
                    subi    %[A], %[Nx], 1                     # obtain the maximum array index, Nx-1     \n\
                    lbzx    %[X1], %[X_array], %[A]            # fetch biggest X_array, i.e. X_array[Nx-1]\n\
                    extsb   %[X1], %[X1]                       # Sign extension                           \n\
                    cmpw    cr0, %[X], %[X1]                   # check if Xin >= X_array[Nx-1]            \n\
                    bge     cr0,  L9F_%=                       # if yes then make a jump                  \n\
                    sub     %[X1], %[X1], %[X2]                # X_array[Nx-1] - X_array[0]               \n\
                    sub     %[A], %[X], %[X2]                  # Xin - X_array[0]                         \n\
                    mullw   %[A], %[A], %[Nx]                  # (Xin - X_array[0] ) * Nx                 \n\
                    divwu   %[A], %[A], %[X1]                  # calculate approx index and call it as n  \n\
                    lbzux   %[X1], %[X_array], %[A]            # fetch X_array[n]                         \n\
                    extsb   %[X1], %[X1]                       # Sign extension                           \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n]               \n\
                    blt     L3F_%=                             # jump if lesser                           \n\
                    beq      cr0, L9F_%=                       # jump to search Yin in Y-array            \n\
            L1B_%=:                                            # perform forward linear search            \n\
                    mr      %[X2], %[X1]                       # assign X_array[n] to X0                  \n\
                    lbzu    %[X1], 1(%[X_array])               # fetch X_array[n+1]                       \n\
                    extsb   %[X1], %[X1]                       # Sign extension                           \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n+1]             \n\
                    blt     cr0, L7F_%=                        # branch out if it is lesser               \n\
                    addi    %[A], %[A], 1                      # increment n to find indexX               \n\
                    bgt     cr0, L1B_%=                        # loop through till it is greater          \n\
                    beq     L9F_%=                             # jump to search Yin in Y-array            \n\
            L2B_%=:                                            # perform backward linear search           \n\
                    mr      %[X1], %[X2]                       # assign X_array[n+1] to X1                \n\
            L3F_%=: subi    %[A], %[A], 1                      # decrement n to find indexX               \n\
                    lbzu    %[X2], -1(%[X_array])              # fetch X_array[n-1]                       \n\
                    extsb   %[X2], %[X2]                       # Sign extension                           \n\
                    cmpw    cr0, %[X], %[X2]                   # compare Xin and X_array[n-1]             \n\
                    blt     cr0, L2B_%=                        # loop through till it is lesser           \n\
            L7F_%=:                                                                                       \n\
                    sub     %[X1], %[X1], %[X2]                # dx10=X_array[indexX+1] - X_array[indexX] \n\
                    sub     %[X0], %[X], %[X2]                 # find dX = Xin - X_array[indexX]          \n\
            L9F_%=:                                                                                       \n\
                    mullw   %[A], %[A], %[Ny]                  # calculate indexX * Ny                    \n\
            L10F_%=:                                                                                      \n\
                    lbz     %[Y0], 0(%[Y_array])               # load Y_array[0]                          \n\
                    extsb   %[Y0], %[Y0]                       # extend sign                              \n\
                    cmpw    cr0, %[Y], %[Y0]                   # check if Yin <= Y_array[0]               \n\
                    ble       L90F_%=                          # if yes then make a jump                  \n\
                    subi    %[Result], %[Ny], 1                # obtain the maximum array index, Ny-1     \n\
                    lbzx    %[Y1], %[Y_array], %[Result]       # fetch biggest Y_array, i.e. Y_array[Ny-1]\n\
                    extsb   %[Y1], %[Y1]                       # extend sign                              \n\
                    cmpw    cr0, %[Y], %[Y1]                   # check if Yin < Y_array[Ny-1]             \n\
                    blt     cr0, L12F_%=                       # if yes continue searching                \n\
                    add     %[A], %[A], %[Result]              # calculate BaseIndex                      \n\
                    bge       L90F_%=                          # make a jump to find the result           \n\
            L12F_%=:                                                                                      \n\
                    sub     %[Y1], %[Y1], %[Y0]                # Y_array[Ny-1] - Y_array[0]               \n\
                    sub     %[Result], %[Y], %[Y0]             # Yin - Y_array[0]                         \n\
                    mullw   %[Result], %[Result], %[Ny]        # (Yin - Y_array[0] ) * Ny                 \n\
                    divwu   %[Result], %[Result], %[Y1]        # calculate approx index and call it as n  \n\
                    lbzux   %[Y1], %[Y_array], %[Result]       # fetch Y_array[n]                         \n\
                    extsb   %[Y1], %[Y1]                       # extend sign                              \n\
                    add     %[A], %[A], %[Result]              # calculate BaseIndex                      \n\
                    cmpw    cr0, %[Y], %[Y1]                   # compare Yin and Y_array[n]               \n\
                    blt     cr0, L13F_%=                       # jump if lesser                           \n\
                    beq      cr0, L90F_%=                      # jump if equal                            \n\
            L15B_%=:                                           # perform forward linear search            \n\
                    mr      %[Y0], %[Y1]                       # assign Y_array[n] to Y0                  \n\
                    lbzu    %[Y1], 1(%[Y_array])               # fetch Y_array[n+1]                       \n\
                    extsb   %[Y1], %[Y1]                       # extend sign                              \n\
                    cmpw    cr0, %[Y], %[Y1]                   # compare Yin and Y_array[n+1]             \n\
                    blt     cr0, L17F_%=                       # branch out if it is lesser               \n\
                    addi    %[A], %[A], 1                      # increment n to find indexY               \n\
                    bgt     cr0, L15B_%=                       # loop through till it is greater          \n\
                    beq     cr0, L90F_%=                       # jump if equal                            \n\
            L13B_%=:                                           # perform backward linear search           \n\
                    mr      %[Y1], %[Y0]                       # assign Y_array[n+1] to Y1                \n\
            L13F_%=:subi    %[A], %[A], 1                      # decrement n to find indexY               \n\
                    lbzu    %[Y0], -1(%[Y_array])              # fetch Y_array[n-1]                       \n\
                    extsb   %[Y0], %[Y0]                       # extend sign                              \n\
                    cmpw    cr0, %[Y], %[Y0]                   # compare Yin and Y_array[n-1]             \n\
                    blt     cr0, L13B_%=                       # loop through till it is lesser           \n\
                    beq     cr0, L90F_%=                       # branch out if it is equal                \n\
            L17F_%=:                                           # LowerX calculation                       \n\
                    sub     %[Y1], %[Y1], %[Y0]                # dY10=Y_array[indexY+1] - Y_array[indexY] \n\
                    subf    %[Y0], %[Y0], %[Y]                 # find dY = Yin - Y_array[indexY]          \n\
                    slwi    %[Y0], %[Y0], 16                   # scale dY by 65536                        \n\
                    divwu   %[Y0], %[Y0], %[Y1]                # RatioY = dY / dY10                       \n\
                    addi    %[Y1], %[Y0], 1                    # Round off factor calculation for RatioY  \n\
                    lbzux   %[Result], %[Val_array], %[A]      # LowerY = Val_array[BaseIndex]            \n\
                    extsb   %[Result], %[Result]               # extend sign                              \n\
                    lbz     %[A], 1(%[Val_array])              # UpperY = Val_array[BaseIndex+1]          \n\
                    extsb   %[A], %[A]                         # extend sign                              \n\
                    subf.   %[A], %[Result], %[A]              # UpperY - LowerY                          \n\
                    beq     cr0, L18F_%=                       # if equal LowerX = LowerY                 \n\
                    iselgt  %[X_array], %[Y1], %[Y0]           # choose Round off factor for rising curve \n\
                    mullw   %[X_array], %[X_array], %[A]       # (UpperY - LowerY) * RatioY               \n\
                    srwi    %[X_array], %[X_array], 16         # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X_array]   # LowerX=LowerY + (UpperY-LowerY) * RatioY \n\
                    extsb   %[Result], %[Result]               # extend sign                              \n\
            L18F_%=:                                                                                      \n\
                    cmpwi   cr0, %[X0], 0                      # check if flag is reset                   \n\
                    beq     cr0, L99F_%=                       # exit if yes since RatioX will be zero    \n\
                    lbzux   %[Nx], %[Val_array], %[Ny]         # LowerY = Val_array[BaseIndex + Ny]       \n\
                    extsb   %[Nx], %[Nx]                       # extend sign                              \n\
                    lbz     %[Ny], 1(%[Val_array])             # UpperY = Val_array[BaseIndex + Ny + 1]   \n\
                    extsb   %[Ny], %[Ny]                       # extend sign                              \n\
                    subf.   %[Ny], %[Nx], %[Ny]                # UpperY - LowerY                          \n\
                    beq     cr0, L19F_%=                       # if equal UpperX = LowerY                 \n\
                    iselgt  %[X_array], %[Y1], %[Y0]           # choose Round off factor for rising curve \n\
                    mullw   %[X_array], %[X_array], %[Ny]      # (UpperY - LowerY) * RatioY               \n\
                    srwi    %[X_array], %[X_array], 16         # unscale by 65536                         \n\
                    add     %[Nx], %[Nx], %[X_array]           # UpperX=LowerY + (UpperY-LowerY) * RatioY \n\
                    extsb   %[Nx], %[Nx]                       # extend sign                              \n\
            L19F_%=:                                                                                      \n\
                    subf.   %[A], %[Result], %[Nx]             # UpperX - LowerX                          \n\
                    beq     cr0, L99F_%=                       # if zero then Result = LowerX             \n\
                    b       L95F_%=                            # else find LowerX+(UpperX-LowerX)*RatioX  \n\
            L90F_%=:                                           # calculate Result                         \n\
                    lbzux   %[Result], %[Val_array], %[A]      # Result = Val_array[BaseIndex]            \n\
                    extsb   %[Result], %[Result]               # extend sign                              \n\
                    cmpwi   cr0, %[X0], 0                      # check if flag is zero                    \n\
                    beq     cr0, L99F_%=                       # if yes then exit                         \n\
                                                    # else RatioY=0 && Y_array[0] <= Yin <= Y_array[Ny-1] \n\
                    lbzx    %[A], %[Val_array], %[Ny]          # Z1=Val_array[BaseIndex+Ny]               \n\
                    extsb   %[A], %[A]                         # extend sign                              \n\
                    subf.   %[A], %[Result], %[A]              # dX = Z1 - Result                         \n\
                    beq     cr0, L99F_%=                       # exit if dX=0                             \n\
            L95F_%=:slwi    %[X0], %[X0], 16                   # scale dX by 65536                        \n\
                    divwu   %[X0], %[X0], %[X1]                # RatioX = dX / dX10                       \n\
                    addi    %[X1], %[X0], 1                    # Round off factor calculation for RatioX  \n\
                    iselgt  %[X0], %[X1], %[X0]                # choose Round off factor for rising curve \n\
                    mullw   %[X0], %[X0], %[A]                 # (UpperX - LowerX) * RatioX               \n\
                    srwi    %[X0], %[X0], 16                   # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X0]        # Result=UpperX + (UpperX-LowerX) * RatioX \n\
            L99F_%=:                                                                                      \n\
                     ": [X0] "=&b" (X0_u32), [X1] "=&b" (X1_u32), [A] "=&b" (Address_u32), [X2] "=&b" (X2_u32),
                        [Y0] "=&b" (Y0_u32), [Y1] "=&b" (Y1_u32), [X_array] "+b" (X_array),
                        [Y_array] "+b" (Y_array), [Val_array] "+b" (Val_array), [Result] "=&b" (Result_s32),
                        [Nx] "+b" (Nx_s32), [Ny] "+b" (Ny_s32)
                      : [X] "b" (X_s32), [Y] "b" (Y_s32)
                      : "cc", "memory" );

    /* MISRA RULE 9.1 VIOLATION: Variable Result_s8 is set in assembler code. */
    /* MR12 RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    return (sint8) Result_s32;
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE uint8 rba_IfxMPCCommon_Prv_IntIpoMap_s8s8_u8_Inl(sint8 Xin, sint8 Yin, sint8 Nx, sint8 Ny, 
                                                              const sint8* X_array, const sint8* Y_array, 
                                                              const uint8* Val_array)
{
    uint32  Result_u32; 
    uint32  X0_u32;     
    uint32  X1_u32;     
    uint32  Y0_u32;     
    uint32  Y1_u32;     
    uint32  Address_u32;
    uint32  X2_u32;
    sint32  X_s32  = (sint32) Xin;      /* to avoid corruption of values at the higher bits */
    sint32  Y_s32  = (sint32) Yin;      /* to avoid corruption of values at the higher bits */
    sint32  Nx_s32 = (sint32) Nx;       /* to avoid corruption of values at the higher bits */
    sint32  Ny_s32 = (sint32) Ny;       /* to avoid corruption of values at the higher bits */
    
    asm volatile (" lbz     %[X2], 0(%[X_array])               # load X_array[0]                          \n\
                    extsb   %[X2], %[X2]                       # Sign extension                           \n\
                    cmpw    cr0, %[X], %[X2]                   # check if Xin <= X_array[0]               \n\
                    li      %[A], 0                            # initialize                               \n\
                    li      %[X0], 0                           # initialize                               \n\
                    ble     cr0, L10F_%=                       # if yes then make a jump                  \n\
                    subi    %[A], %[Nx], 1                     # obtain the maximum array index, Nx-1     \n\
                    lbzx    %[X1], %[X_array], %[A]            # fetch biggest X_array, i.e. X_array[Nx-1]\n\
                    extsb   %[X1], %[X1]                       # Sign extension                           \n\
                    cmpw    cr0, %[X], %[X1]                   # check if Xin >= X_array[Nx-1]            \n\
                    bge       L9F_%=                           # if yes then make a jump                  \n\
                    sub     %[X1], %[X1], %[X2]                # X_array[Nx-1] - X_array[0]               \n\
                    sub     %[A], %[X], %[X2]                  # Xin - X_array[0]                         \n\
                    mullw   %[A], %[A], %[Nx]                  # (Xin - X_array[0] ) * Nx                 \n\
                    divwu   %[A], %[A], %[X1]                  # calculate approx index and call it as n  \n\
                    lbzux   %[X1], %[X_array], %[A]            # fetch X_array[n]                         \n\
                    extsb   %[X1], %[X1]                       # Sign extension                           \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n]               \n\
                    blt     L3F_%=                             # jump if lesser                           \n\
                    beq      cr0, L9F_%=                       # jump to search Yin in Y-array            \n\
            L1B_%=:                                            # perform forward linear search            \n\
                    mr      %[X2], %[X1]                       # assign X_array[n] to X0                  \n\
                    lbzu    %[X1], 1(%[X_array])               # fetch X_array[n+1]                       \n\
                    extsb   %[X1], %[X1]                       # Sign extension                           \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n+1]             \n\
                    blt     cr0, L7F_%=                        # branch out if it is lesser               \n\
                    addi    %[A], %[A], 1                      # increment n to find indexX               \n\
                    bgt     cr0, L1B_%=                        # loop through till it is greater          \n\
                    beq     L9F_%=                             # jump to search Yin in Y-array            \n\
            L2B_%=:                                            # perform backward linear search           \n\
                    mr      %[X1], %[X2]                       # assign X_array[n+1] to X1                \n\
            L3F_%=: subi    %[A], %[A], 1                      # decrement n to find indexX               \n\
                    lbzu    %[X2], -1(%[X_array])              # fetch X_array[n-1]                       \n\
                    extsb   %[X2], %[X2]                       # Sign extension                           \n\
                    cmpw    cr0, %[X], %[X2]                   # compare Xin and X_array[n-1]             \n\
                    blt     cr0, L2B_%=                        # loop through till it is lesser           \n\
            L7F_%=:                                                                                       \n\
                    sub     %[X1], %[X1], %[X2]                # dx10=X_array[indexX+1] - X_array[indexX] \n\
                    sub     %[X0], %[X], %[X2]                 # find dX = Xin - X_array[indexX]          \n\
            L9F_%=:                                                                                       \n\
                    mullw   %[A], %[A], %[Ny]                  # calculate indexX * Ny                    \n\
            L10F_%=:                                                                                      \n\
                    lbz     %[Y0], 0(%[Y_array])               # load Y_array[0]                          \n\
                    extsb   %[Y0], %[Y0]                       # extend sign                              \n\
                    cmpw    cr0, %[Y], %[Y0]                   # check if Yin <= Y_array[0]               \n\
                    ble      cr0, L90F_%=                      # if yes then make a jump                  \n\
                    subi    %[Result], %[Ny], 1                # obtain the maximum array index, Ny-1     \n\
                    lbzx    %[Y1], %[Y_array], %[Result]       # fetch biggest Y_array, i.e. Y_array[Ny-1]\n\
                    extsb   %[Y1], %[Y1]                       # extend sign                              \n\
                    cmpw    cr0, %[Y], %[Y1]                   # check if Yin < Y_array[Ny-1]             \n\
                    blt     cr0, L12F_%=                       # if yes continue searching                \n\
                    add     %[A], %[A], %[Result]              # calculate BaseIndex                      \n\
                    b       L90F_%=                            # make a jump to find the result           \n\
            L12F_%=:                                                                                      \n\
                    sub     %[Y1], %[Y1], %[Y0]                # Y_array[Ny-1] - Y_array[0]               \n\
                    sub     %[Result], %[Y], %[Y0]             # Yin - Y_array[0]                         \n\
                    mullw   %[Result], %[Result], %[Ny]        # (Yin - Y_array[0] ) * Ny                 \n\
                    divwu   %[Result], %[Result], %[Y1]        # calculate approx index and call it as n  \n\
                    lbzux   %[Y1], %[Y_array], %[Result]       # fetch Y_array[n]                         \n\
                    extsb   %[Y1], %[Y1]                       # extend sign                              \n\
                    add     %[A], %[A], %[Result]              # calculate BaseIndex                      \n\
                    cmpw    cr0, %[Y], %[Y1]                   # compare Yin and Y_array[n]               \n\
                    blt     cr0, L13F_%=                       # jump if lesser                           \n\
                    beq      cr0, L90F_%=                      # jump if equal                            \n\
            L15B_%=:                                           # perform forward linear search            \n\
                    mr      %[Y0], %[Y1]                       # assign Y_array[n] to Y0                  \n\
                    lbzu    %[Y1], 1(%[Y_array])               # fetch Y_array[n+1]                       \n\
                    extsb   %[Y1], %[Y1]                       # extend sign                              \n\
                    cmpw    cr0, %[Y], %[Y1]                   # compare Yin and Y_array[n+1]             \n\
                    blt     cr0, L17F_%=                       # branch out if it is lesser               \n\
                    addi    %[A], %[A], 1                      # increment n to find indexY               \n\
                    bgt     cr0, L15B_%=                       # loop through till it is greater          \n\
                    beq     cr0, L90F_%=                       # jump if equal                            \n\
            L13B_%=:                                           # perform backward linear search           \n\
                    mr      %[Y1], %[Y0]                       # assign Y_array[n+1] to Y1                \n\
            L13F_%=:subi    %[A], %[A], 1                      # decrement n to find indexY               \n\
                    lbzu    %[Y0], -1(%[Y_array])              # fetch Y_array[n-1]                       \n\
                    extsb   %[Y0], %[Y0]                       # extend sign                              \n\
                    cmpw    cr0, %[Y], %[Y0]                   # compare Yin and Y_array[n-1]             \n\
                    blt     cr0, L13B_%=                       # loop through till it is lesser           \n\
                    beq     cr0, L90F_%=                       # branch out if it is equal                \n\
            L17F_%=:                                           # LowerX calculation                       \n\
                    sub     %[Y1], %[Y1], %[Y0]                # dY10=Y_array[indexY+1] - Y_array[indexY] \n\
                    subf    %[Y0], %[Y0], %[Y]                 # find dY = Yin - Y_array[indexY]          \n\
                    slwi    %[Y0], %[Y0], 16                   # scale dY by 65536                        \n\
                    divwu   %[Y0], %[Y0], %[Y1]                # RatioY = dY / dY10                       \n\
                    addi    %[Y1], %[Y0], 1                    # Round off factor calculation for RatioY  \n\
                    lbzux   %[Result], %[Val_array], %[A]      # LowerY = Val_array[BaseIndex]            \n\
                    lbz     %[A], 1(%[Val_array])              # UpperY = Val_array[BaseIndex+1]          \n\
                    subf.   %[A], %[Result], %[A]              # UpperY - LowerY                          \n\
                    beq     cr0, L18F_%=                       # if equal LowerX = LowerY                 \n\
                    iselgt  %[X_array], %[Y1], %[Y0]           # choose Round off factor for rising curve \n\
                    mullw   %[X_array], %[X_array], %[A]       # (UpperY - LowerY) * RatioY               \n\
                    srwi    %[X_array], %[X_array], 16         # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X_array]   # LowerX=LowerY + (UpperY-LowerY) * RatioY \n\
            L18F_%=:                                                                                      \n\
                    cmpwi   cr0, %[X0], 0                      # check if flag is reset                   \n\
                    beq     cr0, L99F_%=                       # exit if yes since RatioX will be zero    \n\
                    lbzux   %[Nx], %[Val_array], %[Ny]         # LowerY = Val_array[BaseIndex + Ny]       \n\
                    lbz     %[Ny], 1(%[Val_array])             # UpperY = Val_array[BaseIndex + Ny + 1]   \n\
                    subf.   %[Ny], %[Nx], %[Ny]                # UpperY - LowerY                          \n\
                    beq     cr0, L19F_%=                       # if equal UpperX = LowerY                 \n\
                    iselgt  %[X_array], %[Y1], %[Y0]           # choose Round off factor for rising curve \n\
                    mullw   %[X_array], %[X_array], %[Ny]      # (UpperY - LowerY) * RatioY               \n\
                    srwi    %[X_array], %[X_array], 16         # unscale by 65536                         \n\
                    add     %[Nx], %[Nx], %[X_array]           # UpperX=LowerY + (UpperY-LowerY) * RatioY \n\
            L19F_%=:                                                                                      \n\
                    rlwinm  %[Nx], %[Nx], 0, 24, 31            # extract only uint8 interpolation value   \n\
                    rlwinm  %[Result], %[Result], 0, 24, 31    # extract only uint8 interpolation value   \n\
                    subf.   %[A], %[Result], %[Nx]             # UpperX - LowerX                          \n\
                    beq     cr0, L99F_%=                       # if zero then Result = LowerX             \n\
                    b       L95F_%=                            # else find LowerX+(UpperX-LowerX)*RatioX  \n\
            L90F_%=:                                           # Simplified Z-calculation (dY=0)          \n\
                    lbzux   %[Result], %[Val_array], %[A]      # Result = Val_array[BaseIndex]            \n\
                    cmpwi   cr0, %[X0], 0                      # check if flag is zero                    \n\
                    beq     cr0, L99F_%=                       # if yes then exit                         \n\
                                                    # else RatioY=0 && Y_array[0] <= Yin <= Y_array[Ny-1] \n\
                    lbzx    %[A], %[Val_array], %[Ny]          # Z1=Val_array[BaseIndex+Ny]               \n\
                    subf.   %[A], %[Result], %[A]              # dX = Z1 - Result                         \n\
                    beq     cr0, L99F_%=                       # exit if dX=0                             \n\
            L95F_%=:slwi    %[X0], %[X0], 16                   # scale dX by 65536                        \n\
                    divwu   %[X0], %[X0], %[X1]                # RatioX = dX / dX10                       \n\
                    addi    %[X1], %[X0], 1                    # Round off factor calculation for RatioX  \n\
                    iselgt  %[X0], %[X1], %[X0]                # choose Round off factor for rising curve \n\
                    mullw   %[X0], %[X0], %[A]                 # (UpperX - LowerX) * RatioX               \n\
                    srwi    %[X0], %[X0], 16                   # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X0]        # Result=UpperX + (UpperX-LowerX) * RatioX \n\
            L99F_%=:                                                                                      \n\
                     ": [X0] "=&b" (X0_u32), [X1] "=&b" (X1_u32), [A] "=&b" (Address_u32), [X2] "=&b" (X2_u32),
                        [Y0] "=&b" (Y0_u32), [Y1] "=&b" (Y1_u32), [X_array] "+b" (X_array),
                        [Y_array] "+b" (Y_array), [Val_array] "+b" (Val_array), [Result] "=&b" (Result_u32),
                        [Nx] "+b" (Nx_s32), [Ny] "+b" (Ny_s32)
                      : [X] "b" (X_s32), [Y] "b" (Y_s32)
                      : "cc", "memory" );

    /* MISRA RULE 9.1 VIOLATION: Variable Result_u8 is set in assembler code. */
    /* MR12 RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    return (uint8) Result_u32;
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE sint16 rba_IfxMPCCommon_Prv_IntIpoMap_u16s16_s16_Inl(uint16 Xin, sint16 Yin, uint16 Nx, uint16 Ny, 
                                                                  const uint16* X_array, const sint16* Y_array, 
                                                                  const sint16* Val_array)
{
    sint32  Result_s32;  
    uint32  X0_u32;      
    uint32  X1_u32;      
    uint32  Y0_u32;      
    uint32  Y1_u32;      
    uint32  Address_u32; 
    uint32  X2_u32;
    sint32  X_s32  = (sint32) Xin;          /* to avoid corruption of values at the higher bits */
    sint32  Y_s32  = (sint32) Yin;          /* to avoid corruption of values at the higher bits */
    sint32  Nx_s32 = (sint32) Nx;           /* to avoid corruption of values at the higher bits */
    sint32  Ny_s32 = (sint32) Ny;           /* to avoid corruption of values at the higher bits */
    
    asm volatile (" lhz     %[X2], 0(%[X_array])               # load X_array[0]                          \n\
                    cmpw    cr0, %[X], %[X2]                   # check if Xin <= X_array[0]               \n\
                    li      %[A], 0                            # make indexX as zero                      \n\
                    li      %[X0], 0                           # reset the flag for special cases         \n\
                    ble     cr0,  L10F_%=                      # if yes then make a jump                  \n\
                    subi    %[Y0], %[Nx], 1                    # obtain the maximum array index, Nx-1     \n\
                    slwi    %[A], %[Y0], 1                     # obtain the double byte length            \n\
                    lhzx    %[X1], %[X_array], %[A]            # fetch biggest X_array, i.e. X_array[Nx-1]\n\
                    cmpw    cr0, %[X], %[X1]                   # check if Xin >= X_array[Nx-1]            \n\
                    bge     cr0,  L9F_%=                       # if yes then make a jump                  \n\
                    sub     %[X1], %[X1], %[X2]                # X_array[Nx-1] - X_array[0]               \n\
                    sub     %[A], %[X], %[X2]                  # Xin - X_array[0]                         \n\
                    mullw   %[A], %[A], %[Nx]                  # (Xin - X_array[0] ) * Nx                 \n\
                    divwu   %[A], %[A], %[X1]                  # calculate approx index and call it as n  \n\
                    slwi    %[A], %[A], 1                      # obtain the double byte length            \n\
                    lhzux   %[X1], %[X_array], %[A]            # fetch X_array[n]                         \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n]               \n\
                    blt     L3F_%=                             # jump if lesser                           \n\
                    beq      cr0, L9F_%=                       # jump to search Yin in Y-array            \n\
            L1B_%=:                                            # perform forward linear search            \n\
                    mr      %[X2], %[X1]                       # assign X_array[n] to X0                  \n\
                    lhzu    %[X1], 2(%[X_array])               # fetch X_array[n+1]                       \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n+1]             \n\
                    blt     cr0, L7F_%=                        # branch out if it is lesser               \n\
                    addi    %[A], %[A], 2                      # increment n to find indexX               \n\
                    bgt     cr0, L1B_%=                        # loop through till it is greater          \n\
                    beq     L9F_%=                             # jump to search Yin in Y-array            \n\
            L2B_%=:                                            # perform backward linear search           \n\
                    mr      %[X1], %[X2]                       # assign X_array[n+1] to X1                \n\
            L3F_%=: subi    %[A], %[A], 2                      # decrement n to find indexX               \n\
                    lhzu    %[X2], -2(%[X_array])              # fetch X_array[n-1]                       \n\
                    cmpw    cr0, %[X], %[X2]                   # compare Xin and X_array[n-1]             \n\
                    blt     cr0, L2B_%=                        # loop through till it is lesser           \n\
            L7F_%=:                                                                                       \n\
                    sub     %[X1], %[X1], %[X2]                # dx10=X_array[indexX+1] - X_array[indexX] \n\
                    sub     %[X0], %[X], %[X2]                 # find dX = Xin - X_array[indexX]          \n\
            L9F_%=:                                                                                       \n\
                    mullw   %[A], %[A], %[Ny]                  # calculate indexX * Ny                    \n\
            L10F_%=:                                                                                      \n\
                    lha     %[Y0], 0(%[Y_array])               # load Y_array[0]                          \n\
                    cmpw    cr0, %[Y], %[Y0]                   # check if Yin <= Y_array[0]               \n\
                    ble       L90F_%=                          # if yes then make a jump                  \n\
                    subi    %[Result], %[Ny], 1                # obtain the maximum array index, Ny-1     \n\
                    slwi    %[Result], %[Result], 1            # obtain the double byte length            \n\
                    lhax    %[Y1], %[Y_array], %[Result]       # fetch biggest Y_array, i.e. Y_array[Ny-1]\n\
                    cmpw    cr0, %[Y], %[Y1]                   # check if Yin < Y_array[Ny-1]             \n\
                    blt     cr0, L12F_%=                       # if yes continue searching                \n\
                    add     %[A], %[A], %[Result]              # calculate BaseIndex                      \n\
                    b       L90F_%=                            # make a jump to find the result           \n\
            L12F_%=:                                                                                      \n\
                    sub     %[Y1], %[Y1], %[Y0]                # Y_array[Ny-1] - Y_array[0]               \n\
                    sub     %[Result], %[Y], %[Y0]             # Yin - Y_array[0]                         \n\
                    mullw   %[Result], %[Result], %[Ny]        # (Yin - Y_array[0] ) * Ny                 \n\
                    divwu   %[Result], %[Result], %[Y1]        # calculate approx index and call it as n  \n\
                    slwi    %[Result], %[Result], 1            # obtain the double byte length            \n\
                    lhaux   %[Y1], %[Y_array], %[Result]       # fetch Y_array[n]                         \n\
                    add     %[A], %[A], %[Result]              # calculate BaseIndex                      \n\
                    cmpw    cr0, %[Y], %[Y1]                   # compare Yin and Y_array[n]               \n\
                    blt     cr0, L13F_%=                       # jump if lesser                           \n\
                    beq      cr0, L90F_%=                      # jump if equal                            \n\
            L15B_%=:                                           # perform forward linear search            \n\
                    mr      %[Y0], %[Y1]                       # assign Y_array[n] to Y0                  \n\
                    lhau    %[Y1], 2(%[Y_array])               # fetch Y_array[n+1]                       \n\
                    cmpw    cr0, %[Y], %[Y1]                   # compare Yin and Y_array[n+1]             \n\
                    blt     cr0, L17F_%=                       # branch out if it is lesser               \n\
                    addi    %[A], %[A], 2                      # increment n to find indexY               \n\
                    bgt     cr0, L15B_%=                       # loop through till it is greater          \n\
                    beq     cr0, L90F_%=                       # jump if equal                            \n\
            L13B_%=:                                           # perform backward linear search           \n\
                    mr      %[Y1], %[Y0]                       # assign Y_array[n+1] to Y1                \n\
            L13F_%=:subi    %[A], %[A], 2                      # decrement n to find indexY               \n\
                    lhau    %[Y0], -2(%[Y_array])              # fetch Y_array[n-1]                       \n\
                    cmpw    cr0, %[Y], %[Y0]                   # compare Yin and Y_array[n-1]             \n\
                    blt     cr0, L13B_%=                       # loop through till it is lesser           \n\
                    beq     cr0, L90F_%=                       # branch out if it is equal                \n\
            L17F_%=:                                           # LowerX calculation                       \n\
                    sub     %[Y1], %[Y1], %[Y0]                # dY10=Y_array[indexY+1] - Y_array[indexY] \n\
                    subf    %[Y0], %[Y0], %[Y]                 # find dY = Yin - Y_array[indexY]          \n\
                    slwi    %[Y0], %[Y0], 16                   # scale dY by 65536                        \n\
                    divwu   %[Y0], %[Y0], %[Y1]                # RatioY = dY / dY10                       \n\
                    addi    %[Y1], %[Y0], 1                    # Round off factor calculation for RatioY  \n\
                    lhaux   %[Result], %[Val_array], %[A]      # LowerY = Val_array[BaseIndex]            \n\
                    lha     %[A], 2(%[Val_array])              # UpperY = Val_array[BaseIndex+1]          \n\
                    subf.   %[A], %[Result], %[A]              # UpperY - LowerY                          \n\
                    beq     cr0, L18F_%=                       # if equal LowerX = LowerY                 \n\
                    iselgt  %[X_array], %[Y1], %[Y0]           # choose Round off factor for rising curve \n\
                    mullw   %[X_array], %[X_array], %[A]       # (UpperY - LowerY) * RatioY               \n\
                    srwi    %[X_array], %[X_array], 16         # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X_array]   # LowerX=LowerY + (UpperY-LowerY) * RatioY \n\
                    extsh   %[Result], %[Result]               # extend sign                              \n\
            L18F_%=:                                                                                      \n\
                    cmpwi   cr0, %[X0], 0                      # check if flag is reset                   \n\
                    beq     cr0, L99F_%=                       # exit if yes since RatioX will be zero    \n\
                    slwi    %[X_array], %[Ny], 1               # obtain the double byte length of Ny      \n\
                    lhaux   %[Nx], %[Val_array], %[X_array]    # LowerY = Val_array[BaseIndex + Ny]       \n\
                    lha     %[Ny], 2(%[Val_array])             # UpperY = Val_array[BaseIndex + Ny + 1]   \n\
                    subf.   %[Ny], %[Nx], %[Ny]                # UpperY - LowerY                          \n\
                    beq     cr0, L19F_%=                       # if equal UpperX = LowerY                 \n\
                    iselgt  %[X_array], %[Y1], %[Y0]           # choose Round off factor for rising curve \n\
                    mullw   %[X_array], %[X_array], %[Ny]      # (UpperY - LowerY) * RatioY               \n\
                    srwi    %[X_array], %[X_array], 16         # unscale by 65536                         \n\
                    add     %[Nx], %[Nx], %[X_array]           # UpperX=LowerY + (UpperY-LowerY) * RatioY \n\
                    extsh   %[Nx], %[Nx]                       # extend sign                              \n\
            L19F_%=:                                                                                      \n\
                    subf.   %[A], %[Result], %[Nx]             # UpperX - LowerX                          \n\
                    beq     cr0, L99F_%=                       # if zero then Result = LowerX             \n\
                    b       L95F_%=                            # else find LowerX+(UpperX-LowerX)*RatioX  \n\
            L90F_%=:                                           # calculate Result                         \n\
                    lhaux   %[Result], %[Val_array], %[A]      # Result = Val_array[BaseIndex]            \n\
                    cmpwi   cr0, %[X0], 0                      # check if flag is zero                    \n\
                    beq     cr0, L99F_%=                       # if yes then exit                         \n\
                                                    # else RatioY=0 && Y_array[0] <= Yin <= Y_array[Ny-1] \n\
                    slwi    %[Ny], %[Ny], 1                    # obtain the double byte length of Ny      \n\
                    lhax    %[A], %[Val_array], %[Ny]          # Z1=Val_array[BaseIndex+Ny]               \n\
                    subf.   %[A], %[Result], %[A]              # dX = Z1 - Result                         \n\
                    beq     cr0, L99F_%=                       # exit if dX=0                             \n\
            L95F_%=:slwi    %[X], %[X0], 16                    # scale dX by 65536                        \n\
                    divwu   %[X], %[X], %[X1]                  # RatioX = dX / dX10                       \n\
                    addi    %[Y], %[X], 1                      # Round off factor calculation for RatioX  \n\
                    iselgt  %[X], %[Y], %[X]                   # choose Round off factor for rising curve \n\
                    mullw   %[X], %[X], %[A]                   # (UpperX - LowerX) * RatioX               \n\
                    srwi    %[X], %[X], 16                     # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X]         # Result=UpperX + (UpperX-LowerX) * RatioX \n\
            L99F_%=:                                                                                      \n\
                     ": [X0] "=b" (X0_u32), [X1] "=b" (X1_u32), [A] "=b" (Address_u32), [X2] "=b" (X2_u32),
                        [Y0] "=b" (Y0_u32),  [Y1] "=b" (Y1_u32), [X_array] "+b" (X_array), 
                        [Y_array] "+b" (Y_array), [Val_array] "+b" (Val_array), [Result] "=b" (Result_s32),
                        [X] "+b" (X_s32), [Y] "+b" (Y_s32), [Nx] "+b" (Nx_s32), [Ny] "+b" (Ny_s32)
                      : : "cc", "memory" );

    /* MISRA RULE 9.1 VIOLATION: Variable Result_s16 is set in assembler code. */
    /* MR12 RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    return (sint16) Result_s32;
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE sint8 rba_IfxMPCCommon_Prv_IntIpoMap_u16s16_s8_Inl(uint16 Xin, sint16 Yin, uint16 Nx, uint16 Ny, 
                                                                const uint16* X_array, const sint16* Y_array, 
                                                                const sint8* Val_array)
{
    sint32  Result_s32; 
    uint32  X0_u32;     
    uint32  X1_u32;     
    uint32  Y0_u32;     
    uint32  Y1_u32;     
    uint32  Address_u32;
    uint32  X2_u32;
    sint32  X_s32  = (sint32) Xin;          /* to avoid corruption of values at the higher bits */
    sint32  Y_s32  = (sint32) Yin;          /* to avoid corruption of values at the higher bits */
    sint32  Nx_s32 = (sint32) Nx;           /* to avoid corruption of values at the higher bits */
    sint32  Ny_s32 = (sint32) Ny;           /* to avoid corruption of values at the higher bits */
    
    asm volatile (" lhz     %[X2], 0(%[X_array])               # load X_array[0]                          \n\
                    cmpw    cr0, %[X], %[X2]                   # check if Xin <= X_array[0]               \n\
                    li      %[A], 0                            # make indexX as zero                      \n\
                    li      %[X0], 0                           # reset the flag for special cases         \n\
                    ble     cr0,  L10F_%=                      # if yes then make a jump                  \n\
                    subi    %[A], %[Nx], 1                     # obtain the maximum array index, Nx-1     \n\
                    slwi    %[Y0], %[A], 1                     # obtain the double byte length            \n\
                    lhzx    %[X1], %[X_array], %[Y0]           # fetch biggest X_array, i.e. X_array[Nx-1]\n\
                    cmpw    cr0, %[X], %[X1]                   # check if Xin >= X_array[Nx-1]            \n\
                    bge       L9F_%=                           # if yes then make a jump                  \n\
                    sub     %[X1], %[X1], %[X2]                # X_array[Nx-1] - X_array[0]               \n\
                    sub     %[A], %[X], %[X2]                  # Xin - X_array[0]                         \n\
                    mullw   %[A], %[A], %[Nx]                  # (Xin - X_array[0] ) * Nx                 \n\
                    divwu   %[A], %[A], %[X1]                  # calculate approx index and call it as n  \n\
                    slwi    %[Y0], %[A], 1                     # obtain the double byte length            \n\
                    lhzux   %[X1], %[X_array], %[Y0]           # fetch X_array[n]                         \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n]               \n\
                    blt     L3F_%=                             # jump if lesser                           \n\
                    beq      cr0, L9F_%=                       # jump to search Yin in Y-array            \n\
            L1B_%=:                                            # perform forward linear search            \n\
                    mr      %[X2], %[X1]                       # assign X_array[n] to X0                  \n\
                    lhzu    %[X1], 2(%[X_array])               # fetch X_array[n+1]                       \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n+1]             \n\
                    blt     cr0, L7F_%=                        # branch out if it is lesser               \n\
                    addi    %[A], %[A], 1                      # increment n to find indexX               \n\
                    bgt     cr0, L1B_%=                        # loop through till it is greater          \n\
                    beq     L9F_%=                             # jump to search Yin in Y-array            \n\
            L2B_%=:                                            # perform backward linear search           \n\
                    mr      %[X1], %[X2]                       # assign X_array[n+1] to X1                \n\
            L3F_%=: subi    %[A], %[A], 1                      # decrement n to find indexX               \n\
                    lhzu    %[X2], -2(%[X_array])              # fetch X_array[n-1]                       \n\
                    cmpw    cr0, %[X], %[X2]                   # compare Xin and X_array[n-1]             \n\
                    blt     cr0, L2B_%=                        # loop through till it is lesser           \n\
            L7F_%=:                                                                                       \n\
                    sub     %[X1], %[X1], %[X2]                # dx10=X_array[indexX+1] - X_array[indexX] \n\
                    sub     %[X0], %[X], %[X2]                 # find dX = Xin - X_array[indexX]          \n\
            L9F_%=:                                                                                       \n\
                    mullw   %[A], %[A], %[Ny]                  # calculate indexX * Ny                    \n\
            L10F_%=:                                                                                      \n\
                    lha     %[Y0], 0(%[Y_array])               # load Y_array[0]                          \n\
                    cmpw    cr0, %[Y], %[Y0]                   # check if Yin <= Y_array[0]               \n\
                    ble       L90F_%=                          # if yes then make a jump                  \n\
                    subi    %[Result], %[Ny], 1                # obtain the maximum array index, Ny-1     \n\
                    slwi    %[X_array], %[Result], 1           # obtain the double byte length            \n\
                    lhax    %[Y1], %[Y_array], %[X_array]      # fetch biggest Y_array, i.e. Y_array[Ny-1]\n\
                    cmpw    cr0, %[Y], %[Y1]                   # check if Yin < Y_array[Ny-1]             \n\
                    blt     cr0, L12F_%=                       # if yes continue searching                \n\
                    add     %[A], %[A], %[Result]              # calculate BaseIndex                      \n\
                    b       L90F_%=                            # make a jump to find the result           \n\
            L12F_%=:                                                                                      \n\
                    sub     %[Y1], %[Y1], %[Y0]                # Y_array[Ny-1] - Y_array[0]               \n\
                    sub     %[Result], %[Y], %[Y0]             # Yin - Y_array[0]                         \n\
                    mullw   %[Result], %[Result], %[Ny]        # (Yin - Y_array[0] ) * Ny                 \n\
                    divwu   %[Result], %[Result], %[Y1]        # calculate approx index and call it as n  \n\
                    slwi    %[X_array], %[Result], 1           # obtain the double byte length            \n\
                    lhaux   %[Y1], %[Y_array], %[X_array]      # fetch Y_array[n]                         \n\
                    add     %[A], %[A], %[Result]              # calculate BaseIndex                      \n\
                    cmpw    cr0, %[Y], %[Y1]                   # compare Yin and Y_array[n]               \n\
                    blt     cr0, L13F_%=                       # jump if lesser                           \n\
                    beq     cr0,  L90F_%=                      # jump if equal                            \n\
            L15B_%=:                                           # perform forward linear search            \n\
                    mr      %[Y0], %[Y1]                       # assign Y_array[n] to Y0                  \n\
                    lhau    %[Y1], 2(%[Y_array])               # fetch Y_array[n+1]                       \n\
                    cmpw    cr0, %[Y], %[Y1]                   # compare Yin and Y_array[n+1]             \n\
                    blt     cr0, L17F_%=                       # branch out if it is lesser               \n\
                    addi    %[A], %[A], 1                      # increment n to find indexY               \n\
                    bgt     cr0, L15B_%=                       # loop through till it is greater          \n\
                    beq     cr0, L90F_%=                       # jump if equal                            \n\
            L13B_%=:                                           # perform backward linear search           \n\
                    mr      %[Y1], %[Y0]                       # assign Y_array[n+1] to Y1                \n\
            L13F_%=:subi    %[A], %[A], 1                      # decrement n to find indexY               \n\
                    lhau    %[Y0], -2(%[Y_array])              # fetch Y_array[n-1]                       \n\
                    cmpw    cr0, %[Y], %[Y0]                   # compare Yin and Y_array[n-1]             \n\
                    blt     cr0, L13B_%=                       # loop through till it is lesser           \n\
                    beq     cr0, L90F_%=                       # branch out if it is equal                \n\
            L17F_%=:                                           # LowerX calculation                       \n\
                    sub     %[Y1], %[Y1], %[Y0]                # dY10=Y_array[indexY+1] - Y_array[indexY] \n\
                    subf    %[Y0], %[Y0], %[Y]                 # find dY = Yin - Y_array[indexY]          \n\
                    slwi    %[Y0], %[Y0], 16                   # scale dY by 65536                        \n\
                    divwu   %[Y0], %[Y0], %[Y1]                # RatioY = dY / dY10                       \n\
                    addi    %[Y1], %[Y0], 1                    # Round off factor calculation for RatioY  \n\
                    lbzux   %[Result], %[Val_array], %[A]      # LowerY = Val_array[BaseIndex]            \n\
                    extsb   %[Result], %[Result]               # Sign extension                           \n\
                    lbz     %[A], 1(%[Val_array])              # UpperY = Val_array[BaseIndex+1]          \n\
                    extsb   %[A], %[A]                         # Sign extension                           \n\
                    subf.   %[A], %[Result], %[A]              # UpperY - LowerY                          \n\
                    beq     cr0, L18F_%=                       # if equal LowerX = LowerY                 \n\
                    iselgt  %[X_array], %[Y1], %[Y0]           # choose Round off factor for rising curve \n\
                    mullw   %[X_array], %[X_array], %[A]       # (UpperY - LowerY) * RatioY               \n\
                    srwi    %[X_array], %[X_array], 16         # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X_array]   # LowerX=LowerY + (UpperY-LowerY) * RatioY \n\
                    extsb   %[Result], %[Result]               # extend sign                              \n\
            L18F_%=:                                                                                      \n\
                    cmpwi   cr0, %[X0], 0                      # check if flag is reset                   \n\
                    beq     cr0, L99F_%=                       # exit if yes since RatioX will be zero    \n\
                    lbzux   %[Nx], %[Val_array], %[Ny]         # LowerY = Val_array[BaseIndex + Ny]       \n\
                    extsb   %[Nx], %[Nx]                       # Sign extension                           \n\
                    lbz     %[Ny], 1(%[Val_array])             # UpperY = Val_array[BaseIndex + Ny + 1]   \n\
                    extsb   %[Ny], %[Ny]                       # Sign extension                           \n\
                    subf.   %[Ny], %[Nx], %[Ny]                # UpperY - LowerY                          \n\
                    beq     cr0, L19F_%=                       # if equal UpperX = LowerY                 \n\
                    iselgt  %[X_array], %[Y1], %[Y0]           # choose Round off factor for rising curve \n\
                    mullw   %[X_array], %[X_array], %[Ny]      # (UpperY - LowerY) * RatioY               \n\
                    srwi    %[X_array], %[X_array], 16         # unscale by 65536                         \n\
                    add     %[Nx], %[Nx], %[X_array]           # UpperX=LowerY + (UpperY-LowerY) * RatioY \n\
                    extsb   %[Nx], %[Nx]                       # extend sign                              \n\
            L19F_%=:                                                                                      \n\
                    subf.   %[A], %[Result], %[Nx]             # UpperX - LowerX                          \n\
                    beq     cr0, L99F_%=                       # if zero then Result = LowerX             \n\
                    b       L95F_%=                            # else find LowerX+(UpperX-LowerX)*RatioX  \n\
            L90F_%=:                                           # calculate Result                         \n\
                    lbzux   %[Result], %[Val_array], %[A]      # Result = Val_array[BaseIndex]            \n\
                    extsb   %[Result], %[Result]               # Sign extension                           \n\
                    cmpwi   cr0, %[X0], 0                      # check if flag is zero                    \n\
                    beq     cr0, L99F_%=                       # if yes then exit                         \n\
                                                    # else RatioY=0 && Y_array[0] <= Yin <= Y_array[Ny-1] \n\
                    lbzx    %[A], %[Val_array], %[Ny]          # Z1=Val_array[BaseIndex+Ny]               \n\
                    extsb   %[A], %[A]                         # Sign extension                           \n\
                    subf.   %[A], %[Result], %[A]              # dX = Z1 - Result                         \n\
                    beq     cr0, L99F_%=                       # exit if dX=0                             \n\
            L95F_%=:slwi    %[X0], %[X0], 16                   # scale dX by 65536                        \n\
                    divwu   %[X0], %[X0], %[X1]                # RatioX = dX / dX10                       \n\
                    addi    %[X1], %[X0], 1                    # Round off factor calculation for RatioX  \n\
                    iselgt  %[X0], %[X1], %[X0]                # choose Round off factor for rising curve \n\
                    mullw   %[X0], %[X0], %[A]                 # (UpperX - LowerX) * RatioX               \n\
                    srwi    %[X0], %[X0], 16                   # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X0]        # Result=UpperX + (UpperX-LowerX) * RatioX \n\
            L99F_%=:                                                                                      \n\
                     ": [X0] "=&b" (X0_u32), [X1] "=&b" (X1_u32), [A] "=&b" (Address_u32), [X2] "=&b" (X2_u32),
                        [Y0] "=&b" (Y0_u32), [Y1] "=&b" (Y1_u32), [X_array] "+b" (X_array),
                        [Y_array] "+b" (Y_array), [Val_array] "+b" (Val_array), [Result] "=&b" (Result_s32),
                        [Nx] "+b" (Nx_s32), [Ny] "+b" (Ny_s32)
                      : [X] "b" (X_s32), [Y] "b" (Y_s32)
                      : "cc", "memory" );

    /* MISRA RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    /* MR12 RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    return (sint8) Result_s32;

}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE uint16 rba_IfxMPCCommon_Prv_IntIpoMap_u16s16_u16_Inl(uint16 Xin, sint16 Yin, uint16 Nx, uint16 Ny, 
                                                                  const uint16* X_array, const sint16* Y_array, 
                                                                  const uint16* Val_array)
{
    uint32  Result_u32; 
    uint32  X0_u32;     
    uint32  X1_u32;     
    uint32  Y0_u32;     
    uint32  Y1_u32;     
    uint32  Address_u32;
    uint32  X2_u32;
    sint32  X_s32  = (sint32) Xin;          /* to avoid corruption of values at the higher bits */
    sint32  Y_s32  = (sint32) Yin;          /* to avoid corruption of values at the higher bits */
    sint32  Nx_s32 = (sint32) Nx;           /* to avoid corruption of values at the higher bits */
    sint32  Ny_s32 = (sint32) Ny;           /* to avoid corruption of values at the higher bits */
    
    asm volatile (" lhz     %[X2], 0(%[X_array])               # load X_array[0]                          \n\
                    cmpw    cr0, %[X], %[X2]                   # check if Xin <= X_array[0]               \n\
                    li      %[A], 0                            # make indexX as zero                      \n\
                    li      %[X0], 0                           # reset the flag for special cases         \n\
                    ble     cr0, L10F_%=                       # if yes then make a jump                  \n\
                    subi    %[Y0], %[Nx], 1                    # obtain the maximum array index, Nx-1     \n\
                    slwi    %[A], %[Y0], 1                     # obtain the double byte length            \n\
                    lhzx    %[X1], %[X_array], %[A]            # fetch biggest X_array, i.e. X_array[Nx-1]\n\
                    cmpw    cr0, %[X], %[X1]                   # check if Xin >= X_array[Nx-1]            \n\
                    bge      cr0, L9F_%=                       # if yes then make a jump                  \n\
                    sub     %[X1], %[X1], %[X2]                # X_array[Nx-1] - X_array[0]               \n\
                    sub     %[A], %[X], %[X2]                  # Xin - X_array[0]                         \n\
                    mullw   %[A], %[A], %[Nx]                  # (Xin - X_array[0] ) * Nx                 \n\
                    divwu   %[A], %[A], %[X1]                  # calculate approx index and call it as n  \n\
                    slwi    %[A], %[A], 1                      # obtain the double byte length            \n\
                    lhzux   %[X1], %[X_array], %[A]            # fetch X_array[n]                         \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n]               \n\
                    blt     L3F_%=                             # jump if lesser                           \n\
                    beq      cr0, L9F_%=                       # jump to search Yin in Y-array            \n\
            L1B_%=:                                            # perform forward linear search            \n\
                    mr      %[X2], %[X1]                       # assign X_array[n] to X0                  \n\
                    lhzu    %[X1], 2(%[X_array])               # fetch X_array[n+1]                       \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n+1]             \n\
                    blt     cr0, L7F_%=                        # branch out if it is lesser               \n\
                    addi    %[A], %[A], 2                      # increment n to find indexX               \n\
                    bgt     cr0, L1B_%=                        # loop through till it is greater          \n\
                    beq     L9F_%=                             # jump to search Yin in Y-array            \n\
            L2B_%=:                                            # perform backward linear search           \n\
                    mr      %[X1], %[X2]                       # assign X_array[n+1] to X1                \n\
            L3F_%=: subi    %[A], %[A], 2                      # decrement n to find indexX               \n\
                    lhzu    %[X2], -2(%[X_array])              # fetch X_array[n-1]                       \n\
                    cmpw    cr0, %[X], %[X2]                   # compare Xin and X_array[n-1]             \n\
                    blt     cr0, L2B_%=                        # loop through till it is lesser           \n\
            L7F_%=:                                                                                       \n\
                    sub     %[X1], %[X1], %[X2]                # dx10=X_array[indexX+1] - X_array[indexX] \n\
                    sub     %[X0], %[X], %[X2]                 # find dX = Xin - X_array[indexX]          \n\
            L9F_%=:                                                                                       \n\
                    mullw   %[A], %[A], %[Ny]                  # calculate indexX * Ny                    \n\
            L10F_%=:                                                                                      \n\
                    lha     %[Y0], 0(%[Y_array])               # load Y_array[0]                          \n\
                    cmpw    cr0, %[Y], %[Y0]                   # check if Yin <= Y_array[0]               \n\
                    ble       L90F_%=                          # if yes then make a jump                  \n\
                    subi    %[Result], %[Ny], 1                # obtain the maximum array index, Ny-1     \n\
                    slwi    %[Result], %[Result], 1            # obtain the double byte length            \n\
                    lhax    %[Y1], %[Y_array], %[Result]       # fetch biggest Y_array, i.e. Y_array[Ny-1]\n\
                    cmpw    cr0, %[Y], %[Y1]                   # check if Yin < Y_array[Ny-1]             \n\
                    blt     cr0, L12F_%=                       # if yes continue searching                \n\
                    add     %[A], %[A], %[Result]              # calculate BaseIndex                      \n\
                    b       L90F_%=                            # make a jump to find the result           \n\
            L12F_%=:                                                                                      \n\
                    sub     %[Y1], %[Y1], %[Y0]                # Y_array[Ny-1] - Y_array[0]               \n\
                    sub     %[Result], %[Y], %[Y0]             # Yin - Y_array[0]                         \n\
                    mullw   %[Result], %[Result], %[Ny]        # (Yin - Y_array[0] ) * Ny                 \n\
                    divwu   %[Result], %[Result], %[Y1]        # calculate approx index and call it as n  \n\
                    slwi    %[Result], %[Result], 1            # obtain the double byte length            \n\
                    lhaux   %[Y1], %[Y_array], %[Result]       # fetch Y_array[n]                         \n\
                    add     %[A], %[A], %[Result]              # calculate BaseIndex                      \n\
                    cmpw    cr0, %[Y], %[Y1]                   # compare Yin and Y_array[n]               \n\
                    blt     cr0, L13F_%=                       # jump if lesser                           \n\
                    beq      cr0, L90F_%=                      # jump if equal                            \n\
            L15B_%=:                                           # perform forward linear search            \n\
                    mr      %[Y0], %[Y1]                       # assign Y_array[n] to Y0                  \n\
                    lhau    %[Y1], 2(%[Y_array])               # fetch Y_array[n+1]                       \n\
                    cmpw    cr0, %[Y], %[Y1]                   # compare Yin and Y_array[n+1]             \n\
                    blt     cr0, L17F_%=                       # branch out if it is lesser               \n\
                    addi    %[A], %[A], 2                      # increment n to find indexY               \n\
                    bgt     cr0, L15B_%=                       # loop through till it is greater          \n\
                    beq     cr0, L90F_%=                       # jump if equal                            \n\
            L13B_%=:                                           # perform backward linear search           \n\
                    mr      %[Y1], %[Y0]                       # assign Y_array[n+1] to Y1                \n\
            L13F_%=:subi    %[A], %[A], 2                      # decrement n to find indexY               \n\
                    lhau    %[Y0], -2(%[Y_array])              # fetch Y_array[n-1]                       \n\
                    cmpw    cr0, %[Y], %[Y0]                   # compare Yin and Y_array[n-1]             \n\
                    blt     cr0, L13B_%=                       # loop through till it is lesser           \n\
                    beq     cr0, L90F_%=                       # branch out if it is equal                \n\
            L17F_%=:                                           # LowerX calculation                       \n\
                    sub     %[Y1], %[Y1], %[Y0]                # dY10=Y_array[indexY+1] - Y_array[indexY] \n\
                    subf    %[Y0], %[Y0], %[Y]                 # find dY = Yin - Y_array[indexY]          \n\
                    slwi    %[Y0], %[Y0], 16                   # scale dY by 65536                        \n\
                    divwu   %[Y0], %[Y0], %[Y1]                # RatioY = dY / dY10                       \n\
                    addi    %[Y1], %[Y0], 1                    # Round off factor calculation for RatioY  \n\
                    lhzux   %[Result], %[Val_array], %[A]      # LowerY = Val_array[BaseIndex]            \n\
                    lhz     %[A], 2(%[Val_array])              # UpperY = Val_array[BaseIndex+1]          \n\
                    subf.   %[A], %[Result], %[A]              # UpperY - LowerY                          \n\
                    beq     cr0, L18F_%=                       # if equal LowerX = LowerY                 \n\
                    iselgt  %[X_array], %[Y1], %[Y0]           # choose Round off factor for rising curve \n\
                    mullw   %[X_array], %[X_array], %[A]       # (UpperY - LowerY) * RatioY               \n\
                    srwi    %[X_array], %[X_array], 16         # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X_array]   # LowerX=LowerY + (UpperY-LowerY) * RatioY \n\
            L18F_%=:                                                                                      \n\
                    cmpwi   cr0, %[X0], 0                      # check if flag is reset                   \n\
                    beq     cr0, L99F_%=                       # exit if yes since RatioX will be zero    \n\
                    slwi    %[X_array], %[Ny], 1               # obtain the double byte length of Ny      \n\
                    lhzux   %[Nx], %[Val_array], %[X_array]    # LowerY = Val_array[BaseIndex + Ny]       \n\
                    lhz     %[Ny], 2(%[Val_array])             # UpperY = Val_array[BaseIndex + Ny + 1]   \n\
                    subf.   %[Ny], %[Nx], %[Ny]                # UpperY - LowerY                          \n\
                    beq     cr0, L19F_%=                       # if equal UpperX = LowerY                 \n\
                    iselgt  %[X_array], %[Y1], %[Y0]           # choose Round off factor for rising curve \n\
                    mullw   %[X_array], %[X_array], %[Ny]      # (UpperY - LowerY) * RatioY               \n\
                    srwi    %[X_array], %[X_array], 16         # unscale by 65536                         \n\
                    add     %[Nx], %[Nx], %[X_array]           # UpperX=LowerY + (UpperY-LowerY) * RatioY \n\
            L19F_%=:                                                                                      \n\
                    rlwinm  %[Nx], %[Nx], 0, 16, 31            # extract only uint16 interpolation value  \n\
                    rlwinm  %[Result], %[Result], 0, 16, 31    # extract only uint16 interpolation value  \n\
                    subf.   %[A], %[Result], %[Nx]             # UpperX - LowerX                          \n\
                    beq     cr0, L99F_%=                       # if zero then Result = LowerX             \n\
                    b       L95F_%=                            # else find LowerX+(UpperX-LowerX)*RatioX  \n\
            L90F_%=:                                           # calculate Result                         \n\
                    lhzux   %[Result], %[Val_array], %[A]      # Result = Val_array[BaseIndex]            \n\
                    cmpwi   cr0, %[X0], 0                      # check if flag is zero                    \n\
                    beq     cr0, L99F_%=                       # if yes then exit                         \n\
                                                    # else RatioY=0 && Y_array[0] <= Yin <= Y_array[Ny-1] \n\
                    slwi    %[Ny], %[Ny], 1                    # obtain the double byte length of Ny      \n\
                    lhzx    %[A], %[Val_array], %[Ny]          # Z1=Val_array[BaseIndex+Ny]               \n\
                    subf.   %[A], %[Result], %[A]              # dX = Z1 - Result                         \n\
                    beq     cr0, L99F_%=                       # exit if dX=0                             \n\
            L95F_%=:slwi    %[X], %[X0], 16                    # scale dX by 65536                        \n\
                    divwu   %[X], %[X], %[X1]                  # RatioX = dX / dX10                       \n\
                    addi    %[Y], %[X], 1                      # Round off factor calculation for RatioX  \n\
                    iselgt  %[X], %[Y], %[X]                   # choose Round off factor for rising curve \n\
                    mullw   %[X], %[X], %[A]                   # (UpperX - LowerX) * RatioX               \n\
                    srwi    %[X], %[X], 16                     # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X]         # Result=UpperX + (UpperX-LowerX) * RatioX \n\
            L99F_%=:                                                                                      \n\
                     ": [X0] "=b" (X0_u32), [X1] "=b" (X1_u32), [A] "=b" (Address_u32), [X2] "=b" (X2_u32),
                        [Y0] "=b" (Y0_u32),  [Y1] "=b" (Y1_u32), [X_array] "+b" (X_array), 
                        [Y_array] "+b" (Y_array), [Val_array] "+b" (Val_array), [Result] "=b" (Result_u32),
                        [X] "+b" (X_s32), [Y] "+b" (Y_s32), [Nx] "+b" (Nx_s32), [Ny] "+b" (Ny_s32)
                      : : "cc", "memory" );

    /* MISRA RULE 9.1 VIOLATION: Variable Result_u16 is set in assembler code. */
    /* MR12 RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    return (uint16) Result_u32;
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE uint8 rba_IfxMPCCommon_Prv_IntIpoMap_u16s16_u8_Inl(uint16 Xin, sint16 Yin, uint16 Nx, uint16 Ny, 
                                                                const uint16* X_array, const sint16* Y_array, 
                                                                const uint8* Val_array)
{
    uint32  Result_u32; 
    uint32  X0_u32;     
    uint32  X1_u32;     
    uint32  Y0_u32;     
    uint32  Y1_u32;     
    uint32  Address_u32;
    uint32  X2_u32;
    sint32  X_s32  = (sint32) Xin;              /* to avoid corruption of values at the higher bits */
    sint32  Y_s32  = (sint32) Yin;              /* to avoid corruption of values at the higher bits */
    sint32  Nx_s32 = (sint32) Nx;               /* to avoid corruption of values at the higher bits */
    sint32  Ny_s32 = (sint32) Ny;               /* to avoid corruption of values at the higher bits */
    
    asm volatile (" lhz     %[X2], 0(%[X_array])               # load X_array[0]                          \n\
                    cmpw    cr0, %[X], %[X2]                   # check if Xin <= X_array[0]               \n\
                    li      %[A], 0                            # make indexX as zero                      \n\
                    li      %[X0], 0                           # reset the flag for special cases         \n\
                    ble     cr0, L10F_%=                       # if yes then make a jump                  \n\
                    subi    %[A], %[Nx], 1                     # obtain the maximum array index, Nx-1     \n\
                    slwi    %[Y0], %[A], 1                     # obtain the double byte length            \n\
                    lhzx    %[X1], %[X_array], %[Y0]           # fetch biggest X_array, i.e. X_array[Nx-1]\n\
                    cmpw    cr0, %[X], %[X1]                   # check if Xin >= X_array[Nx-1]            \n\
                    bge      cr0, L9F_%=                       # if yes then make a jump                  \n\
                    sub     %[X1], %[X1], %[X2]                # X_array[Nx-1] - X_array[0]               \n\
                    sub     %[A], %[X], %[X2]                  # Xin - X_array[0]                         \n\
                    mullw   %[A], %[A], %[Nx]                  # (Xin - X_array[0] ) * Nx                 \n\
                    divwu   %[A], %[A], %[X1]                  # calculate approx index and call it as n  \n\
                    slwi    %[Y0], %[A], 1                     # obtain the double byte length            \n\
                    lhzux   %[X1], %[X_array], %[Y0]           # fetch X_array[n]                         \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n]               \n\
                    blt     L3F_%=                             # jump if lesser                           \n\
                    beq      cr0, L9F_%=                       # jump to search Yin in Y-array            \n\
            L1B_%=:                                            # perform forward linear search            \n\
                    mr      %[X2], %[X1]                       # assign X_array[n] to X0                  \n\
                    lhzu    %[X1], 2(%[X_array])               # fetch X_array[n+1]                       \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n+1]             \n\
                    blt     cr0, L7F_%=                        # branch out if it is lesser               \n\
                    addi    %[A], %[A], 1                      # increment n to find indexX               \n\
                    bgt     cr0, L1B_%=                        # loop through till it is greater          \n\
                    beq     L9F_%=                             # jump to search Yin in Y-array            \n\
            L2B_%=:                                            # perform backward linear search           \n\
                    mr      %[X1], %[X2]                       # assign X_array[n+1] to X1                \n\
            L3F_%=: subi    %[A], %[A], 1                      # decrement n to find indexX               \n\
                    lhzu    %[X2], -2(%[X_array])              # fetch X_array[n-1]                       \n\
                    cmpw    cr0, %[X], %[X2]                   # compare Xin and X_array[n-1]             \n\
                    blt     cr0, L2B_%=                        # loop through till it is lesser           \n\
            L7F_%=:                                                                                       \n\
                    sub     %[X1], %[X1], %[X2]                # dx10=X_array[indexX+1] - X_array[indexX] \n\
                    sub     %[X0], %[X], %[X2]                 # find dX = Xin - X_array[indexX]          \n\
            L9F_%=:                                                                                       \n\
                    mullw   %[A], %[A], %[Ny]                  # calculate indexX * Ny                    \n\
            L10F_%=:                                                                                      \n\
                    lha     %[Y0], 0(%[Y_array])               # load Y_array[0]                          \n\
                    cmpw    cr0, %[Y], %[Y0]                   # check if Yin <= Y_array[0]               \n\
                    ble     cr0, L90F_%=                       # if yes then make a jump                  \n\
                    subi    %[Result], %[Ny], 1                # obtain the maximum array index, Ny-1     \n\
                    slwi    %[X_array], %[Result], 1           # obtain the double byte length            \n\
                    lhax    %[Y1], %[Y_array], %[X_array]      # fetch biggest Y_array, i.e. Y_array[Ny-1]\n\
                    cmpw    cr0, %[Y], %[Y1]                   # check if Yin < Y_array[Ny-1]             \n\
                    blt     cr0, L12F_%=                       # if yes continue searching                \n\
                    add     %[A], %[A], %[Result]              # calculate BaseIndex                      \n\
                    b       L90F_%=                            # make a jump to find the result           \n\
            L12F_%=:                                                                                      \n\
                    sub     %[Y1], %[Y1], %[Y0]                # Y_array[Ny-1] - Y_array[0]               \n\
                    sub     %[Result], %[Y], %[Y0]             # Yin - Y_array[0]                         \n\
                    mullw   %[Result], %[Result], %[Ny]        # (Yin - Y_array[0] ) * Ny                 \n\
                    divwu   %[Result], %[Result], %[Y1]        # calculate approx index and call it as n  \n\
                    slwi    %[X_array], %[Result], 1           # obtain the double byte length            \n\
                    lhaux   %[Y1], %[Y_array], %[X_array]      # fetch Y_array[n]                         \n\
                    add     %[A], %[A], %[Result]              # calculate BaseIndex                      \n\
                    cmpw    cr0, %[Y], %[Y1]                   # compare Yin and Y_array[n]               \n\
                    blt     cr0, L13F_%=                       # jump if lesser                           \n\
                    beq      cr0, L90F_%=                      # jump if equal                            \n\
            L15B_%=:                                           # perform forward linear search            \n\
                    mr      %[Y0], %[Y1]                       # assign Y_array[n] to Y0                  \n\
                    lhau    %[Y1], 2(%[Y_array])               # fetch Y_array[n+1]                       \n\
                    cmpw    cr0, %[Y], %[Y1]                   # compare Yin and Y_array[n+1]             \n\
                    blt     cr0, L17F_%=                       # branch out if it is lesser               \n\
                    addi    %[A], %[A], 1                      # increment n to find indexY               \n\
                    bgt     cr0, L15B_%=                       # loop through till it is greater          \n\
                    beq     cr0, L90F_%=                       # jump if equal                            \n\
            L13B_%=:                                           # perform backward linear search           \n\
                    mr      %[Y1], %[Y0]                       # assign Y_array[n+1] to Y1                \n\
            L13F_%=:subi    %[A], %[A], 1                      # decrement n to find indexY               \n\
                    lhau    %[Y0], -2(%[Y_array])              # fetch Y_array[n-1]                       \n\
                    cmpw    cr0, %[Y], %[Y0]                   # compare Yin and Y_array[n-1]             \n\
                    blt     cr0, L13B_%=                       # loop through till it is lesser           \n\
                    beq     cr0, L90F_%=                       # branch out if it is equal                \n\
            L17F_%=:                                           # LowerX calculation                       \n\
                    sub     %[Y1], %[Y1], %[Y0]                # dY10=Y_array[indexY+1] - Y_array[indexY] \n\
                    subf    %[Y0], %[Y0], %[Y]                 # find dY = Yin - Y_array[indexY]          \n\
                    slwi    %[Y0], %[Y0], 16                   # scale dY by 65536                        \n\
                    divwu   %[Y0], %[Y0], %[Y1]                # RatioY = dY / dY10                       \n\
                    addi    %[Y1], %[Y0], 1                    # Round off factor calculation for RatioY  \n\
                    lbzux   %[Result], %[Val_array], %[A]      # LowerY = Val_array[BaseIndex]            \n\
                    lbz     %[A], 1(%[Val_array])              # UpperY = Val_array[BaseIndex+1]          \n\
                    subf.   %[A], %[Result], %[A]              # UpperY - LowerY                          \n\
                    beq     cr0, L18F_%=                       # if equal LowerX = LowerY                 \n\
                    iselgt  %[X_array], %[Y1], %[Y0]           # choose Round off factor for rising curve \n\
                    mullw   %[X_array], %[X_array], %[A]       # (UpperY - LowerY) * RatioY               \n\
                    srwi    %[X_array], %[X_array], 16         # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X_array]   # LowerX=LowerY + (UpperY-LowerY) * RatioY \n\
            L18F_%=:                                                                                      \n\
                    cmpwi   cr0, %[X0], 0                      # check if flag is reset                   \n\
                    beq     cr0, L99F_%=                       # exit if yes since RatioX will be zero    \n\
                    lbzux   %[Nx], %[Val_array], %[Ny]         # LowerY = Val_array[BaseIndex + Ny]       \n\
                    lbz     %[Ny], 1(%[Val_array])             # UpperY = Val_array[BaseIndex + Ny + 1]   \n\
                    subf.   %[Ny], %[Nx], %[Ny]                # UpperY - LowerY                          \n\
                    beq     cr0, L19F_%=                       # if equal UpperX = LowerY                 \n\
                    iselgt  %[X_array], %[Y1], %[Y0]           # choose Round off factor for rising curve \n\
                    mullw   %[X_array], %[X_array], %[Ny]      # (UpperY - LowerY) * RatioY               \n\
                    srwi    %[X_array], %[X_array], 16         # unscale by 65536                         \n\
                    add     %[Nx], %[Nx], %[X_array]           # UpperX=LowerY + (UpperY-LowerY) * RatioY \n\
            L19F_%=:                                                                                      \n\
                    rlwinm  %[Nx], %[Nx], 0, 24, 31            # extract only uint8 interpolation value   \n\
                    rlwinm  %[Result], %[Result], 0, 24, 31    # extract only uint8 interpolation value   \n\
                    subf.   %[A], %[Result], %[Nx]             # UpperX - LowerX                          \n\
                    beq     cr0, L99F_%=                       # if zero then Result = LowerX             \n\
                    b       L95F_%=                            # else find LowerX+(UpperX-LowerX)*RatioX  \n\
            L90F_%=:                                           # calculate Result                         \n\
                    lbzux   %[Result], %[Val_array], %[A]      # Result = Val_array[BaseIndex]            \n\
                    cmpwi   cr0, %[X0], 0                      # check if flag is zero                    \n\
                    beq     cr0, L99F_%=                       # if yes then exit                         \n\
                                                    # else RatioY=0 && Y_array[0] <= Yin <= Y_array[Ny-1] \n\
                    lbzx    %[A], %[Val_array], %[Ny]          # Z1=Val_array[BaseIndex+Ny]               \n\
                    subf.   %[A], %[Result], %[A]              # dX = Z1 - Result                         \n\
                    beq     cr0, L99F_%=                       # exit if dX=0                             \n\
            L95F_%=:slwi    %[X0], %[X0], 16                   # scale dX by 65536                        \n\
                    divwu   %[X0], %[X0], %[X1]                # RatioX = dX / dX10                       \n\
                    addi    %[X1], %[X0], 1                    # Round off factor calculation for RatioX  \n\
                    iselgt  %[X0], %[X1], %[X0]                # choose Round off factor for rising curve \n\
                    mullw   %[X0], %[X0], %[A]                 # (UpperX - LowerX) * RatioX               \n\
                    srwi    %[X0], %[X0], 16                   # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X0]        # Result=UpperX + (UpperX-LowerX) * RatioX \n\
            L99F_%=:                                                                                      \n\
                     ": [X0] "=&b" (X0_u32), [X1] "=&b" (X1_u32), [A] "=&b" (Address_u32), [X2] "=&b" (X2_u32),
                        [Y0] "=&b" (Y0_u32), [Y1] "=&b" (Y1_u32), [X_array] "+b" (X_array),
                        [Y_array] "+b" (Y_array), [Val_array] "+b" (Val_array), [Result] "=&b" (Result_u32),
                        [Nx] "+b" (Nx_s32), [Ny] "+b" (Ny_s32)
                      : [X] "b" (X_s32), [Y] "b" (Y_s32)
                      : "cc", "memory" );

    /* MISRA RULE 9.1 VIOLATION: Variable Result_u32 is set in assembler code. */
    /* MR12 RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    return (uint8) Result_u32;
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE sint16 rba_IfxMPCCommon_Prv_IntIpoMap_u16u16_s16_Inl(uint16 Xin, uint16 Yin, uint16 Nx, uint16 Ny, 
                                                                  const uint16* X_array, const uint16* Y_array, 
                                                                  const sint16* Val_array)
{
    sint32  Result_s32;  
    uint32  X0_u32;      
    uint32  X1_u32;      
    uint32  Y0_u32;      
    uint32  Y1_u32;      
    uint32  Address_u32; 
    uint32  X2_u32;
    sint32  X_s32  = (sint32) Xin;          /* to avoid corruption of values at the higher bits */
    sint32  Y_s32  = (sint32) Yin;          /* to avoid corruption of values at the higher bits */
    sint32  Nx_s32 = (sint32) Nx;           /* to avoid corruption of values at the higher bits */
    sint32  Ny_s32 = (sint32) Ny;           /* to avoid corruption of values at the higher bits */
    
    asm volatile (" lhz     %[X2], 0(%[X_array])               # load X_array[0]                          \n\
                    cmpw    cr0, %[X], %[X2]                   # check if Xin <= X_array[0]               \n\
                    li      %[A], 0                            # make indexX as zero                      \n\
                    li      %[X0], 0                           # reset the flag for special cases         \n\
                    ble     cr0,  L10F_%=                      # if yes then make a jump                  \n\
                    subi    %[Y0], %[Nx], 1                    # obtain the maximum array index, Nx-1     \n\
                    slwi    %[A], %[Y0], 1                     # obtain the double byte length            \n\
                    lhzx    %[X1], %[X_array], %[A]            # fetch biggest X_array, i.e. X_array[Nx-1]\n\
                    cmpw    cr0, %[X], %[X1]                   # check if Xin >= X_array[Nx-1]            \n\
                    bge      cr0, L9F_%=                       # if yes then make a jump                  \n\
                    sub     %[X1], %[X1], %[X2]                # X_array[Nx-1] - X_array[0]               \n\
                    sub     %[A], %[X], %[X2]                  # Xin - X_array[0]                         \n\
                    mullw   %[A], %[A], %[Nx]                  # (Xin - X_array[0] ) * Nx                 \n\
                    divwu   %[A], %[A], %[X1]                  # calculate approx index and call it as n  \n\
                    slwi    %[A], %[A], 1                      # obtain the double byte length            \n\
                    lhzux   %[X1], %[X_array], %[A]            # fetch X_array[n]                         \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n]               \n\
                    blt     L3F_%=                             # jump if lesser                           \n\
                    beq      cr0, L9F_%=                       # jump to search Yin in Y-array            \n\
            L1B_%=:                                            # perform forward linear search            \n\
                    mr      %[X2], %[X1]                       # assign X_array[n] to X0                  \n\
                    lhzu    %[X1], 2(%[X_array])               # fetch X_array[n+1]                       \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n+1]             \n\
                    blt     cr0, L7F_%=                        # branch out if it is lesser               \n\
                    addi    %[A], %[A], 2                      # increment n to find indexX               \n\
                    bgt     cr0, L1B_%=                        # loop through till it is greater          \n\
                    beq     L9F_%=                             # jump to search Yin in Y-array            \n\
            L2B_%=:                                            # perform backward linear search           \n\
                    mr      %[X1], %[X2]                       # assign X_array[n+1] to X1                \n\
            L3F_%=: subi    %[A], %[A], 2                      # decrement n to find indexX               \n\
                    lhzu    %[X2], -2(%[X_array])              # fetch X_array[n-1]                       \n\
                    cmpw    cr0, %[X], %[X2]                   # compare Xin and X_array[n-1]             \n\
                    blt     cr0, L2B_%=                        # loop through till it is lesser           \n\
            L7F_%=:                                                                                       \n\
                    sub     %[X1], %[X1], %[X2]                # dx10=X_array[indexX+1] - X_array[indexX] \n\
                    sub     %[X0], %[X], %[X2]                 # find dX = Xin - X_array[indexX]          \n\
            L9F_%=:                                                                                       \n\
                    mullw   %[A], %[A], %[Ny]                  # calculate indexX * Ny                    \n\
            L10F_%=:                                                                                      \n\
                    lhz     %[Y0], 0(%[Y_array])               # load Y_array[0]                          \n\
                    cmpw    cr0, %[Y], %[Y0]                   # check if Yin <= Y_array[0]               \n\
                    ble      cr0, L90F_%=                      # if yes then make a jump                  \n\
                    subi    %[Result], %[Ny], 1                # obtain the maximum array index, Ny-1     \n\
                    slwi    %[Result], %[Result], 1            # obtain the double byte length            \n\
                    lhzx    %[Y1], %[Y_array], %[Result]       # fetch biggest Y_array, i.e. Y_array[Ny-1]\n\
                    cmpw    cr0, %[Y], %[Y1]                   # check if Yin < Y_array[Ny-1]             \n\
                    blt     cr0, L12F_%=                       # if yes continue searching                \n\
                    add     %[A], %[A], %[Result]              # calculate BaseIndex                      \n\
                    b       L90F_%=                            # make a jump to find the result           \n\
            L12F_%=:                                                                                      \n\
                    sub     %[Y1], %[Y1], %[Y0]                # Y_array[Ny-1] - Y_array[0]               \n\
                    sub     %[Result], %[Y], %[Y0]             # Yin - Y_array[0]                         \n\
                    mullw   %[Result], %[Result], %[Ny]        # (Yin - Y_array[0] ) * Ny                 \n\
                    divwu   %[Result], %[Result], %[Y1]        # calculate approx index and call it as n  \n\
                    slwi    %[Result], %[Result], 1            # obtain the double byte length            \n\
                    lhzux   %[Y1], %[Y_array], %[Result]       # fetch Y_array[n]                         \n\
                    add     %[A], %[A], %[Result]              # calculate BaseIndex                      \n\
                    cmpw    cr0, %[Y], %[Y1]                   # compare Yin and Y_array[n]               \n\
                    blt     cr0, L13F_%=                       # jump if lesser                           \n\
                    beq      cr0, L90F_%=                      # jump if equal                            \n\
            L15B_%=:                                           # perform forward linear search            \n\
                    mr      %[Y0], %[Y1]                       # assign Y_array[n] to Y0                  \n\
                    lhzu    %[Y1], 2(%[Y_array])               # fetch Y_array[n+1]                       \n\
                    cmpw    cr0, %[Y], %[Y1]                   # compare Yin and Y_array[n+1]             \n\
                    blt     cr0, L17F_%=                       # branch out if it is lesser               \n\
                    addi    %[A], %[A], 2                      # increment n to find indexY               \n\
                    bgt     cr0, L15B_%=                       # loop through till it is greater          \n\
                    beq     cr0, L90F_%=                       # jump if equal                            \n\
            L13B_%=:                                           # perform backward linear search           \n\
                    mr      %[Y1], %[Y0]                       # assign Y_array[n+1] to Y1                \n\
            L13F_%=:subi    %[A], %[A], 2                      # decrement n to find indexY               \n\
                    lhzu    %[Y0], -2(%[Y_array])              # fetch Y_array[n-1]                       \n\
                    cmpw    cr0, %[Y], %[Y0]                   # compare Yin and Y_array[n-1]             \n\
                    blt     cr0, L13B_%=                       # loop through till it is lesser           \n\
                    beq     cr0, L90F_%=                       # branch out if it is equal                \n\
            L17F_%=:                                           # LowerX calculation                       \n\
                    sub     %[Y1], %[Y1], %[Y0]                # dY10=Y_array[indexY+1] - Y_array[indexY] \n\
                    subf    %[Y0], %[Y0], %[Y]                 # find dY = Yin - Y_array[indexY]          \n\
                    slwi    %[Y0], %[Y0], 16                   # scale dY by 65536                        \n\
                    divwu   %[Y0], %[Y0], %[Y1]                # RatioY = dY / dY10                       \n\
                    addi    %[Y1], %[Y0], 1                    # Round off factor calculation for RatioY  \n\
                    lhaux   %[Result], %[Val_array], %[A]      # LowerY = Val_array[BaseIndex]            \n\
                    lha     %[A], 2(%[Val_array])              # UpperY = Val_array[BaseIndex+1]          \n\
                    subf.   %[A], %[Result], %[A]              # UpperY - LowerY                          \n\
                    beq     cr0, L18F_%=                       # if equal LowerX = LowerY                 \n\
                    iselgt  %[X_array], %[Y1], %[Y0]           # choose Round off factor for rising curve \n\
                    mullw   %[X_array], %[X_array], %[A]       # (UpperY - LowerY) * RatioY               \n\
                    srwi    %[X_array], %[X_array], 16         # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X_array]   # LowerX=LowerY + (UpperY-LowerY) * RatioY \n\
                    extsh   %[Result], %[Result]               # extend sign                              \n\
            L18F_%=:                                                                                      \n\
                    cmpwi   cr0, %[X0], 0                      # check if flag is reset                   \n\
                    beq     cr0, L99F_%=                       # exit if yes since RatioX will be zero    \n\
                    slwi    %[X_array], %[Ny], 1               # obtain the double byte length of Ny      \n\
                    lhaux   %[Nx], %[Val_array], %[X_array]    # LowerY = Val_array[BaseIndex + Ny]       \n\
                    lha     %[Ny], 2(%[Val_array])             # UpperY = Val_array[BaseIndex + Ny + 1]   \n\
                    subf.   %[Ny], %[Nx], %[Ny]                # UpperY - LowerY                          \n\
                    beq     cr0, L19F_%=                       # if equal UpperX = LowerY                 \n\
                    iselgt  %[X_array], %[Y1], %[Y0]           # choose Round off factor for rising curve \n\
                    mullw   %[X_array], %[X_array], %[Ny]      # (UpperY - LowerY) * RatioY               \n\
                    srwi    %[X_array], %[X_array], 16         # unscale by 65536                         \n\
                    add     %[Nx], %[Nx], %[X_array]           # UpperX=LowerY + (UpperY-LowerY) * RatioY \n\
                    extsh   %[Nx], %[Nx]                       # extend sign                              \n\
            L19F_%=:                                                                                      \n\
                    subf.   %[A], %[Result], %[Nx]             # UpperX - LowerX                          \n\
                    beq     cr0, L99F_%=                       # if zero then Result = LowerX             \n\
                    b       L95F_%=                            # else find LowerX+(UpperX-LowerX)*RatioX  \n\
            L90F_%=:                                           # calculate Result                         \n\
                    lhaux   %[Result], %[Val_array], %[A]      # Result = Val_array[BaseIndex]            \n\
                    cmpwi   cr0, %[X0], 0                      # check if flag is zero                    \n\
                    beq     cr0, L99F_%=                       # if yes then exit                         \n\
                                                    # else RatioY=0 && Y_array[0] <= Yin <= Y_array[Ny-1] \n\
                    slwi    %[Ny], %[Ny], 1                    # obtain the double byte length of Ny      \n\
                    lhax    %[A], %[Val_array], %[Ny]          # Z1=Val_array[BaseIndex+Ny]               \n\
                    subf.   %[A], %[Result], %[A]              # dX = Z1 - Result                         \n\
                    beq     cr0, L99F_%=                       # exit if dX=0                             \n\
            L95F_%=:slwi    %[X], %[X0], 16                    # scale dX by 65536                        \n\
                    divwu   %[X], %[X], %[X1]                  # RatioX = dX / dX10                       \n\
                    addi    %[Y], %[X], 1                      # Round off factor calculation for RatioX  \n\
                    iselgt  %[X], %[Y], %[X]                   # choose Round off factor for rising curve \n\
                    mullw   %[X], %[X], %[A]                   # (UpperX - LowerX) * RatioX               \n\
                    srwi    %[X], %[X], 16                     # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X]         # Result=UpperX + (UpperX-LowerX) * RatioX \n\
            L99F_%=:                                                                                      \n\
                     ": [X0] "=b" (X0_u32), [X1] "=b" (X1_u32), [A] "=b" (Address_u32), [X2] "=b" (X2_u32),
                        [Y0] "=b" (Y0_u32),  [Y1] "=b" (Y1_u32), [X_array] "+b" (X_array), 
                        [Y_array] "+b" (Y_array), [Val_array] "+b" (Val_array), [Result] "=b" (Result_s32),
                        [X] "+b" (X_s32), [Y] "+b" (Y_s32), [Nx] "+b" (Nx_s32), [Ny] "+b" (Ny_s32)
                      : : "cc", "memory" );

    /* MISRA RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    /* MR12 RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    return (sint16) Result_s32;
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE sint8 rba_IfxMPCCommon_Prv_IntIpoMap_u16u16_s8_Inl(uint16 Xin, uint16 Yin, uint16 Nx, uint16 Ny, 
                                                                const uint16* X_array, const uint16* Y_array, 
                                                                const sint8* Val_array)
{
    sint32  Result_s32; 
    uint32  X0_u32;     
    uint32  X1_u32;     
    uint32  Y0_u32;     
    uint32  Y1_u32;     
    uint32  Address_u32;
    uint32  X2_u32;
    sint32  X_s32  = (sint32) Xin;          /* to avoid corruption of values at the higher bits */
    sint32  Y_s32  = (sint32) Yin;          /* to avoid corruption of values at the higher bits */
    sint32  Nx_s32 = (sint32) Nx;           /* to avoid corruption of values at the higher bits */
    sint32  Ny_s32 = (sint32) Ny;           /* to avoid corruption of values at the higher bits */
    
    asm volatile (" lhz     %[X2], 0(%[X_array])               # load X_array[0]                          \n\
                    cmpw    cr0, %[X], %[X2]                   # check if Xin <= X_array[0]               \n\
                    li      %[A], 0                            # make indexX as zero                      \n\
                    li      %[X0], 0                           # reset the flag for special cases         \n\
                    ble     cr0,  L10F_%=                      # if yes then make a jump                  \n\
                    subi    %[A], %[Nx], 1                     # obtain the maximum array index, Nx-1     \n\
                    slwi    %[Y0], %[A], 1                     # obtain the double byte length            \n\
                    lhzx    %[X1], %[X_array], %[Y0]           # fetch biggest X_array, i.e. X_array[Nx-1]\n\
                    cmpw    cr0, %[X], %[X1]                   # check if Xin >= X_array[Nx-1]            \n\
                    bge      cr0, L9F_%=                       # if yes then make a jump                  \n\
                    sub     %[X1], %[X1], %[X2]                # X_array[Nx-1] - X_array[0]               \n\
                    sub     %[A], %[X], %[X2]                  # Xin - X_array[0]                         \n\
                    mullw   %[A], %[A], %[Nx]                  # (Xin - X_array[0] ) * Nx                 \n\
                    divwu   %[A], %[A], %[X1]                  # calculate approx index and call it as n  \n\
                    slwi    %[Y0], %[A], 1                     # obtain the double byte length            \n\
                    lhzux   %[X1], %[X_array], %[Y0]           # fetch X_array[n]                         \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n]               \n\
                    blt     L3F_%=                             # jump if lesser                           \n\
                    beq      cr0, L9F_%=                       # jump to search Yin in Y-array            \n\
            L1B_%=:                                            # perform forward linear search            \n\
                    mr      %[X2], %[X1]                       # assign X_array[n] to X0                  \n\
                    lhzu    %[X1], 2(%[X_array])               # fetch X_array[n+1]                       \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n+1]             \n\
                    blt     cr0, L7F_%=                        # branch out if it is lesser               \n\
                    addi    %[A], %[A], 1                      # increment n to find indexX               \n\
                    bgt     cr0, L1B_%=                        # loop through till it is greater          \n\
                    beq     L9F_%=                             # jump to search Yin in Y-array            \n\
            L2B_%=:                                            # perform backward linear search           \n\
                    mr      %[X1], %[X2]                       # assign X_array[n+1] to X1                \n\
            L3F_%=: subi    %[A], %[A], 1                      # decrement n to find indexX               \n\
                    lhzu    %[X2], -2(%[X_array])              # fetch X_array[n-1]                       \n\
                    cmpw    cr0, %[X], %[X2]                   # compare Xin and X_array[n-1]             \n\
                    blt     cr0, L2B_%=                        # loop through till it is lesser           \n\
            L7F_%=:                                                                                       \n\
                    sub     %[X1], %[X1], %[X2]                # dx10=X_array[indexX+1] - X_array[indexX] \n\
                    sub     %[X0], %[X], %[X2]                 # find dX = Xin - X_array[indexX]          \n\
            L9F_%=:                                                                                       \n\
                    mullw   %[A], %[A], %[Ny]                  # calculate indexX * Ny                    \n\
            L10F_%=:                                                                                      \n\
                    lhz     %[Y0], 0(%[Y_array])               # load Y_array[0]                          \n\
                    cmpw    cr0, %[Y], %[Y0]                   # check if Yin <= Y_array[0]               \n\
                    ble     cr0, L90F_%=                       # if yes then make a jump                  \n\
                    subi    %[Result], %[Ny], 1                # obtain the maximum array index, Ny-1     \n\
                    slwi    %[X_array], %[Result], 1           # obtain the double byte length            \n\
                    lhzx    %[Y1], %[Y_array], %[X_array]      # fetch biggest Y_array, i.e. Y_array[Ny-1]\n\
                    cmpw    cr0, %[Y], %[Y1]                   # check if Yin < Y_array[Ny-1]             \n\
                    blt     cr0, L12F_%=                       # if yes continue searching                \n\
                    add     %[A], %[A], %[Result]              # calculate BaseIndex                      \n\
                    b       L90F_%=                            # make a jump to find the result           \n\
            L12F_%=:                                                                                      \n\
                    sub     %[Y1], %[Y1], %[Y0]                # Y_array[Ny-1] - Y_array[0]               \n\
                    sub     %[Result], %[Y], %[Y0]             # Yin - Y_array[0]                         \n\
                    mullw   %[Result], %[Result], %[Ny]        # (Yin - Y_array[0] ) * Ny                 \n\
                    divwu   %[Result], %[Result], %[Y1]        # calculate approx index and call it as n  \n\
                    slwi    %[X_array], %[Result], 1           # obtain the double byte length            \n\
                    lhzux   %[Y1], %[Y_array], %[X_array]      # fetch Y_array[n]                         \n\
                    add     %[A], %[A], %[Result]              # calculate BaseIndex                      \n\
                    cmpw    cr0, %[Y], %[Y1]                   # compare Yin and Y_array[n]               \n\
                    blt     cr0, L13F_%=                       # jump if lesser                           \n\
                    beq      cr0, L90F_%=                      # jump if equal                            \n\
            L15B_%=:                                           # perform forward linear search            \n\
                    mr      %[Y0], %[Y1]                       # assign Y_array[n] to Y0                  \n\
                    lhzu    %[Y1], 2(%[Y_array])               # fetch Y_array[n+1]                       \n\
                    cmpw    cr0, %[Y], %[Y1]                   # compare Yin and Y_array[n+1]             \n\
                    blt     cr0, L17F_%=                       # branch out if it is lesser               \n\
                    addi    %[A], %[A], 1                      # increment n to find indexY               \n\
                    bgt     cr0, L15B_%=                       # loop through till it is greater          \n\
                    beq     cr0, L90F_%=                       # jump if equal                            \n\
            L13B_%=:                                           # perform backward linear search           \n\
                    mr      %[Y1], %[Y0]                       # assign Y_array[n+1] to Y1                \n\
            L13F_%=:subi    %[A], %[A], 1                      # decrement n to find indexY               \n\
                    lhzu    %[Y0], -2(%[Y_array])              # fetch Y_array[n-1]                       \n\
                    cmpw    cr0, %[Y], %[Y0]                   # compare Yin and Y_array[n-1]             \n\
                    blt     cr0, L13B_%=                       # loop through till it is lesser           \n\
                    beq     cr0, L90F_%=                       # branch out if it is equal                \n\
            L17F_%=:                                           # LowerX calculation                       \n\
                    sub     %[Y1], %[Y1], %[Y0]                # dY10=Y_array[indexY+1] - Y_array[indexY] \n\
                    subf    %[Y0], %[Y0], %[Y]                 # find dY = Yin - Y_array[indexY]          \n\
                    slwi    %[Y0], %[Y0], 16                   # scale dY by 65536                        \n\
                    divwu   %[Y0], %[Y0], %[Y1]                # RatioY = dY / dY10                       \n\
                    addi    %[Y1], %[Y0], 1                    # Round off factor calculation for RatioY  \n\
                    lbzux   %[Result], %[Val_array], %[A]      # LowerY = Val_array[BaseIndex]            \n\
                    extsb   %[Result], %[Result]               # Sign extension                           \n\
                    lbz     %[A], 1(%[Val_array])              # UpperY = Val_array[BaseIndex+1]          \n\
                    extsb   %[A], %[A]                         # Sign extension                           \n\
                    subf.   %[A], %[Result], %[A]              # UpperY - LowerY                          \n\
                    beq     cr0, L18F_%=                       # if equal LowerX = LowerY                 \n\
                    iselgt  %[X_array], %[Y1], %[Y0]           # choose Round off factor for rising curve \n\
                    mullw   %[X_array], %[X_array], %[A]       # (UpperY - LowerY) * RatioY               \n\
                    srwi    %[X_array], %[X_array], 16         # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X_array]   # LowerX=LowerY + (UpperY-LowerY) * RatioY \n\
                    extsb   %[Result], %[Result]               # extend sign                              \n\
            L18F_%=:                                                                                      \n\
                    cmpwi   cr0, %[X0], 0                      # check if flag is reset                   \n\
                    beq     cr0, L99F_%=                       # exit if yes since RatioX will be zero    \n\
                    lbzux   %[Nx], %[Val_array], %[Ny]         # LowerY = Val_array[BaseIndex + Ny]       \n\
                    extsb   %[Nx], %[Nx]                       # Sign extension                           \n\
                    lbz     %[Ny], 1(%[Val_array])             # UpperY = Val_array[BaseIndex + Ny + 1]   \n\
                    extsb   %[Ny], %[Ny]                       # Sign extension                           \n\
                    subf.   %[Ny], %[Nx], %[Ny]                # UpperY - LowerY                          \n\
                    beq     cr0, L19F_%=                       # if equal UpperX = LowerY                 \n\
                    iselgt  %[X_array], %[Y1], %[Y0]           # choose Round off factor for rising curve \n\
                    mullw   %[X_array], %[X_array], %[Ny]      # (UpperY - LowerY) * RatioY               \n\
                    srwi    %[X_array], %[X_array], 16         # unscale by 65536                         \n\
                    add     %[Nx], %[Nx], %[X_array]           # UpperX=LowerY + (UpperY-LowerY) * RatioY \n\
                    extsb   %[Nx], %[Nx]                       # extend sign                              \n\
            L19F_%=:                                                                                      \n\
                    subf.   %[A], %[Result], %[Nx]             # UpperX - LowerX                          \n\
                    beq     cr0, L99F_%=                       # if zero then Result = LowerX             \n\
                    b       L95F_%=                            # else find LowerX+(UpperX-LowerX)*RatioX  \n\
            L90F_%=:                                           # calculate Result                         \n\
                    lbzux   %[Result], %[Val_array], %[A]      # Result = Val_array[BaseIndex]            \n\
                    extsb   %[Result], %[Result]               # Sign extension                           \n\
                    cmpwi   cr0, %[X0], 0                      # check if flag is zero                    \n\
                    beq     cr0, L99F_%=                       # if yes then exit                         \n\
                                                    # else RatioY=0 && Y_array[0] <= Yin <= Y_array[Ny-1] \n\
                    lbzx    %[A], %[Val_array], %[Ny]          # Z1=Val_array[BaseIndex+Ny]               \n\
                    extsb   %[A], %[A]                         # Sign extension                           \n\
                    subf.   %[A], %[Result], %[A]              # dX = Z1 - Result                         \n\
                    beq     cr0, L99F_%=                       # exit if dX=0                             \n\
            L95F_%=:slwi    %[X0], %[X0], 16                   # scale dX by 65536                        \n\
                    divwu   %[X0], %[X0], %[X1]                # RatioX = dX / dX10                       \n\
                    addi    %[X1], %[X0], 1                    # Round off factor calculation for RatioX  \n\
                    iselgt  %[X0], %[X1], %[X0]                # choose Round off factor for rising curve \n\
                    mullw   %[X0], %[X0], %[A]                 # (UpperX - LowerX) * RatioX               \n\
                    srwi    %[X0], %[X0], 16                   # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X0]        # Result=UpperX + (UpperX-LowerX) * RatioX \n\
            L99F_%=:                                                                                      \n\
                     ": [X0] "=&b" (X0_u32), [X1] "=&b" (X1_u32), [A] "=&b" (Address_u32), [X2] "=&b" (X2_u32),
                        [Y0] "=&b" (Y0_u32), [Y1] "=&b" (Y1_u32), [X_array] "+b" (X_array),
                        [Y_array] "+b" (Y_array), [Val_array] "+b" (Val_array), [Result] "=&b" (Result_s32),
                        [Nx] "+b" (Nx_s32), [Ny] "+b" (Ny_s32)
                      : [X] "b" (X_s32), [Y] "b" (Y_s32)
                      : "cc", "memory" );

    /* MISRA RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    /* MR12 RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    return (sint8) Result_s32;
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE uint16 rba_IfxMPCCommon_Prv_IntIpoMap_u16u16_u16_Inl(uint16 Xin, uint16 Yin, uint16 Nx, uint16 Ny, 
                                                                  const uint16* X_array, const uint16* Y_array, 
                                                                  const uint16* Val_array)
{
    uint32  Result_u32; 
    uint32  X0_u32;     
    uint32  X1_u32;     
    uint32  Y0_u32;     
    uint32  Y1_u32;     
    uint32  Address_u32;
    uint32  X2_u32;
    sint32  X_s32  = (sint32) Xin;          /* to avoid corruption of values at the higher bits */
    sint32  Y_s32  = (sint32) Yin;          /* to avoid corruption of values at the higher bits */
    sint32  Nx_s32 = (sint32) Nx;           /* to avoid corruption of values at the higher bits */
    sint32  Ny_s32 = (sint32) Ny;           /* to avoid corruption of values at the higher bits */
    
    asm volatile (" lhz     %[X2], 0(%[X_array])               # load X_array[0]                          \n\
                    cmpw    cr0, %[X], %[X2]                   # check if Xin <= X_array[0]               \n\
                    li      %[A], 0                            # make indexX as zero                      \n\
                    li      %[X0], 0                           # reset the flag for special cases         \n\
                    ble     cr0, L10F_%=                       # if yes then make a jump                  \n\
                    subi    %[Y0], %[Nx], 1                    # obtain the maximum array index, Nx-1     \n\
                    slwi    %[A], %[Y0], 1                     # obtain the double byte length            \n\
                    lhzx    %[X1], %[X_array], %[A]            # fetch biggest X_array, i.e. X_array[Nx-1]\n\
                    cmpw    cr0, %[X], %[X1]                   # check if Xin >= X_array[Nx-1]            \n\
                    bge      cr0, L9F_%=                       # if yes then make a jump                  \n\
                    sub     %[X1], %[X1], %[X2]                # X_array[Nx-1] - X_array[0]               \n\
                    sub     %[A], %[X], %[X2]                  # Xin - X_array[0]                         \n\
                    mullw   %[A], %[A], %[Nx]                  # (Xin - X_array[0] ) * Nx                 \n\
                    divwu   %[A], %[A], %[X1]                  # calculate approx index and call it as n  \n\
                    slwi    %[A], %[A], 1                      # obtain the double byte length            \n\
                    lhzux   %[X1], %[X_array], %[A]            # fetch X_array[n]                         \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n]               \n\
                    blt     L3F_%=                             # jump if lesser                           \n\
                    beq      cr0, L9F_%=                       # jump to search Yin in Y-array            \n\
            L1B_%=:                                            # perform forward linear search            \n\
                    mr      %[X2], %[X1]                       # assign X_array[n] to X0                  \n\
                    lhzu    %[X1], 2(%[X_array])               # fetch X_array[n+1]                       \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n+1]             \n\
                    blt     cr0, L7F_%=                        # branch out if it is lesser               \n\
                    addi    %[A], %[A], 2                      # increment n to find indexX               \n\
                    bgt     cr0, L1B_%=                        # loop through till it is greater          \n\
                    beq     L9F_%=                             # jump to search Yin in Y-array            \n\
            L2B_%=:                                            # perform backward linear search           \n\
                    mr      %[X1], %[X2]                       # assign X_array[n+1] to X1                \n\
            L3F_%=: subi    %[A], %[A], 2                      # decrement n to find indexX               \n\
                    lhzu    %[X2], -2(%[X_array])              # fetch X_array[n-1]                       \n\
                    cmpw    cr0, %[X], %[X2]                   # compare Xin and X_array[n-1]             \n\
                    blt     cr0, L2B_%=                        # loop through till it is lesser           \n\
            L7F_%=:                                                                                       \n\
                    sub     %[X1], %[X1], %[X2]                # dx10=X_array[indexX+1] - X_array[indexX] \n\
                    sub     %[X0], %[X], %[X2]                 # find dX = Xin - X_array[indexX]          \n\
            L9F_%=:                                                                                       \n\
                    mullw   %[A], %[A], %[Ny]                  # calculate indexX * Ny                    \n\
            L10F_%=:                                                                                      \n\
                    lhz     %[Y0], 0(%[Y_array])               # load Y_array[0]                          \n\
                    cmpw    cr0, %[Y], %[Y0]                   # check if Yin <= Y_array[0]               \n\
                    ble     cr0, L90F_%=                       # if yes then make a jump                  \n\
                    subi    %[Result], %[Ny], 1                # obtain the maximum array index, Ny-1     \n\
                    slwi    %[Result], %[Result], 1            # obtain the double byte length            \n\
                    lhzx    %[Y1], %[Y_array], %[Result]       # fetch biggest Y_array, i.e. Y_array[Ny-1]\n\
                    cmpw    cr0, %[Y], %[Y1]                   # check if Yin < Y_array[Ny-1]             \n\
                    blt     cr0, L12F_%=                       # if yes continue searching                \n\
                    add     %[A], %[A], %[Result]              # calculate BaseIndex                      \n\
                    b       L90F_%=                            # make a jump to find the result           \n\
            L12F_%=:                                                                                      \n\
                    sub     %[Y1], %[Y1], %[Y0]                # Y_array[Ny-1] - Y_array[0]               \n\
                    sub     %[Result], %[Y], %[Y0]             # Yin - Y_array[0]                         \n\
                    mullw   %[Result], %[Result], %[Ny]        # (Yin - Y_array[0] ) * Ny                 \n\
                    divwu   %[Result], %[Result], %[Y1]        # calculate approx index and call it as n  \n\
                    slwi    %[Result], %[Result], 1            # obtain the double byte length            \n\
                    lhzux   %[Y1], %[Y_array], %[Result]       # fetch Y_array[n]                         \n\
                    add     %[A], %[A], %[Result]              # calculate BaseIndex                      \n\
                    cmpw    cr0, %[Y], %[Y1]                   # compare Yin and Y_array[n]               \n\
                    blt     cr0, L13F_%=                       # jump if lesser                           \n\
                    beq      cr0, L90F_%=                      # jump if equal                            \n\
            L15B_%=:                                           # perform forward linear search            \n\
                    mr      %[Y0], %[Y1]                       # assign Y_array[n] to Y0                  \n\
                    lhzu    %[Y1], 2(%[Y_array])               # fetch Y_array[n+1]                       \n\
                    cmpw    cr0, %[Y], %[Y1]                   # compare Yin and Y_array[n+1]             \n\
                    blt     cr0, L17F_%=                       # branch out if it is lesser               \n\
                    addi    %[A], %[A], 2                      # increment n to find indexY               \n\
                    bgt     cr0, L15B_%=                       # loop through till it is greater          \n\
                    beq     cr0, L90F_%=                       # jump if equal                            \n\
            L13B_%=:                                           # perform backward linear search           \n\
                    mr      %[Y1], %[Y0]                       # assign Y_array[n+1] to Y1                \n\
            L13F_%=:subi    %[A], %[A], 2                      # decrement n to find indexY               \n\
                    lhzu    %[Y0], -2(%[Y_array])              # fetch Y_array[n-1]                       \n\
                    cmpw    cr0, %[Y], %[Y0]                   # compare Yin and Y_array[n-1]             \n\
                    blt     cr0, L13B_%=                       # loop through till it is lesser           \n\
                    beq     cr0, L90F_%=                       # branch out if it is equal                \n\
            L17F_%=:                                           # LowerX calculation                       \n\
                    sub     %[Y1], %[Y1], %[Y0]                # dY10=Y_array[indexY+1] - Y_array[indexY] \n\
                    subf    %[Y0], %[Y0], %[Y]                 # find dY = Yin - Y_array[indexY]          \n\
                    slwi    %[Y0], %[Y0], 16                   # scale dY by 65536                        \n\
                    divwu   %[Y0], %[Y0], %[Y1]                # RatioY = dY / dY10                       \n\
                    addi    %[Y1], %[Y0], 1                    # Round off factor calculation for RatioY  \n\
                    lhzux   %[Result], %[Val_array], %[A]      # LowerY = Val_array[BaseIndex]            \n\
                    lhz     %[A], 2(%[Val_array])              # UpperY = Val_array[BaseIndex+1]          \n\
                    subf.   %[A], %[Result], %[A]              # UpperY - LowerY                          \n\
                    beq     cr0, L18F_%=                       # if equal LowerX = LowerY                 \n\
                    iselgt  %[X_array], %[Y1], %[Y0]           # choose Round off factor for rising curve \n\
                    mullw   %[X_array], %[X_array], %[A]       # (UpperY - LowerY) * RatioY               \n\
                    srwi    %[X_array], %[X_array], 16         # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X_array]   # LowerX=LowerY + (UpperY-LowerY) * RatioY \n\
            L18F_%=:                                                                                      \n\
                    cmpwi   cr0, %[X0], 0                      # check if flag is reset                   \n\
                    beq     cr0, L99F_%=                       # exit if yes since RatioX will be zero    \n\
                    slwi    %[X_array], %[Ny], 1               # obtain the double byte length of Ny      \n\
                    lhzux   %[Nx], %[Val_array], %[X_array]    # LowerY = Val_array[BaseIndex + Ny]       \n\
                    lhz     %[Ny], 2(%[Val_array])             # UpperY = Val_array[BaseIndex + Ny + 1]   \n\
                    subf.   %[Ny], %[Nx], %[Ny]                # UpperY - LowerY                          \n\
                    beq     cr0, L19F_%=                       # if equal UpperX = LowerY                 \n\
                    iselgt  %[X_array], %[Y1], %[Y0]           # choose Round off factor for rising curve \n\
                    mullw   %[X_array], %[X_array], %[Ny]      # (UpperY - LowerY) * RatioY               \n\
                    srwi    %[X_array], %[X_array], 16         # unscale by 65536                         \n\
                    add     %[Nx], %[Nx], %[X_array]           # UpperX=LowerY + (UpperY-LowerY) * RatioY \n\
            L19F_%=:                                                                                      \n\
                    rlwinm  %[Nx], %[Nx], 0, 16, 31            # extract only uint16 interpolation value  \n\
                    rlwinm  %[Result], %[Result], 0, 16, 31    # extract only uint16 interpolation value  \n\
                    subf.   %[A], %[Result], %[Nx]             # UpperX - LowerX                          \n\
                    beq     cr0, L99F_%=                       # if zero then Result = LowerX             \n\
                    b       L95F_%=                            # else find LowerX+(UpperX-LowerX)*RatioX  \n\
            L90F_%=:                                           # calculate Result                         \n\
                    lhzux   %[Result], %[Val_array], %[A]      # Result = Val_array[BaseIndex]            \n\
                    cmpwi   cr0, %[X0], 0                      # check if flag is zero                    \n\
                    beq     cr0, L99F_%=                       # if yes then exit                         \n\
                                                    # else RatioY=0 && Y_array[0] <= Yin <= Y_array[Ny-1] \n\
                    slwi    %[Ny], %[Ny], 1                    # obtain the double byte length of Ny      \n\
                    lhzx    %[A], %[Val_array], %[Ny]          # Z1=Val_array[BaseIndex+Ny]               \n\
                    subf.   %[A], %[Result], %[A]              # dX = Z1 - Result                         \n\
                    beq     cr0, L99F_%=                       # exit if dX=0                             \n\
            L95F_%=:slwi    %[X], %[X0], 16                    # scale dX by 65536                        \n\
                    divwu   %[X], %[X], %[X1]                  # RatioX = dX / dX10                       \n\
                    addi    %[Y], %[X], 1                      # Round off factor calculation for RatioX  \n\
                    iselgt  %[X], %[Y], %[X]                   # choose Round off factor for rising curve \n\
                    mullw   %[X], %[X], %[A]                   # (UpperX - LowerX) * RatioX               \n\
                    srwi    %[X], %[X], 16                     # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X]         # Result=UpperX + (UpperX-LowerX) * RatioX \n\
            L99F_%=:                                                                                      \n\
                     ": [X0] "=b" (X0_u32), [X1] "=b" (X1_u32), [A] "=b" (Address_u32), [X2] "=b" (X2_u32),
                        [Y0] "=b" (Y0_u32),  [Y1] "=b" (Y1_u32), [X_array] "+b" (X_array), 
                        [Y_array] "+b" (Y_array), [Val_array] "+b" (Val_array), [Result] "=b" (Result_u32),
                        [X] "+b" (X_s32), [Y] "+b" (Y_s32), [Nx] "+b" (Nx_s32), [Ny] "+b" (Ny_s32)
                      : : "cc", "memory" );

    /* MISRA RULE 9.1 VIOLATION: Variable Result_u32 is set in assembler code. */
    /* MR12 RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    return (uint16) Result_u32;

}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE uint8 rba_IfxMPCCommon_Prv_IntIpoMap_u16u16_u8_Inl(uint16 Xin, uint16 Yin, uint16 Nx, uint16 Ny, 
                                                                const uint16* X_array, const uint16* Y_array, 
                                                                const uint8* Val_array)
{
    uint32  Result_u32;  
    uint32  X0_u32;      
    uint32  X1_u32;      
    uint32  Y0_u32;      
    uint32  Y1_u32;      
    uint32  Address_u32; 
    uint32  X2_u32;
    sint32  X_s32  = (sint32) Xin;          /* to avoid corruption of values at the higher bits */
    sint32  Y_s32  = (sint32) Yin;          /* to avoid corruption of values at the higher bits */
    sint32  Nx_s32 = (sint32) Nx;           /* to avoid corruption of values at the higher bits */
    sint32  Ny_s32 = (sint32) Ny;           /* to avoid corruption of values at the higher bits */
    
    asm volatile (" lhz     %[X2], 0(%[X_array])               # load X_array[0]                          \n\
                    cmpw    cr0, %[X], %[X2]                   # check if Xin <= X_array[0]               \n\
                    li      %[A], 0                            # make indexX as zero                      \n\
                    li      %[X0], 0                           # reset the flag for special cases         \n\
                    ble      cr0, L10F_%=                      # if yes then make a jump                  \n\
                    subi    %[A], %[Nx], 1                     # obtain the maximum array index, Nx-1     \n\
                    slwi    %[Y0], %[A], 1                     # obtain the double byte length            \n\
                    lhzx    %[X1], %[X_array], %[Y0]           # fetch biggest X_array, i.e. X_array[Nx-1]\n\
                    cmpw    cr0, %[X], %[X1]                   # check if Xin >= X_array[Nx-1]            \n\
                    bge      cr0, L9F_%=                       # if yes then make a jump                  \n\
                    sub     %[X1], %[X1], %[X2]                # X_array[Nx-1] - X_array[0]               \n\
                    sub     %[A], %[X], %[X2]                  # Xin - X_array[0]                         \n\
                    mullw   %[A], %[A], %[Nx]                  # (Xin - X_array[0] ) * Nx                 \n\
                    divwu   %[A], %[A], %[X1]                  # calculate approx index and call it as n  \n\
                    slwi    %[Y0], %[A], 1                     # obtain the double byte length            \n\
                    lhzux   %[X1], %[X_array], %[Y0]           # fetch X_array[n]                         \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n]               \n\
                    blt     L3F_%=                             # jump if lesser                           \n\
                    beq      cr0, L9F_%=                       # jump to search Yin in Y-array            \n\
            L1B_%=:                                            # perform forward linear search            \n\
                    mr      %[X2], %[X1]                       # assign X_array[n] to X0                  \n\
                    lhzu    %[X1], 2(%[X_array])               # fetch X_array[n+1]                       \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n+1]             \n\
                    blt     cr0, L7F_%=                        # branch out if it is lesser               \n\
                    addi    %[A], %[A], 1                      # increment n to find indexX               \n\
                    bgt     cr0, L1B_%=                        # loop through till it is greater          \n\
                    beq     L9F_%=                             # jump to search Yin in Y-array            \n\
            L2B_%=:                                            # perform backward linear search           \n\
                    mr      %[X1], %[X2]                       # assign X_array[n+1] to X1                \n\
            L3F_%=: subi    %[A], %[A], 1                      # decrement n to find indexX               \n\
                    lhzu    %[X2], -2(%[X_array])              # fetch X_array[n-1]                       \n\
                    cmpw    cr0, %[X], %[X2]                   # compare Xin and X_array[n-1]             \n\
                    blt     cr0, L2B_%=                        # loop through till it is lesser           \n\
            L7F_%=:                                                                                       \n\
                    sub     %[X1], %[X1], %[X2]                # dx10=X_array[indexX+1] - X_array[indexX] \n\
                    sub     %[X0], %[X], %[X2]                 # find dX = Xin - X_array[indexX]          \n\
            L9F_%=:                                                                                       \n\
                    mullw   %[A], %[A], %[Ny]                  # calculate indexX * Ny                    \n\
            L10F_%=:                                                                                      \n\
                    lhz     %[Y0], 0(%[Y_array])               # load Y_array[0]                          \n\
                    cmpw    cr0, %[Y], %[Y0]                   # check if Yin <= Y_array[0]               \n\
                    ble      cr0, L90F_%=                      # if yes then make a jump                  \n\
                    subi    %[Result], %[Ny], 1                # obtain the maximum array index, Ny-1     \n\
                    slwi    %[X_array], %[Result], 1           # obtain the double byte length            \n\
                    lhzx    %[Y1], %[Y_array], %[X_array]      # fetch biggest Y_array, i.e. Y_array[Ny-1]\n\
                    cmpw    cr0, %[Y], %[Y1]                   # check if Yin < Y_array[Ny-1]             \n\
                    blt     cr0, L12F_%=                       # if yes continue searching                \n\
                    add     %[A], %[A], %[Result]              # calculate BaseIndex                      \n\
                    b       L90F_%=                            # make a jump to find the result           \n\
            L12F_%=:                                                                                      \n\
                    sub     %[Y1], %[Y1], %[Y0]                # Y_array[Ny-1] - Y_array[0]               \n\
                    sub     %[Result], %[Y], %[Y0]             # Yin - Y_array[0]                         \n\
                    mullw   %[Result], %[Result], %[Ny]        # (Yin - Y_array[0] ) * Ny                 \n\
                    divwu   %[Result], %[Result], %[Y1]        # calculate approx index and call it as n  \n\
                    slwi    %[X_array], %[Result], 1           # obtain the double byte length            \n\
                    lhzux   %[Y1], %[Y_array], %[X_array]      # fetch Y_array[n]                         \n\
                    add     %[A], %[A], %[Result]              # calculate BaseIndex                      \n\
                    cmpw    cr0, %[Y], %[Y1]                   # compare Yin and Y_array[n]               \n\
                    blt     cr0, L13F_%=                       # jump if lesser                           \n\
                    beq      cr0, L90F_%=                      # jump if equal                            \n\
            L15B_%=:                                           # perform forward linear search            \n\
                    mr      %[Y0], %[Y1]                       # assign Y_array[n] to Y0                  \n\
                    lhzu    %[Y1], 2(%[Y_array])               # fetch Y_array[n+1]                       \n\
                    cmpw    cr0, %[Y], %[Y1]                   # compare Yin and Y_array[n+1]             \n\
                    blt     cr0, L17F_%=                       # branch out if it is lesser               \n\
                    addi    %[A], %[A], 1                      # increment n to find indexY               \n\
                    bgt     cr0, L15B_%=                       # loop through till it is greater          \n\
                    beq     cr0, L90F_%=                       # jump if equal                            \n\
            L13B_%=:                                           # perform backward linear search           \n\
                    mr      %[Y1], %[Y0]                       # assign Y_array[n+1] to Y1                \n\
            L13F_%=:subi    %[A], %[A], 1                      # decrement n to find indexY               \n\
                    lhzu    %[Y0], -2(%[Y_array])              # fetch Y_array[n-1]                       \n\
                    cmpw    cr0, %[Y], %[Y0]                   # compare Yin and Y_array[n-1]             \n\
                    blt     cr0, L13B_%=                       # loop through till it is lesser           \n\
                    beq     cr0, L90F_%=                       # branch out if it is equal                \n\
            L17F_%=:                                           # LowerX calculation                       \n\
                    sub     %[Y1], %[Y1], %[Y0]                # dY10=Y_array[indexY+1] - Y_array[indexY] \n\
                    subf    %[Y0], %[Y0], %[Y]                 # find dY = Yin - Y_array[indexY]          \n\
                    slwi    %[Y0], %[Y0], 16                   # scale dY by 65536                        \n\
                    divwu   %[Y0], %[Y0], %[Y1]                # RatioY = dY / dY10                       \n\
                    addi    %[Y1], %[Y0], 1                    # Round off factor calculation for RatioY  \n\
                    lbzux   %[Result], %[Val_array], %[A]      # LowerY = Val_array[BaseIndex]            \n\
                    lbz     %[A], 1(%[Val_array])              # UpperY = Val_array[BaseIndex+1]          \n\
                    subf.   %[A], %[Result], %[A]              # UpperY - LowerY                          \n\
                    beq     cr0, L18F_%=                       # if equal LowerX = LowerY                 \n\
                    iselgt  %[X_array], %[Y1], %[Y0]           # choose Round off factor for rising curve \n\
                    mullw   %[X_array], %[X_array], %[A]       # (UpperY - LowerY) * RatioY               \n\
                    srwi    %[X_array], %[X_array], 16         # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X_array]   # LowerX=LowerY + (UpperY-LowerY) * RatioY \n\
            L18F_%=:                                                                                      \n\
                    cmpwi   cr0, %[X0], 0                      # check if flag is reset                   \n\
                    beq     cr0, L99F_%=                       # exit if yes since RatioX will be zero    \n\
                    lbzux   %[Nx], %[Val_array], %[Ny]         # LowerY = Val_array[BaseIndex + Ny]       \n\
                    lbz     %[Ny], 1(%[Val_array])             # UpperY = Val_array[BaseIndex + Ny + 1]   \n\
                    subf.   %[Ny], %[Nx], %[Ny]                # UpperY - LowerY                          \n\
                    beq     cr0, L19F_%=                       # if equal UpperX = LowerY                 \n\
                    iselgt  %[X_array], %[Y1], %[Y0]           # choose Round off factor for rising curve \n\
                    mullw   %[X_array], %[X_array], %[Ny]      # (UpperY - LowerY) * RatioY               \n\
                    srwi    %[X_array], %[X_array], 16         # unscale by 65536                         \n\
                    add     %[Nx], %[Nx], %[X_array]           # UpperX=LowerY + (UpperY-LowerY) * RatioY \n\
            L19F_%=:                                                                                      \n\
                    rlwinm  %[Nx], %[Nx], 0, 24, 31            # Z2=Z2+dZ32*dY/dY10                       \n\
                    rlwinm  %[Result], %[Result], 0, 24, 31    # Z2=Z2+dZ32*dY/dY10                       \n\
                    subf.   %[A], %[Result], %[Nx]             # UpperX - LowerX                          \n\
                    beq     cr0, L99F_%=                       # if zero then Result = LowerX             \n\
                    b       L95F_%=                            # else find LowerX+(UpperX-LowerX)*RatioX  \n\
            L90F_%=:                                           # calculate Result                         \n\
                    lbzux   %[Result], %[Val_array], %[A]      # Result = Val_array[BaseIndex]            \n\
                    cmpwi   cr0, %[X0], 0                      # check if flag is zero                    \n\
                    beq     cr0, L99F_%=                       # if yes then exit                         \n\
                                                    # else RatioY=0 && Y_array[0] <= Yin <= Y_array[Ny-1] \n\
                    lbzx    %[A], %[Val_array], %[Ny]          # Z1=Val_array[BaseIndex+Ny]               \n\
                    subf.   %[A], %[Result], %[A]              # dX = Z1 - Result                         \n\
                    beq     cr0, L99F_%=                       # exit if dX=0                             \n\
            L95F_%=:slwi    %[X0], %[X0], 16                   # scale dX by 65536                        \n\
                    divwu   %[X0], %[X0], %[X1]                # RatioX = dX / dX10                       \n\
                    addi    %[X1], %[X0], 1                    # Round off factor calculation for RatioX  \n\
                    iselgt  %[X0], %[X1], %[X0]                # choose Round off factor for rising curve \n\
                    mullw   %[X0], %[X0], %[A]                 # (UpperX - LowerX) * RatioX               \n\
                    srwi    %[X0], %[X0], 16                   # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X0]        # Result=UpperX + (UpperX-LowerX) * RatioX \n\
            L99F_%=:                                                                                      \n\
                     ": [X0] "=&b" (X0_u32), [X1] "=&b" (X1_u32), [A] "=&b" (Address_u32), [X2] "=&b" (X2_u32),
                        [Y0] "=&b" (Y0_u32), [Y1] "=&b" (Y1_u32), [X_array] "+b" (X_array),
                        [Y_array] "+b" (Y_array), [Val_array] "+b" (Val_array), [Result] "=&b" (Result_u32),
                        [Nx] "+b" (Nx_s32), [Ny] "+b" (Ny_s32)
                      : [X] "b" (X_s32), [Y] "b" (Y_s32)
                      : "cc", "memory" );

    /* MISRA RULE 9.1 VIOLATION: Variable Result_u32 is set in assembler code. */
    /* MR12 RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    return (uint8) Result_u32;

}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE sint16 rba_IfxMPCCommon_Prv_IntIpoMap_u16u8_s16_Inl(uint16 Xin, uint8 Yin, uint16 Nx, uint16 Ny, 
                                                                 const uint16* X_array, const uint8* Y_array, 
                                                                 const sint16* Val_array)
{
    sint32  Result_s32;  
    uint32  X0_u32;      
    uint32  X1_u32;      
    uint32  Y0_u32;      
    uint32  Y1_u32;      
    uint32  Address_u32; 
    uint32  X2_u32;
    sint32  X_s32  = (sint32) Xin;          /* to avoid corruption of values at the higher bits */
    sint32  Y_s32  = (sint32) Yin;          /* to avoid corruption of values at the higher bits */
    sint32  Nx_s32 = (sint32) Nx;           /* to avoid corruption of values at the higher bits */
    sint32  Ny_s32 = (sint32) Ny;           /* to avoid corruption of values at the higher bits */
    
    asm volatile (" lhz     %[X2], 0(%[X_array])               # load X_array[0]                          \n\
                    cmpw    cr0, %[X], %[X2]                   # check if Xin <= X_array[0]               \n\
                    li      %[A], 0                            # make indexX as zero                      \n\
                    li      %[X0], 0                           # reset the flag for special cases         \n\
                    ble     cr0,  L10F_%=                      # if yes then make a jump                  \n\
                    subi    %[A], %[Nx], 1                     # obtain the maximum array index, Nx-1     \n\
                    slwi    %[A], %[A], 1                      # obtain the double byte length            \n\
                    lhzx    %[X1], %[X_array], %[A]            # fetch biggest X_array, i.e. X_array[Nx-1]\n\
                    cmpw    cr0, %[X], %[X1]                   # check if Xin >= X_array[Nx-1]            \n\
                    bge       L9F_%=                           # if yes then make a jump                  \n\
                    sub     %[X1], %[X1], %[X2]                # X_array[Nx-1] - X_array[0]               \n\
                    sub     %[A], %[X], %[X2]                  # Xin - X_array[0]                         \n\
                    mullw   %[A], %[A], %[Nx]                  # (Xin - X_array[0] ) * Nx                 \n\
                    divwu   %[A], %[A], %[X1]                  # calculate approx index and call it as n  \n\
                    slwi    %[A], %[A], 1                      # obtain the double byte length            \n\
                    lhzux   %[X1], %[X_array], %[A]            # fetch X_array[n]                         \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n]               \n\
                    blt     L3F_%=                             # jump if lesser                           \n\
                    beq      cr0, L9F_%=                       # jump to search Yin in Y-array            \n\
            L1B_%=:                                            # perform forward linear search            \n\
                    mr      %[X2], %[X1]                       # assign X_array[n] to X0                  \n\
                    lhzu    %[X1], 2(%[X_array])               # fetch X_array[n+1]                       \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n+1]             \n\
                    blt     cr0, L7F_%=                        # branch out if it is lesser               \n\
                    addi    %[A], %[A], 2                      # increment n to find indexX               \n\
                    bgt     cr0, L1B_%=                        # loop through till it is greater          \n\
                    beq     L9F_%=                             # jump to search Yin in Y-array            \n\
            L2B_%=:                                            # perform backward linear search           \n\
                    mr      %[X1], %[X2]                       # assign X_array[n+1] to X1                \n\
            L3F_%=: subi    %[A], %[A], 2                      # decrement n to find indexX               \n\
                    lhzu    %[X2], -2(%[X_array])              # fetch X_array[n-1]                       \n\
                    cmpw    cr0, %[X], %[X2]                   # compare Xin and X_array[n-1]             \n\
                    blt     cr0, L2B_%=                        # loop through till it is lesser           \n\
            L7F_%=:                                                                                       \n\
                    sub     %[X1], %[X1], %[X2]                # dx10=X_array[indexX+1] - X_array[indexX] \n\
                    sub     %[X0], %[X], %[X2]                 # find dX = Xin - X_array[indexX]          \n\
            L9F_%=:                                                                                       \n\
                    mullw   %[A], %[A], %[Ny]                  # calculate indexX * Ny                    \n\
            L10F_%=:                                                                                      \n\
                    lbz     %[Y0], 0(%[Y_array])               # load Y_array[0]                          \n\
                    cmpw    cr0, %[Y], %[Y0]                   # check if Yin <= Y_array[0]               \n\
                    ble      cr0, L90F_%=                      # if yes then make a jump                  \n\
                    subi    %[Result], %[Ny], 1                # obtain the maximum array index, Ny-1     \n\
                    slwi    %[X_array], %[Result], 1           # obtain the double byte length            \n\
                    lbzx    %[Y1], %[Y_array], %[Result]       # fetch biggest Y_array, i.e. Y_array[Ny-1]\n\
                    cmpw    cr0, %[Y], %[Y1]                   # check if Yin < Y_array[Ny-1]             \n\
                    blt     cr0, L12F_%=                       # if yes continue searching                \n\
                    add     %[A], %[A], %[X_array]             # calculate BaseIndex                      \n\
                    b       L90F_%=                            # make a jump to find the result           \n\
            L12F_%=:                                                                                      \n\
                    sub     %[Y1], %[Y1], %[Y0]                # Y_array[Ny-1] - Y_array[0]               \n\
                    sub     %[Result], %[Y], %[Y0]             # Yin - Y_array[0]                         \n\
                    mullw   %[Result], %[Result], %[Ny]        # (Yin - Y_array[0] ) * Ny                 \n\
                    divwu   %[Result], %[Result], %[Y1]        # calculate approx index and call it as n  \n\
                    slwi    %[X_array], %[Result], 1           # obtain the double byte length            \n\
                    lbzux   %[Y1], %[Y_array], %[Result]       # fetch Y_array[n]                         \n\
                    add     %[A], %[A], %[X_array]             # calculate BaseIndex                      \n\
                    cmpw    cr0, %[Y], %[Y1]                   # compare Yin and Y_array[n]               \n\
                    blt     cr0, L13F_%=                       # jump if lesser                           \n\
                    beq      cr0, L90F_%=                      # jump if equal                            \n\
            L15B_%=:                                           # perform forward linear search            \n\
                    mr      %[Y0], %[Y1]                       # assign Y_array[n] to Y0                  \n\
                    lbzu    %[Y1], 1(%[Y_array])               # fetch Y_array[n+1]                       \n\
                    cmpw    cr0, %[Y], %[Y1]                   # compare Yin and Y_array[n+1]             \n\
                    blt     cr0, L17F_%=                       # branch out if it is lesser               \n\
                    addi    %[A], %[A], 2                      # increment n to find indexY               \n\
                    bgt     cr0, L15B_%=                       # loop through till it is greater          \n\
                    beq     cr0, L90F_%=                       # jump if equal                            \n\
            L13B_%=:                                           # perform backward linear search           \n\
                    mr      %[Y1], %[Y0]                       # assign Y_array[n+1] to Y1                \n\
            L13F_%=:subi    %[A], %[A], 2                      # decrement n to find indexY               \n\
                    lbzu    %[Y0], -1(%[Y_array])              # fetch Y_array[n-1]                       \n\
                    cmpw    cr0, %[Y], %[Y0]                   # compare Yin and Y_array[n-1]             \n\
                    blt     cr0, L13B_%=                       # loop through till it is lesser           \n\
                    beq     cr0, L90F_%=                       # branch out if it is equal                \n\
            L17F_%=:                                           # LowerX calculation                       \n\
                    sub     %[Y1], %[Y1], %[Y0]                # dY10=Y_array[indexY+1] - Y_array[indexY] \n\
                    subf    %[Y0], %[Y0], %[Y]                 # find dY = Yin - Y_array[indexY]          \n\
                    slwi    %[Y0], %[Y0], 16                   # scale dY by 65536                        \n\
                    divwu   %[Y0], %[Y0], %[Y1]                # RatioY = dY / dY10                       \n\
                    addi    %[Y1], %[Y0], 1                    # Round off factor calculation for RatioY  \n\
                    lhaux   %[Result], %[Val_array], %[A]      # LowerY = Val_array[BaseIndex]            \n\
                    lha     %[A], 2(%[Val_array])              # UpperY = Val_array[BaseIndex+1]          \n\
                    subf.   %[A], %[Result], %[A]              # UpperY - LowerY                          \n\
                    beq     cr0, L18F_%=                       # if equal LowerX = LowerY                 \n\
                    iselgt  %[X_array], %[Y1], %[Y0]           # choose Round off factor for rising curve \n\
                    mullw   %[X_array], %[X_array], %[A]       # (UpperY - LowerY) * RatioY               \n\
                    srwi    %[X_array], %[X_array], 16         # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X_array]   # LowerX=LowerY + (UpperY-LowerY) * RatioY \n\
                    extsh   %[Result], %[Result]               # extend sign                              \n\
            L18F_%=:                                                                                      \n\
                    cmpwi   cr0, %[X0], 0                      # check if flag is reset                   \n\
                    beq     cr0, L99F_%=                       # exit if yes since RatioX will be zero    \n\
                    slwi    %[X_array], %[Ny], 1               # obtain the double byte length of Ny      \n\
                    lhaux   %[Nx], %[Val_array], %[X_array]    # LowerY = Val_array[BaseIndex + Ny]       \n\
                    lha     %[Ny], 2(%[Val_array])             # UpperY = Val_array[BaseIndex + Ny + 1]   \n\
                    subf.   %[Ny], %[Nx], %[Ny]                # UpperY - LowerY                          \n\
                    beq     cr0, L19F_%=                       # if equal UpperX = LowerY                 \n\
                    iselgt  %[X_array], %[Y1], %[Y0]           # choose Round off factor for rising curve \n\
                    mullw   %[X_array], %[X_array], %[Ny]      # (UpperY - LowerY) * RatioY               \n\
                    srwi    %[X_array], %[X_array], 16         # unscale by 65536                         \n\
                    add     %[Nx], %[Nx], %[X_array]           # UpperX=LowerY + (UpperY-LowerY) * RatioY \n\
                    extsh   %[Nx], %[Nx]                       # extend sign                              \n\
            L19F_%=:                                                                                      \n\
                    subf.   %[A], %[Result], %[Nx]             # UpperX - LowerX                          \n\
                    beq     cr0, L99F_%=                       # if zero then Result = LowerX             \n\
                    b       L95F_%=                            # else find LowerX+(UpperX-LowerX)*RatioX  \n\
            L90F_%=:                                           # calculate Result                         \n\
                    lhaux   %[Result], %[Val_array], %[A]      # Result = Val_array[BaseIndex]            \n\
                    cmpwi   cr0, %[X0], 0                      # check if flag is zero                    \n\
                    beq     cr0, L99F_%=                       # if yes then exit                         \n\
                                                    # else RatioY=0 && Y_array[0] <= Yin <= Y_array[Ny-1] \n\
                    slwi    %[Ny], %[Ny], 1                    # obtain the double byte length of Ny      \n\
                    lhax    %[A], %[Val_array], %[Ny]          # Z1=Val_array[BaseIndex+Ny]               \n\
                    subf.   %[A], %[Result], %[A]              # dX = Z1 - Result                         \n\
                    beq     cr0, L99F_%=                       # exit if dX=0                             \n\
            L95F_%=:slwi    %[X], %[X0], 16                    # scale dX by 65536                        \n\
                    divwu   %[X], %[X], %[X1]                  # RatioX = dX / dX10                       \n\
                    addi    %[Y], %[X], 1                      # Round off factor calculation for RatioX  \n\
                    iselgt  %[X], %[Y], %[X]                   # choose Round off factor for rising curve \n\
                    mullw   %[X], %[X], %[A]                   # (UpperX - LowerX) * RatioX               \n\
                    srwi    %[X], %[X], 16                     # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X]         # Result=UpperX + (UpperX-LowerX) * RatioX \n\
            L99F_%=:                                                                                      \n\
                     ": [X0] "=b" (X0_u32), [X1] "=b" (X1_u32), [A] "=b" (Address_u32), [X2] "=b" (X2_u32),
                        [Y0] "=b" (Y0_u32),  [Y1] "=b" (Y1_u32), [X_array] "+b" (X_array), 
                        [Y_array] "+b" (Y_array), [Val_array] "+b" (Val_array), [Result] "=b" (Result_s32),
                        [X] "+b" (X_s32), [Y] "+b" (Y_s32), [Nx] "+b" (Nx_s32), [Ny] "+b" (Ny_s32)
                      : : "cc", "memory" );

    /* MISRA RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    /* MR12 RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    return (sint16) Result_s32;
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE uint8 rba_IfxMPCCommon_Prv_IntIpoMap_u16u8_u8_Inl(uint16 Xin, uint8 Yin, uint16 Nx, uint16 Ny, 
                                                               const uint16 * X_array, const uint8* Y_array, 
                                                               const uint8* Val_array)
{
    uint32  Result_u32;  
    uint32  X0_u32;      
    uint32  X1_u32;      
    uint32  Y0_u32;      
    uint32  Y1_u32;      
    uint32  Address_u32; 
    uint32  X2_u32;
    sint32  X_s32  = (sint32) Xin;      /* to avoid corruption of values at the higher bits */
    sint32  Y_s32  = (sint32) Yin;      /* to avoid corruption of values at the higher bits */
    sint32  Nx_s32 = (sint32) Nx;       /* to avoid corruption of values at the higher bits */
    sint32  Ny_s32 = (sint32) Ny;       /* to avoid corruption of values at the higher bits */
    
    asm volatile (" lhz     %[X2], 0(%[X_array])               # load X_array[0]                          \n\
                    cmpw    cr0, %[X], %[X2]                   # check if Xin <= X_array[0]               \n\
                    li      %[A], 0                            # make indexX as zero                      \n\
                    li      %[X0], 0                           # reset the flag for special cases         \n\
                    ble     cr0, L10F_%=                       # if yes then make a jump                  \n\
                    subi    %[A], %[Nx], 1                     # obtain the maximum array index, Nx-1     \n\
                    slwi    %[Y0], %[A], 1                     # obtain the double byte length            \n\
                    lhzx    %[X1], %[X_array], %[Y0]           # fetch biggest X_array, i.e. X_array[Nx-1]\n\
                    cmpw    cr0, %[X], %[X1]                   # check if Xin >= X_array[Nx-1]            \n\
                    bge     cr0, L9F_%=                        # if yes then make a jump                  \n\
                    sub     %[X1], %[X1], %[X2]                # X_array[Nx-1] - X_array[0]               \n\
                    sub     %[A], %[X], %[X2]                  # Xin - X_array[0]                         \n\
                    mullw   %[A], %[A], %[Nx]                  # (Xin - X_array[0] ) * Nx                 \n\
                    divwu   %[A], %[A], %[X1]                  # calculate approx index and call it as n  \n\
                    slwi    %[Y0], %[A], 1                     # obtain the double byte length            \n\
                    lhzux   %[X1], %[X_array], %[Y0]           # fetch X_array[n]                         \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n]               \n\
                    blt     L3F_%=                             # jump if lesser                           \n\
                    beq      cr0, L9F_%=                       # jump to search Yin in Y-array            \n\
            L1B_%=:                                            # perform forward linear search            \n\
                    mr      %[X2], %[X1]                       # assign X_array[n] to X0                  \n\
                    lhzu    %[X1], 2(%[X_array])               # fetch X_array[n+1]                       \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n+1]             \n\
                    blt     cr0, L7F_%=                        # branch out if it is lesser               \n\
                    addi    %[A], %[A], 1                      # increment n to find indexX               \n\
                    bgt     cr0, L1B_%=                        # loop through till it is greater          \n\
                    beq     L9F_%=                             # jump to search Yin in Y-array            \n\
            L2B_%=:                                            # perform backward linear search           \n\
                    mr      %[X1], %[X2]                       # assign X_array[n+1] to X1                \n\
            L3F_%=: subi    %[A], %[A], 1                      # decrement n to find indexX               \n\
                    lhzu    %[X2], -2(%[X_array])              # fetch X_array[n-1]                       \n\
                    cmpw    cr0, %[X], %[X2]                   # compare Xin and X_array[n-1]             \n\
                    blt     cr0, L2B_%=                        # loop through till it is lesser           \n\
            L7F_%=:                                                                                       \n\
                    sub     %[X1], %[X1], %[X2]                # dx10=X_array[indexX+1] - X_array[indexX] \n\
                    sub     %[X0], %[X], %[X2]                 # find dX = Xin - X_array[indexX]          \n\
            L9F_%=:                                                                                       \n\
                    mullw   %[A], %[A], %[Ny]                  # calculate indexX * Ny                    \n\
            L10F_%=:                                                                                      \n\
                    lbz     %[Y0], 0(%[Y_array])               # load Y_array[0]                          \n\
                    cmpw    cr0, %[Y], %[Y0]                   # check if Yin <= Y_array[0]               \n\
                    ble     cr0, L90F_%=                       # if yes then make a jump                  \n\
                    subi    %[Result], %[Ny], 1                # obtain the maximum array index, Ny-1     \n\
                    lbzx    %[Y1], %[Y_array], %[Result]       # fetch biggest Y_array, i.e. Y_array[Ny-1]\n\
                    cmpw    cr0, %[Y], %[Y1]                   # check if Yin < Y_array[Ny-1]             \n\
                    blt     cr0, L12F_%=                       # if yes continue searching                \n\
                    add     %[A], %[A], %[Result]              # calculate BaseIndex                      \n\
                    b       L90F_%=                            # make a jump to find the result           \n\
            L12F_%=:                                                                                      \n\
                    sub     %[Y1], %[Y1], %[Y0]                # Y_array[Ny-1] - Y_array[0]               \n\
                    sub     %[Result], %[Y], %[Y0]             # Yin - Y_array[0]                         \n\
                    mullw   %[Result], %[Result], %[Ny]        # (Yin - Y_array[0] ) * Ny                 \n\
                    divwu   %[Result], %[Result], %[Y1]        # calculate approx index and call it as n  \n\
                    lbzux   %[Y1], %[Y_array], %[Result]       # fetch Y_array[n]                         \n\
                    add     %[A], %[A], %[Result]              # calculate BaseIndex                      \n\
                    cmpw    cr0, %[Y], %[Y1]                   # compare Yin and Y_array[n]               \n\
                    blt     cr0, L13F_%=                       # jump if lesser                           \n\
                    beq      cr0, L90F_%=                      # jump if equal                            \n\
            L15B_%=:                                           # perform forward linear search            \n\
                    mr      %[Y0], %[Y1]                       # assign Y_array[n] to Y0                  \n\
                    lbzu    %[Y1], 1(%[Y_array])               # fetch Y_array[n+1]                       \n\
                    cmpw    cr0, %[Y], %[Y1]                   # compare Yin and Y_array[n+1]             \n\
                    blt     cr0, L17F_%=                       # branch out if it is lesser               \n\
                    addi    %[A], %[A], 1                      # increment n to find indexY               \n\
                    bgt     cr0, L15B_%=                       # loop through till it is greater          \n\
                    beq     cr0, L90F_%=                       # jump if equal                            \n\
            L13B_%=:                                           # perform backward linear search           \n\
                    mr      %[Y1], %[Y0]                       # assign Y_array[n+1] to Y1                \n\
            L13F_%=:subi    %[A], %[A], 1                      # decrement n to find indexY               \n\
                    lbzu    %[Y0], -1(%[Y_array])              # fetch Y_array[n-1]                       \n\
                    cmpw    cr0, %[Y], %[Y0]                   # compare Yin and Y_array[n-1]             \n\
                    blt     cr0, L13B_%=                       # loop through till it is lesser           \n\
                    beq     cr0, L90F_%=                       # branch out if it is equal                \n\
            L17F_%=:                                           # LowerX calculation                       \n\
                    sub     %[Y1], %[Y1], %[Y0]                # dY10=Y_array[indexY+1] - Y_array[indexY] \n\
                    subf    %[Y0], %[Y0], %[Y]                 # find dY = Yin - Y_array[indexY]          \n\
                    slwi    %[Y0], %[Y0], 16                   # scale dY by 65536                        \n\
                    divwu   %[Y0], %[Y0], %[Y1]                # RatioY = dY / dY10                       \n\
                    addi    %[Y1], %[Y0], 1                    # Round off factor calculation for RatioY  \n\
                    lbzux   %[Result], %[Val_array], %[A]      # LowerY = Val_array[BaseIndex]            \n\
                    lbz     %[A], 1(%[Val_array])              # UpperY = Val_array[BaseIndex+1]          \n\
                    subf.   %[A], %[Result], %[A]              # UpperY - LowerY                          \n\
                    beq     cr0, L18F_%=                       # if equal LowerX = LowerY                 \n\
                    iselgt  %[X_array], %[Y1], %[Y0]           # choose Round off factor for rising curve \n\
                    mullw   %[X_array], %[X_array], %[A]       # (UpperY - LowerY) * RatioY               \n\
                    srwi    %[X_array], %[X_array], 16         # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X_array]   # LowerX=LowerY + (UpperY-LowerY) * RatioY \n\
            L18F_%=:                                                                                      \n\
                    cmpwi   cr0, %[X0], 0                      # check if flag is reset                   \n\
                    beq     cr0, L99F_%=                       # exit if yes since RatioX will be zero    \n\
                    lbzux   %[Nx], %[Val_array], %[Ny]         # LowerY = Val_array[BaseIndex + Ny]       \n\
                    lbz     %[Ny], 1(%[Val_array])             # UpperY = Val_array[BaseIndex + Ny + 1]   \n\
                    subf.   %[Ny], %[Nx], %[Ny]                # UpperY - LowerY                          \n\
                    beq     cr0, L19F_%=                       # if equal UpperX = LowerY                 \n\
                    iselgt  %[X_array], %[Y1], %[Y0]           # choose Round off factor for rising curve \n\
                    mullw   %[X_array], %[X_array], %[Ny]      # (UpperY - LowerY) * RatioY               \n\
                    srwi    %[X_array], %[X_array], 16         # unscale by 65536                         \n\
                    add     %[Nx], %[Nx], %[X_array]           # UpperX=LowerY + (UpperY-LowerY) * RatioY \n\
            L19F_%=:                                                                                      \n\
                    rlwinm  %[Nx], %[Nx], 0, 24, 31            # extract only uint16 interpolation value  \n\
                    rlwinm  %[Result], %[Result], 0, 24, 31    # extract only uint16 interpolation value  \n\
                    subf.   %[A], %[Result], %[Nx]             # UpperX - LowerX                          \n\
                    beq     cr0, L99F_%=                       # if zero then Result = LowerX             \n\
                    b       L95F_%=                            # else find LowerX+(UpperX-LowerX)*RatioX  \n\
            L90F_%=:                                           # calculate Result                         \n\
                    lbzux   %[Result], %[Val_array], %[A]      # Result = Val_array[BaseIndex]            \n\
                    cmpwi   cr0, %[X0], 0                      # check if flag is zero                    \n\
                    beq     cr0, L99F_%=                       # if yes then exit                         \n\
                                                    # else RatioY=0 && Y_array[0] <= Yin <= Y_array[Ny-1] \n\
                    lbzx    %[A], %[Val_array], %[Ny]          # Z1=Val_array[BaseIndex+Ny]               \n\
                    subf.   %[A], %[Result], %[A]              # dX = Z1 - Result                         \n\
                    beq     cr0, L99F_%=                       # exit if dX=0                             \n\
            L95F_%=:slwi    %[X0], %[X0], 16                   # scale dX by 65536                        \n\
                    divwu   %[X0], %[X0], %[X1]                # RatioX = dX / dX10                       \n\
                    addi    %[X1], %[X0], 1                    # Round off factor calculation for RatioX  \n\
                    iselgt  %[X0], %[X1], %[X0]                # choose Round off factor for rising curve \n\
                    mullw   %[X0], %[X0], %[A]                 # (UpperX - LowerX) * RatioX               \n\
                    srwi    %[X0], %[X0], 16                   # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X0]        # Result=UpperX + (UpperX-LowerX) * RatioX \n\
            L99F_%=:                                                                                      \n\
                     ": [X0] "=&b" (X0_u32), [X1] "=&b" (X1_u32), [A] "=&b" (Address_u32), [X2] "=&b" (X2_u32),
                        [Y0] "=&b" (Y0_u32), [Y1] "=&b" (Y1_u32), [X_array] "+b" (X_array),
                        [Y_array] "+b" (Y_array), [Val_array] "+b" (Val_array), [Result] "=&b" (Result_u32),
                        [Nx] "+b" (Nx_s32), [Ny] "+b" (Ny_s32)
                      : [X] "b" (X_s32), [Y] "b" (Y_s32)
                      : "cc", "memory" );

    /* MISRA RULE 9.1 VIOLATION: Variable Result_u32 is set in assembler code. */
    /* MR12 RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    return (uint8) Result_u32;
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE sint8 rba_IfxMPCCommon_Prv_IntIpoMap_u8s8_s8_Inl(uint8 Xin, sint8 Yin, uint8 Nx, uint8 Ny, 
                                                              const uint8* X_array, const sint8* Y_array, 
                                                              const sint8* Val_array)
{
    uint32  X0_u32;     
    uint32  X1_u32;     
    uint32  Y0_u32;     
    uint32  Y1_u32;     
    uint32  temp_u32;     
    uint32  Address_u32;
    sint32  Result_s32; 

    uint32  X_u32 = (uint32)Xin;
    sint32  Y_s32 = (sint32)Yin;
    uint32  Nx_u32 = (uint32)Nx;
    uint32  Ny_u32 = (uint32)Ny;

    asm volatile (" lbz     %[X0], 0(%[X_array])               # load X_array[0]                          \n\
                    cmpw    cr0, %[X], %[X0]                   # check if Xin <= X_array[0]               \n\
                    li      %[A], 0                            # make indexX as zero                      \n\
                    li      %[t], 0                            # reset the flag for special cases         \n\
                    ble     cr0, L10F_%=                       # if yes then make a jump                  \n\
                    subi    %[A], %[Nx], 1                     # obtain the maximum array index, Nx-1     \n\
                    lbzx    %[X1], %[X_array], %[A]            # fetch biggest X_array, i.e. X_array[Nx-1]\n\
                    cmpw    cr0, %[X], %[X1]                   # check if Xin >= X_array[Nx-1]            \n\
                    bge     cr0, L9F_%=                        # if yes then make a jump                  \n\
                    sub     %[X1], %[X1], %[X0]                # X_array[Nx-1] - X_array[0]               \n\
                    sub     %[A], %[X], %[X0]                  # Xin - X_array[0]                         \n\
                    mullw   %[A], %[A], %[Nx]                  # (Xin - X_array[0] ) * Nx                 \n\
                    divwu   %[A], %[A], %[X1]                  # calculate approx index and call it as n  \n\
                    lbzux   %[X1], %[X_array], %[A]            # fetch X_array[n]                         \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n]               \n\
                    blt     L3F_%=                             # jump if lesser                           \n\
                    beq     L9F_%=                             # jump to search Yin in Y-array            \n\
            L1B_%=:                                            # perform forward linear search            \n\
                    mr      %[X0], %[X1]                       # assign X_array[n] to X0                  \n\
                    lbzu    %[X1], 1(%[X_array])               # fetch X_array[n+1]                       \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n+1]             \n\
                    blt     cr0, L7F_%=                        # branch out if it is lesser               \n\
                    addi    %[A], %[A], 1                      # increment n to find indexX               \n\
                    bgt     cr0, L1B_%=                        # loop through till it is greater          \n\
                    beq     L9F_%=                             # jump to search Yin in Y-array            \n\
            L2B_%=:                                            # perform backward linear search           \n\
                    mr      %[X1], %[X0]                       # assign X_array[n+1] to X1                \n\
            L3F_%=: subi    %[A], %[A], 1                      # decrement n to find indexX               \n\
                    lbzu    %[X0], -1(%[X_array])              # fetch X_array[n-1]                       \n\
                    cmpw    cr0, %[X], %[X0]                   # compare Xin and X_array[n-1]             \n\
                    blt     L2B_%=                             # loop through till it is lesser           \n\
            L7F_%=:                                                                                       \n\
                    sub     %[X1], %[X1], %[X0]                # dx10=X_array[indexX+1] - X_array[indexX] \n\
                    sub     %[t], %[X], %[X0]                  # find dX = Xin - X_array[indexX]          \n\
            L9F_%=: mullw   %[A], %[A], %[Ny]                  # calculate indexX * Ny                    \n\
            L10F_%=:lbz     %[Y0], 0(%[Y_array])               # load Y_array[0]                          \n\
                    extsb   %[Y0], %[Y0]                       # extend sign                              \n\
                    cmpw    cr0, %[Y], %[Y0]                   # check if Yin <= Y_array[0]               \n\
                    ble     cr0, L90F_%=                       # if yes then make a jump                  \n\
                    subi    %[Result], %[Ny], 1                # obtain the maximum array index, Ny-1     \n\
                    lbzx    %[Y1], %[Y_array], %[Result]       # fetch biggest Y_array, i.e. Y_array[Ny-1]\n\
                    extsb   %[Y1], %[Y1]                       # extend sign                              \n\
                    cmpw    cr0, %[Y], %[Y1]                   # check if Yin < Y_array[Ny-1]             \n\
                    blt     cr0, L12F_%=                       # if yes continue searching                \n\
                    add     %[A], %[A], %[Result]              # calculate BaseIndex                      \n\
                    b       L90F_%=                            # make a jump to find the result           \n\
            L12F_%=:                                                                                      \n\
                    sub     %[Y1], %[Y1], %[Y0]                # Y_array[Ny-1] - Y_array[0]               \n\
                    sub     %[Result], %[Y], %[Y0]             # Yin - Y_array[0]                         \n\
                    mullw   %[Result], %[Result], %[Ny]        # (Yin - Y_array[0] ) * Ny                 \n\
                    divwu   %[Result], %[Result], %[Y1]        # calculate approx index and call it as n  \n\
                    lbzux   %[Y1], %[Y_array], %[Result]       # fetch Y_array[n]                         \n\
                    extsb   %[Y1], %[Y1]                       # extend sign                              \n\
                    add     %[A], %[A], %[Result]              # calculate BaseIndex                      \n\
                    cmpw    cr0, %[Y], %[Y1]                   # compare Yin and Y_array[n]               \n\
                    blt     cr0, L13F_%=                       # jump if lesser                           \n\
                    beq     L90F_%=                            # jump if equal                            \n\
            L15B_%=:                                           # perform forward linear search            \n\
                    mr      %[Y0], %[Y1]                       # assign Y_array[n] to Y0                  \n\
                    lbzu    %[Y1], 1(%[Y_array])               # fetch Y_array[n+1]                       \n\
                    extsb   %[Y1], %[Y1]                       # extend sign                              \n\
                    cmpw    cr0, %[Y], %[Y1]                   # compare Yin and Y_array[n+1]             \n\
                    blt     cr0, L17F_%=                       # branch out if it is lesser               \n\
                    addi    %[A], %[A], 1                      # increment n to find indexY               \n\
                    bgt     cr0, L15B_%=                       # loop through till it is greater          \n\
                    beq     cr0, L90F_%=                       # jump if equal                            \n\
            L13B_%=:                                           # perform backward linear search           \n\
                    mr      %[Y1], %[Y0]                       # assign Y_array[n+1] to Y1                \n\
            L13F_%=:subi    %[A], %[A], 1                      # decrement n to find indexY               \n\
                    lbzu    %[Y0], -1(%[Y_array])              # fetch Y_array[n-1]                       \n\
                    extsb   %[Y0], %[Y0]                       # extend sign                              \n\
                    cmpw    cr0, %[Y], %[Y0]                   # compare Yin and Y_array[n-1]             \n\
                    blt     cr0, L13B_%=                       # loop through till it is lesser           \n\
                    beq     L90F_%=                            # branch out if it is equal                \n\
            L17F_%=:                                           # LowerX calculation                       \n\
                    sub     %[Y1], %[Y1], %[Y0]                # dY10=Y_array[indexY+1] - Y_array[indexY] \n\
                    subf    %[Y0], %[Y0], %[Y]                 # find dY = Yin - Y_array[indexY]          \n\
                    slwi    %[Y0], %[Y0], 16                   # scale dY by 65536                        \n\
                    divwu   %[Y0], %[Y0], %[Y1]                # RatioY = dY / dY10                       \n\
                    addi    %[Y1], %[Y0], 1                    # Round off factor calculation for RatioY  \n\
                    lbzux   %[Result], %[Val_array], %[A]      # LowerY = Val_array[BaseIndex]            \n\
                    extsb   %[Result], %[Result]               # extend sign                              \n\
                    lbz     %[A], 1(%[Val_array])              # UpperY = Val_array[BaseIndex+1]          \n\
                    extsb   %[A], %[A]                         # extend sign                              \n\
                    subf.   %[A], %[Result], %[A]              # UpperY - LowerY                          \n\
                    beq     cr0, L18F_%=                       # if equal LowerX = LowerY                 \n\
                    iselgt  %[X_array], %[Y1], %[Y0]           # choose Round off factor for rising curve \n\
                    mullw   %[X_array], %[X_array], %[A]       # (UpperY - LowerY) * RatioY               \n\
                    srwi    %[X_array], %[X_array], 16         # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X_array]   # LowerX=LowerY + (UpperY-LowerY) * RatioY \n\
                    extsb   %[Result], %[Result]               # extend sign                              \n\
            L18F_%=:                                                                                      \n\
                    cmpwi   cr0, %[t], 0                       # check if flag is reset                   \n\
                    beq     cr0, L99F_%=                       # exit if yes since RatioX will be zero    \n\
                    lbzux   %[Nx], %[Val_array], %[Ny]         # LowerY = Val_array[BaseIndex + Ny]       \n\
                    extsb   %[Nx], %[Nx]                       # extend sign                              \n\
                    lbz     %[Ny], 1(%[Val_array])             # UpperY = Val_array[BaseIndex + Ny + 1]   \n\
                    extsb   %[Ny], %[Ny]                       # extend sign                              \n\
                    subf.   %[Ny], %[Nx], %[Ny]                # UpperY - LowerY                          \n\
                    beq     cr0, L19F_%=                       # if equal UpperX = LowerY                 \n\
                    iselgt  %[X_array], %[Y1], %[Y0]           # choose Round off factor for rising curve \n\
                    mullw   %[X_array], %[X_array], %[Ny]      # (UpperY - LowerY) * RatioY               \n\
                    srwi    %[X_array], %[X_array], 16         # unscale by 65536                         \n\
                    add     %[Nx], %[Nx], %[X_array]           # UpperX=LowerY + (UpperY-LowerY) * RatioY \n\
                    extsb   %[Nx], %[Nx]                       # extend sign                              \n\
            L19F_%=:                                                                                      \n\
                    subf.   %[A], %[Result], %[Nx]             # UpperX - LowerX                          \n\
                    beq     cr0, L99F_%=                       # if zero then Result = LowerX             \n\
                    b       L95F_%=                            # else find LowerX+(UpperX-LowerX)*RatioX  \n\
            L90F_%=:                                           # calculate Result                         \n\
                    lbzux   %[Result], %[Val_array], %[A]      # Result = Val_array[BaseIndex]            \n\
                    extsb   %[Result], %[Result]               # extend sign                              \n\
                    cmpwi   cr0, %[t], 0                       # check if flag is zero                    \n\
                    beq     cr0, L99F_%=                       # if yes then exit                         \n\
                                                    # else RatioY=0 && Y_array[0] <= Yin <= Y_array[Ny-1] \n\
                    lbzx    %[A], %[Val_array], %[Ny]          # Z1=Val_array[BaseIndex+Ny]               \n\
                    extsb   %[A], %[A]                         # extend sign                              \n\
                    subf.   %[A], %[Result], %[A]              # dX = Z1 - Result                         \n\
                    beq     cr0, L99F_%=                       # exit if dX=0                             \n\
            L95F_%=:slwi    %[X], %[t], 16                     # scale dX by 65536                        \n\
                    divwu   %[X], %[X], %[X1]                  # RatioX = dX / dX10                       \n\
                    addi    %[Y], %[X], 1                      # Round off factor calculation for RatioX  \n\
                    iselgt  %[X], %[Y], %[X]                   # choose Round off factor for rising curve \n\
                    mullw   %[X], %[X], %[A]                   # (UpperX - LowerX) * RatioX               \n\
                    srwi    %[X], %[X], 16                     # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X]         # Result=UpperX + (UpperX-LowerX) * RatioX \n\
            L99F_%=:                                                                                      \n\
                     ": [X0] "=b" (X0_u32), [X1] "=b" (X1_u32),
                        [Y0] "=b" (Y0_u32), [Y1] "=b" (Y1_u32), [t] "=b" (temp_u32), 
                        [A] "=b" (Address_u32), [Result] "=b" (Result_s32),
                        [X_array] "+b" (X_array), [Y_array] "+b" (Y_array), [Val_array] "+b" (Val_array), 
                        [X] "+b" (X_u32), [Y] "+b" (Y_s32), [Nx] "+b" (Nx_u32), [Ny] "+b" (Ny_u32)
                      : 
                      : "cc", "memory" );

    /* MISRA RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    /* MR12 RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    return (sint8)Result_s32;
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE uint8 rba_IfxMPCCommon_Prv_IntIpoMap_u8s8_u8_Inl(uint8 Xin, sint8 Yin, uint8 Nx, uint8 Ny, 
                                                              const uint8* X_array, const sint8* Y_array, 
                                                              const uint8* Val_array)
{
    uint32  X0_u32;     
    uint32  X1_u32;     
    uint32  Y0_u32;     
    uint32  Y1_u32;     
    uint32  temp_u32;     
    uint32  Address_u32;
    uint32  Result_u32; 

    uint32  X_u32 = (uint32)Xin;
    sint32  Y_s32 = (sint32)Yin;
    uint32  Nx_u32 = (uint32)Nx;
    uint32  Ny_u32 = (uint32)Ny;

    asm volatile (" lbz     %[X0], 0(%[X_array])               # load X_array[0]                          \n\
                    cmpw    cr0, %[X], %[X0]                   # check if Xin <= X_array[0]               \n\
                    li      %[A], 0                            # make indexX as zero                      \n\
                    li      %[t], 0                            # reset the flag for special cases         \n\
                    ble     cr0, L10F_%=                       # if yes then make a jump                  \n\
                    subi    %[A], %[Nx], 1                     # obtain the maximum array index, Nx-1     \n\
                    lbzx    %[X1], %[X_array], %[A]            # fetch biggest X_array, i.e. X_array[Nx-1]\n\
                    cmpw    cr0, %[X], %[X1]                   # check if Xin >= X_array[Nx-1]            \n\
                    bge     cr0, L9F_%=                        # if yes then make a jump                  \n\
                    sub     %[X1], %[X1], %[X0]                # X_array[Nx-1] - X_array[0]               \n\
                    sub     %[A], %[X], %[X0]                  # Xin - X_array[0]                         \n\
                    mullw   %[A], %[A], %[Nx]                  # (Xin - X_array[0] ) * Nx                 \n\
                    divwu   %[A], %[A], %[X1]                  # calculate approx index and call it as n  \n\
                    lbzux   %[X1], %[X_array], %[A]            # fetch X_array[n]                         \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n]               \n\
                    blt     L3F_%=                             # jump if lesser                           \n\
                    beq     L9F_%=                             # jump to search Yin in Y-array            \n\
            L1B_%=:                                            # perform forward linear search            \n\
                    mr      %[X0], %[X1]                       # assign X_array[n] to X0                  \n\
                    lbzu    %[X1], 1(%[X_array])               # fetch X_array[n+1]                       \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n+1]             \n\
                    blt     cr0, L7F_%=                        # branch out if it is lesser               \n\
                    addi    %[A], %[A], 1                      # increment n to find indexX               \n\
                    bgt     cr0, L1B_%=                        # loop through till it is greater          \n\
                    beq     L9F_%=                             # jump to search Yin in Y-array            \n\
            L2B_%=:                                            # perform backward linear search           \n\
                    mr      %[X1], %[X0]                       # assign X_array[n+1] to X1                \n\
            L3F_%=: subi    %[A], %[A], 1                      # decrement n to find indexX               \n\
                    lbzu    %[X0], -1(%[X_array])              # fetch X_array[n-1]                       \n\
                    cmpw    cr0, %[X], %[X0]                   # compare Xin and X_array[n-1]             \n\
                    blt     L2B_%=                             # loop through till it is lesser           \n\
            L7F_%=:                                                                                       \n\
                    sub     %[X1], %[X1], %[X0]                # dx10=X_array[indexX+1] - X_array[indexX] \n\
                    sub     %[t], %[X], %[X0]                  # find dX = Xin - X_array[indexX]          \n\
            L9F_%=: mullw   %[A], %[A], %[Ny]                  # calculate indexX * Ny                    \n\
            L10F_%=:lbz     %[Y0], 0(%[Y_array])               # load Y_array[0]                          \n\
                    extsb   %[Y0], %[Y0]                       # extend sign                              \n\
                    cmpw    cr0, %[Y], %[Y0]                   # check if Yin <= Y_array[0]               \n\
                    ble     cr0, L90F_%=                       # if yes then make a jump                  \n\
                    subi    %[Result], %[Ny], 1                # obtain the maximum array index, Ny-1     \n\
                    lbzx    %[Y1], %[Y_array], %[Result]       # fetch biggest Y_array, i.e. Y_array[Ny-1]\n\
                    extsb   %[Y1], %[Y1]                       # extend sign                              \n\
                    cmpw    cr0, %[Y], %[Y1]                   # check if Yin < Y_array[Ny-1]             \n\
                    blt     cr0, L12F_%=                       # if yes continue searching                \n\
                    add     %[A], %[A], %[Result]              # calculate BaseIndex                      \n\
                    b       L90F_%=                            # make a jump to find the result           \n\
            L12F_%=:                                                                                      \n\
                    sub     %[Y1], %[Y1], %[Y0]                # Y_array[Ny-1] - Y_array[0]               \n\
                    sub     %[Result], %[Y], %[Y0]             # Yin - Y_array[0]                         \n\
                    mullw   %[Result], %[Result], %[Ny]        # (Yin - Y_array[0] ) * Ny                 \n\
                    divwu   %[Result], %[Result], %[Y1]        # calculate approx index and call it as n  \n\
                    lbzux   %[Y1], %[Y_array], %[Result]       # fetch Y_array[n]                         \n\
                    extsb   %[Y1], %[Y1]                       # extend sign                              \n\
                    add     %[A], %[A], %[Result]              # calculate BaseIndex                      \n\
                    cmpw    cr0, %[Y], %[Y1]                   # compare Yin and Y_array[n]               \n\
                    blt     cr0, L13F_%=                       # jump if lesser                           \n\
                    beq     L90F_%=                            # jump if equal                            \n\
            L15B_%=:                                           # perform forward linear search            \n\
                    mr      %[Y0], %[Y1]                       # assign Y_array[n] to Y0                  \n\
                    lbzu    %[Y1], 1(%[Y_array])               # fetch Y_array[n+1]                       \n\
                    extsb   %[Y1], %[Y1]                       # extend sign                              \n\
                    cmpw    cr0, %[Y], %[Y1]                   # compare Yin and Y_array[n+1]             \n\
                    blt     cr0, L17F_%=                       # branch out if it is lesser               \n\
                    addi    %[A], %[A], 1                      # increment n to find indexY               \n\
                    bgt     cr0, L15B_%=                       # loop through till it is greater          \n\
                    beq     cr0, L90F_%=                       # jump if equal                            \n\
            L13B_%=:                                           # perform backward linear search           \n\
                    mr      %[Y1], %[Y0]                       # assign Y_array[n+1] to Y1                \n\
            L13F_%=:subi    %[A], %[A], 1                      # decrement n to find indexY               \n\
                    lbzu    %[Y0], -1(%[Y_array])              # fetch Y_array[n-1]                       \n\
                    extsb   %[Y0], %[Y0]                       # extend sign                              \n\
                    cmpw    cr0, %[Y], %[Y0]                   # compare Yin and Y_array[n-1]             \n\
                    blt     cr0, L13B_%=                       # loop through till it is lesser           \n\
                    beq     L90F_%=                            # branch out if it is equal                \n\
            L17F_%=:                                           # LowerX calculation                       \n\
                    sub     %[Y1], %[Y1], %[Y0]                # dY10=Y_array[indexY+1] - Y_array[indexY] \n\
                    subf    %[Y0], %[Y0], %[Y]                 # find dY = Yin - Y_array[indexY]          \n\
                    slwi    %[Y0], %[Y0], 16                   # scale dY by 65536                        \n\
                    divwu   %[Y0], %[Y0], %[Y1]                # RatioY = dY / dY10                       \n\
                    addi    %[Y1], %[Y0], 1                    # Round off factor calculation for RatioY  \n\
                    lbzux   %[Result], %[Val_array], %[A]      # LowerY = Val_array[BaseIndex]            \n\
                    lbz     %[A], 1(%[Val_array])              # UpperY = Val_array[BaseIndex+1]          \n\
                    subf.   %[A], %[Result], %[A]              # UpperY - LowerY                          \n\
                    beq     cr0, L18F_%=                       # if equal LowerX = LowerY                 \n\
                    iselgt  %[X_array], %[Y1], %[Y0]           # choose Round off factor for rising curve \n\
                    mullw   %[X_array], %[X_array], %[A]       # (UpperY - LowerY) * RatioY               \n\
                    srwi    %[X_array], %[X_array], 16         # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X_array]   # LowerX=LowerY + (UpperY-LowerY) * RatioY \n\
            L18F_%=:                                                                                      \n\
                    cmpwi   cr0, %[t], 0                       # check if flag is reset                   \n\
                    beq     cr0, L99F_%=                       # exit if yes since RatioX will be zero    \n\
                    lbzux   %[Nx], %[Val_array], %[Ny]         # LowerY = Val_array[BaseIndex + Ny]       \n\
                    lbz     %[Ny], 1(%[Val_array])             # UpperY = Val_array[BaseIndex + Ny + 1]   \n\
                    subf.   %[Ny], %[Nx], %[Ny]                # UpperY - LowerY                          \n\
                    beq     cr0, L19F_%=                       # if equal UpperX = LowerY                 \n\
                    iselgt  %[X_array], %[Y1], %[Y0]           # choose Round off factor for rising curve \n\
                    mullw   %[X_array], %[X_array], %[Ny]      # (UpperY - LowerY) * RatioY               \n\
                    srwi    %[X_array], %[X_array], 16         # unscale by 65536                         \n\
                    add     %[Nx], %[Nx], %[X_array]           # UpperX=LowerY + (UpperY-LowerY) * RatioY \n\
            L19F_%=:                                                                                      \n\
                    rlwinm  %[Nx], %[Nx], 0, 24, 31            # extract only uint8 interpolation value   \n\
                    rlwinm  %[Result], %[Result], 0, 24, 31    # extract only uint8 interpolation value   \n\
                    subf.   %[A], %[Result], %[Nx]             # UpperX - LowerX                          \n\
                    beq     cr0, L99F_%=                       # if zero then Result = LowerX             \n\
                    b       L95F_%=                            # else find LowerX+(UpperX-LowerX)*RatioX  \n\
            L90F_%=:                                           # calculate Result                         \n\
                    lbzux   %[Result], %[Val_array], %[A]      # Result = Val_array[BaseIndex]            \n\
                    cmpwi   cr0, %[t], 0                       # check if flag is zero                    \n\
                    beq     cr0, L99F_%=                       # if yes then exit                         \n\
                                                    # else RatioY=0 && Y_array[0] <= Yin <= Y_array[Ny-1] \n\
                    lbzx    %[A], %[Val_array], %[Ny]          # Z1=Val_array[BaseIndex+Ny]               \n\
                    subf.   %[A], %[Result], %[A]              # dX = Z1 - Result                         \n\
                    beq     cr0, L99F_%=                       # exit if dX=0                             \n\
            L95F_%=:slwi    %[X], %[t], 16                     # scale dX by 65536                        \n\
                    divwu   %[X], %[X], %[X1]                  # RatioX = dX / dX10                       \n\
                    addi    %[Y], %[X], 1                      # Round off factor calculation for RatioX  \n\
                    iselgt  %[X], %[Y], %[X]                   # choose Round off factor for rising curve \n\
                    mullw   %[X], %[X], %[A]                   # (UpperX - LowerX) * RatioX               \n\
                    srwi    %[X], %[X], 16                     # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X]         # Result=UpperX + (UpperX-LowerX) * RatioX \n\
            L99F_%=:                                                                                      \n\
                     ": [X0] "=b" (X0_u32), [X1] "=b" (X1_u32),
                        [Y0] "=b" (Y0_u32), [Y1] "=b" (Y1_u32), [t] "=b" (temp_u32),
                        [A] "=b" (Address_u32), [Result] "=b" (Result_u32),
                        [X_array] "+b" (X_array), [Y_array] "+b" (Y_array), [Val_array] "+b" (Val_array), 
                        [X] "+b" (X_u32), [Y] "+b" (Y_s32), [Nx] "+b" (Nx_u32), [Ny] "+b" (Ny_u32)
                      : 
                      : "cc", "memory" );

    /* MISRA RULE 9.1 VIOLATION: Variable Result_u32 is set in assembler code. */
    /* MR12 RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    return (uint8)Result_u32;
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE sint8 rba_IfxMPCCommon_Prv_IntIpoMap_u8u8_s8_Inl(uint8 Xin, uint8 Yin, uint8 Nx, uint8 Ny, 
                                                              const uint8* X_array, const uint8* Y_array, 
                                                              const sint8* Val_array)
{
    uint32  X0_u32;     
    uint32  X1_u32;     
    uint32  Y0_u32;     
    uint32  Y1_u32;     
    uint32  temp_u32;   
    uint32  Address_u32;
    sint32  Result_s32; 

    uint32  X_u32 = (uint32)Xin;
    uint32  Y_u32 = (uint32)Yin;
    uint32  Nx_u32 = (uint32)Nx;
    uint32  Ny_u32 = (uint32)Ny;

    asm volatile (" lbz     %[X0], 0(%[X_array])               # load X_array[0]                          \n\
                    cmpw    cr0, %[X], %[X0]                   # check if Xin <= X_array[0]               \n\
                    li      %[A], 0                            # make indexX as zero                      \n\
                    li      %[t], 0                            # reset the flag for special cases         \n\
                    ble     cr0, L10F_%=                       # if yes then make a jump                  \n\
                    subi    %[A], %[Nx], 1                     # obtain the maximum array index, Nx-1     \n\
                    lbzx    %[X1], %[X_array], %[A]            # fetch biggest X_array, i.e. X_array[Nx-1]\n\
                    cmpw    cr0, %[X], %[X1]                   # check if Xin >= X_array[Nx-1]            \n\
                    bge     cr0, L9F_%=                        # if yes then make a jump                  \n\
                    sub     %[X1], %[X1], %[X0]                # X_array[Nx-1] - X_array[0]               \n\
                    sub     %[A], %[X], %[X0]                  # Xin - X_array[0]                         \n\
                    mullw   %[A], %[A], %[Nx]                  # (Xin - X_array[0] ) * Nx                 \n\
                    divwu   %[A], %[A], %[X1]                  # calculate approx index and call it as n  \n\
                    lbzux   %[X1], %[X_array], %[A]            # fetch X_array[n]                         \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n]               \n\
                    blt     L3F_%=                             # jump if lesser                           \n\
                    beq     L9F_%=                             # jump to search Yin in Y-array            \n\
            L1B_%=:                                            # perform forward linear search            \n\
                    mr      %[X0], %[X1]                       # assign X_array[n] to X0                  \n\
                    lbzu    %[X1], 1(%[X_array])               # fetch X_array[n+1]                       \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n+1]             \n\
                    blt     cr0, L7F_%=                        # branch out if it is lesser               \n\
                    addi    %[A], %[A], 1                      # increment n to find indexX               \n\
                    bgt     cr0, L1B_%=                        # loop through till it is greater          \n\
                    beq     L9F_%=                             # jump to search Yin in Y-array            \n\
            L2B_%=:                                            # perform backward linear search           \n\
                    mr      %[X1], %[X0]                       # assign X_array[n+1] to X1                \n\
            L3F_%=: subi    %[A], %[A], 1                      # decrement n to find indexX               \n\
                    lbzu    %[X0], -1(%[X_array])              # fetch X_array[n-1]                       \n\
                    cmpw    cr0, %[X], %[X0]                   # compare Xin and X_array[n-1]             \n\
                    blt     L2B_%=                             # loop through till it is lesser           \n\
            L7F_%=:                                                                                       \n\
                    sub     %[X1], %[X1], %[X0]                # dx10=X_array[indexX+1] - X_array[indexX] \n\
                    sub     %[t], %[X], %[X0]                  # find dX = Xin - X_array[indexX]          \n\
            L9F_%=: mullw   %[A], %[A], %[Ny]                  # calculate indexX * Ny                    \n\
            L10F_%=:lbz     %[Y0], 0(%[Y_array])               # load Y_array[0]                          \n\
                    cmpw    cr0, %[Y], %[Y0]                   # check if Yin <= Y_array[0]               \n\
                    ble     cr0, L90F_%=                       # if yes then make a jump                  \n\
                    subi    %[Result], %[Ny], 1                # obtain the maximum array index, Ny-1     \n\
                    lbzx    %[Y1], %[Y_array], %[Result]       # fetch biggest Y_array, i.e. Y_array[Ny-1]\n\
                    cmpw    cr0, %[Y], %[Y1]                   # check if Yin < Y_array[Ny-1]             \n\
                    blt     cr0, L12F_%=                       # if yes continue searching                \n\
                    add     %[A], %[A], %[Result]              # calculate BaseIndex                      \n\
                    b       L90F_%=                            # make a jump to find the result           \n\
            L12F_%=:                                                                                      \n\
                    sub     %[Y1], %[Y1], %[Y0]                # Y_array[Ny-1] - Y_array[0]               \n\
                    sub     %[Result], %[Y], %[Y0]             # Yin - Y_array[0]                         \n\
                    mullw   %[Result], %[Result], %[Ny]        # (Yin - Y_array[0] ) * Ny                 \n\
                    divwu   %[Result], %[Result], %[Y1]        # calculate approx index and call it as n  \n\
                    lbzux   %[Y1], %[Y_array], %[Result]       # fetch Y_array[n]                         \n\
                    add     %[A], %[A], %[Result]              # calculate BaseIndex                      \n\
                    cmpw    cr0, %[Y], %[Y1]                   # compare Yin and Y_array[n]               \n\
                    blt     cr0, L13F_%=                       # jump if lesser                           \n\
                    beq     L90F_%=                            # jump if equal                            \n\
            L15B_%=:                                           # perform forward linear search            \n\
                    mr      %[Y0], %[Y1]                       # assign Y_array[n] to Y0                  \n\
                    lbzu    %[Y1], 1(%[Y_array])               # fetch Y_array[n+1]                       \n\
                    cmpw    cr0, %[Y], %[Y1]                   # compare Yin and Y_array[n+1]             \n\
                    blt     cr0, L17F_%=                       # branch out if it is lesser               \n\
                    addi    %[A], %[A], 1                      # increment n to find indexY               \n\
                    bgt     cr0, L15B_%=                       # loop through till it is greater          \n\
                    beq     cr0, L90F_%=                       # jump if equal                            \n\
            L13B_%=:                                           # perform backward linear search           \n\
                    mr      %[Y1], %[Y0]                       # assign Y_array[n+1] to Y1                \n\
            L13F_%=:subi    %[A], %[A], 1                      # decrement n to find indexY               \n\
                    lbzu    %[Y0], -1(%[Y_array])              # fetch Y_array[n-1]                       \n\
                    cmpw    cr0, %[Y], %[Y0]                   # compare Yin and Y_array[n-1]             \n\
                    blt     cr0, L13B_%=                       # loop through till it is lesser           \n\
                    beq     L90F_%=                            # branch out if it is equal                \n\
            L17F_%=:                                           # LowerX calculation                       \n\
                    sub     %[Y1], %[Y1], %[Y0]                # dY10=Y_array[indexY+1] - Y_array[indexY] \n\
                    subf    %[Y0], %[Y0], %[Y]                 # find dY = Yin - Y_array[indexY]          \n\
                    slwi    %[Y0], %[Y0], 16                   # scale dY by 65536                        \n\
                    divwu   %[Y0], %[Y0], %[Y1]                # RatioY = dY / dY10                       \n\
                    addi    %[Y1], %[Y0], 1                    # Round off factor calculation for RatioY  \n\
                    lbzux   %[Result], %[Val_array], %[A]      # LowerY = Val_array[BaseIndex]            \n\
                    extsb   %[Result], %[Result]               # extend sign                              \n\
                    lbz     %[A], 1(%[Val_array])              # UpperY = Val_array[BaseIndex+1]          \n\
                    extsb   %[A], %[A]                         # extend sign                              \n\
                    subf.   %[A], %[Result], %[A]              # UpperY - LowerY                          \n\
                    beq     cr0, L18F_%=                       # if equal LowerX = LowerY                 \n\
                    iselgt  %[X_array], %[Y1], %[Y0]           # choose Round off factor for rising curve \n\
                    mullw   %[X_array], %[X_array], %[A]       # (UpperY - LowerY) * RatioY               \n\
                    srwi    %[X_array], %[X_array], 16         # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X_array]   # LowerX=LowerY + (UpperY-LowerY) * RatioY \n\
                    extsb   %[Result], %[Result]               # extend sign                              \n\
            L18F_%=:                                                                                      \n\
                    cmpwi   cr0, %[t], 0                       # check if flag is reset                   \n\
                    beq     cr0, L99F_%=                       # exit if yes since RatioX will be zero    \n\
                    lbzux   %[Nx], %[Val_array], %[Ny]         # LowerY = Val_array[BaseIndex + Ny]       \n\
                    extsb   %[Nx], %[Nx]                       # extend sign                              \n\
                    lbz     %[Ny], 1(%[Val_array])             # UpperY = Val_array[BaseIndex + Ny + 1]   \n\
                    extsb   %[Ny], %[Ny]                       # extend sign                              \n\
                    subf.   %[Ny], %[Nx], %[Ny]                # UpperY - LowerY                          \n\
                    beq     cr0, L19F_%=                       # if equal UpperX = LowerY                 \n\
                    iselgt  %[X_array], %[Y1], %[Y0]           # choose Round off factor for rising curve \n\
                    mullw   %[X_array], %[X_array], %[Ny]      # (UpperY - LowerY) * RatioY               \n\
                    srwi    %[X_array], %[X_array], 16         # unscale by 65536                         \n\
                    add     %[Nx], %[Nx], %[X_array]           # UpperX=LowerY + (UpperY-LowerY) * RatioY \n\
                    extsb   %[Nx], %[Nx]                       # extend sign                              \n\
            L19F_%=:                                                                                      \n\
                    subf.   %[A], %[Result], %[Nx]             # UpperX - LowerX                          \n\
                    beq     cr0, L99F_%=                       # if zero then Result = LowerX             \n\
                    b       L95F_%=                            # else find LowerX+(UpperX-LowerX)*RatioX  \n\
            L90F_%=:                                           # calculate Result                         \n\
                    lbzux   %[Result], %[Val_array], %[A]      # Result = Val_array[BaseIndex]            \n\
                    extsb   %[Result], %[Result]               # extend sign                              \n\
                    cmpwi   cr0, %[t], 0                       # check if flag is zero                    \n\
                    beq     cr0, L99F_%=                       # if yes then exit                         \n\
                                                               # else RatioY=0 && Y_array[0] <= Yin <= Y_array[Ny-1] \n\
                    lbzx    %[A], %[Val_array], %[Ny]          # Z1=Val_array[BaseIndex+Ny]               \n\
                    extsb   %[A], %[A]                         # extend sign                              \n\
                    subf.   %[A], %[Result], %[A]              # dX = Z1 - Result                         \n\
                    beq     cr0, L99F_%=                       # exit if dX=0                             \n\
            L95F_%=:slwi    %[X], %[t], 16                     # scale dX by 65536                        \n\
                    divwu   %[X], %[X], %[X1]                  # RatioX = dX / dX10                       \n\
                    addi    %[Y], %[X], 1                      # Round off factor calculation for RatioX  \n\
                    iselgt  %[X], %[Y], %[X]                   # choose Round off factor for rising curve \n\
                    mullw   %[X], %[X], %[A]                   # (UpperX - LowerX) * RatioX               \n\
                    srwi    %[X], %[X], 16                     # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X]         # Result=UpperX + (UpperX-LowerX) * RatioX \n\
            L99F_%=:                                                                                      \n\
                     ": [X0] "=b" (X0_u32), [X1] "=b" (X1_u32),
                        [Y0] "=b" (Y0_u32), [Y1] "=b" (Y1_u32), [t] "=b" (temp_u32), 
                        [A] "=b" (Address_u32), [Result] "=b" (Result_s32),
                        [X_array] "+b" (X_array), [Y_array] "+b" (Y_array), [Val_array] "+b" (Val_array), 
                        [X] "+b" (X_u32), [Y] "+b" (Y_u32), [Nx] "+b" (Nx_u32), [Ny] "+b" (Ny_u32)
                      : 
                      : "cc", "memory" );

    /* MISRA RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    /* MR12 RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    return (sint8)Result_s32;
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE uint8 rba_IfxMPCCommon_Prv_IntIpoMap_u8u8_u8_Inl(uint8 Xin, uint8 Yin, uint8 Nx, uint8 Ny, 
                                                              const uint8* X_array, const uint8* Y_array, 
                                                              const uint8* Val_array)
{
    uint32  X0_u32;     
    uint32  X1_u32;     
    uint32  Y0_u32;     
    uint32  Y1_u32;     
    uint32  temp_u32;   
    uint32  Address_u32;
    uint32  Result_u32; 

    uint32  X_u32 = (uint32)Xin;
    uint32  Y_u32 = (uint32)Yin;
    uint32  Nx_u32 = (uint32)Nx;
    uint32  Ny_u32 = (uint32)Ny;

    asm volatile (" lbz     %[X0], 0(%[X_array])               # load X_array[0]                          \n\
                    cmpw    cr0, %[X], %[X0]                   # check if Xin <= X_array[0]               \n\
                    li      %[A], 0                            # make indexX as zero                      \n\
                    li      %[t], 0                            # reset the flag for special cases         \n\
                    ble     cr0, L10F_%=                       # if yes then make a jump                  \n\
                    subi    %[A], %[Nx], 1                     # obtain the maximum array index, Nx-1     \n\
                    lbzx    %[X1], %[X_array], %[A]            # fetch biggest X_array, i.e. X_array[Nx-1]\n\
                    cmpw    cr0, %[X], %[X1]                   # check if Xin >= X_array[Nx-1]            \n\
                    bge     cr0, L9F_%=                        # if yes then make a jump                  \n\
                    sub     %[X1], %[X1], %[X0]                # X_array[Nx-1] - X_array[0]               \n\
                    sub     %[A], %[X], %[X0]                  # Xin - X_array[0]                         \n\
                    mullw   %[A], %[A], %[Nx]                  # (Xin - X_array[0] ) * Nx                 \n\
                    divwu   %[A], %[A], %[X1]                  # calculate approx index and call it as n  \n\
                    lbzux   %[X1], %[X_array], %[A]            # fetch X_array[n]                         \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n]               \n\
                    blt     L3F_%=                             # jump if lesser                           \n\
                    beq     L9F_%=                             # jump to search Yin in Y-array            \n\
            L1B_%=:                                            # perform forward linear search            \n\
                    mr      %[X0], %[X1]                       # assign X_array[n] to X0                  \n\
                    lbzu    %[X1], 1(%[X_array])               # fetch X_array[n+1]                       \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n+1]             \n\
                    blt     cr0, L7F_%=                        # branch out if it is lesser               \n\
                    addi    %[A], %[A], 1                      # increment n to find indexX               \n\
                    bgt     cr0, L1B_%=                        # loop through till it is greater          \n\
                    beq     L9F_%=                             # jump to search Yin in Y-array            \n\
            L2B_%=:                                            # perform backward linear search           \n\
                    mr      %[X1], %[X0]                       # assign X_array[n+1] to X1                \n\
            L3F_%=: subi    %[A], %[A], 1                      # decrement n to find indexX               \n\
                    lbzu    %[X0], -1(%[X_array])              # fetch X_array[n-1]                       \n\
                    cmpw    cr0, %[X], %[X0]                   # compare Xin and X_array[n-1]             \n\
                    blt     L2B_%=                             # loop through till it is lesser           \n\
            L7F_%=:                                                                                       \n\
                    sub     %[X1], %[X1], %[X0]                # dx10=X_array[indexX+1] - X_array[indexX] \n\
                    sub     %[t], %[X], %[X0]                  # find dX = Xin - X_array[indexX]          \n\
            L9F_%=: mullw   %[A], %[A], %[Ny]                  # calculate indexX * Ny                    \n\
            L10F_%=:lbz     %[Y0], 0(%[Y_array])               # load Y_array[0]                          \n\
                    cmpw    cr0, %[Y], %[Y0]                   # check if Yin <= Y_array[0]               \n\
                    ble     cr0, L90F_%=                       # if yes then make a jump                  \n\
                    subi    %[Result], %[Ny], 1                # obtain the maximum array index, Ny-1     \n\
                    lbzx    %[Y1], %[Y_array], %[Result]       # fetch biggest Y_array, i.e. Y_array[Ny-1]\n\
                    cmpw    cr0, %[Y], %[Y1]                   # check if Yin < Y_array[Ny-1]             \n\
                    blt     cr0, L12F_%=                       # if yes continue searching                \n\
                    add     %[A], %[A], %[Result]              # calculate BaseIndex                      \n\
                    b       L90F_%=                            # make a jump to find the result           \n\
            L12F_%=:                                                                                      \n\
                    sub     %[Y1], %[Y1], %[Y0]                # Y_array[Ny-1] - Y_array[0]               \n\
                    sub     %[Result], %[Y], %[Y0]             # Yin - Y_array[0]                         \n\
                    mullw   %[Result], %[Result], %[Ny]        # (Yin - Y_array[0] ) * Ny                 \n\
                    divwu   %[Result], %[Result], %[Y1]        # calculate approx index and call it as n  \n\
                    lbzux   %[Y1], %[Y_array], %[Result]       # fetch Y_array[n]                         \n\
                    add     %[A], %[A], %[Result]              # calculate BaseIndex                      \n\
                    cmpw    cr0, %[Y], %[Y1]                   # compare Yin and Y_array[n]               \n\
                    blt     cr0, L13F_%=                       # jump if lesser                           \n\
                    beq     L90F_%=                            # jump if equal                            \n\
            L15B_%=:                                           # perform forward linear search            \n\
                    mr      %[Y0], %[Y1]                       # assign Y_array[n] to Y0                  \n\
                    lbzu    %[Y1], 1(%[Y_array])               # fetch Y_array[n+1]                       \n\
                    cmpw    cr0, %[Y], %[Y1]                   # compare Yin and Y_array[n+1]             \n\
                    blt     cr0, L17F_%=                       # branch out if it is lesser               \n\
                    addi    %[A], %[A], 1                      # increment n to find indexY               \n\
                    bgt     cr0, L15B_%=                       # loop through till it is greater          \n\
                    beq     cr0, L90F_%=                       # jump if equal                            \n\
            L13B_%=:                                           # perform backward linear search           \n\
                    mr      %[Y1], %[Y0]                       # assign Y_array[n+1] to Y1                \n\
            L13F_%=:subi    %[A], %[A], 1                      # decrement n to find indexY               \n\
                    lbzu    %[Y0], -1(%[Y_array])              # fetch Y_array[n-1]                       \n\
                    cmpw    cr0, %[Y], %[Y0]                   # compare Yin and Y_array[n-1]             \n\
                    blt     cr0, L13B_%=                       # loop through till it is lesser           \n\
                    beq     L90F_%=                            # branch out if it is equal                \n\
            L17F_%=:                                           # LowerX calculation                       \n\
                    sub     %[Y1], %[Y1], %[Y0]                # dY10=Y_array[indexY+1] - Y_array[indexY] \n\
                    subf    %[Y0], %[Y0], %[Y]                 # find dY = Yin - Y_array[indexY]          \n\
                    slwi    %[Y0], %[Y0], 16                   # scale dY by 65536                        \n\
                    divwu   %[Y0], %[Y0], %[Y1]                # RatioY = dY / dY10                       \n\
                    addi    %[Y1], %[Y0], 1                    # Round off factor calculation for RatioY  \n\
                    lbzux   %[Result], %[Val_array], %[A]      # LowerY = Val_array[BaseIndex]            \n\
                    lbz     %[A], 1(%[Val_array])              # UpperY = Val_array[BaseIndex+1]          \n\
                    subf.   %[A], %[Result], %[A]              # UpperY - LowerY                          \n\
                    beq     cr0, L18F_%=                       # if equal LowerX = LowerY                 \n\
                    iselgt  %[X_array], %[Y1], %[Y0]           # choose Round off factor for rising curve \n\
                    mullw   %[X_array], %[X_array], %[A]       # (UpperY - LowerY) * RatioY               \n\
                    srwi    %[X_array], %[X_array], 16         # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X_array]   # LowerX=LowerY + (UpperY-LowerY) * RatioY \n\
            L18F_%=:                                                                                      \n\
                    cmpwi   cr0, %[t], 0                       # check if flag is reset                   \n\
                    beq     cr0, L99F_%=                       # exit if yes since RatioX will be zero    \n\
                    lbzux   %[Nx], %[Val_array], %[Ny]         # LowerY = Val_array[BaseIndex + Ny]       \n\
                    lbz     %[Ny], 1(%[Val_array])             # UpperY = Val_array[BaseIndex + Ny + 1]   \n\
                    subf.   %[Ny], %[Nx], %[Ny]                # UpperY - LowerY                          \n\
                    beq     cr0, L19F_%=                       # if equal UpperX = LowerY                 \n\
                    iselgt  %[X_array], %[Y1], %[Y0]           # choose Round off factor for rising curve \n\
                    mullw   %[X_array], %[X_array], %[Ny]      # (UpperY - LowerY) * RatioY               \n\
                    srwi    %[X_array], %[X_array], 16         # unscale by 65536                         \n\
                    add     %[Nx], %[Nx], %[X_array]           # UpperX=LowerY + (UpperY-LowerY) * RatioY \n\
            L19F_%=:                                                                                      \n\
                    rlwinm  %[Nx], %[Nx], 0, 24, 31            # extract only uint8 interpolation value   \n\
                    rlwinm  %[Result], %[Result], 0, 24, 31    # extract only uint8 interpolation value   \n\
                    subf.   %[A], %[Result], %[Nx]             # UpperX - LowerX                          \n\
                    beq     cr0, L99F_%=                       # if zero then Result = LowerX             \n\
                    b       L95F_%=                            # else find LowerX+(UpperX-LowerX)*RatioX  \n\
            L90F_%=:                                           # calculate Result                         \n\
                    lbzux   %[Result], %[Val_array], %[A]      # Result = Val_array[BaseIndex]            \n\
                    cmpwi   cr0, %[t], 0                       # check if flag is zero                    \n\
                    beq     cr0, L99F_%=                       # if yes then exit                         \n\
                                                    # else RatioY=0 && Y_array[0] <= Yin <= Y_array[Ny-1] \n\
                    lbzx    %[A], %[Val_array], %[Ny]          # Z1=Val_array[BaseIndex+Ny]               \n\
                    subf.   %[A], %[Result], %[A]              # dX = Z1 - Result                         \n\
                    beq     cr0, L99F_%=                       # exit if dX=0                             \n\
            L95F_%=:slwi    %[X], %[t], 16                     # scale dX by 65536                        \n\
                    divwu   %[X], %[X], %[X1]                  # RatioX = dX / dX10                       \n\
                    addi    %[Y], %[X], 1                      # Round off factor calculation for RatioX  \n\
                    iselgt  %[X], %[Y], %[X]                   # choose Round off factor for rising curve \n\
                    mullw   %[X], %[X], %[A]                   # (UpperX - LowerX) * RatioX               \n\
                    srwi    %[X], %[X], 16                     # unscale by 65536                         \n\
                    add     %[Result], %[Result], %[X]         # Result=UpperX + (UpperX-LowerX) * RatioX \n\
            L99F_%=:                                                                                      \n\
                     ": [X0] "=b" (X0_u32), [X1] "=b" (X1_u32),
                        [Y0] "=b" (Y0_u32), [Y1] "=b" (Y1_u32), [t] "=b" (temp_u32), 
                        [A] "=b" (Address_u32), [Result] "=b" (Result_u32),
                        [X_array] "+b" (X_array), [Y_array] "+b" (Y_array), [Val_array] "+b" (Val_array), 
                        [X] "+b" (X_u32), [Y] "+b" (Y_u32), [Nx] "+b" (Nx_u32), [Ny] "+b" (Ny_u32)
                      : 
                      : "cc", "memory" );

    /* MISRA RULE 9.1 VIOLATION: Variable Result_u32 is set in assembler code. */
    /* MR12 RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    return (uint8)Result_u32;
}


/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE sint16 rba_IfxMPCCommon_Prv_IntLkUpCur_s16_s16_Inl(sint16 Xin, sint16 N, const sint16* X_array, 
                                                                const sint16* Val_array)
{
    sint32  Result_s32;
    uint32  X1_u32;    
    uint32  X0_u32;
    sint32  N_s32 = (sint32) N;           /* to avoid corruption of values at the higher bits */
    sint32  X_s32 = (sint32) Xin;         /* to avoid corruption of values at the higher bits */

    asm volatile (" lha     %[X1], 0(%[X_array])               # load X_array[0]                          \n\
                    cmpw    cr0, %[X], %[X1]                   # check if Xin <= X_array[0]               \n\
                    lha     %[Result], 0(%[Val_array])         # if yes return Val_array[0]               \n\
                    ble     cr0, L4F_%=                        # and exit                                 \n\
                    subi    %[X0], %[N], 1                     # obtain the maximum array index, N-1      \n\
                    slwi    %[X0], %[X0], 1                    # obtain the double byte length            \n\
                    lhax    %[Result], %[X_array], %[X0]       # fetch biggest X_array, i.e. X_array[N-1] \n\
                    cmpw    cr0, %[X], %[Result]               # check if Xin >= X_array[N-1]             \n\
                    bge     cr0, L3F_%=                        # if yes then make a jump                  \n\
                    sub     %[Result], %[Result], %[X1]        # X_array[N-1] - X_array[0]                \n\
                    sub     %[X1], %[X], %[X1]                 # Xin - X_array[0]                         \n\
                    mullw   %[X1], %[X1], %[N]                 # (Xin - X_array[0] ) * N                  \n\
                    divwu   %[X0], %[X1], %[Result]            # calculate approx index and call it as n  \n\
                    slwi    %[X0], %[X0], 1                    # obtain the double byte length            \n\
                    lhaux   %[X1], %[X_array], %[X0]           # fetch X_array[n]                         \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n]               \n\
                    beq     L3F_%=                             # jump if equal                            \n\
                    bgt     L2FB_%=                            # jump if greater                          \n\
            L1B_%=:                                            # perform backward linear search           \n\
                    subi    %[X0], %[X0], 2                    # decrement the index, n                   \n\
                    lhau    %[Result], -2(%[X_array])          # fetch X_array[n-1]                       \n\
                    cmpw    cr0, %[X], %[Result]               # compare Xin and X_array[n-1]             \n\
                    blt     cr0, L1B_%=                        # loop through till it is lesser           \n\
                    b       L3F_%=                             # jump to obtain Val_array[n]              \n\
            L2FB_%=:                                           # perform forward linear search            \n\
                    lhau    %[Result], 2(%[X_array])           # fetch X_array[n+1]                       \n\
                    cmpw    cr0, %[X], %[Result]               # compare Xin and X_array[n+1]             \n\
                    blt     cr0, L3F_%=                        # jump to obtain Val_array[n]              \n\
                    addi    %[X0], %[X0], 2                    # increment the index, n                   \n\
                    bgt     cr0, L2FB_%=                       # loop through till it is greater          \n\
            L3F_%=:                                                                                       \n\
                    lhax    %[Result], %[Val_array], %[X0]     # obtain the output Val_array[n]           \n\
            L4F_%=:                                                                                       \n\
                     ": [X1] "=&b" (X1_u32), [Result] "=&b" (Result_s32), [X0] "=&b" (X0_u32),
                        [X_array] "+b" (X_array)
                      : [X] "b" (X_s32),[Val_array] "b" (Val_array), [N] "b" (N_s32)
                      : "cc", "memory" );

    /* MISRA RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    /* MR12 RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    return (sint16) Result_s32;
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE sint8 rba_IfxMPCCommon_Prv_IntLkUpCur_s16_s8_Inl(sint16 Xin, sint16 N, const sint16* X_array, 
                                                              const sint8* Val_array)
{
    sint32  Result_s32;
    uint32  X1_u32;    
    uint32  X0_u32;
    sint32  X_s32 = (sint32) Xin;   /* to avoid corruption of values at the higher bits */
    sint32  N_s32 = (sint32) N;     /* to avoid corruption of values at the higher bits */

    asm volatile (" lha     %[X1], 0(%[X_array])               # load X_array[0]                          \n\
                    cmpw    cr0, %[X], %[X1]                   # check if Xin <= X_array[0]               \n\
                    lbz     %[Result], 0(%[Val_array])         # if yes return Val_array[0]               \n\
                    ble     cr0, L4F_%=                        # and exit                                 \n\
                    subi    %[X0], %[N], 1                     # obtain the maximum array index, N-1      \n\
                    slwi    %[Result], %[X0], 1                # obtain the double byte length            \n\
                    lhax    %[Result], %[X_array], %[Result]   # fetch biggest X_array, i.e. X_array[N-1] \n\
                    cmpw    cr0, %[X], %[Result]               # check if Xin >= X_array[N-1]             \n\
                    bge     cr0, L3F_%=                        # if yes then make a jump                  \n\
                    sub     %[Result], %[Result], %[X1]        # X_array[N-1] - X_array[0]                \n\
                    sub     %[X1], %[X], %[X1]                 # Xin - X_array[0]                         \n\
                    mullw   %[X1], %[X1], %[N]                 # (Xin - X_array[0] ) * N                  \n\
                    divwu   %[X0], %[X1], %[Result]            # calculate approx index and call it as n  \n\
                    slwi    %[X1], %[X0], 1                    # obtain the double byte length            \n\
                    lhaux   %[Result], %[X_array], %[X1]       # fetch X_array[n]                         \n\
                    cmpw    cr0, %[X], %[Result]               # compare Xin and X_array[n]               \n\
                    beq     L3F_%=                             # jump if equal                            \n\
                    bgt     L2FB_%=                            # jump if greater                          \n\
            L1B_%=:                                            # perform backward linear search           \n\
                    subi    %[X0], %[X0], 1                    # decrement the index, n                   \n\
                    lhau    %[Result], -2(%[X_array])          # fetch X_array[n-1]                       \n\
                    cmpw    cr0, %[X], %[Result]               # compare Xin and X_array[n-1]             \n\
                    blt     cr0, L1B_%=                        # loop through till it is lesser           \n\
                    b       L3F_%=                             # jump to obtain Val_array[n]              \n\
            L2FB_%=:                                           # perform forward linear search            \n\
                    lhau    %[Result], 2(%[X_array])           # fetch X_array[n+1]                       \n\
                    cmpw    cr0, %[X], %[Result]               # compare Xin and X_array[n+1]             \n\
                    blt     cr0, L3F_%=                        # jump to obtain Val_array[n]              \n\
                    addi    %[X0], %[X0], 1                    # increment the index, n                   \n\
                    bgt     cr0, L2FB_%=                       # loop through till it is greater          \n\
            L3F_%=:                                                                                       \n\
                    lbzx    %[Result], %[Val_array], %[X0]     # obtain the output Val_array[n]           \n\
            L4F_%=:                                                                                       \n\
                     ": [X1] "=&b" (X1_u32), [Result] "=&b" (Result_s32), [X0] "=&b" (X0_u32),
                        [X_array] "+b" (X_array)
                      : [X] "b" (X_s32),[Val_array] "b" (Val_array), [N] "b" (N_s32)
                      : "cc", "memory" );

    /* MISRA RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    /* MR12 RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    return (sint8)Result_s32;
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE uint16 rba_IfxMPCCommon_Prv_IntLkUpCur_s16_u16_Inl(sint16 Xin, sint16 N, const sint16* X_array, 
                                                                const uint16* Val_array)
{
    uint32  Result_u32;
    uint32  X1_u32;    
    uint32  X0_u32; 
    sint32  N_s32 = (sint32) N;         /* to avoid corruption of values at the higher bits */
    sint32  X_s32 = (sint32) Xin;       /* to avoid corruption of values at the higher bits */

    asm volatile (" lha     %[X1], 0(%[X_array])                   # load X_array[0]                          \n\
                    cmpw    cr0, %[X], %[X1]                       # check if Xin <= X_array[0]               \n\
                    lhz     %[Result], 0(%[Val_array])             # if yes return Val_array[0]               \n\
                    ble     cr0, L4F_%=                            # and exit                                 \n\
                    subi    %[X0], %[N], 1                         # obtain the maximum array index, N-1      \n\
                    slwi    %[X0], %[X0], 1                        # obtain the double byte length            \n\
                    lhax    %[Result], %[X_array], %[X0]           # fetch biggest X_array, i.e. X_array[N-1] \n\
                    cmpw    cr0, %[X], %[Result]                   # check if Xin >= X_array[N-1]             \n\
                    bge     cr0, L3F_%=                            # if yes then make a jump                  \n\
                    sub     %[Result], %[Result], %[X1]            # X_array[N-1] - X_array[0]                \n\
                    sub     %[X1], %[X], %[X1]                     # Xin - X_array[0]                         \n\
                    mullw   %[X1], %[X1], %[N]                     # (Xin - X_array[0] ) * N                  \n\
                    divwu   %[X1], %[X1], %[Result]                # calculate approx index and call it as n  \n\
                    slwi    %[X0], %[X1], 1                        # obtain the double byte length            \n\
                    lhaux   %[X1], %[X_array], %[X0]               # fetch X_array[n]                         \n\
                    cmpw    cr0, %[X], %[X1]                       # compare Xin and X_array[n]               \n\
                    beq     L3F_%=                                 # jump if equal                            \n\
                    bgt     L2FB_%=                                # jump if greater                          \n\
            L1B_%=:                                                # perform backward linear search           \n\
                    subi    %[X0], %[X0], 2                        # decrement the index, n                   \n\
                    lhau    %[Result], -2(%[X_array])              # fetch X_array[n-1]                       \n\
                    cmpw    cr0, %[X], %[Result]                   # compare Xin and X_array[n-1]             \n\
                    blt     cr0, L1B_%=                            # loop through till it is lesser           \n\
                    b       L3F_%=                                 # jump to obtain Val_array[n]              \n\
            L2FB_%=:                                               # perform forward linear search            \n\
                    lhau    %[Result], 2(%[X_array])               # fetch X_array[n+1]                       \n\
                    cmpw    cr0, %[X], %[Result]                   # compare Xin and X_array[n+1]             \n\
                    blt     cr0, L3F_%=                            # jump to obtain Val_array[n]              \n\
                    addi    %[X0], %[X0], 2                        # increment the index, n                   \n\
                    bgt     cr0, L2FB_%=                           # loop through till it is greater          \n\
            L3F_%=:                                                                                           \n\
                    lhzx    %[Result], %[Val_array], %[X0]         # obtain the output Val_array[n]           \n\
            L4F_%=:                                                                                           \n\
                     ": [X1] "=&b" (X1_u32), [Result] "=&b" (Result_u32), [X0] "=&b" (X0_u32),
                        [X_array] "+b" (X_array)
                      : [X] "b" (X_s32),[Val_array] "b" (Val_array), [N] "b" (N_s32)
                      : "cc", "memory" );

    /* MISRA RULE 9.1 VIOLATION: Variable Result_u32 is set in assembler code. */
    /* MR12 RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    return (uint16) Result_u32;
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE uint8 rba_IfxMPCCommon_Prv_IntLkUpCur_s16_u8_Inl(sint16 Xin, sint16 N, const sint16* X_array, 
                                                              const uint8* Val_array)
{
    uint32  Result_u32;
    uint32  X1_u32;    
    uint32  X0_u32;
    sint32  X_s32 = (sint32) Xin;       /* to avoid corruption of values at the higher bits */
    sint32  N_s32 = (sint32) N;         /* to avoid corruption of values at the higher bits */

    asm volatile (" lha     %[X1], 0(%[X_array])               # load X_array[0]                          \n\
                    cmpw    cr0, %[X], %[X1]                   # check if Xin <= X_array[0]               \n\
                    lbz     %[Result], 0(%[Val_array])         # if yes return Val_array[0]               \n\
                    ble     cr0, L4F_%=                        # and exit                                 \n\
                    subi    %[X0], %[N], 1                     # obtain the maximum array index, N-1      \n\
                    slwi    %[Result], %[X0], 1                # obtain the double byte length            \n\
                    lhax    %[Result], %[X_array], %[Result]   # fetch biggest X_array, i.e. X_array[N-1] \n\
                    cmpw    cr0, %[X], %[Result]               # check if Xin >= X_array[N-1]             \n\
                    bge     cr0, L3F_%=                        # if yes then make a jump                  \n\
                    sub     %[Result], %[Result], %[X1]        # X_array[N-1] - X_array[0]                \n\
                    sub     %[X1], %[X], %[X1]                 # Xin - X_array[0]                         \n\
                    mullw   %[X1], %[X1], %[N]                 # (Xin - X_array[0] ) * N                  \n\
                    divwu   %[X0], %[X1], %[Result]            # calculate approx index and call it as n  \n\
                    slwi    %[X1], %[X0], 1                    # obtain the double byte length            \n\
                    lhaux   %[Result], %[X_array], %[X1]       # fetch X_array[n]                         \n\
                    cmpw    cr0, %[X], %[Result]               # compare Xin and X_array[n]               \n\
                    beq     L3F_%=                             # jump if equal                            \n\
                    bgt     L2FB_%=                            # jump if greater                          \n\
            L1B_%=:                                            # perform backward linear search           \n\
                    subi    %[X0], %[X0], 1                    # decrement the index, n                   \n\
                    lhau    %[Result], -2(%[X_array])          # fetch X_array[n-1]                       \n\
                    cmpw    cr0, %[X], %[Result]               # compare Xin and X_array[n-1]             \n\
                    blt     cr0, L1B_%=                        # loop through till it is lesser           \n\
                    b       L3F_%=                             # jump to obtain Val_array[n]              \n\
            L2FB_%=:                                           # perform forward linear search            \n\
                    lhau    %[Result], 2(%[X_array])           # fetch X_array[n+1]                       \n\
                    cmpw    cr0, %[X], %[Result]               # compare Xin and X_array[n+1]             \n\
                    blt     cr0, L3F_%=                        # jump to obtain Val_array[n]              \n\
                    addi    %[X0], %[X0], 1                    # increment the index, n                   \n\
                    bgt     cr0, L2FB_%=                       # loop through till it is greater          \n\
            L3F_%=:                                                                                       \n\
                    lbzx    %[Result], %[Val_array], %[X0]     # obtain the output Val_array[n]           \n\
            L4F_%=:                                                                                       \n\
                     ": [X1] "=&b" (X1_u32), [Result] "=&b" (Result_u32), [X0] "=&b" (X0_u32),
                        [X_array] "+b" (X_array)
                      : [X] "b" (X_s32),[Val_array] "b" (Val_array), [N] "b" (N_s32)
                      : "cc", "memory" );

    /* MISRA RULE 9.1 VIOLATION: Variable Result_u32 is set in assembler code. */
    /* MR12 RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    return (uint8) Result_u32;
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE sint16 rba_IfxMPCCommon_Prv_IntLkUpCur_s8_s16_Inl(sint8 Xin, sint8 N, const sint8* X_array, 
                                                               const sint16* Val_array)
{
    sint32  Result_s32;
    uint32  X1_u32 ;   
    
    sint32  X_s32 = (sint32) Xin;        /* to avoid corruption of values at the higher bits */
    sint32  N_s32 = (sint32) N;          /* to avoid corruption of values at the higher bits */

    asm volatile (" lbz     %[X1], 0(%[X_array])               # load X_array[0]                          \n\
                    extsb   %[X1], %[X1]                       # Sign extension                           \n\
                    cmpw    cr0, %[X], %[X1]                   # check if Xin <= X_array[0]               \n\
                    lha     %[Result], 0(%[Val_array])         # if yes return Val_array[0]               \n\
                    ble     cr0, L4F_%=                        # and exit                                 \n\
                    subi    %[N], %[N], 1                      # obtain the maximum array index, N-1      \n\
                    lbzx    %[Result], %[X_array], %[N]        # fetch biggest X_array, i.e. X_array[N-1] \n\
                    extsb   %[Result], %[Result]               # Sign extension                           \n\
                    cmpw    cr0, %[X], %[Result]               # check if Xin >= X_array[N-1]             \n\
                    bge     cr0, L3F_%=                        # if yes then make a jump                  \n\
                    sub     %[Result], %[Result], %[X1]        # X_array[N-1] - X_array[0]                \n\
                    sub     %[X1], %[X], %[X1]                 # Xin - X_array[0]                         \n\
                    addi    %[N], %[N], 1                      # add 1 to N                               \n\
                    mullw   %[X1], %[X1], %[N]                 # (Xin - X_array[0] ) * N                  \n\
                    divwu   %[N], %[X1], %[Result]             # calculate approx index and call it as n  \n\
                    lbzux   %[Result], %[X_array], %[N]        # fetch X_array[n]                         \n\
                    extsb   %[Result], %[Result]               # Sign extension                           \n\
                    cmpw    cr0, %[X], %[Result]               # compare Xin and X_array[n]               \n\
                    beq     L3F_%=                             # jump if equal                            \n\
                    bgt     L2FB_%=                            # jump if greater                          \n\
            L1B_%=:                                            # perform backward linear search           \n\
                    subi    %[N], %[N], 1                      # decrement the index, n                   \n\
                    lbzu    %[Result], -1(%[X_array])          # fetch X_array[n-1]                       \n\
                    extsb   %[Result], %[Result]               # Sign extension                           \n\
                    cmpw    cr0, %[X], %[Result]               # compare Xin and X_array[n-1]             \n\
                    blt     cr0, L1B_%=                        # loop through till it is lesser           \n\
                    b       L3F_%=                             # jump to obtain Val_array[n]              \n\
            L2FB_%=:                                           # perform forward linear search            \n\
                    lbzu    %[Result], 1(%[X_array])           # fetch X_array[n+1]                       \n\
                    extsb   %[Result], %[Result]               # Sign extension                           \n\
                    cmpw    cr0, %[X], %[Result]               # compare Xin and X_array[n+1]             \n\
                    blt     cr0, L3F_%=                        # jump to obtain Val_array[n]              \n\
                    addi    %[N], %[N], 1                      # increment the index, n                   \n\
                    bgt     cr0, L2FB_%=                       # loop through till it is greater          \n\
            L3F_%=:                                                                                       \n\
                    slwi    %[N], %[N], 1                      # obtain the double byte length            \n\
                    lhax    %[Result], %[Val_array], %[N]      # obtain the output Val_array[n]           \n\
            L4F_%=:                                                                                       \n\
                     ": [X1] "=&b" (X1_u32), [Result] "=&b" (Result_s32), [N] "+b" (N_s32),
                        [X_array] "+b" (X_array)
                      : [X] "b" (X_s32),[Val_array] "b" (Val_array)
                      : "cc", "memory" );

    /* MISRA RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    /* MR12 RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    return (sint16) Result_s32;
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE sint8 rba_IfxMPCCommon_Prv_IntLkUpCur_s8_s8_Inl(sint8 Xin, sint8 N, const sint8* X_array, 
                                                             const sint8* Val_array)
{
    sint32  Result_s32;
    uint32  X1_u32;  
    
    sint32  X_s32 = (sint32) Xin;           /* to avoid corruption of values at the higher bits */
    sint32  N_s32 = (sint32) N;             /* to avoid corruption of values at the higher bits */
    
    asm volatile (" lbz     %[X1], 0(%[X_array])               # load X_array[0]                          \n\
                    extsb   %[X1], %[X1]                       # Sign extension                           \n\
                    cmpw    cr0, %[X], %[X1]                   # check if Xin <= X_array[0]               \n\
                    lbz     %[Result], 0(%[Val_array])         # if yes return Val_array[0]               \n\
                    ble     cr0, L4F_%=                        # and exit                                 \n\
                    subi    %[N], %[N], 1                      # obtain the maximum array index, N-1      \n\
                    lbzx    %[Result], %[X_array], %[N]        # fetch biggest X_array, i.e. X_array[N-1] \n\
                    extsb   %[Result], %[Result]               # Sign extension                           \n\
                    cmpw    cr0, %[X], %[Result]               # check if Xin >= X_array[N-1]             \n\
                    bge     cr0, L3F_%=                        # if yes then make a jump                  \n\
                    sub     %[Result], %[Result], %[X1]        # X_array[N-1] - X_array[0]                \n\
                    sub     %[X1], %[X], %[X1]                 # Xin - X_array[0]                         \n\
                    addi    %[N], %[N], 1                      # add 1 to N                               \n\
                    mullw   %[X1], %[X1], %[N]                 # (Xin - X_array[0] ) * N                  \n\
                    divwu   %[N], %[X1], %[Result]             # calculate approx index and call it as n  \n\
                    lbzux   %[Result], %[X_array], %[N]        # fetch X_array[n]                         \n\
                    extsb   %[Result], %[Result]               # Sign extension                           \n\
                    cmpw    cr0, %[X], %[Result]               # compare Xin and X_array[n]               \n\
                    beq     L3F_%=                             # jump if equal                            \n\
                    bgt     L2FB_%=                            # jump if greater                          \n\
            L1B_%=:                                            # perform backward linear search           \n\
                    subi    %[N], %[N], 1                      # decrement the index, n                   \n\
                    lbzu    %[Result], -1(%[X_array])          # fetch X_array[n-1]                       \n\
                    extsb   %[Result], %[Result]               # Sign extension                           \n\
                    cmpw    cr0, %[X], %[Result]               # compare Xin and X_array[n-1]             \n\
                    blt     cr0, L1B_%=                        # loop through till it is lesser           \n\
                    b       L3F_%=                             # jump to obtain Val_array[n]              \n\
            L2FB_%=:                                           # perform forward linear search            \n\
                    lbzu    %[Result], 1(%[X_array])           # fetch X_array[n+1]                       \n\
                    extsb   %[Result], %[Result]               # Sign extension                           \n\
                    cmpw    cr0, %[X], %[Result]               # compare Xin and X_array[n+1]             \n\
                    blt     cr0, L3F_%=                        # jump to obtain Val_array[n]              \n\
                    addi    %[N], %[N], 1                      # increment the index, n                   \n\
                    bgt     cr0, L2FB_%=                       # loop through till it is greater          \n\
            L3F_%=:                                                                                       \n\
                    lbzx    %[Result], %[Val_array], %[N]      # obtain the output Val_array[n]           \n\
            L4F_%=:                                                                                       \n\
                     ": [X1] "=&b" (X1_u32), [Result] "=&b" (Result_s32), [N] "+b" (N_s32), 
                        [X_array] "+b" (X_array)
                      : [X] "b" (X_s32),[Val_array] "b" (Val_array)
                      : "cc", "memory" );

    /* MISRA RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    /* MR12 RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    return (sint8) Result_s32;
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE uint16 rba_IfxMPCCommon_Prv_IntLkUpCur_s8_u16_Inl(sint8 Xin, sint8 N, const sint8* X_array, 
                                                               const uint16* Val_array)
{
    uint32  Result_u32;
    uint32  X1_u32;    
    
    sint32  X_s32 = (sint32) Xin;       /* to avoid corruption of values at the higher bits */
    sint32  N_s32 = (sint32) N;         /* to avoid corruption of values at the higher bits */

    asm volatile (" lbz     %[X1], 0(%[X_array])               # load X_array[0]                          \n\
                    extsb   %[X1], %[X1]                       # Sign extension                           \n\
                    cmpw    cr0, %[X], %[X1]                   # check if Xin <= X_array[0]               \n\
                    lhz     %[Result], 0(%[Val_array])         # if yes return Val_array[0]               \n\
                    ble     cr0, L4F_%=                        # and exit                                 \n\
                    subi    %[N], %[N], 1                      # obtain the maximum array index, N-1      \n\
                    lbzx    %[Result], %[X_array], %[N]        # fetch biggest X_array, i.e. X_array[N-1] \n\
                    extsb   %[Result], %[Result]               # Sign extension                           \n\
                    cmpw    cr0, %[X], %[Result]               # check if Xin >= X_array[N-1]             \n\
                    bge     cr0, L3F_%=                        # if yes then make a jump                  \n\
                    sub     %[Result], %[Result], %[X1]        # X_array[N-1] - X_array[0]                \n\
                    sub     %[X1], %[X], %[X1]                 # Xin - X_array[0]                         \n\
                    addi    %[N], %[N], 1                      # add 1 to N                               \n\
                    mullw   %[X1], %[X1], %[N]                 # (Xin - X_array[0] ) * N                  \n\
                    divwu   %[N], %[X1], %[Result]             # calculate approx index and call it as n  \n\
                    lbzux   %[Result], %[X_array], %[N]        # fetch X_array[n]                         \n\
                    extsb   %[Result], %[Result]               # Sign extension                           \n\
                    cmpw    cr0, %[X], %[Result]               # compare Xin and X_array[n]               \n\
                    beq     L3F_%=                             # jump if equal                            \n\
                    bgt     L2FB_%=                            # jump if greater                          \n\
            L1B_%=:                                            # perform backward linear search           \n\
                    subi    %[N], %[N], 1                      # decrement the index, n                   \n\
                    lbzu    %[Result], -1(%[X_array])          # fetch X_array[n-1]                       \n\
                    extsb   %[Result], %[Result]               # Sign extension                           \n\
                    cmpw    cr0, %[X], %[Result]               # compare Xin and X_array[n-1]             \n\
                    blt     cr0, L1B_%=                        # loop through till it is lesser           \n\
                    b       L3F_%=                             # jump to obtain Val_array[n]              \n\
            L2FB_%=:                                           # perform forward linear search            \n\
                    lbzu    %[Result], 1(%[X_array])           # fetch X_array[n+1]                       \n\
                    extsb   %[Result], %[Result]               # Sign extension                           \n\
                    cmpw    cr0, %[X], %[Result]               # compare Xin and X_array[n+1]             \n\
                    blt     cr0, L3F_%=                        # jump to obtain Val_array[n]              \n\
                    addi    %[N], %[N], 1                      # increment the index, n                   \n\
                    bgt     cr0, L2FB_%=                       # loop through till it is greater          \n\
            L3F_%=:                                                                                       \n\
                    slwi    %[N], %[N], 1                      # obtain the double byte length            \n\
                    lhzx    %[Result], %[Val_array], %[N]      # obtain the output Val_array[n]           \n\
            L4F_%=:                                                                                       \n\
                     ": [X1] "=&b" (X1_u32), [Result] "=&b" (Result_u32), [N] "+b" (N_s32),
                        [X_array] "+b" (X_array)
                      : [X] "b" (X_s32),[Val_array] "b" (Val_array)
                      : "cc", "memory" );

    /* MISRA RULE 9.1 VIOLATION: Variable Result_u32 is set in assembler code. */
    /* MR12 RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    return (uint16) Result_u32;
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE uint8 rba_IfxMPCCommon_Prv_IntLkUpCur_s8_u8_Inl(sint8 Xin, sint8 N, const sint8* X_array, 
                                                             const uint8* Val_array)
{
    uint32  Result_u32;
    uint32  X1_u32;    
    
    sint32  X_s32 = (sint32) Xin;        /* to avoid corruption of values at the higher bits */
    sint32  N_s32 = (sint32) N;          /* to avoid corruption of values at the higher bits */

    asm volatile (" lbz     %[X1], 0(%[X_array])               # load X_array[0]                          \n\
                    extsb   %[X1], %[X1]                       # Sign extension                           \n\
                    cmpw    cr0, %[X], %[X1]                   # check if Xin <= X_array[0]               \n\
                    lbz     %[Result], 0(%[Val_array])         # if yes return Val_array[0]               \n\
                    ble     cr0, L4F_%=                        # and exit                                 \n\
                    subi    %[N], %[N], 1                      # obtain the maximum array index, N-1      \n\
                    lbzx    %[Result], %[X_array], %[N]        # fetch biggest X_array, i.e. X_array[N-1] \n\
                    extsb   %[Result], %[Result]               # Sign extension                           \n\
                    cmpw    cr0, %[X], %[Result]               # check if Xin >= X_array[N-1]             \n\
                    bge     cr0, L3F_%=                        # if yes then make a jump                  \n\
                    sub     %[Result], %[Result], %[X1]        # X_array[N-1] - X_array[0]                \n\
                    sub     %[X1], %[X], %[X1]                 # Xin - X_array[0]                         \n\
                    addi    %[N], %[N], 1                      # add 1 to N                               \n\
                    mullw   %[X1], %[X1], %[N]                 # (Xin - X_array[0] ) * N                  \n\
                    divwu   %[N], %[X1], %[Result]             # calculate approx index and call it as n  \n\
                    lbzux   %[Result], %[X_array], %[N]        # fetch X_array[n]                         \n\
                    extsb   %[Result], %[Result]               # Sign extension                           \n\
                    cmpw    cr0, %[X], %[Result]               # compare Xin and X_array[n]               \n\
                    beq     L3F_%=                             # jump if equal                            \n\
                    bgt     L2FB_%=                            # jump if greater                          \n\
            L1B_%=:                                            # perform backward linear search           \n\
                    subi    %[N], %[N], 1                      # decrement the index, n                   \n\
                    lbzu    %[Result], -1(%[X_array])          # fetch X_array[n-1]                       \n\
                    extsb   %[Result], %[Result]               # Sign extension                           \n\
                    cmpw    cr0, %[X], %[Result]               # compare Xin and X_array[n-1]             \n\
                    blt     cr0, L1B_%=                        # loop through till it is lesser           \n\
                    b       L3F_%=                             # jump to obtain Val_array[n]              \n\
            L2FB_%=:                                           # perform forward linear search            \n\
                    lbzu    %[Result], 1(%[X_array])           # fetch X_array[n+1]                       \n\
                    extsb   %[Result], %[Result]               # Sign extension                           \n\
                    cmpw    cr0, %[X], %[Result]               # compare Xin and X_array[n+1]             \n\
                    blt     cr0, L3F_%=                        # jump to obtain Val_array[n]              \n\
                    addi    %[N], %[N], 1                      # increment the index, n                   \n\
                    bgt     cr0, L2FB_%=                       # loop through till it is greater          \n\
            L3F_%=:                                                                                       \n\
                    lbzx    %[Result], %[Val_array], %[N]      # obtain the output Val_array[n]           \n\
            L4F_%=:                                                                                       \n\
                     ": [X1] "=&b" (X1_u32), [Result] "=&b" (Result_u32), [N] "+b" (N_s32),
                        [X_array] "+b" (X_array)
                      : [X] "b" (X_s32),[Val_array] "b" (Val_array)
                      : "cc", "memory" );

    /* MISRA RULE 9.1 VIOLATION: Variable Result_u32 is set in assembler code. */
    /* MR12 RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    return (uint8) Result_u32;
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE sint16 rba_IfxMPCCommon_Prv_IntLkUpCur_u16_s16_Inl(uint16 Xin, uint16 N, const uint16* X_array, 
                                                                const sint16* Val_array)
{
    sint32  Result_s32;  
    uint32  X1_u32;      
    uint32  Address_u32; 
        
    uint32  X_u32 = (uint32)Xin;
    uint32  N_u32 = (uint32)N;

    asm volatile (" lhz     %[X1], 0(%[X_array])               # load X_array[0]                          \n\
                    cmpw    cr0, %[X], %[X1]                   # check if Xin <= X_array[0]               \n\
                    lha     %[Result], 0(%[Val_array])         # if yes return Val_array[0]               \n\
                    ble     cr0, L4F_%=                        # and exit                                 \n\
                    subi    %[A], %[N], 1                      # obtain the maximum array index, N-1      \n\
                    slwi    %[A], %[A], 1                      # obtain the double byte length            \n\
                    lhzx    %[Result], %[X_array], %[A]        # fetch biggest X_array, i.e. X_array[N-1] \n\
                    cmpw    cr0, %[X], %[Result]               # check if Xin >= X_array[N-1]             \n\
                    bge     cr0, L3F_%=                        # if yes then fetch Val_array[n]           \n\
                    sub     %[Result], %[Result], %[X1]        # X_array[N-1] - X_array[0]                \n\
                    sub     %[X1], %[X], %[X1]                 # Xin - X_array[0]                         \n\
                    mullw   %[X1], %[X1], %[N]                 # (Xin - X_array[0] ) * N                  \n\
                    divwu   %[A], %[X1], %[Result]             # calculate approx index and call it as n  \n\
                    slwi    %[A], %[A], 1                      # obtain the double byte length            \n\
                    lhzux   %[X1], %[X_array], %[A]            # fetch X_array[n]                         \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n]               \n\
                    beq     L3F_%=                             # jump if equal                            \n\
                    bgt     L2FB_%=                            # jump if greater                          \n\
            L1B_%=:                                            # perform backward linear search           \n\
                    subi    %[A], %[A], 2                      # decrement the index, n                   \n\
                    lhzu    %[Result], -2(%[X_array])          # fetch X_array[n-1]                       \n\
                    cmpw    cr0, %[X], %[Result]               # compare Xin and X_array[n-1]             \n\
                    blt     cr0, L1B_%=                        # loop through till it is lesser           \n\
                    b       L3F_%=                             # jump to obtain Val_array[n]              \n\
            L2FB_%=:                                           # perform forward linear search            \n\
                    lhzu    %[Result], 2(%[X_array])           # fetch X_array[n+1]                       \n\
                    cmpw    cr0, %[X], %[Result]               # compare Xin and X_array[n+1]             \n\
                    blt     cr0, L3F_%=                        # jump to obtain Val_array[n]              \n\
                    addi    %[A], %[A], 2                      # increment the index, n                   \n\
                    bgt     cr0, L2FB_%=                       # loop through till it is greater          \n\
            L3F_%=:                                                                                       \n\
                    lhax    %[Result], %[Val_array], %[A]      # obtain the output Val_array[n]           \n\
            L4F_%=:                                                                                       \n\
                     ": [Result] "=&b" (Result_s32), [X1] "=&b" (X1_u32), [A] "=&b" (Address_u32), 
                        [X_array] "+b" (X_array)
                      : [X] "b" (X_u32), [Val_array] "b" (Val_array), [N] "b" (N_u32)
                      : "cc", "memory" );

    /* MISRA RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    /* MR12 RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    return (sint16)Result_s32;
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE sint8 rba_IfxMPCCommon_Prv_IntLkUpCur_u16_s8_Inl(uint16 Xin, uint16 N, const uint16* X_array, 
                                                              const sint8* Val_array)
{
    sint32  Result_s32;         
    uint32  X1_u32;             
    uint32  Address_u32;        
    
    uint32  X_u32 = (uint32)Xin;
    uint32  N_u32 = (uint32)N;

    asm volatile (" lhz     %[X1], 0(%[X_array])               # load X_array[0]                          \n\
                    cmpw    cr0, %[X], %[X1]                   # check if Xin <= X_array[0]               \n\
                    lbz     %[Result], 0(%[Val_array])         # if yes return Val_array[0]               \n\
                    ble     cr0, L4F_%=                        # and exit                                 \n\
                    subi    %[A], %[N], 1                      # obtain the maximum array index, N-1      \n\
                    slwi    %[Result], %[A], 1                 # obtain the double byte length            \n\
                    lhzx    %[Result], %[X_array], %[Result]   # fetch biggest X_array, i.e. X_array[N-1] \n\
                    cmpw    cr0, %[X], %[Result]               # check if Xin >= X_array[N-1]             \n\
                    bge     cr0, L3F_%=                        # if yes then make a jump                  \n\
                    sub     %[Result], %[Result], %[X1]        # X_array[N-1] - X_array[0]                \n\
                    sub     %[X1], %[X], %[X1]                 # Xin - X_array[0]                         \n\
                    mullw   %[X1], %[X1], %[N]                 # (Xin - X_array[0] ) * N                  \n\
                    divwu   %[A], %[X1], %[Result]             # calculate approx index and call it as n  \n\
                    slwi    %[X1], %[A], 1                     # obtain the double byte length            \n\
                    lhzux   %[Result], %[X_array], %[X1]       # fetch X_array[n]                         \n\
                    cmpw    cr0, %[X], %[Result]               # compare Xin and X_array[n]               \n\
                    beq     L3F_%=                             # jump if equal                            \n\
                    bgt     L2FB_%=                            # jump if greater                          \n\
            L1B_%=:                                            # perform backward linear search           \n\
                    subi    %[A], %[A], 1                      # decrement the index, n                   \n\
                    lhzu    %[Result], -2(%[X_array])          # fetch X_array[n-1]                       \n\
                    cmpw    cr0, %[X], %[Result]               # compare Xin and X_array[n-1]             \n\
                    blt     cr0, L1B_%=                        # loop through till it is lesser           \n\
                    b       L3F_%=                             # jump to obtain Val_array[n]              \n\
            L2FB_%=:                                           # perform forward linear search            \n\
                    lhzu    %[Result], 2(%[X_array])           # fetch X_array[n+1]                       \n\
                    cmpw    cr0, %[X], %[Result]               # compare Xin and X_array[n+1]             \n\
                    blt     cr0, L3F_%=                        # jump to obtain Val_array[n]              \n\
                    addi    %[A], %[A], 1                      # increment the index, n                   \n\
                    bgt     cr0, L2FB_%=                       # loop through till it is greater          \n\
            L3F_%=:                                                                                       \n\
                    lbzx    %[Result], %[Val_array], %[A]      # obtain the output Val_array[n]           \n\
            L4F_%=:                                                                                       \n\
                     ": [Result] "=&b" (Result_s32), [X1] "=&b" (X1_u32), [A] "=&b" (Address_u32),
                        [X_array] "+b" (X_array)
                      : [X] "b" (X_u32), [Val_array] "b" (Val_array), [N] "b" (N_u32)
                      : "cc", "memory" );

    /* MISRA RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    /* MR12 RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    return (sint8)Result_s32;
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE uint16 rba_IfxMPCCommon_Prv_IntLkUpCur_u16_u16_Inl(uint16 Xin, uint16 N, const uint16* X_array, 
                                                                const uint16* Val_array)
{
    uint32  Result_u32;         
    uint32  X1_u32;             
    uint32  Address_u32;        
    
    uint32  X_u32 = (uint32)Xin;
    uint32  N_u32 = (uint32)N;

    asm volatile (" lhz     %[X1], 0(%[X_array])               # load X_array[0]                          \n\
                    cmpw    cr0, %[X], %[X1]                   # check if Xin <= X_array[0]               \n\
                    lhz     %[Result], 0(%[Val_array])         # if yes return Val_array[0]               \n\
                    ble     cr0, L4F_%=                        # and exit                                 \n\
                    subi    %[A], %[N], 1                      # obtain the maximum array index, N-1      \n\
                    slwi    %[A], %[A], 1                      # obtain the double byte length            \n\
                    lhzx    %[Result], %[X_array], %[A]        # fetch biggest X_array, i.e. X_array[N-1] \n\
                    cmpw    cr0, %[X], %[Result]               # check if Xin >= X_array[N-1]             \n\
                    bge     cr0, L3F_%=                        # if yes then make a jump                  \n\
                    sub     %[Result], %[Result], %[X1]        # X_array[N-1] - X_array[0]                \n\
                    sub     %[X1], %[X], %[X1]                 # Xin - X_array[0]                         \n\
                    mullw   %[X1], %[X1], %[N]                 # (Xin - X_array[0] ) * N                  \n\
                    divwu   %[A], %[X1], %[Result]             # calculate approx index and call it as n  \n\
                    slwi    %[A], %[A], 1                      # obtain the double byte length            \n\
                    lhzux   %[X1], %[X_array], %[A]            # fetch X_array[n]                         \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[n]               \n\
                    beq     L3F_%=                             # jump if equal                            \n\
                    bgt     L2FB_%=                            # jump if greater                          \n\
            L1B_%=:                                            # perform backward linear search           \n\
                    subi    %[A], %[A], 2                      # decrement the index, n                   \n\
                    lhzu    %[Result], -2(%[X_array])          # fetch X_array[n-1]                       \n\
                    cmpw    cr0, %[X], %[Result]               # compare Xin and X_array[n-1]             \n\
                    blt     cr0, L1B_%=                        # loop through till it is lesser           \n\
                    b       L3F_%=                             # jump to obtain Val_array[n]              \n\
            L2FB_%=:                                           # perform forward linear search            \n\
                    lhzu    %[Result], 2(%[X_array])           # fetch X_array[n+1]                       \n\
                    cmpw    cr0, %[X], %[Result]               # compare Xin and X_array[n+1]             \n\
                    blt     cr0, L3F_%=                        # jump to obtain Val_array[n]              \n\
                    addi    %[A], %[A], 2                      # increment the index, n                   \n\
                    bgt     cr0, L2FB_%=                       # loop through till it is greater          \n\
            L3F_%=:                                                                                       \n\
                    lhzx    %[Result], %[Val_array], %[A]      # obtain the output Val_array[n]           \n\
            L4F_%=:                                                                                       \n\
                     ": [Result] "=&b" (Result_u32), [X1] "=&b" (X1_u32), [A] "=&b" (Address_u32),
                        [X_array] "+b" (X_array)
                      : [X] "b" (X_u32), [Val_array] "b" (Val_array), [N] "b" (N_u32)
                      : "cc", "memory" );

    /* MISRA RULE 9.1 VIOLATION: Variable Result_u32 is set in assembler code. */
    /* MR12 RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    return (uint16)Result_u32;
}


/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE uint8 rba_IfxMPCCommon_Prv_IntLkUpCur_u16_u8_Inl(uint16 Xin, uint16 N, const uint16* X_array, 
                                                              const uint8* Val_array)
{
    uint32  Result_u32;         
    uint32  X1_u32;             
    uint32  Address_u32;        
    
    uint32  X_u32 = (uint32)Xin;
    uint32  N_u32 = (uint32)N;
    
    asm volatile (" lhz     %[X1], 0(%[X_array])               # load X_array[0]                          \n\
                    cmpw    cr0, %[X], %[X1]                   # check if Xin <= X_array[0]               \n\
                    lbz     %[Result], 0(%[Val_array])         # if yes return Val_array[0]               \n\
                    ble     cr0, L4F_%=                        # and exit                                 \n\
                    subi    %[A], %[N], 1                      # obtain the maximum array index, N-1      \n\
                    slwi    %[Result], %[A], 1                 # obtain the double byte length            \n\
                    lhzx    %[Result], %[X_array], %[Result]   # fetch biggest X_array, i.e. X_array[N-1] \n\
                    cmpw    cr0, %[X], %[Result]               # check if Xin >= X_array[N-1]             \n\
                    bge     cr0, L3F_%=                        # if yes then make a jump                  \n\
                    sub     %[Result], %[Result], %[X1]        # X_array[N-1] - X_array[0]                \n\
                    sub     %[X1], %[X], %[X1]                 # Xin - X_array[0]                         \n\
                    mullw   %[X1], %[X1], %[N]                 # (Xin - X_array[0] ) * N                  \n\
                    divwu   %[A], %[X1], %[Result]             # calculate approx index and call it as n  \n\
                    slwi    %[X1], %[A], 1                     # obtain the double byte length            \n\
                    lhzux   %[Result], %[X_array], %[X1]       # fetch X_array[n]                         \n\
                    cmpw    cr0, %[X], %[Result]               # compare Xin and X_array[n]               \n\
                    beq     L3F_%=                             # jump if equal                            \n\
                    bgt     L2FB_%=                            # jump if greater                          \n\
            L1B_%=:                                            # perform backward linear search           \n\
                    subi    %[A], %[A], 1                      # decrement the index, n                   \n\
                    lhzu    %[Result], -2(%[X_array])          # fetch X_array[n-1]                       \n\
                    cmpw    cr0, %[X], %[Result]               # compare Xin and X_array[n-1]             \n\
                    blt     cr0, L1B_%=                        # loop through till it is lesser           \n\
                    b       L3F_%=                             # jump to obtain Val_array[n]              \n\
            L2FB_%=:                                           # perform forward linear search            \n\
                    lhzu    %[Result], 2(%[X_array])           # fetch X_array[n+1]                       \n\
                    cmpw    cr0, %[X], %[Result]               # compare Xin and X_array[n+1]             \n\
                    blt     cr0, L3F_%=                        # jump to obtain Val_array[n]              \n\
                    addi    %[A], %[A], 1                      # increment the index, n                   \n\
                    bgt     cr0, L2FB_%=                       # loop through till it is greater          \n\
            L3F_%=:                                                                                       \n\
                    lbzx    %[Result], %[Val_array], %[A]      # obtain the output Val_array[n]           \n\
            L4F_%=:                                                                                       \n\
                     ": [Result] "=&b" (Result_u32), [X1] "=&b" (X1_u32), [A] "=&b" (Address_u32), 
                        [X_array] "+b" (X_array)
                      : [X] "b" (X_u32), [Val_array] "b" (Val_array), [N] "b" (N_u32)
                      : "cc", "memory" );

    /* MISRA RULE 9.1 VIOLATION: Variable Result_u32 is set in assembler code. */
    /* MR12 RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    return (uint8)Result_u32;
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE sint16 rba_IfxMPCCommon_Prv_IntLkUpCur_u8_s16_Inl(uint8 Xin, uint8 N, const uint8* X_array,    
                                                               const sint16* Val_array)
{
    sint32  Result_s32;         
    uint32  X1_u32;             
    uint32  Address_u32;        
    uint32  X_u32 = (uint32)Xin;
    uint32  N_u32 = (uint32)N;

    asm volatile (" lbz     %[X1], 0(%[X_array])               # load X_array[0]                          \n\
                    cmpw    cr0, %[X], %[X1]                   # check if Xin <= X_array[0]               \n\
                    lha     %[Result], 0(%[Val_array])         # if yes return Val_array[0]               \n\
                    ble     cr0, L4F_%=                        # and exit                                 \n\
                    subi    %[A], %[N], 1                      # obtain the maximum array index, N-1      \n\
                    lbzx    %[Result], %[X_array], %[A]        # fetch biggest X_array, i.e. X_array[N-1] \n\
                    cmpw    cr0, %[X], %[Result]               # check if Xin >= X_array[N-1]             \n\
                    bge     cr0, L3F_%=                        # if yes then make a jump                  \n\
                    sub     %[Result], %[Result], %[X1]        # X_array[N-1] - X_array[0]                \n\
                    sub     %[X1], %[X], %[X1]                 # Xin - X_array[0]                         \n\
                    mullw   %[X1], %[X1], %[N]                 # (Xin - X_array[0] ) * N                  \n\
                    divwu   %[A], %[X1], %[Result]             # calculate approx index and call it as n  \n\
                    lbzux   %[Result], %[X_array], %[A]        # fetch X_array[n]                         \n\
                    cmpw    cr0, %[X], %[Result]               # compare Xin and X_array[n]               \n\
                    beq     L3F_%=                             # jump if equal                            \n\
                    bgt     L2FB_%=                            # jump if greater                          \n\
            L1B_%=:                                            # perform backward linear search           \n\
                    subi    %[A], %[A], 1                      # decrement the index, n                   \n\
                    lbzu    %[Result], -1(%[X_array])          # fetch X_array[n-1]                       \n\
                    cmpw    cr0, %[X], %[Result]               # compare Xin and X_array[n-1]             \n\
                    blt     cr0, L1B_%=                        # loop through till it is lesser           \n\
                    b       L3F_%=                             # jump to obtain Val_array[n]              \n\
            L2FB_%=:                                           # perform forward linear search            \n\
                    lbzu    %[Result], 1(%[X_array])           # fetch X_array[n+1]                       \n\
                    cmpw    cr0, %[X], %[Result]               # compare Xin and X_array[n+1]             \n\
                    blt     cr0, L3F_%=                        # jump to obtain Val_array[n]              \n\
                    addi    %[A], %[A], 1                      # increment the index, n                   \n\
                    bgt     cr0, L2FB_%=                       # loop through till it is greater          \n\
            L3F_%=:                                                                                       \n\
                    slwi    %[A], %[A], 1                      # obtain the double byte length            \n\
                    lhax    %[Result], %[Val_array], %[A]      # obtain the output Val_array[n]           \n\
            L4F_%=:                                                                                       \n\
                     ": [Result] "=&b" (Result_s32), [X1] "=&b" (X1_u32), [A] "=&b" (Address_u32),
                        [X_array] "+b" (X_array) 
                      : [X] "b" (X_u32), [Val_array] "b" (Val_array), [N] "b" (N_u32)
                      : "cc", "memory" );

    /* MISRA RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    /* MR12 RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    return (sint16)Result_s32;
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE sint8 rba_IfxMPCCommon_Prv_IntLkUpCur_u8_s8_Inl(uint8 Xin, uint8 N, const uint8* X_array, 
                                                             const sint8* Val_array)
{
    sint32  Result_s32;         
    uint32  X1_u32;             

    uint32  X_u32 = (uint32)Xin;
    uint32  N_u32 = (uint32)N;

    asm volatile (" lbz     %[X1], 0(%[X_array])               # load X_array[0]                          \n\
                    cmpw    cr0, %[X], %[X1]                   # check if Xin <= X_array[0]               \n\
                    lbz     %[Result], 0(%[Val_array])         # if yes return Val_array[0]               \n\
                    ble     cr0, L4F_%=                        # and exit                                 \n\
                    subi    %[N], %[N], 1                      # obtain the maximum array index, N-1      \n\
                    lbzx    %[Result], %[X_array], %[N]        # fetch biggest X_array, i.e. X_array[N-1] \n\
                    cmpw    cr0, %[X], %[Result]               # check if Xin >= X_array[N-1]             \n\
                    bge     cr0, L3F_%=                        # if yes then make a jump                  \n\
                    sub     %[Result], %[Result], %[X1]        # X_array[N-1] - X_array[0]                \n\
                    sub     %[X1], %[X], %[X1]                 # Xin - X_array[0]                         \n\
                    addi    %[N], %[N], 1                      # add 1 to N                               \n\
                    mullw   %[X1], %[X1], %[N]                 # (Xin - X_array[0] ) * N                  \n\
                    divwu   %[N], %[X1], %[Result]             # calculate approx index and call it as n  \n\
                    lbzux   %[Result], %[X_array], %[N]        # fetch X_array[n]                         \n\
                    cmpw    cr0, %[X], %[Result]               # compare Xin and X_array[n]               \n\
                    beq     L3F_%=                             # jump if equal                            \n\
                    bgt     L2FB_%=                            # jump if greater                          \n\
            L1B_%=:                                            # perform backward linear search           \n\
                    subi    %[N], %[N], 1                      # decrement the index, n                   \n\
                    lbzu    %[Result], -1(%[X_array])          # fetch X_array[n-1]                       \n\
                    cmpw    cr0, %[X], %[Result]               # compare Xin and X_array[n-1]             \n\
                    blt     cr0, L1B_%=                        # loop through till it is lesser           \n\
                    b       L3F_%=                             # jump to obtain Val_array[n]              \n\
            L2FB_%=:                                           # perform forward linear search            \n\
                    lbzu    %[Result], 1(%[X_array])           # fetch X_array[n+1]                       \n\
                    cmpw    cr0, %[X], %[Result]               # compare Xin and X_array[n+1]             \n\
                    blt     cr0, L3F_%=                        # jump to obtain Val_array[n]              \n\
                    addi    %[N], %[N], 1                      # increment the index, n                   \n\
                    bgt     cr0, L2FB_%=                       # loop through till it is greater          \n\
            L3F_%=:                                                                                       \n\
                    lbzx    %[Result], %[Val_array], %[N]      # obtain the output Val_array[n]           \n\
            L4F_%=:                                                                                       \n\
                     ":  [Result] "=&b" (Result_s32), [X1] "=&b" (X1_u32), [N] "+b" (N_u32), [X_array] "+b" (X_array)
                      : [X] "b" (X_u32), [Val_array] "b" (Val_array)
                      : "cc", "memory" );

    /* MISRA RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    /* MR12 RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    return (sint8)Result_s32;
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE uint16 rba_IfxMPCCommon_Prv_IntLkUpCur_u8_u16_Inl(uint8 Xin, uint8 N, const uint8* X_array, 
                                                               const uint16* Val_array)
{
    uint32  Result_u32;         
    uint32  X1_u32;             

    uint32  X_u32 = (uint32)Xin;
    uint32  N_u32 = (uint32)N;

    asm volatile (" lbz     %[X1], 0(%[X_array])               # load X_array[0]                          \n\
                    cmpw    cr0, %[X], %[X1]                   # check if Xin <= X_array[0]               \n\
                    lhz     %[Result], 0(%[Val_array])         # if yes return Val_array[0]               \n\
                    ble     cr0, L4F_%=                        # and exit                                 \n\
                    subi    %[N], %[N], 1                      # obtain the maximum array index, N-1      \n\
                    lbzx    %[Result], %[X_array], %[N]        # fetch biggest X_array, i.e. X_array[N-1] \n\
                    cmpw    cr0, %[X], %[Result]               # check if Xin >= X_array[N-1]             \n\
                    bge     cr0, L3F_%=                        # if yes then make a jump                  \n\
                    sub     %[Result], %[Result], %[X1]        # X_array[N-1] - X_array[0]                \n\
                    sub     %[X1], %[X], %[X1]                 # Xin - X_array[0]                         \n\
                    addi    %[N], %[N], 1                      # add 1 to N                               \n\
                    mullw   %[X1], %[X1], %[N]                 # (Xin - X_array[0] ) * N                  \n\
                    divwu   %[N], %[X1], %[Result]             # calculate approx index and call it as n  \n\
                    lbzux   %[Result], %[X_array], %[N]        # fetch X_array[n]                         \n\
                    cmpw    cr0, %[X], %[Result]               # compare Xin and X_array[n]               \n\
                    beq     L3F_%=                             # jump if equal                            \n\
                    bgt     L2FB_%=                            # jump if greater                          \n\
            L1B_%=:                                            # perform backward linear search           \n\
                    subi    %[N], %[N], 1                      # decrement the index, n                   \n\
                    lbzu    %[Result], -1(%[X_array])          # fetch X_array[n-1]                       \n\
                    cmpw    cr0, %[X], %[Result]               # compare Xin and X_array[n-1]             \n\
                    blt     cr0, L1B_%=                        # loop through till it is lesser           \n\
                    b       L3F_%=                             # jump to obtain Val_array[n]              \n\
            L2FB_%=:                                           # perform forward linear search            \n\
                    lbzu    %[Result], 1(%[X_array])           # fetch X_array[n+1]                       \n\
                    cmpw    cr0, %[X], %[Result]               # compare Xin and X_array[n+1]             \n\
                    blt     cr0, L3F_%=                        # jump to obtain Val_array[n]              \n\
                    addi    %[N], %[N], 1                      # increment the index, n                   \n\
                    bgt     cr0, L2FB_%=                       # loop through till it is greater          \n\
            L3F_%=:                                                                                       \n\
                    slwi    %[N], %[N], 1                      # obtain the double byte length            \n\
                    lhzx    %[Result], %[Val_array], %[N]      # obtain the output Val_array[n]           \n\
            L4F_%=:                                                                                       \n\
                     ": [Result] "=&b" (Result_u32), [X1] "=&b" (X1_u32), [N] "+b" (N_u32), [X_array] "+b" (X_array)
                      : [X] "b" (X_u32), [Val_array] "b" (Val_array)
                      : "cc", "memory" );

    /* MISRA RULE 9.1 VIOLATION: Variable Result_u32 is set in assembler code. */
    /* MR12 RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    return (uint16)Result_u32;
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE uint8 rba_IfxMPCCommon_Prv_IntLkUpCur_u8_u8_Inl(uint8 Xin, uint8 N, const uint8* X_array, 
                                                             const uint8* Val_array)
{
    uint32  Result_u32;         
    uint32  X1_u32;             

    uint32  X_u32 = (uint32)Xin;
    uint32  N_u32 = (uint32)N;

    asm volatile (" lbz     %[X1], 0(%[X_array])               # load X_array[0]                          \n\
                    cmpw    cr0, %[X], %[X1]                   # check if Xin <= X_array[0]               \n\
                    lbz     %[Result], 0(%[Val_array])         # if yes return Val_array[0]               \n\
                    ble     cr0, L4F_%=                        # and exit                                 \n\
                    subi    %[N], %[N], 1                      # obtain the maximum array index, N-1      \n\
                    lbzx    %[Result], %[X_array], %[N]        # fetch biggest X_array, i.e. X_array[N-1] \n\
                    cmpw    cr0, %[X], %[Result]               # check if Xin >= X_array[N-1]             \n\
                    bge     cr0, L3F_%=                        # if yes then make a jump                  \n\
                    sub     %[Result], %[Result], %[X1]        # X_array[N-1] - X_array[0]                \n\
                    sub     %[X1], %[X], %[X1]                 # Xin - X_array[0]                         \n\
                    addi    %[N], %[N], 1                      # add 1 to N                               \n\
                    mullw   %[X1], %[X1], %[N]                 # (Xin - X_array[0] ) * N                  \n\
                    divwu   %[N], %[X1], %[Result]             # calculate approx index and call it as n  \n\
                    lbzux   %[Result], %[X_array], %[N]        # fetch X_array[n]                         \n\
                    cmpw    cr0, %[X], %[Result]               # compare Xin and X_array[n]               \n\
                    beq     L3F_%=                             # jump if equal                            \n\
                    bgt     L2FB_%=                            # jump if greater                          \n\
            L1B_%=:                                            # perform backward linear search           \n\
                    subi    %[N], %[N], 1                      # decrement the index, n                   \n\
                    lbzu    %[Result], -1(%[X_array])          # fetch X_array[n-1]                       \n\
                    cmpw    cr0, %[X], %[Result]               # compare Xin and X_array[n-1]             \n\
                    blt     cr0, L1B_%=                        # loop through till it is lesser           \n\
                    b       L3F_%=                             # jump to obtain Val_array[n]              \n\
            L2FB_%=:                                           # perform forward linear search            \n\
                    lbzu    %[Result], 1(%[X_array])           # fetch X_array[n+1]                       \n\
                    cmpw    cr0, %[X], %[Result]               # compare Xin and X_array[n+1]             \n\
                    blt     cr0, L3F_%=                        # jump to obtain Val_array[n]              \n\
                    addi    %[N], %[N], 1                      # increment the index, n                   \n\
                    bgt     cr0, L2FB_%=                       # loop through till it is greater          \n\
            L3F_%=:                                                                                       \n\
                    lbzx    %[Result], %[Val_array], %[N]      # obtain the output Val_array[n]           \n\
            L4F_%=:                                                                                       \n\
                     ": [Result] "=&b" (Result_u32), [X1] "=&b" (X1_u32), [N] "+b" (N_u32), [X_array] "+b" (X_array)
                      : [X] "b" (X_u32), [Val_array] "b" (Val_array)
                      : "cc", "memory" );

    /* MISRA RULE 9.1 VIOLATION: Variable Result_u32 is set in assembler code. */
    /* MR12 RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    return (uint8)Result_u32;
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE sint16 rba_IfxMPCCommon_Prv_IntLkUpFixCur_s16_s16_Inl(sint16 Xin, sint16 N, const sint16* Val_array, 
                                                                   sint16 Offset, sint16 Shift)
{
    uint32  Num_u32    = (uint32) N;       /* for not interpreting as 32-bit signed    */
    sint32  Index_s32  = (sint32) Offset;
    sint32  Shift_s32  = (sint32) Shift;
    sint32  Xin_s32    = (sint32) Xin;
    
    asm volatile (" subf.   %[Index_s32], %[Index_s32], %[Xin_s32]   #  Xin - Offset                               \n\
                    srw     %[Index_s32], %[Index_s32], %[Shift_s32] #  Index >>= Shift                            \n\
                    li      %[Xin_s32], 0                            #  Initialize Index to Zero                   \n\
                    isellt  %[Index_s32], %[Xin_s32], %[Index_s32]   #  Index = 0 if Xin - Offset is Negative      \n\
                    addi    %[Num_u32],  %[Num_u32], -1              #  Xin - Offset                               \n\
                    cmpw    cr0, %[Index_s32], %[Num_u32]            #  check for boundary values                  \n\
                    iselgt  %[Index_s32], %[Num_u32], %[Index_s32]   #  Index-Num > 0: Index = Num ? Index = Index \n\
                    ": [Num_u32]"+b"(Num_u32), [Index_s32]"+b"(Index_s32), [Xin_s32] "+b" (Xin_s32)
                     : [Shift_s32] "b"(Shift_s32) : "cc" );
                     
    return (Val_array [Index_s32]);
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE uint16 rba_IfxMPCCommon_Prv_IntLkUpFixCur_u16_u16_Inl(uint16 Xin, uint16 N, const uint16* Val_array, 
                                                                   uint16 Offset, uint16 Shift)
{
    uint32  Num_u32    = (uint32) N;
    uint32  Index_u32  = (uint32) Offset;
    uint32  Shift_u32  = (uint32) Shift;
    uint32  Xin_u32    = (uint32) Xin;
    
    asm volatile (" subf.   %[Index_u32], %[Index_u32], %[Xin_u32]   #  Xin - Offset                               \n\
                    srw     %[Index_u32], %[Index_u32], %[Shift_u32] #  Index >> = Shift                           \n\
                    li      %[Xin_u32], 0                            #  Initialize Index to Zero                   \n\
                    isellt  %[Index_u32], %[Xin_u32], %[Index_u32]   #  Index = 0 if Xin - Offset is Negative      \n\
                    addi    %[Num_u32],  %[Num_u32], -1              #  Xin - Offset                               \n\
                    cmpw    cr0, %[Index_u32], %[Num_u32]            #  check for boundary values                  \n\
                    iselgt  %[Index_u32], %[Num_u32], %[Index_u32]   #  Index-Num > 0: Index = Num ? Index = Index \n\
                    ": [Num_u32]"+b"(Num_u32), [Index_u32]"+b"(Index_u32), [Xin_u32] "+b" (Xin_u32)
                     : [Shift_u32] "b"(Shift_u32) : "cc");
                     
    return (Val_array [Index_u32]);
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE sint16 rba_IfxMPCCommon_Prv_IntLkUpFixICur_s16_s16_Inl(sint16 Xin, sint16 N, const sint16* Val_array, 
                                                                    sint16 Offset, sint16 Interval)
{
    uint32  Num_u32       = (uint32) N;
    sint32  Index_s32     = (sint32) Offset;
    sint32  Interval_s32  = (sint32) Interval;
    sint32  Xin_s32       = (sint32) Xin;
    
    asm volatile (" subf    %[Index_s32], %[Index_s32], %[Xin_s32]      #  Xin - Offset                          \n\
                    divw.   %[Index_s32], %[Index_s32], %[Interval_s32] #  Index /= Interval                     \n\
                    li      %[Xin_s32], 0                               #  Initialize Index to Zero              \n\
                    isellt  %[Index_s32], %[Xin_s32], %[Index_s32]      #  Index = 0 if Xin - Offset is Negative \n\
                    addi    %[Num_u32],  %[Num_u32], -1                 #  Maximum array Index                   \n\
                    cmpw    cr0, %[Index_s32], %[Num_u32]               #  check for boundary values             \n\
                    iselgt  %[Index_s32], %[Num_u32], %[Index_s32]      #  Index-Num>0 : Index=Num?Index = Index \n\
                    ": [Num_u32] "+b"(Num_u32),[Index_s32] "+b"(Index_s32), [Xin_s32] "+b" (Xin_s32)
                     : [Interval_s32] "b"(Interval_s32) : "cc" );
                     
    return (Val_array [Index_s32]);
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE uint16 rba_IfxMPCCommon_Prv_IntLkUpFixICur_u16_u16_Inl(uint16 Xin, uint16 N, const uint16* Val_array, 
                                                                    uint16 Offset, uint16 Interval)
{
    uint32  Num_u32       = (uint32) N;       /* for not interpreting as 32-bit signed    */
    uint32  Index_u32     = (uint32) Offset;
    uint32  Interval_u32  = (uint32) Interval;
    uint32  Xin_u32       = (uint32) Xin;
    
    asm volatile (" subf    %[Index_u32], %[Index_u32], %[Xin_u32]      #  Xin - Offset                          \n\
                    divw.   %[Index_u32], %[Index_u32], %[Interval_u32] #  Index /= Interval                     \n\
                    li      %[Xin_u32], 0                               #  Initialize Index to Zero              \n\
                    isellt  %[Index_u32], %[Xin_u32], %[Index_u32]      #  Index = 0 if Xin - Offset is Negative \n\
                    addi    %[Num_u32],  %[Num_u32], -1                 #  Maximum array Index                   \n\
                    cmpw    cr0, %[Index_u32], %[Num_u32]               #  check for boundary values             \n\
                    iselgt  %[Index_u32], %[Num_u32], %[Index_u32]      #  Index-Num>0 : Index=Num?Index = Index \n\
                    ": [Num_u32] "+b"(Num_u32),[Index_u32] "+b"(Index_u32), [Xin_u32] "+b" (Xin_u32)
                     : [Interval_u32] "b"(Interval_u32) : "cc");
                     
    return (Val_array [Index_u32]);
}

/*********************************************************************************************************************/

LOCAL_INLINE sint16 rba_IfxMPCCommon_Prv_IpoCur_s16_Inl(const Ifx_DPResultU16_Type* const dpResult, 
                                                        const sint16* Val_array)
{
    uint32 Temp_u32;
    uint32 Ratio_u32;
    sint32 Result_s32;
    sint32 V1_s32;
    Ifx_DPResultU16_Type dpResultCopy;
    
    /* MR12 RULE 11.5 VIOLATION: Pointer to void to a pointer to object type is required. */
    Ifx_Prv_Copy32((void*)&dpResultCopy, (const void*)dpResult);
    Ratio_u32 = dpResultCopy.Ratio;
    Result_s32 = Val_array[dpResultCopy.Index];
    V1_s32 = Val_array[dpResultCopy.Index + 1];

    if (Ratio_u32 != 0uL) 
    {
        asm volatile("  addi    %[temp], %[Ratio], 1                # compute Round off factor for rising curve     \n\
                        subf.   %[V1], %[Result], %[V1]             # calculate y[n+1] - y[n]                       \n\
                        iselgt  %[temp], %[temp], %[Ratio]          # choose Round off factor                       \n\
                        mullw   %[V1],  %[temp], %[V1]              # multiply Ratio with y[n+1] - y[n]             \n\
                        srwi    %[V1], %[V1], 16                    # unscale by 65536                              \n\
                        add     %[Result], %[Result], %[V1]         # obtain the interpolated value                 \n\
                    ": [Result] "+b" (Result_s32), [V1] "+b" (V1_s32), [temp] "=&b" (Temp_u32)
                     : [Ratio] "b" (Ratio_u32) : "cc" );
    }
    
    return ((sint16) Result_s32);
}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_IfxMPCCommon_Prv_IpoCur_s8_Inl(const Ifx_DPResultU16_Type* const dpResult,   
                                                      const sint8* Val_array)
{
    uint32 Temp_u32;
    uint32 Ratio_u32;
    sint32 Result_s32;
    sint32 V1_s32;
    Ifx_DPResultU16_Type dpResultCopy;
    
    /* MR12 RULE 11.5 VIOLATION: Pointer to void to a pointer to object type is required. */
    Ifx_Prv_Copy32((void*)&dpResultCopy, (const void*)dpResult);
    Ratio_u32 = dpResultCopy.Ratio;
    Result_s32 = Val_array[dpResultCopy.Index];
    V1_s32 = Val_array[dpResultCopy.Index + 1];

    if (Ratio_u32 != 0uL) 
    {
        asm volatile (" addi    %[temp], %[Ratio], 1                # compute Round off factor for rising curve     \n\
                        subf.   %[V1], %[Result], %[V1]             # calculate y[n+1] - y[n]                       \n\
                        iselgt  %[temp], %[temp], %[Ratio]          # choose Round off factor                       \n\
                        mullw   %[V1],  %[temp], %[V1]              # multiply Ratio with y[n+1] - y[n]             \n\
                        srwi    %[V1], %[V1], 16                    # unscale by 65536                              \n\
                        add     %[Result], %[Result], %[V1]         # obtain the interpolated value                 \n\
                    ": [Result] "+b" (Result_s32), [V1] "+b" (V1_s32), [temp] "=&b" (Temp_u32)
                     : [Ratio] "b" (Ratio_u32) : "cc" );
    }
    
    return ((sint8) Result_s32);
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_IfxMPCCommon_Prv_IpoCur_u16_Inl(const Ifx_DPResultU16_Type* const dpResult, 
                                                        const uint16* Val_array)
{
    uint32 Ratio_u32;
    uint32 Result_u32;
    uint32 V1_u32;
    uint32 Temp_u32;
    Ifx_DPResultU16_Type dpResultCopy;
    
    /* MR12 RULE 11.5 VIOLATION: Pointer to void to a pointer to object type is required. */
    Ifx_Prv_Copy32((void*)&dpResultCopy, (const void*)dpResult);
    Ratio_u32  = dpResultCopy.Ratio;
    Result_u32 = Val_array[dpResultCopy.Index];
    V1_u32     = Val_array[dpResultCopy.Index + 1];

    if (Ratio_u32 != 0uL) 
    {
        asm volatile(" addi    %[temp], %[Ratio], 1                # compute Round off factor for rising curve     \n\
                       subf.   %[V1], %[Result], %[V1]             # calculate y[n+1] - y[n]                       \n\
                       iselgt  %[temp], %[temp], %[Ratio]          # choose Round off factor                       \n\
                       mullw   %[V1],  %[temp], %[V1]              # multiply Ratio with y[n+1] - y[n]             \n\
                       srwi    %[V1], %[V1], 16                    # unscale by 65536                              \n\
                       add     %[Result], %[Result], %[V1]         # obtain the interpolated value                 \n\
                    ": [temp]"=&b"(Temp_u32), [Result]"+b"(Result_u32), [V1]"+b" (V1_u32)
                     : [Ratio]"b"(Ratio_u32) : "cc" );
    }
    
    return ((uint16) Result_u32);
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_IfxMPCCommon_Prv_IpoCur_u8_Inl(const Ifx_DPResultU16_Type* const dpResult, 
                                                      const uint8* Val_array)
{
    uint32 Ratio_u32;
    uint32 Result_u32;
    uint32 V1_u32;
    uint32 Temp_u32;
    Ifx_DPResultU16_Type dpResultCopy;
    
    /* MR12 RULE 11.5 VIOLATION: Pointer to void to a pointer to object type is required. */
    Ifx_Prv_Copy32((void*)&dpResultCopy, (const void*)dpResult);
    Ratio_u32  = dpResultCopy.Ratio;
    Result_u32 = Val_array[dpResultCopy.Index];
    V1_u32     = Val_array[dpResultCopy.Index + 1];

    if (Ratio_u32 != 0uL) 
    {
        asm volatile(" addi    %[temp], %[Ratio], 1                # compute Round off factor for rising curve     \n\
                       subf.   %[V1], %[Result], %[V1]             # calculate y[n+1] - y[n]                       \n\
                       iselgt  %[temp], %[temp], %[Ratio]          # choose Round off factor                       \n\
                       mullw   %[V1],  %[temp], %[V1]              # multiply Ratio with y[n+1] - y[n]             \n\
                       srwi    %[V1], %[V1], 16                    # unscale by 65536                              \n\
                       add     %[Result], %[Result], %[V1]         # obtain the interpolated value                 \n\
                    ": [temp]"=&b"(Temp_u32), [Result]"+b"(Result_u32), [V1]"+b" (V1_u32)
                     : [Ratio]"b"(Ratio_u32) : "cc" );
    }
    
    return ((uint8) Result_u32);
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE sint16 rba_IfxMPCCommon_Prv_IpoMap_s16_Inl(const Ifx_DPResultU16_Type* const dpResultX, 
                                                        const Ifx_DPResultU16_Type* const dpResultY, uint16 num_value, 
                                                        const sint16* Val_array)
{
    Ifx_DPResultVarU16_Type_U  TmpX_u;
    Ifx_DPResultVarU16_Type_U  TmpY_u;
    sint16 TmpVal_s16[2];
    Ifx_DPResultU16_Type TmpSRes_st = { 0,0 };

    asm volatile (" lwz     %[TmpX], 0(%[dpResultX])           # load Index and Ratio         \n\
                    lwz     %[TmpY], 0(%[dpResultY])           # load Index and Ratio         \n\
                  ": [TmpX]"=&b"(TmpX_u.Tmp_u32), [TmpY]"=&b"(TmpY_u.Tmp_u32)
                   : [dpResultX]"b" (dpResultX), [dpResultY]"b" (dpResultY)
                   : "memory");
                   
    /* first fetch 2 virtual points on one X between two Y */
    /* MR12 RULE 9.1 VIOLATION: Variable Result_s32 is set in assembler code. */
    TmpVal_s16[0] = rba_IfxMPCCommon_Prv_IpoCur_s16_Inl(&TmpY_u.Tmp_st,
                                                         &Val_array[ (TmpX_u.Tmp_st.Index   * num_value)]);
    TmpVal_s16[1] = rba_IfxMPCCommon_Prv_IpoCur_s16_Inl(&TmpY_u.Tmp_st, 
                                                         &Val_array[((TmpX_u.Tmp_st.Index+1) * num_value)]);

    /* fill up auxillary search result */
    /* MR12 RULE 9.1 VIOLATION: Variable is set in assembler code. */
    TmpSRes_st.Ratio = TmpX_u.Tmp_st.Ratio;

    /* interpolate between the 2 virtual points and return result */
    return (rba_IfxMPCCommon_Prv_IpoCur_s16_Inl(&TmpSRes_st, &TmpVal_s16[0]));
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE sint8 rba_IfxMPCCommon_Prv_IpoMap_s8_Inl(const Ifx_DPResultU16_Type* const dpResultX, 
                                                      const Ifx_DPResultU16_Type* const dpResultY, uint16 num_value, 
                                                      const sint8* Val_array)
{
    Ifx_DPResultVarU16_Type_U  TmpX_u;
    Ifx_DPResultVarU16_Type_U  TmpY_u;
    sint8 TmpVal_s8[2];
    Ifx_DPResultU16_Type TmpSRes_st = { 0,0 };

    asm volatile (" lwz     %[TmpX], 0(%[dpResultX])           # load Index and Ratio         \n\
                    lwz     %[TmpY], 0(%[dpResultY])           # load Index and Ratio         \n\
                  ": [TmpX]"=&b"(TmpX_u.Tmp_u32), [TmpY]"=&b"(TmpY_u.Tmp_u32)
                   : [dpResultX]"b" (dpResultX), [dpResultY]"b" (dpResultY)
                   : "memory");
                   
    /* first fetch 2 virtual points on one X between two Y */
    /* MR12 RULE 9.1 VIOLATION: Variable is set in assembler code. */
    TmpVal_s8[0] = rba_IfxMPCCommon_Prv_IpoCur_s8_Inl(&TmpY_u.Tmp_st, 
                                                       &Val_array[ (TmpX_u.Tmp_st.Index    * num_value)]);
    TmpVal_s8[1] = rba_IfxMPCCommon_Prv_IpoCur_s8_Inl(&TmpY_u.Tmp_st, 
                                                       &Val_array[((TmpX_u.Tmp_st.Index+1) * num_value)]);

    /* fill up auxillary search result */
    /* MR12 RULE 9.1 VIOLATION: Variable is set in assembler code. */
    TmpSRes_st.Ratio = TmpX_u.Tmp_st.Ratio;

    /* interpolate between the 2 virtual points and return result */
    return (rba_IfxMPCCommon_Prv_IpoCur_s8_Inl(&TmpSRes_st, &TmpVal_s8[0]));
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE uint16 rba_IfxMPCCommon_Prv_IpoMap_u16_Inl(const Ifx_DPResultU16_Type* const dpResultX, 
                                                        const Ifx_DPResultU16_Type* const dpResultY, uint16 num_value, 
                                                        const uint16* Val_array)
{
    Ifx_DPResultVarU16_Type_U  TmpX_u;
    Ifx_DPResultVarU16_Type_U  TmpY_u;
    uint16 TmpVal_u16[2];
    Ifx_DPResultU16_Type TmpSRes_st = { 0,0 };

    asm volatile (" lwz     %[TmpX], 0(%[dpResultX])           # load Index and Ratio         \n\
                    lwz     %[TmpY], 0(%[dpResultY])           # load Index and Ratio         \n\
                  ": [TmpX]"=&b"(TmpX_u.Tmp_u32), [TmpY]"=&b"(TmpY_u.Tmp_u32)
                   : [dpResultX]"b" (dpResultX), [dpResultY]"b" (dpResultY)
                   : "memory");
                   
    /* first fetch 2 virtual points on one X between two Y */
    /* MR12 RULE 9.1 VIOLATION: Variable is set in assembler code. */
    TmpVal_u16[0] = rba_IfxMPCCommon_Prv_IpoCur_u16_Inl(&TmpY_u.Tmp_st, 
                                                         &Val_array[ (TmpX_u.Tmp_st.Index    * num_value)]);
    TmpVal_u16[1] = rba_IfxMPCCommon_Prv_IpoCur_u16_Inl(&TmpY_u.Tmp_st, 
                                                         &Val_array[((TmpX_u.Tmp_st.Index+1) * num_value)]);

    /* fill up auxillary search result */
    /* MR12 RULE 9.1 VIOLATION: Variable is set in assembler code. */
    TmpSRes_st.Ratio = TmpX_u.Tmp_st.Ratio;

    /* interpolate between the 2 virtual points and return result */
    return (rba_IfxMPCCommon_Prv_IpoCur_u16_Inl(&TmpSRes_st, &TmpVal_u16[0]));
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE uint8 rba_IfxMPCCommon_Prv_IpoMap_u8_Inl(const Ifx_DPResultU16_Type* const dpResultX, 
                                                      const Ifx_DPResultU16_Type* const dpResultY, uint16 num_value, 
                                                      const uint8* Val_array)
{
    Ifx_DPResultVarU16_Type_U  TmpX_u;
    Ifx_DPResultVarU16_Type_U  TmpY_u;
    uint8 TmpVal_u8[2];
    Ifx_DPResultU16_Type TmpSRes_st = { 0,0 };

    asm volatile (" lwz     %[TmpX], 0(%[dpResultX])           # load Index and Ratio         \n\
                    lwz     %[TmpY], 0(%[dpResultY])           # load Index and Ratio         \n\
                  ": [TmpX]"=&b"(TmpX_u.Tmp_u32), [TmpY]"=&b"(TmpY_u.Tmp_u32)
                   : [dpResultX]"b" (dpResultX), [dpResultY]"b" (dpResultY)
                   : "memory");
                   
    /* first fetch 2 virtual points on one X between two Y */
    /* MR12 RULE 9.1 VIOLATION: Variable is set in assembler code. */
    TmpVal_u8[0] = rba_IfxMPCCommon_Prv_IpoCur_u8_Inl(&TmpY_u.Tmp_st, 
                                                         &Val_array[ (TmpX_u.Tmp_st.Index    * num_value)]);
    TmpVal_u8[1] = rba_IfxMPCCommon_Prv_IpoCur_u8_Inl(&TmpY_u.Tmp_st, 
                                                         &Val_array[((TmpX_u.Tmp_st.Index+1) * num_value)]);

    /* fill up auxillary search result */
    /* MR12 RULE 9.1 VIOLATION: Variable is set in assembler code. */
    TmpSRes_st.Ratio = TmpX_u.Tmp_st.Ratio;

    /* interpolate between the 2 virtual points and return result */
    return (rba_IfxMPCCommon_Prv_IpoCur_u8_Inl(&TmpSRes_st, &TmpVal_u8[0]));
}

/*********************************************************************************************************************/


/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.10.0.0; 0     26.07.2015 NDI1COB
 *   Updated for MISRA 2012 warnings
 *   
 * 
 * AR40.9.1.1; 1     01.07.2015 NDI1COB
 *   updated for Review comments
 * 
 * AR40.9.1.1; 0     30.06.2015 NDI1COB
 *   To provide atomicity while accessing global structures
 * 
 * AR40.9.1.0; 0     29.04.2015 NDI1COB
 *   updated fro JDP asm standalone implementations
 * 
 * AR40.9.0.0; 0     28.01.2015 MRE1COB
 *   Ifx JDP optimization for 2 services
 *   Ifx_IntIpoMap_u8u8_u8
 *   Ifx_IntIpoMap_s16s16_u8
 *   
 * 
 * AR40.8.1.0; 0     25.08.2014 MRE1COB
 *   BMWPhase5 Optimization
 * 
 * AR40.8.0.0; 1     22.07.2014 MRE1COB
 *   Ifx Services Phase 4
 * 
 * AR40.8.0.0; 0     18.07.2014 MRE1COB
 *   LabelChanges
 * 
 * AR40.7.3.0; 1     20.06.2014 MRE1COB
 *   ReviewPointsUpdated
 * 
 * AR40.7.3.0; 0     20.06.2014 MRE1COB
 *   MPCCommon varaints added for 
 *   Ifx_IntLkUpFixCur_s16_s16 and 
 *   Ifx_IntLkUpFixICur_s16_s16
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:rba_IfxMPCCommon_Ipo_Inl$
 **********************************************************************************************************************
</BASDKey>*/

/* RBA_IFXMPCCOMMON_IPO_INL_H */
#endif






