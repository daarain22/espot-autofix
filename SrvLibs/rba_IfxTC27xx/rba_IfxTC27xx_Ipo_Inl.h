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
 * $Namespace_:\Comp\rba_IfxTC27xx$
 * $Class_____:H$
 * $Name______:rba_IfxTC27xx_Ipo_Inl$
 * $Variant___:AR40.10.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/


#ifndef RBA_IFXTC27XX_IPO_INL_H
#define RBA_IFXTC27XX_IPO_INL_H
/*
 **********************************************************************************************************************
 *
 * List of services
*
* rba_IfxTC27xx_Prv_IntIpoCur_s16_u16_Inl
* rba_IfxTC27xx_Prv_IntIpoCur_s16_u8_Inl
* rba_IfxTC27xx_Prv_IntIpoCur_s8_u8_Inl
* rba_IfxTC27xx_Prv_IntIpoCur_u16_s16_Inl
* rba_IfxTC27xx_Prv_IntIpoCur_u16_u16_Inl
* rba_IfxTC27xx_Prv_IntIpoCur_u16_u8_Inl
* rba_IfxTC27xx_Prv_IntIpoCur_u8_s8_Inl
* rba_IfxTC27xx_Prv_IntIpoCur_u8_u16_Inl
* rba_IfxTC27xx_Prv_IntIpoCur_u8_u8_Inl
* rba_IfxTC27xx_Prv_IntIpoMap_s16s16_u16_Inl
* rba_IfxTC27xx_Prv_IntIpoMap_s16s16_u8_Inl
* rba_IfxTC27xx_Prv_IntIpoMap_s16u8_u16_Inl
* rba_IfxTC27xx_Prv_IntIpoMap_s16u8_u8_Inl
* rba_IfxTC27xx_Prv_IntIpoMap_u16s16_u16_Inl
* rba_IfxTC27xx_Prv_IntIpoMap_u16u16_s16_Inl
* rba_IfxTC27xx_Prv_IntIpoMap_u16u16_u16_Inl
* rba_IfxTC27xx_Prv_IntIpoMap_u16u8_s16_Inl
* rba_IfxTC27xx_Prv_IntIpoMap_u16u8_u8_Inl
* rba_IfxTC27xx_Prv_IntIpoMap_u8u8_u8_Inl
* rba_IfxTC27xx_Prv_IntLkUpFixICur_s16_s16_Inl
* rba_IfxTC27xx_Prv_IntLkUpFixICur_u16_u16_Inl
*
 **********************************************************************************************************************
 */

/*
 **********************************************************************************************************************
 * Prototypes
**********************************************************************************************************************
 */

LOCAL_INLINE uint16 rba_IfxTC27xx_Prv_IntIpoCur_s16_u16_Inl(sint16 Xin, sint16 N, const sint16* X_array, 
                                                            const uint16* Val_array);
LOCAL_INLINE uint8 rba_IfxTC27xx_Prv_IntIpoCur_s16_u8_Inl(sint16 Xin, sint16 N, const sint16* X_array, 
                                                            const uint8* Val_array);
LOCAL_INLINE uint8 rba_IfxTC27xx_Prv_IntIpoCur_s8_u8_Inl(sint8 Xin, sint8 N, const sint8* X_array, 
                                                            const uint8* Val_array);
LOCAL_INLINE sint16 rba_IfxTC27xx_Prv_IntIpoCur_u16_s16_Inl(uint16 Xin, uint16 N, const uint16* X_array, 
                                                            const sint16* Val_array);
LOCAL_INLINE uint16 rba_IfxTC27xx_Prv_IntIpoCur_u16_u16_Inl(uint16 Xin, uint16 N, const uint16* X_array, 
                                                            const uint16* Val_array);
LOCAL_INLINE uint8 rba_IfxTC27xx_Prv_IntIpoCur_u16_u8_Inl(uint16 Xin, uint16 N, const uint16* X_array, 
                                                            const uint8* Val_array);
LOCAL_INLINE sint8 rba_IfxTC27xx_Prv_IntIpoCur_u8_s8_Inl(uint8 Xin, uint8 N, const uint8* X_array, 
                                                            const sint8* Val_array);
LOCAL_INLINE uint16 rba_IfxTC27xx_Prv_IntIpoCur_u8_u16_Inl(uint8 Xin, uint8 N, const uint8* X_array, 
                                                            const uint16* Val_array);
