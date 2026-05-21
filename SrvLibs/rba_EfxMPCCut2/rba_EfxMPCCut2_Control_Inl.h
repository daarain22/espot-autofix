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
 * $Namespace_:\Comp\rba_EfxMPCCut2$
 * $Class_____:H$
 * $Name______:rba_EfxMPCCut2_Control_Inl$
 * $Variant___:AR40.10.0.0$
 * $Revision__:1$
 **********************************************************************************************************************
 </BASDKey>*/


#ifndef RBA_EFXMPCCUT2_CONTROL_INL_H
#define RBA_EFXMPCCUT2_CONTROL_INL_H


/*
 **********************************************************************************************************************
 *
 * List of services
 *
 * rba_EfxMPCCut2_Prv_Counter_u16_u16_Inl
 * rba_EfxMPCCut2_Prv_Counter_u32_u32_Inl
 * rba_EfxMPCCut2_Prv_Counter_u8_u8_Inl
 *
 **********************************************************************************************************************
 */

/*
 **********************************************************************************************************************
 * Prototypes
 **********************************************************************************************************************
 */

LOCAL_INLINE uint16 rba_EfxMPCCut2_Prv_Counter_u16_u16_Inl(uint16* CounterVal);
LOCAL_INLINE uint32 rba_EfxMPCCut2_Prv_Counter_u32_u32_Inl(uint32* CounterVal);
LOCAL_INLINE uint8 rba_EfxMPCCut2_Prv_Counter_u8_u8_Inl(uint8* CounterVal);
LOCAL_INLINE uint8 rba_EfxMPCCut2_Prv_Debounce_u8_u8_Inl(boolean X, Efx_DebounceState_Type* State,
                                                    Efx_DebounceParam_Type* Param, sint32 dT);

/*
 **********************************************************************************************************************
 * Implementations
 **********************************************************************************************************************
 */

/* MR12 RULE 8.13 VIOLATION: Identifier is used in the asm statement */
LOCAL_INLINE uint16 rba_EfxMPCCut2_Prv_Counter_u16_u16_Inl(uint16* CounterVal)
{
    #ifdef __PPC_SAT__
        *CounterVal = __builtin_vle_add_sat_uint16(*CounterVal, 0x1U);
    #else
        uint32 tmp_u32;
        
        asm volatile("  li          %[tmp], 0x1                 # load value 1                                  \n\
                        addhus      %[Val], %[Val], %[tmp]      # addition saturated to uint16 range            \n\
                     ": [Val] "+b"(*CounterVal), [tmp]"=&b"(tmp_u32) : : "xer" );
    #endif

    /* MISRA RULE 16.7 VIOLATION: The object CounterVal is modified within the assembler statement */
    return (*CounterVal);
}

/*********************************************************************************************************************/

/* MR12 RULE 8.13 VIOLATION: Identifier is used in the asm statement */
LOCAL_INLINE uint32 rba_EfxMPCCut2_Prv_Counter_u32_u32_Inl(uint32* CounterVal)
{
    #ifdef __PPC_SAT__
        *CounterVal = __builtin_vle_add_sat_uint32(*CounterVal, 0x1UL);
    #else
        uint32 tmp_u32;
        
        asm volatile("  li          %[tmp], 0x1                 # load value 1                                  \n\
                        addwus      %[Val], %[Val], %[tmp]      # addition saturated to uint32 range            \n\
                     ": [Val] "+b"(*CounterVal), [tmp]"=&b"(tmp_u32) : : "xer" );
    #endif
    
    /* MISRA RULE 16.7 VIOLATION: The object CounterVal is modified within the assembler statement */
    return (*CounterVal);
}

/*********************************************************************************************************************/

/* MR12 RULE 8.13 VIOLATION: Identifier is used in the asm statement */
LOCAL_INLINE uint8 rba_EfxMPCCut2_Prv_Counter_u8_u8_Inl(uint8* CounterVal)
{
    #ifdef __PPC_SAT__
        *CounterVal = __builtin_vle_add_sat_uint8(*CounterVal, 0x1);
    #else
        uint32 tmp_u32;
        
        asm volatile("  li          %[tmp], 0x1                 # load value 1                                  \n\
                        addbus      %[Val], %[Val], %[tmp]      # addition saturated to uint8 range             \n\
                     ": [Val] "+b"(*CounterVal), [tmp]"=&b"(tmp_u32) : : "xer" );
    #endif

    /* MISRA RULE 16.7 VIOLATION: The object CounterVal is modified within the assembler statement */
    return (*CounterVal);
}

