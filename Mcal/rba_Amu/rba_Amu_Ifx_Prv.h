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
#ifndef RBA_AMU_IFX_PRV
#define RBA_AMU_IFX_PRV

/*!
 * \rba_comp rba_Amu_Ifx_Prv
 *  @{
 */
#include "rba_Amu.h"



#include "rba_Amu_Prv.h"
#include "Mcu_Cfg_Machine.h"
//#include "rba_Amu_Queue.h"
#include "rba_BswSrv.h"

#if (RBA_AMU_CFG_USED == STD_ON)


#include RBA_REG_AMU_H                        // Amu register inclusion
#include RBA_REG_ADMA_H                       // ADMA register inclusion







#define RBA_AMU_EER_INAN (1u << RBA_REG_AMU_EER_INAN_POS)
#define RBA_AMU_EER_IIF (1u << RBA_REG_AMU_EER_IINF_POS)






#define RBA_AMU_START_SEC_LABEL_ONLY
#include "rba_Amu_MemMap.h"
extern uint32 __AMU_SYSRAM_START[RBA_AMU_CFG_MEMORY_REQUEST];
#define RBA_AMU_STOP_SEC_LABEL_ONLY
#include "rba_Amu_MemMap.h"

#define  RBA_AMU_OVERFLOWERROR  (1u << RBA_REG_AMU2_SEIRCH0_OVIRQ_POS)
#define  RBA_AMU_ERROR          (1u << RBA_REG_AMU2_SEIRCH0_ERIRQ_POS)

#if (RBA_AMU_PARALLEL_MODE == STD_ON)



#define RBA_AMU_REG_VPTR(x, y)               AMU[0].VPFLOAT          =  AMU[1].VPFLOAT   = ((y));
#define RBA_AMU_REG_VPTR_CLEAR(x)            AMU[0].VPFLOAT          =  AMU[1].VPFLOAT   = NULL_PTR;
#define RBA_AMU_REG_VPTR_STREAMING(x,y)      AMU[0].VPFLOAT          =  AMU[1].VPFLOAT   = ((y));

#define RBA_AMU_REG_LPTR(x, y)               AMU[0].LPFLOAT          =  AMU[1].LPFLOAT   = (start_cpf + (y));
#define RBA_AMU_REG_LPTR_CLEAR(x)            AMU[0].LPFLOAT          =  AMU[1].LPFLOAT   = NULL_PTR;
#define RBA_AMU_REG_UPTR(x, y)               AMU[0].UPFLOAT          =  AMU[1].UPFLOAT   = (y);
#define RBA_AMU_REG_P1PTR(x, y)              AMU[0].P1PFLOAT         =  AMU[1].P1PFLOAT  = (start_cpf + (y));
#define RBA_AMU_REG_P1PTR_CLEAR(x)           AMU[0].P1PFLOAT         =  AMU[1].P1PFLOAT  = NULL_PTR;
#define RBA_AMU_REG_P2PTR(x, y)              AMU[0].P2PFLOAT         =  AMU[1].P2PFLOAT  = (start_cpf + (y));
#define RBA_AMU_REG_P2PTR_CLEAR(x)           AMU[0].P2PFLOAT         =  AMU[1].P2PFLOAT  = NULL_PTR;
#define RBA_AMU_REG_P3PTR(x, y)              AMU[0].P3PFLOAT         =  AMU[1].P3PFLOAT  = ((y));
#define RBA_AMU_REG_P3PTR_STREAMING(x,y)     AMU[0].P3PFLOAT         =  AMU[1].P3PFLOAT  = ((y));
#define RBA_AMU_REG_P3PTR_CLEAR(x)           AMU[0].P3PFLOAT         =  AMU[1].P3PFLOAT  = NULL_PTR;
#define RBA_AMU_REG_P4(x, y)                 AMU[0].P4FLOAT          =  AMU[1].P4FLOAT   = (y);
#define RBA_AMU_REG_P6_L(x, y)               AMU[0].P6SINT           =  (y);
#define RBA_AMU_REG_P6_H(x, y)               AMU[1].P6SINT           =  (y);
#define RBA_AMU_REG_P7(x, y)                 AMU[0].P7SINT           =  AMU[1].P7SINT    = (y);


