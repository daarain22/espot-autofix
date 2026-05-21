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
 * \rba_comp rba_Amu_Prv_ModelParser
 *  @{
 */

/*
 ***********************************************************************************************************************
 * Includes
 ***********************************************************************************************************************
*/
#include "rba_Amu_Prv_Types.h"
#include "rba_Amu_Prv_ModelParser.h"
#include "rba_Amu.h"
#include "rba_Amu_Dma.h"

#if (RBA_AMU_CFG_USED == STD_ON)


#if (RBA_AMU_CFG_DEV_ERROR_DETECT == STD_ON)
#include "Det.h"
#endif

#define RBA_AMU_START_SEC_VAR_INIT_16
#include "rba_Amu_MemMap.h"


/*
 ***********************************************************************************************************************
 * Variables
 ***********************************************************************************************************************
*/


/*!
 ***********************************************************************************************************************
 * \brief Stores the remaining size in ARAM.
 *
 * \var rba_Amu_RamRemainingSize_u16
 *
 * This variable is decremented with the calculated size of the model and its submodes during initializing,
 * for all models configured for ARAM.
 ***********************************************************************************************************************
 */
static uint16 rba_Amu_RamRemainingSize_u16 = RBA_AMU_CFG_MEMORY_REQUEST;
#define RBA_AMU_STOP_SEC_VAR_INIT_16
#include "rba_Amu_MemMap.h"




/**
 ***********************************************************************************************************************
 * Calculate index position of the this Model within flash
 *
 * The memory offset  submodel of the passed Amu-DataSet is calculated.
 *
 * \param[in]   rba_Amu_Cfg_ModelRef_pst  pointer to the post build configuration of the model
 * \param[in]   idx_en                    enumerated model name
 *
 * \return void
 ***********************************************************************************************************************
 */
void rba_Amu_Prv_ModelParser_InitAmuModel(const rba_Amu_Cfg_ModelRef_tst   *rba_Amu_Cfg_ModelRef_pst,
                                          uint8                             idx_u8)
{

    rba_Amu_Prv_Model_tst           *xModel_pst;

   /* get pointer to Model data structure */
   xModel_pst = &rba_Amu_Prv_xModels_ast[idx_u8];

   xModel_pst->rba_Amu_Cfg_ModelRef_cpst = rba_Amu_Cfg_ModelRef_pst;

#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
   xModel_pst->rba_Amu_CalcSpeed_en = rba_Amu_Cfg_ModelRef_pst->stCalculationSpeed_en;
#if (MCU_RB_MACHINE_DEV == MCU_RB_IFX_UC1_DEV4_ALL)
   xModel_pst->rba_Amu_CalcSpeedClockPerCycle_en   = RBA_AMU_CALCSPEED_3CLOCKCYCLE_E;
#endif
#else
   xModel_pst->rba_Amu_StartSpeed_en = rba_Amu_Cfg_ModelRef_pst->stCalculationSpeed_en;
   xModel_pst->rba_Amu_MaxSpeed_en = rba_Amu_Cfg_ModelRef_pst->stCalculationSpeed_en;
#endif

    xModel_pst->ModelParseState_en =  AMU_MODEL_PARSE_OK_E;

#if (RBA_AMU_CFG_DEV_CALC_TIME_MEASUREMENT == STD_ON)
    xModel_pst->tiDmaTransferTimeMin_u32 = 0xFFFFFFFFu;
    xModel_pst->tiDmaTransferTimeMax_u32 = 0;
#endif

   /* MR12 RULE 10.5 VIOLATION:
    * enum values starts from 0, uint8 variable contains values derives from this enum, therefor cast is allowed   */
   xModel_pst->modelNumber_en = (rba_Amu_Cfg_ModelNumber_ten) idx_u8;

   xModel_pst->idxHwUnit_en = rba_Amu_Cfg_ModelRef_pst->amuInstance_u8;

   if (rba_Amu_Cfg_ModelRef_pst->modelData_pv == NULL_PTR)
   {
        xModel_pst->ModelParseState_en = AMU_MODEL_PARSE_NOK_E;

        rba_Amu_PrvDmaSyncModelCalc(xModel_pst );
#if (RBA_AMU_CFG_DEV_ERROR_DETECT == STD_ON)

        (void)Det_ReportError( RBA_AMU_MODULE_ID,
                               RBA_AMU_INSTANCE_ID,
                               RBA_AMU_APIID_MODELPARSERINITAMUMODEL,
                               RBA_AMU_E_MODELDATA_INVALID_E);

#endif
        return;
    }

#if (RBA_AMU_CFG_DMA_RUNTIME == STD_ON)
    xModel_pst->stInAmuRam_b = TRUE;
#endif


   /* store the pointer to the begin of the Model in flash */
    /* MR12 RULE 11.5 VIOLATION: Cast is required to access information within Amu Data  */
   xModel_pst->dataAmuModelFlash_pu32 = (const uint32*) rba_Amu_Cfg_ModelRef_pst->modelData_pv;


#if (RBA_AMU_CFG_DEV_ERROR_DETECT == STD_ON)
#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
    /* MISRA RULE 11.3 VIOLATION: check for Pointer 8 byte alignment */
    if ((xModel_pst->stInAmuRam_b == FALSE) && (((uint32) xModel_pst->dataAmuModelFlash_pu32 & (7uL)) > 0uL))
    {
        rba_Amu_PrvDmaSyncModelCalc(xModel_pst );

        (void) Det_ReportError( RBA_AMU_MODULE_ID,
                                RBA_AMU_INSTANCE_ID,
                                RBA_AMU_APIID_MODELPARSERINITAMUMODEL,
                                RBA_AMU_E_NOT_8_BYTE_ALIGNED_E);
         return;
    }
#endif
#endif

    rba_Amu_Prv_ModelParser_ParseMetaData( xModel_pst );

    return;
}

/**
 ***********************************************************************************************************************
 * Parse the Meta Data Information
 *
 * The memory offset  submodel of the passed Amu-DataSet is calculated.
 *
 * \param[in]   xModel_pst  pointer to the Model Data
 *
 * \return void
 ***********************************************************************************************************************
 */
void rba_Amu_Prv_ModelParser_ParseMetaData(rba_Amu_Prv_Model_tst *xModel_pst )
{
   const uint32*    amuData_cpu32;
   const rba_Amu_Prv_ModelParser_ModelMetaData_tst *amuModelMetaData_pst;
   uint16 idxOffset_u16;

   amuData_cpu32  = xModel_pst->dataAmuModelFlash_pu32;

   /* to access the number of dimensions and number of submodels information within flash */
   /* MR12 RULE 11.3 VIOLATION: AMU Data is uint32. Cast is required to access mata data information within Amu Data  */
   amuModelMetaData_pst = (const rba_Amu_Prv_ModelParser_ModelMetaData_tst*)&amuData_cpu32[RBA_AMU_PRV_MODELPARSER_OFFSET_META_INFO_BEGIN];

   if (amuModelMetaData_pst == NULL_PTR)
   {
        xModel_pst->ModelParseState_en = AMU_MODEL_PARSE_NOK_E;

        xModel_pst->modelState_en = AMU_DATAINVALID_E;

        rba_Amu_PrvDmaSyncModelCalc(xModel_pst );

#if (RBA_AMU_CFG_DEV_ERROR_DETECT == STD_ON)

        (void)Det_ReportError( RBA_AMU_MODULE_ID,
                               RBA_AMU_INSTANCE_ID,
                               RBA_AMU_APIID_PARSEMETADATA,
                               RBA_AMU_E_MODELDATA_INVALID_E);
#endif
        return ;
   }

    if( amuModelMetaData_pst->nrVersionDataFormat_u8 != RBA_AMU_PRV_MODELPARSER_DATAFORMAT )
    {
        xModel_pst->ModelParseState_en = AMU_MODEL_PARSE_NOK_E;

        xModel_pst->modelState_en = AMU_DATAFORMATINVALID_E;

        rba_Amu_PrvDmaSyncModelCalc(xModel_pst );

#if (RBA_AMU_CFG_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError( RBA_AMU_MODULE_ID,
                               RBA_AMU_INSTANCE_ID,
                               RBA_AMU_APIID_PARSEMETADATA,
                               RBA_AMU_E_DATAFORMAT_INVALID_E);
#endif
        return;
    }

    xModel_pst->nrDimensions_u8 = amuModelMetaData_pst->nrDimensions_u8;
    xModel_pst->nrSubmodels_u8 = amuModelMetaData_pst->nrSubmodels_u8 + 1u;

    if( (xModel_pst->nrDimensions_u8 > RBA_AMU_CFG_MAX_MAX_DIMENSIONS) ||
         (xModel_pst->nrSubmodels_u8 > RBA_AMU_CFG_MAX_SUBMODEL))
    {

        xModel_pst->ModelParseState_en = AMU_MODEL_PARSE_NOK_E;

        xModel_pst->modelState_en = AMU_DATAINVALID_E;

        rba_Amu_PrvDmaSyncModelCalc(xModel_pst );

#if (RBA_AMU_CFG_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError( RBA_AMU_MODULE_ID,
                               RBA_AMU_INSTANCE_ID,
                               RBA_AMU_APIID_PARSEMETADATA,
                               RBA_AMU_E_MODELDATA_INVALID_E);
#endif
        return;
    }

    idxOffset_u16 = RBA_AMU_PRV_MODELPARSER_OFFSET_MIN_BEGIN;

    /* MR12 RULE 11.3 VIOLATION: AMU Data is uint32. Cast is required to access Min values within Amu Data  */
    xModel_pst->modelInputvectorMin_pf32 =  (const float32*) &amuData_cpu32[idxOffset_u16];

    idxOffset_u16 += xModel_pst->nrDimensions_u8;

    /* MR12 RULE 11.3 VIOLATION: AMU Data is uint32. Cast is required to access Max values within Amu Data  */
    xModel_pst->modelInputvectorMax_pf32 =  (const float32*) &amuData_cpu32[idxOffset_u16];

    /*next index */
    idxOffset_u16 += xModel_pst->nrDimensions_u8 ;

    /* MR12 RULE 11.3 VIOLATION: AMU Data is uint32. Cast is required to access bit encoded Gradient information  */
    xModel_pst->gradBitCodedGradientsAvailable_u32 =  amuData_cpu32[ idxOffset_u16 ];

    /*next index */
    idxOffset_u16 += 1;
    /* to access the BoxCox information within flash */
    /* MR12 RULE 11.3 VIOLATION: AMU Data is uint32. Cast is required to access meta_data information to access Box Cox type within Amu Data  */
    xModel_pst->amuModelMetaData2_pst = (const rba_Amu_Prv_ModelParser_ModelMetaData2_tst*)&amuData_cpu32[ idxOffset_u16 ];

    /*next index */
    idxOffset_u16 += 1;

    /* to access the BoxCox information within flash */
    /* MR12 RULE 11.3 VIOLATION: AMU Data is uint32. Cast is required to access the meta_data information within Amu Data  */
    xModel_pst->amuModelMetaData3_pst = (const rba_Amu_Prv_ModelParser_ModelMetaData3_tst*)&amuData_cpu32[ idxOffset_u16 ];

     /*next index */
    idxOffset_u16 += 1;

    /*Mean available*/
    if( (xModel_pst->amuModelMetaData2_pst->y_Transformation_u8 & 64u) == 64u)
    {
        /* MR12 RULE 11.3 VIOLATION: AMU Data is uint32. Cast is required to access Mean values within Amu Data  */
        xModel_pst->modelInputvectorMean_pf32 =  (const float32*) &amuData_cpu32[ idxOffset_u16 ];

        /*next index */
        idxOffset_u16 += xModel_pst->nrDimensions_u8 + 1;
    }

    /*Bound Mode active*/
    if( (xModel_pst->amuModelMetaData2_pst->y_Transformation_u8 & 128u) == 128u)
    {
        /*next index */
        idxOffset_u16 += 2;
    }

    /*if idxOffset_u16 is odd, => skip alignment filler */
    idxOffset_u16 += (idxOffset_u16 & 1u);

    rba_Amu_Prv_ModelParser_ModelParameterStaticLength( xModel_pst, idxOffset_u16 );
}

