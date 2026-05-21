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
 * $Author____:$Box
 *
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


//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

/*!
 * \rba_comp rba_Amu_Prv
 *  @{
 */
#include "rba_Amu.h"


#if (RBA_AMU_CFG_USED == STD_ON)
#include "rba_Amu_Prv.h"

#include "Mcu_Cfg_Machine.h"
#include "rba_Amu_Prv_Types.h"
#include "rba_Amu_Queue.h"
#include "rba_Amu_Dma.h"
#include "rba_Amu_Prv_ModelParser.h"

#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
#include "rba_Amu_Ifx_Prv.h"
#else
#include "rba_Amu_Jdp_Prv.h"
#endif

#if (RBA_AMU_CFG_DEV_ERROR_DETECT == STD_ON)
#include "Det.h"
#endif
#include "Mcu.h"
#include "Mfl.h"
#include "rba_Reg.h"

#ifdef RBA_AMU_UNIT_TEST
#include <math.h>
#include "FLT_AMU_stub.h"
#include <simmain.h>
#endif
/*
 ***********************************************************************************************************************
 * Variables
 ***********************************************************************************************************************
*/



#define RBA_AMU_START_RAM2_CLEARED_32
#include "rba_Amu_MemMap.h"
/*!
 ***********************************************************************************************************************
 * \brief This Array stores the runtime informations of each model.
 *
 * \var rba_Amu_Prv_xModels_ast
 *
 * This variable is initialized during initialize and stores offsets relative to the begin of the model data in flash
 * to be able to access the calculation Parameters of each model and submodel
 ***********************************************************************************************************************
 */
rba_Amu_Prv_Model_tst rba_Amu_Prv_xModels_ast[RBA_AMU_CFG_LAST_MODEL_NUMBER];


/*!
 ***********************************************************************************************************************
 * \brief This Array stores the runtime informations of each model calculation.
 *
 * \var rba_Amu_Prv_xModelCalcs_ast
 *
 * This variable is initialized during initialize and stores the temporary data for each model calculated in every
 * raster
 ***********************************************************************************************************************
 */
rba_Amu_Prv_ModelCalc_tst rba_Amu_Prv_xModelCalcs_ast[RBA_AMU_CFG_LAST_MODEL_CALCULATION_NUMBER];
#define RBA_AMU_STOP_RAM2_CLEARED_32
#include "rba_Amu_MemMap.h"

/*!
 ***********************************************************************************************************************
 * \brief Store the hardware unit state.
 *
 * \var rba_Amu_Prv_xHwUnit_ast
 *
 * This variable is initialized in rba_Amu_Init(). It is updated by other functions whenever a hardware unit state is
 * changed. Additional information is stored to allow the mapping from a HW unit to a queue entry .
 * Modifications and accesses for a certain array index have to be atomic.
 *
 ***********************************************************************************************************************
 */
#define RBA_AMU_START_RAM2_CLEARED_32
#include "rba_Amu_MemMap.h"
rba_Amu_Prv_xHwUnit_tst rba_Amu_Prv_xHwUnit_ast[RBA_AMU_ABS_MAX_HWUNIT];
#define RBA_AMU_STOP_RAM2_CLEARED_32
#include "rba_Amu_MemMap.h"


/**
 ***********************************************************************************************************************
 * Limits the input vector
 *
 * The input vector is limited according the model specific min/max parameters.
 *
 * \param[in]   xAmu_Model_cpcst    pointer to start of AmuData in Flash
 * \param[in]   inputVect_pf32    input vector
 * \return      rba_Amu specific  failure information
 ***********************************************************************************************************************
 */
rba_Amu_Status_ten rba_Amu_PrvLimitInputVector(const rba_Amu_Prv_Model_tst*  const xAmu_Model_cpcst,
                                               float32* const inputVect_pf32)
{
    rba_Amu_Status_ten              result_en = AMU_OK_E;
    const float32*                  min_pf32;
    const float32*                  max_pf32;
    uint8                           index_u8;

    min_pf32 = xAmu_Model_cpcst->modelInputvectorMin_pf32;
    max_pf32 = xAmu_Model_cpcst->modelInputvectorMax_pf32;

    for ( index_u8 = 0; index_u8 < xAmu_Model_cpcst->nrDimensions_u8; index_u8++)
    {
        /* compare value */
        if (inputVect_pf32[index_u8] < min_pf32[index_u8])
        {
            /* value too small */
            inputVect_pf32[index_u8] = min_pf32[index_u8];

            result_en = AMU_INPLIMIT_E;

#if (RBA_AMU_CFG_DEV_ERROR_DETECT == STD_ON)
            (void)Det_ReportError(RBA_AMU_MODULE_ID,
                                  RBA_AMU_INSTANCE_ID,
                                  RBA_AMU_APIID_INPUT_LIMIT,
                                  RBA_AMU_E_INPUTLIMITED_MIN_E);
#endif
        }
        else if (inputVect_pf32[index_u8] > max_pf32[index_u8])
        {
            /* value too big */
            inputVect_pf32[index_u8] = max_pf32[index_u8];

            result_en = AMU_INPLIMIT_E;

#if (RBA_AMU_CFG_DEV_ERROR_DETECT == STD_ON)
            (void)Det_ReportError(RBA_AMU_MODULE_ID,
                                  RBA_AMU_INSTANCE_ID,
                                  RBA_AMU_APIID_INPUT_LIMIT,
                                  RBA_AMU_E_INPUTLIMITED_MAX_E);
#endif
        }
        else
        {
            (void)0;/* leave value unchanged */
        }
    }

    return(result_en);
}


/**
 ***********************************************************************************************************************
 *  Calculates the mean value of the input vector using offset and mean value parameters of the model
 *
 * \param[in]   xModel_pst         enumerated model name
 * \param[in]   inputVect_pcf32    input vector
 *
 * \return  Mean value of the input vector
 ***********************************************************************************************************************
 */
float32 rba_Amu_PrvCalcMean(const rba_Amu_Prv_Model_tst* const xAmu_Model_cpcst,
                            const float32* inputVect_pcf32)
{
    float32                         result_f32;
    const float32*                  mean_pf32;
    uint8                           loopCnt_u8;

    mean_pf32 =  xAmu_Model_cpcst->modelInputvectorMean_pf32;

    /* add offset */
    result_f32 = mean_pf32[0];

    /* loop over dimension */
     for ( loopCnt_u8 = 0; loopCnt_u8 < xAmu_Model_cpcst->nrDimensions_u8; loopCnt_u8++)
    {
        result_f32 += (mean_pf32[ loopCnt_u8 + 1 ] * inputVect_pcf32[ loopCnt_u8 ]);
    }

    return(result_f32);
}


/**
 ***********************************************************************************************************************
 * Performs the revert box cox calculation of the amu calculation result
 *  yTransformation_u8:
 *  0000 0000  no                 -> ASCMO B = 1
 *  0000 0001  1/y                -> ASCMO B = -1
 *  0000 0010  1/sqrt(y)          -> ASCMO B = -0.5
 *  0000 0100  ln(y)              -> ASCMO B = 0
 *  0000 1000  n.a.
 *  0001 0000  log2(y)            -> reserved, not available in ASCMO
 *
 * \param[in]        boxCoxType_en          Box Box Type
 * \param[in,out]    amuResult_pf32    result
 ***********************************************************************************************************************
 */
void rba_Amu_PrvCalculateBoxCoxRevert(const rba_Amu_Prv_Model_tst* xAMU_Models_cpst,
                                     float32* const amuResult_cpf32)
{
     /* revert box cox */
    uint8 yTransformation_u8 =  xAMU_Models_cpst->amuModelMetaData2_pst->y_Transformation_u8;
    /*  => 0001 0111 (23)*/
    switch ( yTransformation_u8 & 23u )
    {
        case RBA_AMU_PRV_TYPES_BOXCOX_NONE:
        { /* no box cox transformation - do nothing */
            break;
        }
        case RBA_AMU_PRV_TYPES_BOXCOX_1_Y:
        { /* 1-1/y - do 1/(1-y) */
            *amuResult_cpf32 = 1.0f / (1.0f - *amuResult_cpf32 );
            break;
        }
        case RBA_AMU_PRV_TYPES_BOXCOX_1_SQRT:
        {    // TODO: RBA_AMU_PRV_TYPES_BOXCOX_1_SQRT
             break;
        }
        case RBA_AMU_PRV_TYPES_BOXCOX_LN:
        { /* ln(y) - do exp(y) */
            *amuResult_cpf32 = Mfl_Exp_f32( *amuResult_cpf32 );
             break;
        }
        case RBA_AMU_PRV_TYPES_BOXCOX_LOG2:
        {  /* log2(y) - do 2^y -> difficult in C */
            /* so use following function log2(y) = ln(y) / ln(2) */
            /* ln(y) / 0.69314718056 - do exp(y*0.69314718056) */
             *amuResult_cpf32 = Mfl_Exp_f32(*amuResult_cpf32*0.69314718056f);
              break;
        }
        default:
        {
#if (RBA_AMU_CFG_DEV_ERROR_DETECT == STD_ON)
            /* Invalid box cox type.*/
            (void)Det_ReportError(RBA_AMU_MODULE_ID,
                                  RBA_AMU_INSTANCE_ID,
                                  RBA_AMU_APIID_PRVCALCULATEBOXCOXREVERT,
                                  RBA_AMU_E_BOXCOX_TYPE);
#endif
         break;
        }
    }
    return;
}

#if (RBA_AMU_CFG_INTERRUPT_MODE == STD_ON)

void rba_Amu_PrvCancel( const rba_Amu_Prv_Model_tst* const xAmu_Model_cpst,
                        rba_Amu_Prv_ModelCalc_tst* const xAmu_ModelCalc_cpst)
{

    rba_Amu_Prv_QueueEntry_tst   *xQueueEntry_pst = &xAmu_ModelCalc_cpst->QueueEntry_st;

    if (xQueueEntry_pst->calcRunning_b == TRUE)
    {
           RBA_AMU_CALC_STOP
#ifdef RBA_AMU_UNIT_TEST
            AMU[xAmu_Model_cpst->idxHwUnit_en].CTRL0 = 0;
#endif

    }
    xQueueEntry_pst->calculationResultState_tst = AMU_CANCELLED_E;

    rba_Amu_Prv_xHwUnit_ast[xAmu_Model_cpst->idxHwUnit_en].xModelCalc_pst      = NULL_PTR;
    rba_Amu_Prv_xHwUnit_ast[xAmu_Model_cpst->idxHwUnit_en].Amu_HwUnitState_en  = RBA_AMU_HWUNIT_AVAILABLE;

    xQueueEntry_pst->calcRunning_b = FALSE;

    rba_Amu_Prv_ScheduleHwUnit();

}


