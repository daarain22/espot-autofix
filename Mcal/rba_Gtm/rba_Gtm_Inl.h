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
</RBHead>*/

#ifndef RBA_GTM_INL_H
#define RBA_GTM_INL_H

LOCAL_INLINE uint32         rba_Gtm_GetTbuTs0(void);
LOCAL_INLINE Std_ReturnType rba_Gtm_PinIntr_ClrIrq(rba_Gtm_PinIntr_Id_ten const idPinIntr_cen);
LOCAL_INLINE Std_ReturnType rba_Gtm_PinIntr_EnblIrq(rba_Gtm_PinIntr_Id_ten const idPinIntr_cen);
LOCAL_INLINE Std_ReturnType rba_Gtm_PinIntr_DsblIrq(rba_Gtm_PinIntr_Id_ten const idPinIntr_cen);
LOCAL_INLINE uint16         rba_Gtm_CalcTimChAruAdr(uint8 numTim_u8, uint8 numCh_u8);
LOCAL_INLINE uint16         rba_Gtm_CalcFifoChAruAdr(uint8 numFifo_u8, uint8 numCh_u8);
LOCAL_INLINE uint16         rba_Gtm_CalcBrcDestAruAdr(uint8 numBrcDest_u8);
LOCAL_INLINE uint32         rba_Gtm_CalcAruRoundTripTime(void);

LOCAL_INLINE uint32 rba_Gtm_TbuTS0Ns2Ticks(uint32 tiNs_u32);
LOCAL_INLINE uint32 rba_Gtm_TbuTSx0Ns2Ticks(uint32 tiNs_u32);
LOCAL_INLINE uint32 rba_Gtm_TbuTS0Us2Ticks(uint32 tiUs_u32);
LOCAL_INLINE uint32 rba_Gtm_TbuTSx0Us2Ticks(uint32 tiUs_u32);
LOCAL_INLINE uint32 rba_Gtm_TbuTS0Ticks2Ns(uint32 numTicks_u32);
LOCAL_INLINE uint32 rba_Gtm_TbuTSx0Ticks2Ns(uint32 numTicks_u32);
LOCAL_INLINE uint32 rba_Gtm_TbuTS0Ticks2Us(uint32 numTicks_u32);
LOCAL_INLINE uint32 rba_Gtm_TbuTSx0Ticks2Us(uint32 numTicks_u32);
LOCAL_INLINE uint32 rba_Gtm_TbuTS0Ms2Ticks(uint32 tiUs_u32);
LOCAL_INLINE uint32 rba_Gtm_TbuTSx0Ms2Ticks(uint32 tiMs_u32);
LOCAL_INLINE uint32 rba_Gtm_TbuTS0Ticks2Ms(uint32 numTicks_u32);
LOCAL_INLINE uint32 rba_Gtm_TbuTSx0Ticks2Ms(uint32 numTicks_u32);

LOCAL_INLINE uint32 rba_Gtm_Tbu0Us2Ticks(uint32 tiUs_u32);
LOCAL_INLINE uint32 rba_Gtm_Tbu0Ms2Ticks(uint32 tiMs_u32);
LOCAL_INLINE uint32 rba_Gtm_Tbu0Ticks2Us(uint32 numTicks_u32);
LOCAL_INLINE uint32 rba_Gtm_Tbu0Ticks2Ms(uint32 numTicks_u32);
LOCAL_INLINE uint32 rba_Gtm_Clk0Ns2Ticks(uint32 tiNs_u32);
LOCAL_INLINE uint32 rba_Gtm_Clk0Us2Ticks(uint32 tiUs_u32);
LOCAL_INLINE uint32 rba_Gtm_Clk0Ticks2Us(uint32 numTicks_u32);
LOCAL_INLINE uint32 rba_Gtm_Clk0Ticks2Ns(uint32 numTicks_u32);
LOCAL_INLINE uint32 rba_Gtm_Clk1Ns2Ticks(uint32 tiNs_u32);
LOCAL_INLINE uint32 rba_Gtm_Clk1Us2Ticks(uint32 tiUs_u32);
LOCAL_INLINE uint32 rba_Gtm_Clk1Ticks2Us(uint32 numTicks_u32);
LOCAL_INLINE uint32 rba_Gtm_Clk1Ticks2Ns(uint32 numTicks_u32);
LOCAL_INLINE uint32 rba_Gtm_Clk2Us2Ticks(uint32 tiUs_u32);
LOCAL_INLINE uint32 rba_Gtm_Clk2Ticks2Us(uint32 numTicks_u32);