/**
 ***********************************************************************************************************************
 * Parse the Parameter with static length (Number of training points, training points dimensionality,
 * Output Scaling, Input Scaling, Coefficient Array)
 *
 *
 * \param[in]   xModel_pst  pointer to the Model Data
 * \param[in]   indexReferenzIndexBasisModell_u16  index of begin of BasisModell  *
 * \return void
 ***********************************************************************************************************************
 */
void rba_Amu_Prv_ModelParser_ModelParameterStaticLength(rba_Amu_Prv_Model_tst *xModel_pst,
                                                        uint16 indexReferenzIndexBasisModell_u16 )
{
    uint8            nrDimension_u8;
    uint8            nrSubModels_u8;
    uint8            cntSubModel_u8;
    uint16           idxCoefficientMatrixStart_u16;
    uint16           sizeModelParameterStaticLength_u16;
    uint16           startModelParameterStaticLength_u16 = indexReferenzIndexBasisModell_u16;
    const rba_Amu_Prv_ModelParser_ModelBaseData_tst *amu_ModelBaseData_pst;

    nrDimension_u8 = xModel_pst->nrDimensions_u8 ;
    nrSubModels_u8 = xModel_pst->nrSubmodels_u8 ;

    sizeModelParameterStaticLength_u16 = (uint16) ( nrDimension_u8 * RBA_AMU_PRV_MODELPARSER_P1_P2_L ) + RBA_AMU_PRV_MODELPARSER_OFFSET_ERRORMODEL_STATIC_LENGTH_BEGIN;

    /*Alignment offset*/
    sizeModelParameterStaticLength_u16 += (sizeModelParameterStaticLength_u16 & 1u);

    /* size of all "Parameters StaticLength" */
    xModel_pst->nrAmuModelInRAM_u16 = sizeModelParameterStaticLength_u16 * nrSubModels_u8;

    xModel_pst->CoeffizientSize_ast[RBA_AMU_PARAMETER_STATIC_LENGTH_E].sizeSize_u16 = xModel_pst->nrAmuModelInRAM_u16;

    /* Base model: store the index to the begin of the information: "Parameter with variable length" */
    /* Base and Error Models */
    idxCoefficientMatrixStart_u16 = (uint16) indexReferenzIndexBasisModell_u16 +
                                ((xModel_pst->amuModelMetaData3_pst->mxcntErrorModels_u8 + 1) * sizeModelParameterStaticLength_u16);

     /* loop over all error models of "Parameter with static length" */
     for ( cntSubModel_u8 = 0; cntSubModel_u8 < nrSubModels_u8; cntSubModel_u8++)
     {
        xModel_pst->offsetsOfModelParameterStaticLength_ast[cntSubModel_u8].idxAmuData_u16 = indexReferenzIndexBasisModell_u16;

        /* MR12 RULE 11.3 VIOLATION: AMU Data is uint32. Cast is required to access informations model information  */
        amu_ModelBaseData_pst = (const rba_Amu_Prv_ModelParser_ModelBaseData_tst*)&xModel_pst->dataAmuModelFlash_pu32[ indexReferenzIndexBasisModell_u16 ];

        xModel_pst->offsetsOfModelParameterStaticLength_ast[cntSubModel_u8].nrTrainingPoints_u16 = amu_ModelBaseData_pst->nrTrainingPoints_u16;

        indexReferenzIndexBasisModell_u16 += (uint16) sizeModelParameterStaticLength_u16;

        xModel_pst->CoeffizientSize_ast[RBA_AMU_PARAMETER_COEFFIZIENT_MATRIX_E].sizeSize_u16 += amu_ModelBaseData_pst->nrTrainingPoints_u16 * nrDimension_u8;

        xModel_pst->CoeffizientSize_ast[RBA_AMU_PARAMETER_EXPONENT_SCALING_E].sizeSize_u16 += amu_ModelBaseData_pst->nrTrainingPoints_u16 ;

        /* add required size of ""Parameter with static length"" */
        xModel_pst->nrAmuModelInRAM_u16  += amu_ModelBaseData_pst->nrTrainingPoints_u16 + (amu_ModelBaseData_pst->nrTrainingPoints_u16 * nrDimension_u8);

     }

    rba_Amu_Prv_ModelParser_CheckModelDataSize( xModel_pst );

    /* MR12 RULE 11.3 VIOLATION: AMU Data is uint32. Cast is required to access Model Parameter  */
    rba_Amu_PrvDmaCopyParameter( xModel_pst,
                (const float32*)&xModel_pst->dataAmuModelFlash_pu32[ startModelParameterStaticLength_u16 ],
                1u,
                RBA_AMU_PARAMETER_STATIC_LENGTH_E);

    rba_Amu_Prv_ModelParser_ParseModelDataVariableLength( xModel_pst, idxCoefficientMatrixStart_u16 );
}



