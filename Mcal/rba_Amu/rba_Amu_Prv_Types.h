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


#ifndef RBA_AMU_PRV_TYPES_H
#define RBA_AMU_PRV_TYPES_H

///////////////////////////////////////////////////////////////////////////////
// This file supports AMU data format 2.0 !!!!
///////////////////////////////////////////////////////////////////////////////

// This file encapsulates all rba_Amu types.

//- Includes ------------------------------------------------------------------
/*!
 * \rba_comp rba_Amu_Prv_Types
 *  @{
 */


#include "Mcu.h"
#include "Mcu_Cfg_Machine.h"
#include "rba_Amu_Types.h"
#include "rba_Amu_Cfg.h"
#include "rba_Amu_Cfg_Prv.h"
//- Typedefs ------------------------------------------------------------------

#define RBA_AMU_CFG_MAX_SUBMODEL        (5uL)
#define RBA_AMU_CFG_MAX_MAX_DIMENSIONS  (10uL)

#if (RBA_AMU_CFG_USED == STD_ON)

#define RBA_AMU_PRV_TYPES_BOXCOX_NONE   (0u)  //!<No box cox revert calculation
#define RBA_AMU_PRV_TYPES_BOXCOX_1_Y    (1u)  //!<Box Cox revert Type:  "1-1/y - do 1/(1-y) "
#define RBA_AMU_PRV_TYPES_BOXCOX_1_SQRT (2u)  //
#define RBA_AMU_PRV_TYPES_BOXCOX_LN     (4u)  //!<Box Cox revert Type:  "ln(y) - do exp(y)"
#define RBA_AMU_PRV_TYPES_BOXCOX_LOG2   (16u) //


/***********************************************************************************
    Structure of AMU-Data
***********************************************************************************/




/*
 ***************************************************************************************************
 * Type definition
 ***************************************************************************************************
 */




//! \brief Data type used to identify a hardware unit.

#define RBA_AMU_HW_UNIT0 0
#define RBA_AMU_HW_UNIT1 1










typedef  struct rba_Amu_Prv_Model_tst rba_Amu_Prv_Model_tst;
typedef  struct rba_Amu_Prv_ModelCalc_tst rba_Amu_Prv_ModelCalc_tst;

//! \brief Data type used to access the meta information of the AMU data.
typedef struct                                  /* meta data 3 */
{
 uint8   y_Transformation_u8;
 uint8   cntGradDirections_u8;
 uint16  mxTrainingPointsBasemodell_u16;
} rba_Amu_Prv_ModelParser_ModelMetaData2_tst;

//! \brief Data type used to access the meta information of the AMU data.
typedef struct                                  /* meta data 3 */
{
 uint16  mxTrainingPointsErrormodell_u16;
 uint8   mxcntErrorModels_u8;
 uint8   dataTypeVMatrix_u8;
} rba_Amu_Prv_ModelParser_ModelMetaData3_tst;


//! \brief This data type is used to store a model configuration.
typedef struct
{
  uint16 OffsetMemory_u16;             /*  offset into Memory Flash / AMU RAM */
  uint16 idxAmuData_u16;               /* Index into AmuData */
  uint8  Alignment_u8;
}  st_rba_Index_tst;

//! \brief This data type describes the model queue states.
typedef enum
{
    RBA_AMU_QUEUEENTRY_AVAILABLE = 0,           //!< Queue entry available
	RBA_AMU_QUEUEENTRY_PENDING,                 //!< Queue entry not available, waiting for calculation
    RBA_AMU_QUEUEENTRY_BUSY,                    //!< Queue entry is in calculation
    RBA_AMU_QUEUEENTRY_STOPPED,                  //!< Queue entry calculation is stopped
    RBA_AMU_QUEUEENTRY_READY,           //!< Queue entry available
    RBA_AMU_QUEUEENTRY_CALCUALTING,
    RBA_AMU_QUEUEENTRY_FINISHED
} rba_Amu_Prv_CalcState_ten;