LOCAL_INLINE uint32 rba_Gtm_ExtractMcsWrSlotOfs(uint32 Var_u32);
LOCAL_INLINE uint32 rba_Gtm_ExtractMcsWrSlotAruAdr(uint32 Var_u32);


#define RBA_GTM_ARU_TIM_BASE_ADR    0x1u
#define RBA_GTM_ARU_F2A_BASE_ADR    0x51u
#define RBA_GTM_ARU_DPLL_BASE_ADR   0x39u
#define RBA_GTM_ARU_BRC_BASE_ADR    0x61u
#define RBA_GTM_ARU_MSC_BASE_ADR    0x77u
#define RBA_GTM_ARU_ATOM_BASE_ADR   0x11Fu

LOCAL_INLINE uint32 rba_Gtm_GetTbuTs0(void)
{
    // LOW_RES (i.e. MODE) == 0 means that it is clocked with 2,5 MHz
    // LOW_RES (i.e. MODE) == 1 means that it is clocked with 20 MHz, shifting is needed
#if (RBA_GTM_TBU0_MODE == 0)
    return (GTM.TBU_CH0_BASE & 0x00FFFFFF);
#else
    return ((GTM.TBU_CH0_BASE >> 3u) & 0x00FFFFFFu);
#endif
}

LOCAL_INLINE Std_ReturnType rba_Gtm_PinIntr_ClrIrq(rba_Gtm_PinIntr_Id_ten const idPinIntr_cen)
{
    // get TIM ID
    rba_Gtm_TimId_ten idTim_en = rba_Gtm_PinIntr_Lut_acen[idPinIntr_cen];
    // set TIM register
    return rba_Gtm_SetTimReg(idTim_en,
                             RBA_GTM_TIM_CH_IRQ_NOTIFY,
                             (0x1u << RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_NEWVAL_POS)
                            );
}

LOCAL_INLINE Std_ReturnType rba_Gtm_PinIntr_EnblIrq(rba_Gtm_PinIntr_Id_ten const idPinIntr_cen)
{
    // get TIM ID
    rba_Gtm_TimId_ten idTim_en = rba_Gtm_PinIntr_Lut_acen[idPinIntr_cen];
    // set TIM register
    return rba_Gtm_SetTimReg(idTim_en,
                             RBA_GTM_TIM_CH_IRQ_EN,
                             (0x1 << RBA_REG_GTM_TIMx_CHy_IRQ_EN_NEWVAL_IRQ_EN_POS)
                            );
}

LOCAL_INLINE Std_ReturnType rba_Gtm_PinIntr_DsblIrq(rba_Gtm_PinIntr_Id_ten const idPinIntr_cen)
{
    // get TIM ID
    rba_Gtm_TimId_ten idTim_en = rba_Gtm_PinIntr_Lut_acen[idPinIntr_cen];
    // set TIM register
    return rba_Gtm_SetTimReg(idTim_en, RBA_GTM_TIM_CH_IRQ_EN, 0x0);
}

LOCAL_INLINE uint16 rba_Gtm_CalcTimChAruAdr(uint8 numTim_u8, uint8 numCh_u8)
{
    return (uint16)((8u * numTim_u8) + numCh_u8 + RBA_GTM_ARU_TIM_BASE_ADR);
}

LOCAL_INLINE uint16 rba_Gtm_CalcFifoChAruAdr(uint8 numFifo_u8, uint8 numCh_u8)
{
    return (uint16)((8u * numFifo_u8) + numCh_u8 + RBA_GTM_ARU_F2A_BASE_ADR);
}

LOCAL_INLINE uint16 rba_Gtm_CalcBrcDestAruAdr(uint8 numBrcDest_u8)
{
    return (uint16)(numBrcDest_u8 + RBA_GTM_ARU_BRC_BASE_ADR);
}


/**
 ***************************************************************************************************
 * \brief Interface to calculate theoretical ARU round trip time.
 *
 * The ARU round trip time is dependent on the number of ARU participants and the GTM input clock
 * This function calculates the theoretical ARU round trip time based on the actual machine type.
 *
 * \param[in]       -
 *
 * \return       uint32  value of calcualted (theroretical) ARU round trip time in [ns], rounded up.
 *
 * \rb_example [Optional remove tag if not needed]
 * \code
 * void MyFunction(void)
 * {
 *     uint32 tiAruRttNs_u32;
 *
 *     tiAruRttNs_u32 = rba_Gtm_CalcAruRoundTripTime();
  *}
 * \endcode
 *
 ***************************************************************************************************
 */
