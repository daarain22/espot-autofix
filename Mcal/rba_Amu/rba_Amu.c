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


//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

/*!
 * \rba_comp rba_Amu
 *  @{
 */
#include "rba_Amu.h"


#include "rba_Amu_Prv_Types.h"
#include "rba_Amu_Cfg.h"

#if (RBA_AMU_CFG_USED == STD_ON)


#include "rba_Amu_Prv.h"
#include "Mcu_Cfg_Machine.h"
#include "rba_Amu_Prv_Types.h"
#include "rba_Amu_Queue.h"
#include "rba_Amu_Dma.h"
#include "rba_Amu_Prv_ModelParser.h"


#if (RBA_AMU_CFG_DEV_ERROR_DETECT == STD_ON)
#include "Det.h"                                        // error notification functions
#endif
#include "Mcu.h"
#include "Mfl.h"
#include "rba_Reg.h"


/*
 ***********************************************************************************************************************
 * Variables
 ***********************************************************************************************************************
*/


#define RBA_AMU_START_SEC_VAR_INIT_32
#include "rba_Amu_MemMap.h"
//! \brief Hold pointer to current configuration here.
static const rba_Amu_ConfigType* rba_Amu_configType_pcst = NULL_PTR;

#define RBA_AMU_STOP_SEC_VAR_INIT_32
#include "rba_Amu_MemMap.h"


#define RBA_AMU_START_RAM2_CLEARED_32
#include "rba_Amu_MemMap.h"



#if (RBA_AMU_CFG_VERSION_INFO_API == STD_ON)
/**
 ***********************************************************************************************************************
* \brief Functions returns the version information of this module.
* The version information includes:
* - Module Id.
* - Vendor Id.
* - Vendor specific version numbers.
*
* \note Will only be available if the configuration parameter VersionInfoApi is set to true
*
* \param[in,out] versioninfo : Pointer to where to store the version information of this module.
*
*
*
* \return None
************************************************************************************************************************
**/
void rba_Amu_GetVersionInfo(Std_VersionInfoType* xInfo_pst)
{

    if (xInfo_pst == NULL_PTR)
    {
#if (RBA_AMU_CFG_DEV_ERROR_DETECT == STD_ON)
        /* Invalid pointer to result structure.*/
        (void)Det_ReportError(RBA_AMU_MODULE_ID,
                              RBA_AMU_INSTANCE_ID,
                              RBA_AMU_APIID_GETVERSIONINFO,
                              RBA_AMU_E_PARAM_E_PARAM_IS_NULL);
#endif
    }
    else
    {
        /* For parameter error during runtime: fall through without any action.*/
        if (xInfo_pst != NULL_PTR)
        {
            xInfo_pst->vendorID = RBA_AMU_VENDOR_ID;
            xInfo_pst->moduleID = RBA_AMU_MODULE_ID;
            xInfo_pst->sw_major_version = RBA_AMU_SW_MAJOR_VERSION;
            xInfo_pst->sw_minor_version = RBA_AMU_SW_MINOR_VERSION;
            xInfo_pst->sw_patch_version = RBA_AMU_SW_PATCH_VERSION;
        }
    }
}
#endif


#if (RBA_AMU_CFG_INTERRUPT_MODE == STD_ON)
/**
 ***********************************************************************************************************************
* \brief Function cancels a running asyn amu calculation.
*
* \note Will only be available for supported IFX Devices and if the configuration parameter rba_AmuInterruptMode is
* set to true
*
* \param[in] idModel_cen : enumerated model name.
* \param[in] idCalcNumber_cen : enumerated model calculation name.
*
 * \return E_OK: No error occured E_NOT_OK: An error occurs
************************************************************************************************************************
**/
extern Std_ReturnType rba_Amu_Cancel(rba_Amu_Cfg_ModelNumber_ten     const idModel_cen,
                                     rba_Amu_Cfg_ModelCalcNumber_ten const idCalcNumber_cen)
{
   rba_Amu_Prv_Model_tst        *xAmu_Model_pst;
   rba_Amu_Prv_ModelCalc_tst    *xAmu_ModelCalc_pst;

    // make sure that the given model index is in a valid range
    if (idModel_cen > RBA_AMU_CFG_LAST_MODEL_NUMBER)
    {
#if (RBA_AMU_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError( RBA_AMU_MODULE_ID,
                                RBA_AMU_INSTANCE_ID,
                                RBA_AMU_APIID_GETCALCULATIONSTATUS,
                                RBA_AMU_E_INVALID_MODEL_E);
#endif
        return (E_NOT_OK);
    }


    // make sure that the given model calculation index is in a valid range
    if (idCalcNumber_cen > RBA_AMU_CFG_LAST_MODEL_CALCULATION_NUMBER)
    {
#if (RBA_AMU_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError( RBA_AMU_MODULE_ID,
                                RBA_AMU_INSTANCE_ID,
                                RBA_AMU_APIID_GETCALCULATIONSTATUS,
                                RBA_AMU_E_INVALID_MODELCALC_E);
