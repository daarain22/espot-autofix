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


/*!
 * \rba_comp rba_Amu_Queue
 *  @{
 */

/*
 ***********************************************************************************************************************
 * Includes
 ***********************************************************************************************************************
*/
#include "rba_Amu_Queue.h"
#include "rba_Amu_Prv.h"
#include "rba_Amu_Cfg_Prv.h"

#if (RBA_AMU_CFG_USED == STD_ON)
#if (RBA_AMU_CFG_INTERRUPT_MODE == STD_ON)

/*
 ***********************************************************************************************************************
 * Variables
 ***********************************************************************************************************************
*/
#define RBA_AMU_START_RAM1_CLEARED_UNSPECIFIED
#include "rba_Amu_MemMap.h"
rba_Amu_Prv_QueueEntry_tst rba_Amu_Queue_ast[RBA_AMU_CFG_LAST_MODEL_NUMBER];
#define RBA_AMU_STOP_RAM1_CLEARED_UNSPECIFIED
#include "rba_Amu_MemMap.h"

/*
 ***********************************************************************************************************************
 * Functions
 ***********************************************************************************************************************
*/



/*!
 ***********************************************************************************************************************
 * \brief Queue Initialisation function.
 *
 *
 ***********************************************************************************************************************
 */
void rba_Amu_Prv_Queue_Init(void)
{
    uint8 idxTempBuffers_u8;
    for (idxTempBuffers_u8 = 0; idxTempBuffers_u8 < (uint8)RBA_AMU_CFG_LAST_MODEL_NUMBER; idxTempBuffers_u8++)
    {
        rba_Amu_Queue_ast[idxTempBuffers_u8].xAmu_Model_cpst             = NULL_PTR;
        rba_Amu_Queue_ast[idxTempBuffers_u8].amuCalcPriority_u32         = 0;
        rba_Amu_Queue_ast[idxTempBuffers_u8].calculatedSubModel_u8       = 0;
        rba_Amu_Queue_ast[idxTempBuffers_u8].amuCalcState_en             = RBA_AMU_QUEUEENTRY_AVAILABLE;
    }
}


void rba_Amu_Prv_Queue_InitEntry(rba_Amu_Prv_QueueEntry_tst *xQueueEntry_pst )
{
    /* MR12 RULE 11.3 VIOLATION:  cast cannot be avoided here */
    rba_BswSrv_MemSet32((uint32*)xQueueEntry_pst, 0,  sizeof(rba_Amu_Prv_QueueEntry_tst) );
}


/*!
 ***********************************************************************************************************************
 * \brief Add model to queue.
 *
 * \param[in]   rba_Amu_Model_pst  Pointer to the model to be inserted
 ***********************************************************************************************************************
 */
void rba_Amu_Prv_Queue_InitModelCalculation(rba_Amu_Prv_Model_tst *rba_Amu_Model_pst,
                                            rba_Amu_Prv_ModelCalc_tst *ModelCalc_pst,
                                            const float32* inputVector_pu32,
                                            uint8 nrInpuctVectors_u8)
{
    ModelCalc_pst->QueueEntry_st.xAmu_Model_cpst       = rba_Amu_Model_pst;
    ModelCalc_pst->QueueEntry_st.nrSubmodels_u8        = rba_Amu_Model_pst->nrSubmodels_u8;
    ModelCalc_pst->QueueEntry_st.amuCalcState_en       = RBA_AMU_QUEUEENTRY_PENDING;
    ModelCalc_pst->QueueEntry_st.amuCalcPriority_u32   = rba_Amu_ModelCalcIndex_acst [ModelCalc_pst->idxModelCalcCfg_u8].ModelPriority_u32;
    ModelCalc_pst->QueueEntry_st.inputVect_pf32        = inputVector_pu32;
    ModelCalc_pst->QueueEntry_st.nrInpuctVectors_u8    = nrInpuctVectors_u8;
    ModelCalc_pst->QueueEntry_st.calculationResultState_tst  = AMU_OK_E;

#if (RBA_AMU_CFG_DEV_CALC_TIME_MEASUREMENT == STD_ON)
    ModelCalc_pst->QueueEntry_st.tiStartCalculation_u32 = Mcu_Rb_GetSysTicks();
#endif
}