LOCAL_INLINE uint32 rba_Gtm_CalcAruRoundTripTime(void)
{
    return (((1000 * RBA_GTM_ARU_RTT_FACTOR) + (RBA_GTM_SYSCLK_F_MHZ / 2)) / RBA_GTM_SYSCLK_F_MHZ);
}


/**************************************/
/*                TBU0                */
/**************************************/
#if (RBA_GTM_TBU0_MODE == 0)
#define RBA_GTM_TBUTS0_NS_2_TICKS(tiNs)                                                                                \
    (uint32)                                                                                                           \
    (((rba_Gtm_uint64)(tiNs) * (rba_Gtm_uint64)RBA_GTM_GCLK_F_MHZ) / (uint32)(1000 * RBA_GTM_TBU0_DIV))
#else
#define RBA_GTM_TBUTS0_NS_2_TICKS(tiNs)                                                                                \
    (uint32)                                                                                                           \
    (((rba_Gtm_uint64)(tiNs) * (rba_Gtm_uint64)RBA_GTM_GCLK_F_MHZ) / (uint32)(1000u * (RBA_GTM_TBU0_DIV << 3u)))
#endif

LOCAL_INLINE uint32 rba_Gtm_TbuTS0Ns2Ticks(uint32 tiNs_u32)
{
    //
    //                     tiNs_u32 * RBA_GTM_GCLK_F_MHZ
    //     numTicks_u32 = ----------------------------------------
    //                     1000     * (RBA_GTM_TBU0_DIV << 0 | 3)
    //
    return RBA_GTM_TBUTS0_NS_2_TICKS(tiNs_u32);
}


#define RBA_GTM_TBUTSX0_NS_2_TICKS(tiNs)                                                                               \
    (uint32)                                                                                                           \
    (((rba_Gtm_uint64)(tiNs) * (rba_Gtm_uint64)RBA_GTM_GCLK_F_MHZ) / (uint32)(1000 * RBA_GTM_TBU0_DIV))

LOCAL_INLINE uint32 rba_Gtm_TbuTSx0Ns2Ticks(uint32 tiNs_u32)
{
    //
    //                     tiNs_u32 * RBA_GTM_GCLK_F_MHZ
    //     numTicks_u32 = -------------------------------
    //                     1000     * RBA_GTM_TBU0_DIV
    //
    return RBA_GTM_TBUTSX0_NS_2_TICKS(tiNs_u32);
}


#if (RBA_GTM_TBU0_MODE == 0)
#define RBA_GTM_TBUTS0_US_2_TICKS(tiUs)                                                                                  \
    (uint32)                                                                                                             \
    (((((rba_Gtm_uint64)(tiUs) * (rba_Gtm_uint64)RBA_GTM_GCLK_F_MHZ) / (uint32)(RBA_GTM_TBU0_DIV)) >= 0xFFFFFFFFULL)     \
    ?                                                                                                                    \
    0xFFFFFFFFULL                                                                                                        \
    :                                                                                                                    \
    (((rba_Gtm_uint64)(tiUs) * (rba_Gtm_uint64)RBA_GTM_GCLK_F_MHZ) / (uint32)(RBA_GTM_TBU0_DIV)))
#else
#define RBA_GTM_TBUTS0_US_2_TICKS(tiUs)                                                                                   \
    (uint32)                                                                                                              \
    (((((rba_Gtm_uint64)(tiUs) * (rba_Gtm_uint64)RBA_GTM_GCLK_F_MHZ) / (uint32)(RBA_GTM_TBU0_DIV << 3)) >= 0xFFFFFFFFULL) \
    ?                                                                                                                     \
    0xFFFFFFFFULL                                                                                                         \
    :                                                                                                                     \
    (((rba_Gtm_uint64)(tiUs) * (rba_Gtm_uint64)RBA_GTM_GCLK_F_MHZ) / (uint32)(RBA_GTM_TBU0_DIV << 3)))
#endif