void rba_Amu_PrvHandleResult(uint8  idxHwUnit_en,
                             const rba_Amu_Prv_Model_tst *xModel_pst,
                             rba_Amu_Prv_ModelCalc_tst  *xModelCalc_pst,
                             rba_Amu_Prv_xHwUnit_tst    *xHwUnit_pst)
{
    float32                 meanValue_f32       = 0.0f;
    rba_Amu_Prv_QueueEntry_tst* xQueueEntry_pst  = &xModelCalc_pst->QueueEntry_st;

#if (RBA_AMU_CFG_DEV_CALC_TIME_MEASUREMENT == STD_ON)
    uint32                       tiCalcDifference_u32;
#endif
    float32                      result_f32;
    uint8                        idxSubmodelCalculated_u8;
#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)


#endif

    /* get the calculation result */
    result_f32 = RBA_AMU_REG_RESULT(idxHwUnit_en)

    idxSubmodelCalculated_u8 =  xHwUnit_pst->currentCalculatingSubmodel_u8;

    xQueueEntry_pst->submodelFinishedPerVector_au8[ xHwUnit_pst->currentCalculatingInputVector_u8]++;
    // update data to continue after successful Submodel finish
    xModelCalc_pst->Results_ast[ idxSubmodelCalculated_u8 ].SubModelResultType = RBA_AMU_SUB_MODEL_OK;

   //save submodel result
    xModelCalc_pst->Results_ast[idxSubmodelCalculated_u8].subModelResult_f32[idxHwUnit_en] = result_f32;

        /* release hardware state */
    xHwUnit_pst->xModelCalc_pst      = NULL_PTR;
    xHwUnit_pst->Amu_HwUnitState_en  = RBA_AMU_HWUNIT_AVAILABLE;
    /* release queue entry state*/

    xQueueEntry_pst->calculationResultState_tst = AMU_OK_E;

    /* if all submodels have been calculated */
    if( xQueueEntry_pst->submodelFinishedPerVector_au8[ xHwUnit_pst->currentCalculatingInputVector_u8] ==  xQueueEntry_pst->nrSubmodels_u8    )
    {
        xQueueEntry_pst->submodelFinishedPerVector_au8[ xHwUnit_pst->currentCalculatingInputVector_u8] = 0;

        /* perform the mean value calculation if it is configured AND this is _NOT_ a gradient calculation, since the mean value is within the default calculation result*/
        if( ((xModel_pst->amuModelMetaData2_pst->y_Transformation_u8 & 64u) == 64u) &&
             (xModelCalc_pst->GradientClacState_en != RBA_AMU_MODEL_GRAD_CALC_MODIFIED_P3_E))
        {
            meanValue_f32 =  rba_Amu_PrvCalcMean( xModel_pst, (const float32*)(xModelCalc_pst->startInputVector_pf32));
        }

        rba_Amu_PrvSetResultBufferAt(xModelCalc_pst->idxModelCalcCfg_u8, xQueueEntry_pst->idxResultBuffer_u8, result_f32 + meanValue_f32);

        xQueueEntry_pst->idxResultBuffer_u8++;

        xQueueEntry_pst->finishedVectorCalculation_u8++;

#if (RBA_AMU_CFG_DEV_CALC_TIME_MEASUREMENT == STD_ON)
        tiCalcDifference_u32 =
              MCU_RB_TICKS_TO_US(Mcu_Rb_GetSysTicks() -
              xModelCalc_pst->Results_ast[idxSubmodelCalculated_u8].tiStartEndCalculation_u32);

        if( tiCalcDifference_u32 >
           xModelCalc_pst->Results_ast[idxSubmodelCalculated_u8].tiCalcRuntimeMax_u32 )
        {
            xModelCalc_pst->Results_ast[idxSubmodelCalculated_u8].tiCalcRuntimeMax_u32 = tiCalcDifference_u32;
        }
        if( tiCalcDifference_u32 <
           xModelCalc_pst->Results_ast[idxSubmodelCalculated_u8].tiCalcRuntimeMin_u32 )
        {
            xModelCalc_pst->Results_ast[idxSubmodelCalculated_u8].tiCalcRuntimeMin_u32 = tiCalcDifference_u32;
        }

        xModelCalc_pst->Results_ast[idxSubmodelCalculated_u8].tiCurrentCalculation_u32 = tiCalcDifference_u32;
#endif
    }

    /* check if all input vectors have been calculated */
    if( xQueueEntry_pst->finishedVectorCalculation_u8 == xQueueEntry_pst->nrInpuctVectors_u8)
    {
       /* check if gradients must be calculated */
        if( xModelCalc_pst->gradCalcActive_b == TRUE)
        {
            /* trigger the GradCalculationStateMachine*/
            rba_Amu_Prv_GradCalculationStateMachine( xModel_pst, xModelCalc_pst );
        }
        else
        {

            /* set the model state to finished */
            xModelCalc_pst->ModelCalcState_en  = RBA_AMU_MODEL_CALC_FINISHED;

            /* if input vector has been limited */
            if(   xQueueEntry_pst->inputLimited_b == TRUE)
            {
                xModelCalc_pst->QueueEntry_st.calculationResultState_tst = AMU_INPLIMIT_E;
            }
            else
            {
                xModelCalc_pst->QueueEntry_st.calculationResultState_tst = AMU_OK_E;
            }


            /*set state for calculation(s) _without_ gradients*/
            rba_Amu_PrvSetStateBufferAt( xModelCalc_pst->idxModelCalcCfg_u8, 0u, xQueueEntry_pst );

        }
    }
}


void rba_Amu_Prv_GradCalculationStateMachine(const rba_Amu_Prv_Model_tst *xModel_pst,
                                             rba_Amu_Prv_ModelCalc_tst *xModelCalc_pst)
{

    rba_Amu_Prv_QueueEntry_tst   *xQueueEntry_pst = &xModelCalc_pst->QueueEntry_st;

    switch( xModelCalc_pst->GradientClacState_en )
    {
        case RBA_AMU_MODEL_GRAD_CALC_INIT_E:
        {
            /* Amu calculation with UNmodified P3 is finished*/
            xModelCalc_pst->gradBitCodedSuccPerfGradientsCalcs_u32 = 0;

            /* Initialize the index used to access modified P3 Data within flash */
            xModelCalc_pst->gradIndexGradData_u8 = 0;

            /* index into input vector */
            xModelCalc_pst->gradCurrGradient_u8 = 0;

            xModelCalc_pst->gradBitCodedGradientsRequestTmp_u32 = xModelCalc_pst->gradBitCodedGradientsRequest_u32;
            xModelCalc_pst->gradBitCodedGradientsAvailableTmp_u32 = xModel_pst->gradBitCodedGradientsAvailable_u32;

            /* find the first gradient to be calculated */
            while(( xModelCalc_pst->gradBitCodedGradientsRequestTmp_u32 & 1u) != 1u)
            {
                xModelCalc_pst->gradCurrGradient_u8++;
                xModelCalc_pst->gradBitCodedGradientsRequestTmp_u32 >>= 1u;

                if( (xModelCalc_pst->gradBitCodedGradientsAvailableTmp_u32 & 1u) == 1u)
                {
                        xModelCalc_pst->gradIndexGradData_u8++;
                }
                xModelCalc_pst->gradBitCodedGradientsAvailableTmp_u32 >>= 1u;
            }

            /* set next state */
            xModelCalc_pst->GradientClacState_en = RBA_AMU_MODEL_GRAD_CALC_MODIFIED_P3_DMA_TRANSFER_FINISHED_E;

            /* start the DMA Transfer of the modified P3*/
            rba_Amu_PrvDmaCopyP3Modified( xModel_pst, xModelCalc_pst );

        }
        break;

        case RBA_AMU_MODEL_GRAD_CALC_MODIFIED_P3_DMA_TRANSFER_FINISHED_E:
        {
            /* In ADMA transfer finished Interrupt context*/

            /* prepare Queue Entry */
            xQueueEntry_pst->amuCalcState_en       = RBA_AMU_QUEUEENTRY_PENDING;
            xQueueEntry_pst->finishedVectorCalculation_u8 = 0;


            xModelCalc_pst->GradientClacState_en = RBA_AMU_MODEL_GRAD_CALC_MODIFIED_P3_E;

            /* start AMU Calc with modified P3 */
            rba_Amu_Prv_ScheduleHwUnit();


        }
        break;

        case RBA_AMU_MODEL_GRAD_CALC_MODIFIED_P3_E:
        {
            /*  Amu calculation with MOdified P3 has been finished, successfully _or_ with error interrupt */

            /* check, if the current calculation performed successfully */
            if( xQueueEntry_pst->calculationResultState_tst == AMU_OK_E)
            {
                /* perform gradient calculation */
                rba_Amu_Prv_CalcGradientResult(xModel_pst, xModelCalc_pst);

                /* set gradient calculation successfully finished flag */
                xModelCalc_pst->gradBitCodedSuccPerfGradientsCalcs_u32 |= ( 1uL << xModelCalc_pst->gradCurrGradient_u8 );

                rba_Amu_ModelCalcIndex_acst[ xModelCalc_pst->idxModelCalcCfg_u8 ].calcStateBuffer_u32[ 1 ]  =
                        xModelCalc_pst->gradBitCodedSuccPerfGradientsCalcs_u32;
            }

            /* this gradient has just been calculated  */
            xModelCalc_pst->gradBitCodedGradientsRequestTmp_u32 >>= 1u;
            xModelCalc_pst->gradBitCodedGradientsAvailableTmp_u32 >>= 1u;
            xModelCalc_pst->gradIndexGradData_u8++;
            xModelCalc_pst->gradCurrGradient_u8++;

            /* if there are still gradients to be calculated */
            if( xModelCalc_pst->gradBitCodedGradientsRequestTmp_u32 != 0u)
            {
                /* find the next gradient to be calculated */
                while(( xModelCalc_pst->gradBitCodedGradientsRequestTmp_u32 & 1u) != 1u)
                {
                    xModelCalc_pst->gradCurrGradient_u8++;
                    xModelCalc_pst->gradBitCodedGradientsRequestTmp_u32 >>= 1u;

                    if( (xModelCalc_pst->gradBitCodedGradientsAvailableTmp_u32 & 1u) == 1u)
                    {
                        xModelCalc_pst->gradIndexGradData_u8++;
                    }
                    xModelCalc_pst->gradBitCodedGradientsAvailableTmp_u32 >>= 1u;

               }

                xModelCalc_pst->GradientClacState_en = RBA_AMU_MODEL_GRAD_CALC_MODIFIED_P3_DMA_TRANSFER_FINISHED_E;

                rba_Amu_PrvDmaCopyP3Modified( xModel_pst, xModelCalc_pst );
            }
            else
            {

                xModelCalc_pst->GradientClacState_en = RBA_AMU_MODEL_GRAD_CALC_FINISH_E;

                rba_Amu_PrvDmaCopyP3( xModel_pst, xModelCalc_pst );
            }
        }
        break;

        case RBA_AMU_MODEL_GRAD_CALC_FINISH_E:
        {
            /* In ADMA transfer finished Interrupt context*/
            /* UnModified P3 transfer complete  */
            xModelCalc_pst->GradientClacState_en = RBA_AMU_MODEL_GRAD_CALC_INIT_E;
            xModelCalc_pst->ModelCalcState_en  = RBA_AMU_MODEL_CALC_FINISHED;

            /* if one of the gradients could not be calculated set state to  AMU_NOT_OK_E*/
            if (xModelCalc_pst->gradBitCodedSuccPerfGradientsCalcs_u32 != xModelCalc_pst->gradBitCodedGradientsRequest_u32)
            {
                xModelCalc_pst->QueueEntry_st.calculationResultState_tst = AMU_NOT_OK_E;
            }
            else if(   xQueueEntry_pst->inputLimited_b == TRUE)
            {
                xModelCalc_pst->QueueEntry_st.calculationResultState_tst = AMU_INPLIMIT_E;
            }
            else
            {
                xModelCalc_pst->QueueEntry_st.calculationResultState_tst = AMU_OK_E;
            }

            xModelCalc_pst->gradCalcActive_b = FALSE;

        }
        break;


        default:
        break;
    }
}