#define RBA_AMU_REG_P10_SET(x, y)            AMU[0].P10SINT        = (y);AMU[1].P10SINT        = (y);


#define RBA_AMU_START_CALC                   RBA_AMU_START_AMU_CALC( 0 ) RBA_AMU_START_AMU_CALC( 1 )
#define RBA_AMU_CALC_STOP                    RBA_AMU_CALC_AMU_STOP(0)    RBA_AMU_CALC_AMU_STOP(1)
#define RBA_AMU_CALC_RUNNING                 RBA_AMU_CALC_AMU_RUNNING(0u) || RBA_AMU_CALC_AMU_RUNNING(1u)
#define RBA_AMU_WAITING                      ((RBA_AMU_CALC_FINISHED( RBA_AMU_HW_UNIT0 ) == FALSE) ||  (RBA_AMU_CALC_FINISHED( RBA_AMU_HW_UNIT1 ) == FALSE))
#define RBA_AMU_CALC_AMU_ERROR               RBA_AMU_CALC_ERROR(RBA_AMU_HW_UNIT0) ||  RBA_AMU_CALC_ERROR(RBA_AMU_HW_UNIT1)

#define RBA_AMU_ENABLE_LIMIT(x)              RBA_AMU_ENABLE_LIMIT_AMU(0)  RBA_AMU_ENABLE_LIMIT_AMU(1)
#define RBA_AMU_DISABLE_LIMIT(x)             RBA_AMU_DISABLE_LIMIT_AMU(0) RBA_AMU_DISABLE_LIMIT_AMU(1)
#define RBA_AMU_CALC_MAX_SPEED_CTRL_1ClC_SET RBA_AMU_CALC_MAX_SPEED_CTRL_1ClC( 0 )   RBA_AMU_CALC_MAX_SPEED_CTRL_1ClC( 1 )
#define RBA_AMU_CALC_MAX_SPEED_CTRL_2ClC_SET RBA_AMU_CALC_MAX_SPEED_CTRL_2ClC( 0 )   RBA_AMU_CALC_MAX_SPEED_CTRL_2ClC( 1 )
#define RBA_AMU_CALC_MAX_SPEED_CTRL_3ClC_SET RBA_AMU_CALC_MAX_SPEED_CTRL_3ClC( 0 )   RBA_AMU_CALC_MAX_SPEED_CTRL_3ClC( 1 )
#define RBA_AMU_CALC_MAX_SPEED_CTRL_4ClC_SET RBA_AMU_CALC_MAX_SPEED_CTRL_4ClC( 0 )   RBA_AMU_CALC_MAX_SPEED_CTRL_4ClC( 1 )
#define RBA_AMU_CALC_MAX_SPEED_CTRL_5ClC_SET RBA_AMU_CALC_MAX_SPEED_CTRL_5ClC( 0 )   RBA_AMU_CALC_MAX_SPEED_CTRL_5ClC( 1 )
#define RBA_AMU_CALC_MAX_SPEED_CTRL_6ClC_SET RBA_AMU_CALC_MAX_SPEED_CTRL_6ClC( 0 )   RBA_AMU_CALC_MAX_SPEED_CTRL_6ClC( 1 )
#define RBA_AMU_CALC_MAX_SPEED_CTRL_7ClC_SET RBA_AMU_CALC_MAX_SPEED_CTRL_7ClC( 0 )   RBA_AMU_CALC_MAX_SPEED_CTRL_7ClC( 1 )
#define RBA_AMU_CALC_MAX_SPEED_CTRL_8ClC_SET RBA_AMU_CALC_MAX_SPEED_CTRL_8ClC( 0 )   RBA_AMU_CALC_MAX_SPEED_CTRL_8ClC( 1 )