LOCAL_INLINE uint8 rba_IfxTC27xx_Prv_IntIpoCur_u8_u8_Inl(uint8 Xin, uint8 N, const uint8* X_array, 
                                                            const uint8* Val_array);
LOCAL_INLINE uint16 rba_IfxTC27xx_Prv_IntIpoMap_s16s16_u16_Inl(sint16 Xin, sint16 Yin, sint16 Nx, sint16 Ny, 
                                const sint16* X_array, const sint16* Y_array, const uint16* Val_array);
LOCAL_INLINE uint8 rba_IfxTC27xx_Prv_IntIpoMap_s16s16_u8_Inl(sint16 Xin, sint16 Yin, sint16 Nx, sint16 Ny, 
                                const sint16* X_array, const sint16* Y_array, const uint8* Val_array);
LOCAL_INLINE uint16 rba_IfxTC27xx_Prv_IntIpoMap_s16u8_u16_Inl(sint16 Xin, uint8 Yin, sint16 Nx, sint16 Ny, 
                                const sint16* X_array, const uint8* Y_array, const uint16* Val_array);
LOCAL_INLINE uint8 rba_IfxTC27xx_Prv_IntIpoMap_s16u8_u8_Inl(sint16 Xin, uint8 Yin, sint16 Nx, sint16 Ny, 
                                const sint16* X_array, const uint8* Y_array, const uint8* Val_array);
LOCAL_INLINE uint16 rba_IfxTC27xx_Prv_IntIpoMap_u16s16_u16_Inl(uint16 Xin, sint16 Yin, uint16 Nx, uint16 Ny, 
                                const uint16* X_array, const sint16* Y_array, const uint16* Val_array);
LOCAL_INLINE sint16 rba_IfxTC27xx_Prv_IntIpoMap_u16u16_s16_Inl(uint16 Xin, uint16 Yin, uint16 Nx, uint16 Ny, 
                                const uint16* X_array, const uint16* Y_array, const sint16* Val_array);
LOCAL_INLINE uint16 rba_IfxTC27xx_Prv_IntIpoMap_u16u16_u16_Inl(uint16 Xin, uint16 Yin, uint16 Nx, uint16 Ny, 
                                const uint16* X_array, const uint16* Y_array, const uint16* Val_array);
LOCAL_INLINE sint16 rba_IfxTC27xx_Prv_IntIpoMap_u16u8_s16_Inl(uint16 Xin, uint8 Yin, uint16 Nx, uint16 Ny, 
                                const uint16* X_array, const uint8* Y_array, const sint16* Val_array);
LOCAL_INLINE uint8 rba_IfxTC27xx_Prv_IntIpoMap_u16u8_u8_Inl(uint16 Xin, uint8 Yin, uint16 Nx, uint16 Ny, 
                                const uint16* X_array, const uint8* Y_array, const uint8* Val_array);
LOCAL_INLINE uint8 rba_IfxTC27xx_Prv_IntIpoMap_u8u8_u8_Inl(uint8 Xin, uint8 Yin, uint8 Nx, uint8 Ny, 
                                const uint8* X_array, const uint8* Y_array, const uint8* Val_array);
LOCAL_INLINE sint16 rba_IfxTC27xx_Prv_IntLkUpFixICur_s16_s16_Inl(sint16 Xin, sint16 N, const sint16* Val_array, 
                                sint16 Offset, sint16 Interval);
LOCAL_INLINE uint16 rba_IfxTC27xx_Prv_IntLkUpFixICur_u16_u16_Inl(uint16 Xin, uint16 N, const uint16* Val_array, 
                                uint16 Offset, uint16 Interval);

/*
 **********************************************************************************************************************
 * Implementations
**********************************************************************************************************************
 */

