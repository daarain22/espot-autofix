/*<RBHead>
 ***********************************************************************************************************************
 *                                                                                                                     *
 *                                                  ROBERT BOSCH GMBH                                                  *
 *                                                      STUTTGART                                                      *
 *                                                                                                                     *
 *                                    Alle Rechte vorbehalten - All rights reserved                                    *
 *                                                                                                                     *
 ***********************************************************************************************************************

 ***********************************************************************************************************************
 * Administrative information (automatically filled in by eASEE)
 ***********************************************************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 ***********************************************************************************************************************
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
 ***********************************************************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 ***********************************************************************************************************************
</RBHead>*/


/*
 ***********************************************************************************************************************
 * Includes
 ***********************************************************************************************************************
*/
/*!
 * \rba_comp rba_Amu_Isr
 *  @{
 */
#include "rba_Amu.h"
#include "rba_Amu_Isr.h"
#include "Mcu_Cfg_Machine.h"

#if (RBA_AMU_CFG_USED == STD_ON)
#include "Mfl.h"
#include "rba_Amu_Prv_Types.h"
#include "rba_Amu_Dma.h"

#include RBA_REG_AMU_H

#if (RBA_AMU_CFG_DEV_ERROR_DETECT == STD_ON)
#include "Det.h"
#endif
#include "rba_Amu_Queue.h"

#define RBA_AMU_START_SCTN_CODE_FAST
#include "rba_Amu_MemMap.h"


#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
#include "rba_Amu_Ifx_Prv.h"
#else
#include "rba_Amu_Jdp_Prv.h"
#endif


/*
 ***********************************************************************************************************************
 * Functions
 ***********************************************************************************************************************
*/


#if (RBA_AMU_CFG_INTERRUPT_MODE == STD_ON)


/*!
 ***********************************************************************************************************************
 * \brief ISR called from calculation complete interrupt
 * \note This must not be called from application !
 *
 * This function calls rba_Amu_PrvScheduleHwUnit() to start a new calculation
 *
 * \note Will only be available if the configuration parameter "Interrupt Mode" is set to true
 *
 * \param[in]   idxHwUnit_en  Hardware Unit signaling calculation completed event
 *
 ***********************************************************************************************************************
 */
