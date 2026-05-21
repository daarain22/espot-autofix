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
 *********************************************************************************************************************
 * Includes
 *********************************************************************************************************************
*/

#include "rba_IoExtFscHlfBr.h"
#include "rba_IoExtFscHlfBr_Prv.h"

#include "Bfx.h"
#if (!defined(BFX_AR_RELEASE_MAJOR_VERSION) || (BFX_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTFSCHLFBR_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(BFX_AR_RELEASE_MINOR_VERSION) || (BFX_AR_RELEASE_MINOR_VERSION != RBA_IOEXTFSCHLFBR_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#ifdef RBA_IOEXTFSCHLFBR_CFG_MODULE_ACTIVE

/*
 *********************************************************************************************************************
 * Variables
 *********************************************************************************************************************
*/

#define  RBA_IOEXTFSCHLFBR_START_SEC_VAR_INIT_UNSPECIFIED
#include RBA_IOEXTFSCHLFBR_MEMMAP_H

/* Structure containing interface functions for rba_IoSigHlfBr                                                        */
const rba_IoSigHlfBr_DeviceInterface_tst   rba_IoExtFscHlfBr_SigHlfBrInterface_cst =
{
    &rba_IoExtFscHlfBr_SwitchOff,
    &rba_IoExtFscHlfBr_GetState,
    &rba_IoExtFscHlfBr_SetDutyCycle,
    &rba_IoExtFscHlfBr_SetPeriodAndDuty,
    &rba_IoExtFscHlfBr_SetSlewRate
};

/* Structure containing interface functions for rba_IoDiagHlfBr                                                       */
#if (RBA_IOEXTFSCHLFBR_CFG_DIAG_API == STD_ON)

const rba_IoDiagHlfBr_DeviceInterface_tst   rba_IoExtFscHlfBr_DiagHlfBrInterface_cst =
{
    &rba_IoExtFscHlfBr_GetDiagInfo,
    &rba_IoExtFscHlfBr_ReqTstPls,
    &rba_IoExtFscHlfBr_ReqSwtOffModeDiag,
    &rba_IoExtFscHlfBr_SwtOffModeDiagReq
};

#endif /* RBA_IOEXTFSCHLFBR_CFG_DIAG_API */

#define  RBA_IOEXTFSCHLFBR_STOP_SEC_VAR_INIT_UNSPECIFIED
#include RBA_IOEXTFSCHLFBR_MEMMAP_H


#define  RBA_IOEXTFSCHLFBR_START_SEC_CODE
#include RBA_IOEXTFSCHLFBR_MEMMAP_H

/**
 *********************************************************************************************************************
 *  \brief   rba_IoExtFscHlfBr_Proc - cyclic information transfer between ASIC and microcontroller
 *
 *  \param  void
 *
 *  \return void
 *********************************************************************************************************************
 */