/*********************************************************************************************************************/
/* MISRA RULE 16.7 VIOLATION: The interface is defined with present prototye within AUTOSAR specification */
/* MR12 RULE 8.13,2.7 VIOLATION: Identifier is used in the asm statement */
LOCAL_INLINE uint8 rba_EfxMPCCut2_Prv_Debounce_u8_u8_Inl(boolean X, Efx_DebounceState_Type* State,
                                            Efx_DebounceParam_Type* Param, sint32 dT)
{
    sint32 tmp_s32;
    uint32 XOld_u32, X_u32;
    sint32 TimeLH_s32 = (sint32) (Param->TimeLowHigh);
    sint32 TimeHL_s32 = (sint32) (Param->TimeHighLow);
    X_u32  = X ? 1uL : 0uL;
    XOld_u32   = State->XOld ? 1uL : 0uL;

    asm volatile("  cmpw        cr0, %[X], %[Xold]                  # compare X with Xold                \n\
                    li          %[tmp], 0x0                         # load value 0                       \n\
                    iseleq      %[Timer], %[tmp], %[Timer]          # x = Xold ? Timer = 0 : Timer       \n\
                    beq         L1F_%=                              # exit if equal                      \n\
                    cmpwi       cr0, %[X], 0                        # compare x with 0                   \n\
                    iseleq      %[TimeHL], %[TimeHL], %[TimeLH]     # x = 0 ? timerval = TimeHL : TimeLH \n\
                    mulli       %[TimeLH], %[TimeHL], 10000         # Val = timerval * 10000             \n\
                    addwss      %[TimeHL], %[Timer], %[dT]          # addition saturated to s32 range    \n\
                    cmpw        cr0, %[Timer], %[TimeLH]            # compare Timer with prev value      \n\
                    isellt      %[Xold], %[Xold], %[X]              # Timer < Val ? Xold  : X            \n\
                    isellt      %[Timer], %[TimeHL], %[tmp]         # Timer < Val ? Timer += dT : 0      \n\
        L1F_%=: ": [Xold] "+b" (XOld_u32), [Timer] "+b"(State->Timer),  [tmp]"=&b"(tmp_s32),
                 [TimeLH] "+b" (TimeLH_s32), [TimeHL] "+b" (TimeHL_s32): [X] "b" (X_u32), [dT] "b"(dT) : "cc", "xer" );

    State->XOld = (XOld_u32 > 0uL) ? TRUE : FALSE;
   /*MR12 RULE 10.3 VIOLATION: The prototype is based on AUTOSAR specification */
    return (State->XOld);
}

/*********************************************************************************************************************/


/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.10.0.0; 1     28.07.2015 NDI1COB
 *   updated for Misra 2012 warnings
 * 
 * AR40.10.0.0; 0     26.07.2015 NDI1COB
 *   Updated for MISRA 2012 warnings
 * 
 * AR40.9.1.0; 1     29.04.2015 NDI1COB
 *   comment updated
 * 
 * AR40.9.1.0; 0     29.04.2015 NDI1COB
 *   Hightec review findings correction
 * 
 * AR40.8.1.0; 0     25.08.2014 MRE1COB
 *   Debounce service added
 * 
 * AR40.8.0.0; 1     21.07.2014 MRE1COB
 *   reviewPoints updated
 * 
 * AR40.8.0.0; 0     18.07.2014 MRE1COB
 *   LabelChanges
 * 
 * AR40.7.0.0; 1     16.01.2014 MRE1COB
 *   Extra line removed
 * 
 * AR40.7.0.0; 0     07.01.2014 MRE1COB
 *   
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:rba_EfxMPCCut2_Control_Inl$
 **********************************************************************************************************************
</BASDKey>*/

/* RBA_EFXMPCCUT2_CONTROL_INL_H */
#endif