#define RBA_AMU_CALC_SPEED_FULL_SET          RBA_AMU_CALC_SPEED_FULL( 0 )    RBA_AMU_CALC_SPEED_FULL( 1 )
#define RBA_AMU_CALC_SPEED_HALF_SET          RBA_AMU_CALC_SPEED_HALF( 0 )    RBA_AMU_CALC_SPEED_HALF( 1 )
#define RBA_AMU_CALC_SPEED_QUARTER_SET       RBA_AMU_CALC_SPEED_QUARTER( 0 ) RBA_AMU_CALC_SPEED_QUARTER( 1 )
#define RBA_AMU_CALC_SPEED_ONE_8TH_SET       RBA_AMU_CALC_SPEED_ONE_8TH( 0 ) RBA_AMU_CALC_SPEED_ONE_8TH( 1 )
#else //RBA_AMU_PARALLEL_MODE OFF


#define RBA_AMU_REG_VPTR(x, y)               AMU[(x)].VPFLOAT        = ((y));
#define RBA_AMU_REG_VPTR_CLEAR(x)            AMU[(x)].VPFLOAT        = NULL_PTR;
#define RBA_AMU_REG_VPTR_STREAMING(x,y)       AMU[(x)].VPFLOAT        = ((y));
#define RBA_AMU_REG_LPTR(x, y)               AMU[(x)].LPFLOAT        = (start_cpf + (y));
#define RBA_AMU_REG_LPTR_CLEAR(x)            AMU[(x)].LPFLOAT        = NULL_PTR;
#define RBA_AMU_REG_UPTR(x, y)               AMU[(x)].UPFLOAT        = (y);
#define RBA_AMU_REG_P1PTR(x, y)              AMU[(x)].P1PFLOAT       = (start_cpf + (y));
#define RBA_AMU_REG_P1PTR_CLEAR(x)           AMU[(x)].P1PFLOAT       = NULL_PTR;
#define RBA_AMU_REG_P2PTR(x, y)              AMU[(x)].P2PFLOAT       = (start_cpf + (y));
#define RBA_AMU_REG_P2PTR_CLEAR(x)           AMU[(x)].P2PFLOAT       = NULL_PTR;
#define RBA_AMU_REG_P3PTR(x, y)              AMU[(x)].P3PFLOAT       = ((y));
#define RBA_AMU_REG_P3PTR_STREAMING(x,y)     AMU[(x)].P3PFLOAT       = ((y));
#define RBA_AMU_REG_P3PTR_CLEAR(x)           AMU[(x)].P3PFLOAT       = NULL_PTR;
#define RBA_AMU_REG_P4(x, y)                 AMU[(x)].P4FLOAT        = (y);

#define RBA_AMU_REG_P6(x, y)                 AMU[(x)].P6SINT         = (y);
#define RBA_AMU_REG_P7(x, y)                 AMU[(x)].P7SINT         = (y);

#define RBA_AMU_REG_P10_SET(x, y)            AMU[(x)].P10SINT        = (y);
#define RBA_AMU_START_CALC                   RBA_AMU_START_AMU_CALC(xAmu_ModelCalc_cpst->QueueEntry_st.xAmu_Model_cpst->idxHwUnit_en)
#define RBA_AMU_CALC_STOP                    RBA_AMU_CALC_AMU_STOP(xAmu_ModelCalc_cpst->QueueEntry_st.xAmu_Model_cpst->idxHwUnit_en)
#define RBA_AMU_CALC_RUNNING                 RBA_AMU_CALC_AMU_RUNNING(xAmu_ModelCalc_cpst->QueueEntry_st.xAmu_Model_cpst->idxHwUnit_en)
#define RBA_AMU_WAITING                      (RBA_AMU_CALC_FINISHED( xAmu_ModelCalc_cpst->QueueEntry_st.xAmu_Model_cpst->idxHwUnit_en ) == FALSE)


#define RBA_AMU_CALC_AMU_ERROR               RBA_AMU_CALC_ERROR(xAmu_ModelCalc_cpst->QueueEntry_st.xAmu_Model_cpst->idxHwUnit_en)