/**
 ***********************************************************************************************************************
 * Parse the ModelData with variable length (Coefficient Matrix)
 *
 *
 * \param[in]   xModel_pst  pointer to the Model Data
 * \param[in]   idxCoefficientMatrixStart_u16  index of CoefficientMatrixStart  *
 * \return void
 ***********************************************************************************************************************
 */
void rba_Amu_Prv_ModelParser_ParseModelDataVariableLength(rba_Amu_Prv_Model_tst *xModel_pst,
                                                          uint16 idxCoefficientMatrixStart_u16 )
{
    uint16           cntVMax_u16;
    uint16            idxExponentialScaling_u16;
    /* Error models: calculate indexes "Data with variable length" */
    /* Initialize index */

    cntVMax_u16 =   ((xModel_pst->amuModelMetaData3_pst->mxTrainingPointsErrormodell_u16 * xModel_pst->nrDimensions_u8 )
                    *  xModel_pst->amuModelMetaData3_pst->mxcntErrorModels_u8)
                    + (xModel_pst->amuModelMetaData2_pst->mxTrainingPointsBasemodell_u16 * xModel_pst->nrDimensions_u8);

    /* MR12 RULE 11.3 VIOLATION: AMU Data is uint32. Cast is required to access Model Parameter  */
    rba_Amu_PrvDmaCopyParameter(
                xModel_pst,
                (const float32*) &xModel_pst->dataAmuModelFlash_pu32[ idxCoefficientMatrixStart_u16 ],
                1u,
                RBA_AMU_PARAMETER_COEFFIZIENT_MATRIX_E);

    idxExponentialScaling_u16 = idxCoefficientMatrixStart_u16 + cntVMax_u16;

    rba_Amu_Prv_ModelParser_ParseModelParameterVariableLength(xModel_pst, idxExponentialScaling_u16);
}

