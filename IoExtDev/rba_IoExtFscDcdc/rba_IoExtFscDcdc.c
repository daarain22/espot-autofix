
/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************  
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
 *************************************************************************
 *    Administrative Information (automatically filled in by eASEE)      *
 *************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 *************************************************************************
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *
 ***************************************************************************************************
</RBHead>*/

/*
 ***********************************************************************************************************************
 * Includes
 ***********************************************************************************************************************
*/
#include "rba_IoExtFscDcdc.h"
#include "rba_IoExtFscDcdc_Prv.h"

#include "Mcu.h"
#if (!defined(MCU_AR_RELEASE_MAJOR_VERSION) || (MCU_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTFSCDCDC_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(MCU_AR_RELEASE_MINOR_VERSION) || (MCU_AR_RELEASE_MINOR_VERSION != RBA_IOEXTFSCDCDC_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif


#ifdef RBA_IOEXTFSCDCDC_ACTIVE

#include "rba_IoExtFscDcdc_Cfg_SchM.h"

#define  RBA_IOEXTFSCDCDC_START_SEC_CODE
#include "rba_IoExtFscDcdc_MemMap.h"

/**
 **********************************************************************************************************************
 * \brief   rba_IoExtFscDcdc_Proc - Process to activating SPI method for reading the diag info periodically
 *                                  typically the 100ms schedule is used
 *
 * \param   void
 * \return  void
 **********************************************************************************************************************
 */
FUNC(void, RBA_IOEXTFSCDCDC_CODE) rba_IoExtFscDcdc_Proc(
    void
)
{
    const rba_IoExtFscDcdc_Pb_tst     * xPb_pcst    = rba_IoExtFscDcdc_Pb_pcst; /* ptr to postbuild variant           */
    const rba_IoExtFscDcdc_UnitC_tst  * xUnit_pcst;                             /* ptr to device structur             */
    uint16_least                        idxDcdc_qu16;

    if (RBA_IOEXTFSCDCDC_STATE_RUN == rba_IoExtFscDcdc_stDriver_en)
    {
        for (idxDcdc_qu16 = 0; idxDcdc_qu16 < xPb_pcst->nrUnits_qu16; idxDcdc_qu16++)
        {
            xUnit_pcst = xPb_pcst->xUnit_cpcap[idxDcdc_qu16];

            /* In a master/slave system the slave is not accessed by a method and has no microcode running, therefore */
            /* we need a special handling for this. Slave devices are defined by a NULL_PTR inside the unit array.    */
            if (NULL_PTR != xUnit_pcst)
            {
                /* -------------------------------------------------------------------------------------------------- */
                /* Call method which reads the status register                                                        */
                /* -------------------------------------------------------------------------------------------------- */
                if (!(E_OK == rba_IoExtFscSrv_ActvMethod(xUnit_pcst->xUnitMethod_pcst->xDiagMethodId_en,
                                                         xUnit_pcst->xAdrOffs_pca[RBA_IOEXTFSCDCDC_PARAMETER_DIAG_IDX],
                                                         xUnit_pcst->xUnitMethod_pcst->xCallbackWrapperDiag_pfct
                                                        )
                   ) )
                {
                    /* Method not activated -> set error bit                                                          */
                    rba_IoExtFscDcdc_SetErrMsk(&rba_IoExtFscDcdc_Unit_ast[idxDcdc_qu16].xCErr_u16, RBA_IOEXTFSCDCDC_CERR_SPIREQ_MSK);

#if (RBA_IOEXTFSCDCDC_CFG_DEV_ERROR_DETECT == STD_ON)
                    (void) Det_ReportError(RBA_IOEXTFSCDCDC_MODULE_ID, RBA_IOEXTFSCDCDC_INSTANCE_ID,
                                           RBA_IOEXTFSCDCDC_SERVICE_ID_PROC, RBA_IOEXTFSCDCDC_E_SPI_REQ);
#endif
                }
            }
        }
    }
}

