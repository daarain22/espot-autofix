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
#ifndef RBA_AMU_JDP_PRV
#define RBA_AMU_JDP_PRV

/*!
 * \rba_comp rba_Amu_Jdp_Prv
 *  @{
 */
#include "rba_Amu.h"


#include "rba_Amu_Prv.h"
#include "Mcu_Cfg_Machine.h"
//#include "rba_Amu_Queue.h"
#include "rba_BswSrv.h"

#if (RBA_AMU_CFG_USED == STD_ON)


#include RBA_REG_AMU_H                        // Amu register inclusion








#define RBA_AMU_EER_INAN (1u << RBA_REG_AMU2_SEIRCH1_IDVERR_POS)
#define RBA_AMU_EER_IIF (1u << 0)







//ADIRQ This flag is set to signal the ADMA has completed its data transfer.
#define RBA_AMU_DMA_TRANSFER_FINISHED(x, y)  (y)                     = (boolean) (AMU[(x)].SEIRCH & 0x10) == 0x10 ;


#if (RBA_AMU_PARALLEL_MODE == STD_ON)
#define RBA_AMU_REG_VPTR(x, y)               AMU[0].VPTRCH   = AMU[1].VPTRCH   = (y);
#define RBA_AMU_REG_VPTR_CLEAR(x)            AMU[0].VPTRCH   = AMU[1].VPTRCH   = NULL_PTR;
#define RBA_AMU_REG_VPTR_STREAMING(x, y)     AMU[0].VPTRCH   = AMU[1].VPTRCH   = (y);

#define RBA_AMU_REG_LPTR(x, y)               AMU[0].LPTRCH   = AMU[1].LPTRCH   = (start_cpf + (y));
#define RBA_AMU_REG_LPTR_CLEAR(x)            AMU[0].LPTRCH   = AMU[1].LPTRCH   = NULL_PTR;
#define RBA_AMU_REG_UPTR(x, y)               AMU[0].UPTRCH   = AMU[1].UPTRCH   = (y);

#define RBA_AMU_REG_P1PTR(x, y)              AMU[0].P1PTRCH   = AMU[1].P1PTRCH   = (start_cpf + (y));
#define RBA_AMU_REG_P1PTR_CLEAR(x)           AMU[0].P1PTRCH   = AMU[1].P1PTRCH   = NULL_PTR;
#define RBA_AMU_REG_P2PTR(x, y)              AMU[0].P2PTRCH   = AMU[1].P2PTRCH   = (start_cpf + (y));
#define RBA_AMU_REG_P2PTR_CLEAR(x)           AMU[0].P2PTRCH   = AMU[1].P2PTRCH   = NULL_PTR;
#define RBA_AMU_REG_P3PTR(x, y)              AMU[0].P3PTRCH   = AMU[1].P3PTRCH   = (y);
#define RBA_AMU_REG_P3PTR_STREAMING(x, y)    AMU[0].P3PTRCH   = AMU[1].P3PTRCH   = (y);
#define RBA_AMU_REG_P3PTR_CLEAR(x, y)        AMU[0].P3PTRCH   = AMU[1].P3PTRCH   = NULL_PTR;
#define RBA_AMU_REG_P4(x, y)                 AMU[0].P4CH      = AMU[1].P4CH      = (y);

#define RBA_AMU_REG_P6_L(x, y)               AMU[0].P6CH   =  (y);
#define RBA_AMU_REG_P6_H(x, y)               AMU[1].P6CH   =  (y);

#define RBA_AMU_REG_P7(x, y)                 AMU[0].P7CH   = AMU[1].P7CH        = (y) << RBA_REG_AMU2_P7CH0_UINT_POS;
#define RBA_AMU_REG_P10_SET(x, y)            AMU[0].NCH    = (y); AMU[1].NCH    = ((y) + (nrTrainingPoints_u16 >> 1));


#define RBA_AMU_START_STAGE_12_CALC(x)       RBA_AMU_START_STAGE_12_CALC_AMU(0)  RBA_AMU_START_STAGE_12_CALC_AMU(1)