typedef enum
{
    RBA_AMU_MODEL_GRAD_CALC_INIT_E = 0,
    RBA_AMU_MODEL_GRAD_CALC_MODIFIED_P3_E,
    RBA_AMU_MODEL_GRAD_CALC_MODIFIED_P3_DMA_TRANSFER_FINISHED_E,
    RBA_AMU_MODEL_GRAD_CALC_FINISH_E
} rba_Amu_Prv_GradCalcState_ten;

//! \brief This data type describes the possible Model calculation states.
typedef enum
{
    AMU_MODEL_PARSE_NOK_E = 0,
    AMU_MODEL_PARSE_OK_E
}
rba_Amu_ModelParseState_ten;


//! \brief This data type is used to store the information of a queue entry.
typedef struct
{
    uint32                              amuCalcPriority_u32;               //!< Queue entry Priority
    rba_Amu_Prv_CalcState_ten           amuCalcState_en;                        //!< Queue entry state
    rba_Amu_Prv_Model_tst               *xAmu_Model_cpst;                  //!< Queue entry submodel number
    uint8                               nrSubmodels_u8;                  //!< Queue entry submodel number
    uint8                               idxResultBuffer_u8;                  //!< Queue entry submodel number
    const float32*                      inputVect_pf32;
    rba_Amu_Status_ten                  perVectorResultState_au8[10];
    rba_Amu_Status_ten                  calculationResultState_tst;
    uint8                               nrInpuctVectors_u8;                 //!<  Number of inputvectors to be calculated.
    uint8                               calculatedSubModel_u8;                  //!< Queue entry submodel number
    uint8                               currentInpuctVectors_u8;
    uint8                               submodelFinishedPerVector_au8[10];
    uint8                               finishedVectorCalculation_u8;
    uint8                               idxModelCalc_u8;
    boolean                             calcRunning_b;
    boolean                             inputLimited_b;
#if (RBA_AMU_CFG_DEV_CALC_TIME_MEASUREMENT == STD_ON)
    uint32                              tiCurrentCalculation_u32;
    uint32                              tiStartCalculation_u32;
    uint8                               cntCalculations;
#endif

} rba_Amu_Prv_QueueEntry_tst;



//! \brief This data type is used to store a model configuration.
typedef struct
{
  uint16 OffsetMemory_u16;             /*  offset into Memory Flash / AMU RAM */
  uint16 idxAmuData_u16;               /* Index into AmuData */
  uint16 nrTrainingPoints_u16;         /* Number of Training Points of the model */
}  st_rba_OffsetStaticData_tst;



//! \brief This data type describes the possible Submodel calculation results.
typedef enum
{
  RBA_AMU_SUB_MODEL_OK,               //!< SubModel calculation complete.
  RBA_AMU_SUB_MODEL_PENDING,          //!< SubModel calculation is pending.
  RBA_AMU_SUB_MODEL_FAILED            //!< SubModel calculation has failed.
} Amu_SubModelResultType_ten;



//! \brief This data type describes the possible Submodel calculation results.
typedef enum
{
  RBA_AMU_MODEL_IDLE = 0,         //!< Model calculation idle.
  RBA_AMU_MODEL_STOPED            //!< Model calculation stopped.
} Amu_ModelCalculationStateType_ten;

//! \brief This data type describes the possible Submodel calculation results.
typedef enum
{
  RBA_AMU_PARAMETER_STATIC_LENGTH_E = 0,
  RBA_AMU_PARAMETER_COEFFIZIENT_MATRIX_E,
  RBA_AMU_PARAMETER_EXPONENT_SCALING_E,
  RBA_AMU_PARAMETER_EXPONENT_SCALING_GRADIENTS_E
} Amu_ModelModelParameterSizeType_ten;

//! \brief This data type is used to store hardware unit state information and runtime measurement of the ISR.
typedef struct
{
  const float32       *dataAmuModel_pf32;
  const float32       *dataAmuModelFlash_pf32;
  uint16              sizeSize_u16;
} rba_Amu_Prv_Types_ParameterData_ten;