#endif
        return (E_NOT_OK);
    }

    xAmu_Model_pst      = &rba_Amu_Prv_xModels_ast[idModel_cen];
    xAmu_ModelCalc_pst  = &rba_Amu_Prv_xModelCalcs_ast[idCalcNumber_cen];

    SchM_Enter_Amu_Driver();

    if ( xAmu_ModelCalc_pst->ModelCalcState_en != RBA_AMU_MODEL_CALC_INIT) //TODO: When in State RBA_AMU_MODEL_CALC_FINISHED?
    {
        rba_Amu_PrvCancel( xAmu_Model_pst, xAmu_ModelCalc_pst );

        xAmu_ModelCalc_pst->ModelCalcState_en = RBA_AMU_MODEL_CALC_FINISHED;
    }

    SchM_Exit_Amu_Driver();


    return E_OK;


}


/**
 ***********************************************************************************************************************
* \brief Functions performes AMU gradients calculation and stores the results and states within buffers.
*
* \note Will only be available for supported IFX Devices and if the configuration parameter rba_AmuInterruptMode is
* set to true
*
* \param[in] idModel_cen : enumerated model name.
* \param[in] idCalcNumber_cen : enumerated model calculation name.
* \param[in] inputVect_cpcf32 : pointer of the input vectores.
* \param[in] gradients_cu32 : bit coded gradients.*
* \param[in] cntVectors_cu8 : number of input vectors.*
*
 * \return E_OK: No error occured E_NOT_OK: An error occurs
************************************************************************************************************************
**/
extern Std_ReturnType rba_Amu_AsyncCalcGradients(rba_Amu_Cfg_ModelNumber_ten const idModel_cen,
                                                 rba_Amu_Cfg_ModelCalcNumber_ten const idCalcNumber_cen,
                                                 const float32* const inputVect_cpcf32,
                                                 const uint32         gradients_cu32,
                                                 const uint8          cntVectors_cu8)
{
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)

     Std_ReturnType                     retValue_uo =  E_OK;
     rba_Amu_Prv_Model_tst              *xAmu_Model_pst;
     rba_Amu_Prv_ModelCalc_tst          *xAmu_ModelCalc_pst;

     /* check model index */
    if (idModel_cen > RBA_AMU_CFG_LAST_MODEL_NUMBER)
    {
#if (RBA_AMU_CFG_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError( RBA_AMU_MODULE_ID,
                               RBA_AMU_INSTANCE_ID,
                               RBA_AMU_APIID_ASYNCCALCGRADIENTS,
                               RBA_AMU_E_PARAM);
#endif
        return (E_NOT_OK);
    }
    if (inputVect_cpcf32 == NULL_PTR)
    {
#if (RBA_AMU_CFG_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError( RBA_AMU_MODULE_ID,
                               RBA_AMU_INSTANCE_ID,
                               RBA_AMU_APIID_ASYNCCALCGRADIENTS,
                               RBA_AMU_E_PARAM);
#endif
        return (E_NOT_OK);
    }


    xAmu_Model_pst      = &rba_Amu_Prv_xModels_ast[idModel_cen];
    xAmu_ModelCalc_pst  = &rba_Amu_Prv_xModelCalcs_ast[idCalcNumber_cen];

    /* Check if the Model Format is correct */
    if ( xAmu_Model_pst->ModelParseState_en == AMU_MODEL_PARSE_OK_E)
    {
        if (xAmu_ModelCalc_pst->ModelCalcState_en == RBA_AMU_MODEL_CALC_PENDING)
        {
#if (RBA_AMU_CFG_DEV_ERROR_DETECT == STD_ON)
            (void)Det_ReportError( RBA_AMU_MODULE_ID,
                                   RBA_AMU_INSTANCE_ID,
                                   RBA_AMU_APIID_ASYNCCALCGRADIENTS,
                                   RBA_AMU_E_MODEL_ALREADY_REQUESTED);
#endif
            return (E_NOT_OK);
        }

        /* check if the requested gradient(s) are available in the Model Data */
        if ( (gradients_cu32 & xAmu_Model_pst->gradBitCodedGradientsAvailable_u32)  == 0u )
        {
#if (RBA_AMU_CFG_DEV_ERROR_DETECT == STD_ON)
            (void)Det_ReportError( RBA_AMU_MODULE_ID,
                                   RBA_AMU_INSTANCE_ID,
                                   RBA_AMU_APIID_ASYNCCALCGRADIENTS,
                                   RBA_AMU_E_REQ_GRAD_NOT_AVALABLE_E);
#endif
            return (E_NOT_OK);
        }

        if ( (xAmu_Model_pst->stInAmuRam_b)  == FALSE )
        {
#if (RBA_AMU_CFG_DEV_ERROR_DETECT == STD_ON)
               (void)Det_ReportError( RBA_AMU_MODULE_ID,
                                      RBA_AMU_INSTANCE_ID,
                                      RBA_AMU_APIID_ASYNCCALCGRADIENTS,
                                      RBA_AMU_E_MODEL_NOT_IN_ARAM_E);
#endif
            return (E_NOT_OK);
        }

        if ( cntVectors_cu8 > rba_Amu_ModelCalcIndex_acst [xAmu_ModelCalc_pst->idxModelCalcCfg_u8].maxInputVectors_u8 )
        {
#if (RBA_AMU_CFG_DEV_ERROR_DETECT == STD_ON)
               (void)Det_ReportError( RBA_AMU_MODULE_ID,
                                      RBA_AMU_INSTANCE_ID,
                                      RBA_AMU_APIID_ASYNCCALCGRADIENTS,
                                      RBA_AMU_E_REQ_INP_VECT_NOT_SUPP_E);
#endif
            return (E_NOT_OK);

        }

        /* MR12 RULE 11.3 VIOLATION: cast cannot be avoided here */
        rba_BswSrv_MemSet32(
             (uint32*)&rba_Amu_ModelCalcIndex_acst [xAmu_ModelCalc_pst->idxModelCalcCfg_u8].calcResultBuffer_pf32[ 0 ],
             0u,
             sizeof(float32) * (rba_Amu_ModelCalcIndex_acst [xAmu_ModelCalc_pst->idxModelCalcCfg_u8].Gradients_u8 + 1) );

        rba_BswSrv_MemSet32(
             (uint32*)&rba_Amu_ModelCalcIndex_acst [xAmu_ModelCalc_pst->idxModelCalcCfg_u8].calcStateBuffer_u32[ 0 ],
             0u,
             sizeof(float32) * (rba_Amu_ModelCalcIndex_acst [xAmu_ModelCalc_pst->idxModelCalcCfg_u8].Gradients_u8 + 1) );


        xAmu_ModelCalc_pst->nrCalcs_u32++;

        xAmu_ModelCalc_pst->gradBitCodedGradientsRequest_u32 = gradients_cu32;

        xAmu_ModelCalc_pst->ModelCalcState_en = RBA_AMU_MODEL_CALC_PENDING;

        xAmu_ModelCalc_pst->gradCalcActive_b = TRUE;


        rba_Amu_Prv_Queue_InitModelCalculation(
                                   xAmu_Model_pst,
                                   xAmu_ModelCalc_pst,
                                   inputVect_cpcf32,
                                   cntVectors_cu8 );

         rba_Amu_Prv_ScheduleHwUnit();

    }