#define RBA_AMU_CALC_SPEED_FULL_SET          RBA_AMU_CALC_SPEED_FULL( xAmu_Model_pst->idxHwUnit_en )
#define RBA_AMU_CALC_SPEED_HALF_SET          RBA_AMU_CALC_SPEED_HALF( xAmu_Model_pst->idxHwUnit_en )
#define RBA_AMU_CALC_SPEED_QUARTER_SET       RBA_AMU_CALC_SPEED_QUARTER( xAmu_Model_pst->idxHwUnit_en )
#define RBA_AMU_CALC_SPEED_ONE_8TH_SET       RBA_AMU_CALC_SPEED_ONE_8TH( xAmu_Model_pst->idxHwUnit_en )

#define RBA_AMU_CALC_MAX_SPEED_CTRL_1ClC_SET RBA_AMU_CALC_MAX_SPEED_CTRL_1ClC( xAmu_Model_pst->idxHwUnit_en )
#define RBA_AMU_CALC_MAX_SPEED_CTRL_2ClC_SET RBA_AMU_CALC_MAX_SPEED_CTRL_2ClC( xAmu_Model_pst->idxHwUnit_en )
#define RBA_AMU_CALC_MAX_SPEED_CTRL_3ClC_SET RBA_AMU_CALC_MAX_SPEED_CTRL_3ClC( xAmu_Model_pst->idxHwUnit_en )
#define RBA_AMU_CALC_MAX_SPEED_CTRL_4ClC_SET RBA_AMU_CALC_MAX_SPEED_CTRL_4ClC( xAmu_Model_pst->idxHwUnit_en )
#define RBA_AMU_CALC_MAX_SPEED_CTRL_5ClC_SET RBA_AMU_CALC_MAX_SPEED_CTRL_5ClC( xAmu_Model_pst->idxHwUnit_en )
#define RBA_AMU_CALC_MAX_SPEED_CTRL_6ClC_SET RBA_AMU_CALC_MAX_SPEED_CTRL_6ClC( xAmu_Model_pst->idxHwUnit_en )
#define RBA_AMU_CALC_MAX_SPEED_CTRL_7ClC_SET RBA_AMU_CALC_MAX_SPEED_CTRL_7ClC( xAmu_Model_pst->idxHwUnit_en )
#define RBA_AMU_CALC_MAX_SPEED_CTRL_8ClC_SET RBA_AMU_CALC_MAX_SPEED_CTRL_8ClC( xAmu_Model_pst->idxHwUnit_en )



#define RBA_AMU_ENABLE_LIMIT(x)              RBA_AMU_ENABLE_LIMIT_AMU(x)
#define RBA_AMU_DISABLE_LIMIT(x)             RBA_AMU_DISABLE_LIMIT_AMU(x)
#endif //RBA_AMU_PARALLEL_MODE OFF

#define RBA_AMU_REG_CTRL1                      AMU[0].CTRL1          =  (AMU[0].CTRL1 & ~(1uL << RBA_REG_AMU0_CTRL1_CFGSET_POS)) | ((1uL << RBA_REG_AMU0_CTRL1_CFGSET_POS));\
                                               AMU[1].CTRL1          =  (AMU[1].CTRL1 & ~(1uL << RBA_REG_AMU0_CTRL1_CFGSET_POS)) | ((1uL << RBA_REG_AMU0_CTRL1_CFGSET_POS));

/*Clear Stage X  eXecution State */
#define  RBA_AMU_RESET_AMU_STAGE(x)          (void)0;

#define RBA_AMU_CALC_AMU_RUNNING(x)          ((AMU[(x)].CTRL0 & 0x1u) == 0x1u)
#define RBA_AMU_CALC_FINISHED(x)             ((AMU[(x)].CTRL0 & 0x4u) == 0x4u)


#define RBA_AMU_ERRSR(x, y)                  (y)                     = AMU[(x)].ERRSR;
#define RBA_AMU_REG_INTERMED_RESULT(x)       AMU[(x)].YFLOAT
#define RBA_AMU_REG_YDOUBLELOW32_GET(x, y)   (y)                     = AMU[(x)].YDOUBLELOW32;
#define RBA_AMU_REG_YDOUBLELOW32_SET(x, y)   AMU[(x)].YDOUBLELOW32   = (y);
#define RBA_AMU_REG_YDOUBLEHIGH32_GET(x, y)  (y)                     = AMU[(x)].YDOUBLEHIGH32;
#define RBA_AMU_REG_YDOUBLEHIGH32_SET(x, y)  AMU[(x)].YDOUBLEHIGH32  = (y);
#define RBA_AMU_ERROR_DETECTED(x)            ((AMU[(x)].CTRL0 & 0x80)== 0x80)