#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
typedef enum
{
  RBA_AMU_CALCSPEED_1CLOCKCYCLE_E  = 0,
  RBA_AMU_CALCSPEED_2CLOCKCYCLE_E,
  RBA_AMU_CALCSPEED_3CLOCKCYCLE_E,
  RBA_AMU_CALCSPEED_4CLOCKCYCLE_E,
  RBA_AMU_CALCSPEED_5CLOCKCYCLE_E,
  RBA_AMU_CALCSPEED_6CLOCKCYCLE_E,
  RBA_AMU_CALCSPEED_7CLOCKCYCLE_E,
  RBA_AMU_CALCSPEED_8CLOCKCYCLE_E
} rba_Amu_CalcSpeedClockPerCycle_ten;
#endif


typedef enum
{
    RBA_AMU_HWUNIT_AVAILABLE = 0,
    RBA_AMU_HWUNIT_CALCULATING
} Amu_HwUnitState_ten;



#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
typedef enum
{
  RBA_AMU_PRV_INIT = 0,     //The algorithm is initializing
  RBA_AMU_PRV_PHASE1_MUL,   //Multiplication step in preparation of u
  RBA_AMU_PRV_PHASE1_ADD,   //Addition step in preparation of u
  RBA_AMU_PRV_PHASE2_D,     //Computation of d step in phase 2
  RBA_AMU_PRV_PHASE2_T,     //Inner loop accumulation of t
  RBA_AMU_PRV_PHASE2_EXP,   //Outer loop, calculation of exponential
  RBA_AMU_PRV_PHASE2_MAC,   //Outer loop, accumulation of y
  RBA_AMU_PRV_PHASE3,       //Output scaling
  RBA_AMU_PRV_READY        //The algorithm is finished
} Amu_AlgoPositionType_ten;
#else
typedef enum
{
    RBA_AMU_PRV_STAGE_12_IDLE = 0,
    RBA_AMU_PRV_STAGE_12_HALTED,
    RBA_AMU_PRV_STAGE_12_STOPPED,
    RBA_AMU_PRV_STAGE_12_RUNNING_STALLED
} Amu_AlgoPositionStage12Type_ten;

typedef enum
{
    RBA_AMU_PRV_STAGE_1_IDLE = 0,
    RBA_AMU_PRV_STAGE_1_HALTED,
    RBA_AMU_PRV_STAGE_1_STOPPED,
    RBA_AMU_PRV_STAGE_1_RUNNING_STALLED
} Amu_AlgoPositionStage1Type_ten;
#endif

typedef enum
{
    RBA_AMU_CROSSING_OFF = 0,
    RBA_AMU_CROSSING_ON
} Amu_CrossingStateType_ten;


///////////////////////////////////////////////////////////////////////////////
// Configuration structures.
///////////////////////////////////////////////////////////////////////////////




//! \brief This data type is used to store runtime information of a model.
typedef struct
{
    float32                           subModelResult_f32[2];                               //!Buffer of the calculation result
    boolean                           rba_Amu_Valid_b[2];
    uint32                            amuErrSr_u32;                                                /* Content of AMU Error Status Register  */
    Amu_CrossingStateType_ten         CrossingStateType_en;
    uint8                             idxHwUnit_en;
    uint32                            CrossingValue_u32;
#if (RBA_AMU_CFG_DEV_ERROR_DETECT == STD_ON)
    uint32                            testPointPosition_u32;
    #if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
        Amu_AlgoPositionType_ten          rba_Amu_AlgoPositionType_en;
    #endif
#endif
#if (RBA_AMU_CFG_DEV_CALC_TIME_MEASUREMENT == STD_ON)
      uint32                            tiCalcRuntimeMin_u32;                                    //!Minimum AMU calculation time (us)
      uint32                            tiCalcRuntimeMax_u32;                                    //! Maximum AMU calculation time (us)
      uint32                            tiCurrentCalculation_u32;                                //!Current AMU calculation time (us)
      uint32                            tiStartCalculation_u32;
      uint32                            cntWaitInLoop_u32;
      uint32                            cntFinshedBeforeStop_u32[2];
      uint16                            idxCalcRuntimeHistory_u16;
      #if (RBA_AMU_CFG_INTERRUPT_MODE == STD_ON)
          uint32                        tiStartEndCalculation_u32;
      #endif
#endif
    Amu_SubModelResultType_ten        SubModelResultType;
}  rba_Amu_Prv_ResultBuffer_tst;