#if (RBA_AMU_CFG_DEV_ERROR_DETECT == STD_ON)
    else
    {
        (void)Det_ReportError( RBA_AMU_MODULE_ID,
                               RBA_AMU_INSTANCE_ID,
                               RBA_AMU_APIID_ASYNCCALCGRADIENTS,
                               RBA_AMU_E_PARAM_POINTER);
    }
#endif

     return retValue_uo;
#else

     (void)idModel_cen;
     (void)idCalcNumber_cen;
     (void)inputVect_cpcf32;
     (void)gradients_cu32;
     (void)cntVectors_cu8;
     return E_NOT_OK;
#endif


}


/*!
 ***********************************************************************************************************************
 * \brief calculates an Amu model Async.
 *
* \param[in] idModel_cen : enumerated model name.
* \param[in] idCalcNumber_cen : enumerated model calculation name.
* \param[in] inputVect_cpcf32 : pointer of the input vectores.
* \param[in] cntVectors_cu8 : number of input vectors.*
 *
 * This function calls rba_Amu_PrvScheduleHwUnit() to start a new calculation
 *
 * \note Will only be available if the configuration parameter "rba_AmuInterruptMode" is set to true.\n
 *       If DET is active, invalid ModelId's will be reported to DET
 * \return E_OK: No error occured E_NOT_OK: An error occurs
 *
 ***********************************************************************************************************************
 */
Std_ReturnType rba_Amu_AsyncCalc(rba_Amu_Cfg_ModelNumber_ten     const idModel_cen,
                                 rba_Amu_Cfg_ModelCalcNumber_ten const idCalcNumber_cen,
                                 const float32* const inputVect_cpcf32,
                                 const uint8          cntVectors_cu8)
{
     Std_ReturnType                     retValue_uo =  E_OK;
     rba_Amu_Prv_Model_tst              *xAmu_Model_pst;
     rba_Amu_Prv_ModelCalc_tst          *xAmu_ModelCalc_pst;

     /* check model index */
    if (idModel_cen > RBA_AMU_CFG_LAST_MODEL_NUMBER)
    {
#if (RBA_AMU_CFG_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError( RBA_AMU_MODULE_ID,
                               RBA_AMU_INSTANCE_ID,
                               RBA_AMU_APIID_ASYNCCALC,
                               RBA_AMU_E_PARAM);
#endif
        return (E_NOT_OK);
    }
    // make sure that the given model calculation index is in a valid range
    if (idCalcNumber_cen > RBA_AMU_CFG_LAST_MODEL_CALCULATION_NUMBER)
    {
  #if (RBA_AMU_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError( RBA_AMU_MODULE_ID,
                                RBA_AMU_INSTANCE_ID,
                                RBA_AMU_APIID_GETCALCULATIONSTATUS,
                                RBA_AMU_E_INVALID_MODELCALC_E);
  #endif
        return (E_NOT_OK);
    }
    if (inputVect_cpcf32 == NULL_PTR)
    {
#if (RBA_AMU_CFG_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError( RBA_AMU_MODULE_ID,
                               RBA_AMU_INSTANCE_ID,
                               RBA_AMU_APIID_ASYNCCALC,
                               RBA_AMU_E_PARAM);
