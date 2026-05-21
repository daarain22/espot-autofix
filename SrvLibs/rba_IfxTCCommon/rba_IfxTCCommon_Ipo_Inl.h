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
 * $Namespace_:\Comp\rba_IfxTCCommon$
 * $Class_____:H$
 * $Name______:rba_IfxTCCommon_Ipo_Inl$
 * $Variant___:AR40.10.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/


#ifndef RBA_IFXTCCOMMON_IPO_INL_H
#define RBA_IFXTCCOMMON_IPO_INL_H
/*
 **********************************************************************************************************************
 *
 * List of services
*
 * rba_IfxTCCommon_Prv_IntIpoCur_s16_s16_Inl
* rba_IfxTCCommon_Prv_IntIpoMap_s16s16_s16_Inl
* rba_IfxTCCommon_Prv_IntLkUpFixCur_s16_s16_Inl
* rba_IfxTCCommon_Prv_IntLkUpFixCur_u16_u16_Inl
* rba_IfxTCCommon_Prv_IpoCur_s16_Inl
* rba_IfxTCCommon_Prv_IpoCur_s8_Inl
* rba_IfxTCCommon_Prv_IpoCur_u16_Inl
* rba_IfxTCCommon_Prv_IpoCur_u8_Inl
* rba_IfxTCCommon_Prv_IpoMap_s16_Inl
* rba_IfxTCCommon_Prv_IpoMap_s8_Inl
* rba_IfxTCCommon_Prv_IpoMap_u16_Inl
* rba_IfxTCCommon_Prv_IpoMap_u8_Inl
*
 **********************************************************************************************************************
 */

/*
 **********************************************************************************************************************
 * Prototypes
**********************************************************************************************************************
 */

LOCAL_INLINE sint16 rba_IfxTCCommon_Prv_IntIpoCur_s16_s16_Inl(sint16 Xin, sint16 N, const sint16* X_array, 
                                                              const sint16 * Val_array);
LOCAL_INLINE sint16 rba_IfxTCCommon_Prv_IntIpoMap_s16s16_s16_Inl(sint16 Xin, sint16 Yin, sint16 Nx, sint16 Ny, 
                                                                 const sint16* X_array, const sint16* Y_array, 
                                                                 const sint16* Val_array);
LOCAL_INLINE sint16 rba_IfxTCCommon_Prv_IntLkUpFixCur_s16_s16_Inl(sint16 Xin, sint16 N, const sint16* Val_array, 
                                                                  sint16 Offset, sint16 Shift);
LOCAL_INLINE uint16 rba_IfxTCCommon_Prv_IntLkUpFixCur_u16_u16_Inl(uint16 Xin, uint16 N, const uint16* Val_array, 
                                                                  uint16 Offset, uint16 Shift);
LOCAL_INLINE sint16 rba_IfxTCCommon_Prv_IpoCur_s16_Inl(const Ifx_DPResultU16_Type* const dpResult, 
                                                       const sint16* Val_array);
LOCAL_INLINE sint8 rba_IfxTCCommon_Prv_IpoCur_s8_Inl(const Ifx_DPResultU16_Type* const dpResult, 
                                                     const sint8* Val_array);
LOCAL_INLINE uint16 rba_IfxTCCommon_Prv_IpoCur_u16_Inl(const Ifx_DPResultU16_Type* const dpResult, 
                                                       const uint16* Val_array);
LOCAL_INLINE uint8 rba_IfxTCCommon_Prv_IpoCur_u8_Inl(const Ifx_DPResultU16_Type* const dpResult, 
                                                     const uint8* Val_array);
LOCAL_INLINE sint16 rba_IfxTCCommon_Prv_IpoMap_s16_Inl(const Ifx_DPResultU16_Type* const dpResultX, 
                                                       const Ifx_DPResultU16_Type* const dpResultY, 
                                                       uint16 num_value, const sint16* Val_array);
LOCAL_INLINE sint8 rba_IfxTCCommon_Prv_IpoMap_s8_Inl(const Ifx_DPResultU16_Type* const dpResultX, 
                                                     const Ifx_DPResultU16_Type* const dpResultY, 
                                                     uint16 num_value, const sint8* Val_array);