void rba_Amu_Prv_CalcGradientResult(const rba_Amu_Prv_Model_tst* const xModel_pst,
                                    rba_Amu_Prv_ModelCalc_tst  *xModelCalc_pst)
{
    rba_Amu_Prv_QueueEntry_tst  *xQueueEntry_pst;
    const float32               *start_cpf;
    const float32               *P1_pf32;
    const float32               *P2_pf32;
    const float32               *L_pf32;
    float32                     term1_f32;
    float32                     term2_f32;
    float32                     t1_f32;
    float32                     t2_f32;
    float32                     defaultAmuCalc_f32;
    float32                     *thisAmuCalc_pf32;

    uint8                       gradientDirection_u8 = xModelCalc_pst->gradCurrGradient_u8;
    float32                     MeanOffset_f32 = 0.0f;


    xQueueEntry_pst = &xModelCalc_pst->QueueEntry_st;

    defaultAmuCalc_f32 = rba_Amu_ModelCalcIndex_acst [xModelCalc_pst->idxModelCalcCfg_u8].calcResultBuffer_pf32[ 0 ];
    thisAmuCalc_pf32 = &rba_Amu_ModelCalcIndex_acst [xModelCalc_pst->idxModelCalcCfg_u8].calcResultBuffer_pf32[ xQueueEntry_pst->idxResultBuffer_u8 - 1  ];

    if( xModel_pst->modelInputvectorMean_pf32 != NULL_PTR)
    {
        MeanOffset_f32 =  *xModel_pst->modelInputvectorMean_pf32;
    }


    start_cpf = (const float32*)(xModel_pst->CoeffizientSize_ast[RBA_AMU_PARAMETER_STATIC_LENGTH_E].dataAmuModel_pf32);


    P1_pf32  =    (start_cpf + 3u);
    P2_pf32  =    (start_cpf + 3u + xModel_pst->nrDimensions_u8);
    L_pf32  =     (start_cpf + ( (xModel_pst->nrDimensions_u8 * 2u) + 3u));

    term1_f32  = ((P1_pf32[gradientDirection_u8] * xModelCalc_pst->startInputVector_pf32[gradientDirection_u8]) + P2_pf32[gradientDirection_u8]);
    term2_f32  = defaultAmuCalc_f32 - MeanOffset_f32 ;
    t1_f32  = -2.0f * L_pf32[gradientDirection_u8] * P1_pf32[gradientDirection_u8] * term1_f32 * term2_f32;

    t2_f32 = 2.0f * L_pf32[gradientDirection_u8] * P1_pf32[gradientDirection_u8] * (*thisAmuCalc_pf32);

    *thisAmuCalc_pf32 =  t2_f32   + t1_f32;
}
/*!
 ***********************************************************************************************************************
 * \brief Schedule Amu calculation on a hardware unit.
 *
 * The scheduler starts the next pending Amu model calculation on a free hardware unit
 *
 * \param[in,out]   void
 * \return void
 *
 *
 ***********************************************************************************************************************
 */
void rba_Amu_Prv_ScheduleHwUnit(void)
{

    rba_Amu_Prv_Model_tst       *xAmu_Model_cpst;
    uint8                        idxHwUnit_en;
    rba_Amu_Prv_QueueEntry_tst  *xQueueEntry_pst;
    rba_Amu_Prv_ModelCalc_tst   *xModelCalc_pst;
    rba_Amu_Prv_xHwUnit_tst     *xHwUnit_pst;


    for (idxHwUnit_en = RBA_AMU_HW_UNIT0; idxHwUnit_en < 1u; idxHwUnit_en++)
    {
        /* get pointer to HW unit data structure */
        xHwUnit_pst = &rba_Amu_Prv_xHwUnit_ast[idxHwUnit_en];

        /* if this hardware is available*/
        if( xHwUnit_pst->Amu_HwUnitState_en == RBA_AMU_HWUNIT_AVAILABLE)
        {
            xModelCalc_pst = rba_Amu_Prv_Queue_FindHighestPriorityQueueEntry( );

            /* if there is a model to be started */
            if ( xModelCalc_pst != NULL_PTR )
            {
                xQueueEntry_pst = &xModelCalc_pst->QueueEntry_st;

                rba_Amu_Prv_PrepareHWUnit( xHwUnit_pst,  xModelCalc_pst);

                /* get the model to be started   */
                xAmu_Model_cpst =  xQueueEntry_pst->xAmu_Model_cpst;

                xAmu_Model_cpst->idxHwUnit_en =   idxHwUnit_en;

                xModelCalc_pst->Results_ast[xQueueEntry_pst->calculatedSubModel_u8].idxHwUnit_en = idxHwUnit_en;

                /* if the mode has been stopped, resume the model calculation otherwise start the calc  */
                if (xQueueEntry_pst->amuCalcState_en == RBA_AMU_QUEUEENTRY_STOPPED)
                {
                   xModelCalc_pst->currentCalcData_st.cntModelResumed_u16++;

                    rba_Amu_PrvCheckOfInterruptionAndResume( xModelCalc_pst );
                }
                else
                {
                    rba_Amu_PrvPrepStartCalc( xModelCalc_pst );
                }

#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
# if (RBA_AMU_CFG_DMA_RUNTIME == STD_ON)
                rba_Amu_PrvDmaCopy( idx_en, rba_Amu_Prv_xModels_ast[idx_en].dataAmuModelFlashParamaterStaticLength_cpf32, 1);
# endif

#else
#ifdef RBA_AMU_UNIT_TEST
                AMU[idxHwUnit_en].CTRL0 |= (1ul << RBA_REG_AMU_CTRL0_READY_POS);
#endif
#endif

#if (RBA_AMU_CFG_DEV_CALC_TIME_MEASUREMENT == STD_ON)
                xModelCalc_pst->Results_ast[xQueueEntry_pst->calculatedSubModel_u8].tiStartEndCalculation_u32 = Mcu_Rb_GetSysTicks();
#endif
            }
        }
    }
}


void rba_Amu_Prv_PrepareHWUnit(rba_Amu_Prv_xHwUnit_tst    *xHwUnit_pst,
                               rba_Amu_Prv_ModelCalc_tst  *xModelCalc_pst)
{
    rba_Amu_Prv_QueueEntry_tst  *xQueueEntry_pst = &xModelCalc_pst->QueueEntry_st;
     /* set the hardware state */
    /* set the queue entry of the new calculation model   */
    xHwUnit_pst->currentCalculatingSubmodel_u8 = xQueueEntry_pst->calculatedSubModel_u8;

    xHwUnit_pst->currentCalculatingInputVector_u8 = xQueueEntry_pst->currentInpuctVectors_u8;

    xHwUnit_pst->Amu_HwUnitState_en = RBA_AMU_HWUNIT_CALCULATING;

    xHwUnit_pst->xModelCalc_pst = xModelCalc_pst;
}


#endif



#if (RBA_AMU_CFG_INTERRUPT_MODE == STD_OFF)


/*!
 ***********************************************************************************************************************
 * \brief Schedule Amu calculation on a hardware unit.
 *
 * The scheduler starts the next pending Amu model calculation on a free hardware unit
 *
 * \param[in,out]   xAmu_Model_cpst     pointer to the model data to be started
 * \return void
 *
 *
 ***********************************************************************************************************************
 */