#define RBA_AMU_START_CALC                   RBA_AMU_START_AMU_CALC(0)          RBA_AMU_START_AMU_CALC(1)
#define RBA_AMU_CALC_STOP                    RBA_AMU_CALC_AMU_STOP(0)           RBA_AMU_CALC_AMU_STOP(1)
#define RBA_AMU_CALC_RUNNING                 RBA_AMU_CALC_AMU_RUNNING(0)  ||    RBA_AMU_CALC_AMU_RUNNING(1)
#define RBA_AMU_WAITING                      ((RBA_AMU_CALC_AMU_RUNNING(0) == TRUE) || (RBA_AMU_CALC_AMU_RUNNING(1) == TRUE))

#define RBA_AMU_CALC_AMU_ERROR               RBA_AMU_CALC_ERROR(RBA_AMU_HW_UNIT0) || RBA_AMU_CALC_ERROR(RBA_AMU_HW_UNIT1)

#define RBA_AMU_ENABLE_LIMIT(x)              RBA_AMU_ENABLE_LIMIT_AMU(0)        RBA_AMU_ENABLE_LIMIT_AMU(1)
#define RBA_AMU_DISABLE_LIMIT(x)             RBA_AMU_DISABLE_LIMIT_AMU(0)       RBA_AMU_DISABLE_LIMIT_AMU(1)


#define RBA_AMU_RESET_AMU_STAGE(x)           RBA_AMU_RESET_AMU_STAGE_AMU(0)     RBA_AMU_RESET_AMU_STAGE_AMU(1)
/*STreamM the P3 vector into a 128-byte ARAM circular FIFO*/
#define RBA_AMU_STREAM_P3(x)                 RBA_AMU_STREAM_P3_AMU(0)           RBA_AMU_STREAM_P3_AMU(1)
/*STreamM the 32-bit V array into a 256-byte ARAM circular FIFO*/
#define RBA_AMU_STREAM_V(x)                  RBA_AMU_STREAM_V_AMU(0)            RBA_AMU_STREAM_V_AMU(1)
/*ADMA STreamM StaRT request*/
#define RBA_AMU_STREAM_START(x)              RBA_AMU_STREAM_START_AMU(0)        RBA_AMU_STREAM_START_AMU(1)


#define RBA_AMU_STREAM_STOP(x)               RBA_AMU_STREAM_STOP_AMU(0)         RBA_AMU_STREAM_STOP_AMU(1)




#define RBA_AMU_CALC_MAX_SPEED_FULL          RBA_AMU_CALC_MAX_SPEED_FULL_AMU(0) RBA_AMU_CALC_MAX_SPEED_FULL_AMU(1)
#define RBA_AMU_CALC_MAX_SPEED_1_8           RBA_AMU_CALC_MAX_SPEED_1_8_AMU(0)  RBA_AMU_CALC_MAX_SPEED_1_8_AMU(1)
#define RBA_AMU_CALC_MAX_SPEED_2_8           RBA_AMU_CALC_MAX_SPEED_2_8_AMU(0)  RBA_AMU_CALC_MAX_SPEED_2_8_AMU(1)
#define RBA_AMU_CALC_MAX_SPEED_3_8           RBA_AMU_CALC_MAX_SPEED_3_8_AMU(0)  RBA_AMU_CALC_MAX_SPEED_3_8_AMU(1)
#define RBA_AMU_CALC_MAX_SPEED_4_8           RBA_AMU_CALC_MAX_SPEED_4_8_AMU(0)  RBA_AMU_CALC_MAX_SPEED_4_8_AMU(1)
#define RBA_AMU_CALC_MAX_SPEED_5_8           RBA_AMU_CALC_MAX_SPEED_5_8_AMU(0)  RBA_AMU_CALC_MAX_SPEED_5_8_AMU(1)
#define RBA_AMU_CALC_MAX_SPEED_6_8           RBA_AMU_CALC_MAX_SPEED_6_8_AMU(0)  RBA_AMU_CALC_MAX_SPEED_6_8_AMU(1)
#define RBA_AMU_CALC_MAX_SPEED_7_8           RBA_AMU_CALC_MAX_SPEED_7_8_AMU(0)  RBA_AMU_CALC_MAX_SPEED_7_8_AMU(1)

