/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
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
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *
 *************************************************************************
</RBHead>*/

/*!
 * \rba_comp rba_IoExtCj135
 *  @{
 */

/**
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
 */

#include "rba_IoExtCj135.h"
#include "rba_IoExtCj135_Prv.h"

#ifdef RBA_IOEXTCJ135_DISCRETE_DIAG
/**
 **********************************************************************************************************************
 * local static variables
 **********************************************************************************************************************
 */
#define  RBA_IOEXTCJ135_START_SEC_VAR_CLEARED_32
#include RBA_IOEXTCJ135_MEMMAP_H

static VAR(uint32 volatile, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_CountEvalDisHtrStgOk_vu32;
static VAR(uint32 volatile, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_CtDisHtrStgDefTigger_vu32;
static VAR(uint32 volatile, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_CtDisHtrStgDefOutOfRng_vu32;
static VAR(uint32 volatile, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_CtDisHtrStg_ISR_vu32;
static VAR(uint32 volatile, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_CtDisHtrStgQueue_vu32;

#define  RBA_IOEXTCJ135_STOP_SEC_VAR_CLEARED_32
#include RBA_IOEXTCJ135_MEMMAP_H

#define  RBA_IOEXTCJ135_START_SEC_VAR_CLEARED_8
#include RBA_IOEXTCJ135_MEMMAP_H

static VAR(uint8 volatile, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_ctIrqTimeOut_vu8;

#define  RBA_IOEXTCJ135_STOP_SEC_VAR_CLEARED_8
#include RBA_IOEXTCJ135_MEMMAP_H
/**
 **********************************************************************************************************************
 * local static functions
 **********************************************************************************************************************
 */
#define  RBA_IOEXTCJ135_START_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H

static FUNC(rba_IoExtCj135_stDiaSig_ten, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_DiagGetSigPpty(const uint8 idxDev_cu8);
static FUNC(void, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_DiagHtrStgReqMeas( const uint8 idxDev_cu8);
static FUNC(void, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_DiagHtrStgEval(const uint8 idxDev_cu8);

#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H
/**
 **********************************************************************************************************************
 * INFO: Bit position for Error Info interfaces of devices - given by rba_IoDiagPs
 *
 *     updated since last call          (new data information is processed by rba_IoExtCj135_GetDiagInfo)
 *     |  test pulse since last call   (Test pulse information is processed by rba_IoExtCj135_GetDiagInfo)
 *     |  |  test pulse running
 *     |  |  |  test pulse requested
 *     |  |  |  |                                                  OL tested flag
 *     |  |  |  |                                                  |     SCG tested flag
 *     |  |  |  |                                                  |     |  SCB tested flag
 *     |  |  |  |                                                  |     |  |              OL error
 *     |  |  |  |                                                  |     |  |              |     SCG error
 *     |  |  |  |                                                  |     |  |              |     |  SCB error
 *     V  V  V  V                                                  V     V  V              V     V  V
 *    +--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+
 *    |  |  |  |  |0 |0 |0 |0 |0 |0 |0 |0 |0 |0 |0 |0 |0 |0 |0 |0 |  |0 |  |  |0 |0 |0 |0 |  |0 |  |  |
 *    +--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+
 *    |           |           |           |           |           |           |           |           |
 *     1F 1E 1D 1C     ..          ..               10.0F ..       0B 0A 09.08 07 06 05 04 03 02 01 00
 **********************************************************************************************************************
 */

#define  RBA_IOEXTCJ135_START_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H
/**
 **********************************************************************************************************************
 * This function is called by the rba_IoExtCj135_Htr_SetDuty.
 * The function:
 * - reads the signal timing on diagnosis input pin
 * - checks the read signal timing
 * - decides the diagnosis action depend on duty cycle history
 *
 * \param[in]    idxDev_cu8      Index of selected device
 *               tiPlsUs_cu32    Pulse duration to be programmed for next duty period
 * \return     - none
 **********************************************************************************************************************
 */
FUNC(void, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_DiagHtrStg( const uint8 idxDev_cu8
                                                          ,uint32 *    tiPlsUs_pu32
                                                         )
{
    Std_ReturnType valUnused_uo = E_OK;

    /* return value structure for ICU measurement */
    Icu_FullResult_t rba_IoExtCj135_DiagIn_Result_st;

    /* check if the diagnosis is configured for this device */
    if(rba_IoExtCj135_DisDiagSig_cauo[idxDev_cu8] < ICU_CFG_PB_NUMBER_OF_LOGIC_ICU_CHANNELS)
    {
        /* copy the signal property for previous programmed signal */
        rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stSigPptyLast_en =
            rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stSigPpty_en;

        /* calculate the signal property for last executed signal */
        rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stSigPpty_en = rba_IoExtCj135_DiagGetSigPpty(idxDev_cu8);

        /* evaluate last read result of diagnosis */
        rba_IoExtCj135_DiagHtrStgEval(idxDev_cu8);

        /* check output protection strategy flag (TRUE = switch of power stage in case of SCB) FALSE = do nothing */
        if(  (FALSE != rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stStgOutProtEn_b)
           &&(rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stDiaResult_en == RBA_IOEXTCJ135_DIA_SCB_E)
          )
        {
            /* switch off this power stage */
            rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stStgOff_b = TRUE;
        }

        /* check if new diagnosis information is available */
        if(  (rba_IoExtCj135_DisDiag_CallBack_cauo[idxDev_cu8].cdrvCallBack_cfp != NULL_PTR)
           &&(rba_IoExtCj135_TstBitSet_u8( (rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stDiagIrq_en)
                                          ,((uint8)RBA_IOEXTCJ135_DIA_IRQ_PROC_E | (uint8)RBA_IOEXTCJ135_DIA_IRQ_RDY_E)
                                         )
             )
          )
        {
            /* call driver diagnosis call back function. Here the collected diagnosis information
               of the discrete power stage is passed to the cj135 driver diagnosis function.
               This mechanism is identical to the callback functions what is/are executed from
               integrated power stage driver('s) */
            rba_IoExtCj135_DisDiag_CallBack_cauo[idxDev_cu8].cdrvCallBack_cfp();
        }

        /* check if a test pulse shall be executed */
        if(rba_IoExtCj135_TstPlsReq_aen[idxDev_cu8] == RBA_IOEXTCJ135_TSTPLS_SET_E)
        {
            /* check if the result from last measurement has been processed */
            if(rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stDiagIrq_en <= RBA_IOEXTCJ135_DIA_IRQ_PROC_E)
            {
                /* reset diagnosis request state */
                rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stDiagIrq_en = RBA_IOEXTCJ135_DIA_IRQ_RDY_E;
                /* for discrete diagnosis it is necessary to trigger two test pulse measurements */
                rba_IoExtCj135_TstPlsReq_aen[idxDev_cu8] = RBA_IOEXTCJ135_TSTPLS_REQ_E;
                /* show second request pending */
                rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].st2NdTestPulse_b = TRUE;
            }
            else
            {
                /* check if measurement is triggered */
                if(rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stDiagIrq_en > RBA_IOEXTCJ135_DIA_IRQ_DONE_E)
                {
                    /* set second request finished */
                    rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].st2NdTestPulse_b = FALSE;
                    /* since this is a Heater PWM synchronous process and the second test pulse is running
                       the test pulse state can be modified to be finished more fast */
                    rba_IoExtCj135_TstPlsReq_aen[idxDev_cu8] = RBA_IOEXTCJ135_TSTPLS_EXEC_E;
                }
            }

            /* switch on the power stage for test pulse */
            rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stStgOff_b = FALSE;
            /* request measure signal  */
            rba_IoExtCj135_DiagHtrStgReqMeas(idxDev_cu8);
        }
        else
        {
            /* read signal timing */
            valUnused_uo = rba_IoMcuIcu_Rb_GetFullSignalTimings( rba_IoExtCj135_DisDiagSig_cauo[idxDev_cu8]
                                                                ,&rba_IoExtCj135_DiagIn_Result_st
                                                               );

            /* check if the period counter has changed */
            if(   rba_IoExtCj135_DiagIn_Result_st.Icu_ctPeriod
               != (uint32)rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].ctIcuPer_u8
              )
            {
                /* change in period counter detected store period counter for next test cycle */
                rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].ctIcuPer_u8 =
                    (uint8)rba_IoExtCj135_DiagIn_Result_st.Icu_ctPeriod;

                /* change in period counter might be valid since a duty cycle is or was present */
                if(  ( rba_IoExtCj135_TstBitSet_u8( rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stSigPpty_en
                                                   ,RBA_IOEXTCJ135_DIA_SIG_OK_E
                                                  )
                     )
                   &&( rba_IoExtCj135_TstBitSet_u8( rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stSigPptyLast_en
                                                   ,RBA_IOEXTCJ135_DIA_SIG_OK_E
                                                  )
                     )
                  )
                {
                    /* calculate measured pulse duration for monitoring only */
                    rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].tiIcuPls_u32 =
                        ( rba_IoExtCj135_DiagIn_Result_st.Icu_tiPeriod - rba_IoExtCj135_DiagIn_Result_st.Icu_tiPulse);

                    /* now check length of measured pulse (tolerance is the test pulse length) */
                    if( (  (   rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].tiIcuPls_u32
                            > (  rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiHighUs_u32
                               - rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].tiTstPlsAct_u32
                              )
                           )
                         &&(   rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].tiIcuPls_u32
                            < (  rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiHighUs_u32
                               + rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].tiTstPlsIdle_u32
                              )
                           )
                        )
                      ||(  (   rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].tiIcuPls_u32
                            > (  rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiLastHighUs_u32
                               - rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].tiTstPlsAct_u32
                              )
                           )
                         &&(   rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].tiIcuPls_u32
                            < (  rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiLastHighUs_u32
                               + rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].tiTstPlsIdle_u32
                              )
                           )
                        )
                      )
                    {
                        /* signal seems to be OK set tested flags */
                        rba_IoExtCj135_CountEvalDisHtrStgOk_vu32 ++;

                        /* check if debounce counter can be reset (check number of good cycles) */
                        if(rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].ctHeal_u8 > 0)
                        {
                            /* decrement heal counter */
                            rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].ctHeal_u8 --;
                        }
                        else
                        {
                            /* check if the result from last measurement has been processed */
                            if(rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stDiagIrq_en <= RBA_IOEXTCJ135_DIA_IRQ_PROC_E)
                            {
                                /* reset diagnosis request state */
                                rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stDiagIrq_en = RBA_IOEXTCJ135_DIA_IRQ_RDY_E;
                            }
                        }
                    }
                    else /* measured pulse outside of limit */
                    {
                        /* try to measure signal  */
                        rba_IoExtCj135_DiagHtrStgReqMeas(idxDev_cu8);
                        /* signal outside of limits */
                        rba_IoExtCj135_CtDisHtrStgDefOutOfRng_vu32 ++;
                    }
                }
                else /* something went wrong */
                {
                    /* now check signal, change in period counter is not valid if no duty is/was present */
                    if(  (  (rba_IoExtCj135_TstBitSet_u8( rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stSigPpty_en
                                                         ,RBA_IOEXTCJ135_DIA_SIG_0_E
                                                        )
                            )
                          &&(rba_IoExtCj135_TstBitSet_u8( rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stSigPptyLast_en
                                                         ,RBA_IOEXTCJ135_DIA_SIG_0_E
                                                        )
                            )
                         )
                       ||(  (rba_IoExtCj135_TstBitSet_u8( rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stSigPpty_en
                                                         ,RBA_IOEXTCJ135_DIA_SIG_100_E
                                                        )
                            )
                          &&(rba_IoExtCj135_TstBitSet_u8( rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stSigPptyLast_en
                                                         ,RBA_IOEXTCJ135_DIA_SIG_100_E
                                                        )
                            )
                         )
                      )
                    {   /* signal change has been detected but static signal 0% or 100% was present */
                        /* try to measure signal  */
                        rba_IoExtCj135_DiagHtrStgReqMeas(idxDev_cu8);
                    }
                    else /* there is a pulse present but the signal is outside of the limits */
                    {
                        /* check if there is a possibility to test this signal */
                        if(  (  (rba_IoExtCj135_TstBitSet_u8( rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stSigPpty_en
                                                             ,RBA_IOEXTCJ135_DIA_SIG_OUT_MIN_E
                                                            )
                                )
                              &&(rba_IoExtCj135_TstBitSet_u8( rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stSigPptyLast_en
                                                             ,RBA_IOEXTCJ135_DIA_SIG_OUT_MIN_E
                                                            )
                                )
                             )
                           ||(  (rba_IoExtCj135_TstBitSet_u8( rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stSigPpty_en
                                                             ,RBA_IOEXTCJ135_DIA_SIG_OUT_MAX_E
                                                            )
                                )
                              &&(rba_IoExtCj135_TstBitSet_u8( rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stSigPptyLast_en
                                                             ,RBA_IOEXTCJ135_DIA_SIG_OUT_MAX_E
                                                            )
                                )
                             )
                          )
                        {
                            /* check if out signal test is enabled */
                            if(FALSE != rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stOutSigTst_b)
                            {
                                /* check cyclic diagnosis interval counter for the signal what is out of range */
                                if(rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].ctOutSigIvl_u16 == 0)
                                {
                                    /* try to measure signal with special trigger vale as trigger  */
                                    rba_IoExtCj135_DiagHtrStgReqMeas(idxDev_cu8);
                                }
                                else /* decrement cyclic diagnosis interval counter */
                                {
                                    rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].ctOutSigIvl_u16 --;
                                    /* check if the result from last measurement has been processed */
                                    if(   rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stDiagIrq_en
                                       <= RBA_IOEXTCJ135_DIA_IRQ_PROC_E
                                      )
                                    {
                                        /* reset diagnosis request state */
                                        rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stDiagIrq_en =
                                            RBA_IOEXTCJ135_DIA_IRQ_RDY_E;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            else /* no change in period counter */
            {
                /* check if the signal was present so pulses should have been seen */
                if(  (rba_IoExtCj135_TstBitSet_u8( rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stSigPpty_en
                                                  ,RBA_IOEXTCJ135_DIA_SIG_OK_E
                                                 )
                     )
                   &&(rba_IoExtCj135_TstBitSet_u8( rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stSigPptyLast_en
                                                  ,RBA_IOEXTCJ135_DIA_SIG_OK_E
                                                 )
                     )
                  )
                {
                    /* try to measure signal  */
                    rba_IoExtCj135_DiagHtrStgReqMeas(idxDev_cu8);
                }
                else
                {
                    /* now check signal, no change in period counter is valid if no duty is/was present */
                    if(  (rba_IoExtCj135_TstBitSet_u8( rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stSigPpty_en
                                                      ,RBA_IOEXTCJ135_DIA_SIG_0_E
                                                     )
                         )
                       ||(rba_IoExtCj135_TstBitSet_u8( rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stSigPptyLast_en
                                                      ,RBA_IOEXTCJ135_DIA_SIG_0_E
                                                     )
                         )
                      )
                    {
                        /* since the correct bit position ICU_PINSTATE_POS 0 is located to private header of ICU
                           the define BIT0 (1 << 0) is used here for extracting the Pin state/level */

                        /* check pin level (read from rba_IoMcuIcu_Rb) -> FALSE => OL or SCG */
                        if(rba_IoExtCj135_TstBitClr_u8( rba_IoExtCj135_DiagIn_Result_st.Icu_stSignal
                                                       ,RBA_IOEXTCJ135_ICU_PINSTATE_MSK
                                                      )
                          )
                        {
                            /* try to measure signal  */
                            rba_IoExtCj135_DiagHtrStgReqMeas(idxDev_cu8);
                        }
                        else
                        {
                            /* signal seems to be OK set tested flags */
                            rba_IoExtCj135_CountEvalDisHtrStgOk_vu32 ++;

                            /* check if debounce counter can be reset (check number of good cycles) */
                            if(rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].ctHeal_u8 > 0)
                            {
                                /* decrement heal counter */
                                rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].ctHeal_u8 --;
                            }
                            else
                            {
                                /* check if the result from last measurement has been processed */
                                if(rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stDiagIrq_en <= RBA_IOEXTCJ135_DIA_IRQ_PROC_E)
                                {
                                    /* reset diagnosis request state */
                                    rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stDiagIrq_en = RBA_IOEXTCJ135_DIA_IRQ_RDY_E;
                                }
                            }
                        }
                    }
                    else
                    {
                        /* check signal, no change in period counter is valid if no 100% duty is/was present */
                        if(  (rba_IoExtCj135_TstBitSet_u8( rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stSigPpty_en
                                                          ,RBA_IOEXTCJ135_DIA_SIG_100_E
                                                         )
                             )
                           ||(rba_IoExtCj135_TstBitSet_u8( rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stSigPptyLast_en
                                                          ,RBA_IOEXTCJ135_DIA_SIG_100_E
                                                         )
                             )
                          )
                        {
                            /* since the correct bit position ICU_PINSTATE_POS 0 is located to private header of ICU
                               the define BIT0 (1 << 0) is used here for extracting the Pin state/level */

                            /* check pin level (read from rba_IoMcuIcu_Rb) -> TRUE => SCB */
                            if(rba_IoExtCj135_TstBitSet_u8( rba_IoExtCj135_DiagIn_Result_st.Icu_stSignal
                                                           ,RBA_IOEXTCJ135_ICU_PINSTATE_MSK
                                                          )
                              )
                            {
                                /* Diagnosis input pin should be low, but it is high -> means SCB */
                                /* MR12 RULE 10.1,10.3 VIOLATION: cast to enum value is a confirmed operation in the SetBit Macro here */
                                rba_IoExtCj135_SetBit_u8( rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stDiaResult_en
                                                         ,RBA_IOEXTCJ135_DIA_SCB_E
                                                        );
                            }
                            else
                            {
                                /* signal seems to be OK set tested flags */
                                rba_IoExtCj135_CountEvalDisHtrStgOk_vu32 ++;

                                /* check if debounce counter can be reset (check number of good cycles) */
                                if(rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].ctHeal_u8 > 0)
                                {
                                    /* decrement heal counter */
                                    rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].ctHeal_u8 --;
                                }
                                else
                                {
                                    /* check if the result from last measurement has been processed */
                                    if(   rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stDiagIrq_en
                                       <= RBA_IOEXTCJ135_DIA_IRQ_PROC_E
                                      )
                                    {
                                        /* reset diagnosis request state */
                                        rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stDiagIrq_en =
                                            RBA_IOEXTCJ135_DIA_IRQ_RDY_E;
                                    }
                                }
                            }
                        }
                        else/* there is a pulse present but the signal is outside of the limits */
                        {
                            /* check if there is a possibility to test this signal */
                            if(  (  (rba_IoExtCj135_TstBitSet_u8( rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stSigPpty_en
                                                                 ,RBA_IOEXTCJ135_DIA_SIG_OUT_MIN_E
                                                                )
                                    )
                                  &&(rba_IoExtCj135_TstBitSet_u8( rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stSigPptyLast_en
                                                                 ,RBA_IOEXTCJ135_DIA_SIG_OUT_MIN_E
                                                                )
                                    )
                                 )
                               ||(  (rba_IoExtCj135_TstBitSet_u8( rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stSigPpty_en
                                                                 ,RBA_IOEXTCJ135_DIA_SIG_OUT_MAX_E
                                                                )
                                    )
                                  &&(rba_IoExtCj135_TstBitSet_u8( rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stSigPptyLast_en
                                                                 ,RBA_IOEXTCJ135_DIA_SIG_OUT_MAX_E
                                                                )
                                    )
                                 )
                              )
                            {
                                /* check if out signal test is enabled */
                                if(FALSE != rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stOutSigTst_b)
                                {
                                    /* check cyclic diagnosis interval counter for the signal what is out of range */
                                    if(rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].ctOutSigIvl_u16 == 0)
                                    {
                                        /* try to measure signal with special trigger vale as trigger  */
                                        rba_IoExtCj135_DiagHtrStgReqMeas(idxDev_cu8);
                                    }
                                    else /* decrement cyclic diagnosis interval counter */
                                    {
                                        rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].ctOutSigIvl_u16 --;
                                        /* check if the result from last measurement has been processed */
                                        if(   rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stDiagIrq_en
                                           <= RBA_IOEXTCJ135_DIA_IRQ_PROC_E
                                          )
                                        {
                                            /* reset diagnosis request state */
                                            rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stDiagIrq_en =
                                                RBA_IOEXTCJ135_DIA_IRQ_RDY_E;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }

        /* check if power stage is not switched off */
        if(FALSE != rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stStgOff_b)
        {
            /* set output duty to zero */
            *tiPlsUs_pu32 = 0;
        }
    }

    (void)valUnused_uo; /* Avoid unused variable warning */

} /*End of function*/
#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H

#define  RBA_IOEXTCJ135_START_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H
/**
 **********************************************************************************************************************
 * This function is called by the rba_IoExtCj135_Ctrl.
 *
 * The function evaluates the diagnosis requests and programs (if necessary) the IRQ for measurement of a Signal
 * Since the IRQ Signal parameters are known for one Single power stage, one Signal can be handled per Cycle only.
 * The index of the handled device is stored and the next cycle continues with the stored queue index + 1 or Dev0
 * This function is executed before the next programmed Duty/Pulse is executed from Sync PWM.
 *
 * \param[in]  - none
 * \return     - none
 **********************************************************************************************************************
 */
FUNC(void, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_DiagHtrExecQueue(void)
{
    const rba_IoExtCj135_Pb_tst * Pb_pcst     = rba_IoExtCj135_Pb_pcst;  /* pointer to post build variant */
    uint32 tiDiaActLtcy_u32                   = RBA_IOEXTCJ135_MIN_HIGH;
    uint32 tiDiaIdleLtcy_u32                  = RBA_IOEXTCJ135_MIN_LOW;
    uint32 tiDiaTrigPlsDly_u32                = 0;
    uint32 tiDiaTrigPlsDur_u32                = 0;
    rba_IoExtCj135_stDiaSig_ten   stDiaSig_en = RBA_IOEXTCJ135_DIA_SIG_UNKN_E;
    uint8                         numDev_u8   = Pb_pcst->numDev_cu8;
    volatile uint8                idxDev_vu8  = 0;
    Std_ReturnType valUnused_uo               = E_OK;

    /* for each device check if a measurement request is pending
       Start with last executed queue index and stop when a new request has been found */
    for(idxDev_vu8 = 0; idxDev_vu8 < numDev_u8; idxDev_vu8 ++)
    {
        /* check if a open line measurement is requested from last call, then the last calculated index needs to be
           called again -> skip new calculation of queue index */
        if(rba_IoExtCj135_stDiaBuf_ast[rba_IoExtCj135_ctQueueIdx_vu8].stDiagIrq_en != RBA_IOEXTCJ135_DIA_IRQ_OL_E)
        {
            /* calculate next queue index */
            if(rba_IoExtCj135_ctQueueIdx_vu8 < (numDev_u8-1))
            {
                /* store device index to queue index */
                rba_IoExtCj135_ctQueueIdx_vu8 ++;
            }
            else
            {
                /* store queue index = 0 (last- or first cycle of loop) */
                rba_IoExtCj135_ctQueueIdx_vu8 = 0;
            }
        }

        /* check if a diagnosis request is pending (in case of IRQ OL the request has been programmed already) */
        if(rba_IoExtCj135_stDiaBuf_ast[rba_IoExtCj135_ctQueueIdx_vu8].stDiagIrq_en > RBA_IOEXTCJ135_DIA_IRQ_OL_E)
        {
            /* increase queue counter for monitoring only */
            rba_IoExtCj135_CtDisHtrStgQueue_vu32 ++;

            /* calculate the signal property for last programmed signal */
            stDiaSig_en = rba_IoExtCj135_DiagGetSigPpty(rba_IoExtCj135_ctQueueIdx_vu8);

            /* check if diagnosis measurement request is pending */
            if(   rba_IoExtCj135_stDiaBuf_ast[rba_IoExtCj135_ctQueueIdx_vu8].stDiagIrq_en
               == RBA_IOEXTCJ135_DIA_IRQ_DIAREQ_E
              )
            {
                /* copy diagnosis signal property information for first IRQ measurement cycle (SCB or SCG) */
                rba_IoExtCj135_stDiaBuf_ast[rba_IoExtCj135_ctQueueIdx_vu8].stSigScbScgIrq_en = stDiaSig_en;
                /* set request for SCB (and SCG) measurement start with SCB
                  (the SCG request is set in Interrupt service routine at second measurement slope) */
                rba_IoExtCj135_stDiaBuf_ast[rba_IoExtCj135_ctQueueIdx_vu8].stDiagIrq_en = RBA_IOEXTCJ135_DIA_IRQ_SCB_E;
            }
            else
            {
                /* copy diagnosis signal property information for second IRQ measurement cycle */
                rba_IoExtCj135_stDiaBuf_ast[rba_IoExtCj135_ctQueueIdx_vu8].stSigOlIrq_en = stDiaSig_en;
            }

            /* check type of trigger signal */
            if(stDiaSig_en == RBA_IOEXTCJ135_DIA_SIG_OK_E)
            {
                /* check if diagnosis latency post build data set is present */
                if(Pb_pcst->tiDiaLtcy_cpcast != NULL_PTR)
                {
                    /* use diagnosis latency information threshold */
                    tiDiaActLtcy_u32  =
                        (uint32)Pb_pcst->tiDiaLtcy_cpcast[rba_IoExtCj135_ctQueueIdx_vu8].tiDiaActLtcy_cu16;

                    tiDiaIdleLtcy_u32 =
                        (uint32)Pb_pcst->tiDiaLtcy_cpcast[rba_IoExtCj135_ctQueueIdx_vu8].tiDiaIdleLtcy_cu16;
                }

                /* calculate trigger pulse delay */
                tiDiaTrigPlsDly_u32 = (uint32)rba_IoExtCj135_CfgHtr_ast[rba_IoExtCj135_ctQueueIdx_vu8].tiDlyUs_u16 +
                                          tiDiaActLtcy_u32;
                /* calculate trigger pulse length/duration */
                tiDiaTrigPlsDur_u32 = rba_IoExtCj135_CfgHtr_ast[rba_IoExtCj135_ctQueueIdx_vu8].tiPeriodUs_u32 -
                                          (  tiDiaTrigPlsDly_u32
                                           + (  rba_IoExtCj135_stDiaBuf_ast[rba_IoExtCj135_ctQueueIdx_vu8].tiTstPlsIdle_u32
                                              - tiDiaIdleLtcy_u32
                                             )
                                          );
            }
            else
            {
                /* calculate trigger pulse delay (tiDlyUs_u16 + 2 x testpules active time) */
                tiDiaTrigPlsDly_u32 =
                    (uint32)rba_IoExtCj135_CfgHtr_ast[rba_IoExtCj135_ctQueueIdx_vu8].tiDlyUs_u16 +
                    (rba_IoExtCj135_stDiaBuf_ast[rba_IoExtCj135_ctQueueIdx_vu8].tiTstPlsAct_u32 << (uint32)1);

                /* calculate trigger pulse length/duration
                  (period duration - (tiDiaTrigPlsDly_u32 + 2 x testpulse idle time)) */
                tiDiaTrigPlsDur_u32 =
                    (      rba_IoExtCj135_CfgHtr_ast[rba_IoExtCj135_ctQueueIdx_vu8].tiPeriodUs_u32
                     - (  (tiDiaTrigPlsDly_u32)
                        + (rba_IoExtCj135_stDiaBuf_ast[rba_IoExtCj135_ctQueueIdx_vu8].tiTstPlsIdle_u32 << (uint32)1)
                       )
                    );
            }

            /* set desired delay of IRQ trigger pulse */
            valUnused_uo = rba_Gtm_SyncPwm_SetChDly( rba_Gtm_SyncPwm_rba_IoExtCj135_HtrCtrl
                                                    ,rba_Gtm_SyncPwmOut_rba_IoExtCj135_DiagIsr
                                                    ,tiDiaTrigPlsDly_u32
                                                   );

            /* set desired length of IRQ trigger pulse */
            valUnused_uo = rba_Gtm_SyncPwm_SetChPls( rba_Gtm_SyncPwm_rba_IoExtCj135_HtrCtrl
                                                    ,rba_Gtm_SyncPwmOut_rba_IoExtCj135_DiagIsr
                                                    ,tiDiaTrigPlsDur_u32
                                                   );
            /* set IRQ Time out counter */
            rba_IoExtCj135_ctIrqTimeOut_vu8 = RBA_IOEXTCJ135_CT_DIAIRQ_TIMEOUT;

            /* enable measure interrupts */
            valUnused_uo = rba_Gtm_SyncPwm_EnblChNotif( rba_Gtm_SyncPwm_rba_IoExtCj135_HtrCtrl
                                                       ,rba_Gtm_SyncPwmOut_rba_IoExtCj135_DiagIsr
                                                       ,rba_Gtm_SyncPwm_ChNotif_Both_e
                                                      );
            /* Exit For loop */
            break;
        }
        /* check if diagnosis queue is empty */
        if(idxDev_vu8 == (numDev_u8-1))
        {
            /* set queue empty status = TRUE */
            rba_IoExtCj135_stQueueEmpty_b = TRUE;
        }
    }

    (void)valUnused_uo; /* Avoid unused variable warning */
}
#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H

#define  RBA_IOEXTCJ135_START_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H
/**
 **********************************************************************************************************************
 * This Function is called as Callback function replacement instead of xxxx_CdrvGetDiagInfo from integrated Power Stage
 * \param      - idSignal_u16     Signal ID
 *             - DiagInfo_pu32    Pointer to return value
 * \return     - Std_ReturnType
 **********************************************************************************************************************
 */
FUNC(Std_ReturnType, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_CdrvGetDiagInfo( rba_IoExtCj135_cdrv_idSignal_u16 idSignal_u16
                                                                         ,uint32 *DiagInfo_pu32
                                                                        )
{
    const rba_IoExtCj135_Pb_tst * Pb_pcst = rba_IoExtCj135_Pb_pcst;  /* pointer to post build variant */
    Std_ReturnType xRetVal_u8             = E_NOT_OK;

    /* Check for NULL pointer parameter */
    if(NULL_PTR != DiagInfo_pu32)
    {
        /* check if this is a valid signal */
        if(idSignal_u16 < Pb_pcst->numDev_cu8)
        {
            /* copy internal diagnosis result */
            *DiagInfo_pu32 |= (uint32)rba_IoExtCj135_stDiaBuf_ast[idSignal_u16].stDiaResult_en;
            /* store last diagnosis result for monitoring only */
            /* MR12 RULE 10.1,10.3 VIOLATION: cast to enum value is a confirmed operation in the SetBit Macro here */
            rba_IoExtCj135_SetBit_u8( rba_IoExtCj135_stDiaBuf_ast[idSignal_u16].stDiaResultLast_en
                                     ,rba_IoExtCj135_stDiaBuf_ast[idSignal_u16].stDiaResult_en
                                    );
            /* clear internal diagnosis result (no multiple access protection necessary) */
            rba_IoExtCj135_stDiaBuf_ast[idSignal_u16].stDiaResult_en = RBA_IOEXTCJ135_DIA_OK_E;
            /* return OK */
            xRetVal_u8 = E_OK;
        }
    }
    return(xRetVal_u8);
} /*End of function*/
#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H

#define  RBA_IOEXTCJ135_START_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H
/**
 **********************************************************************************************************************
 * This function is the interrupt service routine for measure the discrete power stage signal levels
 * In case a the signal timing at diagnosis input pin is not as expected
 * Then this interrupt function is called several times within the next period(s) to detect pin levels dependent
 * on Signal and Voltage divider.
 *
 * \param      - none
 * \return     - none
 **********************************************************************************************************************
 */
FUNC(void, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_DiagHtrStg_ISR(void)
{
    rba_IoSigDio_stSignal_ten stPin_en    = rba_IoSigDio_stIdle_e;
    uint32 atomRegValue_u32               = 0;
    Std_ReturnType valUnused_uo           = E_OK;

    /* counter for debugging only */
    rba_IoExtCj135_CtDisHtrStg_ISR_vu32 ++;

    /* to ensure correct phase check ATOM register for current pin level */
    valUnused_uo = rba_Gtm_GetAtomReg( rba_Gtm_Atom_rba_IoExtCj135_DiagIsr
                                      ,RBA_GTM_ATOM_CH_STAT
                                      ,&atomRegValue_u32
                                     );

    /* read pin level at diagnosis input pin (configured as input, no Pull Up) */
    valUnused_uo = rba_IoMcuDio_Get( rba_IoExtCj135_DisDiagSigRdDiagIn_cauo[rba_IoExtCj135_ctQueueIdx_vu8]
                                    ,&stPin_en
                                   );

    switch(rba_IoExtCj135_stDiaBuf_ast[rba_IoExtCj135_ctQueueIdx_vu8].stDiagIrq_en)
    {
        case RBA_IOEXTCJ135_DIA_IRQ_SCB_E:
        {
            /* check for correct ATOM pin state (depend on timing this is necessary since there can be extra events,
               what are not intend to read pin levels) */

            if(rba_IoExtCj135_TstBitClr_u32(atomRegValue_u32,((uint32)1 << RBA_REG_GTM_ATOMx_CHy_STAT_OL_POS)))
            {
                /* copy read pin status to buffer */
                rba_IoExtCj135_stDiaBuf_ast[rba_IoExtCj135_ctQueueIdx_vu8].st_RdPin_Scb_Irq_u8 = (uint8)stPin_en;
                /* switch IRQ state to Test pulse SCG test and do not modify the voltage divider */
                rba_IoExtCj135_stDiaBuf_ast[rba_IoExtCj135_ctQueueIdx_vu8].stDiagIrq_en = RBA_IOEXTCJ135_DIA_IRQ_SCG_E;
            }
            else /* ATOM pin state is not correct decrement time out counter */
            {
                if(rba_IoExtCj135_ctIrqTimeOut_vu8 != 0)
                {
                    /* decrement the IRQ Time out counter */
                    rba_IoExtCj135_ctIrqTimeOut_vu8 --;
                }
                else
                {
                    /* set IRQ state to fail */
                    rba_IoExtCj135_stDiaBuf_ast[rba_IoExtCj135_ctQueueIdx_vu8].stDiagIrq_en =
                        RBA_IOEXTCJ135_DIA_IRQ_FAIL_E;
                }
            }
        }
        break;

        case RBA_IOEXTCJ135_DIA_IRQ_SCG_E:
        {
            /* check for correct ATOM state (depend on timing this is necessary since there can be extra events,
               what are not intend to read pin levels) */

            if(rba_IoExtCj135_TstBitSet_u32(atomRegValue_u32,((uint32)1 << RBA_REG_GTM_ATOMx_CHy_STAT_OL_POS)))
            {
                /* copy read pin status to buffer */
                rba_IoExtCj135_stDiaBuf_ast[rba_IoExtCj135_ctQueueIdx_vu8].st_RdPin_Scg_Irq_u8 = (uint8)stPin_en;
                /* set interrupt to next end edge only (only Open Line detection) */
                valUnused_uo = rba_Gtm_SyncPwm_EnblChNotif( rba_Gtm_SyncPwm_rba_IoExtCj135_HtrCtrl
                                                           ,rba_Gtm_SyncPwmOut_rba_IoExtCj135_DiagIsr
                                                           ,rba_Gtm_SyncPwm_ChNotif_Pls_e
                                                          );
                /* switch voltage divider port OFF (configured as open Drain, no Pull Up) pin active = floating
                   (NOTE: even this is a open drain Pin, the state Active is correct to switch off the power stage) */
                valUnused_uo = rba_IoMcuDio_Set( rba_IoExtCj135_DisDiagSigVDivOut_cauo[rba_IoExtCj135_ctQueueIdx_vu8]
                                                ,rba_IoSigDio_stActive_e
                                               );
                /* set IRQ state to last measurement -> Open Line */
                rba_IoExtCj135_stDiaBuf_ast[rba_IoExtCj135_ctQueueIdx_vu8].stDiagIrq_en = RBA_IOEXTCJ135_DIA_IRQ_OL_E;
            }
            else /* ATOM pin state is not correct decrement time out counter */
            {
                if(rba_IoExtCj135_ctIrqTimeOut_vu8 != 0)
                {
                    /* decrement the IRQ Time out counter */
                    rba_IoExtCj135_ctIrqTimeOut_vu8 --;
                }
                else
                {
                    /* set IRQ state to fail */
                    rba_IoExtCj135_stDiaBuf_ast[rba_IoExtCj135_ctQueueIdx_vu8].stDiagIrq_en =
                        RBA_IOEXTCJ135_DIA_IRQ_FAIL_E;
                }
            }
        }
        break;

        case RBA_IOEXTCJ135_DIA_IRQ_OL_E:
        {
            /* check for correct ATOM state (depend on timing this is necessary since there can be extra events,
               what are not intend to read pin levels) */

            if(rba_IoExtCj135_TstBitSet_u32(atomRegValue_u32,((uint32)1 << RBA_REG_GTM_ATOMx_CHy_STAT_OL_POS)))
            {
                /* copy read pin status to buffer */
                rba_IoExtCj135_stDiaBuf_ast[rba_IoExtCj135_ctQueueIdx_vu8].st_RdPin_Ol_Irq_u8 = (uint8)stPin_en;

                /* switch voltage divider port ON (configured as open Drain, no Pull Up) pin idle = low
                   (NOTE: even this is a open drain Pin, the state Idle is correct to switch on the power stage) */
                valUnused_uo = rba_IoMcuDio_Set( rba_IoExtCj135_DisDiagSigVDivOut_cauo[rba_IoExtCj135_ctQueueIdx_vu8]
                                                ,rba_IoSigDio_stIdle_e
                                               );
                /* set IRQ state to done */
                rba_IoExtCj135_stDiaBuf_ast[rba_IoExtCj135_ctQueueIdx_vu8].stDiagIrq_en =
                    RBA_IOEXTCJ135_DIA_IRQ_DONE_E;
            }
            else /* ATOM pin state is not correct decrement time out counter */
            {
                if(rba_IoExtCj135_ctIrqTimeOut_vu8 != 0)
                {
                    /* decrement the IRQ Time out counter */
                    rba_IoExtCj135_ctIrqTimeOut_vu8 --;
                }
                else
                {
                    /* set IRQ state to fail */
                    rba_IoExtCj135_stDiaBuf_ast[rba_IoExtCj135_ctQueueIdx_vu8].stDiagIrq_en =
                        RBA_IOEXTCJ135_DIA_IRQ_FAIL_E;
                }
            }
        }
        break;

        default:
        {
            /* set IRQ state to fail */
            rba_IoExtCj135_stDiaBuf_ast[rba_IoExtCj135_ctQueueIdx_vu8].stDiagIrq_en = RBA_IOEXTCJ135_DIA_IRQ_FAIL_E;
        }
        break;
    }

    /* Due to runtime optimization this time out check is done here */
    if(rba_IoExtCj135_stDiaBuf_ast[rba_IoExtCj135_ctQueueIdx_vu8].stDiagIrq_en <= RBA_IOEXTCJ135_DIA_IRQ_DONE_E)
    {
        /* time out condition -> disable IRQ */
        /* set length of IRQ trigger pulse to zero */
        valUnused_uo = rba_Gtm_SyncPwm_SetChPls( rba_Gtm_SyncPwm_rba_IoExtCj135_HtrCtrl
                                                ,rba_Gtm_SyncPwmOut_rba_IoExtCj135_DiagIsr
                                                ,0
                                               );
        /* disable measure interrupts */
        valUnused_uo = rba_Gtm_SyncPwm_EnblChNotif( rba_Gtm_SyncPwm_rba_IoExtCj135_HtrCtrl
                                                   ,rba_Gtm_SyncPwmOut_rba_IoExtCj135_DiagIsr
                                                   ,rba_Gtm_SyncPwm_ChNotif_None_e
                                                  );
    }

    (void)valUnused_uo; /* Avoid unused variable warning */
}
#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H

#define  RBA_IOEXTCJ135_START_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H
/**
 **********************************************************************************************************************
 * This function is called by the rba_IoExtCj135_DiagHtrStg.and rba_IoExtCj135_DiagHtrExecQueue
 * The function evaluates the signal properties for the discrete power stages
 *
 * \param[in]    idxDev_cu8     Index of selected device
 * \return     - retVal_en      Signal property
 **********************************************************************************************************************
 */
static FUNC(rba_IoExtCj135_stDiaSig_ten, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_DiagGetSigPpty(const uint8 idxDev_cu8)
{
    /* read pulse duration what has been programmed */
    uint32 tiPlsUs_u32      = rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiHighUs_u32;
    /* read period duration what has been programmed */
    uint32 tiPeriodUs_u32   = rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiPeriodUs_u32;
    /* read minimum test pulse active time */
    uint32 tiTstPlsAct_u32  = rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].tiTstPlsAct_u32;
    /* read minimum test pulse idle time */
    uint32 tiTstPlsIdle_u32 = rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].tiTstPlsIdle_u32;

    /* return value */
    rba_IoExtCj135_stDiaSig_ten retVal_en = RBA_IOEXTCJ135_DIA_SIG_UNKN_E;

    /* check if duty was within desired testable limits */
    if(  ( tiPlsUs_u32                   >= tiTstPlsAct_u32)
       &&((tiPeriodUs_u32 - tiPlsUs_u32) >= tiTstPlsIdle_u32)
      )
    {
        retVal_en = RBA_IOEXTCJ135_DIA_SIG_OK_E;
    }
    else
    {
        /* check if pulse length duty = 0% */
        if(tiPlsUs_u32 == (uint32)0)
        {
            retVal_en = RBA_IOEXTCJ135_DIA_SIG_0_E;
        }
        else
        {
            /* check if pulse length duty = 100% */
            if(tiPlsUs_u32 == tiPeriodUs_u32)
            {
                retVal_en = RBA_IOEXTCJ135_DIA_SIG_100_E;
            }
            else
            {
                /* check if pulse is below minimum active test pulse time */
                if(tiPlsUs_u32 < tiTstPlsAct_u32)
                {
                    retVal_en = RBA_IOEXTCJ135_DIA_SIG_OUT_MIN_E;
                }
                else /* pulse is above maximum (pulse idle time is below minimum test pulse idle time) */
                {
                    retVal_en = RBA_IOEXTCJ135_DIA_SIG_OUT_MAX_E;
                }
            }
        }
    }
    /* return value */
    return(retVal_en);
}
#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H

#define  RBA_IOEXTCJ135_START_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H
/**
 **********************************************************************************************************************
 * This function is called by the rba_IoExtCj135_DiagHtrStg.
 * The function collects the diagnosis informations for the discrete power stages
 *
 * This function is responsible for:
 * - Handle diagnostic informations
 *
 * \param[in]    idxDev_cu8     Index of selected device
 * \return     - none
 **********************************************************************************************************************
 */
static FUNC(void, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_DiagHtrStgEval(const uint8 idxDev_cu8)
{
    /* check device specific information -> if diagnosis information is available */
    if(rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stDiagIrq_en == RBA_IOEXTCJ135_DIA_IRQ_DONE_E)
    {
        /* check for SCB (this check is valid if not Out Min or 0 % Duty is active only */
        if(  ((uint8)rba_IoSigDio_stActive_e == rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].st_RdPin_Scb_Irq_u8)
           &&(rba_IoExtCj135_TstBitClr_u8(  rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stSigScbScgIrq_en
                                          ,((uint8)RBA_IOEXTCJ135_DIA_SIG_0_E | (uint8)RBA_IOEXTCJ135_DIA_SIG_OUT_MIN_E)
                                         )
             )
          )
        {
            /* Diagnosis input pin should be low, but it is high -> means short circuit battery */
            /* MR12 RULE 10.1,10.3 VIOLATION: cast to enum value is a confirmed operation in the SetBit Macro here */
            rba_IoExtCj135_SetBit_u8( rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stDiaResult_en
                                     ,RBA_IOEXTCJ135_DIA_SCB_E
                                    );
        }
        else /* check for SCG / OL */
        {
            if((uint8)rba_IoSigDio_stIdle_e == rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].st_RdPin_Scg_Irq_u8)
            {
                /* SCG shows lo level so distinguish between OL and SCG */

                /* check for OL */
                if((uint8)rba_IoSigDio_stActive_e == rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].st_RdPin_Ol_Irq_u8)
                {
                    /* check for OL detection limits */
                    if(rba_IoExtCj135_TstBitClr_u8(  rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stSigOlIrq_en
                                                   ,(  (uint8)RBA_IOEXTCJ135_DIA_SIG_100_E
                                                     | (uint8)RBA_IOEXTCJ135_DIA_SIG_OUT_MAX_E
                                                    )
                                                  )
                      )
                    {
                        /* set diagnosis open line */
                        /* MR12 RULE 10.1,10.3 VIOLATION: cast to enum value is a confirmed operation in the SetBit Macro here */
                        rba_IoExtCj135_SetBit_u8( rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stDiaResult_en
                                                 ,RBA_IOEXTCJ135_DIA_OL_E
                                                );
                    }
                }
                else
                {
                    /* check for SCG signal detection limits */
                    if(rba_IoExtCj135_TstBitClr_u8(  rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stSigScbScgIrq_en
                                                   ,(  (uint8)RBA_IOEXTCJ135_DIA_SIG_100_E
                                                     | (uint8)RBA_IOEXTCJ135_DIA_SIG_OUT_MAX_E
                                                    )
                                                  )
                     )
                    {
                        /* set diagnosis short circuit ground */
                        /* MR12 RULE 10.1,10.3 VIOLATION: cast to enum value is a confirmed operation in the SetBit Macro here */
                        rba_IoExtCj135_SetBit_u8( rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stDiaResult_en
                                                 ,RBA_IOEXTCJ135_DIA_SCG_E
                                                );
                    }
                }
            }
            else /* SCG test shows high level so signal seems to be ok */
            {
                /* check for OK signal detection limits */
                if(rba_IoExtCj135_TstBitClr_u8(  rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stSigScbScgIrq_en
                                               ,(  (uint8)RBA_IOEXTCJ135_DIA_SIG_0_E
                                                 | (uint8)RBA_IOEXTCJ135_DIA_SIG_OUT_MIN_E
                                                )
                                              )
                 )
                {
                    /* set signal OK */
                    /* MR12 RULE 10.1,10.3 VIOLATION: cast to enum value is a confirmed operation in the SetBit Macro here */
                    rba_IoExtCj135_SetBit_u8( rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stDiaResult_en
                                             ,RBA_IOEXTCJ135_DIA_OK_E
                                            );
                }
            }
        }
        /* show signal has been processed */
        rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stDiagIrq_en = RBA_IOEXTCJ135_DIA_IRQ_PROC_E;
    }
}
#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H

#define  RBA_IOEXTCJ135_START_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H
/**
 **********************************************************************************************************************
 * This function is called by the rba_IoExtCj135_DiagHtrStg.
 * The function de-bounces the request for next measurement and sets a request to the diagnosis queue.
 *
 * \param[in]    idxDev_cu8        Index of selected device
 * \return     - none
 **********************************************************************************************************************
 */
static FUNC(void, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_DiagHtrStgReqMeas(const uint8 idxDev_cu8)
{
    const rba_IoExtCj135_Pb_tst * Pb_pcst = rba_IoExtCj135_Pb_pcst;  /* pointer to post build variant */

    /* something went wrong ? */
    if(rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stDiagIrq_en == RBA_IOEXTCJ135_DIA_IRQ_RDY_E)
    {
        /* check if diagnosis latency post build data set is present */
        if(Pb_pcst->tiDiaLtcy_cpcast != NULL_PTR)
        {
            /* set out of range signal interval counter. This counter is used for cyclic diagnosis in
               case the signal is out of range only */
            rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].ctOutSigIvl_u16 =
                Pb_pcst->tiDiaLtcy_cpcast[idxDev_cu8].ctDiaRty_cu16;
        }

        /* write request to diagnosis state (queue) */
        rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stDiagIrq_en = RBA_IOEXTCJ135_DIA_IRQ_DIAREQ_E;
        /* clear queue empty status */
        rba_IoExtCj135_stQueueEmpty_b = FALSE;
        /* increment measurement trigger counter */
        rba_IoExtCj135_CtDisHtrStgDefTigger_vu32 ++;
    }

    /* independent of debouncing set heal counter target value */
    rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].ctHeal_u8 = RBA_IOEXTCJ135_CT_HEAL;
}
#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H

/* #endif #if (RBA_IOEXTCJ135_MAX_NUM_DEV > 0) */
#endif

/*! @} */