void rba_Amu_PrvStopCheck(rba_Amu_Prv_ModelCalc_tst* const xAmu_ModelCalc_cpst)
{
    rba_Amu_Prv_ModelCalc_tst                   *current_model_pst;
    uint8                               loopCnt_u8;

    /* in case AMU is in use, stop the calculation */
    if(  RBA_AMU_CALC_RUNNING )
    {
         RBA_AMU_CALC_STOP

#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
#ifdef RBA_AMU_UNIT_TEST
        AMU[RBA_AMU_HW_UNIT0].SEINCCH  = (AMU[xAmu_ModelCalc_cpst->QueueEntry_st.xAmu_Model_cpst->idxHwUnit_en].SEINCCH & ~(1ul << RBA_REG_AMU2_SEINCCH0_CHBSY_POS));
        AMU[RBA_AMU_HW_UNIT1].SEINCCH  = (AMU[xAmu_ModelCalc_cpst->QueueEntry_st.xAmu_Model_cpst->idxHwUnit_en].SEINCCH & ~(1ul << RBA_REG_AMU2_SEINCCH0_CHBSY_POS));
#endif
#endif

        rba_Amu_PrvStopCalc( xAmu_ModelCalc_cpst );
    }
#if   (RBA_AMU_PARALLEL_MODE == STD_OFF)
    else if ( rba_Amu_Prv_xHwUnit_ast[xAmu_ModelCalc_cpst->QueueEntry_st.xAmu_Model_cpst->idxHwUnit_en].currentModel_pst != NULL_PTR)
    {
        current_model_pst = rba_Amu_Prv_xHwUnit_ast[xAmu_ModelCalc_cpst->QueueEntry_st.xAmu_Model_cpst->idxHwUnit_en].currentModel_pst;

        loopCnt_u8 = current_model_pst->QueueEntry_st.calculatedSubModel_u8;

        current_model_pst->Results_ast[loopCnt_u8].subModelResult_f32[xAmu_ModelCalc_cpst->QueueEntry_st.xAmu_Model_cpst->idxHwUnit_en] =
            RBA_AMU_REG_RESULT( xAmu_ModelCalc_cpst->QueueEntry_st.xAmu_Model_cpst->idxHwUnit_en )

        current_model_pst->Results_ast[loopCnt_u8].rba_Amu_Valid_b[xAmu_ModelCalc_cpst->QueueEntry_st.xAmu_Model_cpst->idxHwUnit_en]  = TRUE;

#if (RBA_AMU_CFG_DEV_CALC_TIME_MEASUREMENT == STD_ON)
        current_model_pst->Results_ast[loopCnt_u8].cntFinshedBeforeStop_u32[xAmu_ModelCalc_cpst->QueueEntry_st.xAmu_Model_cpst->idxHwUnit_en]++;
#endif
    }
    else
    {
        (void)0; /*No Model calculation running*/
    }
#else
    else
    {
        if ( rba_Amu_Prv_xHwUnit_ast[RBA_AMU_HW_UNIT0].currentModel_pst != NULL_PTR)
        {
            current_model_pst = rba_Amu_Prv_xHwUnit_ast[RBA_AMU_HW_UNIT0].currentModel_pst;

            loopCnt_u8 = current_model_pst->QueueEntry_st.calculatedSubModel_u8;

            current_model_pst->Results_ast[loopCnt_u8].subModelResult_f32[RBA_AMU_HW_UNIT0] = RBA_AMU_REG_RESULT( RBA_AMU_HW_UNIT0 )

            current_model_pst->Results_ast[loopCnt_u8].rba_Amu_Valid_b[RBA_AMU_HW_UNIT0]  = TRUE;

#if (RBA_AMU_CFG_DEV_CALC_TIME_MEASUREMENT == STD_ON)
            current_model_pst->Results_ast[loopCnt_u8].cntFinshedBeforeStop_u32[RBA_AMU_HW_UNIT0]++;
#endif
        }

        if ( rba_Amu_Prv_xHwUnit_ast[RBA_AMU_HW_UNIT1].currentModel_pst != NULL_PTR)
        {
            current_model_pst = rba_Amu_Prv_xHwUnit_ast[RBA_AMU_HW_UNIT1].currentModel_pst;

            loopCnt_u8 = current_model_pst->QueueEntry_st.calculatedSubModel_u8;

            current_model_pst->Results_ast[loopCnt_u8].subModelResult_f32[RBA_AMU_HW_UNIT1] = RBA_AMU_REG_RESULT( RBA_AMU_HW_UNIT1 )

            current_model_pst->Results_ast[loopCnt_u8].rba_Amu_Valid_b[RBA_AMU_HW_UNIT1]  = TRUE;

#if (RBA_AMU_CFG_DEV_CALC_TIME_MEASUREMENT == STD_ON)
            current_model_pst->Results_ast[loopCnt_u8].cntFinshedBeforeStop_u32[RBA_AMU_HW_UNIT1]++;
#endif
        }
    }

#endif


}



/*!
 ***********************************************************************************************************************
 * \brief Interrupt the ongoing calculation.
 *
 * \param[in] xAmu_Model_cpst     pointer to the model data to be started
 * \return                    void
 *
 * This function stops an ongoing calculation and saves intermediate calculation values for later resume.
 ***********************************************************************************************************************
 */
void rba_Amu_PrvStopCalc(rba_Amu_Prv_ModelCalc_tst* const xAmu_ModelCalc_cpst )
{
    rba_Amu_Prv_ModelCalc_tst           *currentModel_pst[2];
    uint8                               currentSubmodelCnt_u8;

#if (RBA_AMU_PARALLEL_MODE == STD_OFF)
    uint8 idxHwUnit_en = xAmu_ModelCalc_cpst->QueueEntry_st.xAmu_Model_cpst->idxHwUnit_en;
   currentModel_pst[idxHwUnit_en] = rba_Amu_Prv_xHwUnit_ast[idxHwUnit_en].currentModel_pst;
#else
   currentModel_pst[RBA_AMU_HW_UNIT0] = rba_Amu_Prv_xHwUnit_ast[RBA_AMU_HW_UNIT0].currentModel_pst;
   currentModel_pst[RBA_AMU_HW_UNIT1] = rba_Amu_Prv_xHwUnit_ast[RBA_AMU_HW_UNIT1].currentModel_pst;
#endif


#if (RBA_AMU_CFG_DEV_ERROR_DETECT == STD_ON)
    if( currentModel_pst == NULL_PTR )
    {
        (void)Det_ReportError( RBA_AMU_MODULE_ID,
                               RBA_AMU_INSTANCE_ID,
                               RBA_AMU_APIID_STOPCALC,
                               RBA_AMU_E_INVALID_MODEL_E);
      return;
    }
#endif


    /*wait until AMU has stopped*/
    while (  RBA_AMU_CALC_RUNNING  )
    {
        Mcu_Rb_WaitNop(8);
    }



#if (RBA_AMU_PARALLEL_MODE == STD_OFF)
    /* in case the calculation has finished, the result is available */
    if ( RBA_AMU_REG_P8_GET ( idxHwUnit_en  ) == 0u )
    {
        currentSubmodelCnt_u8 = currentModel_pst[idxHwUnit_en]->QueueEntry_st.calculatedSubModel_u8;
        currentModel_pst[idxHwUnit_en]->Results_ast[currentSubmodelCnt_u8].subModelResult_f32[idxHwUnit_en] = RBA_AMU_REG_RESULT( idxHwUnit_en )
        currentModel_pst[idxHwUnit_en]->Results_ast[currentSubmodelCnt_u8].rba_Amu_Valid_b[idxHwUnit_en] = TRUE;
    }
    else
    {
        currentModel_pst[idxHwUnit_en]->currentCalcData_st.cntModelStopped_u16++;

        xAmu_ModelCalc_cpst->currentCalcData_st.interruptedModel_pst = currentModel_pst[idxHwUnit_en];

        rba_Amu_PrvSaveIntermediateResults( currentModel_pst[idxHwUnit_en] );

    }
#else
    if ( RBA_AMU_REG_P8_GET ( RBA_AMU_HW_UNIT0  ) == 0 )
    {
        currentSubmodelCnt_u8 = currentModel_pst[RBA_AMU_HW_UNIT0]->QueueEntry_st.calculatedSubModel_u8;
        currentModel_pst[RBA_AMU_HW_UNIT0]->Results_ast[currentSubmodelCnt_u8].subModelResult_f32[RBA_AMU_HW_UNIT0] = RBA_AMU_REG_RESULT( RBA_AMU_HW_UNIT0 )
        currentModel_pst[RBA_AMU_HW_UNIT0]->Results_ast[currentSubmodelCnt_u8].rba_Amu_Valid_b[RBA_AMU_HW_UNIT0] = TRUE;
    }
    else
    {
        currentModel_pst[RBA_AMU_HW_UNIT0]->currentCalcData_st.cntModelStopped_u16++;
        xAmu_ModelCalc_cpst->currentCalcData_st.interruptedModel_pst = currentModel_pst[RBA_AMU_HW_UNIT0];
        rba_Amu_PrvSaveIntermediateResults( currentModel_pst[RBA_AMU_HW_UNIT0] );
    }
    if ( RBA_AMU_REG_P8_GET ( RBA_AMU_HW_UNIT1  ) == ( RBA_AMU_REG_P6_H_GET(RBA_AMU_HW_UNIT1) >> 1) )
    {
        currentSubmodelCnt_u8 = currentModel_pst[RBA_AMU_HW_UNIT1]->QueueEntry_st.calculatedSubModel_u8;;
        currentModel_pst[RBA_AMU_HW_UNIT1]->Results_ast[currentSubmodelCnt_u8].subModelResult_f32[RBA_AMU_HW_UNIT1] = RBA_AMU_REG_RESULT( RBA_AMU_HW_UNIT1 )
        currentModel_pst[RBA_AMU_HW_UNIT1]->Results_ast[currentSubmodelCnt_u8].rba_Amu_Valid_b[RBA_AMU_HW_UNIT1] = TRUE;
    }
    else
    {
        currentModel_pst[RBA_AMU_HW_UNIT1]->currentCalcData_st.cntModelStopped_u16++;
        xAmu_ModelCalc_cpst->currentCalcData_st.interruptedModel_pst = currentModel_pst[RBA_AMU_HW_UNIT1];
        rba_Amu_PrvSaveIntermediateResults( currentModel_pst[RBA_AMU_HW_UNIT1] );
    }

#endif


    /*Clear Stage X  eXecution State */
    RBA_AMU_RESET_AMU_STAGE(idxHwUnit_en)
}
#endif


/*!
 ***********************************************************************************************************************
 * \brief check if this model has interrupted a calculation, resumes the interrupted model.
 *
 * \param[in] rba_AMU_Models_pst     pointer of the model which has interrupted a calculation
 * \return                    void
 *
 ***********************************************************************************************************************
 */
