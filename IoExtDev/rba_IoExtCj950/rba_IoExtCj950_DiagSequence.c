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
 *************************************************************************
</RBHead>*/

/*
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/
#include "rba_IoExtCj950_Prv.h"

#if (RBA_IOEXTCJ950_CFG_MODULE_ACTIVE == STD_ON)

#if (RBA_IOEXTCJ950_CFG_PVMT_API == STD_ON)
#define  RBA_IOEXTCJ950_START_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCJ950_MEMMAP_H

rba_IoExtCj950_MscMirror_tst rba_IoExtCj950_MscMirror_ast[RBA_IOEXTCJ950_MAX_DEVICES];

#define  RBA_IOEXTCJ950_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCJ950_MEMMAP_H
#endif /* end of #if (RBA_IOEXTCJ950_CFG_PVMT_API == STD_ON) */
/*
**********************************************************************************************************************
* Code
**********************************************************************************************************************
*/
#define  RBA_IOEXTCJ950_START_SEC_CODE
#include RBA_IOEXTCJ950_MEMMAP_H

/**
 ******************************************************************************************************************
 *    rba_IoExtCj950_Prv_EvalDiagSequence
 *
 *    This function evaluates the power stage diagnosis data for each chip
 *
 *    Parameters : uint8 numchip_u8
 *    Return Value : void
 *
 *******************************************************************************************************************
 */
