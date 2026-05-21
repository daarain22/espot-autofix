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
 * \rba_comp rba_Amu_Dma
 *  @{
 */
#include "rba_Amu.h"


#include "rba_Amu_Dma.h"
#include "rba_Amu_Prv.h"
#include "Mcu_Cfg_Machine.h"

#include "rba_Reg.h"

#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
#include "rba_Amu_Ifx_Prv.h"
#else
#include "rba_Amu_Jdp_Prv.h"
#endif

#if (RBA_AMU_CFG_USED == STD_ON)

#include RBA_REG_AMU_H
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
#include RBA_REG_ADMA_H
#endif

#define RBA_AMU_START_RAM2_CLEARED_32
#include "rba_Amu_MemMap.h"
rba_Amu_Prv_Dma_xAdmaHwUnit_tst rba_Amu_Prv_Dma_xAdmaHwUnit_st;
static uint32 rba_Amu_Dma_idxModelCalc_u32;
#define RBA_AMU_STOP_RAM2_CLEARED_32
#include "rba_Amu_MemMap.h"


#define RBA_AMU_START_SEC_VAR_INIT_32
#include "rba_Amu_MemMap.h"
#ifdef RBA_AMU_UNIT_TEST
static float32 rba_Amu_Ram_af32[RBA_AMU_CFG_MEMORY_REQUEST];
static float32* rba_Amu_Ram_Current_pf32 = &rba_Amu_Ram_af32[0];
#else
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
   /* MR12 RULE 11.3 VIOLATION:  cast cannot be avoided here, content will be interpreted as float32 according
    * Amu ModelData DataFormat */
static float32* rba_Amu_Ram_Current_pf32 = (float32*) __AMU_SYSRAM_START;
#else


#if  (MCU_RB_MACHINE_DEV == MCU_RB_ST_UC1_DEV3PLUS_ALL)

#define RBA_AMU_RAM_START             0xF40C0000u

#define RBA_AMU_RAM_UT_AMU0_START     (uint32*) 0xF40C7F00u
#define RBA_AMU_RAM_UT_AMU1_START     (uint32*) 0xF40C7F80u

#define RBA_AMU_RAM_V_AMU0_START      (uint32*) 0xF40C7C00u
#define RBA_AMU_RAM_V_AMU1_START      (uint32*) 0xF40C7D00u

#define RBA_AMU_RAM_P3_AMU0_START     (uint32*) 0xF40C7E00u
#define RBA_AMU_RAM_P3_AMU1_START     (uint32*) 0xF40C7E80u

#else

#define RBA_AMU_RAM_START             0xfc0c0000u

#define RBA_AMU_RAM_UT_AMU0_START     (uint32*) 0xFC0C7F00u
#define RBA_AMU_RAM_UT_AMU1_START     (uint32*) 0xFC0C7F80u

#define RBA_AMU_RAM_V_AMU0_START      (uint32*) 0xFC0C7C00u
#define RBA_AMU_RAM_V_AMU1_START      (uint32*) 0xFC0C7D00u

#define RBA_AMU_RAM_P3_AMU0_START     (uint32*) 0xFC0C7E00u
#define RBA_AMU_RAM_P3_AMU1_START     (uint32*) 0xFC0C7E80u

#endif

/* MR12 RULE 11.4,11.6 VIOLATION:  cast cannot be avoided here */
static float32* rba_Amu_Ram_Current_pf32 = (float32*)RBA_AMU_RAM_START;
#endif
#endif

#define RBA_AMU_STOP_SEC_VAR_INIT_32
#include "rba_Amu_MemMap.h"



void rba_Amu_PrvDmaInit(void)
{
#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1) && !defined RBA_AMU_UNIT_TEST
    /*ADMA Ram (31kB) from 0xFC0C0000 - 0xFC0C7FFF*/
    /* MR12 RULE 11.3 VIOLATION:  cast cannot be avoided here */
    rba_BswSrv_MemSet32((uint32*)rba_Amu_Ram_Current_pf32, 0,  0x7FFFu );
#endif

#if (RBA_AMU_CFG_DEV_CALC_TIME_MEASUREMENT == STD_ON)
        rba_Amu_Prv_Dma_xAdmaHwUnit_st.ti_ISR_DmaTransferMax_u32 = 0;
        rba_Amu_Prv_Dma_xAdmaHwUnit_st.ti_ISR_DmaTransferMin_u32 = 0xFFFFFFFFu;
#endif
}

void rba_Amu_PrvDmaClearAmuRam(void)
{
    rba_Amu_Dma_idxModelCalc_u32 = 0;
#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1) && !defined RBA_AMU_UNIT_TEST
    /* MR12 RULE 11.4,11.6 VIOLATION:  cast cannot be avoided here */
    rba_Amu_Ram_Current_pf32 = (float32*) RBA_AMU_RAM_START;
    /*ADMA Ram (31kB) from 0xFC0C0000 - 0xFC0C7FFF*/
    /* MR12 RULE 11.4,11.6 VIOLATION:  cast cannot be avoided here */
    rba_BswSrv_MemSet32((uint32*)RBA_AMU_RAM_START, 0,  0x7FFFu );
#else
#ifdef RBA_AMU_UNIT_TEST
    rba_Amu_Ram_Current_pf32 = &rba_Amu_Ram_af32[0];
#else
    /* MR12 RULE 11.3 VIOLATION:  cast cannot be avoided here, content will be interpreted as float32 according
     * Amu ModelData DataFormat */
    rba_Amu_Ram_Current_pf32 = (float32*) __AMU_SYSRAM_START;
#endif
    /* MR12 RULE 11.3 VIOLATION:  cast cannot be avoided here, content will be interpreted as float32 according
     * Amu ModelData DataFormat */
    rba_BswSrv_MemSet32((uint32*)rba_Amu_Ram_Current_pf32, 0u, (uint32) RBA_AMU_CFG_MEMORY_REQUEST << 2uL );
#endif
}


#if (RBA_AMU_CFG_INTERRUPT_MODE == STD_ON)

/* MR12 RULE 8.13 VIOLATION: not critical, this pointer is temporarily stored, the object addressed by the stored pointer
   is modified */
void rba_Amu_PrvDmaCopyP3Modified(const rba_Amu_Prv_Model_tst *xModel_pst, rba_Amu_Prv_ModelCalc_tst  *xModelCalc_pst )
{
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
    const float32  *dataAmuModelSrc_pf32;
    uint16         sizeSize_u16;
    const float32  *dataAmuModelDest_pf32;

    dataAmuModelDest_pf32 = xModel_pst->CoeffizientSize_ast[RBA_AMU_PARAMETER_EXPONENT_SCALING_E].dataAmuModel_pf32;

    sizeSize_u16 = xModel_pst->CoeffizientSize_ast[RBA_AMU_PARAMETER_EXPONENT_SCALING_GRADIENTS_E].sizeSize_u16 ;

    dataAmuModelSrc_pf32 = xModel_pst->CoeffizientSize_ast[RBA_AMU_PARAMETER_EXPONENT_SCALING_GRADIENTS_E].dataAmuModelFlash_pf32;
    dataAmuModelSrc_pf32 += xModelCalc_pst->gradIndexGradData_u8 * sizeSize_u16;

    rba_Amu_Prv_Dma_xAdmaHwUnit_st.currentModel_pst = xModel_pst;
    rba_Amu_Prv_Dma_xAdmaHwUnit_st.currentModelCalc_pst = xModelCalc_pst;

#ifdef RBA_AMU_UNIT_TEST
   FLT_AMU_Dma_CopyTransfer((uint32*)(void*)dataAmuModelDest_pf32, (const uint32*)(const void*)dataAmuModelSrc_pf32,  sizeSize_u16 << 2);
#else

#if (RBA_AMU_CFG_DEV_CALC_TIME_MEASUREMENT == STD_ON)
  rba_Amu_Prv_Dma_xAdmaHwUnit_st.ti_ISR_StartDmaTransfer_u32 = Mcu_Rb_GetSysTicks();
#endif

    ADMA.SADR = dataAmuModelSrc_pf32;

    ADMA.DADR = dataAmuModelDest_pf32;
    ADMA.CNT = sizeSize_u16 << 2u;

    //start transfer
    ADMA.CTRL = 0x3;
#endif
#else
    (void)xModel_pst;
    (void)xModelCalc_pst;
#endif

}

/* MR12 RULE 8.13 VIOLATION: not critical, this pointer is temporarily stored, the object addressed by the stored pointer is
   modified */
void rba_Amu_PrvDmaCopyP3(const rba_Amu_Prv_Model_tst* xModel_pst, rba_Amu_Prv_ModelCalc_tst  *xModelCalc_pst )
{
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
    const float32*  dataAmuModelDest_pf32;
    const float32*  dataAmuModelSrc_pf32;
    uint16          sizeSize_u16;

    dataAmuModelDest_pf32 = xModel_pst->CoeffizientSize_ast[RBA_AMU_PARAMETER_EXPONENT_SCALING_E].dataAmuModel_pf32;
    dataAmuModelSrc_pf32 = xModel_pst->CoeffizientSize_ast[RBA_AMU_PARAMETER_EXPONENT_SCALING_E].dataAmuModelFlash_pf32;
    sizeSize_u16 = xModel_pst->CoeffizientSize_ast[RBA_AMU_PARAMETER_EXPONENT_SCALING_GRADIENTS_E].sizeSize_u16 << 2u;

    rba_Amu_Prv_Dma_xAdmaHwUnit_st.currentModel_pst = xModel_pst;
    rba_Amu_Prv_Dma_xAdmaHwUnit_st.currentModelCalc_pst = xModelCalc_pst;

#ifdef RBA_AMU_UNIT_TEST
    FLT_AMU_Dma_CopyTransfer((uint32*)(void*)dataAmuModelDest_pf32, (const uint32*)(const void*)dataAmuModelSrc_pf32,  sizeSize_u16);
#else

#if (RBA_AMU_CFG_DEV_CALC_TIME_MEASUREMENT == STD_ON)
  rba_Amu_Prv_Dma_xAdmaHwUnit_st.ti_ISR_StartDmaTransfer_u32 = Mcu_Rb_GetSysTicks();
#endif

    ADMA.SADR = dataAmuModelSrc_pf32;

    ADMA.DADR = dataAmuModelDest_pf32;
    ADMA.CNT = sizeSize_u16;

    //start transfer
    ADMA.CTRL = 0x3;
#endif
#else
    (void)xModel_pst;
    (void)xModelCalc_pst;
#endif
}

#endif


/*!
 ***********************************************************************************************************************
 * \rba_internal
 * \brief increments the ModelCalc calculation index.
 *
 *
 * \param xModel_pst  AMU model instance.
 * \return none
 ***********************************************************************************************************************
 */
void rba_Amu_PrvDmaSyncModelCalc(const rba_Amu_Prv_Model_tst* const xModel_pst)
{
    rba_Amu_Dma_idxModelCalc_u32 += xModel_pst->rba_Amu_Cfg_ModelRef_cpst->Cnt_u8;
}


/**
***********************************************************************************************************************
  * \rba_internal
  * Copy ASC model data using AMU-DMA
  *
  * This function reserves Ram space for the input vector in AMU Ram. This function decides, if the different kind of
  * AMU Data shall be copied to AMU Ram.
  * PARAMETER_STATIC_LENGTH will always be copied to AMU Ram using the Core.
  * PARAMETER_COEFFIZIENT_MATRIX  and PARAMETER_EXPONENT_SCALING will be copied to AMU Ram if configured using AMU DMA
  *
  *
  * \param   xModel_pst      AMU model instance
  * \param   xSrc_pcf32      source address
  * \param   waitmode_u8     wait for end of transfer (1:wait  0:do not wait)
  * \param   ModelModelParameterSizeType_en     kind of data to be transfered
  * \return none
***********************************************************************************************************************
  */
void rba_Amu_PrvDmaCopyParameter(rba_Amu_Prv_Model_tst *xModel_pst,
                                 const float32* xSrc_pcf32,
                                 uint8 waitmode_u8,
                                 Amu_ModelModelParameterSizeType_ten ModelModelParameterSizeType_en)
{
     uint16  sizeOfAmuDataInRAM_u16;
     uint8   idxModelCalcs_u8;
 #if (RBA_AMU_CFG_DEV_CALC_TIME_MEASUREMENT == STD_ON)
     uint32        tiDifference_u32;
     uint32        tiStartEndDmaTransfer_u32;
 #endif
    switch( ModelModelParameterSizeType_en )
    {

        case RBA_AMU_PARAMETER_STATIC_LENGTH_E:
        {
            /* align copy ptr to 8-byte alignment */
            /* MR12 RULE 11.4,11.6 VIOLATION:  cast cannot be avoided here, content will be interpreted as float32 according
            * Amu ModelData DataFormat */
            rba_Amu_Ram_Current_pf32 = (float32*)((((uint32)rba_Amu_Ram_Current_pf32) + 7uL) & (~7uL));
            //to be added: address check for destination address

            /*reserve space in ARAM for one input vector for each model calculation */
            for (idxModelCalcs_u8 = 0; idxModelCalcs_u8 < xModel_pst->rba_Amu_Cfg_ModelRef_cpst->Cnt_u8; idxModelCalcs_u8++)
            {
                rba_Amu_Prv_xModelCalcs_ast[rba_Amu_Dma_idxModelCalc_u32++].startInputVector_pf32 = rba_Amu_Ram_Current_pf32;
                /* leave space for the input vector */
                rba_Amu_Ram_Current_pf32 += (uint16) xModel_pst->nrDimensions_u8;

                /* MR12 RULE 11.4,11.6 VIOLATION:  cast cannot be avoided here, content will be interpreted as float32 according
                * Amu ModelData DataFormat */
                rba_Amu_Ram_Current_pf32 = (float32*)((((uint32)rba_Amu_Ram_Current_pf32) + 7uL) & (~7uL));
            }

            sizeOfAmuDataInRAM_u16 = (uint16) ( xModel_pst->CoeffizientSize_ast[RBA_AMU_PARAMETER_STATIC_LENGTH_E].sizeSize_u16 << 2u );

            /* MR12 RULE 11.3 VIOLATION:  cast cannot be avoided here, content will be interpreted as float32 according
             * Amu ModelData DataFormat */
            rba_BswSrv_MemCopy32(
                    (uint32*)rba_Amu_Ram_Current_pf32,
                    (const uint32*)xSrc_pcf32,
                    sizeOfAmuDataInRAM_u16 );

            xModel_pst->CoeffizientSize_ast[ModelModelParameterSizeType_en].dataAmuModel_pf32 = rba_Amu_Ram_Current_pf32;

            /*set current ADMA memory pointer to next start */
            rba_Amu_Ram_Current_pf32  += sizeOfAmuDataInRAM_u16 >> 2u;
        }
        break;

        case RBA_AMU_PARAMETER_COEFFIZIENT_MATRIX_E:
        case RBA_AMU_PARAMETER_EXPONENT_SCALING_E:
        {

            if ( xModel_pst->stInAmuRam_b == TRUE )
            {

#if (RBA_AMU_CFG_DEV_CALC_TIME_MEASUREMENT == STD_ON)
                tiStartEndDmaTransfer_u32 = Mcu_Rb_GetSysTicks();
#endif

                rba_Amu_PrvDma_CopyParameters( xModel_pst, xSrc_pcf32, waitmode_u8, ModelModelParameterSizeType_en);

#if (RBA_AMU_CFG_DEV_CALC_TIME_MEASUREMENT == STD_ON)
                tiDifference_u32 = MCU_RB_TICKS_TO_US(Mcu_Rb_GetSysTicks() - tiStartEndDmaTransfer_u32);

                if( tiDifference_u32 > xModel_pst->tiDmaTransferTimeMax_u32 )
                {
                    xModel_pst->tiDmaTransferTimeMax_u32 = tiDifference_u32;
                }
                if( tiDifference_u32 < xModel_pst->tiDmaTransferTimeMin_u32 )
                {
                    xModel_pst->tiDmaTransferTimeMin_u32 = tiDifference_u32;
                }
#endif

            }
            else
            {
                xModel_pst->CoeffizientSize_ast[ModelModelParameterSizeType_en].dataAmuModel_pf32 = xSrc_pcf32;
            }


        }
        break;

        case RBA_AMU_PARAMETER_EXPONENT_SCALING_GRADIENTS_E:
        {

        }
        break;

        default:
        break;
    }
}


/**
***********************************************************************************************************************
   * \rba_internal
  * Copy ASC model data using AMU-DMA
  *
  * This function starts data copy with the AMU-DMA.
  *
  * CAUTION: Currently no data transfer end information is provided !!!
  *
  * Memory copy routine using the DMA of the AMU. Pointer parameters must be 8 Byte aligned.
  *
  * \param   xModel_pst      AMU model instance
  * \param   xSrc_pcf32      source address
  * \param   waitmode_u8     wait for end of transfer (1:wait  0:do not wait)
  * \param   ModelModelParameterSizeType_en     kind of data to be transfered
  * \return none
***********************************************************************************************************************
  */
void rba_Amu_PrvDma_CopyParameters(rba_Amu_Prv_Model_tst *xModel_pst,
                                   const float32* xSrc_pcf32,
                                   uint8 waitmode_u8,
                                   Amu_ModelModelParameterSizeType_ten ModelModelParameterSizeType_en )
{
#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
     uint8        idx_Amu_en;
     uint32       offset_u32;
#endif
      uint16       sizeOfAmuDataInRAM_u16;
    /*ADMA transfer byte count in a 16-bit unsigned integer format */

    /* solution => adapt the size so that the last word of the model is also transferred*/
    sizeOfAmuDataInRAM_u16 = (uint16) ( (xModel_pst->CoeffizientSize_ast[ModelModelParameterSizeType_en].sizeSize_u16 ) * sizeof(float) );
    xModel_pst->CoeffizientSize_ast[ModelModelParameterSizeType_en].dataAmuModel_pf32 = rba_Amu_Ram_Current_pf32;

    xModel_pst->CoeffizientSize_ast[ModelModelParameterSizeType_en].dataAmuModelFlash_pf32 = xSrc_pcf32;

#ifdef RBA_AMU_UNIT_TEST
    rba_BswSrv_MemCopy32((uint32*)(void*)rba_Amu_Ram_Current_pf32, (const uint32*)(const void*)xSrc_pcf32,  sizeOfAmuDataInRAM_u16 );
#endif


#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

    idx_Amu_en =  xModel_pst->idxHwUnit_en;

    /*calculate the offset within ADMA Ram*/
    /*MISRA RULE 11.3 VIOLATION: cast cannot be avoided here */
    offset_u32 = ((uint32) rba_Amu_Ram_Current_pf32 & (0x7FFFu));

    /*convert 1 byte offset to 8 byte offset*/
    offset_u32 >>= 3u;

    /*AMU DMA Destination Address Channel n Register*/
    AMU[idx_Amu_en].DDACH = offset_u32 << RBA_REG_AMU2_DDACH0_PTR_POS;

    /*AMU DMA Source Address Channel n Register*/
    /*MISRA RULE 11.3 VIOLATION: cast cannot be avoided here */
    AMU[idx_Amu_en].DSACH = (uint32)xSrc_pcf32;

    /*AMU DMA Transfer Count Channel n Register*/
    AMU[idx_Amu_en].DCNTCH = 0x0;

    AMU[idx_Amu_en].DCNTCH |= sizeOfAmuDataInRAM_u16;

    /*ADMA increments the AMU_DDACHn as each data transfer occurs including the last transfer. The final value points to the next 8-byte aligned ARAM address.*/
    AMU[idx_Amu_en].DCCRCH |= (2uL << RBA_REG_AMU2_DCCRCH0_DARU_POS);

    /*ADMA StaRT request. Unconditionally start the ADMA*/
    AMU[idx_Amu_en].DCCRCH |= (1uL << RBA_REG_AMU2_DCCRCH0_SRT_POS);
#ifndef RBA_AMU_UNIT_TEST
   //wait for end of transfer if wait mode is requested
    if (waitmode_u8 == 1)
    {
        /* MR12 RULE 14.2 VIOLATION: loop control variable is a register */
        while ( (AMU[idx_Amu_en].SEIRCH & 0x10u) != 0x10u )
        {
           /* Reduce bus/crossbar load for other CPUs.*/
           Mcu_Rb_WaitNop(8);
        }
    }
#endif
#if (RBA_AMU_CFG_DMA_RUNTIME == STD_OFF)
#ifdef RBA_AMU_UNIT_TEST
    /*set current ADMA memory pointer to next start */
    rba_Amu_Ram_Current_pf32  += sizeOfAmuDataInRAM_u16 >> 2ul;
#else
    /*set current ADMA memory pointer to next start */
    /*DDACH contains 8-byte aligned offset pointer into the ARAM, it was automatically updated during data transfer*/
    /* MISRA RULE 11.3 VIOLATION: cast cannot be avoided here */
    rba_Amu_Ram_Current_pf32  = (float32*)(RBA_AMU_RAM_START | (uint32)AMU[idx_Amu_en].DDACH);
#endif  //RBA_AMU_UNIT_TEST
#endif
    AMU[idx_Amu_en].SEIRCH |= (1uL << RBA_REG_AMU2_SEIRCH0_ADIRQ_POS);

#else // MCU_RB_IFX_UC1

    ADMA.SADR = xSrc_pcf32;

    ADMA.DADR = rba_Amu_Ram_Current_pf32;
    ADMA.CNT = sizeOfAmuDataInRAM_u16;

    //start transfer
    ADMA.CTRL = 0x3;
#ifndef RBA_AMU_UNIT_TEST
    /*wait for end of transfer if wait mode is requested*/
    if (waitmode_u8 == 1)
    {
        /* MR12 RULE 14.2 VIOLATION: loop control variable is a register */
        while (((ADMA.CTRL & 0x4u) == 0x4u) == FALSE)
        {
            // Reduce bus/crossbar load for other CPUs.
            Mcu_Rb_WaitNop(8);
        }
    }
#endif //RBA_AMU_UNIT_TEST

#if (RBA_AMU_CFG_DMA_RUNTIME == STD_OFF)
    /* increment pointer, to next available location */
    rba_Amu_Ram_Current_pf32 += sizeOfAmuDataInRAM_u16 >> 2u ;
#endif

#endif
}


/**
 ***************************************************************************************************
 * \rba_internal
 * Saves intermediate calculation register content of the stopped AMU, the calculation can be resumed later
 *
 * For JDP, if the Streaming Mode is active, the memory within streaming buffer is saved
 *
 * \param   xAMU_ModelCalc_cpst         stopped model calculation
 * \return none
 ***************************************************************************************************
 */
void rba_Amu_PrvSaveIntermediateResults(rba_Amu_Prv_ModelCalc_tst* const xAMU_ModelCalc_cpst )
{
    rba_Amu_Prv_CurrCalcData_tst      *xAmuCalcState_pst;
    uint8                               idxHwUnit_en;

    idxHwUnit_en = xAMU_ModelCalc_cpst->QueueEntry_st.xAmu_Model_cpst->idxHwUnit_en;

    /* get pointer to CalculationState data structure */
     xAmuCalcState_pst = &xAMU_ModelCalc_cpst->currentCalcData_st;

#if (RBA_AMU_PARALLEL_MODE == STD_ON)
     (void) idxHwUnit_en;
    xAmuCalcState_pst->intermediateLoopCnt_u32[RBA_AMU_HW_UNIT0] = RBA_AMU_REG_P8_GET ( RBA_AMU_HW_UNIT0  );

    RBA_AMU_REG_YDOUBLELOW32_GET ( RBA_AMU_HW_UNIT0,  xAmuCalcState_pst->intermResultYLow_u32[RBA_AMU_HW_UNIT0] )

    RBA_AMU_REG_YDOUBLEHIGH32_GET ( RBA_AMU_HW_UNIT0,  xAmuCalcState_pst->intermResultYHigh_u32[RBA_AMU_HW_UNIT0])

    xAmuCalcState_pst->intermediateLoopCnt_u32[RBA_AMU_HW_UNIT1] = RBA_AMU_REG_P8_GET ( RBA_AMU_HW_UNIT1  );

    RBA_AMU_REG_YDOUBLELOW32_GET ( RBA_AMU_HW_UNIT1,  xAmuCalcState_pst->intermResultYLow_u32[RBA_AMU_HW_UNIT1] )

    RBA_AMU_REG_YDOUBLEHIGH32_GET ( RBA_AMU_HW_UNIT1,  xAmuCalcState_pst->intermResultYHigh_u32[RBA_AMU_HW_UNIT1])

#else
    xAmuCalcState_pst->intermediateLoopCnt_u32[0] = RBA_AMU_REG_P8_GET ( idxHwUnit_en  );
    RBA_AMU_REG_YDOUBLELOW32_GET ( idxHwUnit_en,  xAmuCalcState_pst->intermResultYLow_u32[0])
    RBA_AMU_REG_YDOUBLEHIGH32_GET ( idxHwUnit_en,  xAmuCalcState_pst->intermResultYHigh_u32[0])
#endif

#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1) && !defined RBA_AMU_UNIT_TEST
#if (RBA_AMU_PARALLEL_MODE == STD_ON)
    /* MISRA RULE 11.3 VIOLATION: cast cannot be avoided here */
    rba_BswSrv_MemCopy32(
           &xAmuCalcState_pst->bufferUtAmu0_u32[0],
           RBA_AMU_RAM_UT_AMU0_START,
           xAMU_ModelCalc_cpst->QueueEntry_st.xAmu_Model_cpst->nrDimensions_u8 * sizeof(float32));

    /* MISRA RULE 11.3 VIOLATION: cast cannot be avoided here */
    rba_BswSrv_MemCopy32(
           &xAmuCalcState_pst->bufferUtAmu1_u32[0],
           RBA_AMU_RAM_UT_AMU1_START,
           xAMU_ModelCalc_cpst->QueueEntry_st.xAmu_Model_cpst->nrDimensions_u8 * sizeof(float32));



     /* if the streaming mode is active */
     if ( xAMU_ModelCalc_cpst->QueueEntry_st.xAmu_Model_cpst->stInAmuRam_b == FALSE )
     {

        /* MISRA RULE 11.3 VIOLATION: cast cannot be avoided here */
        rba_BswSrv_MemCopy32(
                   &xAmuCalcState_pst->bufferVAmu0_u32[0],
                   RBA_AMU_RAM_V_AMU0_START,
                   256);

        /* MISRA RULE 11.3 VIOLATION: cast cannot be avoided here */
        rba_BswSrv_MemCopy32(
                   &xAmuCalcState_pst->bufferP3Amu0_u32[0],
                   RBA_AMU_RAM_P3_AMU0_START,
                   128);

        /* MISRA RULE 11.3 VIOLATION: cast cannot be avoided here */
        rba_BswSrv_MemCopy32(
                       &xAmuCalcState_pst->bufferVAmu1_u32[0],
                       RBA_AMU_RAM_V_AMU1_START,
                       256);

        /* MISRA RULE 11.3 VIOLATION: cast cannot be avoided here */
        rba_BswSrv_MemCopy32(
                       &xAmuCalcState_pst->bufferP3Amu1_u32[0],
                       RBA_AMU_RAM_P3_AMU1_START,
                       128);


     }



#else
    if (idxHwUnit_en == RBA_AMU_HW_UNIT0)
    {
        /* MISRA RULE 11.3 VIOLATION: cast cannot be avoided here */
        rba_BswSrv_MemCopy32(
                  &xAmuCalcState_pst->bufferUtAmu0_u32[0],
                  RBA_AMU_RAM_UT_AMU0_START,
                  xAMU_ModelCalc_cpst->QueueEntry_st.xAmu_Model_cpst->nrDimensions_u8 * sizeof(float32));
    }
    else
{       /* MISRA RULE 11.3 VIOLATION: cast cannot be avoided here */
        rba_BswSrv_MemCopy32(
                  &xAmuCalcState_pst->bufferUtAmu1_u32[0],
                  RBA_AMU_RAM_UT_AMU1_START,
                  xAMU_ModelCalc_cpst->QueueEntry_st.xAmu_Model_cpst->nrDimensions_u8 * sizeof(float32));
    }


    /* if the streaming mode is active */
    if ( xAMU_ModelCalc_cpst->QueueEntry_st.xAmu_Model_cpst->stInAmuRam_b == FALSE )
    {
        if (idxHwUnit_en == RBA_AMU_HW_UNIT0)
        {
            /* MISRA RULE 11.3 VIOLATION: cast cannot be avoided here */
            rba_BswSrv_MemCopy32(
                          &xAmuCalcState_pst->bufferVAmu0_u32[0],
                          RBA_AMU_RAM_V_AMU0_START,
                          256u);

            /* MISRA RULE 11.3 VIOLATION: cast cannot be avoided here */
            rba_BswSrv_MemCopy32(
                          &xAmuCalcState_pst->bufferP3Amu0_u32[0],
                          RBA_AMU_RAM_P3_AMU0_START,
                          128u);
        }
        else
        {
            /* MISRA RULE 11.3 VIOLATION: cast cannot be avoided here */
            rba_BswSrv_MemCopy32(
                              &xAmuCalcState_pst->bufferVAmu1_u32[0],
                              RBA_AMU_RAM_V_AMU1_START,
                              256u);

            /* MISRA RULE 11.3 VIOLATION: cast cannot be avoided here */
            rba_BswSrv_MemCopy32(
                              &xAmuCalcState_pst->bufferP3Amu1_u32[0],
                              RBA_AMU_RAM_P3_AMU1_START,
                              128u);
        }

    }
#endif //(RBA_AMU_PARALLEL_MODE == STD_ON)
#endif //(MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
}


/**
 ***************************************************************************************************
 * \rba_internal
 * Restores intermediate calculation register content, the stopped calculation can be resumed
 *
 * For JDP, if the Streaming Mode is active, the memory within streaming buffer is restored
 *
 * \param   xAMU_ModelCalc_cpst         model to be resumed
 * \return none
 ***************************************************************************************************
 */
void rba_Amu_PrvRestoreIntermediateResults(rba_Amu_Prv_ModelCalc_tst* const xAMU_ModelCalc_cpst )
{
    rba_Amu_Prv_CurrCalcData_tst       *xAmuCalcState_pst;
    uint8                               idxHwUnit_en;

    idxHwUnit_en = xAMU_ModelCalc_cpst->QueueEntry_st.xAmu_Model_cpst->idxHwUnit_en;
    /* get pointer to CalculationState data structure */
    xAmuCalcState_pst = &xAMU_ModelCalc_cpst->currentCalcData_st;

#if (RBA_AMU_PARALLEL_MODE == STD_ON)
    (void) idxHwUnit_en;
    RBA_AMU_REG_P8_SET( RBA_AMU_HW_UNIT0, xAmuCalcState_pst->intermediateLoopCnt_u32[RBA_AMU_HW_UNIT0] )

    RBA_AMU_REG_P9LOW ( RBA_AMU_HW_UNIT0, xAmuCalcState_pst->intermResultYLow_u32[RBA_AMU_HW_UNIT0] )

    RBA_AMU_REG_P9HIGH( RBA_AMU_HW_UNIT0, xAmuCalcState_pst->intermResultYHigh_u32[RBA_AMU_HW_UNIT0] )


    RBA_AMU_REG_P8_SET( RBA_AMU_HW_UNIT1, xAmuCalcState_pst->intermediateLoopCnt_u32[RBA_AMU_HW_UNIT1] )

    RBA_AMU_REG_P9LOW ( RBA_AMU_HW_UNIT1, xAmuCalcState_pst->intermResultYLow_u32[RBA_AMU_HW_UNIT1] )

    RBA_AMU_REG_P9HIGH( RBA_AMU_HW_UNIT1, xAmuCalcState_pst->intermResultYHigh_u32[RBA_AMU_HW_UNIT1] )

#else
    RBA_AMU_REG_P8_SET( idxHwUnit_en, xAmuCalcState_pst->intermediateLoopCnt_u32[idxHwUnit_en] )
    RBA_AMU_REG_P9LOW ( idxHwUnit_en, xAmuCalcState_pst->intermResultYLow_u32[idxHwUnit_en] )
    RBA_AMU_REG_P9HIGH( idxHwUnit_en, xAmuCalcState_pst->intermResultYHigh_u32[idxHwUnit_en] )
#endif

#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1) && !defined RBA_AMU_UNIT_TEST
#if (RBA_AMU_PARALLEL_MODE == STD_ON)

      /* MISRA RULE 11.3 VIOLATION: cast cannot be avoided here */
      rba_BswSrv_MemCopy32(
                   RBA_AMU_RAM_UT_AMU0_START,
                   &xAmuCalcState_pst->bufferUtAmu0_u32[0],
                   xAMU_ModelCalc_cpst->QueueEntry_st.xAmu_Model_cpst->nrDimensions_u8 * sizeof(float32)
                  );

     /* MISRA RULE 11.3 VIOLATION: cast cannot be avoided here */
      rba_BswSrv_MemCopy32(
                  RBA_AMU_RAM_UT_AMU1_START,
                  &xAmuCalcState_pst->bufferUtAmu1_u32[0],
                  xAMU_ModelCalc_cpst->QueueEntry_st.xAmu_Model_cpst->nrDimensions_u8 * sizeof(float32)
                  );

    /* if the streaming mode is active */
    if ( xAMU_ModelCalc_cpst->QueueEntry_st.xAmu_Model_cpst->stInAmuRam_b == FALSE )
    {
          /* MISRA RULE 11.3 VIOLATION: cast cannot be avoided here */
          rba_BswSrv_MemCopy32(
                         RBA_AMU_RAM_V_AMU0_START,
                         &xAmuCalcState_pst->bufferVAmu0_u32[0],
                         256
                         );

          /* MISRA RULE 11.3 VIOLATION: cast cannot be avoided here */
          rba_BswSrv_MemCopy32(
                         RBA_AMU_RAM_P3_AMU0_START,
                         &xAmuCalcState_pst->bufferP3Amu0_u32[0],
                         128
                         );

          /* MISRA RULE 11.3 VIOLATION: cast cannot be avoided here */
           rba_BswSrv_MemCopy32(
                          RBA_AMU_RAM_V_AMU1_START,
                          &xAmuCalcState_pst->bufferVAmu1_u32[0],
                          256
                          );

           /* MISRA RULE 11.3 VIOLATION: cast cannot be avoided here */
           rba_BswSrv_MemCopy32(
                          RBA_AMU_RAM_P3_AMU1_START,
                          &xAmuCalcState_pst->bufferP3Amu1_u32[0],
                          128);
    }

#else
    if (idxHwUnit_en == RBA_AMU_HW_UNIT0)
    {
        /* MISRA RULE 11.3 VIOLATION: cast cannot be avoided here */
        rba_BswSrv_MemCopy32(
                     RBA_AMU_RAM_UT_AMU0_START,
                     &xAmuCalcState_pst->bufferUtAmu0_u32[0],
                     xAMU_ModelCalc_cpst->QueueEntry_st.xAmu_Model_cpst->nrDimensions_u8 * sizeof(float32)
                    );
    }
    else
    {
       /* MISRA RULE 11.3 VIOLATION: cast cannot be avoided here */
        rba_BswSrv_MemCopy32(
                    RBA_AMU_RAM_UT_AMU1_START,
                    &xAmuCalcState_pst->bufferUtAmu1_u32[0],
                    xAMU_ModelCalc_cpst->QueueEntry_st.xAmu_Model_cpst->nrDimensions_u8 * sizeof(float32)
                    );
    }

    /* if the streaming mode is active */
    if ( xAMU_ModelCalc_cpst->QueueEntry_st.xAmu_Model_cpst->stInAmuRam_b == FALSE )
    {
        if (idxHwUnit_en == RBA_AMU_HW_UNIT0)
        {
            /* MISRA RULE 11.3 VIOLATION: cast cannot be avoided here */
            rba_BswSrv_MemCopy32(
                           RBA_AMU_RAM_V_AMU0_START,
                           &xAmuCalcState_pst->bufferVAmu0_u32[0],
                           256
                           );

            /* MISRA RULE 11.3 VIOLATION: cast cannot be avoided here */
            rba_BswSrv_MemCopy32(
                           RBA_AMU_RAM_P3_AMU0_START,
                           &xAmuCalcState_pst->bufferP3Amu0_u32[0],
                           128
                           );
        }
        else
        {
            /* MISRA RULE 11.3 VIOLATION: cast cannot be avoided here */
             rba_BswSrv_MemCopy32(
                            RBA_AMU_RAM_V_AMU1_START,
                            &xAmuCalcState_pst->bufferVAmu1_u32[0],
                            256
                            );



             /* MISRA RULE 11.3 VIOLATION: cast cannot be avoided here */
             rba_BswSrv_MemCopy32(
                            RBA_AMU_RAM_P3_AMU1_START,
                            &xAmuCalcState_pst->bufferP3Amu1_u32[0],
                            128);
        }
    }
#endif

#endif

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