#endif
        return (E_NOT_OK);
    }



    xAmu_Model_pst = &rba_Amu_Prv_xModels_ast[idModel_cen];
    xAmu_ModelCalc_pst       = &rba_Amu_Prv_xModelCalcs_ast[idCalcNumber_cen];




    /* Check if the Model Format is correct */
    if ( xAmu_Model_pst->ModelParseState_en == AMU_MODEL_PARSE_OK_E)
    {
        if (xAmu_ModelCalc_pst->ModelCalcState_en == RBA_AMU_MODEL_CALC_PENDING)
        {
#if (RBA_AMU_CFG_DEV_ERROR_DETECT == STD_ON)
            (void)Det_ReportError( RBA_AMU_MODULE_ID,
                                   RBA_AMU_INSTANCE_ID,
                                   RBA_AMU_APIID_ASYNCCALC,
                                   RBA_AMU_E_MODEL_ALREADY_REQUESTED);
#endif
            return (E_NOT_OK);
    }

    if ( cntVectors_cu8 > rba_Amu_ModelCalcIndex_acst [xAmu_ModelCalc_pst->idxModelCalcCfg_u8].maxInputVectors_u8 )
    {
#if (RBA_AMU_CFG_DEV_ERROR_DETECT == STD_ON)
            (void)Det_ReportError( RBA_AMU_MODULE_ID,
                                    RBA_AMU_INSTANCE_ID,
                                    RBA_AMU_APIID_ASYNCCALC,
                                    RBA_AMU_E_PARAM);
#endif
        return (E_NOT_OK);

    }

        SchM_Enter_Amu_Driver();

        /* MR12 RULE 11.3 VIOLATION: cast cannot be avoided here */
       rba_BswSrv_MemSet32(
             (uint32*)&rba_Amu_ModelCalcIndex_acst [xAmu_ModelCalc_pst->idxModelCalcCfg_u8].calcResultBuffer_pf32[ 0 ],
             0u,
             sizeof(float32) * (rba_Amu_ModelCalcIndex_acst [xAmu_ModelCalc_pst->idxModelCalcCfg_u8].Gradients_u8 + 1) );

        rba_BswSrv_MemSet32(
             (uint32*)&rba_Amu_ModelCalcIndex_acst [xAmu_ModelCalc_pst->idxModelCalcCfg_u8].calcStateBuffer_u32[ 0 ],
             0u,
             sizeof(float32) * (rba_Amu_ModelCalcIndex_acst [xAmu_ModelCalc_pst->idxModelCalcCfg_u8].Gradients_u8 + 1) );


        xAmu_ModelCalc_pst->nrCalcs_u32++;

        xAmu_ModelCalc_pst->ModelCalcState_en = RBA_AMU_MODEL_CALC_PENDING;

        rba_Amu_Prv_Queue_InitModelCalculation(
                            xAmu_Model_pst,
                            xAmu_ModelCalc_pst,
                            inputVect_cpcf32,
                            cntVectors_cu8 );


        rba_Amu_Prv_ScheduleHwUnit();


        SchM_Exit_Amu_Driver();
    }
#if (RBA_AMU_CFG_DEV_ERROR_DETECT == STD_ON)
    else
    {
        (void)Det_ReportError( RBA_AMU_MODULE_ID,
                               RBA_AMU_INSTANCE_ID,
                               RBA_AMU_APIID_ASYNCCALC,
                               RBA_AMU_E_PARAM_POINTER);
    }
#endif

     return retValue_uo;

}


/*!
 ***********************************************************************************************************************
 * \brief query the state of the Model calculation.
 *
 * \param[in] idx_en: enumerated model name
 * \param[in] idCalcNumber_cen : enumerated model calculation name.
 * \return  Model calculation result status.
 *
 * \note Will only be available if the configuration parameter "rba_AmuInterruptMode" is set to true
 *
 ***********************************************************************************************************************
 */
Std_ReturnType rba_Amu_GetCalculationState(rba_Amu_Cfg_ModelNumber_ten     const idModel_cen,
                                           rba_Amu_Cfg_ModelCalcNumber_ten const idCalcNumber_cen,
                                           rba_Amu_ModelResultType_ten*    const modelResultState_cpen)
{
    // make sure that the given model index is in a valid range
    if (idModel_cen > RBA_AMU_CFG_LAST_MODEL_NUMBER)
    {
#if (RBA_AMU_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError( RBA_AMU_MODULE_ID,
                                RBA_AMU_INSTANCE_ID,
                                RBA_AMU_APIID_GETCALCULATIONSTATUS,
                                RBA_AMU_E_INVALID_MODEL_E);
#endif
        return (E_NOT_OK);
    }


    // make sure that the given model calculation index is in a valid range
    if (idCalcNumber_cen > RBA_AMU_CFG_LAST_MODEL_CALCULATION_NUMBER)
    {
#if (RBA_AMU_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError( RBA_AMU_MODULE_ID,
                                RBA_AMU_INSTANCE_ID,
                                RBA_AMU_APIID_GETCALCULATIONSTATUS,
                                RBA_AMU_E_INVALID_MODELCALC_E);
#endif
        return (E_NOT_OK);
    }


    *modelResultState_cpen = rba_Amu_Prv_xModelCalcs_ast[idCalcNumber_cen].ModelCalcState_en;

    return E_OK;
}