#define RBA_AMU_CALC_START_SPEED_FULL        RBA_AMU_CALC_START_SPEED_FULL_AMU(0) RBA_AMU_CALC_START_SPEED_FULL_AMU(1)
#define RBA_AMU_CALC_START_SPEED_1_8         RBA_AMU_CALC_START_SPEED_1_8_AMU(0)  RBA_AMU_CALC_START_SPEED_1_8_AMU(1)
#define RBA_AMU_CALC_START_SPEED_2_8         RBA_AMU_CALC_START_SPEED_2_8_AMU(0)  RBA_AMU_CALC_START_SPEED_2_8_AMU(1)
#define RBA_AMU_CALC_START_SPEED_3_8         RBA_AMU_CALC_START_SPEED_3_8_AMU(0)  RBA_AMU_CALC_START_SPEED_3_8_AMU(1)
#define RBA_AMU_CALC_START_SPEED_4_8         RBA_AMU_CALC_START_SPEED_4_8_AMU(0)  RBA_AMU_CALC_START_SPEED_4_8_AMU(1)
#define RBA_AMU_CALC_START_SPEED_5_8         RBA_AMU_CALC_START_SPEED_5_8_AMU(0)  RBA_AMU_CALC_START_SPEED_5_8_AMU(1)
#define RBA_AMU_CALC_START_SPEED_6_8         RBA_AMU_CALC_START_SPEED_6_8_AMU(0)  RBA_AMU_CALC_START_SPEED_6_8_AMU(1)
#define RBA_AMU_CALC_START_SPEED_7_8         RBA_AMU_CALC_START_SPEED_7_8_AMU(0)  RBA_AMU_CALC_START_SPEED_7_8_AMU(1)



#else //RBA_AMU_PARALLEL_MODE OFF

#define RBA_AMU_REG_VPTR(x, y)               AMU[(x)].VPTRCH   = (y);
#define RBA_AMU_REG_VPTR_CLEAR(x)            AMU[(x)].VPTRCH   = NULL_PTR;
#define RBA_AMU_REG_VPTR_STREAMING(x, y)     AMU[(x)].VPTRCH   = (y);

#define RBA_AMU_REG_LPTR(x, y)               AMU[(x)].LPTRCH   = (start_cpf + (y));
#define RBA_AMU_REG_LPTR_CLEAR(x)            AMU[(x)].LPTRCH   = NULL_PTR;
#define RBA_AMU_REG_UPTR(x, y)               AMU[(x)].UPTRCH   = (y);

#define RBA_AMU_REG_P1PTR(x, y)              AMU[(x)].P1PTRCH   = (start_cpf + (y));
#define RBA_AMU_REG_P1PTR_CLEAR(x)           AMU[(x)].P1PTRCH   = NULL_PTR;
#define RBA_AMU_REG_P2PTR(x, y)              AMU[(x)].P2PTRCH   = (start_cpf + (y));
#define RBA_AMU_REG_P2PTR_CLEAR(x)           AMU[(x)].P2PTRCH   = NULL_PTR;
#define RBA_AMU_REG_P3PTR(x, y)              AMU[(x)].P3PTRCH   = (y);
#define RBA_AMU_REG_P3PTR_STREAMING(x, y)    AMU[(x)].P3PTRCH   = (y);
#define RBA_AMU_REG_P3PTR_CLEAR(x)           AMU[(x)].P3PTRCH   = NULL_PTR;
#define RBA_AMU_REG_P4(x, y)                 AMU[(x)].P4CH      = (y);

#define RBA_AMU_REG_P6(x, y)                 AMU[(x)].P6CH   = (y) << RBA_REG_AMU2_P6CH0_UINT_POS;
#define RBA_AMU_REG_P7(x, y)                 AMU[(x)].P7CH   = (y) << RBA_REG_AMU2_P7CH0_UINT_POS;
#define RBA_AMU_REG_P8(x, y)                 AMU[(x)].P8CH   = (y);
#define RBA_AMU_REG_P10_SET(x, y)            AMU[(x)].NCH            = (y);

#define RBA_AMU_START_CALC                   RBA_AMU_START_AMU_CALC(xAmu_ModelCalc_cpst->QueueEntry_st.xAmu_Model_cpst->idxHwUnit_en)
#define RBA_AMU_CALC_STOP                    RBA_AMU_CALC_AMU_STOP(xAmu_ModelCalc_cpst->QueueEntry_st.xAmu_Model_cpst->idxHwUnit_en)
#define RBA_AMU_CALC_RUNNING                 RBA_AMU_CALC_AMU_RUNNING(xAmu_ModelCalc_cpst->QueueEntry_st.xAmu_Model_cpst->idxHwUnit_en)
#define RBA_AMU_WAITING                      (RBA_AMU_CALC_AMU_RUNNING(xAmu_ModelCalc_cpst->QueueEntry_st.xAmu_Model_cpst->idxHwUnit_en) == TRUE)

