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

#ifndef RBA_AMU_H
#define RBA_AMU_H

/*!
 * \rba_comp rba_Amu
 *  @{
 */

#include "Std_Types.h"
#include "Platform_Types.h"
#include "rba_Amu_Cfg_Prv.h"
#include "rba_Amu_Prv_Types.h"
#include "rba_Amu_Cfg.h"




//! \brief Vendor ID
#define RBA_AMU_VENDOR_ID                       (6)

//! \brief Module ID
#define RBA_AMU_MODULE_ID                       (254)
//! \brief Instance ID
#define RBA_AMU_INSTANCE_ID                     (33)

//! \name AUTOSAR version 4.02
//! The version of this non-AUTOSAR component is equivalent to AUTOSAR 4.02.
//! @{
#define RBA_AMU_AR_RELEASE_MAJOR_VERSION        (4) //!< Major version
#define RBA_AMU_AR_RELEASE_MINOR_VERSION        (0) //!< Minor version
#define RBA_AMU_AR_RELEASE_REVISION_VERSION     (2) //!< Revision version
//! @}

//! \name Software version
//! Version of the vendor specific implementation of the module.
//! @{
#define RBA_AMU_SW_MAJOR_VERSION                (4)  //!< Software major version
#define RBA_AMU_SW_MINOR_VERSION                (22) //!< Software minor version
#define RBA_AMU_SW_PATCH_VERSION                (0)  //!< Software patch version

// Module checks to avoid integration of incompatible files
////////////////////////////////////////////////////////////
/* to be added
#if (RBA_AMU_CFG_CHECK_AUTOSAR_VERSION == STD_ON)
    #if (!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION) || !defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION))
        #error "AUTOSAR version numbers of Std_Types.h undefined."
    #endif
    #if ((RBA_AMU_AR_RELEASE_MAJOR_VERSION != STD_TYPES_AR_RELEASE_MAJOR_VERSION) \
        || (RBA_AMU_AR_RELEASE_MINOR_VERSION != STD_TYPES_AR_RELEASE_MINOR_VERSION))
        #error "AUTOSAR version numbers of this header and Std_Types.h are different."
    #endif
#endif
*/