void rba_Amu_PrvCheckOfInterruptionAndResume(rba_Amu_Prv_ModelCalc_tst* const xAmu_ModelCalc_cpst)
{
    rba_Amu_Prv_ModelCalc_tst *xAmu_ModelInterrupted_pst;

    xAmu_ModelInterrupted_pst = xAmu_ModelCalc_cpst->currentCalcData_st.interruptedModel_pst;

    /* if this model has been interrupted, restart the interrupted model */
    if ( (xAmu_ModelInterrupted_pst != NULL_PTR) &&
       ( (xAmu_ModelCalc_cpst->QueueEntry_st.calculatedSubModel_u8 ) == (xAmu_ModelCalc_cpst->QueueEntry_st.xAmu_Model_cpst->nrSubmodels_u8 - 1)))
    {
#if (RBA_AMU_PARALLEL_MODE == STD_OFF)
        xAmu_ModelInterrupted_pst->currentCalcData_st.cntModelResumed_u16++;
#else
        xAmu_ModelInterrupted_pst->currentCalcData_st.cntModelResumed_u16 += 2;
#endif
        rba_Amu_PrvRestoreIntermediateResults( xAmu_ModelInterrupted_pst );

#if (RBA_AMU_PARALLEL_MODE == STD_ON)
        rba_Amu_Prv_xHwUnit_ast[RBA_AMU_HW_UNIT0].currentModel_pst = xAmu_ModelInterrupted_pst;
        rba_Amu_Prv_xHwUnit_ast[RBA_AMU_HW_UNIT1].currentModel_pst = xAmu_ModelInterrupted_pst;
#else
        rba_Amu_Prv_xHwUnit_ast[xAmu_ModelCalc_cpst->QueueEntry_st.xAmu_Model_cpst->idxHwUnit_en].xModelCalc_pst = xAmu_ModelInterrupted_pst;
#endif

        rba_Amu_PrvPrepCalc( xAmu_ModelInterrupted_pst );

#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
        RBA_AMU_START_STAGE_12_CALC(xAmu_ModelCalc_cpst->QueueEntry_st.xAmu_Model_cpst->idxHwUnit_en)
#else
        RBA_AMU_START_CALC
#endif

        xAmu_ModelCalc_cpst->currentCalcData_st.interruptedModel_pst = NULL_PTR;
    }
    else
    {
      (void)0;
    }
}


void rba_Amu_PrvPrepStartCalc(rba_Amu_Prv_ModelCalc_tst* const xAmu_ModelCalc_cpst)
{
#if (RBA_AMU_PARALLEL_MODE == STD_ON)
    uint16    nrTrainingPoints_u16;
    uint8     idxsubModelNum_u8;
#endif

#if (RBA_AMU_PARALLEL_MODE == STD_ON)

    idxsubModelNum_u8 = xAmu_ModelCalc_cpst->QueueEntry_st.calculatedSubModel_u8;
    nrTrainingPoints_u16 = xAmu_ModelCalc_cpst->QueueEntry_st.xAmu_Model_cpst->offsetsOfModelParameterStaticLength_ast[idxsubModelNum_u8].nrTrainingPoints_u16;

    RBA_AMU_REG_P9HIGH( RBA_AMU_HW_UNIT0, 0 )
    RBA_AMU_REG_P9LOW( RBA_AMU_HW_UNIT0, 0 )

    RBA_AMU_REG_P9HIGH( RBA_AMU_HW_UNIT1, 0 )
    RBA_AMU_REG_P9LOW( RBA_AMU_HW_UNIT1, 0 )

    RBA_AMU_REG_P8_SET( RBA_AMU_HW_UNIT0, 0  )
    RBA_AMU_REG_P8_SET( RBA_AMU_HW_UNIT1, (nrTrainingPoints_u16 >> 1)  )
#else

    RBA_AMU_REG_P9HIGH( xAmu_ModelCalc_cpst->QueueEntry_st.xAmu_Model_cpst->idxHwUnit_en, 0u )
    RBA_AMU_REG_P9LOW( xAmu_ModelCalc_cpst->QueueEntry_st.xAmu_Model_cpst->idxHwUnit_en, 0u )

    RBA_AMU_REG_P8_SET( xAmu_ModelCalc_cpst->QueueEntry_st.xAmu_Model_cpst->idxHwUnit_en, 0u )
#endif

    rba_Amu_PrvPrepCalc( xAmu_ModelCalc_cpst );

    xAmu_ModelCalc_cpst->QueueEntry_st.calcRunning_b = TRUE;

    RBA_AMU_START_CALC
}
/*!
 ***********************************************************************************************************************
 * \brief Prepare the hardware for later calculation.
 *
 * \param[in] idx_en             enumerated model name.
 * \param[in] idxHwUnit_en       AMU HW unit to be prepared.
 * \param[in] idxsubModelNum_u8  Submodel number.
 * \param[in] resume_b           TRUE: resume model calculation. FALSE. start model
 *
 * \return                      void
 *
 * This function prepares the HW unit for calculation.
 ***********************************************************************************************************************
 */
void rba_Amu_PrvPrepCalc(const rba_Amu_Prv_ModelCalc_tst *rba_AMU_ModelCalc_pst)
{
    const float32*     start_cpf;
    uint16             nrTrainingPoints_u16;
    uint8              idxsubModelNum_u8;
    rba_Amu_Prv_Model_tst  *rba_AMU_Models_pst = rba_AMU_ModelCalc_pst->QueueEntry_st.xAmu_Model_cpst;

    rba_Amu_PrvResetAmuRegisters( rba_AMU_Models_pst );

    idxsubModelNum_u8 = rba_AMU_ModelCalc_pst->QueueEntry_st.calculatedSubModel_u8;

    /* For AMU Ram or Flash: calculate the pointer to the begin of the information: "Parameter with static length" */
    start_cpf = (const float32*)(rba_AMU_Models_pst->CoeffizientSize_ast[RBA_AMU_PARAMETER_STATIC_LENGTH_E].dataAmuModel_pf32 +
                                 ((rba_AMU_Models_pst->CoeffizientSize_ast[RBA_AMU_PARAMETER_STATIC_LENGTH_E].sizeSize_u16/rba_AMU_Models_pst->nrSubmodels_u8) *  idxsubModelNum_u8));

    nrTrainingPoints_u16 = rba_AMU_Models_pst->offsetsOfModelParameterStaticLength_ast[idxsubModelNum_u8].nrTrainingPoints_u16;

   /* set input vector */
#if (RBA_AMU_CFG_INTERRUPT_MODE == STD_ON)
    RBA_AMU_REG_UPTR( rba_AMU_Models_pst->idxHwUnit_en, (rba_AMU_ModelCalc_pst->startInputVector_pf32))
#else
    RBA_AMU_REG_UPTR( rba_AMU_Models_pst->idxHwUnit_en, (rba_AMU_ModelCalc_pst->startInputVector_pf32))
#endif
    /* P4 is located one word after the begin of the information: "Parameter with static length" */
    RBA_AMU_REG_P4( rba_AMU_Models_pst->idxHwUnit_en, (*(start_cpf + 1u )))

#if (RBA_AMU_PARALLEL_MODE == STD_ON)
    /* P5 is located two words after the begin of the information: "Parameter with static length" */
    RBA_AMU_REG_P5_SET( RBA_AMU_HW_UNIT0, 0)

    RBA_AMU_REG_P5_SET( RBA_AMU_HW_UNIT1, (*(start_cpf + 2u)))

    /* set number of training points for first part*/
    RBA_AMU_REG_P6_L(   RBA_AMU_HW_UNIT0, (nrTrainingPoints_u16 >> 1u)  )
    /* set number of training points for second part*/
    RBA_AMU_REG_P6_H(   RBA_AMU_HW_UNIT1, (nrTrainingPoints_u16 ))
#else
   /* P5 is located two words after the begin of the information: "Parameter with static length" */
    RBA_AMU_REG_P5_SET( rba_AMU_Models_pst->idxHwUnit_en, (*(start_cpf + 2u)))

    RBA_AMU_REG_P6( rba_AMU_Models_pst->idxHwUnit_en, (nrTrainingPoints_u16 ))
#endif
    /* set model dimensions */
    RBA_AMU_REG_P7( rba_AMU_Models_pst->idxHwUnit_en, (rba_AMU_Models_pst->nrDimensions_u8))

    /* Normalization vector input addition */
    /* P1 is three words after the begin of the information: "Parameter with static length" */
    /* MISRA RULE 11.3 VIOLATION: cast cannot be avoided here */
    RBA_AMU_REG_P1PTR( rba_AMU_Models_pst->idxHwUnit_en, (3u))

    /* Normalization vector input multiplication */
    /* P2 is 3+nrDimensions_u8 words after the begin of the information: "Parameter with static length" */
    /* MISRA RULE 11.3 VIOLATION: cast cannot be avoided here */
    RBA_AMU_REG_P2PTR( rba_AMU_Models_pst->idxHwUnit_en, (3u + rba_AMU_Models_pst->nrDimensions_u8) )

    /* inverse length scales */
     /* LB is (nrDimensions_u8 * 2) + 3 words after the begin of the information: "Parameter with static length" */
    /* MISRA RULE 11.3 VIOLATION: cast cannot be avoided here */
    RBA_AMU_REG_LPTR( rba_AMU_Models_pst->idxHwUnit_en, ( (rba_AMU_Models_pst->nrDimensions_u8 * 2u) + 3u) )

    if( rba_AMU_ModelCalc_pst->Results_ast[idxsubModelNum_u8].CrossingStateType_en == RBA_AMU_CROSSING_ON )
    {
        RBA_AMU_REG_P10_SET( rba_AMU_Models_pst->idxHwUnit_en,  rba_AMU_ModelCalc_pst->Results_ast[idxsubModelNum_u8].CrossingValue_u32 )

        RBA_AMU_ENABLE_LIMIT( rba_AMU_Models_pst->idxHwUnit_en )
    }
    else
    {
        RBA_AMU_DISABLE_LIMIT( rba_AMU_Models_pst->idxHwUnit_en )

        RBA_AMU_REG_P10_SET( rba_AMU_Models_pst->idxHwUnit_en, 0)
    }

    RBA_AMU_REG_P10_SET( rba_AMU_Models_pst->idxHwUnit_en, (0xFFFF) )

    rba_Amu_Prv_SetRegisterP3_V( rba_AMU_Models_pst, idxsubModelNum_u8 );
}


