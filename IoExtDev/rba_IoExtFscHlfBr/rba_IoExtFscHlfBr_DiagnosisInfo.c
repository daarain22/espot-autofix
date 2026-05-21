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

#if(RBA_IOEXTFSCHLFBR_CFG_DIAG_API == STD_ON)

#define  RBA_IOEXTFSCHLFBR_START_SEC_CODE
#include RBA_IOEXTFSCHLFBR_MEMMAP_H

/**
 *********************************************************************************************************************
 *  \brief   rba_IoExtFscHlfBr_GetDiagInfo - function to get the diagnosis information of a half bridge bundle signal
 *
 *  \param [in]  idSignal_u16       index of signal
 *  \param [in]  stDiagMode_en      diagnosis mode
 *  \param [out] stDiagInfo_pu32    pointer to where to store the diagnosis information
 *
 *  \return Std_ReturnType         - E_OK: No errors during execution of function
 *                                 - E_NOT_OK: Errors during execution of function
 *********************************************************************************************************************
 */
Std_ReturnType rba_IoExtFscHlfBr_GetDiagInfo(rba_IoDiagHlfBr_idSignal_tu16 idSignal_u16, rba_IoDiagHlfBr_DeviceDiagMode_ten stDiagMode_en,
                                             uint32 * stDiagInfo_pu32)
{
    Std_ReturnType xRetVal_uo = E_NOT_OK;

    /* Second parameter not used as no need by hardware to distinguish between test pule and cyclic diagnosis         */
    (void) stDiagMode_en;

    /* Check of driver state                                                                                          */
    if (RBA_IOEXTFSCHLFBR_PRV_STDRIVER_RUN != rba_IoExtFscHlfBr_Prv_stDriver_en)
    {
        /* Report wrong driver state error                                                                            */
        RBA_IOEXTFSCHLFBR_REPORTERROR(RBA_IOEXTFSCHLFBR_SERVICE_ID_GETDIAGINFO,
                                      RBA_IOEXTFSCHLFBR_ERROR_ID_DRIVER_STATE);
    }
    /* Check of first parameter                                                                                       */
    else if ((RBA_IOEXTFSCHLFBR_NUM_SIGHLFBR <= idSignal_u16) ||
             (rba_IoExtFscHlfBr_SignalHlfBrInvalid == rba_IoExtFscHlfBr_Prv_PbConfig_pcst->xPbIdxSignal_cpcau16[idSignal_u16]))
    {
        /* Report invalid signal id error                                                                             */
        RBA_IOEXTFSCHLFBR_REPORTERROR(RBA_IOEXTFSCHLFBR_SERVICE_ID_GETDIAGINFO,
                                      RBA_IOEXTFSCHLFBR_ERROR_ID_PARA_NR1);
    }
    /* Second parameter not used therefore no check necessary                                                         */
    /* Check of third parameter                                                                                       */
    else if (NULL_PTR == stDiagInfo_pu32)
    {
        /* Report invalid parameter range error                                                                       */
        RBA_IOEXTFSCHLFBR_REPORTERROR(RBA_IOEXTFSCHLFBR_SERVICE_ID_GETDIAGINFO,
                                      RBA_IOEXTFSCHLFBR_ERROR_ID_PARA_NR3);
    }
    /* All parameters valid, request can be processed                                                                 */
    else
    {
        /* Setup index and pointer variables                                                                          */
        uint16_least idxSigPb_qu16 = rba_IoExtFscHlfBr_Prv_PbConfig_pcst->xPbIdxSignal_cpcau16[idSignal_u16];
        const rba_IoExtFscHlfBr_xHlfBrSignal_tst * const xSig_pcst =
            &rba_IoExtFscHlfBr_Prv_PbConfig_pcst->xSignalInfo_cpcast[idxSigPb_qu16];
        const uint16 xSigBaseIdx_u16 = xSig_pcst->idxHalfBridge_cu16;

        /* Counter for looping over all half bridges of current signal                                                */
        uint8_least cntHlfBr_qu8;

        /* Get disable state for every associated half bridge, if at least one is a on the whole signal is on         */
        SchM_Enter_rba_IoExtFscHlfBr_Diag();
        for (cntHlfBr_qu8 = 0; cntHlfBr_qu8 < xSig_pcst->nrHalfBridge_cu8; cntHlfBr_qu8++)
        {
            uint32 stTmpDiagInfo_u32;
            uint32 idxHlfBr_u32 = xSigBaseIdx_u16 + cntHlfBr_qu8;
            /* Get diagnosis info for current half bridge                                                             */
            stTmpDiagInfo_u32 = rba_IoExtFscHlfBr_xHlfBrInfo_ast[idxHlfBr_u32].xDiagInfo_u32;

            /* Clear internal error information                                                                       */
            rba_IoExtFscHlfBr_xHlfBrInfo_ast[idxHlfBr_u32].xDiagInfo_u32 = 0;

            /* Add test pulse state information                                                                       */
            Bfx_SetBitMask_u32u32(&stTmpDiagInfo_u32,
                                  ((uint32) rba_IoExtFscHlfBr_xHlfBrInfo_ast[idxHlfBr_u32].xStateFlags_u8 <<
                                    RBA_IOEXTFSCHLFBR_PRV_DIAG_SHIFT));

            Bfx_ClrBitMask_u8u8(&rba_IoExtFscHlfBr_xHlfBrInfo_ast[idxHlfBr_u32].xStateFlags_u8,
                                RBA_IOEXTFSCHLFBR_PRV_DIAG_RESETONREAD_MSK);

            /* Write diagnosis information to user buffer                                                             */
            stDiagInfo_pu32[cntHlfBr_qu8] = stTmpDiagInfo_u32;
        }
        SchM_Exit_rba_IoExtFscHlfBr_Diag();

        /* No errors - set return value to E_OK                                                                       */
        xRetVal_uo = E_OK;
    }

    return  xRetVal_uo;
}