LOCAL_INLINE uint32 rba_Gtm_TbuTS0Us2Ticks(uint32 tiUs_u32)
{
    //
    //                     tiUs_u32 * RBA_GTM_GCLK_F_MHZ
    //     numTicks_u32 = -------------------------------
    //                         RBA_GTM_TBU0_DIV << 0 | 3
    //
    return RBA_GTM_TBUTS0_US_2_TICKS(tiUs_u32);
}


#define RBA_GTM_TBUTSX0_US_2_TICKS(tiUs)                                                                           \
    (uint32)                                                                                                       \
    (((((rba_Gtm_uint64)(tiUs) * (rba_Gtm_uint64)RBA_GTM_GCLK_F_MHZ) / (uint32)RBA_GTM_TBU0_DIV) >= 0xFFFFFFFFULL) \
    ?                                                                                                              \
    0xFFFFFFFFULL                                                                                                  \
    :                                                                                                              \
    (((rba_Gtm_uint64)(tiUs) * (rba_Gtm_uint64)RBA_GTM_GCLK_F_MHZ) / (uint32)RBA_GTM_TBU0_DIV))

LOCAL_INLINE uint32 rba_Gtm_TbuTSx0Us2Ticks(uint32 tiUs_u32)
{
    //
    //                     tiUs_u32 * RBA_GTM_GCLK_F_MHZ
    //     numTicks_u32 = -------------------------------
    //                           RBA_GTM_TBU0_DIV
    //
    return RBA_GTM_TBUTSX0_US_2_TICKS(tiUs_u32);
}


/* old interface */
LOCAL_INLINE uint32 rba_Gtm_Tbu0Us2Ticks(uint32 tiUs_u32)
{
    //
    //                     tiUs_u32 * RBA_GTM_GCLK_F_MHZ
    //     numTicks_u32 = -------------------------------
    //                           RBA_GTM_CLK1_DIV
    //
#if (RBA_GTM_TBU0_MODE == 0)
    rba_Gtm_uint64 numTicks_u64 =   ((rba_Gtm_uint64)tiUs_u32 * (rba_Gtm_uint64)RBA_GTM_GCLK_F_MHZ)
                                  / (uint32)RBA_GTM_CLK1_DIV;
#else
    rba_Gtm_uint64 numTicks_u64 =   ((rba_Gtm_uint64)tiUs_u32 * (rba_Gtm_uint64)RBA_GTM_GCLK_F_MHZ)
                                  / (uint32)(RBA_GTM_CLK1_DIV << 3u);
#endif
    // limit result to MAXUINT32
    if ( numTicks_u64 > 0xFFFFFFFFULL )
    {
        numTicks_u64 = 0xFFFFFFFFULL;
    }
    return (uint32)numTicks_u64;
}

#if (RBA_GTM_TBU0_MODE == 0)
#define RBA_GTM_TBUTS0_TICKS_2_NS(numTicks)                                                                     \
    (uint32)                                                                                                    \
    ((((rba_Gtm_uint64)(numTicks) * (rba_Gtm_uint64)RBA_GTM_TBU0_T_NS) >= 0xFFFFFFFFULL)                        \
    ?                                                                                                           \
    0xFFFFFFFFULL                                                                                               \
    :                                                                                                           \
    ((rba_Gtm_uint64)(numTicks) * (rba_Gtm_uint64)RBA_GTM_TBU0_T_NS) )
#else
#define RBA_GTM_TBUTS0_TICKS_2_NS(numTicks)                                                                     \
    (uint32)                                                                                                    \
    ((((rba_Gtm_uint64)(numTicks) * (rba_Gtm_uint64)(RBA_GTM_TBU0_T_NS << 3u)) >= 0xFFFFFFFFULL)                 \
    ?                                                                                                           \
    0xFFFFFFFFULL                                                                                               \
    :                                                                                                           \
    ((rba_Gtm_uint64)(numTicks) * (rba_Gtm_uint64)(RBA_GTM_TBU0_T_NS << 3u)) )
#endif
LOCAL_INLINE uint32 rba_Gtm_TbuTS0Ticks2Ns(uint32 numTicks_u32)
{
    //
    //     tiNs_u32 = numTicks_u32 * (RBA_GTM_TBU0_T_NS << 0 | 3)
    //
    return RBA_GTM_TBUTS0_TICKS_2_NS(numTicks_u32);
}