static void rba_Amu_CalcHandlerISR(uint8 idxHwUnit_en)
{

    rba_Amu_Prv_xHwUnit_tst     *xHwUnit_pst;
    rba_Amu_Prv_QueueEntry_tst  *xQueueEntry_pst;
    rba_Amu_Prv_Model_tst       *xModel_pst;
    rba_Amu_Prv_ModelCalc_tst   *xModelCalc_pst;
#if (RBA_AMU_CFG_DEV_CALC_TIME_MEASUREMENT == STD_ON)
    uint32 tiStartEndCalculation_u32 = Mcu_Rb_GetSysTicks();
    uint32 tiCalcHandlerISRDifference_u32;
#endif

    /* get pointer to HW unit data structure */
    xHwUnit_pst = &rba_Amu_Prv_xHwUnit_ast[idxHwUnit_en];

#if (RBA_AMU_CFG_DEV_CALC_TIME_MEASUREMENT == STD_ON)
     xHwUnit_pst->cntInterrupts++;
#endif

    SchM_Enter_Amu_Driver();

    /* get the model calculation entry */
    xModelCalc_pst = rba_Amu_Prv_xHwUnit_ast[idxHwUnit_en].xModelCalc_pst;

    /* check if this calculation has not been cancelled (rba_Amu_Cancel) */
    if( xModelCalc_pst != NULL_PTR )
    {
        xQueueEntry_pst = &xModelCalc_pst->QueueEntry_st;

#if (RBA_AMU_CFG_DEV_CALC_TIME_MEASUREMENT == STD_ON)
        /*increment number of successully performed calculations*/
        xQueueEntry_pst->cntCalculations++;
#endif

        /* reset the calc running flag, to be able to query if a model is calculation on a hardware */
        xQueueEntry_pst->calcRunning_b = FALSE;

 #if (RBA_AMU_CFG_DEV_ERROR_DETECT == STD_ON)
        if (idxHwUnit_en >= RBA_AMU_ABS_MAX_HWUNIT)
        {
            (void)Det_ReportError( RBA_AMU_MODULE_ID,
                                   RBA_AMU_INSTANCE_ID,
                                   RBA_AMU_APIID_CALCHANDLERISR,
                                   RBA_AMU_E_INVALID_HW_UNIT_E);

        }
        if (xHwUnit_pst->Amu_HwUnitState_en != RBA_AMU_HWUNIT_CALCULATING)
        {
            (void)Det_ReportError( RBA_AMU_MODULE_ID,
                                   RBA_AMU_INSTANCE_ID,
                                   RBA_AMU_APIID_CALCHANDLERISR,
                                   RBA_AMU_E_PARAM_POINTER);
        }
        if (xModelCalc_pst == NULL_PTR)
        {
            (void)Det_ReportError( RBA_AMU_MODULE_ID,
                                   RBA_AMU_INSTANCE_ID,
                                   RBA_AMU_APIID_CALCHANDLERISR,
                                   RBA_AMU_E_PARAM_POINTER);
        }
#endif



       xModel_pst = xQueueEntry_pst->xAmu_Model_cpst;

        if(
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
              /* if the calculations has been stopped an interrupt is triggered and the Enable Bit is set  */
              /* in this case the result is NAN. Use the calculation result only when the calculation is finished */
              ( (AMU[idxHwUnit_en].CTRL0 & 4UL) == 4UL )  &&
#endif
              (xModel_pst != NULL_PTR) &&
              (xModelCalc_pst != NULL_PTR) )
        {
            rba_Amu_PrvHandleResult(idxHwUnit_en, xModel_pst, xModelCalc_pst, xHwUnit_pst);
        }
    #if (RBA_AMU_CFG_DEV_ERROR_DETECT == STD_ON)
        else
        {
            (void)Det_ReportError( RBA_AMU_MODULE_ID,
                                   RBA_AMU_INSTANCE_ID,
                                   RBA_AMU_APIID_CALCHANDLERISR,
                                   RBA_AMU_E_PARAM_POINTER);
        }
    #endif

    #if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

        /*clear flag which signaled, the ALU has successfully completed an error free calculation */
        AMU[idxHwUnit_en].SEIRCH |= (1uL << RBA_REG_AMU2_SEIRCH0_DNIRQ_POS);

        /*clear alu N Crossing Interrupt Request*/
        AMU[idxHwUnit_en].SEIRCH |= (1uL << RBA_REG_AMU2_SEIRCH0_NCIRQ_POS);

        /*clear alu OVerflow Interrupt Request*/
        AMU[idxHwUnit_en].SEIRCH |= (1uL << RBA_REG_AMU2_SEIRCH0_OVIRQ_POS);

        /*clear alu ERror Interrupt Request*/
        AMU[idxHwUnit_en].SEIRCH |= (1uL << RBA_REG_AMU2_SEIRCH0_AEIRQ_POS);

        /*clear ADma Interrupt Request*/
        AMU[idxHwUnit_en].SEIRCH |= (1uL << RBA_REG_AMU2_SEIRCH0_ADIRQ_POS);

    #endif
        rba_Amu_Prv_ScheduleHwUnit();



    }

    SchM_Exit_Amu_Driver();

#if (RBA_AMU_CFG_DEV_CALC_TIME_MEASUREMENT == STD_ON)
    tiCalcHandlerISRDifference_u32 = MCU_RB_TICKS_TO_US((uint32) (Mcu_Rb_GetSysTicks() -  tiStartEndCalculation_u32)) ;

    if( tiCalcHandlerISRDifference_u32 > xHwUnit_pst->ti_ISR_RuntimeMax_u32 )
    {
        xHwUnit_pst->ti_ISR_RuntimeMax_u32 = tiCalcHandlerISRDifference_u32;
    }
    if( tiCalcHandlerISRDifference_u32 < xHwUnit_pst->ti_ISR_RuntimeMin_u32 )
    {
        xHwUnit_pst->ti_ISR_RuntimeMin_u32 = tiCalcHandlerISRDifference_u32;
    }
    xHwUnit_pst->ti_ISR_CurrentCalculation_u32 = tiCalcHandlerISRDifference_u32;
#endif

}


