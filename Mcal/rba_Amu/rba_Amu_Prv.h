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
 * \rba_comp rba_Amu_Prv
 *  @{
 */

#ifndef RBA_AMU_PRV_H
#define RBA_AMU_PRV_H
#include "rba_Amu.h"
#include "rba_Amu_Prv_Types.h"
#include "rba_Amu_Queue.h"


#define EIGHT_BYTE_ALIGNMENT
#define RBA_AMU_ABS_MAX_HWUNIT                          (2uL)           //!< Define the absolute maximum number of HW units.

#ifdef RBA_AMU_UNIT_TEST
#include <math.h>
#include "FLT_AMU_stub.h"
#include <simmain.h>
#endif

#if (RBA_AMU_CFG_INTERRUPT_MODE == STD_ON)
#define SchM_Enter_Amu_Driver()     rba_BswSrv_GetLockCommon()
#define SchM_Exit_Amu_Driver()      rba_BswSrv_ReleaseLockCommon()
#else
#define SchM_Enter_Amu_Driver()     rba_BswSrv_SuspendCoreLocalInt()
#define SchM_Exit_Amu_Driver()      rba_BswSrv_ResumeCoreLocalInt()
#endif





#if (RBA_AMU_CFG_USED == STD_ON)


#define RBA_AMU_START_SCTN_CODE_SLOW
#include "rba_Amu_MemMap.h"



extern void rba_Amu_PrvStopCheck( rba_Amu_Prv_ModelCalc_tst* const xAmu_ModelCalc_cpst );

extern void rba_Amu_PrvInitRegisters( void );
extern void rba_Amu_PrvResetAmuRegisters( const rba_Amu_Prv_Model_tst* const xAmu_Model_pst);

extern float32 rba_Amu_PrvCalcMean(
                                 const rba_Amu_Prv_Model_tst* const xAmu_Model_cpcst,
                                 const float32* inputVect_pcf32);

#define RBA_AMU_STOP_SCTN_CODE_SLOW
#include "rba_Amu_MemMap.h"

#define RBA_AMU_START_SCTN_CODE_NORMAL
#include "rba_Amu_MemMap.h"

#if (RBA_AMU_CFG_DEV_CALC_TIME_MEASUREMENT == STD_ON)
extern void rba_Amu_PrvTimeDiff(
                                 rba_Amu_Prv_ResultBuffer_tst   *xResult_pst,
                                 uint32                         tiStartEndCalculation_u32  );
#endif


extern rba_Amu_Status_ten rba_Amu_PrvLimitInputVector(
                                 const rba_Amu_Prv_Model_tst*  const xAmu_Model_cpcst,
                                  float32*    const  inputVect_pf32 );

extern void rba_Amu_PrvCalculateBoxCoxRevert(
                                 const rba_Amu_Prv_Model_tst* xAMU_Models_cpst,
                                 float32* const           amuResult_cpf32 );

#if (RBA_AMU_CFG_INTERRUPT_MODE == STD_ON)
extern void rba_Amu_Prv_ScheduleHwUnit(void);
extern void rba_Amu_Prv_PrepareHWUnit(  rba_Amu_Prv_xHwUnit_tst *xHwUnit_pst, rba_Amu_Prv_ModelCalc_tst  *xModelCalc_pst );

extern void rba_Amu_Prv_GradCalculationStateMachine(
                                      const rba_Amu_Prv_Model_tst   *xModel_pst,
                                      rba_Amu_Prv_ModelCalc_tst     *xModelCalc_pst);

extern void rba_Amu_Prv_CalcGradientResult(  const rba_Amu_Prv_Model_tst* const xModel_pst,
                                      rba_Amu_Prv_ModelCalc_tst  *xModelCalc_pst);

extern void rba_Amu_PrvHandleResult(uint8                      idxHwUnit_en,
                                    const rba_Amu_Prv_Model_tst *xModel_pst,
                                    rba_Amu_Prv_ModelCalc_tst* xModelCalc_pst,
                                    rba_Amu_Prv_xHwUnit_tst    *xHwUnit_pst);


extern void rba_Amu_PrvCancel( const rba_Amu_Prv_Model_tst*  const xAmu_Model_cpst, rba_Amu_Prv_ModelCalc_tst* const xAmu_ModelCalc_cpst );

extern void rba_Amu_PrvSetResultBufferAt(
                     uint8                  idx_u8,
                     uint8                  idxResultBuffer_u8,
                     float32                value_f32  );

extern void rba_Amu_PrvSetStateBufferAt(
                    uint8 idx_u8,
                    uint8 idxResultBuffer_u8,
                    const rba_Amu_Prv_QueueEntry_tst* const xQueueEntry_cpst   );


#else
extern void rba_Amu_PrvStopCalc( rba_Amu_Prv_ModelCalc_tst* const xAmu_ModelCalc_cpst );
extern rba_Amu_Status_ten rba_Amu_PrvCalculateModel( rba_Amu_Prv_ModelCalc_tst* const xAmu_ModelCalc_cpst );
extern rba_Amu_Status_ten rba_Amu_PrvCalculate( rba_Amu_Prv_ModelCalc_tst* xAmu_ModelCalc_cpst );
#endif

extern void rba_Amu_PrvPrepCalc( const rba_Amu_Prv_ModelCalc_tst   *rba_AMU_ModelCalc_pst );
extern void rba_Amu_Prv_SetRegisterP3_V( const rba_Amu_Prv_Model_tst* const   xAMU_Models_cpst, uint8 idxsubModelNum_u8 );
extern void rba_Amu_PrvCheckOfInterruptionAndResume(  rba_Amu_Prv_ModelCalc_tst* const xAmu_ModelCalc_cpst );
extern void rba_Amu_PrvPrepStartCalc(  rba_Amu_Prv_ModelCalc_tst* const xAmu_ModelCalc_cpst );


#if (RBA_AMU_CFG_DEV_ERROR_DETECT == STD_ON)
extern void rba_Amu_PrvErrorHandling( const rba_Amu_Prv_ResultBuffer_tst* const xResult_cpst, rba_Amu_Status_ten calc_state_en  );
#endif


#define RBA_AMU_STOP_SCTN_CODE_NORMAL
#include "rba_Amu_MemMap.h"


extern rba_Amu_Prv_xHwUnit_tst rba_Amu_Prv_xHwUnit_ast[RBA_AMU_ABS_MAX_HWUNIT];
extern rba_Amu_Prv_Model_tst rba_Amu_Prv_xModels_ast[RBA_AMU_CFG_LAST_MODEL_NUMBER];
extern rba_Amu_Prv_ModelCalc_tst rba_Amu_Prv_xModelCalcs_ast[RBA_AMU_CFG_LAST_MODEL_CALCULATION_NUMBER];

#endif // (RBA_AMU_CFG_USED == STD_ON)
#endif // (RBA_AMU_PRV_H)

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