/*!
 ***********************************************************************************************************************
 * \brief returns the calculation result.
 *
 * \param[in] idModel_cen:   enumerated model name.
 * \param[in] idCalcNumber_cen : enumerated model calculation name.
 * \param[in,out] resultBuffer_cppf32 : reference to the users result buffer pointer
 * \param[in,out] stateBuffer_cppu32 : reference to the users state buffer pointer
 *
 * \retval  rba_Amu_Status_ten
 * \note Will only be available if the configuration parameter "rba_AmuInterruptMode"
 * is set to true.
 *
 ***********************************************************************************************************************
 */
extern rba_Amu_Status_ten rba_Amu_GetResult(rba_Amu_Cfg_ModelNumber_ten const  idModel_cen,
                                            rba_Amu_Cfg_ModelCalcNumber_ten const  idCalcNumber_cen,
                                            float32**                       const  resultBuffer_cppf32,
                                            uint32**                        const  stateBuffer_cppu32)
{
    rba_Amu_Status_ten                  state_en            = AMU_OK_E;
    rba_Amu_Prv_Model_tst               *xAmu_Model_pst;
    rba_Amu_Prv_ModelCalc_tst           *xAmu_ModelCalc_pst;


     /* check model index */
    if (idModel_cen > RBA_AMU_CFG_LAST_MODEL_NUMBER)
    {
#if (RBA_AMU_CFG_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError( RBA_AMU_MODULE_ID,
                               RBA_AMU_INSTANCE_ID,
                               RBA_AMU_APIID_GETRESULT,
                               RBA_AMU_E_INVALID_MODEL_E);
#endif
        return (AMU_NOT_OK_E);
    }
    if (idCalcNumber_cen > RBA_AMU_CFG_LAST_MODEL_CALCULATION_NUMBER)
    {
#if (RBA_AMU_CFG_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError( RBA_AMU_MODULE_ID,
                               RBA_AMU_INSTANCE_ID,
                               RBA_AMU_APIID_ASYNCCALC,
                               RBA_AMU_E_INVALID_MODELCALC_E);
#endif
        return (AMU_NOT_OK_E);
    }

    /* make sure that the pointer to result_ps is not a NULL pointer*/
    if (resultBuffer_cppf32 == NULL_PTR)
    {
#if (RBA_AMU_CFG_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError( RBA_AMU_MODULE_ID,
                               RBA_AMU_INSTANCE_ID,
                               RBA_AMU_APIID_GETRESULT,
                               RBA_AMU_E_PARAM_POINTER);
#endif
         return (AMU_NOT_OK_E);
    }
    if (stateBuffer_cppu32 == NULL_PTR)
    {
#if (RBA_AMU_CFG_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError( RBA_AMU_MODULE_ID,
                               RBA_AMU_INSTANCE_ID,
                               RBA_AMU_APIID_GETRESULT,
                               RBA_AMU_E_PARAM_POINTER);
#endif
         return (AMU_NOT_OK_E);
    }

    /* get pointer to Model data structure */
    xAmu_Model_pst          = &rba_Amu_Prv_xModels_ast[idModel_cen];
    xAmu_ModelCalc_pst      = &rba_Amu_Prv_xModelCalcs_ast[idCalcNumber_cen];


    /* Check if the Model Format is correct */
    if( xAmu_Model_pst->ModelParseState_en != AMU_MODEL_PARSE_OK_E )
    {
#if (RBA_AMU_CFG_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError( RBA_AMU_MODULE_ID,
                               RBA_AMU_INSTANCE_ID,
                               RBA_AMU_APIID_GETRESULT,
                               RBA_AMU_E_MODELDATA_INVALID_E);
#endif
        return (AMU_NOT_OK_E);
    }

    state_en = xAmu_ModelCalc_pst->QueueEntry_st.calculationResultState_tst;

    rba_Amu_ModelCalcIndex_acst[ xAmu_ModelCalc_pst->idxModelCalcCfg_u8 ].calcStateBuffer_u32[ 0 ]  = (uint32) state_en;

    xAmu_ModelCalc_pst->ModelCalcState_en  = RBA_AMU_MODEL_CALC_INIT;

    *resultBuffer_cppf32 = &rba_Amu_ModelCalcIndex_acst [xAmu_ModelCalc_pst->idxModelCalcCfg_u8].calcResultBuffer_pf32[0];

    *stateBuffer_cppu32 = &rba_Amu_ModelCalcIndex_acst [xAmu_ModelCalc_pst->idxModelCalcCfg_u8].calcStateBuffer_u32[0];

    rba_Amu_Prv_Queue_InitEntry( &xAmu_ModelCalc_pst->QueueEntry_st );

    return state_en;
}


#endif




#if (RBA_AMU_CFG_INTERRUPT_MODE == STD_OFF)


///////////////////////////////////////////////////////////////////////////////
//! \brief Calculates the RAM passed AMU-DataSet..
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-reentrant
//!
//! \param[in]     idx_en: enumerated model name.
//! \param[in]     idxCalcNumber_cen: enumerated model calculation name.
//! \param[in]     inputVect_pf32: pointer to input vector.
//! \param[in,out] resultBuffer_cppf32: pointer to result buffer.
//! \param[in,out] stateBuffer_cppu32: pointer to result state buffer.
//!
//! \return E_OK: Function execution successfully completed.
//!         E_NOT_OK: Function execution failed due to configuration errors or unexpected call.
//!
//! \pre rba_Amu is initialized.
//!
///////////////////////////////////////////////////////////////////////////////