/**
 ***********************************************************************************************************************
 * Parse the parameter with variable length (Exponential Scaling)
 *
 *
 * \param[in]   xModel_pst  pointer to the Model Data
 * \param[in]   idxExponentialScaling_u16  index of ExponentialScaling  *
 *
 * \return void
 ***********************************************************************************************************************
 */
void rba_Amu_Prv_ModelParser_ParseModelParameterVariableLength(rba_Amu_Prv_Model_tst *xModel_pst,
                                                               uint16 idxExponentialScaling_u16 )
{
    uint16           cntP3Max_u16;
    uint16            idxExponentialScalingGradients_u16;
    /* Error models: calculate indexes "Parameter with variable length" */
    /* initialize index with BasisModel "Parameter with variable length"*/

    cntP3Max_u16 =   ( xModel_pst->amuModelMetaData3_pst->mxTrainingPointsErrormodell_u16   *  xModel_pst->amuModelMetaData3_pst->mxcntErrorModels_u8)
                   + ( xModel_pst->amuModelMetaData2_pst->mxTrainingPointsBasemodell_u16 ) ;

    idxExponentialScalingGradients_u16 =  idxExponentialScaling_u16 + cntP3Max_u16;

    /* MR12 RULE 11.3 VIOLATION: AMU Data is uint32. Cast is required to access Model Parameter  */
    rba_Amu_PrvDmaCopyParameter(
            xModel_pst,
            (const float32*) &xModel_pst->dataAmuModelFlash_pu32[ idxExponentialScaling_u16 ],
            1,
            RBA_AMU_PARAMETER_EXPONENT_SCALING_E);

    rba_Amu_Prv_ModelParser_ParseModelParameterExponentialScalingGradients( xModel_pst,  idxExponentialScalingGradients_u16 );
}