/**
 *********************************************************************************************************************
 *  \brief   rba_IoExtFscHlfBr_SwtOffModeDiagReq - function to get information whether switch off diagnosis request is necessary
 *
 *  \param [in]  idSignal_u16           index of signal
 *  \param [out] stModeSwOffTest_pu8    pointer to where to store the information
 *
 *  \return Std_ReturnType             - E_OK: No errors during execution of function
 *                                     - E_NOT_OK: Errors during execution of function
 *********************************************************************************************************************
 */
Std_ReturnType rba_IoExtFscHlfBr_SwtOffModeDiagReq(rba_IoDiagHlfBr_idSignal_tu16 idSignal_u16, uint8 * stModeSwOffTest_pu8)
{
    Std_ReturnType xRetVal_uo = E_NOT_OK;

    /* Check of driver state                                                                                          */
    if (RBA_IOEXTFSCHLFBR_PRV_STDRIVER_RUN != rba_IoExtFscHlfBr_Prv_stDriver_en)
    {
        /* Report wrong driver state error                                                                            */
        RBA_IOEXTFSCHLFBR_REPORTERROR(RBA_IOEXTFSCHLFBR_SERVICE_ID_SWTOFFMODEDIAGREQ,
                                      RBA_IOEXTFSCHLFBR_ERROR_ID_DRIVER_STATE);
    }
    /* Check of first parameter                                                                                       */
    else if ((RBA_IOEXTFSCHLFBR_NUM_SIGHLFBR <= idSignal_u16) ||
             (rba_IoExtFscHlfBr_SignalHlfBrInvalid == rba_IoExtFscHlfBr_Prv_PbConfig_pcst->xPbIdxSignal_cpcau16[idSignal_u16]))
    {
        /* Report invalid signal id error                                                                             */
        RBA_IOEXTFSCHLFBR_REPORTERROR(RBA_IOEXTFSCHLFBR_SERVICE_ID_SWTOFFMODEDIAGREQ,
                                      RBA_IOEXTFSCHLFBR_ERROR_ID_PARA_NR1);
    }
    /* Check of second parameter                                                                                      */
    else if (NULL_PTR == stModeSwOffTest_pu8)
    {
        /* Report invalid parameter range error                                                                       */
        RBA_IOEXTFSCHLFBR_REPORTERROR(RBA_IOEXTFSCHLFBR_SERVICE_ID_SWTOFFMODEDIAGREQ,
                                      RBA_IOEXTFSCHLFBR_ERROR_ID_PARA_NR2);
    }
    /* All parameters valid, request can be processed                                                                 */
    else
    {
        /* Support of open load diagnosis not available in free wheeling mode                                         */
        *stModeSwOffTest_pu8 = RBA_IODIAGHLFBR_RB_SWTOFFMODEDIAGREQD_OL;
        xRetVal_uo = E_OK;
    }

    return  xRetVal_uo;
}

#define  RBA_IOEXTFSCHLFBR_STOP_SEC_CODE
#include RBA_IOEXTFSCHLFBR_MEMMAP_H

#endif /* RBA_IOEXTFSCHLFBR_CFG_DIAG_API */

#endif /* RBA_IOEXTFSCHLFBR_CFG_MODULE_ACTIVE */