void rba_IoExtCj950_Prv_EvalDiagSequence(uint8 numChips_u8)
{
    const rba_IoExtCj950_MscCmdCnt_tst * xMscCmdCnt_pcast;
    rba_IoExtCj950_DiagStage_tst *xDiagStage_past;
    uint8 *diagReg12345_pu8;
    uint8 *diagReg67_pu8;
    uint8 xChipInfo_u8 = 0u;
    uint8 xStageError_u8;
    uint8 xStageTested_u8;
    uint8 xPwrStgErr_u8;
    uint8 xPwrStgNumber_u8;
    uint8 pwrStgCntr_u8;
    uint8 idxPwrStage_u8;
    uint8 xIdSignal_u8;
    uint8 xChipNumber_u8;
    uint8 xChipBaseStg_u8 = 0u;
    rba_Msc_xCmdResult_ten xCmdResultRdDiag_en;
    rba_Msc_xCmdResult_ten xCmdResultRdDiag67_en;


    xChipInfo_u8 = rba_IoExtCj950_Prv_VarChipInfo_ast[numChips_u8].chipErrorInfo_u8;
    xMscCmdCnt_pcast = &rba_IoExtCj950_MscCmdCnt_cast[numChips_u8];
    /* first check if diagnosis register 1,2,3,4,5,6,7 sequenze received                             */
    /*MISRA RULE 12.4 VIOLATION: Based on Rule 1-4D from coding guideline document, the function in the
     * right hand operator has no direct side effects on CJ950 driver variables. Hence this usage in
     * this context is allowed and not critical.*/
    if((E_OK == rba_IoExtCj950_Prv_CmdErr_Analysis(xMscCmdCnt_pcast->xMscCmd_RdDiag_uo, &xCmdResultRdDiag_en))
    && (E_OK == rba_IoExtCj950_Prv_CmdErr_Analysis(xMscCmdCnt_pcast->xMscCmd_ReadDiagReg67_uo, &xCmdResultRdDiag67_en))
    && (E_OK == rba_Msc_GetUsBuf (xMscCmdCnt_pcast->xMscCmd_RdDiag_uo, &diagReg12345_pu8))
    && (E_OK == rba_Msc_GetUsBuf (xMscCmdCnt_pcast->xMscCmd_ReadDiagReg67_uo, &diagReg67_pu8))
    && ((rba_IoExtCj950_Prv_VarChipInfo_ast[numChips_u8].xQueueErrorFlags_u8 & RBA_IOEXTCJ950_SEND_DIAG_SEQ_FAIL_MASK)
                                                                                                              == 0u))
    {
        if((xCmdResultRdDiag_en == rba_Msc_CmdOk_e) && (xCmdResultRdDiag67_en == rba_Msc_CmdOk_e))
        {
            SchM_Enter_rba_IoExtCj950_GlobalVariables();                //Lock
            // Clear communication error
            xChipInfo_u8 &= (uint8)~RBA_IOEXTCJ950_CHIPERROR_COM;

            // Clear Pending flag
            rba_IoExtCj950_Prv_VarChipInfo_ast[numChips_u8].xQueueErrorFlags_u8
                                                                    &= (uint8)~RBA_IOEXTCJ950_SEND_DIAG_SEQ_PEND_MASK;
            // Clear the pending counter
            rba_IoExtCj950_Prv_VarChipInfo_ast[numChips_u8].xPendingCntr_u8 = 0u;
            SchM_Exit_rba_IoExtCj950_GlobalVariables();                // UnLock

            /* evaluate the chip errors inside the received data                                  */
            /* update Central Error flag                                                          */
            if ((diagReg67_pu8[RBA_IOEXTCJ950_IDX_DIAG_REG6] & RBA_IOEXTCJ950_DIAREG6_CEF) == 0u)
            {
                xChipInfo_u8 |= RBA_IOEXTCJ950_CHIPERROR_CEF;                         /* set error        */
            }
            else
            {
                xChipInfo_u8 &= (uint8)~RBA_IOEXTCJ950_CHIPERROR_CEF;                 /* clear error      */
            }

            /* update central Overtemperature                                                     */
            if ((diagReg67_pu8[RBA_IOEXTCJ950_IDX_DIAG_REG6] & RBA_IOEXTCJ950_DIAREG6_COT) == 0u)
            {
                xChipInfo_u8 |= RBA_IOEXTCJ950_CHIPERROR_COT;                         /* set error        */
            }
            else
            {
                xChipInfo_u8 &= (uint8)~RBA_IOEXTCJ950_CHIPERROR_COT;                 /* clear error      */
            }

#if (RBA_IOEXTCJ950_CFG_PVMT_API == STD_ON)
            SchM_Enter_rba_IoExtCj950_GlobalVariables();                // Lock
            /* Store the received DIAREG6 data into PVMT Mirror Buffer */
            rba_IoExtCj950_MscMirror_ast[numChips_u8].diaReg6_u8 = diagReg67_pu8[RBA_IOEXTCJ950_IDX_DIAG_REG6];
            /* Store the received DIAREG7 data into PVMT Mirror Buffer */
            rba_IoExtCj950_MscMirror_ast[numChips_u8].diaReg7_u8 = diagReg67_pu8[RBA_IOEXTCJ950_IDX_DIAG_REG7];
            /* Set the PVMT Mirror valid bit for DIAREG6&7 */
            rba_IoExtCj950_MscMirror_ast[numChips_u8].xPvmtMirrorStatus_u8 |= (uint8)RBA_IOEXTCJ950_PVMT_MIRRSTS_DIAREG;
            SchM_Exit_rba_IoExtCj950_GlobalVariables();                // UnLock
#endif /* end of #if (RBA_IOEXTCJ950_CFG_PVMT_API == STD_ON) */

#if (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON)
            /* Check Reverse current detected                                                     */
            if((diagReg12345_pu8[RBA_IOEXTCJ950_IDX_DIAG_REG5] & RBA_IOEXTCJ950_DIAREG5_RVD) != 0u)
            {
                /* evaluate and update powerstage errors (for all 18 powerstages) for the chip             */
                for (pwrStgCntr_u8 = 0; pwrStgCntr_u8 < RBA_IOEXTCJ950_NUMPWRSTG; pwrStgCntr_u8++)
                {
                    xStageError_u8 = 0;
                    xStageTested_u8 = 0;
                    /* Get the power stage array index */
                    idxPwrStage_u8 = ((numChips_u8 * RBA_IOEXTCJ950_NUMPWRSTG) + pwrStgCntr_u8);
                    xDiagStage_past = &rba_IoExtCj950_Prv_DiagStage_ast[idxPwrStage_u8];
                    xPwrStgErr_u8 = (diagReg12345_pu8[pwrStgCntr_u8 >> RBA_IOEXTCJ950_DIAREG_SEL_SHIFT] >>
                         (uint8)((pwrStgCntr_u8 & RBA_IOEXTCJ950_OUTDIAG_SEL_MSK) << RBA_IOEXTCJ950_OUTDIAG_SEL_SHIFT))
                                    & RBA_IOEXTCJ950_PS_ERR_MSK;

                    switch (xPwrStgErr_u8)
                    {
                        case RBA_IOEXTCJ950_DIAx_STG:
                        {
                            xStageError_u8  |=  RBA_IOEXTCJ950_STAGEERROR_STG;
                            xStageTested_u8 |=  RBA_IOEXTCJ950_TESTEDFLAG_STG;
                        }
                        break;
                        case RBA_IOEXTCJ950_DIAx_STB:
                        {
                            xStageError_u8  |=  RBA_IOEXTCJ950_STAGEERROR_STB;
                            xStageTested_u8 |=  RBA_IOEXTCJ950_TESTEDFLAG_STB;
                            if((diagReg67_pu8[RBA_IOEXTCJ950_IDX_DIAG_REG6] & RBA_IOEXTCJ950_DIAREG6_COT) == 0u)
                            {
                                xStageError_u8  |=  RBA_IOEXTCJ950_STAGEERROR_OVT;
                                xStageTested_u8 |=  RBA_IOEXTCJ950_TESTEDFLAG_OVT;
                            }
                        }
                        break;
                        case RBA_IOEXTCJ950_DIAx_OPL:
                        {
                            /* If OL diag current is disabled and OL error present then report SCG */
                            if(xDiagStage_past->isOlDiagnosisDisabled_b)
                            {
                                xStageError_u8  |=  RBA_IOEXTCJ950_STAGEERROR_STG;
                                xStageTested_u8 |=  RBA_IOEXTCJ950_TESTEDFLAG_STG;
                            }
                            else
                            {
                                xStageError_u8  |=  RBA_IOEXTCJ950_STAGEERROR_OPL;
                                xStageTested_u8 |=  RBA_IOEXTCJ950_TESTEDFLAG_OPL;
                            }
                        }
                        break;
                        default:
                        break;
                    }/* end of switch (xPwrStgErr_u8) */
#ifdef rba_IoExtLib_Dev_Cj950
                    /* Check if Ext lib signal exists for this power stage */
                    if(RBA_IOEXTLIB_UNDEFINED_SIGNAL != xDiagStage_past->idxExtLibSig_u16)
                    {
                        xStageTested_u8 |= rba_IoExtLib_TstdFlg_ReadFlags(rba_IoExtLib_Dev_Cj950,
                                            xDiagStage_past->idxExtLibSig_u16);
                        /* If OL diag current is disabled and OL Testedflag is present then clear the OL testedflag */
                        if(((xStageTested_u8 & RBA_IOEXTCJ950_TESTEDFLAG_OPL) == RBA_IOEXTCJ950_TESTEDFLAG_OPL)
                        && (xDiagStage_past->isOlDiagnosisDisabled_b))
                        {
                            xStageTested_u8 &= (uint8)~RBA_IOEXTCJ950_TESTEDFLAG_OPL;
                        }
                    }
#endif // end of #ifdef rba_IoExtLib_Dev_CJ950

                    /* set new indication for stageerrors */
                    xStageError_u8 |=(uint8)RBA_IOEXTCJ950_STAGEERROR_NEW;

                    SchM_Enter_rba_IoExtCj950_GlobalVariables();                // Lock
                    xDiagStage_past->xStageError_u8 |= xStageError_u8;
                    xDiagStage_past->xStageTested_u8 |= xStageTested_u8;
                    SchM_Exit_rba_IoExtCj950_GlobalVariables();                 // unlock
                } /*end of for (pwrStgCntr_u8 = 0; pwrStgCntr_u8 < RBA_IOEXTCJ950_NUMPWRSTG; pwrStgCntr_u8++)*/

                /* Signal ID for which testpulses are generated*/
                xIdSignal_u8 = rba_IoExtCj950_Prv_GlobalTstPulse_st.xServedSignalId_u8;
                if(xIdSignal_u8 != RBA_IOEXTCJ950_INVALID_SERVED_SIG_ID)
                {
                    /*  fetch the testpulse served Chip number  */
                    xChipNumber_u8 = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[xIdSignal_u8].chipNum_u8;
                    xChipNumber_u8 --;
                    /* Check the requested chip number is same as test pulse served Chip number to update Stage flags */
                    if(xChipNumber_u8 == numChips_u8)
                    {
                        /*  fetch the testpulse served PowerStage number  */
                        xPwrStgNumber_u8 =
                                       rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[xIdSignal_u8].pwrStgNum_u8;
                        xPwrStgNumber_u8 --;
                        /* Get the power stage array index */
                        idxPwrStage_u8 = ((xChipNumber_u8 * RBA_IOEXTCJ950_NUMPWRSTG)+ xPwrStgNumber_u8);
                        xDiagStage_past = &rba_IoExtCj950_Prv_DiagStage_ast[idxPwrStage_u8];
                        // Lock
                        SchM_Enter_rba_IoExtCj950_GlobalVariables();
                        if ((xDiagStage_past->xStageFlags_u8 & RBA_IOEXTCJ950_STAGEFLAG_DIARUN) != 0u)
                        {
                            /* Clear DIARUN and Abort Flag */
                            xDiagStage_past->xStageFlags_u8 &= (uint8)~(RBA_IOEXTCJ950_STAGEFLAG_DIARUN |
                                                                        RBA_IOEXTCJ950_STAGEFLAG_ABORT);
                            xDiagStage_past->xStageFlags_u8 |= RBA_IOEXTCJ950_STAGEFLAG_FIN;
                            xDiagStage_past->xStageTested_u8 |= RBA_IOEXTCJ950_TESTEDFLAG_MASK;
                            rba_IoExtCj950_Prv_GlobalTstPulse_st.xServedSignalId_u8
                                                                            = RBA_IOEXTCJ950_INVALID_SERVED_SIG_ID;
                            /* If OL diag current is disabled and OL Testedflag is present then clear OL testedflag*/
                            if(xDiagStage_past->isOlDiagnosisDisabled_b)
                            {
                                xDiagStage_past->xStageTested_u8 &= (uint8)~RBA_IOEXTCJ950_TESTEDFLAG_OPL;
                            }

                       } /* end of if ((xDiagStage_past->xStageFlags_u8 & RBA_IOEXTCJ950_STAGEFLAG_DIARUN) != 0) */
                       // unlock
                       SchM_Exit_rba_IoExtCj950_GlobalVariables();
                    } /* end of if(xChipNumber_u8 == numChips_u8) */
                }
            } /* end of if((diagReg123456_pu8[RBA_IOEXTCJ950_IDX_DIAG_REG5] & RBA_IOEXTCJ950_DIAREG5_RVD) != 0) */
            else
            {
               /*  if RVD bit set, then discard the diagnosis data and ignore the tested flags (diagnosis is not valid)*/
               // Set communication error
               xChipInfo_u8 |= RBA_IOEXTCJ950_CHIPERROR_COM;
               /* Iterate for powerstages to clear tested flag information and update new stage error bits*/
               xChipBaseStg_u8 = numChips_u8 * RBA_IOEXTCJ950_NUMPWRSTG;
               for (pwrStgCntr_u8 = 0; pwrStgCntr_u8 < RBA_IOEXTCJ950_NUMPWRSTG; pwrStgCntr_u8++)
               {
                   idxPwrStage_u8 = xChipBaseStg_u8 + pwrStgCntr_u8;
#ifdef rba_IoExtLib_Dev_Cj950
                   /* Check if Ext lib signal exists for this power stage */
                   if(RBA_IOEXTLIB_UNDEFINED_SIGNAL
                                                  != rba_IoExtCj950_Prv_DiagStage_ast[idxPwrStage_u8].idxExtLibSig_u16)
                   {
                       (void)rba_IoExtLib_TstdFlg_ReadFlags(rba_IoExtLib_Dev_Cj950,
                                               rba_IoExtCj950_Prv_DiagStage_ast[idxPwrStage_u8].idxExtLibSig_u16);
                   }
#endif // end of #ifdef rba_IoExtLib_Dev_CJ950
                   /*Set new indication for stage errors*/
                   SchM_Enter_rba_IoExtCj950_GlobalVariables();
                   rba_IoExtCj950_Prv_DiagStage_ast[idxPwrStage_u8].xStageError_u8
                                                                           |= (uint8)RBA_IOEXTCJ950_STAGEERROR_NEW;
                   SchM_Exit_rba_IoExtCj950_GlobalVariables();
               }
            }
#else      /* else of #if (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON)*/
            (void) xDiagStage_past;
            (void) xStageError_u8;
            (void) xStageTested_u8;
            (void) xPwrStgErr_u8;
            (void) xPwrStgNumber_u8;
            (void) pwrStgCntr_u8;
            (void) idxPwrStage_u8;
            (void) xIdSignal_u8;
            (void) xChipNumber_u8;
            (void) xCmdResultRdDiag_en;
            (void) xCmdResultRdDiag67_en;
#endif      /* end of #if (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON)*/
        }/* end of if(xCmdResult_en != rba_Msc_CmdPending_e)*/
        else
        {
            if((xCmdResultRdDiag_en == rba_Msc_CmdPending_e) || (xCmdResultRdDiag67_en == rba_Msc_CmdPending_e))
            {
                SchM_Enter_rba_IoExtCj950_GlobalVariables(); // Lock
                // Set the Pending flag
                rba_IoExtCj950_Prv_VarChipInfo_ast[numChips_u8].xQueueErrorFlags_u8
                                                                     |= (uint8)RBA_IOEXTCJ950_SEND_DIAG_SEQ_PEND_MASK;
                // Increment the pending counter
                rba_IoExtCj950_Prv_VarChipInfo_ast[numChips_u8].xPendingCntr_u8++;
                SchM_Exit_rba_IoExtCj950_GlobalVariables();
            }
            // Check for a maximum of three pending Rasters and Set COM error for pending beyond three
            if((rba_IoExtCj950_Prv_VarChipInfo_ast[numChips_u8].xPendingCntr_u8 >= RBA_IOEXTCJ950_COM_PEND_CTR_LIMIT)
              || (xCmdResultRdDiag_en == rba_Msc_CmdFailed_e) || (xCmdResultRdDiag_en == rba_Msc_CmdFailed_e))
            {
                SchM_Enter_rba_IoExtCj950_GlobalVariables(); // Lock
                // Clear Pending flag
                rba_IoExtCj950_Prv_VarChipInfo_ast[numChips_u8].xQueueErrorFlags_u8
                                                                     &= (uint8)~RBA_IOEXTCJ950_SEND_DIAG_SEQ_PEND_MASK;
                // Set Queue Error flag indicating reception failure
                rba_IoExtCj950_Prv_VarChipInfo_ast[numChips_u8].xQueueErrorFlags_u8
                                                                     |= (uint8)RBA_IOEXTCJ950_SEND_DIAG_SEQ_FAIL_MASK;
                // Clear the pending counter
                rba_IoExtCj950_Prv_VarChipInfo_ast[numChips_u8].xPendingCntr_u8 = 0u;
                SchM_Exit_rba_IoExtCj950_GlobalVariables();

                // Set communication error
                xChipInfo_u8 |= RBA_IOEXTCJ950_CHIPERROR_COM;
#if (RBA_IOEXTCJ950_CFG_PVMT_API == STD_ON)
                /* Clear the PVMT Mirror valid bit for DIAREG6&7 */
                SchM_Enter_rba_IoExtCj950_GlobalVariables(); // Lock
                rba_IoExtCj950_MscMirror_ast[numChips_u8].xPvmtMirrorStatus_u8
                                                                       &= (uint8)~RBA_IOEXTCJ950_PVMT_MIRRSTS_DIAREG;
                SchM_Exit_rba_IoExtCj950_GlobalVariables(); // Unlock
#endif /* end of #if (RBA_IOEXTCJ950_CFG_PVMT_API == STD_ON)*/
                /* Iterate for powerstages to clear tested flag information and update new stage error bits*/
                xChipBaseStg_u8 = numChips_u8 * RBA_IOEXTCJ950_NUMPWRSTG;
                /* Check if Ext lib signal exists for this power stage */
                for (pwrStgCntr_u8 = 0; pwrStgCntr_u8 < RBA_IOEXTCJ950_NUMPWRSTG; pwrStgCntr_u8++)
                {
                    idxPwrStage_u8 = xChipBaseStg_u8 + pwrStgCntr_u8;
#if (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON)
#ifdef rba_IoExtLib_Dev_Cj950
                    /* Check if Ext lib signal exists for this power stage */
                    if(RBA_IOEXTLIB_UNDEFINED_SIGNAL
                                                != rba_IoExtCj950_Prv_DiagStage_ast[idxPwrStage_u8].idxExtLibSig_u16)
                    {
                        (void)rba_IoExtLib_TstdFlg_ReadFlags(rba_IoExtLib_Dev_Cj950,
                                                rba_IoExtCj950_Prv_DiagStage_ast[idxPwrStage_u8].idxExtLibSig_u16);
                    }
#endif// end of #ifdef rba_IoExtLib_Dev_CJ950
                    /*Set new indication for stage errors*/
                    SchM_Enter_rba_IoExtCj950_GlobalVariables();
                    rba_IoExtCj950_Prv_DiagStage_ast[idxPwrStage_u8].xStageError_u8
                                                                               |= (uint8)RBA_IOEXTCJ950_STAGEERROR_NEW;
                    SchM_Exit_rba_IoExtCj950_GlobalVariables();
#endif /* end of #if (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON)*/
                }
            }
        }/* end of else part of if(xCmdResult_en != rba_Msc_CmdPending_e)*/
    } /* end of Diagnosis register analysis */
    else
    {
        // Set communication error
        xChipInfo_u8 |= RBA_IOEXTCJ950_CHIPERROR_COM;
#if (RBA_IOEXTCJ950_CFG_PVMT_API == STD_ON)
        /* Clear the PVMT Mirror valid bit for DIAREG6&7 */
        SchM_Enter_rba_IoExtCj950_GlobalVariables(); // Lock
        rba_IoExtCj950_MscMirror_ast[numChips_u8].xPvmtMirrorStatus_u8 &= (uint8)~RBA_IOEXTCJ950_PVMT_MIRRSTS_DIAREG;
        SchM_Exit_rba_IoExtCj950_GlobalVariables(); // Unlock
#endif /* end of #if (RBA_IOEXTCJ950_CFG_PVMT_API == STD_ON)*/
    }
    /* set new indication for chiperrors */
    xChipInfo_u8 |= (uint8)RBA_IOEXTCJ950_CHIPERROR_NEW;

    SchM_Enter_rba_IoExtCj950_GlobalVariables(); // Lock
    rba_IoExtCj950_Prv_VarChipInfo_ast[numChips_u8].chipErrorInfo_u8 = xChipInfo_u8;
    SchM_Exit_rba_IoExtCj950_GlobalVariables(); // Unlock
}