LOCAL_INLINE uint16 rba_IfxTC27xx_Prv_IntIpoCur_s16_u16_Inl(sint16 Xin, sint16 N, const sint16* X_array, 
                                                            const uint16* Val_array)
{
    Ifx_DPResultU16_Type TmpSRes_st;

    /* Calculation of index and ratio */
    Ifx_Prv_DPSearch_s16_Inl(&TmpSRes_st, Xin, N, X_array);

    /* calculation of interpolated result */
    return rba_IfxTCCommon_Prv_IpoCur_u16_Inl(&TmpSRes_st, Val_array);
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_IfxTC27xx_Prv_IntIpoCur_s16_u8_Inl(sint16 Xin, sint16 N, const sint16* X_array, 
                                                          const uint8* Val_array)
{
    Ifx_DPResultU16_Type TmpSRes_st;

    /* Calculation of index and ratio */
    Ifx_Prv_DPSearch_s16_Inl(&TmpSRes_st, Xin, N, X_array);

    /* calculation of interpolated result */
    return rba_IfxTCCommon_Prv_IpoCur_u8_Inl(&TmpSRes_st, Val_array);
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_IfxTC27xx_Prv_IntIpoCur_s8_u8_Inl(sint8 Xin, sint8 N, const sint8* X_array, 
                                                         const uint8* Val_array)
{
    Ifx_DPResultU16_Type TmpSRes_st;

    /* Calculation of index and ratio */
    Ifx_Prv_DPSearch_s8_Inl(&TmpSRes_st, Xin, N, X_array);

    /* calculation of interpolated result */
    return rba_IfxTCCommon_Prv_IpoCur_u8_Inl(&TmpSRes_st, Val_array);
}

/*********************************************************************************************************************/

LOCAL_INLINE sint16 rba_IfxTC27xx_Prv_IntIpoCur_u16_s16_Inl(uint16 Xin, uint16 N, const uint16* X_array, 
                                                            const sint16* Val_array)
{
    Ifx_DPResultU16_Type TmpSRes_st;
    
    /* Calculation of index and ratio */
    Ifx_Prv_DPSearch_u16_Inl(&TmpSRes_st, Xin, N, X_array);

    /* calculation of interpolated result */
    return rba_IfxTCCommon_Prv_IpoCur_s16_Inl(&TmpSRes_st, Val_array);

}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_IfxTC27xx_Prv_IntIpoCur_u16_u16_Inl(uint16 Xin, uint16 N, const uint16* X_array, 
                                                            const uint16* Val_array)
{
    Ifx_DPResultU16_Type TmpSRes_st;
    
     /* Obtain DPSearch Ratio and Index for Xin */
    Ifx_Prv_DPSearch_u16_Inl(&TmpSRes_st, Xin, N, X_array);
    
     /* calculation of interpolated result */
    return rba_IfxTCCommon_Prv_IpoCur_u16_Inl(&TmpSRes_st, Val_array);
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_IfxTC27xx_Prv_IntIpoCur_u16_u8_Inl(uint16 Xin, uint16 N, const uint16* X_array, 
                                                          const uint8* Val_array)
{
    Ifx_DPResultU16_Type TmpSRes_st;
    
     /* Obtain DPSearch Ratio and Index for Xin */
    Ifx_Prv_DPSearch_u16_Inl(&TmpSRes_st, Xin, N, X_array);
    
     /* calculation of interpolated result */
    return rba_IfxTCCommon_Prv_IpoCur_u8_Inl(&TmpSRes_st, Val_array);
}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_IfxTC27xx_Prv_IntIpoCur_u8_s8_Inl(uint8 Xin, uint8 N, const uint8* X_array, 
                                                         const sint8* Val_array)
{
    Ifx_DPResultU16_Type TmpSRes_st;
    
    /* Obtain DPSearch Ratio and Index for Xin */
    Ifx_Prv_DPSearch_u8_Inl(&TmpSRes_st, Xin, N, X_array);

    /* calculation of interpolated result */
    return rba_IfxTCCommon_Prv_IpoCur_s8_Inl(&TmpSRes_st, Val_array);
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_IfxTC27xx_Prv_IntIpoCur_u8_u16_Inl(uint8 Xin, uint8 N, const uint8* X_array, 
                                                           const uint16* Val_array)
{
    Ifx_DPResultU16_Type TmpSRes_st;
    
     /* Obtain DPSearch Ratio and Index for Xin */
    Ifx_Prv_DPSearch_u8_Inl(&TmpSRes_st, Xin, N, X_array);
    
     /* calculation of interpolated result */
    return rba_IfxTCCommon_Prv_IpoCur_u16_Inl(&TmpSRes_st, Val_array);
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_IfxTC27xx_Prv_IntIpoCur_u8_u8_Inl(uint8 Xin, uint8 N, const uint8* X_array, 
                                                         const uint8* Val_array)
{
    Ifx_DPResultU16_Type TmpSRes_st;
    
     /* Obtain DPSearch Ratio and Index for Xin */
    Ifx_Prv_DPSearch_u8_Inl(&TmpSRes_st, Xin, N, X_array);
    
     /* calculation of interpolated result */
    return rba_IfxTCCommon_Prv_IpoCur_u8_Inl(&TmpSRes_st, Val_array);
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_IfxTC27xx_Prv_IntIpoMap_s16s16_u16_Inl(sint16 Xin, sint16 Yin, sint16 Nx, sint16 Ny, 
                                                               const sint16* X_array, const sint16* Y_array, 
                                                               const uint16* Val_array)
{
    Ifx_DPResultU16_Type TmpSResX_st, TmpSResY_st;

    /* Obtain DPSearch Ratio and Index for Xin */
    Ifx_Prv_DPSearch_s16_Inl(&TmpSResX_st, Xin, Nx, X_array);

    /* Obtain DPSearch Ratio and Index for Yin */
    Ifx_Prv_DPSearch_s16_Inl(&TmpSResY_st, Yin, Ny, Y_array);

    return(rba_IfxTCCommon_Prv_IpoMap_u16_Inl(&TmpSResX_st, &TmpSResY_st, (uint16)Ny, Val_array));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_IfxTC27xx_Prv_IntIpoMap_s16s16_u8_Inl(sint16 Xin, sint16 Yin, sint16 Nx, sint16 Ny, 
                                                             const sint16 * X_array, const sint16* Y_array, 
                                                             const uint8* Val_array)
{
    Ifx_DPResultU16_Type TmpSResX_st, TmpSResY_st;

    /* Obtain DPSearch Ratio and Index for Xin */
    Ifx_Prv_DPSearch_s16_Inl(&TmpSResX_st, Xin, Nx, X_array);

    /* Obtain DPSearch Ratio and Index for Yin */
    Ifx_Prv_DPSearch_s16_Inl(&TmpSResY_st, Yin, Ny, Y_array);

    return(rba_IfxTCCommon_Prv_IpoMap_u8_Inl(&TmpSResX_st, &TmpSResY_st, (uint16)Ny, Val_array));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_IfxTC27xx_Prv_IntIpoMap_s16u8_u16_Inl(sint16 Xin, uint8 Yin, sint16 Nx, sint16 Ny, 
                                                              const sint16 * X_array, const uint8* Y_array, 
                                                              const uint16* Val_array)
{
    Ifx_DPResultU16_Type TmpSResX_st, TmpSResY_st;

    /* Obtain DPSearch Ratio and Index for Xin */
    Ifx_Prv_DPSearch_s16_Inl(&TmpSResX_st, Xin, Nx, X_array);

    /* Obtain DPSearch Ratio and Index for Yin */
    Ifx_Prv_DPSearch_u8_Inl(&TmpSResY_st, Yin, (uint8)Ny, Y_array);

    return(rba_IfxTCCommon_Prv_IpoMap_u16_Inl(&TmpSResX_st, &TmpSResY_st, (uint16)Ny, Val_array));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_IfxTC27xx_Prv_IntIpoMap_s16u8_u8_Inl(sint16 Xin, uint8 Yin, sint16 Nx, sint16 Ny, 
                                                            const sint16* X_array, const uint8* Y_array, 
                                                            const uint8* Val_array)
{
    Ifx_DPResultU16_Type TmpSResX_st, TmpSResY_st;

    /* Obtain DPSearch Ratio and Index for Xin */
    Ifx_Prv_DPSearch_s16_Inl(&TmpSResX_st, Xin, Nx, X_array);

    /* Obtain DPSearch Ratio and Index for Yin */
    Ifx_Prv_DPSearch_u8_Inl(&TmpSResY_st, Yin, (uint8)Ny, Y_array);

    return(rba_IfxTCCommon_Prv_IpoMap_u8_Inl(&TmpSResX_st, &TmpSResY_st, (uint16)Ny, Val_array));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_IfxTC27xx_Prv_IntIpoMap_u16s16_u16_Inl(uint16 Xin, sint16 Yin, uint16 Nx, uint16 Ny, 
                                                               const uint16* X_array, const sint16* Y_array, 
                                                               const uint16* Val_array)
{
    Ifx_DPResultU16_Type TmpSResX_st, TmpSResY_st;
    
    /* Obtain DPSearch Ratio and Index for Xin */
    Ifx_Prv_DPSearch_u16_Inl(&TmpSResX_st, Xin, Nx, X_array);
    
    /* Obtain DPSearch Ratio and Index for Yin */
    Ifx_Prv_DPSearch_s16_Inl(&TmpSResY_st, Yin, (sint16)Ny, Y_array);
    
    /* calculation of interpolated map value */
    return(rba_IfxTCCommon_Prv_IpoMap_u16_Inl(&TmpSResX_st, &TmpSResY_st, (uint16)Ny, Val_array));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint16 rba_IfxTC27xx_Prv_IntIpoMap_u16u16_s16_Inl(uint16 Xin, uint16 Yin, uint16 Nx, uint16 Ny, 
                                    const uint16* X_array, const uint16* Y_array, const sint16* Val_array)
{
    Ifx_DPResultU16_Type TmpSResX_st, TmpSResY_st;
    
    /* Obtain DPSearch Ratio and Index for Xin */
    Ifx_Prv_DPSearch_u16_Inl(&TmpSResX_st, Xin, Nx, X_array);
    
    /* Obtain DPSearch Ratio and Index for Yin */
    Ifx_Prv_DPSearch_u16_Inl(&TmpSResY_st, Yin, Ny, Y_array);

    /* calculation of interpolated map value */
    return(rba_IfxTCCommon_Prv_IpoMap_s16_Inl(&TmpSResX_st, &TmpSResY_st, (uint16)Ny, Val_array));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_IfxTC27xx_Prv_IntIpoMap_u16u16_u16_Inl(uint16 Xin, uint16 Yin, uint16 Nx, uint16 Ny, 
                                    const uint16* X_array, const uint16* Y_array, const uint16* Val_array)
{
    Ifx_DPResultU16_Type TmpSResX_st, TmpSResY_st;
    
    /* Obtain DPSearch Ratio and Index for Xin */
    Ifx_Prv_DPSearch_u16_Inl(&TmpSResX_st, Xin, Nx, X_array);
    
     /* Obtain DPSearch Ratio and Index for Yin */
    Ifx_Prv_DPSearch_u16_Inl(&TmpSResY_st, Yin, Ny, Y_array);
    
     /* calculation of interpolated map value */
    return(rba_IfxTCCommon_Prv_IpoMap_u16_Inl(&TmpSResX_st, &TmpSResY_st, Ny, Val_array));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint16 rba_IfxTC27xx_Prv_IntIpoMap_u16u8_s16_Inl(uint16 Xin, uint8 Yin, uint16 Nx, uint16 Ny, 
                                                              const uint16 * X_array, const uint8* Y_array, 
                                                              const sint16* Val_array)
{
    Ifx_DPResultU16_Type TmpSResX_st, TmpSResY_st;

    /* Obtain DPSearch Ratio and Index for Xin */
    Ifx_Prv_DPSearch_u16_Inl(&TmpSResX_st, Xin, Nx, X_array);

    /* Obtain DPSearch Ratio and Index for Yin */
    Ifx_Prv_DPSearch_u8_Inl(&TmpSResY_st, Yin, (uint8)Ny, Y_array);

    return(rba_IfxTCCommon_Prv_IpoMap_s16_Inl(&TmpSResX_st, &TmpSResY_st, (uint16)Ny, Val_array));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_IfxTC27xx_Prv_IntIpoMap_u16u8_u8_Inl(uint16 Xin, uint8 Yin, uint16 Nx, uint16 Ny, 
                                    const uint16* X_array, const uint8* Y_array, const uint8* Val_array)
{
    Ifx_DPResultU16_Type TmpSResX_st, TmpSResY_st;
    
    /* Obtain DPSearch Ratio and Index for Xin */
    Ifx_Prv_DPSearch_u16_Inl(&TmpSResX_st, Xin, Nx, X_array);
    
    /* Obtain DPSearch Ratio and Index for Yin */
    Ifx_Prv_DPSearch_u8_Inl(&TmpSResY_st, Yin, (uint8)Ny, Y_array);
    
     /* calculation of interpolated map value */
    return(rba_IfxTCCommon_Prv_IpoMap_u8_Inl(&TmpSResX_st, &TmpSResY_st, (uint16)Ny, Val_array));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_IfxTC27xx_Prv_IntIpoMap_u8u8_u8_Inl(uint8 Xin, uint8 Yin, uint8 Nx, uint8 Ny, 
                                const uint8* X_array, const uint8* Y_array, const uint8* Val_array)
{
    Ifx_DPResultU16_Type TmpSResX_st, TmpSResY_st;
    
    /* Obtain DPSearch Ratio and Index for Xin */
    Ifx_Prv_DPSearch_u8_Inl(&TmpSResX_st, Xin, Nx, X_array);
    
    /* Obtain DPSearch Ratio and Index for Yin */
    Ifx_Prv_DPSearch_u8_Inl(&TmpSResY_st, Yin, (uint8)Ny, Y_array);
    
    /* calculation of interpolated map value */
    return(rba_IfxTCCommon_Prv_IpoMap_u8_Inl(&TmpSResX_st, &TmpSResY_st, (uint16)Ny, Val_array));
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE sint16 rba_IfxTC27xx_Prv_IntLkUpFixICur_s16_s16_Inl(sint16 Xin, sint16 N, const sint16* Val_array, 
                                                                 sint16 Offset, sint16 Interval)
{
    Ifx_sint64  Index_s64;
    uint32  Num_u32 = (uint32) N;       /* for not interpreting as 32-bit signed    */
    sint32  temp_s32    = (sint32) Offset;
    sint32  Xin_s32     = (sint32) Xin;
    
    asm volatile (" sub     %L[Index], %[Xin], %[temp]                # Xin - Offset            \n\
                    ge      %H[Index], %[Xin], %[temp]                # check Xin >= Offset     \n\
                    sel     %[temp], %H[Index], %L[Index], 0          # If yes, make temp to 0  \n\
                    div     %A[Index], %[temp], %[Interval]           # Index / Interval        \n\
                    add     %[Num],  %[Num], -1                       # Num - 1                 \n\
                    lt      %[Xin], %L[Index], %[Num]                 # check Index < Num       \n\
                    sel     %[temp], %[Xin], %L[Index], %[Num]        # Choose Index or Num     \n\
                    ": [Num]"+d"(Num_u32), [Index]"=&d"(Index_s64), [Xin] "+&d" (Xin_s32),
                       [temp] "+&d"(temp_s32) : [Interval] "d"((sint32) Interval));
                    
    /* MISRA RULE 9.1 VIOLATION: Val_array[temp_s32] is set in assembler code. */
    return (Val_array [temp_s32]);
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE uint16 rba_IfxTC27xx_Prv_IntLkUpFixICur_u16_u16_Inl(uint16 Xin, uint16 N, const uint16* Val_array, 
                                                                 uint16 Offset, uint16 Interval)
{
    uint32  Num_u32     = (uint32) N;
    uint32  temp_u32    = (uint32) Offset;
    uint32  Xin_u32     = (uint32) Xin;
    Ifx_sint64  Index_s64;
    
    asm volatile (" subs.u  %[temp], %[Xin_u32], %[temp]              # Xin - Offset       \n\
                    div.u   %A[Index], %[temp], %[Interval]           # Index / Interval   \n\
                    add     %[Num],  %[Num], -1                       # Num - 1            \n\
                    lt      %[Xin_u32], %[Index], %[Num]              # check Index < Num  \n\
                    sel     %[temp], %[Xin_u32], %[Index], %[Num]     # Choose Index or Num\n\
                    ": [Num]"+d"(Num_u32), [Index]"=d"(Index_s64), [Xin_u32] "+&d" (Xin_u32),
                       [temp] "+&d"(temp_u32) : [Interval] "d"((uint32) Interval));
   
    /* MISRA RULE 9.1 VIOLATION: Val_array[temp_u32] is set in assembler code. */
    return (Val_array [temp_u32]);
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
 * AR40.9.0.0; 1     30.01.2015 MRE1COB
 *   offline test defect corrected
 * 
 * AR40.9.0.0; 0     23.01.2015 MRE1COB
 *   
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:rba_IfxTC27xx_Ipo_Inl$
 **********************************************************************************************************************
</BASDKey>*/

/* RBA_IFXTC27XX_IPO_INL_H */
#endif