#ifdef RBA_AMU_UNIT_TEST
#define RBA_AMU_START_AMU_CALC(x)            AMU[(x)].CTRL0         |= (1uL << RBA_REG_AMU_CTRL0_EN_POS) | (1uL << RBA_REG_AMU_CTRL0_ENCN_POS); \
                                             rba_Amu_BeginCalcUnit0Simultainious( (x) );
#else
#define RBA_AMU_START_AMU_CALC(x)            AMU[(x)].CTRL0         |= (1uL << RBA_REG_AMU_CTRL0_EN_POS) | (1uL << RBA_REG_AMU_CTRL0_ENCN_POS);
#endif

#define RBA_AMU_CALC_AMU_STOP(x)             AMU[(x)].CTRL0          = (AMU[(x)].CTRL0 & ~(1uL << RBA_REG_AMU_CTRL0_EN_POS)) | (1uL << RBA_REG_AMU_CTRL0_ENCN_POS);
#define RBA_AMU_REG_P5_SET(x, y)             AMU[(x)].P5FLOAT        = (y);
#define RBA_AMU_REG_P8_GET(x)                AMU[(x)].P8SINT
#define RBA_AMU_REG_P8_SET(x, y)             AMU[(x)].P8SINT         = (y);
#define RBA_AMU_REG_P6_H_GET(x)              AMU[(x)].P6SINT
#define RBA_AMU_REG_P9LOW(x, y)              AMU[(x)].P9DOUBLELOW32  = (y);
#define RBA_AMU_REG_P9HIGH(x, y)             AMU[(x)].P9DOUBLEHIGH32 = (y);
#define RBA_AMU_REG_P10_GET(x)               AMU[(x)].P10SINT

#define RBA_AMU_ENABLE_LIMIT_AMU(x)          AMU[(x)].CTRL0         |=  (1uL << RBA_REG_AMU_CTRL0_SL_POS);
#define RBA_AMU_DISABLE_LIMIT_AMU(x)         AMU[(x)].CTRL0          &= ~(1uL << RBA_REG_AMU_CTRL0_SL_POS);

#define RBA_AMU_REG_RESULT(x)                AMU[(x)].ZFLOAT;




#define RBA_AMU_CALC_ERROR(x)                ((AMU[(x)].CTRL0 & 0x80u) == 0x80u)












#define RBA_AMU_STREAMING_OFF_AMU(x)     (void)0;
#define RBA_AMU_STREAM_P3(x)             (void)0;
#define RBA_AMU_STREAM_V(x)              (void)0;
#define RBA_AMU_STREAM_START(x)          (void)0;

#define RBA_AMU_STREAMING_OFF_AMU(x)     (void)0;
#define RBA_AMU_STREAM_STOP(x)           (void)0;



//1 Clock per Cycle
#define RBA_AMU_CALC_MAX_SPEED_CTRL_1ClC(x)  AMU[(x)].CTRL0   = (AMU[(x)].CTRL0 & ~(0x7000UL)) | \
                                                                ( 1UL << RBA_REG_AMU_CTRL0_MAXCN_POS);
//2 Clock per Cycle
#define RBA_AMU_CALC_MAX_SPEED_CTRL_2ClC(x)  AMU[(x)].CTRL0   = (AMU[(x)].CTRL0 & ~(0x7000UL)) | \
                                                                (( 1UL << RBA_REG_AMU_CTRL0_MAXCN_POS) | (1UL << RBA_REG_AMU_CTRL0_MAX_POS));