/**
 ******************************************************************************************************************
 *    rba_IoExtCj950_Prv_EvalConreg4Sequence
 *
 *    This function evaluates the PVMT Config Data for each chip and
 *    also sends the RD_CONREG4 sequence to read the PVMT Config Data information from each chip
 *
 *    Parameters : uint8 numchip_u8
 *    Return Value : void
 *
 *******************************************************************************************************************
 */
void rba_IoExtCj950_Prv_EvalConreg4Sequence(uint8 numChips_u8)
{
#if (RBA_IOEXTCJ950_CFG_PVMT_API == STD_ON)
    const rba_IoExtCj950_MscCmdCnt_tst * xMscCmdCnt_pcast;
    uint8 *conReg4_pu8;
    /* To validate communication error */
    boolean xComError_b;

    xComError_b = FALSE;
    xMscCmdCnt_pcast = &rba_IoExtCj950_MscCmdCnt_cast[numChips_u8];
    /* first check if Config register 4 sequenze is received                             */
    /*MISRA RULE 12.4 VIOLATION: Based on Rule 1-4D from coding guideline document, the function in the
     * right hand operator has no direct side effects on CJ950 driver variables. Hence this usage in
     * this context is allowed and not critical.*/
    if((E_OK == rba_IoExtCj950_Prv_CmdErr_Analysis(xMscCmdCnt_pcast->xMscCmd_RdConfig4_uo, NULL_PTR))
    && (E_OK == rba_Msc_GetUsBuf (xMscCmdCnt_pcast->xMscCmd_RdConfig4_uo, &conReg4_pu8))
    && ((rba_IoExtCj950_Prv_VarChipInfo_ast[numChips_u8].xQueueErrorFlags_u8 & RBA_IOEXTCJ950_SEND_RDCONREG4_STS_MASK)
                                                                                                             == 0u))
    {
        SchM_Enter_rba_IoExtCj950_GlobalVariables();                // Lock
        /* Store received CONREG4 data into PVMT Mirror Buffer */
        rba_IoExtCj950_MscMirror_ast[numChips_u8].conReg4_u8 = conReg4_pu8[RBA_IOEXTCJ950_IDX_UPSTREAM1];
        /* Set the PVMT Mirror valid bit for CONREG4 */
        rba_IoExtCj950_MscMirror_ast[numChips_u8].xPvmtMirrorStatus_u8 |= (uint8)RBA_IOEXTCJ950_PVMT_MIRRSTS_CONREG;
        SchM_Exit_rba_IoExtCj950_GlobalVariables();                // UnLock
    }
    else
    {
        /* MSC read failed */
        xComError_b = TRUE;
        /* Clear the PVMT Mirror valid bit for CONREG4 */
        SchM_Enter_rba_IoExtCj950_GlobalVariables();                // Lock
        rba_IoExtCj950_MscMirror_ast[numChips_u8].xPvmtMirrorStatus_u8 &= (uint8)~RBA_IOEXTCJ950_PVMT_MIRRSTS_CONREG;
        SchM_Exit_rba_IoExtCj950_GlobalVariables();                // UnLock
        /* Clearing the Queue / Com error flag to be ready to get updated if there is any error in the next proc*/
        rba_IoExtCj950_Prv_VarChipInfo_ast[numChips_u8].xQueueErrorFlags_u8 &=
                                                                        (uint8)~RBA_IOEXTCJ950_SEND_RDCONREG4_STS_MASK;
    }

    /* Read back the PVMT Operation Mode and ABE Status periodically,
     * To report to PVMT GET interfaces incase Monitoring is switched off */
    if(E_OK != rba_Msc_Transmit(xMscCmdCnt_pcast->xMscCmd_RdConfig4_uo))
    {
        /* Sending failed, Set communication error */
        xComError_b = TRUE;
        /* Setting the Queue/ Com error flag in case of communication error or not accepted in queue */
        rba_IoExtCj950_Prv_VarChipInfo_ast[numChips_u8].xQueueErrorFlags_u8 |=
                                                                        (uint8)RBA_IOEXTCJ950_SEND_RDCONREG4_STS_MASK;
    }

    if(TRUE == xComError_b)
    {
        SchM_Enter_rba_IoExtCj950_GlobalVariables(); // Lock
        rba_IoExtCj950_Prv_VarChipInfo_ast[numChips_u8].chipErrorInfo_u8 |= RBA_IOEXTCJ950_CHIPERROR_COM;
        SchM_Exit_rba_IoExtCj950_GlobalVariables(); // Unlock
    }
#else /* else part of #if (RBA_IOEXTCJ950_CFG_PVMT_API == STD_ON) */
    (void)numChips_u8;
#endif /* end of #if (RBA_IOEXTCJ950_CFG_PVMT_API == STD_ON) */
}
/**
 ******************************************************************************************************************
 *    rba_IoExtCj950_Prv_SendDiagSequence
 *
 *    This function sends the diag sequence (RD_DATA) to read the diagnosis information from chip
 *
 *    Parameters : void
 *    Return Value : void
 *
 *******************************************************************************************************************
 */