void rba_Amu_Prv_SetRegisterP3_V(const rba_Amu_Prv_Model_tst* const xAMU_Models_cpst,
                                 uint8 idxsubModelNum_u8)
{
    const float32  *P3_pf32;
    const float32  *V_pf32;
    uint8           cntSubmodels_u8;

    uint16 mxTrainingPointsErrormodell_u16 = xAMU_Models_cpst->amuModelMetaData3_pst->mxTrainingPointsErrormodell_u16;
    uint16 mxTrainingPointsBasemodell_u16 = xAMU_Models_cpst->amuModelMetaData2_pst->mxTrainingPointsBasemodell_u16;

    P3_pf32 = xAMU_Models_cpst->CoeffizientSize_ast[RBA_AMU_PARAMETER_EXPONENT_SCALING_E].dataAmuModel_pf32;
    V_pf32 = xAMU_Models_cpst->CoeffizientSize_ast[RBA_AMU_PARAMETER_COEFFIZIENT_MATRIX_E].dataAmuModel_pf32;

    if( idxsubModelNum_u8 > 0)
    {
        /* calculate Pointers to P3 and V Parameters */
        for( cntSubmodels_u8 = 0; cntSubmodels_u8 < idxsubModelNum_u8 ; cntSubmodels_u8++)
        {
            if(cntSubmodels_u8==0)
            {
                P3_pf32 += mxTrainingPointsBasemodell_u16;
                V_pf32  += mxTrainingPointsBasemodell_u16 * xAMU_Models_cpst->nrDimensions_u8;
            }
            else
            {
                P3_pf32 += mxTrainingPointsErrormodell_u16;
                V_pf32  += mxTrainingPointsErrormodell_u16 * xAMU_Models_cpst->nrDimensions_u8;
            }
        }
    }

    if (  xAMU_Models_cpst->stInAmuRam_b == TRUE )
    {
        RBA_AMU_STREAMING_OFF_AMU( xAMU_Models_cpst->idxHwUnit_en)

        /* weight factor */
        /* For AMU Ram: calculate the pointer to the begin of the information: "Parameter with variable length" */
        /* MISRA RULE 11.3 VIOLATION: cast cannot be avoided here */
        RBA_AMU_REG_P3PTR(  xAMU_Models_cpst->idxHwUnit_en, P3_pf32)

        /* test point coordinates */
        /* For AMU Ram: calculate the pointer to the begin of the information: "Data with variable length" */
        /* MISRA RULE 11.3 VIOLATION: cast cannot be avoided here */
        RBA_AMU_REG_VPTR(  xAMU_Models_cpst->idxHwUnit_en, V_pf32)

    }
    else
    {
        /* weight factor */
        /* For Flash: calculate the pointer to the begin of the information: "Parameter with variable length" */
        /* MISRA RULE 11.4 VIOLATION: AMU Data is uint32. Cast is required  */
        RBA_AMU_REG_P3PTR_STREAMING(  xAMU_Models_cpst->idxHwUnit_en, P3_pf32 )
        /* test point coordinates */
        /* For AMU Ram or Flash: calculate the pointer to the begin of the information: "Data with variable length" */
        /* MISRA RULE 11.4 VIOLATION: AMU Data is uint32. Cast is required  */
        RBA_AMU_REG_VPTR_STREAMING(  xAMU_Models_cpst->idxHwUnit_en, V_pf32 )

        /* Start address of Parameters P3 and V must be 8-byte aligned !! */
        /*STreamM the P3 vector into a 128-byte ARAM circular FIFO*/
        RBA_AMU_STREAM_P3(  xAMU_Models_cpst->idxHwUnit_en )

        /*STreamM the 32-bit V array into a 256-byte ARAM circular FIFO*/
        RBA_AMU_STREAM_V(  xAMU_Models_cpst->idxHwUnit_en )

        /*ADMA STreamM StaRT request*/
        RBA_AMU_STREAM_START(  xAMU_Models_cpst->idxHwUnit_en )
    }
}
#if (RBA_AMU_CFG_DEV_CALC_TIME_MEASUREMENT == STD_ON)

/*!
 ***********************************************************************************************************************
 * \brief calculation of the amu execution time .
 *
 * \param[in] idx_en                       enumerated model name.
 * \param[in] idxsubModelNum_u8            Submodel.
 * \param[in] tiStartEndCalculation_u32    start of the calculation.
 * \note Will only be available if the configuration parameter "AMU computation time measurement"
 * is set to true.
 *
 ** This function prepares the HW unit for calcualtion.
 ***********************************************************************************************************************
 */
void rba_Amu_PrvTimeDiff(rba_Amu_Prv_ResultBuffer_tst *xResult_pst,
                         uint32 tiStartEndCalculation_u32)
{
    uint32   tiDifference_u32;

    tiDifference_u32 = MCU_RB_TICKS_TO_US((uint32) (Mcu_Rb_GetSysTicks() - tiStartEndCalculation_u32));

    if( tiDifference_u32 > xResult_pst->tiCalcRuntimeMax_u32 )
    {
        xResult_pst->tiCalcRuntimeMax_u32 = tiDifference_u32;
    }

    if( tiDifference_u32 < xResult_pst->tiCalcRuntimeMin_u32 )
    {
        xResult_pst->tiCalcRuntimeMin_u32 = tiDifference_u32;
    }

    /*the mean calculation time*/
    xResult_pst->tiCurrentCalculation_u32 += tiDifference_u32;
    xResult_pst->tiCurrentCalculation_u32 >>= 1u;
}
#endif


#if (RBA_AMU_CFG_INTERRUPT_MODE == STD_OFF)
/*!
 ***********************************************************************************************************************
 * \brief performs the amu calculation .
 *
 * \param[in] idx_en                        enumerated model name.
 * \param[in] idxHwUnit_en                  Hardware unit.
 * \param[in] subModelNum_u8                submodel.
 *
 * This function prepares the HW unit for calculation.
 ***********************************************************************************************************************
 */