/*!
 ***********************************************************************************************************************
 * \brief  ISR called from error Interrupts in the event of an error.
 * \note This must not be called from application !
 *
 * \param[in]   idxHwUnit_en  Hardware Unit signaling error event
 *
 * \note Will only be available if the configuration parameter "Interrupt Mode" is set to true
 *
 ***********************************************************************************************************************
 */
static void rba_Amu_ErrorHandlerISR(uint8 idxHwUnit_en)
{
    uint8                       idxSubmodelCalculated_u8;
    rba_Amu_Prv_QueueEntry_tst      *xQueueEntry_pst;
    rba_Amu_Prv_ModelCalc_tst  *xModelCalc_pst;
    uint32                      amuErrSr_u32;
    rba_Amu_Prv_Model_tst           *xAmu_Model_cpst;
    rba_Amu_Prv_ResultBuffer_tst*xResult_cpst;

#if (RBA_AMU_CFG_DEV_ERROR_DETECT == STD_ON)
    if (idxHwUnit_en >= RBA_AMU_ABS_MAX_HWUNIT)
    {
        (void)Det_ReportError( RBA_AMU_MODULE_ID,
                               RBA_AMU_INSTANCE_ID,
                               RBA_AMU_APIID_ERRORHANDLERISR,
                               RBA_AMU_E_INVALID_HW_UNIT_E);
    }
    if (rba_Amu_Prv_xHwUnit_ast[idxHwUnit_en].Amu_HwUnitState_en != RBA_AMU_HWUNIT_CALCULATING)
    {
        (void)Det_ReportError( RBA_AMU_MODULE_ID,
                               RBA_AMU_INSTANCE_ID,
                               RBA_AMU_APIID_ERRORHANDLERISR,
                               RBA_AMU_E_PARAM_POINTER);
    }
#endif

    RBA_AMU_ERRSR( idxHwUnit_en, amuErrSr_u32)

    xModelCalc_pst = rba_Amu_Prv_xHwUnit_ast[idxHwUnit_en].xModelCalc_pst;
    xQueueEntry_pst = &xModelCalc_pst->QueueEntry_st;

    xQueueEntry_pst->calcRunning_b = FALSE;

    xAmu_Model_cpst =  xQueueEntry_pst->xAmu_Model_cpst;

    if( xAmu_Model_cpst != NULL_PTR )
    {
        idxSubmodelCalculated_u8 = rba_Amu_Prv_xHwUnit_ast[idxHwUnit_en].currentCalculatingSubmodel_u8;

        xResult_cpst = &xModelCalc_pst->Results_ast[idxSubmodelCalculated_u8];
        xResult_cpst->SubModelResultType = RBA_AMU_SUB_MODEL_FAILED;

        xResult_cpst->amuErrSr_u32 = amuErrSr_u32;

        rba_Amu_Prv_xHwUnit_ast[idxHwUnit_en].xModelCalc_pst                        = NULL_PTR;
        rba_Amu_Prv_xHwUnit_ast[idxHwUnit_en].Amu_HwUnitState_en                    = RBA_AMU_HWUNIT_AVAILABLE;
        rba_Amu_Prv_xHwUnit_ast[idxHwUnit_en].currentCalculatingSubmodel_u8         = 0;

        xQueueEntry_pst->calculationResultState_tst = AMU_NOT_OK_E;


#if (RBA_AMU_CFG_DEV_ERROR_DETECT == STD_ON)
        rba_Amu_PrvErrorHandling( xResult_cpst, AMU_CALCERROR_E );
#endif

        if( xModelCalc_pst->gradCalcActive_b == TRUE)
        {
            rba_Amu_Prv_GradCalculationStateMachine( xAmu_Model_cpst, xModelCalc_pst );
        }
        else
        {
            xModelCalc_pst->ModelCalcState_en    = RBA_AMU_MODEL_CALC_FINISHED;
        }
    }

#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
    /*clear amu OVerflow Interrupt ConFiGuration */
    /*clear amu ERror Interrupt request ConFiGuration */
    /*clear amu DoNe Interrupt request configuration */
    AMU[idxHwUnit_en].CCR1CH &= ~((1uL << RBA_REG_AMU2_CCR1CH0_OVICFG_POS) |
                                  (1uL << RBA_REG_AMU2_CCR1CH0_AEICFG_POS) |
                                  (1uL << RBA_REG_AMU2_CCR1CH0_DNICFG_POS));

    /*clear flag which signaled, the ALU has detected an error */
    AMU[idxHwUnit_en].SEIRCH |= (1uL << RBA_REG_AMU2_SEIRCH0_AEIRQ_POS);

#endif

    RBA_AMU_STREAM_STOP(idxHwUnit_en)


}