Std_ReturnType rba_Amu_Calc (rba_Amu_Cfg_ModelNumber_ten       const idx_en,
                             rba_Amu_Cfg_ModelCalcNumber_ten   const idxCalcNumber_cen,
                             const float32*                    const inputVect_cpcf32,
                             float32**                         const resultBuffer_cppf32,
                             uint32**                          const stateBuffer_cppu32)
{
    rba_Amu_Prv_Model_tst              *xAmu_Model_pst;
    rba_Amu_Prv_ModelCalc_tst          *xAmu_ModelCalc_pst;
    Std_ReturnType                      retValue_uo         = E_NOT_OK;
    rba_Amu_Status_ten                  state_en            = AMU_OK_E;
    rba_Amu_Status_ten                  state_limit_en      = AMU_OK_E;
    float32                             meanValue_f32       = 0.0f;

#if (RBA_AMU_AUTOMATIC_ASSIGNMENT_MODE   == STD_ON)
    uint32                              xCoreID_u32 = rba_BswSrv_GetPhysCore();
#endif

#if (RBA_AMU_CFG_DEV_ERROR_DETECT == STD_ON)
     /* check model index */
    if (idx_en > RBA_AMU_CFG_LAST_MODEL_NUMBER)
    {
        (void)Det_ReportError( RBA_AMU_MODULE_ID,
                               RBA_AMU_INSTANCE_ID,
                               RBA_AMU_APIID_CALC,
                               RBA_AMU_E_INVALID_MODEL_E);
        return (E_NOT_OK);
    }
    if (inputVect_cpcf32 == NULL_PTR)
    {
        (void)Det_ReportError( RBA_AMU_MODULE_ID,
                               RBA_AMU_INSTANCE_ID,
                               RBA_AMU_APIID_CALC,
                               RBA_AMU_E_PARAM_POINTER);

        return (E_NOT_OK);
    }

    if (resultBuffer_cppf32 == NULL_PTR)
    {
        (void)Det_ReportError( RBA_AMU_MODULE_ID,
                               RBA_AMU_INSTANCE_ID,
                               RBA_AMU_APIID_CALC,
                               RBA_AMU_E_PARAM_POINTER);

        return (E_NOT_OK);
    }

    if (stateBuffer_cppu32 == NULL_PTR)
    {
        (void)Det_ReportError( RBA_AMU_MODULE_ID,
                               RBA_AMU_INSTANCE_ID,
                               RBA_AMU_APIID_CALC,
                               RBA_AMU_E_PARAM_POINTER);

        return (E_NOT_OK);
    }

#endif
   /* get pointer to Model data structure */
    xAmu_Model_pst      = &rba_Amu_Prv_xModels_ast[idx_en];

    /* get pointer to Model calculation data structure */
    xAmu_ModelCalc_pst  = &rba_Amu_Prv_xModelCalcs_ast[idxCalcNumber_cen];

    /* set Referenze to the Model*/
    xAmu_ModelCalc_pst->QueueEntry_st.xAmu_Model_cpst = xAmu_Model_pst;

    /*Initialize Result Buffers */
    rba_Amu_ModelCalcIndex_acst [xAmu_ModelCalc_pst->idxModelCalcCfg_u8].calcResultBuffer_pf32[0] = 0.0f;
    rba_Amu_ModelCalcIndex_acst [xAmu_ModelCalc_pst->idxModelCalcCfg_u8].calcStateBuffer_u32[0] = 0;

#if (RBA_AMU_AUTOMATIC_ASSIGNMENT_MODE  == STD_ON)
# if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
    if (xCoreID_u32 == 0ul)
    {
        xAmu_Model_pst->idxHwUnit_en = RBA_AMU_HW_UNIT0;
    }
    else if( xCoreID_u32 == 1ul )
    {
        xAmu_Model_pst->idxHwUnit_en = RBA_AMU_HW_UNIT1;
    }
    else
    {
        return (E_NOT_OK);
    }
# else
    if (xCoreID_u32 == 0ul)
    {
        xAmu_Model_pst->idxHwUnit_en = RBA_AMU_HW_UNIT0;
     }
     else if( xCoreID_u32 == 1ul )
     {
         xAmu_Model_pst->idxHwUnit_en = RBA_AMU_HW_UNIT1;
     }
     else
     {
         return (E_NOT_OK);
     }
# endif
#endif

    /* Check if the Model Format is correct */
    if (  xAmu_Model_pst->ModelParseState_en == AMU_MODEL_PARSE_OK_E )
    {
        xAmu_ModelCalc_pst->nrCalcs_u32++;

        rba_Amu_PrvStopCheck( xAmu_ModelCalc_pst );

        /* copy input vector to RAM - DMA usage not possible due to alignment */
        /* MR12 RULE 11.3 VIOLATION:  cast cannot be avoided here */
        rba_BswSrv_MemCopy32((uint32*)xAmu_ModelCalc_pst->startInputVector_pf32,
                                     (const uint32*)inputVect_cpcf32,
                                     xAmu_Model_pst->nrDimensions_u8 * sizeof(float32));

        /* limit input vector */
        state_limit_en = rba_Amu_PrvLimitInputVector(&rba_Amu_Prv_xModels_ast[idx_en], (float32*)xAmu_ModelCalc_pst->startInputVector_pf32);


#if (RBA_AMU_CFG_DMA_RUNTIME == STD_ON)
        rba_Amu_PrvDmaCopy( idx_en, xAmu_Model_pst->dataAmuModelFlashParamaterStaticLength_cpf32, 1);
#endif

        /* loop over all sub models */
        for (xAmu_ModelCalc_pst->QueueEntry_st.calculatedSubModel_u8 = 0;
            (xAmu_ModelCalc_pst->QueueEntry_st.calculatedSubModel_u8 < xAmu_Model_pst->nrSubmodels_u8) && (state_en == AMU_OK_E);
             xAmu_ModelCalc_pst->QueueEntry_st.calculatedSubModel_u8++)
        {
           state_en = rba_Amu_PrvCalculate( xAmu_ModelCalc_pst );
        }

        if (state_en == AMU_OK_E)
        {

            if( (xAmu_Model_pst->amuModelMetaData2_pst->y_Transformation_u8 & 64u) == 64u)
            {
                meanValue_f32 =  rba_Amu_PrvCalcMean(xAmu_Model_pst, (xAmu_ModelCalc_pst->startInputVector_pf32 ));
            }

            /* calculate complete result */
            rba_Amu_ModelCalcIndex_acst [xAmu_ModelCalc_pst->idxModelCalcCfg_u8].calcResultBuffer_pf32[0] += meanValue_f32;
            /* perform the BoxCox revert calculation */
            rba_Amu_PrvCalculateBoxCoxRevert( xAmu_Model_pst, &rba_Amu_ModelCalcIndex_acst [xAmu_ModelCalc_pst->idxModelCalcCfg_u8].calcResultBuffer_pf32[0] );

             /* here state_en is AMU_OK_E - therefore use state from limit function */
            rba_Amu_ModelCalcIndex_acst [xAmu_ModelCalc_pst->idxModelCalcCfg_u8].calcStateBuffer_u32[0] = (uint32)state_limit_en;

            retValue_uo = E_OK;

        }
        else
        {
            /* here state_en is AMU_NOT_OK_E - therefore use error state */
            rba_Amu_ModelCalcIndex_acst [xAmu_ModelCalc_pst->idxModelCalcCfg_u8].calcStateBuffer_u32[0] =
                    (uint32)state_en;
        }

    }
    else
    {
        rba_Amu_ModelCalcIndex_acst [xAmu_ModelCalc_pst->idxModelCalcCfg_u8].calcStateBuffer_u32[0] =
                (uint32) xAmu_Model_pst->modelState_en;
    }

    *resultBuffer_cppf32 = &rba_Amu_ModelCalcIndex_acst [xAmu_ModelCalc_pst->idxModelCalcCfg_u8].calcResultBuffer_pf32[0];
    *stateBuffer_cppu32 = &rba_Amu_ModelCalcIndex_acst [xAmu_ModelCalc_pst->idxModelCalcCfg_u8].calcStateBuffer_u32[0];

    return retValue_uo;
}
#endif