void rba_IoExtCj950_Prv_SendDiagSequence(void)
{
    const rba_IoExtCj950_MscCmdCnt_tst * xMscCmdCnt_pcast;
    rba_IoExtCj950_DiagStage_tst *xDiagStage_past;
    uint8 xMaxChips_u8;
    uint8 idxChip_u8;
    uint8 xPwrStgNumber_u8;
    uint8 idxPwrStage_u8;
    uint8 xIdSignal_u8;
    uint8 xChipNumber_u8;
    Std_ReturnType retVal_uo;

    /* fetch the Total number of chips in the selected configuration set */
    xMaxChips_u8 = rba_IoExtCj950_Prv_PbConfig_pcst->numChips_u8;
    for(idxChip_u8 = 0; idxChip_u8 < xMaxChips_u8; idxChip_u8++)
    {
        retVal_uo = E_OK;
        /* Check if the previous transmission is already pending and do not request new diagnosis sequence*/
        if((rba_IoExtCj950_Prv_VarChipInfo_ast[idxChip_u8].xQueueErrorFlags_u8
                                                               & (uint8)RBA_IOEXTCJ950_SEND_DIAG_SEQ_PEND_MASK) == 0u)
        {
            xMscCmdCnt_pcast = &rba_IoExtCj950_MscCmdCnt_cast[idxChip_u8];
            /* Request the Diagnosis data for powerstages*/
            if(E_OK != rba_Msc_Transmit(xMscCmdCnt_pcast->xMscCmd_ReadDiagReg67_uo))
            {
                retVal_uo = E_NOT_OK;
            }
            if(E_OK != rba_Msc_Transmit(xMscCmdCnt_pcast->xMscCmd_RdDiag_uo))
            {
                retVal_uo = E_NOT_OK;
            }
            if(E_OK == retVal_uo)
            {
#if (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON)
                /* Fetch the Signal ID for which testpulses to be generated*/
                xIdSignal_u8 = rba_IoExtCj950_Prv_GlobalTstPulse_st.xServedSignalId_u8;
                if(xIdSignal_u8 != RBA_IOEXTCJ950_INVALID_SERVED_SIG_ID)
                {
                    /*  fetch the testpulse served Chip number  */
                    xChipNumber_u8 = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[xIdSignal_u8].chipNum_u8;
                    xChipNumber_u8 --;
                    /* Check the requested chip number is same as test pulse served Chip number to update Stage flags */
                    if(xChipNumber_u8 == idxChip_u8)
                    {
                        /*  fetch the testpulse served PowerStage number  */
                        xPwrStgNumber_u8 =
                                       rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[xIdSignal_u8].pwrStgNum_u8;
                        xPwrStgNumber_u8--;
                        /* Get the power stage array index */
                        idxPwrStage_u8 = ((idxChip_u8 * RBA_IOEXTCJ950_NUMPWRSTG)+ xPwrStgNumber_u8);
                        xDiagStage_past = &rba_IoExtCj950_Prv_DiagStage_ast[idxPwrStage_u8];
                        /* check request flag  */
                        if((xDiagStage_past->xStageFlags_u8 & RBA_IOEXTCJ950_STAGEFLAG_DIAREQ)!= 0u)
                        {
                            SchM_Enter_rba_IoExtCj950_GlobalVariables();
                            xDiagStage_past->xStageFlags_u8 &= (uint8)~RBA_IOEXTCJ950_STAGEFLAG_DIAREQ;
                            xDiagStage_past->xStageFlags_u8 |= RBA_IOEXTCJ950_STAGEFLAG_DIARUN;
                            SchM_Exit_rba_IoExtCj950_GlobalVariables();
                        }
                    } /* end of if(xChipNumber_u8 == idxChip_u8)*/
                }
#else      /* else of #if (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON)*/
                (void)xDiagStage_past;
                (void)xPwrStgNumber_u8;
                (void)idxPwrStage_u8;
                (void)xIdSignal_u8;
                (void)xChipNumber_u8;
#endif      /* end of #if (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON)*/
            }
            else
            {
                /* Setting the Queue/ Com error flag in case of communication error or not accepted in queue */
                rba_IoExtCj950_Prv_VarChipInfo_ast[idxChip_u8].xQueueErrorFlags_u8 |=
                                                                         (uint8)RBA_IOEXTCJ950_SEND_DIAG_SEQ_FAIL_MASK;
#if (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON)
                /* Fetch the Signal ID for which testpulses to be generated*/
                xIdSignal_u8 = rba_IoExtCj950_Prv_GlobalTstPulse_st.xServedSignalId_u8;
                if(xIdSignal_u8 != RBA_IOEXTCJ950_INVALID_SERVED_SIG_ID)
                {
                    /*  fetch the testpulse served Chip number  */
                    xChipNumber_u8 = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[xIdSignal_u8].chipNum_u8;
                    xChipNumber_u8 --;
                    /* Check the requested chip number is same as test pulse served Chip number to update Stage flags */
                    if(xChipNumber_u8 == idxChip_u8)
                    {
                        /*  fetch the testpulse served PowerStage number  */
                        xPwrStgNumber_u8 =
                                       rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[xIdSignal_u8].pwrStgNum_u8;
                        xPwrStgNumber_u8--;
                        /* Get the power stage array index */
                        idxPwrStage_u8 = ((idxChip_u8 * RBA_IOEXTCJ950_NUMPWRSTG)+ xPwrStgNumber_u8);
                        xDiagStage_past = &rba_IoExtCj950_Prv_DiagStage_ast[idxPwrStage_u8];
                        /* Clear DIAREQ,DIARUN,RUN flag if MSC command is not accepted in the queue */
                        if((xDiagStage_past->xStageFlags_u8 & RBA_IOEXTCJ950_STAGEFLAG_DIAREQ)!= 0u)
                        {
                            SchM_Enter_rba_IoExtCj950_GlobalVariables();
                            xDiagStage_past->xStageFlags_u8 &= (uint8)~(RBA_IOEXTCJ950_STAGEFLAG_DIAREQ |
                                                                        RBA_IOEXTCJ950_STAGEFLAG_DIARUN |
                                                                        RBA_IOEXTCJ950_STAGEFLAG_RUN);
                            /* Set Abort flag */
                            xDiagStage_past->xStageFlags_u8 |= RBA_IOEXTCJ950_STAGEFLAG_ABORT;
                            rba_IoExtCj950_Prv_GlobalTstPulse_st.xServedSignalId_u8 =
                                                                                RBA_IOEXTCJ950_INVALID_SERVED_SIG_ID;
                            SchM_Exit_rba_IoExtCj950_GlobalVariables();
                        }
                    } /* end of if(xChipNumber_u8 == idxChip_u8)*/
                }
#else      /* else of #if (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON)*/
                (void)xDiagStage_past;
                (void)xPwrStgNumber_u8;
                (void)idxPwrStage_u8;
                (void)xIdSignal_u8;
                (void)xChipNumber_u8;
#endif      /* end of #if (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON)*/
            }
        }/* end of if(rba_IoExtCj950_Prv_VarChipInfo_ast[idxChip_u8].xQueueErrorFlags_u8.... */
    } /* end of for(idxChip_u8 = 0; idxChip_u8 < xMaxChips_u8; idxChip_u8++)*/
}