/**
 **********************************************************************************************************************
 * \brief     rba_IoExtFscDcdc_VarNOK - used if the parameter not writeable and return E_NOT_OK
 *
 * \param     uint16    idxDcdc_u16
 * \param     uint16    signal_u16
 * \param     sint32    xValue_s32

 * \return    Std_ReturnType  (always E_NOT_OK)
 *
 **********************************************************************************************************************
 */
FUNC(Std_ReturnType, RBA_IOEXTFSCDCDC_CODE)  rba_IoExtFscDcdc_VarNOK(
    uint16 idxDcdc_u16,
    uint16 signal_u16,
    sint32 xValue_s32,
    rba_IoExtFscDcdc_xGetMode_ten xGetMode_en
)
{
    (void)idxDcdc_u16;
    (void)signal_u16;
    (void)xValue_s32;
    (void)xGetMode_en;

#if (RBA_IOEXTFSCDCDC_CFG_DEV_ERROR_DETECT == STD_ON)
    (void) Det_ReportError(RBA_IOEXTFSCDCDC_MODULE_ID, RBA_IOEXTFSCDCDC_INSTANCE_ID,
                           RBA_IOEXTFSCDCDC_SERVICE_ID_VARNOK, RBA_IOEXTFSCDCDC_E_PARAM_SIGNAL);
#endif

    return (E_NOT_OK);
}

#define  RBA_IOEXTFSCDCDC_STOP_SEC_CODE
#include "rba_IoExtFscDcdc_MemMap.h"

#define  RBA_IOEXTFSCDCDC_START_SEC_CALLOUT_CODE
#include "rba_IoExtFscDcdc_MemMap.h"

/**
 **********************************************************************************************************************
 * \brief   rba_IoExtFscDcdc_DiagProc_Callback - Callback which is called after new diagnosis information is available
 *
 * \param   uint16   idxDcdc_u16   e.g. 0,1,2...
 *
 * \return  void
 **********************************************************************************************************************
 */