void rba_IoExtFscHlfBr_Proc(void)
{
    const rba_IoExtFscHlfBr_PbConfig_tst * const xPb_pcst  = rba_IoExtFscHlfBr_Prv_PbConfig_pcst;
    uint8_least idxHlfBr_qu8;
    uint16_least idxHlfBrPbSig_qu16;

    /* Check of driver state                                                                                          */
    if (RBA_IOEXTFSCHLFBR_PRV_STDRIVER_RUN == rba_IoExtFscHlfBr_Prv_stDriver_en)
    {
        if (0 < rba_IoExtFscHlfBr_Prv_xNumTstReq_u16)
        {
            (void) rba_IoExtFscHlfBr_TstPls();
        }

        for (idxHlfBrPbSig_qu16 = 0; idxHlfBrPbSig_qu16 < xPb_pcst->nrHlfBrSignal_cu16; idxHlfBrPbSig_qu16++)
        {
            const rba_IoExtFscHlfBr_xHlfBrSignal_tst * const xSig_pcst =
                &xPb_pcst->xSignalInfo_cpcast[idxHlfBrPbSig_qu16];
            const uint16 xSigBaseIdx_u16 = xSig_pcst->idxHalfBridge_cu16;
            if (RBA_IOEXTFSCHLFBR_PRV_DIAG_SIGTST_RUN_MSK !=
                (rba_IoExtFscHlfBr_xSigHlfBrTstPls_au8[idxHlfBrPbSig_qu16] & RBA_IOEXTFSCHLFBR_PRV_DIAG_SIGTST_RUN_MSK))
            {
                for (idxHlfBr_qu8 = 0; idxHlfBr_qu8 < xSig_pcst->nrHalfBridge_cu8; idxHlfBr_qu8++)
                {
                    uint32 idxHlfBr_u32 = xSigBaseIdx_u16 + idxHlfBr_qu8;

                    if (RBA_IOEXTFSCHLFBR_PRV_DIAG_TST_RUN_MSK !=
                       (rba_IoExtFscHlfBr_xHlfBrInfo_ast[idxHlfBr_u32].xStateFlags_u8 & RBA_IOEXTFSCHLFBR_PRV_DIAG_TST_RUN_MSK))
                    {
                        /* Call method which reads the status register                                                */
                        if (!(E_OK == rba_IoExtFscSrv_ActvMethod(xPb_pcst->xHalfBridge_cpcast[idxHlfBr_u32].idDiagMethod_en,
                                                                 xPb_pcst->xHalfBridge_cpcast[idxHlfBr_u32].xAdrOffsDiag_cu16,
                                                                 xPb_pcst->xHalfBridge_cpcast[idxHlfBr_u32].xDiagCbk_pfct
                                                                )
                           ) )
                        {
                            RBA_IOEXTFSCHLFBR_REPORTERROR(RBA_IOEXTFSCHLFBR_SERVICE_ID_PROC, RBA_IOEXTFSCHLFBR_ERROR_ID_SPI_REQ);
                            /* Add communication error information                                                    */
                            SchM_Enter_rba_IoExtFscHlfBr_Diag();
                            Bfx_SetBitMask_u32u32(&rba_IoExtFscHlfBr_xHlfBrInfo_ast[idxHlfBr_u32].xDiagInfo_u32,
                                                  RBA_IOEXTFSCHLFBR_DIAG_ERR_COM_MSK | RBA_IOEXTFSCHLFBR_DIAG_INFO_NEW_MSK);
                            SchM_Exit_rba_IoExtFscHlfBr_Diag();
                        }
                    }
                }
            }
        }
    }
}

/**
 *********************************************************************************************************************
 *  \brief   rba_IoExtFscHlfBr_ProcCbk - callback function for cyclic process to process received data
 *
 *  \param [in] idSubSignal_u32   index of the sub signal
 *
 *  \return void
 *********************************************************************************************************************
 */