/**
 ***********************************************************************************************************************
 * Parse the parameter with variable length (Exponential Scaling)
 *
 *
 * \param[in]   xModel_pst  pointer to the Model Data
 * \param[in]   idxCoefficientMatrixStart_u16  index of ExponentialScalingGradients  *
 * \return void
 ***********************************************************************************************************************
 */
void rba_Amu_Prv_ModelParser_ParseModelParameterExponentialScalingGradients(rba_Amu_Prv_Model_tst *xModel_pst,
                                                                            uint16 idxExponentialScalingGradients_u16 )
{
    if(xModel_pst->amuModelMetaData2_pst->cntGradDirections_u8>0)
    {
        /* MR12 RULE 11.3 VIOLATION: AMU Data is uint32. Cast is required to access Model Parameter  */
        xModel_pst->CoeffizientSize_ast[RBA_AMU_PARAMETER_EXPONENT_SCALING_GRADIENTS_E].dataAmuModelFlash_pf32 =
                      (const float32*)&xModel_pst->dataAmuModelFlash_pu32[ idxExponentialScalingGradients_u16 ];

        xModel_pst->CoeffizientSize_ast[RBA_AMU_PARAMETER_EXPONENT_SCALING_GRADIENTS_E].sizeSize_u16 =
                      xModel_pst->CoeffizientSize_ast[RBA_AMU_PARAMETER_EXPONENT_SCALING_E].sizeSize_u16;
    }

}