FUNC(void, RBA_IOEXTFSCDCDC_CALLOUT_CODE) rba_IoExtFscDcdc_DiagProc_Callback(
    uint16 idxDcdc_u16
)
{
    const rba_IoExtFscDcdc_Pb_tst          * xPb_pcst     = rba_IoExtFscDcdc_Pb_pcst;  /* ptr to postbuild variant    */
    const rba_IoExtFscDcdc_UnitC_tst       * xUnit_pcst   = xPb_pcst->xUnit_cpcap[idxDcdc_u16];
    rba_IoExtFscDcdc_Diag_tst              * xDiag_pst    = &rba_IoExtFscDcdc_Unit_ast[idxDcdc_u16].xDiag_st;
    uint32                                   xTmpPhyVal_u32 = 0;

    /* -------------------------------------------------------------------------------------------------------------- */

    /* Get the errors of the transaction                                                                              */
    if ((E_OK != rba_IoExtFscSrv_GetMethodError(xUnit_pcst->xUnitMethod_pcst->xDiagMethodId_en,
                                                &xDiag_pst->xError_u32)) ||
        (RBA_IOEXTFSCDCDC_METHOD_ERROR_OK != xDiag_pst->xError_u32)
       )
    {
        /* Method errors cannot be read - set common error bit                                                        */
        rba_IoExtFscDcdc_SetErrMsk(&rba_IoExtFscDcdc_Unit_ast[idxDcdc_u16].xCErr_u16, RBA_IOEXTFSCDCDC_CERR_SPITX_MSK);

#if (RBA_IOEXTFSCDCDC_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTFSCDCDC_MODULE_ID, RBA_IOEXTFSCDCDC_INSTANCE_ID,
                               RBA_IOEXTFSCDCDC_SERVICE_ID_GETDIAGPROC_CALLBACK, RBA_IOEXTFSCDCDC_E_SPI_TX);
#endif
    }
    else
    {
        /* ---------------------------------------------------------------------------------------------------------- */
        /* Evaluate if poweruptime of dcdc converter or voltage ist reached                                           */
        /* ---------------------------------------------------------------------------------------------------------- */
        if (RBA_IOEXTFSCDCDC_POWER_UP_ACTV == xDiag_pst->xPowerUpActv_u8)
        {
            if (RBA_IOEXTFSCDCDC_STATUSREG_UMAX_MSK == (xDiag_pst->regVal_u16 & RBA_IOEXTFSCDCDC_STATUSREG_UMAX_MSK)
               )
            {
                if ((Mcu_Rb_GetSysTicks() - xDiag_pst->xStartTimestamp_u32) <
                    MCU_RB_MS_TO_TICKS(xUnit_pcst->xSignal_pca[RBA_IOEXTFSCDCDC_PARAMETER_PWRUPTIMEMAX_IDX].regVal_u16))
                {
                    /* Poweruptime not expired and voltage reached                                                    */
                    Bfx_SetBitMask_u32u32(&xTmpPhyVal_u32, RBA_IOEXTFSCDCDC_DIAG_UMAX_TF_MSK);
                    xDiag_pst->xPowerUpActv_u8 = RBA_IOEXTFSCDCDC_POWER_UP_OVER;
                }
                else
                {
                    Bfx_SetBitMask_u32u32(&xTmpPhyVal_u32, RBA_IOEXTFSCDCDC_DIAG_UMAX_TF_MSK | RBA_IOEXTFSCDCDC_DIAG_UMAX_MSK);
                    xDiag_pst->xPowerUpActv_u8 = RBA_IOEXTFSCDCDC_POWER_UP_OVER;
                }
            }
            else
            {
                if ((Mcu_Rb_GetSysTicks() - xDiag_pst->xStartTimestamp_u32) >=
                    MCU_RB_MS_TO_TICKS(xUnit_pcst->xSignal_pca[RBA_IOEXTFSCDCDC_PARAMETER_PWRUPTIMEMAX_IDX].regVal_u16))
                {
                    /* Poweruptime expired and voltage not reached                                                    */
                    Bfx_SetBitMask_u32u32(&xTmpPhyVal_u32, RBA_IOEXTFSCDCDC_DIAG_UMAX_TF_MSK | RBA_IOEXTFSCDCDC_DIAG_UMAX_MSK);
                    xDiag_pst->xPowerUpActv_u8 = RBA_IOEXTFSCDCDC_POWER_UP_OVER;
                }
            }
        }
        else if (RBA_IOEXTFSCDCDC_POWER_UP_OVER == xDiag_pst->xPowerUpActv_u8)
        {
            /* ------------------------------------------------------------------------------------------------------ */
            /* Evaluate if dcdc converter diagnosis voltage threshold was reached                                     */
            /* ------------------------------------------------------------------------------------------------------ */
            if (RBA_IOEXTFSCDCDC_STATUSREG_UBOOST_MSK ==
                 (xDiag_pst->regVal_u16 & RBA_IOEXTFSCDCDC_STATUSREG_UBOOST_MSK)
               )
            {
                /* Diagnosis voltage not reached                                                                      */
                Bfx_SetBitMask_u32u32(&xTmpPhyVal_u32, RBA_IOEXTFSCDCDC_DIAG_UBOOST_MSK);
            }
            if (RBA_IOEXTFSCDCDC_STATUSREG_UBOOST_TF_MSK ==
                 (xDiag_pst->regVal_u16 & RBA_IOEXTFSCDCDC_STATUSREG_UBOOST_TF_MSK)
               )
            {
                /* Boost voltage diagnosis was successful, result is valid                                            */
                Bfx_SetBitMask_u32u32(&xTmpPhyVal_u32, RBA_IOEXTFSCDCDC_DIAG_UBOOST_TF_MSK);
            }
        }
        else
        {
            /* Nothing to do - MISRA */
        }

        /* Add new diagnosis information                                                                              */
        SchM_Enter_rba_IoExtFscDcdc_Diag();
        Bfx_SetBitMask_u32u32(&xDiag_pst->xPhyVal_u32, xTmpPhyVal_u32);
        SchM_Exit_rba_IoExtFscDcdc_Diag();
    }
}

#define  RBA_IOEXTFSCDCDC_STOP_SEC_CALLOUT_CODE
#include "rba_IoExtFscDcdc_MemMap.h"

/* RBA_IOEXTFSCDCDC_ACTIVE */
#endif