#define RBA_AMU_CALC_AMU_ERROR               RBA_AMU_CALC_ERROR(xAmu_ModelCalc_cpst->QueueEntry_st.xAmu_Model_cpst->idxHwUnit_en)



/*STreamM the P3 vector into a 128-byte ARAM circular FIFO*/
#define RBA_AMU_STREAM_P3(x)                 RBA_AMU_STREAM_P3_AMU(x)
/*STreamM the 32-bit V array into a 256-byte ARAM circular FIFO*/
#define RBA_AMU_STREAM_V(x)                  RBA_AMU_STREAM_V_AMU(x)
/*ADMA STreamM StaRT request*/
#define RBA_AMU_STREAM_START(x)              RBA_AMU_STREAM_START_AMU(x)
/*Clear Stage X  eXecution State */
#define RBA_AMU_RESET_AMU_STAGE(x)           RBA_AMU_RESET_AMU_STAGE_AMU(x)

#define RBA_AMU_STREAM_STOP(x)               RBA_AMU_STREAM_STOP_AMU(x)

#define RBA_AMU_CALC_MAX_SPEED_FULL          RBA_AMU_CALC_MAX_SPEED_FULL_AMU( xAmu_Model_pst->idxHwUnit_en )
#define RBA_AMU_CALC_MAX_SPEED_1_8           RBA_AMU_CALC_MAX_SPEED_1_8_AMU( xAmu_Model_pst->idxHwUnit_en )
#define RBA_AMU_CALC_MAX_SPEED_2_8           RBA_AMU_CALC_MAX_SPEED_2_8_AMU( xAmu_Model_pst->idxHwUnit_en )
#define RBA_AMU_CALC_MAX_SPEED_3_8           RBA_AMU_CALC_MAX_SPEED_3_8_AMU( xAmu_Model_pst->idxHwUnit_en )
#define RBA_AMU_CALC_MAX_SPEED_4_8           RBA_AMU_CALC_MAX_SPEED_4_8_AMU( xAmu_Model_pst->idxHwUnit_en )
#define RBA_AMU_CALC_MAX_SPEED_5_8           RBA_AMU_CALC_MAX_SPEED_5_8_AMU( xAmu_Model_pst->idxHwUnit_en )
#define RBA_AMU_CALC_MAX_SPEED_6_8           RBA_AMU_CALC_MAX_SPEED_6_8_AMU( xAmu_Model_pst->idxHwUnit_en )
#define RBA_AMU_CALC_MAX_SPEED_7_8           RBA_AMU_CALC_MAX_SPEED_7_8_AMU( xAmu_Model_pst->idxHwUnit_en )



#define RBA_AMU_CALC_START_SPEED_FULL        RBA_AMU_CALC_START_SPEED_FULL_AMU( xAmu_Model_pst->idxHwUnit_en )
#define RBA_AMU_CALC_START_SPEED_1_8         RBA_AMU_CALC_START_SPEED_1_8_AMU( xAmu_Model_pst->idxHwUnit_en )
#define RBA_AMU_CALC_START_SPEED_2_8         RBA_AMU_CALC_START_SPEED_2_8_AMU( xAmu_Model_pst->idxHwUnit_en )
#define RBA_AMU_CALC_START_SPEED_3_8         RBA_AMU_CALC_START_SPEED_3_8_AMU( xAmu_Model_pst->idxHwUnit_en )
#define RBA_AMU_CALC_START_SPEED_4_8         RBA_AMU_CALC_START_SPEED_4_8_AMU( xAmu_Model_pst->idxHwUnit_en )
#define RBA_AMU_CALC_START_SPEED_5_8         RBA_AMU_CALC_START_SPEED_5_8_AMU( xAmu_Model_pst->idxHwUnit_en )
#define RBA_AMU_CALC_START_SPEED_6_8         RBA_AMU_CALC_START_SPEED_6_8_AMU( xAmu_Model_pst->idxHwUnit_en )
#define RBA_AMU_CALC_START_SPEED_7_8         RBA_AMU_CALC_START_SPEED_7_8_AMU( xAmu_Model_pst->idxHwUnit_en )



