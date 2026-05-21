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

#ifdef RBA_IOEXTFSCHLFBR_CFG_MODULE_ACTIVE

#define  RBA_IOEXTFSCHLFBR_START_SEC_CODE
#include RBA_IOEXTFSCHLFBR_MEMMAP_H

/**
 *********************************************************************************************************************
 *  \brief   rba_IoExtFscHlfBr_GetState - function to get the state (combined) of all half bridges related to a signal
 *
 *  \param [in]  idSignal_u16    index of signal
 *  \param [out] stDis_pu8      state of half bridge bundle signal:
 *                              - STD_ON:  At least one half bridge of a bundle is enabled
 *                              - STD_OFF: All half bridges of the bundle are disabled
 *
 *  \return Std_ReturnType      - E_OK: No errors during execution of function
 *                              - E_NOT_OK: Errors during execution of function
 *********************************************************************************************************************
 */
Std_ReturnType rba_IoExtFscHlfBr_GetState(rba_IoSigHlfBr_idSignal_tu16  idSignal_u16, uint8 * const stSignal_pu8)
{
    Std_ReturnType xRetVal_uo = E_NOT_OK;

    /* Initialize return value with STD_OFF - will be changed below to STD_ON if at least one half bridge is on       */
    uint8 stDis_u8 = STD_OFF;

    /* Check of driver state                                                                                          */
    if (RBA_IOEXTFSCHLFBR_PRV_STDRIVER_RUN != rba_IoExtFscHlfBr_Prv_stDriver_en)
    {
        /* Report wrong driver state error                                                                            */
        RBA_IOEXTFSCHLFBR_REPORTERROR(RBA_IOEXTFSCHLFBR_SERVICE_ID_GETSTATE,
                                      RBA_IOEXTFSCHLFBR_ERROR_ID_DRIVER_STATE);
    }
    /* Check of first parameter                                                                                       */
    else if ((RBA_IOEXTFSCHLFBR_NUM_SIGHLFBR <= idSignal_u16) ||
             (rba_IoExtFscHlfBr_SignalHlfBrInvalid == rba_IoExtFscHlfBr_Prv_PbConfig_pcst->xPbIdxSignal_cpcau16[idSignal_u16]))
    {
        /* Report invalid signal id error                                                                             */
        RBA_IOEXTFSCHLFBR_REPORTERROR(RBA_IOEXTFSCHLFBR_SERVICE_ID_GETSTATE,
                                      RBA_IOEXTFSCHLFBR_ERROR_ID_PARA_NR1);
    }
    /* Check of second parameter                                                                                      */
    else if (NULL_PTR == stSignal_pu8)
    {
        /* Report invalid parameter range error                                                                       */
        RBA_IOEXTFSCHLFBR_REPORTERROR(RBA_IOEXTFSCHLFBR_SERVICE_ID_GETSTATE,
                                      RBA_IOEXTFSCHLFBR_ERROR_ID_PARA_NR2);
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
        SchM_Enter_rba_IoExtFscHlfBr_SyncLocal();
        for (cntHlfBr_qu8 = 0; cntHlfBr_qu8 < xSig_pcst->nrHalfBridge_cu8; cntHlfBr_qu8++)
        {
            uint32 idxHlfBr_u32 = xSigBaseIdx_u16 + cntHlfBr_qu8;
            /* Check if current half bridge is switched on                                                            */
            if (0x8000u != rba_IoExtFscHlfBr_xHlfBrInfo_ast[idxHlfBr_u32].ratDutyDH_u16)
            {
                /* Current half bridge switched on - set signal status to on, check of other                          */
                /* half bridges can be aborted                                                                        */
                stDis_u8 = STD_ON;
                break;
            }
        }
        SchM_Exit_rba_IoExtFscHlfBr_SyncLocal();

        /* Write result to user buffer                                                                                */
        *stSignal_pu8 = stDis_u8;

        /* No errors - set return value to E_OK                                                                       */
        xRetVal_uo = E_OK;
    }

    return  xRetVal_uo;
}

#define  RBA_IOEXTFSCHLFBR_STOP_SEC_CODE
#include RBA_IOEXTFSCHLFBR_MEMMAP_H

#endif /* RBA_IOEXTFSCHLFBR_CFG_MODULE_ACTIVE */