/**
 ***********************************************************************************************************************
 * Checks the current ModelData Size. Sets flag within xModel_pst if the Model shall be copied to AMU Ram
 *
 *
 * \param[in]   xModel_pst  pointer to the Model Data
 * \return void
 ***********************************************************************************************************************
 */
void rba_Amu_Prv_ModelParser_CheckModelDataSize(rba_Amu_Prv_Model_tst *xModel_pst )
{
    uint16              modelSize_u16;
    uint16              nrOfNeededAmuDataInRAM_u16;

    modelSize_u16   =   xModel_pst->rba_Amu_Cfg_ModelRef_cpst->modelSize_u16;

    /* handling of available AMU Ram if the model is configured for Ram usage  */
    if( xModel_pst->rba_Amu_Cfg_ModelRef_cpst->modelInRam_b == TRUE )
    {
        nrOfNeededAmuDataInRAM_u16 = xModel_pst->nrAmuModelInRAM_u16 ;

        /*if there is enough AMU Ram available, set flag, otherwise the model is not copied to AMU Ram  */
        if ( rba_Amu_RamRemainingSize_u16 > nrOfNeededAmuDataInRAM_u16 )
        {
            xModel_pst->stInAmuRam_b = TRUE;

            /* calculate remaining AMU Ram*/
            rba_Amu_RamRemainingSize_u16 -= nrOfNeededAmuDataInRAM_u16;
        }
        else
        {
#if (RBA_AMU_CFG_DEV_ERROR_DETECT == STD_ON)
            (void)Det_ReportError( RBA_AMU_MODULE_ID,
                                   RBA_AMU_INSTANCE_ID,
                                   RBA_AMU_APIID_PRVCALCULATEAMUDATASIZE,
                                   RBA_AMU_E_MODEL_NOT_IN_ARAM_E);
#endif
            xModel_pst->stInAmuRam_b = FALSE;
        }
    }
    /* check size */
    if (xModel_pst->nrAmuModelInRAM_u16 > modelSize_u16)
    {
#if (RBA_AMU_CFG_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError( RBA_AMU_MODULE_ID,
                               RBA_AMU_INSTANCE_ID,
                               RBA_AMU_APIID_PRVCALCULATEAMUDATASIZE,
                               RBA_AMU_E_DATA_SIZE_E);
#endif
    }

}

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