LOCAL_INLINE uint16 rba_IfxTCCommon_Prv_IpoMap_u16_Inl(const Ifx_DPResultU16_Type* const dpResultX, 
                                                       const Ifx_DPResultU16_Type* const dpResultY, 
                                                       uint16 num_value, const uint16* Val_array);
LOCAL_INLINE uint8 rba_IfxTCCommon_Prv_IpoMap_u8_Inl(const Ifx_DPResultU16_Type* const dpResultX, 
                                                     const Ifx_DPResultU16_Type* const dpResultY, 
                                                     uint16 num_value, const uint8* Val_array);

/*
 **********************************************************************************************************************
 * Implementations
**********************************************************************************************************************
 */
LOCAL_INLINE sint16 rba_IfxTCCommon_Prv_IntIpoCur_s16_s16_Inl(sint16 Xin, sint16 N, const sint16* X_array, 
                                                              const sint16 * Val_array)
{
    Ifx_DPResultU16_Type TmpSRes_st;
    Ifx_Prv_DPSearch_s16_Inl(&TmpSRes_st, Xin, N, X_array);

    return rba_IfxTCCommon_Prv_IpoCur_s16_Inl(&TmpSRes_st, Val_array);
}

/*********************************************************************************************************************/

LOCAL_INLINE sint16 rba_IfxTCCommon_Prv_IntIpoMap_s16s16_s16_Inl(sint16 Xin, sint16 Yin, sint16 Nx, sint16 Ny, 
                                                                 const sint16* X_array, const sint16* Y_array, 
                                                                 const sint16* Val_array)
{
    Ifx_DPResultU16_Type TmpSResX_st, TmpSResY_st;
    Ifx_Prv_DPSearch_s16_Inl(&TmpSResX_st, Xin, Nx, X_array);
    Ifx_Prv_DPSearch_s16_Inl(&TmpSResY_st, Yin, Ny, Y_array);

    return(rba_IfxTCCommon_Prv_IpoMap_s16_Inl(&TmpSResX_st, &TmpSResY_st, (uint16)Ny, Val_array));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint16 rba_IfxTCCommon_Prv_IntLkUpFixCur_s16_s16_Inl(sint16 Xin, sint16 N, const sint16* Val_array, 
                                                                  sint16 Offset, sint16 Shift)
{
    uint32  Num_u32    = (uint32) N;       /* for not interpreting as 32-bit signed    */
    sint32  Index_s32  = (sint32) Offset;
    sint32  Shift_s32  = (sint32) Shift;
    sint32  Xin_s32    = (sint32) Xin;
    sint32  Temp_s32;
    
    asm volatile (" sub     %[temp], %[Xin], %[Index]              # Xin - Offset            \n\
                    ge      %[Xin], %[Xin], %[Index]               # check Xin >= Offset     \n\
                    sel     %[Index],  %[Xin], %[temp], 0          # If yes, make index to 0 \n\
                    rsub    %[Shift]                               #  0 -Shift               \n\
                    sh      %[Index], %[Index], %[Shift]           #  Index >> Shift         \n\
                    add     %[Num],  %[Num], -1                    #  N - 1                  \n\
                    lt      %[Xin], %[Index], %[Num]               #  check Index < Num      \n\
                    sel     %[Index], %[Xin], %[Index], %[Num]     #  Choose Index or Num    \n\
                    ": [Num]"+d"(Num_u32), [Index]"+d"(Index_s32), [Xin] "+d" (Xin_s32),
                       [Shift] "+d"(Shift_s32), [temp]"=d"(Temp_s32));
                    
    /* MISRA RULE 9.1 VIOLATION: Val_array[Index_s32] is set in assembler code. */
    return (Val_array [Index_s32]);
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_IfxTCCommon_Prv_IntLkUpFixCur_u16_u16_Inl(uint16 Xin, uint16 N, const uint16* Val_array, 
                                                                  uint16 Offset, uint16 Shift)
{
    uint32  Num_u32    = (uint32) N;
    uint32  Index_u32  = (uint32) Offset;
    sint32  Shift_s32  = (sint32) Shift;
    uint32  Xin_u32    = (uint32) Xin;
    
    asm volatile (" subs.u  %[Index_u32], %[Xin_u32], %[Index_u32]             #  Xin - Offset       \n\
                    rsub    %[Shift_s32]                                       #  0 -Shift           \n\
                    sh      %[Index_u32], %[Index_u32], %[Shift_s32]           #  Index >> Shift     \n\
                    add     %[Num_u32],  %[Num_u32], -1                        #  N - 1              \n\
                    lt      %[Xin_u32], %[Index_u32], %[Num_u32]               #  check Index < Num  \n\
                    sel     %[Index_u32], %[Xin_u32], %[Index_u32], %[Num_u32] #  Choose Index or Num \n\
                    ": [Num_u32]"+d"(Num_u32), [Index_u32]"+d"(Index_u32), [Xin_u32] "+d" (Xin_u32),
                       [Shift_s32] "+d"(Shift_s32));
                       
    /* MISRA RULE 9.1 VIOLATION: Val_array[Index_u32] is set in assembler code. */
    return (Val_array [Index_u32]);
}

/*********************************************************************************************************************/

LOCAL_INLINE sint16 rba_IfxTCCommon_Prv_IpoCur_s16_Inl(const Ifx_DPResultU16_Type* const dpResult, const sint16* 
                                                       Val_array)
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
        asm volatile (" lt      %[temp], %[Result], %[V1]       # check for rising curve                      \n\
                        cadd    %[temp], %[temp],%[Ratio], 1    # compute Round off factor for rising curve   \n\
                        sub     %[V1], %[V1], %[Result]         # calculate y[n+1] - y[n]                     \n\
                        mul     %[temp], %[temp], %[V1]         # multiply Ratio with y[n+1] - y[n]           \n\
                        sh      %[V1], %[temp], -16             # unscale by 65536                            \n\
                        add     %[Result], %[Result], %[V1]     # obtain the interpolated value               \n\
                      " : [Result]"+&d"(Result_s32), [temp]"=&d"(Temp_u32), [V1]"+&d"(V1_s32)
                        : [Ratio]"d"(Ratio_u32) : );
    }
  
    /* MISRA RULE 9.1 VIOLATION: Result_s32 is set in assembler code. */
    return (sint16) Result_s32;
}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_IfxTCCommon_Prv_IpoCur_s8_Inl(const Ifx_DPResultU16_Type* const dpResult, const sint8* Val_array)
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
        asm volatile (" lt      %[temp], %[Result], %[V1]       # check for rising curve                      \n\
                        cadd    %[temp], %[temp],%[Ratio], 1    # compute Round off factor for rising curve   \n\
                        sub     %[V1], %[V1], %[Result]         # calculate y[n+1] - y[n]                     \n\
                        mul     %[temp], %[temp], %[V1]         # multiply Ratio with y[n+1] - y[n]           \n\
                        sh      %[V1], %[temp], -16             # unscale by 65536                            \n\
                        add     %[Result], %[Result], %[V1]     # obtain the interpolated value               \n\
                      " : [Result]"+&d"(Result_s32), [temp]"=&d"(Temp_u32), [V1]"+&d"(V1_s32)
                        : [Ratio]"d"(Ratio_u32) : );
    }
  
    /* MISRA RULE 9.1 VIOLATION: Result_s32 is set in assembler code. */
    return (sint8) Result_s32;
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_IfxTCCommon_Prv_IpoCur_u16_Inl(const Ifx_DPResultU16_Type* const dpResult, 
                                                       const uint16* Val_array)
{
    uint32 Ratio_u32;
    uint32 Result_u32;
    uint32 V1_u32;
    uint32 Temp1_u32;
    Ifx_DPResultU16_Type dpResultCopy;
    
    /* MR12 RULE 11.5 VIOLATION: Pointer to void to a pointer to object type is required. */
    Ifx_Prv_Copy32((void*)&dpResultCopy, (const void*)dpResult);
    Ratio_u32  = dpResultCopy.Ratio;
    Result_u32 = Val_array[dpResultCopy.Index];
    V1_u32     = Val_array[dpResultCopy.Index + 1];
    if (Ratio_u32 != 0uL) 
    {
      asm volatile ("                                                                                 \n\
                     lt      %[Temp1], %[Result], %[V1]           #  Check Result < V1                \n\
                     cadd    %[Temp1], %[Temp1], %[Ratio], 1      #  Round off factor                 \n\
                     sub     %[V1], %[V1], %[Result]              #  y[n+1] - y[n]                    \n\
                     mul     %[Temp1],  %[Temp1], %[V1]           # multiply Ratio with y[n+1] - y[n] \n\
                     sh      %[V1], %[Temp1], -16                 # unscale by 65536                  \n\
                     add     %[Result], %[Result], %[V1]          # interpolated value                \n\
                     ": [Result]"+&d"(Result_u32), [Temp1]"=&d"(Temp1_u32), [V1] "+&d" (V1_u32)
                      : [Ratio]"d"(Ratio_u32)); 
    }
    
    /* MISRA RULE 9.1 VIOLATION: Result_u32 is set in assembler code. */
    return (uint16) Result_u32;
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_IfxTCCommon_Prv_IpoCur_u8_Inl(const Ifx_DPResultU16_Type* const dpResult, const uint8* Val_array)
{
    uint32 Ratio_u32;
    uint32 Result_u32;
    uint32 V1_u32;
    uint32 Temp1_u32;
    Ifx_DPResultU16_Type dpResultCopy;

    /* MR12 RULE 11.5 VIOLATION: Pointer to void to a pointer to object type is required. */
    Ifx_Prv_Copy32((void*)&dpResultCopy, (const void*)dpResult);
    Ratio_u32  = dpResultCopy.Ratio;
    Result_u32 = Val_array[dpResultCopy.Index];
    V1_u32     = Val_array[dpResultCopy.Index + 1];
    if (Ratio_u32 != 0uL) 
    {
      asm volatile ("                                                                                \n\
                     lt      %[Temp1], %[Result], %[V1]          #  Check Result < V1                \n\
                     cadd    %[Temp1], %[Temp1], %[Ratio], 1     #  Round off factor                 \n\
                     sub     %[V1], %[V1], %[Result]             #  y[n+1] - y[n]                    \n\
                     mul     %[Temp1],  %[Temp1], %[V1]          # multiply Ratio with y[n+1] - y[n] \n\
                     sh      %[V1], %[Temp1], -16                # unscale by 65536                  \n\
                     add     %[Result], %[Result], %[V1]         # interpolated value                \n\
                     ": [Result]"+&d"(Result_u32), [Temp1]"=&d"(Temp1_u32), [V1] "+&d" (V1_u32)
                      : [Ratio]"d"(Ratio_u32)); 
    }
     
    /* MISRA RULE 9.1 VIOLATION: Result_u32 is set in assembler code. */
    return (uint8) Result_u32;
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE sint16 rba_IfxTCCommon_Prv_IpoMap_s16_Inl(const Ifx_DPResultU16_Type* const dpResultX, 
                                                       const Ifx_DPResultU16_Type* const dpResultY, uint16 num_value, 
                                                       const sint16* Val_array)
{
    Ifx_DPResultVarU16_Type_U  TmpX_u;
    Ifx_DPResultVarU16_Type_U  TmpY_u;
    sint16 TmpVal_s16[2];
    Ifx_DPResultU16_Type TmpSRes_st = { 0, 0 };

    asm volatile (" ld.w     %[TmpX], [%[dpResultX]] 0x0          # load Index and Ratio of dpResultX        \n\
                    ld.w     %[TmpY], [%[dpResultY]] 0x0          # load Index and Ratio of dpResultX        \n\
                    " : [TmpX]"=&d"(TmpX_u.Tmp_u32), [TmpY]"=&d"(TmpY_u.Tmp_u32) 
                    : [dpResultX]"a" (dpResultX), [dpResultY]"a" (dpResultY)
                    : "memory");
                    
    /* first fetch 2 virtual points on one X between two Y */
    /* MR12 RULE 9.1 VIOLATION: Variable is used in the asm statement */
    TmpVal_s16[0] = rba_IfxTCCommon_Prv_IpoCur_s16_Inl(&TmpY_u.Tmp_st, 
                                                       &Val_array[ (TmpX_u.Tmp_st.Index   * num_value)]);
    TmpVal_s16[1] = rba_IfxTCCommon_Prv_IpoCur_s16_Inl(&TmpY_u.Tmp_st, 
                                                       &Val_array[((TmpX_u.Tmp_st.Index+1) * num_value)]);
                                                       
    /* MR12 RULE 9.1 VIOLATION: Variable is used in the asm statement */
    TmpSRes_st.Ratio = TmpX_u.Tmp_st.Ratio;
    /* interpolate between the 2 virtual points and return result */
    return (rba_IfxTCCommon_Prv_IpoCur_s16_Inl(&TmpSRes_st, &TmpVal_s16[0]));
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE sint8 rba_IfxTCCommon_Prv_IpoMap_s8_Inl(const Ifx_DPResultU16_Type* const dpResultX, 
                                                     const Ifx_DPResultU16_Type* const dpResultY, uint16 num_value, 
                                                     const sint8* Val_array)
{
    Ifx_DPResultVarU16_Type_U  TmpX_u;
    Ifx_DPResultVarU16_Type_U  TmpY_u;
    sint8 TmpVal_s8[2];
    Ifx_DPResultU16_Type TmpSRes_st = { 0, 0 };

    asm volatile (" ld.w     %[TmpX], [%[dpResultX]] 0x0          # load Index and Ratio of dpResultX        \n\
                    ld.w     %[TmpY], [%[dpResultY]] 0x0          # load Index and Ratio of dpResultX        \n\
                  " : [TmpX]"=&d"(TmpX_u.Tmp_u32), [TmpY]"=&d"(TmpY_u.Tmp_u32) 
                    : [dpResultX]"a" (dpResultX), [dpResultY]"a" (dpResultY)
                    : "memory");
                    
    /* first fetch 2 virtual points on one X between two Y */
    /* MR12 RULE 9.1 VIOLATION: Variable is used in the asm statement */
    TmpVal_s8[0] = rba_IfxTCCommon_Prv_IpoCur_s8_Inl(&TmpY_u.Tmp_st, 
                                                       &Val_array[ (TmpX_u.Tmp_st.Index   * num_value)]);
    TmpVal_s8[1] = rba_IfxTCCommon_Prv_IpoCur_s8_Inl(&TmpY_u.Tmp_st, 
                                                       &Val_array[((TmpX_u.Tmp_st.Index+1) * num_value)]);
                                                       
    /* MR12 RULE 9.1 VIOLATION: Variable is used in the asm statement */
    TmpSRes_st.Ratio = TmpX_u.Tmp_st.Ratio;
    /* interpolate between the 2 virtual points and return result */
    return (rba_IfxTCCommon_Prv_IpoCur_s8_Inl(&TmpSRes_st, &TmpVal_s8[0]));
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE uint16 rba_IfxTCCommon_Prv_IpoMap_u16_Inl(const Ifx_DPResultU16_Type* const dpResultX, 
            const Ifx_DPResultU16_Type* const dpResultY, uint16 num_value, const uint16* Val_array)
{
    Ifx_DPResultVarU16_Type_U  TmpX_u;
    Ifx_DPResultVarU16_Type_U  TmpY_u;
    
    uint16 TmpVal_u16[2];
    Ifx_DPResultU16_Type TmpSRes_st = { 0, 0 };

    asm volatile (" ld.w     %[TmpX], [%[dpResultX]] 0x0          # load Index and Ratio of dpResultX        \n\
                    ld.w     %[TmpY], [%[dpResultY]] 0x0          # load Index and Ratio of dpResultX        \n\
                  " : [TmpX]"=&d"(TmpX_u.Tmp_u32), [TmpY]"=&d"(TmpY_u.Tmp_u32) 
                    : [dpResultX]"a" (dpResultX), [dpResultY]"a" (dpResultY)
                    : "memory");
                   
    /* first fetch 2 virtual points on one X between two Y */
    /* MR12 RULE 9.1 VIOLATION: Variable is used in the asm statement */
    TmpVal_u16[0] = rba_IfxTCCommon_Prv_IpoCur_u16_Inl(&TmpY_u.Tmp_st, 
                                                       &Val_array[ (TmpX_u.Tmp_st.Index   * num_value)]);
    TmpVal_u16[1] = rba_IfxTCCommon_Prv_IpoCur_u16_Inl(&TmpY_u.Tmp_st, 
                                                       &Val_array[((TmpX_u.Tmp_st.Index+1) * num_value)]);

    /* fill up auxillary search result */
    /* MR12 RULE 9.1 VIOLATION: Variable is used in the asm statement */
    TmpSRes_st.Ratio = TmpX_u.Tmp_st.Ratio;

    /* interpolate between the 2 virtual points and return result */
    return (rba_IfxTCCommon_Prv_IpoCur_u16_Inl(&TmpSRes_st, &TmpVal_u16[0]));
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Variable is used in the asm statement */
LOCAL_INLINE uint8 rba_IfxTCCommon_Prv_IpoMap_u8_Inl(const Ifx_DPResultU16_Type* const dpResultX, 
           const Ifx_DPResultU16_Type* const dpResultY, uint16 num_value, const uint8* Val_array)
{
    Ifx_DPResultVarU16_Type_U  TmpX_u;
    Ifx_DPResultVarU16_Type_U  TmpY_u;
    
    uint8 TmpVal_u8[2];
    Ifx_DPResultU16_Type TmpSRes_st = { 0, 0 };

    asm volatile (" ld.w     %[TmpX], [%[dpResultX]] 0x0          # load Index and Ratio of dpResultX        \n\
                    ld.w     %[TmpY], [%[dpResultY]] 0x0          # load Index and Ratio of dpResultX        \n\
                  " : [TmpX]"=&d"(TmpX_u.Tmp_u32), [TmpY]"=&d"(TmpY_u.Tmp_u32) 
                    : [dpResultX]"a" (dpResultX), [dpResultY]"a" (dpResultY)
                    : "memory");
                   
    /* first fetch 2 virtual points on one X between two Y */
    /* MR12 RULE 9.1 VIOLATION: Variable is used in the asm statement */
    TmpVal_u8[0] = rba_IfxTCCommon_Prv_IpoCur_u8_Inl(&TmpY_u.Tmp_st, 
                                                       &Val_array[ (TmpX_u.Tmp_st.Index   * num_value)]);
    TmpVal_u8[1] = rba_IfxTCCommon_Prv_IpoCur_u8_Inl(&TmpY_u.Tmp_st, 
                                                       &Val_array[((TmpX_u.Tmp_st.Index+1) * num_value)]);

    /* fill up auxillary search result */
    /* MR12 RULE 9.1 VIOLATION: Variable is used in the asm statement */
    TmpSRes_st.Ratio = TmpX_u.Tmp_st.Ratio;
    
    /* interpolate between the 2 virtual points and return result */
    return (rba_IfxTCCommon_Prv_IpoCur_u8_Inl(&TmpSRes_st, &TmpVal_u8[0]));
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
 * AR40.9.0.0; 0     28.01.2015 MRE1COB
 *   Ifx TCCommon Optimized services
 * 
 * AR40.8.0.0; 1     21.07.2014 MRE1COB
 *   Memory Clobber update
 * 
 * AR40.8.0.0; 0     18.07.2014 MRE1COB
 *   LabelChanges
 * 
 * AR40.5.0.1; 0     08.07.2013 MRE1COB
 *   correction for Errata 3567
 * 
 * AR40.5.0.0; 0     14.12.2012 VKA2FE
 *   Fixed Point In-terpolation Routines Library common TC specific 
 *   implementation
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:rba_IfxTCCommon_Ipo_Inl$
 **********************************************************************************************************************
</BASDKey>*/

/* RBA_IFXTCCOMMON_IPO_INL_H */
#endif