rba_Amu_Status_ten rba_Amu_PrvCalculateModel(rba_Amu_Prv_ModelCalc_tst* const xAmu_ModelCalc_cpst)
{
    uint32                      timeout_u32;
    uint32                      tiStartTimeout_u32;
    boolean                     error_detected_b = FALSE;
    rba_Amu_Status_ten          state_en = AMU_OK_E;
    float32                     result_f32 = 0.0f;
    rba_Amu_Prv_ResultBuffer_tst*xResult_pst;
    uint8                       subModelNum_u8;

    /* current submodel */
    subModelNum_u8 = xAmu_ModelCalc_cpst->QueueEntry_st.calculatedSubModel_u8;

  /* get pointer to Result data structure */
    xResult_pst = &xAmu_ModelCalc_cpst->Results_ast[subModelNum_u8];

#if (RBA_AMU_CFG_DEV_CALC_TIME_MEASUREMENT == STD_ON)
    xResult_pst->cntWaitInLoop_u32 = 0;
#endif


    timeout_u32 = xAmu_ModelCalc_cpst->QueueEntry_st.xAmu_Model_cpst->rba_Amu_Cfg_ModelRef_cpst->modelTimeout_u16;

    SchM_Enter_Amu_Driver(); //No Task Switch between start calc and setting the calculated model.
                             //otherwise within Stop fuction there is an "Invalid model" Det

#if (RBA_AMU_PARALLEL_MODE == STD_ON)
    rba_Amu_Prv_xHwUnit_ast[RBA_AMU_HW_UNIT0].currentModel_pst = xAmu_ModelCalc_cpst;
    rba_Amu_Prv_xHwUnit_ast[RBA_AMU_HW_UNIT1].currentModel_pst = xAmu_ModelCalc_cpst;
#else
    rba_Amu_Prv_xHwUnit_ast[xAmu_ModelCalc_cpst->QueueEntry_st.xAmu_Model_cpst->idxHwUnit_en].currentModel_pst = xAmu_ModelCalc_cpst;
#endif

    rba_Amu_PrvPrepStartCalc( xAmu_ModelCalc_cpst );

    SchM_Exit_Amu_Driver();

    /* check of input data validation error */
    if( RBA_AMU_CALC_AMU_ERROR )
    {
        RBA_AMU_ERRSR( xAmu_ModelCalc_cpst->QueueEntry_st.xAmu_Model_cpst->idxHwUnit_en, xResult_pst->amuErrSr_u32)
        state_en = AMU_CALCERROR_E;
    }
    else
    {
        /* save the current timer value */
        tiStartTimeout_u32 = MCU_RB_TICKS_TO_US ( Mcu_Rb_GetSysTicks() );

        while ( RBA_AMU_WAITING && (!error_detected_b) )
        {
            /* Reduce bus/crossbar load for other CPUs.*/
            Mcu_Rb_WaitNop(8);

#if (RBA_AMU_CFG_DEV_CALC_TIME_MEASUREMENT == STD_ON)
            xResult_pst->cntWaitInLoop_u32++;
#endif

#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
            if ( (xResult_pst->CrossingStateType_en == RBA_AMU_CROSSING_ON) &&
                 ( RBA_AMU_REG_P8_GET( xAmu_ModelCalc_cpst->QueueEntry_st.xAmu_Model_cpst->idxHwUnit_en ) >
                  (RBA_AMU_REG_P10_GET( xAmu_ModelCalc_cpst->QueueEntry_st.xAmu_Model_cpst->idxHwUnit_en  ))) )
            {
                error_detected_b = TRUE;
                state_en = AMU_LIMITED_E;
            }
            else
#endif
            /* break in case of an error */
            if( RBA_AMU_CALC_AMU_ERROR  )
            {
                error_detected_b = TRUE;
                state_en = AMU_CALCERROR_E;
                RBA_AMU_ERRSR( xAmu_ModelCalc_cpst->QueueEntry_st.xAmu_Model_cpst->idxHwUnit_en, xResult_pst->amuErrSr_u32)
            }
            /* set timeout flag if Amu calculation is not finished within "timeout_u16 us" */
            else if( (MCU_RB_TICKS_TO_US (Mcu_Rb_GetSysTicks())  >  (tiStartTimeout_u32 + timeout_u32) ))
            {
                error_detected_b = TRUE;

                RBA_AMU_RESET_AMU_STAGE(xAmu_ModelCalc_cpst->QueueEntry_st.xAmu_Model_cpst->idxHwUnit_en)

                state_en = AMU_CALCTIMEOUT_E;
            }
            else
            {
                state_en = AMU_OK_E;
            }
        }
    }


    SchM_Enter_Amu_Driver();

    rba_Amu_Prv_xHwUnit_ast[RBA_AMU_HW_UNIT0].currentModel_pst = NULL_PTR;

    rba_Amu_Prv_xHwUnit_ast[RBA_AMU_HW_UNIT1].currentModel_pst = NULL_PTR;

    if(state_en == AMU_OK_E)
    {

#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
        if (xResult_pst->CrossingStateType_en == RBA_AMU_CROSSING_OFF)
        {
            result_f32 = RBA_AMU_REG_RESULT( xAmu_ModelCalc_cpst->QueueEntry_st.xAmu_Model_cpst->idxHwUnit_en )
        }
        else
        {
            result_f32 = RBA_AMU_REG_INTERMED_RESULT( xAmu_ModelCalc_cpst->QueueEntry_st.xAmu_Model_cpst->idxHwUnit_en );
        }
#else

#endif


#if   (RBA_AMU_PARALLEL_MODE == STD_OFF)
        if(xResult_pst->rba_Amu_Valid_b[xAmu_ModelCalc_cpst->QueueEntry_st.xAmu_Model_cpst->idxHwUnit_en] == FALSE)
        {
            result_f32 = RBA_AMU_REG_RESULT( xAmu_ModelCalc_cpst->QueueEntry_st.xAmu_Model_cpst->idxHwUnit_en )
            xResult_pst->subModelResult_f32[xAmu_ModelCalc_cpst->QueueEntry_st.xAmu_Model_cpst->idxHwUnit_en] = result_f32;

        }
        else
        {
            result_f32 = xResult_pst->subModelResult_f32[xAmu_ModelCalc_cpst->QueueEntry_st.xAmu_Model_cpst->idxHwUnit_en];
            xResult_pst->rba_Amu_Valid_b[xAmu_ModelCalc_cpst->QueueEntry_st.xAmu_Model_cpst->idxHwUnit_en] = FALSE;

        }

        /* update result buffer with submodel calculation result */
        rba_Amu_ModelCalcIndex_acst [xAmu_ModelCalc_cpst->idxModelCalcCfg_u8].calcResultBuffer_pf32[0] += result_f32;
#else

        if(xResult_pst->rba_Amu_Valid_b[RBA_AMU_HW_UNIT0] == FALSE)
        {
            result_f32 =RBA_AMU_REG_RESULT( RBA_AMU_HW_UNIT0 )
            xResult_pst->subModelResult_f32[RBA_AMU_HW_UNIT0] = result_f32;

        }
        else
        {
            result_f32 = xResult_pst->subModelResult_f32[RBA_AMU_HW_UNIT0];
            xResult_pst->rba_Amu_Valid_b[RBA_AMU_HW_UNIT0] = FALSE;

        }

        rba_Amu_ModelCalcIndex_acst [xAmu_ModelCalc_cpst->idxModelCalcCfg_u8].calcResultBuffer_pf32[0] += result_f32;


        if(xResult_pst->rba_Amu_Valid_b[RBA_AMU_HW_UNIT1] == FALSE)
        {
            result_f32 = RBA_AMU_REG_RESULT( RBA_AMU_HW_UNIT1 )
            xResult_pst->subModelResult_f32[RBA_AMU_HW_UNIT1] = result_f32;

        }
        else
        {
            result_f32 = xResult_pst->subModelResult_f32[RBA_AMU_HW_UNIT1];
            xResult_pst->rba_Amu_Valid_b[RBA_AMU_HW_UNIT1] = FALSE;

        }

        /* update result buffer with submodel calculation result */
        rba_Amu_ModelCalcIndex_acst [xAmu_ModelCalc_cpst->idxModelCalcCfg_u8].calcResultBuffer_pf32[0] += result_f32;


#endif
}

#if  (RBA_AMU_PARALLEL_MODE == STD_OFF)
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
    else if ( state_en == AMU_INPLIMIT_E)
    {
        xResult_pst->subModelResult_f32[xAmu_ModelCalc_cpst->QueueEntry_st.xAmu_Model_cpst->idxHwUnit_en] =
                   RBA_AMU_REG_INTERMED_RESULT( xAmu_ModelCalc_cpst->QueueEntry_st.xAmu_Model_cpst->idxHwUnit_en );

        state_en = AMU_OK_E;
    }
    else
    {
        ;
    }
#endif
#endif // TODO: SSSS

    rba_Amu_PrvCheckOfInterruptionAndResume( xAmu_ModelCalc_cpst );

    SchM_Exit_Amu_Driver();

    return state_en;
}





#endif


#if (RBA_AMU_CFG_INTERRUPT_MODE == STD_OFF)
/*!
 ***********************************************************************************************************************
 * \brief start synchronous calculation.
 *
 * \param[in] idx_en              enumerated model name.
 * \param[in] idxHwUnit_en        HW Unit
 * \param[in] subModelNum_u8      Submmu model.
 *

 * start synchronous calculation.
 ***********************************************************************************************************************
 */
rba_Amu_Status_ten rba_Amu_PrvCalculate(rba_Amu_Prv_ModelCalc_tst* xAmu_ModelCalc_cpst)
{
    rba_Amu_Status_ten          calc_state_en;
     uint8                      subModelNum_u8;
    rba_Amu_Prv_ResultBuffer_tst*xResult_cpst;
#if (RBA_AMU_CFG_DEV_CALC_TIME_MEASUREMENT == STD_ON)
    uint32                      tiStartEndCalculation_u32 = Mcu_Rb_GetSysTicks();
#endif

    subModelNum_u8 = xAmu_ModelCalc_cpst->QueueEntry_st.calculatedSubModel_u8;

    xResult_cpst = &xAmu_ModelCalc_cpst->Results_ast[subModelNum_u8];

    calc_state_en = rba_Amu_PrvCalculateModel( xAmu_ModelCalc_cpst );

#if (RBA_AMU_CFG_DEV_CALC_TIME_MEASUREMENT == STD_ON)
     rba_Amu_PrvTimeDiff( xResult_cpst, tiStartEndCalculation_u32);
#endif

    if ( calc_state_en != AMU_OK_E )
    {
        xResult_cpst->subModelResult_f32[0] = 0.0f;
        xResult_cpst->subModelResult_f32[1] = 0.0f;

        /*In case JDP Streaming is active, ADMA must be reset, to release the AMU hardware */
        RBA_AMU_STREAM_STOP(xAmu_ModelCalc_cpst->QueueEntry_st.xAmu_Model_cpst->idxHwUnit_en)

#if (RBA_AMU_CFG_DEV_ERROR_DETECT == STD_ON)
        rba_Amu_PrvErrorHandling( xResult_cpst, calc_state_en );
#endif
    }

    return (calc_state_en);
}
#endif


#if (RBA_AMU_CFG_DEV_ERROR_DETECT == STD_ON)

/**
 ***********************************************************************************************************************
 * interpretation of calculation errors
 *
 * This interface is only present if RBA_AMU_CFG_DEV_ERROR_DETECT is configured to ON.
 *
 * \param[in]   xResult_cpst            Pinter to the result buffer
 * \param[in]   calc_state_en           calculation state
 ***********************************************************************************************************************
 **/