//3 Clock per Cycle
#define RBA_AMU_CALC_MAX_SPEED_CTRL_3ClC(x)  AMU[(x)].CTRL0   = (AMU[(x)].CTRL0 & ~(0x7000UL)) | \
                                                                (( 1UL << RBA_REG_AMU_CTRL0_MAXCN_POS) | (2UL << RBA_REG_AMU_CTRL0_MAX_POS));
//4 Clock per Cycle
#define RBA_AMU_CALC_MAX_SPEED_CTRL_4ClC(x)  AMU[(x)].CTRL0   = (AMU[(x)].CTRL0 & ~(0x7000UL)) | \
                                                                (( 1UL << RBA_REG_AMU_CTRL0_MAXCN_POS) | (3UL << RBA_REG_AMU_CTRL0_MAX_POS));
//5 Clock per Cycle
#define RBA_AMU_CALC_MAX_SPEED_CTRL_5ClC(x)  AMU[(x)].CTRL0   = (AMU[(x)].CTRL0 & ~(0x7000UL)) | \
                                                                (( 1UL << RBA_REG_AMU_CTRL0_MAXCN_POS) | (4UL << RBA_REG_AMU_CTRL0_MAX_POS));
// 6 Clock per Cycle
#define RBA_AMU_CALC_MAX_SPEED_CTRL_6ClC(x)  AMU[(x)].CTRL0   = (AMU[(x)].CTRL0 & ~(0x7000UL)) | \
                                                                (( 1UL << RBA_REG_AMU_CTRL0_MAXCN_POS) | (5UL << RBA_REG_AMU_CTRL0_MAX_POS));
//7 Clock per Cycle
#define RBA_AMU_CALC_MAX_SPEED_CTRL_7ClC(x)  AMU[(x)].CTRL0   = (AMU[(x)].CTRL0 & ~(0x7000UL)) | \
                                                                (( 1UL << RBA_REG_AMU_CTRL0_MAXCN_POS) | (6UL << RBA_REG_AMU_CTRL0_MAX_POS));
//8 Clock per Cycle
#define RBA_AMU_CALC_MAX_SPEED_CTRL_8ClC(x)  AMU[(x)].CTRL0   = (AMU[(x)].CTRL0 & ~(0x7000UL)) | \
                                                                (( 1UL << RBA_REG_AMU_CTRL0_MAXCN_POS) | (7UL << RBA_REG_AMU_CTRL0_MAX_POS));
//Full Speed
#define RBA_AMU_CALC_SPEED_FULL(x)           AMU[(x)].CTRL0          = (AMU[(x)].CTRL0 & ~(3UL << RBA_REG_AMU_CTRL0_SDOWN_POS)) | \
                                                                       ( 1UL << RBA_REG_AMU_CTRL0_SDOWNCN_POS);
//1/2 Speed
#define RBA_AMU_CALC_SPEED_HALF(x)           AMU[(x)].CTRL0          = (AMU[(x)].CTRL0 & ~(3UL << RBA_REG_AMU_CTRL0_SDOWN_POS)) | \
                                                                       ((1UL << RBA_REG_AMU_CTRL0_SDOWNCN_POS) | (1UL << RBA_REG_AMU_CTRL0_SDOWN_POS));
//1/4 Speed
#define RBA_AMU_CALC_SPEED_QUARTER(x)        AMU[(x)].CTRL0          = (AMU[(x)].CTRL0 & ~(3UL << RBA_REG_AMU_CTRL0_SDOWN_POS)) | \
                                                                       ((1UL << RBA_REG_AMU_CTRL0_SDOWNCN_POS) | (2UL << RBA_REG_AMU_CTRL0_SDOWN_POS));
//1/8 Speed
#define RBA_AMU_CALC_SPEED_ONE_8TH(x)        AMU[(x)].CTRL0          = (AMU[(x)].CTRL0 & ~(3UL << RBA_REG_AMU_CTRL0_SDOWN_POS)) | \
                                                                       ((1UL << RBA_REG_AMU_CTRL0_SDOWNCN_POS) | (3UL << RBA_REG_AMU_CTRL0_SDOWN_POS));




#endif //RBA_AMU_CFG_USED

#endif //RBA_AMU_IFX_PRV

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