//! \brief This data type describes the calculation state.
typedef struct
{
    uint16                      cntModelStopped_u16;                   //!< counter how often this model has been stopped.
    uint16                      cntModelResumed_u16;                   //!< counter how often this model has been resumed.
    uint16                      cntModelCalcComplete_u16;
    rba_Amu_Prv_ModelCalc_tst*  interruptedModel_pst;                  //!< interrupted model.
    uint32                      intermediateLoopCnt_u32[2];    //!< Current outer loop counter of the interrupted model.
    uint32                      intermResultYLow_u32[2];       //!< Current intermediate result of the interrupted model (low 32Bit).
    uint32                      intermResultYHigh_u32[2];      //!< Current intermediate result of the interrupted model (high 32Bit).
#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
    uint32                      bufferUtAmu0_u32[10];
    uint32                      bufferUtAmu1_u32[10];
    uint32                      bufferVAmu0_u32[64];
    uint32                      bufferVAmu1_u32[64];
    uint32                      bufferP3Amu0_u32[32];
    uint32                      bufferP3Amu1_u32[32];
#endif
} rba_Amu_Prv_CurrCalcData_tst;



//! \brief This data type is used to store runtime information of a model calculation.
struct rba_Amu_Prv_ModelCalc_tst
{
   rba_Amu_ModelResultType_ten       ModelCalcState_en;
   rba_Amu_Prv_ResultBuffer_tst      Results_ast[RBA_AMU_CFG_MAX_SUBMODEL];   //! Buffer for the calculation results

   uint32                            nrCalcs_u32;                             //! Counter of model calculations

#if (RBA_AMU_CFG_INTERRUPT_MODE == STD_ON)
   rba_Amu_Prv_GradCalcState_ten     GradientClacState_en;                    //! Gradient state machine control
   uint32                            gradBitCodedGradientsRequest_u32;        //! User requested Gradient(s) (bit coded)
   uint32                            gradBitCodedGradientsRequestTmp_u32;     //! Temporary requested Gradient (bit coded)
                                                                              //! to skip not requested Gradient(s)
   uint32                            gradBitCodedGradientsAvailableTmp_u32;   //! Temporary, in Model Data available Gradient(s) (bit coded)
   uint32                            gradBitCodedSuccPerfGradientsCalcs_u32;  //! gradient completion state buffer  (bit coded)

   uint8                             gradIndexGradData_u8;                    //! Index to access the P3 Modified Data within Flash
   uint8                             gradCurrGradient_u8;                     //! index into input vector for gradient calculation
                                                                              //! index into gradient completion state buffer,
   boolean                           gradCalcActive_b;                        //! gradient calculation is active
#endif
   uint8                             idxModelCalcCfg_u8;                      //! index into calc config array

   float32                           *startInputVector_pf32;                  //! Pointer to start of the InputVector in AMU Ram
   rba_Amu_Prv_QueueEntry_tst        QueueEntry_st;                           //! Tmp. Data used for this model calculation
   rba_Amu_Prv_CurrCalcData_tst      currentCalcData_st;                      //! Calculation State scheduling Buffer
   rba_Amu_Cfg_ModelCalcNumber_ten   modelCalcNumber_en;                      //! model calculation Name
} ;