#define RBA_AMU_START_STAGE_12_CALC(x)       RBA_AMU_START_STAGE_12_CALC_AMU(x)

#define RBA_AMU_ENABLE_LIMIT(x)              RBA_AMU_ENABLE_LIMIT_AMU(x)
#define RBA_AMU_DISABLE_LIMIT(x)             RBA_AMU_DISABLE_LIMIT_AMU(x)

#endif //RBA_AMU_PARALLEL_MODE OFF
#define RBA_AMU_REG_CTRL1                      AMU[0].CCR1CH          =  (AMU[0].CCR1CH & ~(1uL << RBA_REG_AMU2_CCR1CH0_SETZ_POS)) | ((1uL << RBA_REG_AMU2_CCR1CH0_SETZ_POS));\
                                               AMU[1].CCR1CH          =  (AMU[1].CCR1CH & ~(1uL << RBA_REG_AMU2_CCR1CH1_SETZ_POS)) | ((1uL << RBA_REG_AMU2_CCR1CH1_SETZ_POS));

#define RBA_AMU_CALC_AMU_RUNNING(x)          ((AMU[(x)].SEINCCH & 0x80000000u) == 0x80000000u)
#define RBA_AMU_CALC_FINISHED(x)             ((AMU[(x)].SEIRCH & 0x1)  == 0x1)


#define RBA_AMU_ERRSR(x, y)                  (y)                     = AMU[(x)].SEINCCH;
#define RBA_AMU_REG_INTERMED_RESULT(x)       AMU[(x)].Y32CH
#define RBA_AMU_REG_YDOUBLELOW32_GET(x, y)   (y)                       = AMU[(x)].Y64LCH;
#define RBA_AMU_REG_YDOUBLELOW32_SET(x, y)   AMU[(x)].Y64LCH           = (y);
#define RBA_AMU_REG_YDOUBLEHIGH32_GET(x, y)  (y)                       = AMU[(x)].Y64MCH;
#define RBA_AMU_REG_YDOUBLEHIGH32_SET(x, y)  AMU[(x)].Y64MCH           = (y);
//alu ERror Interrupt Request
//alu OVerflow Interrupt Request
#define RBA_AMU_ERROR_DETECTED(x)           ((AMU[(x)].SEIRCH & 0xC) > 0)

#ifdef RBA_AMU_UNIT_TEST
#define RBA_AMU_START_AMU_CALC(x)            AMU[(x)].CCR2CH         |= (1u << RBA_REG_AMU2_CCR2CH0_S1SRT_POS) | (1u << RBA_REG_AMU2_CCR2CH0_S23SRT_POS); \
                                             rba_Amu_BeginCalcUnit0Simultainious( (x) );
#else
#define RBA_AMU_START_AMU_CALC(x)            AMU[(x)].CCR2CH         |= (1uL << RBA_REG_AMU2_CCR2CH0_S1SRT_POS) | (1uL << RBA_REG_AMU2_CCR2CH0_S23SRT_POS);
#endif

#define RBA_AMU_START_STAGE_12_CALC_AMU(x)   AMU[(x)].CCR2CH         |= (1uL << RBA_REG_AMU2_CCR2CH0_S23SRT_POS);
#define RBA_AMU_CALC_AMU_STOP(x)            (AMU[(x)].CCR2CH         |= (1uL << RBA_REG_AMU2_CCR2CH0_S23STP_POS));

#define RBA_AMU_REG_P5_SET(x, y)             AMU[(x)].P5CH           = (y);
#define RBA_AMU_REG_P8_GET(x)                AMU[(x)].P8CH
#define RBA_AMU_REG_P8_SET(x, y)             AMU[(x)].P8CH           = ((AMU[(x)].P8CH & ~(0xFFFFuL)) | (y));
#define RBA_AMU_REG_P6_H_GET(x)              AMU[(x)].P6CH
#define RBA_AMU_REG_P9LOW(x,y)               AMU[(x)].P9LCH          = (y);
#define RBA_AMU_REG_P9HIGH(x, y)             AMU[(x)].P9MCH          = (y);