void rba_IoExtFscHlfBr_ProcCbk(const uint16 idSubSignal_cu16)
{
    const rba_IoExtFscHlfBr_xHalfBridge_tst * const xHlfBr_pcst =
            &rba_IoExtFscHlfBr_Prv_PbConfig_pcst->xHalfBridge_cpcast[idSubSignal_cu16];
    uint16 xStatusReg_u16;
    uint32 xMethodError_u32;
    uint32 xTmpDiagInfo_u32 = 0;

    /* Get the errors of the transaction                                                                              */
    if ((E_OK != rba_IoExtFscSrv_GetMethodError(xHlfBr_pcst->idDiagMethod_en,
                                                &xMethodError_u32)) ||
        (RBA_IOEXTFSCSRV_METHOD_ERROR_OK != xMethodError_u32)
       )
    {
        RBA_IOEXTFSCHLFBR_REPORTERROR(RBA_IOEXTFSCHLFBR_SERVICE_ID_PROCCBK,
                                      RBA_IOEXTFSCHLFBR_ERROR_ID_SPI_TX);
        Bfx_SetBitMask_u32u32(&xTmpDiagInfo_u32, (RBA_IOEXTFSCHLFBR_DIAG_ERR_COM_MSK | RBA_IOEXTFSCHLFBR_DIAG_INFO_NEW_MSK));

        /* If test pulse was running on this half bridge and the diagnosis information can not be read, this is       */
        /* like a aborted test pulse -> set abort flag                                                                */
        SchM_Enter_rba_IoExtFscHlfBr_Diag();
        if (RBA_IOEXTFSCHLFBR_PRV_DIAG_TST_RUN_MSK ==
             (rba_IoExtFscHlfBr_xHlfBrInfo_ast[idSubSignal_cu16].xStateFlags_u8 & RBA_IOEXTFSCHLFBR_PRV_DIAG_TST_RUN_MSK))
        {
            Bfx_ClrBitMask_u8u8(&rba_IoExtFscHlfBr_xHlfBrInfo_ast[idSubSignal_cu16].xStateFlags_u8,
                                RBA_IOEXTFSCHLFBR_PRV_DIAG_TST_RUN_MSK);
            Bfx_SetBitMask_u8u8(&rba_IoExtFscHlfBr_xHlfBrInfo_ast[idSubSignal_cu16].xStateFlags_u8,
                                RBA_IOEXTFSCHLFBR_PRV_DIAG_TST_ABORT_MSK | RBA_IOEXTFSCHLFBR_PRV_DIAG_NEW_MSK);
        }
        /* Add new diagnosis information                                                                              */
        Bfx_SetBitMask_u32u32(&rba_IoExtFscHlfBr_xHlfBrInfo_ast[idSubSignal_cu16].xDiagInfo_u32, xTmpDiagInfo_u32);
        SchM_Exit_rba_IoExtFscHlfBr_Diag();
    }
    else
    {
        /* Get diagnosis result                                                                                       */
        xStatusReg_u16 = rba_IoExtFscHlfBr_xHlfBrInfo_ast[idSubSignal_cu16].xStatusReg_u16;

        /* Set error and testing flags according to diagnosis results                                                 */
        /* Short-circuit to battery                                                                                   */
        if ((xStatusReg_u16 & RBA_IOEXTFSCHLFBR_SRB_STGSCBFAULT_MSK) != 0u)
        {
            Bfx_SetBitMask_u32u32(&xTmpDiagInfo_u32,
                                  (RBA_IOEXTFSCHLFBR_DIAG_TF_SCB_MSK | RBA_IOEXTFSCHLFBR_DIAG_ERR_SCB_MSK));
        }

        /* Short-circuit to ground                                                                                    */
        if ((xStatusReg_u16 & RBA_IOEXTFSCHLFBR_SRB_STGSCGFAULT_MSK) != 0u)
        {
            Bfx_SetBitMask_u32u32(&xTmpDiagInfo_u32,
                                  (RBA_IOEXTFSCHLFBR_DIAG_TF_SCG_MSK | RBA_IOEXTFSCHLFBR_DIAG_ERR_SCG_MSK));
        }

        /* Short-circuit across load                                                                                  */
        if ((xStatusReg_u16 & RBA_IOEXTFSCHLFBR_SRB_STGSCLFAULT_MSK) != 0u)
        {
            Bfx_SetBitMask_u32u32(&xTmpDiagInfo_u32,
                                  (RBA_IOEXTFSCHLFBR_DIAG_TF_SCLA_MSK | RBA_IOEXTFSCHLFBR_DIAG_ERR_SCLA_MSK));
        }

        /* Open load                                                                                                  */
        if ((xStatusReg_u16 & RBA_IOEXTFSCHLFBR_SRB_STGOLFAULT_MSK) != 0u)
        {
            Bfx_SetBitMask_u32u32(&xTmpDiagInfo_u32,
                                  (RBA_IOEXTFSCHLFBR_DIAG_TF_OL_MSK | RBA_IOEXTFSCHLFBR_DIAG_ERR_OL_MSK));
        }

        /* Set tested flags according to diagnosis routines which were executed                                       */
        /* Idle diagnosis                                                                                             */
        if ((xStatusReg_u16 & RBA_IOEXTFSCHLFBR_SRB_STGIDLETST_MSK) != 0u)
        {
            Bfx_SetBitMask_u32u32(&xTmpDiagInfo_u32, RBA_IOEXTFSCHLFBR_DIAG_STGIDLETST_MSK);
        }

        /* Auto-diagnosis                                                                                             */
        if ((xStatusReg_u16 & RBA_IOEXTFSCHLFBR_SRB_STGADTST_MSK) != 0u)
        {
            Bfx_SetBitMask_u32u32(&xTmpDiagInfo_u32, RBA_IOEXTFSCHLFBR_DIAG_STGADTST_MSK);
        }

        /* SCB in normal actuation                                                                                    */
        if ((xStatusReg_u16 & RBA_IOEXTFSCHLFBR_SRB_STGSCBTST_MSK) != 0u)
        {
            Bfx_SetBitMask_u32u32(&xTmpDiagInfo_u32, RBA_IOEXTFSCHLFBR_DIAG_TF_SCB_MSK);
        }

        /* SCG in normal actuation                                                                                    */
        if ((xStatusReg_u16 & RBA_IOEXTFSCHLFBR_SRB_STGSCGTST_MSK) != 0u)
        {
            Bfx_SetBitMask_u32u32(&xTmpDiagInfo_u32, RBA_IOEXTFSCHLFBR_DIAG_TF_SCG_MSK);
        }

        /* Set new data flag */
        Bfx_SetBitMask_u32u32(&xTmpDiagInfo_u32, RBA_IOEXTFSCHLFBR_DIAG_INFO_NEW_MSK);

        /* If test pulse was running on this half bridge set state to finished and set tested flags                   */
        SchM_Enter_rba_IoExtFscHlfBr_Diag();
        if (RBA_IOEXTFSCHLFBR_PRV_DIAG_TST_RUN_MSK ==
             (rba_IoExtFscHlfBr_xHlfBrInfo_ast[idSubSignal_cu16].xStateFlags_u8 & RBA_IOEXTFSCHLFBR_PRV_DIAG_TST_RUN_MSK))
        {
            Bfx_ClrBitMask_u8u8(&rba_IoExtFscHlfBr_xHlfBrInfo_ast[idSubSignal_cu16].xStateFlags_u8,
                                RBA_IOEXTFSCHLFBR_PRV_DIAG_TST_RUN_MSK);
            Bfx_SetBitMask_u8u8(&rba_IoExtFscHlfBr_xHlfBrInfo_ast[idSubSignal_cu16].xStateFlags_u8,
                                RBA_IOEXTFSCHLFBR_PRV_DIAG_TST_FIN_MSK | RBA_IOEXTFSCHLFBR_PRV_DIAG_NEW_MSK);
            /* SCB, SCG and SCL are testable when a test pulse is executed so set according bit masks                 */
            /* Testability of OL during normal test pulse depends on half bridge topology therefore we don't set      */
            /* OL testable flag - it will be set by free wheeling diagnosis if OL test was performed                  */
            Bfx_SetBitMask_u32u32(&xTmpDiagInfo_u32, RBA_IOEXTFSCHLFBR_DIAG_STGADTST_MSK);
        }
        /* Add new diagnosis information                                                                              */
        Bfx_SetBitMask_u32u32(&rba_IoExtFscHlfBr_xHlfBrInfo_ast[idSubSignal_cu16].xDiagInfo_u32, xTmpDiagInfo_u32);
        SchM_Exit_rba_IoExtFscHlfBr_Diag();
    }
}

#define  RBA_IOEXTFSCHLFBR_STOP_SEC_CODE
#include RBA_IOEXTFSCHLFBR_MEMMAP_H

#endif /* RBA_IOEXTFSCHLFBR_CFG_MODULE_ACTIVE */