//! \name DET error Id's for development errors that the RBA_AMU module can raise
//! @{
#define RBA_AMU_E_UNINIT                      (16)        //!< Function called prior to initialization.
#define RBA_AMU_E_ALREADY_INITIALIZED         (17)        //!< Amu driver and hardware already initialized.
#define RBA_AMU_E_PARAM                       (18)        //!< API service is called with incorrect parameter.
#define RBA_AMU_E_CALC_OVERFLOW               (20)        //!< AMU calculation causes an overflow
#define RBA_AMU_E_CALC_ERROR                  (21)        //!< AMU calculation causes an error
#define RBA_AMU_E_CALC_TIMEMOUT               (22)        //!< AMU calculation causes an timeout
#define RBA_AMU_E_BOXCOX_TYPE                 (23)        //!< Invalid Box-Cox Type
#define RBA_AMU_E_PARAM_POINTER               (24)        //!< API service is called with incorrect parameter pointer.
#define RBA_AMU_E_DATA_SIZE_E                 (25)        //!< AMU Model is too large
#define RBA_AMU_E_NAN_E                       (26)        //!< AMU calculation causes input value is Not a Number (NaN)
#define RBA_AMU_E_IINF_E                      (27)        //!< input value is infinity
#define RBA_AMU_E_OOV_E                       (28)        //!< output value is infinity
#define RBA_AMU_E_ME_E                        (29)        //!< error memory move engine
#define RBA_AMU_E_INVALID_MODEL_E             (31)        //!< Invalid Model used
#define RBA_AMU_E_DATAFORMAT_INVALID_E        (32)        //!< Invalid Data Format
#define RBA_AMU_E_MODELDATA_INVALID_E         (33)        //!< Invalid Model Data
#define RBA_AMU_E_INVALID_HW_UNIT_E           (34)        //!< Invalid HW Unit
#define RBA_AMU_E_PARAM_E_PARAM_IS_NULL       (35)        //!< Parameter is ::NULL_PTR.
#define RBA_AMU_E_S1AFLT_E                    (36)        //!< Stage1 Arithmetic Fault
#define RBA_AMU_E_S2AFLT_E                    (37)        //!< Stage2 Arithmetic Fault
#define RBA_AMU_E_NOT_8_BYTE_ALIGNED_E        (38)        //!< For Streaming (JDP) Beginn must be 8 byte aligned
#define RBA_AMU_E_INPUTLIMITED_MIN_E          (39)        //!< Input has been limited (MIN)
#define RBA_AMU_E_INPUTLIMITED_MAX_E          (40)        //!< Input has been limited (MAX)
#define RBA_AMU_E_REGISTER_CONFLICT_E         (41)        //!< ReGister Conflict ERRor
#define RBA_AMU_E_MODEL_ALREADY_REQUESTED     (42)        //!< Model is already in calculation.
#define RBA_AMU_E_DENORM_E                    (45)        //!< denormalized number
#define RBA_AMU_E_REQ_GRAD_NOT_AVALABLE_E     (46)        //!< Requested Gradient(s) are not available in Model Data
#define RBA_AMU_E_MODEL_NOT_IN_ARAM_E         (48)        //!< Model is not available in ARAM
#define RBA_AMU_E_INVALID_MODELCALC_E         (49)        //!< Invalid Model calculation used
#define RBA_AMU_E_REQ_INP_VECT_NOT_SUPP_E     (50)        //!< Requested number of Inputvectors exceeds supported
//! @}

//! \name rba_Amu module API service ID's for DET
//! @{
#define RBA_AMU_APIID_INIT                        (0)    //!< Id - rba_Amu_Init
#define RBA_AMU_APIID_GETVERSIONINFO              (1)    //!< Id - rba_Amu_GetVersionInfo
#define RBA_AMU_APIID_CALC                        (2)    //!< Id - rba_Amu_Calc
#define RBA_AMU_APIID_GETCALCULATIONSTATUS        (3)    //!< Id - rba_Amu_STARTCALC
#define RBA_AMU_APIID_STOPCALC                    (4)    //!< Id - rba_Amu_STOPCALC
#define RBA_AMU_APIID_PRVPREPCALC                 (5)    //!< Id - rba_Amu_PrvPrepCalc
#define RBA_AMU_APIID_PRVERRORHANDLING            (6)    //!< Id - rba_Amu_PrvErrorHandling
#define RBA_AMU_APIID_PRVCALCULATEAMUDATASIZE     (7)    //!< Id - rba_Amu_PrvCalculateAmuDataSize
#define RBA_AMU_APIID_MODELPARSERINITAMUMODEL     (8)    //!< Id - rba_Amu_Prv_ModelParser_InitAmuModel
#define RBA_AMU_APIID_PRVCALCULATEBOXCOXREVERT    (9)    //!< Id - rba_Amu_PrvCalculateBoxCoxRevert
#define RBA_AMU_APIID_ASYNCCALC                   (10)    //!< Id - rba_Amu_AsyncCalc
#define RBA_AMU_APIID_GETRESULT                   (11)    //!< Id - rba_Amu_GetResult
#define RBA_AMU_APIID_CALCHANDLERISR              (12)    //!< Id - rba_Amu_CalcHandlerISR
#define RBA_AMU_APIID_ERRORHANDLERISR             (13)    //!< Id - rba_Amu_ErrorHandlerISR
#define RBA_AMU_APIID_DE_INIT                     (14)    //!< Id - rba_Amu_DeInit
#define RBA_AMU_APIID_INPUT_LIMIT                 (15)    //!< Id - rba_Amu_PrvLimitInputVector//! @}
#define RBA_AMU_APIID_SCHEDULER                   (16)    //!< Id - rba_Amu_PrvScheduleHwUnit//! @}
#define RBA_AMU_APIID_ASYNCCALCGRADIENTS          (17)    //!< Id - rba_Amu_AsyncCalcGradients
#define RBA_AMU_APIID_PARSEMETADATA               (19)    //!< Id - rba_Amu_Prv_ModelParser_ParseMetaData