#endif

#endif //#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

// ISR wrappers for Amu calculation channel 0
void rba_AmuJdp_CalcHwUnit0_Isr(void)
{
#if (RBA_AMU_CFG_INTERRUPT_MODE == STD_ON)
    rba_Amu_CalcHandlerISR(RBA_AMU_HW_UNIT0);
#else
    (void)0;
#endif
}

// ISR wrappers for Amu calculation channel 1
void rba_AmuJdp_CalcHwUnit1_Isr(void)
{
#if (RBA_AMU_CFG_INTERRUPT_MODE == STD_ON)
    rba_Amu_CalcHandlerISR(RBA_AMU_HW_UNIT1);
#else
    (void)0;
#endif
}
// ISR wrappers for Amu error channel 0
void rba_AmuJdp_ErrorHwUnit0_Isr(void)
{
#if (RBA_AMU_CFG_INTERRUPT_MODE == STD_ON)
    rba_Amu_ErrorHandlerISR(RBA_AMU_HW_UNIT0);
#else
    (void)0;
#endif
}

// ISR wrappers for Amu error channel 1
void rba_AmuJdp_ErrorHwUnit1_Isr(void)
{
#if (RBA_AMU_CFG_INTERRUPT_MODE == STD_ON)
    rba_Amu_ErrorHandlerISR(RBA_AMU_HW_UNIT1);
#else
    (void)0;
#endif
}

// ISR wrappers for Amu Dma channel 0
void rba_AmuJdp_DmaHwUnit0_Isr(void)
{
    (void)0;
}

// ISR wrappers for Amu Dma channel 1
void rba_AmuJdp_DmaHwUnit1_Isr(void)
{
    (void)0;
}

#else //#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

// ISR wrappers for SR0
void rba_Amu_Ready_SR0_Proc(void)
{
#if (RBA_AMU_CFG_INTERRUPT_MODE == STD_ON)
    rba_Amu_CalcHandlerISR(RBA_AMU_HW_UNIT0);
#else
    (void)0;
#endif
}

// ISR wrappers for SR1
void rba_Amu_Ready_SR1_Proc(void)
{
#if (RBA_AMU_CFG_INTERRUPT_MODE == STD_ON)
    rba_Amu_CalcHandlerISR(RBA_AMU_HW_UNIT1);
#else
    (void)0;
#endif
}

// ISR wrappers for Limit0
void rba_Amu_Limit0_ISR_Proc(void)
{
    (void)0;
}

// ISR wrappers for Limit1
void rba_Amu_Limit1_ISR_Proc(void)
{
    (void)0;
}


/*!
 ***********************************************************************************************************************
 * \rba_internal
 * \brief ISR called in case of a AMU DMA Error
 *
 * ISR called in case of a AMU DMA Error
 *
 ***********************************************************************************************************************
 */