#define RBA_GTM_TBUTS0X_TICKS_2_NS(numTicks)                                                                   \
    (uint32)                                                                                                   \
    ((((rba_Gtm_uint64)(numTicks) * (rba_Gtm_uint64)RBA_GTM_TBU0_T_NS) >= 0xFFFFFFFFULL)                       \
    ?                                                                                                          \
    0xFFFFFFFFULL                                                                                              \
    :                                                                                                          \
    ((rba_Gtm_uint64)(numTicks) * (rba_Gtm_uint64)RBA_GTM_TBU0_T_NS) )
LOCAL_INLINE uint32 rba_Gtm_TbuTSx0Ticks2Ns(uint32 numTicks_u32)
{
    //
    //     tiNs_u32 = numTicks_u32 * RBA_GTM_TBU0_T_NS
    //
    return RBA_GTM_TBUTS0X_TICKS_2_NS(numTicks_u32);
}

#if (RBA_GTM_TBU0_MODE == 0)
#define RBA_GTM_TBUTS0_TICKS_2_US(numTicks) (((numTicks) * RBA_GTM_TBU0_DIV) / (RBA_GTM_GCLK_F_MHZ))
#else
#define RBA_GTM_TBUTS0_TICKS_2_US(numTicks) (((numTicks) * (RBA_GTM_TBU0_DIV << 3u)) / (RBA_GTM_GCLK_F_MHZ))
#endif
LOCAL_INLINE uint32 rba_Gtm_TbuTS0Ticks2Us(uint32 numTicks_u32)
{
    //
    //                 numTicks_u32 * (RBA_GTM_TBU0_DIV << 0 | 3)
    //     tiUs_u32 = --------------------------------------------
    //                            RBA_GTM_GCLK_F_MHZ
    //
    return RBA_GTM_TBUTS0_TICKS_2_US(numTicks_u32);
}

#define RBA_GTM_TBUTSX0_TICKS_2_US(numTicks_u32) (((numTicks_u32) * RBA_GTM_TBU0_DIV) / (RBA_GTM_GCLK_F_MHZ))
LOCAL_INLINE uint32 rba_Gtm_TbuTSx0Ticks2Us(uint32 numTicks_u32)
{
    //
    //                 numTicks_u32 * RBA_GTM_TBU0_DIV
    //     tiUs_u32 = ---------------------------------
    //                      RBA_GTM_GCLK_F_MHZ
    //
    return RBA_GTM_TBUTSX0_TICKS_2_US(numTicks_u32);
}

#if (RBA_GTM_TBU0_MODE == 0)
#define RBA_GTM_TBUTS0_MS_2_TICKS(tiMs)                                                                                      \
    (uint32)                                                                                                                 \
    (((((rba_Gtm_uint64)(tiMs) * (rba_Gtm_uint64)RBA_GTM_GCLK_F_MHZ * 1000u) / (uint32)(RBA_GTM_TBU0_DIV)) >= 0xFFFFFFFFULL) \
    ?                                                                                                                        \
    0xFFFFFFFFULL                                                                                                            \
    :                                                                                                                        \
    (((rba_Gtm_uint64)(tiMs) * (rba_Gtm_uint64)RBA_GTM_GCLK_F_MHZ * 1000u) / (uint32)(RBA_GTM_TBU0_DIV)))
#else
#define RBA_GTM_TBUTS0_MS_2_TICKS(tiMs)                                                                                            \
    (uint32)                                                                                                                       \
    (((((rba_Gtm_uint64)(tiMs) * (rba_Gtm_uint64)RBA_GTM_GCLK_F_MHZ * 1000u) / (uint32)(RBA_GTM_TBU0_DIV << 3u)) >= 0xFFFFFFFFULL) \
    ?                                                                                                                              \
    0xFFFFFFFFULL                                                                                                                  \
    :                                                                                                                              \
    (((rba_Gtm_uint64)(tiMs) * (rba_Gtm_uint64)RBA_GTM_GCLK_F_MHZ * 1000u) / (uint32)(RBA_GTM_TBU0_DIV << 3u)))
#endif
LOCAL_INLINE uint32 rba_Gtm_TbuTS0Ms2Ticks(uint32 tiUs_u32)
{
    return RBA_GTM_TBUTS0_MS_2_TICKS(tiUs_u32);
}