#endif //RBA_AMU_CFG_USED


/**
 ***********************************************************************************************************************
* \brief function initializes all global variables of the rba_Amu module
*
*
* \param[in] configuration_pcst: Pointer to post-build configuration structure.
*
* \attention               Has to be called before any other rba_Amu function.
* \return void
*
* \rba_example
 * \code
 * #include "rba_Amu.h"
 * void main(void)
 * {
 *       rba_Amu_Init((const rba_Amu_ConfigType*)&rba_Amu_PostBuild_4Cyl);
 * }
 * \endcode
***********************************************************************************************************************
**/
void rba_Amu_Init(const rba_Amu_ConfigType* configuration_pcst)
{
#if (RBA_AMU_CFG_USED == STD_OFF)
   (void)configuration_pcst;
#else
   uint8                             loopCnt_u8;
   uint8_least                      idxHwUnit_qu8;
   uint8                        idxSubmodel_u8;

#if (RBA_AMU_CFG_DEV_ERROR_DETECT == STD_ON)
    if (configuration_pcst == NULL_PTR)
    {
        /* Invalid pointer to configuration.*/
        (void)Det_ReportError( RBA_AMU_MODULE_ID,
                               RBA_AMU_INSTANCE_ID,
                               RBA_AMU_APIID_INIT,
                               RBA_AMU_E_PARAM_E_PARAM_IS_NULL);
    }
    else if (rba_Amu_configType_pcst != NULL_PTR)
    {
        /* Driver has already been initialized.*/
        (void)Det_ReportError( RBA_AMU_MODULE_ID,
                               RBA_AMU_INSTANCE_ID,
                               RBA_AMU_APIID_INIT,
                               RBA_AMU_E_ALREADY_INITIALIZED);
    }
    else
#endif
    {

        rba_Amu_PrvDmaInit();

        for (idxHwUnit_qu8 = RBA_AMU_HW_UNIT0; idxHwUnit_qu8 < RBA_AMU_ABS_MAX_HWUNIT; idxHwUnit_qu8++)
        {
            rba_Amu_Prv_xHwUnit_ast[idxHwUnit_qu8].Amu_HwUnitState_en = RBA_AMU_HWUNIT_AVAILABLE;
#if (RBA_AMU_CFG_INTERRUPT_MODE == STD_ON)
            rba_Amu_Prv_xHwUnit_ast[idxHwUnit_qu8].xModelCalc_pst  = NULL_PTR;
#endif

#if (RBA_AMU_CFG_DEV_CALC_TIME_MEASUREMENT == STD_ON)
            rba_Amu_Prv_xHwUnit_ast[idxHwUnit_qu8].ti_ISR_CurrentCalculation_u32 = 0;
            rba_Amu_Prv_xHwUnit_ast[idxHwUnit_qu8].ti_ISR_RuntimeMax_u32 = 0;
            rba_Amu_Prv_xHwUnit_ast[idxHwUnit_qu8].ti_ISR_RuntimeMin_u32 = 0xFFFFFFFFU;
#endif
        }
#if (RBA_AMU_CFG_INTERRUPT_MODE == STD_ON)
        rba_Amu_Prv_Queue_Init();
#endif
        rba_Amu_PrvInitRegisters( );

        /* A valid configuration pointer marks the driver as initialized, too.*/
        rba_Amu_configType_pcst = configuration_pcst;

        /* model calc initialization */
        for (loopCnt_u8 = 0; loopCnt_u8 < (uint8)RBA_AMU_CFG_LAST_MODEL_CALCULATION_NUMBER; loopCnt_u8++)
        {

            rba_Amu_Prv_xModelCalcs_ast[loopCnt_u8].idxModelCalcCfg_u8 = loopCnt_u8;

            /* MR12 RULE 10.5 VIOLATION:
            enum values starts from 0, uint8 variable contains values
            derives from this enum, therefore cast is allowed*/
            rba_Amu_Prv_xModelCalcs_ast[loopCnt_u8].modelCalcNumber_en = (rba_Amu_Cfg_ModelCalcNumber_ten) loopCnt_u8;

            rba_Amu_Prv_xModelCalcs_ast->ModelCalcState_en = RBA_AMU_MODEL_CALC_INIT;

            for (idxSubmodel_u8 = 0; idxSubmodel_u8 < (uint8)RBA_AMU_CFG_MAX_SUBMODEL; idxSubmodel_u8++)
            {
                rba_Amu_Prv_xModelCalcs_ast[loopCnt_u8].Results_ast[idxSubmodel_u8].SubModelResultType = RBA_AMU_SUB_MODEL_OK;

#if (RBA_AMU_CFG_DEV_CALC_TIME_MEASUREMENT == STD_ON)
                rba_Amu_Prv_xModelCalcs_ast[loopCnt_u8].Results_ast[idxSubmodel_u8].tiCalcRuntimeMin_u32 = 0xFFFFFFFFU;
                rba_Amu_Prv_xModelCalcs_ast[loopCnt_u8].Results_ast[idxSubmodel_u8].tiCalcRuntimeMax_u32 = 0;
#endif

            }
        }



        /* loop over all models */
        for (loopCnt_u8 = 0; loopCnt_u8 < (uint8)RBA_AMU_CFG_LAST_MODEL_NUMBER; loopCnt_u8++)
        {

            /* check if model is used in this post build variant */
            if ((rba_Amu_configType_pcst->modelRefTbl_pcst[loopCnt_u8].modelData_pv) != NULL_PTR)
            {
                /* initialize model */
                 rba_Amu_Prv_ModelParser_InitAmuModel(
                                &rba_Amu_configType_pcst->modelRefTbl_pcst[loopCnt_u8],
                                loopCnt_u8);
            }
        }


   }
#endif   //RBA_AMU_CFG_USED
    return;
}