void rba_Amu_PrvErrorHandling(const rba_Amu_Prv_ResultBuffer_tst* const xResult_cpst, rba_Amu_Status_ten calc_state_en)
{

    uint32  errsr_u32 = xResult_cpst->amuErrSr_u32;

#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)


    if( ((errsr_u32 >> RBA_REG_AMU_EER_INAN_POS) & 1u) != 0u )
    {
        (void)Det_ReportError(RBA_AMU_MODULE_ID,
                              RBA_AMU_INSTANCE_ID,
                              RBA_AMU_APIID_PRVERRORHANDLING,
                              RBA_AMU_E_NAN_E);
    }
    else if( ((errsr_u32 >> RBA_REG_AMU_EER_IINF_POS) & 1u) != 0u )
    {
        (void)Det_ReportError(RBA_AMU_MODULE_ID,
                              RBA_AMU_INSTANCE_ID,
                              RBA_AMU_APIID_PRVERRORHANDLING,
                              RBA_AMU_E_IINF_E);
    }
    else if( ((errsr_u32 >> RBA_REG_AMU_EER_OOV_POS) & 1u) != 0u )
    {
        (void)Det_ReportError(RBA_AMU_MODULE_ID,
                              RBA_AMU_INSTANCE_ID,
                              RBA_AMU_APIID_PRVERRORHANDLING,
                              RBA_AMU_E_OOV_E);
    }
    else if( ((errsr_u32 >> RBA_REG_AMU_EER_ME_POS) & 1u) != 0u)
     {
        (void)Det_ReportError(RBA_AMU_MODULE_ID,
                              RBA_AMU_INSTANCE_ID,
                              RBA_AMU_APIID_PRVERRORHANDLING,
                              RBA_AMU_E_ME_E);
     }
    else if( ((errsr_u32 >> RBA_REG_AMU_EER_DENORM_POS) & 1u) != 0u)
     {
        (void)Det_ReportError(RBA_AMU_MODULE_ID,
                              RBA_AMU_INSTANCE_ID,
                              RBA_AMU_APIID_PRVERRORHANDLING,
                              RBA_AMU_E_DENORM_E);
     }
    else if( calc_state_en == AMU_CALCTIMEOUT_E)
    {
        (void)Det_ReportError(RBA_AMU_MODULE_ID,
                              RBA_AMU_INSTANCE_ID,
                              RBA_AMU_APIID_PRVERRORHANDLING,
                              RBA_AMU_E_CALC_TIMEMOUT);
    }
    else
    {
        (void)Det_ReportError(RBA_AMU_MODULE_ID, RBA_AMU_INSTANCE_ID, RBA_AMU_APIID_PRVERRORHANDLING, RBA_AMU_E_CALC_ERROR);
    }

#else


    if( ((errsr_u32 >> RBA_REG_AMU2_ASEIRCH0_IDVERR_POS) & 1u) != 0u )
    {
        (void)Det_ReportError(RBA_AMU_MODULE_ID,
                              RBA_AMU_INSTANCE_ID,
                              RBA_AMU_APIID_PRVERRORHANDLING,
                              RBA_AMU_E_IINF_E);
    }
    else if(((errsr_u32 >> RBA_REG_AMU2_ASEIRCH0_OVIRQ_POS) & 1u) != 0u )
    {
        (void)Det_ReportError(RBA_AMU_MODULE_ID,
                              RBA_AMU_INSTANCE_ID,
                              RBA_AMU_APIID_PRVERRORHANDLING,
                              RBA_AMU_E_OOV_E);
    }
    else if(((errsr_u32 >> RBA_REG_AMU2_ASEIRCH0_RGCERR_POS) & 1u) != 0u )
    {
        (void)Det_ReportError(RBA_AMU_MODULE_ID,
                              RBA_AMU_INSTANCE_ID,
                              RBA_AMU_APIID_PRVERRORHANDLING,
                              RBA_AMU_E_REGISTER_CONFLICT_E);
    }
    else if( calc_state_en == AMU_CALCTIMEOUT_E)
    {
        (void)Det_ReportError(RBA_AMU_MODULE_ID,
                              RBA_AMU_INSTANCE_ID,
                              RBA_AMU_APIID_PRVERRORHANDLING,
                              RBA_AMU_E_CALC_TIMEMOUT);
    }
    else
    {
        (void)Det_ReportError(RBA_AMU_MODULE_ID,
                              RBA_AMU_INSTANCE_ID,
                              RBA_AMU_APIID_PRVERRORHANDLING,
                              RBA_AMU_E_CALC_ERROR);
    }


    if(((errsr_u32 >> RBA_REG_AMU2_ASEIRCH0_S1AFLT_POS) & 1u) != 0u )
    {
        (void)Det_ReportError(RBA_AMU_MODULE_ID,
                              RBA_AMU_INSTANCE_ID,
                              RBA_AMU_APIID_PRVERRORHANDLING,
                              RBA_AMU_E_S1AFLT_E);
    }
    if(((errsr_u32 >> RBA_REG_AMU2_ASEIRCH0_S23AFLT_POS) & 1u) != 0u )
    {
        (void)Det_ReportError(RBA_AMU_MODULE_ID,
                              RBA_AMU_INSTANCE_ID,
                              RBA_AMU_APIID_PRVERRORHANDLING,
                              RBA_AMU_E_S2AFLT_E);
    }
#endif
}
#endif



void rba_Amu_PrvInitRegisters( void )
{
   RBA_AMU_REG_CTRL1
}


/**
 ***********************************************************************************************************************
 * Initialization of Hardware registers
 *
 * \param[in]   xAmu_Model_pst                    enumerated model name
 *
 * \return void
 ***********************************************************************************************************************
 */
void rba_Amu_PrvResetAmuRegisters(const rba_Amu_Prv_Model_tst* const xAmu_Model_pst)
{
#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

    RBA_AMU_REG_CTRL1

    switch(xAmu_Model_pst->rba_Amu_StartSpeed_en)
     {
         case RBA_AMU_CALCSPEED_FULL_E:
         {
             RBA_AMU_CALC_START_SPEED_FULL
             break;
         }
         case RBA_AMU_CALCSPEED_HALF_E:
         {
             RBA_AMU_CALC_START_SPEED_4_8
             break;
         }
         case RBA_AMU_CALCSPEED_QUARTER_E:
         {
             RBA_AMU_CALC_START_SPEED_2_8
             break;
         }
         case RBA_AMU_CALCSPEED_ONE_8TH_E:
         {
             RBA_AMU_CALC_START_SPEED_1_8
             break;
         }

         default:
         break;
     }

    switch(xAmu_Model_pst->rba_Amu_MaxSpeed_en)
     {
         case RBA_AMU_CALCSPEED_FULL_E:
         {
             RBA_AMU_CALC_MAX_SPEED_FULL
             break;
         }
         case RBA_AMU_CALCSPEED_HALF_E:
         {
             RBA_AMU_CALC_MAX_SPEED_4_8
             break;
         }
         case RBA_AMU_CALCSPEED_QUARTER_E:
         {
             RBA_AMU_CALC_MAX_SPEED_2_8
             break;
         }
         case RBA_AMU_CALCSPEED_ONE_8TH_E:
         {
             RBA_AMU_CALC_MAX_SPEED_1_8
             break;
         }

         default:
         break;
     }

    /*clear alu DoNe Interrupt Request*/
    AMU[xAmu_Model_pst->idxHwUnit_en].SEIRCH |= (1uL << RBA_REG_AMU2_SEIRCH0_DNIRQ_POS);

    /*clear alu N Crossing Interrupt Request*/
    AMU[xAmu_Model_pst->idxHwUnit_en].SEIRCH |= (1uL << RBA_REG_AMU2_SEIRCH0_NCIRQ_POS);

    /*clear alu OVerflow Interrupt Request*/
    AMU[xAmu_Model_pst->idxHwUnit_en].SEIRCH |= (1uL << RBA_REG_AMU2_SEIRCH0_OVIRQ_POS);

    /*clear alu ERror Interrupt Request*/
    AMU[xAmu_Model_pst->idxHwUnit_en].SEIRCH |= (1uL << RBA_REG_AMU2_SEIRCH0_AEIRQ_POS);

    /*clear ADma Interrupt Request*/
    AMU[xAmu_Model_pst->idxHwUnit_en].SEIRCH |= (1uL << RBA_REG_AMU2_SEIRCH0_ADIRQ_POS);

#if (RBA_AMU_CFG_INTERRUPT_MODE == STD_ON)
    /*enable amu ERror Interrupt request configuration */
    AMU[xAmu_Model_pst->idxHwUnit_en].CCR1CH |= (1uL << RBA_REG_AMU2_CCR1CH0_AEICFG_POS);

   /*enable amu OVerflow Interrupt ConFiGuration */
    AMU[xAmu_Model_pst->idxHwUnit_en].CCR1CH |= (1uL << RBA_REG_AMU2_CCR1CH0_OVICFG_POS);

   /*enable amu  DoNe Interrupt request configuration */
    AMU[xAmu_Model_pst->idxHwUnit_en].CCR1CH |= (1uL << RBA_REG_AMU2_CCR1CH0_DNICFG_POS);
#endif

#else
    RBA_AMU_REG_P10_SET( xAmu_Model_pst->idxHwUnit_en, (0xFFFF) )

    switch(xAmu_Model_pst->rba_Amu_CalcSpeedClockPerCycle_en)
    {
        case RBA_AMU_CALCSPEED_1CLOCKCYCLE_E:
        {
            RBA_AMU_CALC_MAX_SPEED_CTRL_1ClC_SET
            break;
        }
        case RBA_AMU_CALCSPEED_2CLOCKCYCLE_E:
        {
            RBA_AMU_CALC_MAX_SPEED_CTRL_2ClC_SET
            break;
        }
        case RBA_AMU_CALCSPEED_3CLOCKCYCLE_E:
         {
             RBA_AMU_CALC_MAX_SPEED_CTRL_3ClC_SET
             break;
         }
        case RBA_AMU_CALCSPEED_4CLOCKCYCLE_E:
         {
             RBA_AMU_CALC_MAX_SPEED_CTRL_4ClC_SET
             break;
         }
        case RBA_AMU_CALCSPEED_5CLOCKCYCLE_E:
         {
             RBA_AMU_CALC_MAX_SPEED_CTRL_5ClC_SET
             break;
         }
        case RBA_AMU_CALCSPEED_6CLOCKCYCLE_E:
         {
             RBA_AMU_CALC_MAX_SPEED_CTRL_6ClC_SET
             break;
         }
        case RBA_AMU_CALCSPEED_7CLOCKCYCLE_E:
         {
             RBA_AMU_CALC_MAX_SPEED_CTRL_7ClC_SET
             break;
         }
         case RBA_AMU_CALCSPEED_8CLOCKCYCLE_E:
         {
             RBA_AMU_CALC_MAX_SPEED_CTRL_8ClC_SET
             break;
         }
        default:
        break;
    }

    switch(xAmu_Model_pst->rba_Amu_CalcSpeed_en)
    {
        case RBA_AMU_CALCSPEED_FULL_E:
        {
            RBA_AMU_CALC_SPEED_FULL_SET
            break;
        }
        case RBA_AMU_CALCSPEED_HALF_E:
        {
            RBA_AMU_CALC_SPEED_HALF_SET
            break;
        }
        case RBA_AMU_CALCSPEED_QUARTER_E:
         {
             RBA_AMU_CALC_SPEED_QUARTER_SET
            break;
         }
         case RBA_AMU_CALCSPEED_ONE_8TH_E:
         {
         	RBA_AMU_CALC_SPEED_ONE_8TH_SET
            break;
         }
        default:
        break;
    }

#endif
}

#if (RBA_AMU_CFG_INTERRUPT_MODE == STD_ON)

void rba_Amu_PrvSetResultBufferAt(uint8 idx_u8, uint8 idxResultBuffer_u8, float32 value_f32)
{
    rba_Amu_ModelCalcIndex_acst [idx_u8].calcResultBuffer_pf32[ idxResultBuffer_u8 ] =  value_f32;
}


void rba_Amu_PrvSetStateBufferAt(uint8 idx_u8,
                                        uint8 idxResultBuffer_u8,
                                        const rba_Amu_Prv_QueueEntry_tst* const xQueueEntry_cpst)
{
    if (xQueueEntry_cpst->inputLimited_b == TRUE)
    {
        rba_Amu_ModelCalcIndex_acst[ idx_u8 ].calcStateBuffer_u32[ idxResultBuffer_u8 ]  = (uint32)AMU_INPLIMIT_E;
    }
    else
    {
        rba_Amu_ModelCalcIndex_acst[ idx_u8 ].calcStateBuffer_u32[ idxResultBuffer_u8 ]  = (uint32)AMU_OK_E;
    }
}
#endif

#endif //RBA_AMU_CFG_USED


/*! @} */

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/