#define RBA_GTM_TBUTSX0_MS_2_TICKS(tiMs)                                                                                   \
    (uint32)                                                                                                               \
    (((((rba_Gtm_uint64)(tiMs) * (rba_Gtm_uint64)RBA_GTM_GCLK_F_MHZ * 1000u) / (uint32)RBA_GTM_TBU0_DIV) >= 0xFFFFFFFFULL) \
    ?                                                                                                                      \
    0xFFFFFFFFULL                                                                                                          \
    :                                                                                                                      \
    (((rba_Gtm_uint64)(tiMs) * (rba_Gtm_uint64)RBA_GTM_GCLK_F_MHZ * 1000u) / (uint32)RBA_GTM_TBU0_DIV))

LOCAL_INLINE uint32 rba_Gtm_TbuTSx0Ms2Ticks(uint32 tiMs_u32)
{
    //
    //                     tiMs_u32 * RBA_GTM_GCLK_F_MHZ * 1000
    //     numTicks_u32 = --------------------------------------
    //                               RBA_GTM_TBU0_DIV
    //
    return RBA_GTM_TBUTSX0_MS_2_TICKS(tiMs_u32);
}


#if (RBA_GTM_TBU0_MODE == 0)
#define RBA_GTM_TBUTS0_TICKS_2_MS(numTicks) (((numTicks) * RBA_GTM_CLK1_DIV) / (RBA_GTM_GCLK_F_MHZ * 1000u))
#else
#define RBA_GTM_TBUTS0_TICKS_2_MS(numTicks) (((numTicks) * (RBA_GTM_CLK1_DIV << 3u)) / (RBA_GTM_GCLK_F_MHZ * 1000u))
#endif
LOCAL_INLINE uint32 rba_Gtm_TbuTS0Ticks2Ms(uint32 numTicks_u32)
{
    //
    //                 numTicks_u32 * (RBA_GTM_CLK1_DIV << (0 | 3))
    //     tiUs_u32 = ----------------------------------------------
    //                         RBA_GTM_GCLK_F_MHZ * 1000
    //
    return RBA_GTM_TBUTS0_TICKS_2_MS(numTicks_u32);
}

#define RBA_GTM_TBUTSX0_TICKS_2_MS(numTicks) (((numTicks) * RBA_GTM_CLK1_DIV) / (RBA_GTM_GCLK_F_MHZ * 1000u))
LOCAL_INLINE uint32 rba_Gtm_TbuTSx0Ticks2Ms(uint32 numTicks_u32)
{
    //
    //                 numTicks_u32 * RBA_GTM_CLK1_DIV
    //     tiUs_u32 = ---------------------------------
    //                    RBA_GTM_GCLK_F_MHZ * 1000
    //
    return RBA_GTM_TBUTSX0_TICKS_2_MS(numTicks_u32);
}

// deprecated!
LOCAL_INLINE uint32 rba_Gtm_Tbu0Ms2Ticks(uint32 tiMs_u32)
{
    //
    //                     tiMs_u32 * RBA_GTM_GCLK_F_MHZ * 1000
    //     numTicks_u32 = --------------------------------------
    //                               RBA_GTM_CLK1_DIV
    //
#if (RBA_GTM_TBU0_MODE == 0)
    rba_Gtm_uint64 numTicks_u64 =   ((rba_Gtm_uint64)tiMs_u32 * (rba_Gtm_uint64)(RBA_GTM_GCLK_F_MHZ * 1000u))
                                  / (uint32)RBA_GTM_CLK1_DIV;
#else
    rba_Gtm_uint64 numTicks_u64 =   ((rba_Gtm_uint64)tiMs_u32 * (rba_Gtm_uint64)(RBA_GTM_GCLK_F_MHZ * 1000u))
                                  / (uint32)(RBA_GTM_CLK1_DIV << 3u);
#endif
    // limit result to MAXUINT32
    if ( numTicks_u64 > 0xFFFFFFFFULL )
    {
        numTicks_u64 = 0xFFFFFFFFULL;
    }
    return (uint32)numTicks_u64;
}
// deprecated!

// deprecated!
LOCAL_INLINE uint32 rba_Gtm_Tbu0Ticks2Us(uint32 numTicks_u32)
{
    //
    //                 numTicks_u32 * RBA_GTM_CLK1_DIV
    //     tiUs_u32 = ---------------------------------
    //                      RBA_GTM_GCLK_F_MHZ
    //
    uint32 tiUs_u32;
#if (RBA_GTM_TBU0_MODE == 0)
    tiUs_u32 = (numTicks_u32 * RBA_GTM_CLK1_DIV) / RBA_GTM_GCLK_F_MHZ;
#else
    tiUs_u32 = (numTicks_u32 * (RBA_GTM_CLK1_DIV << 3u)) / RBA_GTM_GCLK_F_MHZ;
#endif
    return tiUs_u32;
}
// deprecated!