//! \brief This data type is used to store hardware unit state information and runtime measurement of the ISR.
typedef struct
{
    Amu_HwUnitState_ten      Amu_HwUnitState_en;              //!< HwUnitState
 #if (RBA_AMU_CFG_DEV_CALC_TIME_MEASUREMENT == STD_ON)
    uint32                   ti_ISR_RuntimeMin_u32;         //!< min. runtime of the ISR (us).
    uint32                   ti_ISR_RuntimeMax_u32;         //!< max .runtime of the ISR (us).
    uint32                   ti_ISR_CurrentCalculation_u32; //!< current runtime of the ISR (us).
#endif
#if (RBA_AMU_CFG_INTERRUPT_MODE == STD_ON)
    uint32                   cntInterrupts;
    uint8                    currentCalculatingSubmodel_u8;
    uint8                    currentCalculatingInputVector_u8;
#else
    rba_Amu_Prv_ModelCalc_tst    *currentModel_pst;
#endif

     rba_Amu_Prv_ModelCalc_tst  *xModelCalc_pst;
} rba_Amu_Prv_xHwUnit_tst;




//! \brief This data type describes the runtime information of a model.
struct rba_Amu_Prv_Model_tst
{
   rba_Amu_Cfg_ModelNumber_ten        modelNumber_en;                        //! Model name  */
   boolean                            stInAmuRam_b;                          //! TRUE: model is within AMU Ram. FALSE: model is within Flash

   const rba_Amu_Cfg_ModelRef_tst    *rba_Amu_Cfg_ModelRef_cpst;             //! Pointer to the Models configuration  */

   const float32                     *modelInputvectorMin_pf32;              //! Pointer to the Min values of the Model (Meta-Info)
   const float32                     *modelInputvectorMax_pf32;              //! Pointer to the Max values of the Model(Meta-Info)
   const float32                     *modelInputvectorMean_pf32;             //! Pointer to the Mean values of the Model (Meta-Info)
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
   rba_Amu_CalcSpeed_ten              rba_Amu_CalcSpeed_en;
   rba_Amu_CalcSpeedClockPerCycle_ten rba_Amu_CalcSpeedClockPerCycle_en;
#else
   rba_Amu_CalcSpeed_ten              rba_Amu_StartSpeed_en;
   rba_Amu_CalcSpeed_ten              rba_Amu_MaxSpeed_en;
#endif

   rba_Amu_ModelParseState_ten        ModelParseState_en;                    //! Model Parse state
   rba_Amu_Status_ten                 modelState_en;
   uint8                              idxHwUnit_en;  // TODO: Move To ModelCalc       //! AMU Instance for this model
   uint8                              nrSubmodels_u8;                        //! Number of the models submodels
   uint8                              nrDimensions_u8;                       //! Number of the models dimensions

   const uint32                      *dataAmuModelFlash_pu32;                //! Pointer to the start of the model data within flash

   rba_Amu_Prv_Types_ParameterData_ten CoeffizientSize_ast[4];               //! Stores the pointers to the modes
                                                                             //! P3 and V Parameter in ARAM/Flashs and size
   uint16                             nrAmuModelInRAM_u16;                   //! Size of AMU Data allocated in AMU Ram

   st_rba_OffsetStaticData_tst        offsetsOfModelParameterStaticLength_ast[RBA_AMU_CFG_MAX_SUBMODEL];  //! Index in Model Data for "Parameter with static length"

#if (RBA_AMU_CFG_DEV_CALC_TIME_MEASUREMENT == STD_ON)
   uint32                             tiDmaTransferTimeMin_u32;              //! Minimum Model ADMA Transfer time (us)
   uint32                             tiDmaTransferTimeMax_u32;              //! Maximum Model ADMA Transfer time (us)
#endif
    const rba_Amu_Prv_ModelParser_ModelMetaData2_tst *amuModelMetaData2_pst; //! Pointer to the models Meta-Info
    const rba_Amu_Prv_ModelParser_ModelMetaData3_tst *amuModelMetaData3_pst; //! Pointer to the models Meta-Info

    const float32*                    dataDerivedP3_pf32;
    uint32                            gradBitCodedGradientsAvailable_u32;     //! Models available gradients */

} ;

#endif // (RBA_AMU_CFG_USED == STD_ON)
#endif // RBA_AMU_PRV_TYPES_H

/*! @} */


/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/

/*<RBHead>
 ***********************************************************************************************************************
 * End of header file: $Name______:$
 ***********************************************************************************************************************
</RBHead>*/