#if (RBA_AMU_CFG_USED == STD_ON)

#define RBA_AMU_START_SCTN_CODE_SLOW
#include "rba_Amu_MemMap.h"
// Readout version info.
#if (RBA_AMU_CFG_VERSION_INFO_API == STD_ON)
extern void rba_Amu_GetVersionInfo(Std_VersionInfoType* xInfo_pst);
#endif
#define RBA_AMU_STOP_SCTN_CODE_SLOW
#include "rba_Amu_MemMap.h"

#define RBA_AMU_START_SCTN_CODE_NORMAL
#include "rba_Amu_MemMap.h"

#if (RBA_AMU_CFG_INTERRUPT_MODE == STD_ON)

extern Std_ReturnType rba_Amu_AsyncCalc(rba_Amu_Cfg_ModelNumber_ten const idModel_cen,
                                    rba_Amu_Cfg_ModelCalcNumber_ten const idCalcNumber_cen,
                                                     const float32* const inputVect_cpcf32,
                                                     const uint8          cntVectors_cu8);

extern rba_Amu_Status_ten rba_Amu_GetResult( rba_Amu_Cfg_ModelNumber_ten     const idModel_cen,
                                         rba_Amu_Cfg_ModelCalcNumber_ten const idCalcNumber_cen,
                                         float32**                       const resultBuffer_cppf32,
                                         uint32**                        const stateBuffer_cppu32 );

extern Std_ReturnType rba_Amu_GetCalculationState(
                                                   rba_Amu_Cfg_ModelNumber_ten     const idModel_cen,
                                                   rba_Amu_Cfg_ModelCalcNumber_ten const idCalcNumber_cen,
                                                   rba_Amu_ModelResultType_ten*    const modelResultState_cpen);

extern Std_ReturnType rba_Amu_AsyncCalcGradients(
                                             rba_Amu_Cfg_ModelNumber_ten const idModel_cen,
                                             rba_Amu_Cfg_ModelCalcNumber_ten  const idCalcNumber_cen,
                                             const float32*                   const inputVect_cpcf32,
                                             const uint32                           gradients_cu32,
                                             const uint8                            cntVectors_cu8);

extern Std_ReturnType rba_Amu_Cancel(  rba_Amu_Cfg_ModelNumber_ten    const  idModel_cen,
                                       rba_Amu_Cfg_ModelCalcNumber_ten const idCalcNumber_cen);

#else
extern Std_ReturnType rba_Amu_Calc( rba_Amu_Cfg_ModelNumber_ten const idx_en,
                                    rba_Amu_Cfg_ModelCalcNumber_ten const idxCalcNumber_cen,
                                    const float32* const inputVect_cpcf32,
                                    float32** const resultBuffer_cppf32,
                                    uint32** const stateBuffer_cppu32);
#endif

#define RBA_AMU_STOP_SCTN_CODE_NORMAL
#include "rba_Amu_MemMap.h"

#endif // RBA_AMU_CFG_USED

#define RBA_AMU_START_SCTN_CODE_SLOW
#include "rba_Amu_MemMap.h"
extern void rba_Amu_Init(const rba_Amu_ConfigType* configuration_pcst);
extern Std_ReturnType rba_Amu_DeInit(void);
#define RBA_AMU_STOP_SCTN_CODE_SLOW
#include "rba_Amu_MemMap.h"

#endif // RBA_AMU_H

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