void rba_Amu_DMA_Error_SR_Proc(void)
{
#if (RBA_AMU_CFG_INTERRUPT_MODE == STD_ON)
    uint32 errsrAmu0_u32;
    uint32 errsrAmu1_u32;

    boolean  err0_st;
    boolean  err1_st;


    errsrAmu0_u32 = AMU[0].CTRL0;
    errsrAmu1_u32 = AMU[1].CTRL0;

    err0_st =  ((errsrAmu0_u32 >> RBA_REG_AMU_CTRL0_ERR_POS) & 1u) != 0u;
    err1_st =  ((errsrAmu1_u32 >> RBA_REG_AMU_CTRL0_ERR_POS) & 1u) != 0u;

    if( err0_st == TRUE )
    {
          rba_Amu_ErrorHandlerISR(RBA_AMU_HW_UNIT0);
    }

    if( err1_st == TRUE )
    {
          rba_Amu_ErrorHandlerISR(RBA_AMU_HW_UNIT1);
    }
#else
    (void)0;
#endif
}


/*!
 ***********************************************************************************************************************
 * \rba_internal
 * \brief ISR called in case of a AMU DMA finished
 *
 * ISR called in case of a AMU DMA finished
 *
 ***********************************************************************************************************************
 */
void rba_Amu_DMA_Ready_SR_Proc(void)
{
#if (RBA_AMU_CFG_INTERRUPT_MODE == STD_ON)
#if (RBA_AMU_CFG_DEV_CALC_TIME_MEASUREMENT == STD_ON)
    uint32 tiISRDmaTransferDifference_u32;
#endif

    const rba_Amu_Prv_Model_tst        *xAmu_Model_pst;
    rba_Amu_Prv_ModelCalc_tst *xModelCalc_pst;

    xAmu_Model_pst = rba_Amu_Prv_Dma_xAdmaHwUnit_st.currentModel_pst;
    xModelCalc_pst = rba_Amu_Prv_Dma_xAdmaHwUnit_st.currentModelCalc_pst;



    if( (xAmu_Model_pst != NULL_PTR) && (xModelCalc_pst != NULL_PTR) )
    {

        rba_Amu_Prv_Dma_xAdmaHwUnit_st.currentModel_pst = NULL_PTR;
        rba_Amu_Prv_Dma_xAdmaHwUnit_st.currentModelCalc_pst = NULL_PTR;

#if (RBA_AMU_CFG_DEV_CALC_TIME_MEASUREMENT == STD_ON)

        rba_Amu_Prv_Dma_xAdmaHwUnit_st.cntDMATransfers_u32++;

        tiISRDmaTransferDifference_u32 = Mcu_Rb_GetSysTicks() -  rba_Amu_Prv_Dma_xAdmaHwUnit_st.ti_ISR_StartDmaTransfer_u32;

        if( tiISRDmaTransferDifference_u32 > rba_Amu_Prv_Dma_xAdmaHwUnit_st.ti_ISR_DmaTransferMax_u32 )
        {
            rba_Amu_Prv_Dma_xAdmaHwUnit_st.ti_ISR_DmaTransferMax_u32 = (uint32) MCU_RB_TICKS_TO_US(tiISRDmaTransferDifference_u32);
        }
        if( tiISRDmaTransferDifference_u32 < rba_Amu_Prv_Dma_xAdmaHwUnit_st.ti_ISR_DmaTransferMin_u32 )
        {
            rba_Amu_Prv_Dma_xAdmaHwUnit_st.ti_ISR_DmaTransferMin_u32 = (uint32) MCU_RB_TICKS_TO_US(tiISRDmaTransferDifference_u32);
        }
        rba_Amu_Prv_Dma_xAdmaHwUnit_st.ti_ISR_CurrentDmaTransfer_u32 = (uint32) MCU_RB_TICKS_TO_US(tiISRDmaTransferDifference_u32);
#endif

        rba_Amu_Prv_GradCalculationStateMachine( xAmu_Model_pst, xModelCalc_pst  );
    }


#else
    (void)0;
#endif
}



#define RBA_AMU_STOP_SCTN_CODE_FAST
#include "rba_Amu_MemMap.h"

#endif //(RBA_AMU_CFG_USED == STD_ON)

/*! @} */

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/