/**
 ******************************************************************************************************************
 *    rba_IoExtCj950_Prv_CmdErr_Analysis
 *
 *    This checks for MSC error for the requested command
 *
 *    Parameters : uint32 mscRdCmd_u32 :MSC command Index
 *                 rba_Msc_xCmdResult_ten *cmdResult_en :Pointer to the Status of the command. Pass NULL_PTR if not
 *                                                       necessary
 *
 *    Return Value : Std_ReturnType
 *                    E_NOT_OK : No MSC communication Error
 *                  E_OK : MSC communication error
 *
 *******************************************************************************************************************
 */
Std_ReturnType rba_IoExtCj950_Prv_CmdErr_Analysis(rba_Msc_idxCmd_tuo mscRdCmd_uo, rba_Msc_xCmdResult_ten *cmdResult_en)
{
    Std_ReturnType mscGetCmd_ret_uo;
    Std_ReturnType ret_uo;
    rba_Msc_xCmdResult_ten xRdCmdResult_en;
    ret_uo = E_NOT_OK;

    mscGetCmd_ret_uo = rba_Msc_GetCmdResult(mscRdCmd_uo,&xRdCmdResult_en);
    /* check whether command is successful */
    if ((mscGetCmd_ret_uo == E_OK) && ((xRdCmdResult_en == rba_Msc_CmdOk_e)||(xRdCmdResult_en == rba_Msc_CmdPending_e)
                                      ||(xRdCmdResult_en == rba_Msc_CmdFailed_e)))
    {
        if((xRdCmdResult_en == rba_Msc_CmdOk_e) && (cmdResult_en == NULL_PTR))
        {
            ret_uo = E_OK;
        }
        else if(cmdResult_en != NULL_PTR)
        {
            ret_uo = E_OK;
            *cmdResult_en = xRdCmdResult_en;
        }
        else
        {
            ret_uo = E_NOT_OK;
        }
    }
    return ret_uo;
}
/**
 ******************************************************************************************************************
 *    rba_IoExtCj950_Prv_TstdFlag_MeasurementStart
 *
 *    This function is called from Msc diagnosis call back function to notify ExtLib to start measurements.
 *
 *    uint8 xChipNum_u8 : chip number
 *
 *    Return Value : void
 *
 *******************************************************************************************************************
 */
void rba_IoExtCj950_Prv_TstdFlag_MeasurementStart(uint8 xChipNum_u8)
{
    uint16 extLibDevIdx_u16;
    /* Get the extlib device index */
    extLibDevIdx_u16 = rba_IoExtCj950_Prv_PbConfig_pcst->ExtLibDeviceIds_pcast[xChipNum_u8 - 1].idxExtLibDevice_u16;
    /* Check if ExtLib device Id is valid */
    if(RBA_IOEXTCJ950_NO_TSTDFLG_SIGNAL != extLibDevIdx_u16)
    {
#ifdef rba_IoExtLib_Dev_Cj950
        (void)rba_IoExtLib_TstdFlg_MeasurementStart( rba_IoExtLib_Dev_Cj950,extLibDevIdx_u16);
#endif
    }
}

#define  RBA_IOEXTCJ950_STOP_SEC_CODE
#include RBA_IOEXTCJ950_MEMMAP_H

#endif