rba_Amu_Prv_ModelCalc_tst* rba_Amu_Prv_Queue_FindHighestPriorityQueueEntry( void )
{
    uint8                       loopCnt_u8;
    rba_Amu_Prv_QueueEntry_tst  *xQueueEntry_pst;

    for (loopCnt_u8 = 0; loopCnt_u8 < (uint8)RBA_AMU_CFG_LAST_MODEL_CALCULATION_NUMBER; loopCnt_u8++)
    {
        xQueueEntry_pst = &rba_Amu_Prv_xModelCalcs_ast[loopCnt_u8].QueueEntry_st;

        if( xQueueEntry_pst->amuCalcState_en == RBA_AMU_QUEUEENTRY_PENDING)
        {
            xQueueEntry_pst->idxModelCalc_u8 = loopCnt_u8;

             /*Prepare the indexes (Sub)model  and Input Vector for the next calculation  */
            rba_Amu_Prv_Queue_PrepareNextQueueData( xQueueEntry_pst );

            if ( xQueueEntry_pst->amuCalcState_en == RBA_AMU_QUEUEENTRY_FINISHED)
            {
                return NULL_PTR;
            }
            else
            {
                return &rba_Amu_Prv_xModelCalcs_ast[loopCnt_u8];
            }
        }
    }


    return NULL_PTR;
}


/*!
 ***********************************************************************************************************************
 * \brief returns index of queue elemen having state RBA_AMU_QUEUEENTRY_PENDING
 *
 * \param[in]   idx_RegisterBuffer  queue index
 * \retval  E_OK        element with state RBA_AMU_QUEUEENTRY_PENDING available
 * \retval  E_NOT_OK    no pending queue element available
 ***********************************************************************************************************************
 */
void rba_Amu_Prv_Queue_PrepareNextQueueData( rba_Amu_Prv_QueueEntry_tst  *xQueueEntry_pst )
{

    switch( xQueueEntry_pst->amuCalcState_en )
    {
        case RBA_AMU_QUEUEENTRY_PENDING:
        case RBA_AMU_QUEUEENTRY_STOPPED:
        {
            xQueueEntry_pst->calculatedSubModel_u8 = 0;
            xQueueEntry_pst->currentInpuctVectors_u8 = 0;


            rba_Amu_Prv_Queue_PrepareInputVector( xQueueEntry_pst );


        xQueueEntry_pst->amuCalcState_en = RBA_AMU_QUEUEENTRY_CALCUALTING;

        }
        break;

        case RBA_AMU_QUEUEENTRY_CALCUALTING:
        {
             xQueueEntry_pst->calculatedSubModel_u8++;
             if  ((xQueueEntry_pst->calculatedSubModel_u8 ) >= (xQueueEntry_pst->nrSubmodels_u8 ) )
             {
                    xQueueEntry_pst->calculatedSubModel_u8 = 0;
                    xQueueEntry_pst->currentInpuctVectors_u8++;

                    rba_Amu_Prv_Queue_PrepareInputVector( xQueueEntry_pst );

                    if (  xQueueEntry_pst->currentInpuctVectors_u8 >= xQueueEntry_pst->nrInpuctVectors_u8  )
                    {
                        xQueueEntry_pst->amuCalcState_en = RBA_AMU_QUEUEENTRY_FINISHED;
                    }
             }
             else
             {
                xQueueEntry_pst->amuCalcState_en = RBA_AMU_QUEUEENTRY_CALCUALTING;
             }

#if (RBA_AMU_CFG_DEV_CALC_TIME_MEASUREMENT == STD_ON)
             xQueueEntry_pst->tiCurrentCalculation_u32 = MCU_RB_TICKS_TO_US( (uint32)(Mcu_Rb_GetSysTicks() - xQueueEntry_pst->tiStartCalculation_u32));
#endif

        }
        break;

        default:
        break;
    }
}



void rba_Amu_Prv_Queue_PrepareInputVector( rba_Amu_Prv_QueueEntry_tst  *xQueueEntry_pst )
{
    rba_Amu_Status_ten state_en;

    /* use the same Input Vector for all Gradients calculations */
   if( rba_Amu_Prv_xModelCalcs_ast[xQueueEntry_pst->idxModelCalc_u8].GradientClacState_en != RBA_AMU_MODEL_GRAD_CALC_MODIFIED_P3_E)
   {
        /* copy input vector to RAM - DMA usage not possible due to alignment */
        /* MISRA RULE 11.4 VIOLATION: cast cannot be avoided here */
        rba_BswSrv_MemCopy32(
                (uint32*)&rba_Amu_Prv_xModelCalcs_ast[xQueueEntry_pst->idxModelCalc_u8].startInputVector_pf32[0],
                (const uint32*)xQueueEntry_pst->inputVect_pf32,
                xQueueEntry_pst->xAmu_Model_cpst->nrDimensions_u8 * sizeof(float32));

        state_en = rba_Amu_PrvLimitInputVector( xQueueEntry_pst->xAmu_Model_cpst,
                    &rba_Amu_Prv_xModelCalcs_ast[xQueueEntry_pst->idxModelCalc_u8].startInputVector_pf32[0]);

        if (state_en == AMU_INPLIMIT_E)
        {
            xQueueEntry_pst->inputLimited_b = TRUE;
        }
   }
}
#endif

#endif // (RBA_AMU_CFG_USED == STD_ON)

/*! @} */


/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/