// deprecated!
LOCAL_INLINE uint32 rba_Gtm_Tbu0Ticks2Ms(uint32 numTicks_u32)
{
    //
    //                 numTicks_u32 * RBA_GTM_CLK1_DIV
    //     tiUs_u32 = ---------------------------------
    //                    RBA_GTM_GCLK_F_MHZ * 1000
    //
    uint32 tiUs_u32;
#if (RBA_GTM_TBU0_MODE == 0)
    tiUs_u32 = (numTicks_u32 * RBA_GTM_CLK1_DIV) / (RBA_GTM_GCLK_F_MHZ * 1000u);
#else
    tiUs_u32 = (numTicks_u32 * (RBA_GTM_CLK1_DIV << 3u)) / (RBA_GTM_GCLK_F_MHZ * 1000u);
#endif
    return tiUs_u32;
}
// deprecated!

/**************************/
/*         CLK0           */
/**************************/
#ifdef RBA_GTM_CLK0_DIV
LOCAL_INLINE uint32 rba_Gtm_Clk0Ns2Ticks(uint32 tiNs_u32)
{
    //
    //                       tiNs_u32 + ((RBA_GTM_CLK0_T_NS + 1) / 2)
    //     numTicks_u32 = ----------------------------------------------
    //                                 RBA_GTM_CLK0_T_NS
    //
    uint32 numTicks_u32;
    numTicks_u32 = (tiNs_u32 + ((RBA_GTM_CLK0_T_NS + 1u) / 2u)) / RBA_GTM_CLK0_T_NS;
    return numTicks_u32;
}

LOCAL_INLINE uint32 rba_Gtm_Clk0Us2Ticks(uint32 tiUs_u32)
{
    //
    //                     tiUs_u32 * RBA_GTM_GCLK_F_MHZ
    //     numTicks_u32 = -------------------------------
    //                           RBA_GTM_CLK0_DIV
    //
    rba_Gtm_uint64 numTicks_u64 = ((rba_Gtm_uint64)tiUs_u32 * (rba_Gtm_uint64)RBA_GTM_GCLK_F_MHZ) / (uint32)RBA_GTM_CLK0_DIV;
    // limit result to MAXUINT32
    if ( numTicks_u64 > 0xFFFFFFFFULL )
    {
        numTicks_u64 = 0xFFFFFFFFULL;
    }
    return (uint32)numTicks_u64;
}

LOCAL_INLINE uint32 rba_Gtm_Clk0Ticks2Us(uint32 numTicks_u32)
{
    //
    //                 numTicks_u32 * RBA_GTM_CLK0_DIV
    //     tiUs_u32 = ---------------------------------
    //                      RBA_GTM_GCLK_F_MHZ
    //
    uint32 tiUs_u32;
    tiUs_u32 = (numTicks_u32 * RBA_GTM_CLK0_DIV) / RBA_GTM_GCLK_F_MHZ;
    return tiUs_u32;
}

LOCAL_INLINE uint32 rba_Gtm_Clk0Ticks2Ns(uint32 numTicks_u32)
{
    //
    //                 numTicks_u32 * RBA_GTM_CLK0_DIV * 1000
    //     tiNs_u32 = ----------------------------------------
    //                          RBA_GTM_GCLK_F_MHZ
    //
    uint32 tiNs_u32;
    tiNs_u32 = (numTicks_u32 * RBA_GTM_CLK0_DIV * 1000u) / RBA_GTM_GCLK_F_MHZ;
    return tiNs_u32;
}

#endif

/**************************/
/*         CLK1           */
/**************************/
#ifdef RBA_GTM_CLK1_DIV
LOCAL_INLINE uint32 rba_Gtm_Clk1Ns2Ticks(uint32 tiNs_u32)
{
    //
    //                       tiNs_u32 + ((RBA_GTM_CLK1_T_NS + 1) / 2)
    //     numTicks_u32 = ----------------------------------------------
    //                                 RBA_GTM_CLK1_T_NS
    //
    uint32 numTicks_u32;
    numTicks_u32 = (tiNs_u32 + ((RBA_GTM_CLK1_T_NS + 1u) / 2u)) / RBA_GTM_CLK1_T_NS;
    return numTicks_u32;
}