#define RBA_AMU_REG_P10_GET(x)               AMU[(x)].NCH

#define RBA_AMU_ENABLE_LIMIT_AMU(x)           AMU[(x)].CCR2CH         |=  (1uL << RBA_REG_AMU2_CCR2CH0_ENCRS_POS)  | (1uL << RBA_REG_AMU2_CCR2CH1_SNCRS_POS);
#define RBA_AMU_DISABLE_LIMIT_AMU(x)          AMU[(x)].CCR2CH         &= ~((1uL << RBA_REG_AMU2_CCR2CH0_ENCRS_POS) | (1uL << RBA_REG_AMU2_CCR2CH1_SNCRS_POS));
#define RBA_AMU_REG_RESULT(x)                AMU[(x)].RES32CH;




//DNIRQ This flag is set to signal the ALU has successfully completed an error-free calculation
#define RBA_AMU_CALC_ERROR(x)                ( ((AMU[(x)].SEINCCH & 0x8u) == 0x8u) || ((AMU[(x)].SEINCCH & 0x4u) == 0x4u) )












/*Clear Stage X  eXecution State */
#define RBA_AMU_RESET_AMU_STAGE_AMU(x)       AMU[(x)].CCR2CH          |= (1uL << RBA_REG_AMU2_CCR2CH1_CSXXS_POS); \
                                             AMU[(x)].CCR2CH           = (AMU[(x)].CCR2CH & ~(1uL << RBA_REG_AMU2_CCR2CH0_S23STP_POS));
/*STreamM the P3 vector into a 128-byte ARAM circular FIFO*/
#define RBA_AMU_STREAM_P3_AMU(x)             AMU[(x)].DCCRCH          |= (1uL << RBA_REG_AMU2_DCCRCH0_STMP3_POS);
/*STreamM the 32-bit V array into a 256-byte ARAM circular FIFO*/
#define RBA_AMU_STREAM_V_AMU(x)              AMU[(x)].DCCRCH          |= (1uL << RBA_REG_AMU2_DCCRCH0_STMV32_POS);
/*ADMA STreamM StaRT request*/
#define RBA_AMU_STREAM_START_AMU(x)          AMU[(x)].DCCRCH          |= (1uL << RBA_REG_AMU2_DCCRCH0_SRT_POS);

#define RBA_AMU_STREAMING_OFF_AMU(x)         AMU[(x)].DCCRCH          = (AMU[(x)].DCCRCH & ~( (1uL << RBA_REG_AMU2_DCCRCH0_STMP3_POS)  | \
                                                                                            (1uL << RBA_REG_AMU2_DCCRCH0_STMV32_POS)));


#define RBA_AMU_STREAM_STOP_AMU(x)            AMU[(x)].DCCRCH         |= (1uL << RBA_REG_AMU2_DCCRCH0_CADS_POS);

#define RBA_AMU_CALC_MAX_SPEED_FULL_AMU(x)    AMU[(x)].CCR1CH         = (AMU[(x)].CCR1CH & ~(7uL << RBA_REG_AMU2_DCCRCH0_MAXSP_POS));

#define RBA_AMU_CALC_MAX_SPEED_1_8_AMU(x)     AMU[(x)].CCR1CH         = (AMU[(x)].CCR1CH & ~(7uL << RBA_REG_AMU2_DCCRCH0_MAXSP_POS)) | \
                                                                         ( 1uL << RBA_REG_AMU2_DCCRCH0_MAXSP_POS);
#define RBA_AMU_CALC_MAX_SPEED_2_8_AMU(x)     AMU[(x)].CCR1CH         = (AMU[(x)].CCR1CH & ~(7uL << RBA_REG_AMU2_DCCRCH0_MAXSP_POS)) | \
                                                                         ( 2uL << RBA_REG_AMU2_DCCRCH0_MAXSP_POS);
#define RBA_AMU_CALC_MAX_SPEED_3_8_AMU(x)     AMU[(x)].CCR1CH         = (AMU[(x)].CCR1CH & ~(7uL << RBA_REG_AMU2_DCCRCH0_MAXSP_POS)) | \
                                                                         ( 3uL << RBA_REG_AMU2_DCCRCH0_MAXSP_POS);
