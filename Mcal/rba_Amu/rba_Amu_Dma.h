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

#ifndef RBA_AMU_DMA_H
#define RBA_AMU_DMA_H

#include "rba_Amu_Prv_Types.h"
#include "rba_Amu_Cfg.h"
#include "rba_Amu_Prv.h"
#if (RBA_AMU_CFG_USED == STD_ON)

typedef struct
{
    const rba_Amu_Prv_Model_tst*     currentModel_pst;                //!< pointer to current model
   rba_Amu_Prv_ModelCalc_tst        *currentModelCalc_pst;            //!< pointer to current model calcualtion
#if (RBA_AMU_CFG_DEV_CALC_TIME_MEASUREMENT == STD_ON)
    uint32                   cntDMATransfers_u32;
    uint32                   ti_ISR_StartDmaTransfer_u32;
    uint32                   ti_ISR_DmaTransferMin_u32;         //!< min. runtime of the ISR (us).
    uint32                   ti_ISR_DmaTransferMax_u32;         //!< max .runtime of the ISR (us).
    uint32                   ti_ISR_CurrentDmaTransfer_u32; //!< current runtime of the ISR (us).
#endif
} rba_Amu_Prv_Dma_xAdmaHwUnit_tst;


#define RBA_AMU_START_SCTN_CODE_SLOW
#include "rba_Amu_MemMap.h"

#if (RBA_AMU_CFG_INTERRUPT_MODE == STD_ON)
extern void rba_Amu_PrvDmaCopyP3Modified( const rba_Amu_Prv_Model_tst *xModel_pst, rba_Amu_Prv_ModelCalc_tst  *xModelCalc_pst );
extern void rba_Amu_PrvDmaCopyP3( const rba_Amu_Prv_Model_tst* xModel_pst, rba_Amu_Prv_ModelCalc_tst  *xModelCalc_pst );
#endif

extern void rba_Amu_PrvDmaCopyParameter(rba_Amu_Prv_Model_tst *xModel_pst,
                                        const float32* xSrc_pcf32,
                                        uint8 waitmode_u8,
                                        Amu_ModelModelParameterSizeType_ten ModelModelParameterSizeType_en);
extern void rba_Amu_PrvDmaSyncModelCalc(const rba_Amu_Prv_Model_tst* const xModel_pst);
extern void rba_Amu_PrvDmaInit(void);
extern void rba_Amu_PrvDmaClearAmuRam(void);

void rba_Amu_PrvDma_CopyParameters(rba_Amu_Prv_Model_tst *xModel_pst,
                                   const float32* xSrc_pcf32,
                                   uint8 waitmode_u8,
                                   Amu_ModelModelParameterSizeType_ten ModelModelParameterSizeType_en );

extern void rba_Amu_PrvSaveIntermediateResults( rba_Amu_Prv_ModelCalc_tst* const xAMU_ModelCalc_cpst );
extern void rba_Amu_PrvRestoreIntermediateResults( rba_Amu_Prv_ModelCalc_tst* const xAMU_ModelCalc_cpst );

extern rba_Amu_Prv_Dma_xAdmaHwUnit_tst rba_Amu_Prv_Dma_xAdmaHwUnit_st;



#define RBA_AMU_STOP_SCTN_CODE_SLOW
#include "rba_Amu_MemMap.h"

#endif //(RBA_AMU_CFG_USED == STD_ON)
#endif //RBA_AMU_DMA_H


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