LOCAL_INLINE uint32 rba_Gtm_Clk1Us2Ticks(uint32 tiUs_u32)
{
    //
    //                     tiUs_u32 * RBA_GTM_GCLK_F_MHZ
    //     numTicks_u32 = -------------------------------
    //                           RBA_GTM_CLK1_DIV
    //
    rba_Gtm_uint64 numTicks_u64 =   ((rba_Gtm_uint64)tiUs_u32 * (rba_Gtm_uint64)RBA_GTM_GCLK_F_MHZ)
                                  / (uint32)RBA_GTM_CLK1_DIV;
    // limit result to MAXUINT32
    if ( numTicks_u64 > 0xFFFFFFFFuLL )
    {
        numTicks_u64 = 0xFFFFFFFFuLL;
    }
    return (uint32)numTicks_u64;
}

LOCAL_INLINE uint32 rba_Gtm_Clk1Ticks2Us(uint32 numTicks_u32)
{
    uint32 tiUs_u32;
    tiUs_u32 = (numTicks_u32 * RBA_GTM_CLK1_DIV) / RBA_GTM_GCLK_F_MHZ;
    return tiUs_u32;
}

LOCAL_INLINE uint32 rba_Gtm_Clk1Ticks2Ns(uint32 numTicks_u32)
{
    //
    //                 numTicks_u32 * RBA_GTM_CLK1_DIV * 1000
    //     tiNs_u32 = ----------------------------------------
    //                          RBA_GTM_GCLK_F_MHZ
    //
    uint32 tiNs_u32;

#if ((RBA_GTM_CLK1_DIV * 1000) % RBA_GTM_GCLK_F_MHZ == 0)
    /* Let preprocessor calculate a single integer value to multiply with so that
       intermediate result will not overflow 32 bits and no u64 typecast and costly
       uint64 calculation is needed. */
    tiNs_u32 = numTicks_u32 * ((RBA_GTM_CLK1_DIV * 1000u)/RBA_GTM_GCLK_F_MHZ);

#else
    tiNs_u32 = (uint32)((rba_Gtm_uint64)((rba_Gtm_uint64)numTicks_u32 * (rba_Gtm_uint64)(RBA_GTM_CLK1_DIV * 1000u))
                        / (uint32)RBA_GTM_GCLK_F_MHZ
                       );
#endif

    return tiNs_u32;
}

#endif

/**************************/
/*         CLK2           */
/**************************/
#ifdef RBA_GTM_CLK2_DIV
LOCAL_INLINE uint32 rba_Gtm_Clk2Us2Ticks(uint32 tiUs_u32)
{
    //
    //                     tiUs_u32 * RBA_GTM_GCLK_F_MHZ
    //     numTicks_u32 = -------------------------------
    //                           RBA_GTM_CLK2_DIV
    //
    rba_Gtm_uint64 numTicks_u64 =   ((rba_Gtm_uint64)tiUs_u32 * (rba_Gtm_uint64)RBA_GTM_GCLK_F_MHZ)
                                  / (uint32)RBA_GTM_CLK2_DIV;
    // limit result to MAXUINT32
    if ( numTicks_u64 > 0xFFFFFFFFULL )
    {
        numTicks_u64 = 0xFFFFFFFFULL;
    }
    return (uint32)numTicks_u64;
}

LOCAL_INLINE uint32 rba_Gtm_Clk2Ticks2Us(uint32 numTicks_u32)
{
    uint32 tiUs_u32;
    tiUs_u32 = (numTicks_u32 * RBA_GTM_CLK2_DIV) / RBA_GTM_GCLK_F_MHZ;
    return tiUs_u32;
}
#endif

/* decompose a MCA ARU_WRITE variable in its two contents:
 * - the MCS internal write slot index [0 .. 24]
 * - corresponding external MCS ARU address
 */
LOCAL_INLINE uint32 rba_Gtm_ExtractMcsWrSlotOfs(uint32 Var_u32)
{
    return (Var_u32 & 0x1Fu);
}

LOCAL_INLINE uint32 rba_Gtm_ExtractMcsWrSlotAruAdr(uint32 Var_u32)
{
    return (Var_u32 >> 5u);
}

/* RBA_GTM_INL_H */
#endif

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
