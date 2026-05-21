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

#define  RBA_IOEXTFSCHLFBR_START_SEC_CODE
#include RBA_IOEXTFSCHLFBR_MEMMAP_H

/**
 *********************************************************************************************************************
 *  \brief   rba_IoExtFscHlfBr_PwmCbk - function used as general pwm callback to set disable line using spi
 *
 *  \param [in] idSubSignal_cu16    index of signal
 *
 *  \return void
 *********************************************************************************************************************
 */
void rba_IoExtFscHlfBr_PwmCbk(const uint16 idSubSignal_cu16)
{
    uint8 xPwmState_u8 = 1u;
    /* Setup index and pointer variables                                                                              */
    const rba_IoExtFscHlfBr_PbConfig_tst * const xPb_pcst = rba_IoExtFscHlfBr_Prv_PbConfig_pcst;

    if (!(E_OK == rba_IoMcuPwm_GetOutPutState(xPb_pcst->xHalfBridge_cpcast[idSubSignal_cu16].idHlfBrDH_cu16, &xPwmState_u8)))
    {
        RBA_IOEXTFSCHLFBR_REPORTERROR(RBA_IOEXTFSCHLFBR_SERVICE_ID_PWMCBK, RBA_IOEXTFSCHLFBR_ERROR_ID_PWM_REQ);
    }

    if (0u == xPwmState_u8)
    {
        rba_IoExtFscHlfBr_xHlfBrInfo_ast[idSubSignal_cu16].xCtrlReg_u16 = 1u;
    }
    else
    {
        rba_IoExtFscHlfBr_xHlfBrInfo_ast[idSubSignal_cu16].xCtrlReg_u16 = 0u;
    }

    if (!(E_OK == rba_IoExtFscSrv_ActvMethod(xPb_pcst->xHalfBridge_cpcast[idSubSignal_cu16].idCtrlMethod_en,
                                             xPb_pcst->xHalfBridge_cpcast[idSubSignal_cu16].xAdrOffsCtrl_cu16,
                                             xPb_pcst->xHalfBridge_cpcast[idSubSignal_cu16].xActCbk_pfct
                                            )
       ) )
    {
        RBA_IOEXTFSCHLFBR_REPORTERROR(RBA_IOEXTFSCHLFBR_SERVICE_ID_PWMCBK, RBA_IOEXTFSCHLFBR_ERROR_ID_SPI_REQ);
    }
}


/**
 *********************************************************************************************************************
 *  \brief   rba_IoExtFscHlfBr_ActuationCbk - function used as general actuation spi callback
 *
 *  \param [in] idSubSignal_cu16    index of signal
 *
 *  \return void
 *********************************************************************************************************************
 */
void rba_IoExtFscHlfBr_ActuationCbk(const uint16 idSubSignal_cu16)
{
    uint32 xMethodError_u32;
    uint32 xTmpDiagInfo_u32 = 0;
    /* Setup index and pointer variables                                                                              */
    const rba_IoExtFscHlfBr_PbConfig_tst * const xPb_pcst = rba_IoExtFscHlfBr_Prv_PbConfig_pcst;

    /* Get the errors of the transaction                                                                              */
    if ((E_OK != rba_IoExtFscSrv_GetMethodError(xPb_pcst->xHalfBridge_cpcast[idSubSignal_cu16].idCtrlMethod_en,
                                                &xMethodError_u32)) ||
        (RBA_IOEXTFSCSRV_METHOD_ERROR_OK != xMethodError_u32)
       )
    {
        RBA_IOEXTFSCHLFBR_REPORTERROR(RBA_IOEXTFSCHLFBR_SERVICE_ID_ACTUATIONCBK,
                                      RBA_IOEXTFSCHLFBR_ERROR_ID_SPI_TX);
        SchM_Enter_rba_IoExtFscHlfBr_Diag();
        /* Add new diagnosis information                                                                              */
        Bfx_SetBitMask_u32u32(&rba_IoExtFscHlfBr_xHlfBrInfo_ast[idSubSignal_cu16].xDiagInfo_u32,
                              (RBA_IOEXTFSCHLFBR_DIAG_ERR_COM_MSK | RBA_IOEXTFSCHLFBR_DIAG_INFO_NEW_MSK));
        SchM_Exit_rba_IoExtFscHlfBr_Diag();
    }
}

#define  RBA_IOEXTFSCHLFBR_STOP_SEC_CODE
#include RBA_IOEXTFSCHLFBR_MEMMAP_H

#endif /* RBA_IOEXTFSCHLFBR_CFG_MODULE_ACTIVE */