#define RBA_AMU_CALC_MAX_SPEED_4_8_AMU(x)     AMU[(x)].CCR1CH         = (AMU[(x)].CCR1CH & ~(7uL << RBA_REG_AMU2_DCCRCH0_MAXSP_POS)) | \
                                                                         ( 4uL << RBA_REG_AMU2_DCCRCH0_MAXSP_POS);
#define RBA_AMU_CALC_MAX_SPEED_5_8_AMU(x)     AMU[(x)].CCR1CH         = (AMU[(x)].CCR1CH & ~(7uL << RBA_REG_AMU2_DCCRCH0_MAXSP_POS)) | \
                                                                         ( 5uL << RBA_REG_AMU2_DCCRCH0_MAXSP_POS);
#define RBA_AMU_CALC_MAX_SPEED_6_8_AMU(x)     AMU[(x)].CCR1CH         = (AMU[(x)].CCR1CH & ~(7uL << RBA_REG_AMU2_DCCRCH0_MAXSP_POS)) | \
                                                                         ( 6uL << RBA_REG_AMU2_DCCRCH0_MAXSP_POS);
#define RBA_AMU_CALC_MAX_SPEED_7_8_AMU(x)     AMU[(x)].CCR1CH         = (AMU[(x)].CCR1CH & ~(7uL << RBA_REG_AMU2_DCCRCH0_MAXSP_POS)) | \
                                                                         ( 7uL << RBA_REG_AMU2_DCCRCH0_MAXSP_POS);


#define RBA_AMU_CALC_START_SPEED_FULL_AMU(x)    AMU[(x)].CCR1CH        = (AMU[(x)].CCR1CH & ~(7uL << RBA_REG_AMU2_DCCRCH0_SRTSP_POS));

#define RBA_AMU_CALC_START_SPEED_1_8_AMU(x)     AMU[(x)].CCR1CH        = (AMU[(x)].CCR1CH & ~(7uL << RBA_REG_AMU2_DCCRCH0_SRTSP_POS)) | \
                                                                         ( 1uL << RBA_REG_AMU2_DCCRCH0_SRTSP_POS);
#define RBA_AMU_CALC_START_SPEED_2_8_AMU(x)     AMU[(x)].CCR1CH        = (AMU[(x)].CCR1CH & ~(7uL << RBA_REG_AMU2_DCCRCH0_SRTSP_POS)) | \
                                                                         ( 2uL << RBA_REG_AMU2_DCCRCH0_SRTSP_POS);
#define RBA_AMU_CALC_START_SPEED_3_8_AMU(x)     AMU[(x)].CCR1CH        = (AMU[(x)].CCR1CH & ~(7uL << RBA_REG_AMU2_DCCRCH0_SRTSP_POS)) | \
                                                                         ( 3uL << RBA_REG_AMU2_DCCRCH0_SRTSP_POS);
#define RBA_AMU_CALC_START_SPEED_4_8_AMU(x)     AMU[(x)].CCR1CH        = (AMU[(x)].CCR1CH & ~(7uL << RBA_REG_AMU2_DCCRCH0_SRTSP_POS)) | \
                                                                         ( 4uL << RBA_REG_AMU2_DCCRCH0_SRTSP_POS);
#define RBA_AMU_CALC_START_SPEED_5_8_AMU(x)     AMU[(x)].CCR1CH        = (AMU[(x)].CCR1CH & ~(7uL << RBA_REG_AMU2_DCCRCH0_SRTSP_POS)) | \
                                                                         ( 5uL << RBA_REG_AMU2_DCCRCH0_SRTSP_POS);
#define RBA_AMU_CALC_START_SPEED_6_8_AMU(x)     AMU[(x)].CCR1CH        = (AMU[(x)].CCR1CH & ~(7uL << RBA_REG_AMU2_DCCRCH0_SRTSP_POS)) | \
                                                                         ( 6uL << RBA_REG_AMU2_DCCRCH0_SRTSP_POS);
#define RBA_AMU_CALC_START_SPEED_7_8_AMU(x)     AMU[(x)].CCR1CH        = (AMU[(x)].CCR1CH & ~(7uL << RBA_REG_AMU2_DCCRCH0_SRTSP_POS)) | \
                                                                         ( 7uL << RBA_REG_AMU2_DCCRCH0_SRTSP_POS);



#endif //RBA_AMU_CFG_USED

#endif //RBA_AMU_JDP_PRV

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