/*!
 ***********************************************************************************************************************
 * \brief Put the rba_Amu driver into uninitialized state.
 *
 * Before the driver is used again rba_Amu_Init() must be called. This function is not reentrant.
 *
 * \retval  E_OK        De-initialization completed successfully.
 * \retval  E_NOT_OK    rba_Amu driver is not initialized (only if DET is enabled).
 ***********************************************************************************************************************
 */
Std_ReturnType rba_Amu_DeInit(void)
{
    Std_ReturnType                     retValue_uo =  E_OK;
#if (RBA_AMU_CFG_USED == STD_ON)
#if (RBA_AMU_CFG_DEV_ERROR_DETECT == STD_ON)

    if (rba_Amu_configType_pcst != NULL_PTR)
    {
         rba_Amu_configType_pcst = NULL_PTR;

         /* MR12 RULE 11.3 VIOLATION:  cast cannot be avoided here */
         rba_BswSrv_MemSet32((uint32*)&rba_Amu_Prv_xModels_ast, 0,  sizeof(rba_Amu_Prv_xModels_ast) );
    }
    else
    {
        (void)Det_ReportError( RBA_AMU_MODULE_ID,
                               RBA_AMU_INSTANCE_ID,
                               RBA_AMU_APIID_DE_INIT,
                               RBA_AMU_E_UNINIT);

        retValue_uo = E_NOT_OK;
    }
#endif

#endif
    return retValue_uo;
}




/*! @} */

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/

