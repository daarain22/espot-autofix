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

/*
**********************************************************************************************************************
* Code
**********************************************************************************************************************
*/


#define  RBA_IOEXTCJ950_START_SEC_CODE
#include RBA_IOEXTCJ950_MEMMAP_H
/*
 ***************************************************************************************************
 * \rba_IoExtCJ950_Ini
 * \Initialise all configured devices.
 *
 * This function configures the config register via MSC,
 *
 * void
 ***************************************************************************************************
 */
void rba_IoExtCj950_Ini(void)
{
    const rba_IoExtCj950_MscCmdCnt_tst * xMscCmdCnt_pcast;
    const rba_IoExtCj950_ConfigReg_tst* configReg_pcast;
    uint8 *conReg1234_pu8;
#if (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON)
    uint32 xParalleStageInfo_u32;
#endif
    uint16 xWrOut1516_ConregVal_u16;
#if (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON)
    uint8 xPwrStgNumber_u8;
    uint8 Idx_Powerstage_u8;
    uint8 Idx_Signal_u8;
    uint8 xChipNumber_u8;
    uint8 pwrStgCntr_u8;
#endif
    uint8 idxChip_u8;
    Std_ReturnType retVal_uo = E_OK;

    /* check whether driver is initialized */
    if (rba_IoExtCj950_Prv_PbConfig_pcst != NULL_PTR)
    {
        for (idxChip_u8 = RBA_IOEXTCJ950_VALUE_ZERO;
             idxChip_u8 < rba_IoExtCj950_Prv_PbConfig_pcst->numChips_u8;
             idxChip_u8++)
        {
            configReg_pcast = &rba_IoExtCj950_Prv_PbConfig_pcst->ConfigReg_pcst[idxChip_u8];
            xMscCmdCnt_pcast= &rba_IoExtCj950_MscCmdCnt_cast[idxChip_u8];

            if(TRUE == rba_Reset_SoftResetDetected())
            {
                xWrOut1516_ConregVal_u16 =
                        (uint16)(configReg_pcast->xMscKeepStateConReg1516_uo <<RBA_IOEXTCJ950_DATA_OFFSET) |
                                           (RBA_IOEXTCJ950_WR_OUT1516);
            }
            else
            {
                /* Write the initial configuraion value into WR_OUT1516 register incase of init */
                xWrOut1516_ConregVal_u16 =
                        (uint16)(configReg_pcast->xMscInitConReg1516_uo <<RBA_IOEXTCJ950_DATA_OFFSET) |
                                           (RBA_IOEXTCJ950_WR_OUT1516);
            }
            /* update wr_out1516 value to know the state of out1516 */
            rba_IoExtCj950_Prv_VarChipInfo_ast[idxChip_u8].xWrOut1516State_uo = xWrOut1516_ConregVal_u16;
            /* Clearing the Queue/ Com error flags variable for the first time or when reset */
            rba_IoExtCj950_Prv_VarChipInfo_ast[idxChip_u8].xQueueErrorFlags_u8 = 0x00;
            /* Set Command */
            /*MISRA RULE 12.4 VIOLATION: Based on Rule 1-4D from coding guideline document, the function in the
             * right hand operator has no direct side effects on CJ950 driver variables. Hence this usage in
             * this context is allowed and not critical.*/
            if((E_OK == rba_Msc_SetCmdVal(xMscCmdCnt_pcast->xMscCmd_WrConReg1_uo,
                        (uint16)(configReg_pcast->xMscInitConReg1_uo <<
                              RBA_IOEXTCJ950_DATA_OFFSET) | RBA_IOEXTCJ950_WR_CONREG1))
               /* set the configuration register2 content in the MSC command table */
            && (E_OK == rba_Msc_SetCmdVal(xMscCmdCnt_pcast->xMscCmd_WrConReg2_uo,
                        (uint16)(configReg_pcast->xMscInitConReg2_uo <<
                              RBA_IOEXTCJ950_DATA_OFFSET) | RBA_IOEXTCJ950_WR_CONREG2))
               /* set the configuration register3 content in the MSC command table */
            && (E_OK == rba_Msc_SetCmdVal(xMscCmdCnt_pcast->xMscCmd_WrConReg3_uo,
                        (uint16)(configReg_pcast->xMscInitConReg3_uo <<
                              RBA_IOEXTCJ950_DATA_OFFSET) | RBA_IOEXTCJ950_WR_CONREG3))
               /* set the configuration register4 content in the MSC command table */
            && (E_OK == rba_Msc_SetCmdVal(xMscCmdCnt_pcast->xMscCmd_WrConReg4_uo,
                        (uint16)(configReg_pcast->xMscInitConReg4_uo <<
                              RBA_IOEXTCJ950_DATA_OFFSET) | RBA_IOEXTCJ950_WR_CONREG4))
            && (E_OK == rba_Msc_SetCmdVal(xMscCmdCnt_pcast->xMscCmd_WrConReg1516_uo,
                              xWrOut1516_ConregVal_u16))
            && (E_OK == rba_Msc_SetCmdVal(xMscCmdCnt_pcast->xMscCmd_WrConReg4_AbeImpact_uo,
                        (uint16)(configReg_pcast->xMscInitConReg4_uo <<
                              RBA_IOEXTCJ950_DATA_OFFSET) | RBA_IOEXTCJ950_WR_CONREG4)))
            {
                /* write the configuration to ASIC if set command is successful*/
                /* Transmit Init register CONREG1,2,3,4 and CONREG1516 */
                /*MISRA RULE 12.4 VIOLATION: Based on Rule 1-4D from coding guideline document, the function in the
                 * right hand operator has no direct side effects on CJ950 driver variables. Hence this usage in
                 * this context is allowed and not critical.*/
                if((E_OK == rba_Msc_Transmit(xMscCmdCnt_pcast->xMscCmd_WrConReg1_uo))    &&
                   (E_OK == rba_Msc_Transmit(xMscCmdCnt_pcast->xMscCmd_WrConReg2_uo))    &&
                   (E_OK == rba_Msc_Transmit(xMscCmdCnt_pcast->xMscCmd_WrConReg3_uo))    &&
                   (E_OK == rba_Msc_Transmit(xMscCmdCnt_pcast->xMscCmd_WrConReg4_uo))    &&
                   (E_OK == rba_Msc_Transmit(xMscCmdCnt_pcast->xMscCmd_WrConReg1516_uo)))
                {
                    /*Check if Write to Configuration registers are successful, then readback Configuration registers*/
                    /* Request the Configuration data from ASIC */
                    if(E_OK == rba_Msc_Transmit(xMscCmdCnt_pcast->xMscCmd_RdConfig_uo))
                    {
                        /* Peripheral Monitoring */
                        /* Get the status of transmission */
                        /*MISRA RULE 12.4 VIOLATION: Based on Rule 1-4D from coding guideline document, the function
                         * in the right hand operator has no direct side effects on CJ950 driver variables. Hence this
                         * usage in this context is allowed and not critical.*/
                        if((E_OK == rba_IoExtCj950_Prv_CmdErr_Analysis(xMscCmdCnt_pcast->xMscCmd_RdConfig_uo, NULL_PTR))
                            /* Get the pointer to the US buffer */
                        && (E_OK == rba_Msc_GetUsBuf (xMscCmdCnt_pcast->xMscCmd_RdConfig_uo, &conReg1234_pu8)))
                        {
                            /* Check if the initialization is same as configured */
                            /* Note that the OUT1516 register is not tested for Initialization checks
                             * because the ABE line would keep the register OUT1516 always Reset.
                             * So there is no point in checking this register */
                            if((conReg1234_pu8[RBA_IOEXTCJ950_IDX_CONREG1] == configReg_pcast->xMscInitConReg1_uo)&&
                               (conReg1234_pu8[RBA_IOEXTCJ950_IDX_CONREG2] == configReg_pcast->xMscInitConReg2_uo)&&
                               (conReg1234_pu8[RBA_IOEXTCJ950_IDX_CONREG3] == configReg_pcast->xMscInitConReg3_uo)&&
                               (conReg1234_pu8[RBA_IOEXTCJ950_IDX_CONREG4] == configReg_pcast->xMscInitConReg4_uo))
                            {
                                /* initialization of current CJ950 successful! -> No Error */
                                rba_IoExtCj950_Prv_VarChipInfo_ast[idxChip_u8].xKeepAlvErrIni_b = FALSE;
                            }
                            else
                            {
                                /* initialization of actual CJ950 not successful -- Set Flag to indicate an Error */
                                rba_IoExtCj950_Prv_VarChipInfo_ast[idxChip_u8].xKeepAlvErrIni_b = TRUE;
                            }
                        }
                        else
                        {
                            /* Msc Get command for requested Cj950 is not successful -- Set Flag to indicate an Error */
                            rba_IoExtCj950_Prv_VarChipInfo_ast[idxChip_u8].xKeepAlvErrIni_b = TRUE;
#if(RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
                            (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                                RBA_IOEXTCJ950_INSTANCE_ID,
                                                RBA_IOEXTCJ950_SERVICE_ID_DEVICE_INI,
                                                RBA_IOEXTCJ950_E_MSC_GETCMDRESULT);
#endif /* End of #if (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON) */
                        }
                    }
                    else
                    {
                        /* Msc command transmit to actual CJ950 is not successful -- Set Flag to indicate an Error */
                        rba_IoExtCj950_Prv_VarChipInfo_ast[idxChip_u8].xKeepAlvErrIni_b = TRUE;
#if(RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
                        (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                            RBA_IOEXTCJ950_INSTANCE_ID,
                                            RBA_IOEXTCJ950_SERVICE_ID_DEVICE_INI,
                                            RBA_IOEXTCJ950_E_MSC_TX_FAILED);
#endif /* End of #if (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON) */
                    }
                }
                else
                {
                    /* Msc command transmit to actual CJ950 is not successful -- Set Flag to indicate an Error */
                    rba_IoExtCj950_Prv_VarChipInfo_ast[idxChip_u8].xKeepAlvErrIni_b = TRUE;
#if(RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
                    (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                        RBA_IOEXTCJ950_INSTANCE_ID,
                                        RBA_IOEXTCJ950_SERVICE_ID_DEVICE_INI,
                                        RBA_IOEXTCJ950_E_MSC_TX_FAILED);
#endif /* End of #if (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON) */
                }
            }
            else
            {
                /* Msc set command for requested CJ950 is not successful -- Set Flag to indicate an Error */
                rba_IoExtCj950_Prv_VarChipInfo_ast[idxChip_u8].xKeepAlvErrIni_b = TRUE;
#if(RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
                (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                    RBA_IOEXTCJ950_INSTANCE_ID,
                                    RBA_IOEXTCJ950_SERVICE_ID_DEVICE_INI,
                                    RBA_IOEXTCJ950_E_MSC_SETCMDVAL);
#endif /* End of #if (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON) */
            }

            /* finish initialization of CJ950, activate Chip */
            /* Reset the diagnosis bits on the chip */
            if(E_OK != rba_Msc_Transmit(xMscCmdCnt_pcast->xMscCmd_WrRst_uo))
            {
                retVal_uo = E_NOT_OK;
            }
            /* Enable the powerstages of Cj950 */
            if(E_NOT_OK == rba_Msc_Transmit(xMscCmdCnt_pcast->xMscCmd_WrStart_uo))
            {
                /* Msc command transmit to actual CJ950 is not successful -- Set Flag to indicate an Error */
                rba_IoExtCj950_Prv_VarChipInfo_ast[idxChip_u8].xKeepAlvErrIni_b = TRUE;
                retVal_uo = E_NOT_OK;
            }
           /* Read DIAREG6 of CJ950 to clear the POR bit */
            if(E_NOT_OK == rba_Msc_Transmit(xMscCmdCnt_pcast->xMscCmd_ReadDiagReg67_uo))
            {
                /* Msc command transmit to actual CJ950 is not successful -- Set Flag to indicate an Error */
                rba_IoExtCj950_Prv_VarChipInfo_ast[idxChip_u8].xKeepAlvErrIni_b = TRUE;
                /* Set flag to indicate queue / communication failure which is evaluated in the first 10 ms proc*/
                rba_IoExtCj950_Prv_VarChipInfo_ast[idxChip_u8].xQueueErrorFlags_u8 |=
                                                                         (uint8)RBA_IOEXTCJ950_SEND_DIAG_SEQ_FAIL_MASK;
                retVal_uo = E_NOT_OK;
            }
            /* Read Periphral monitoring and PVMT information of CJ950 */
            if(E_NOT_OK == rba_Msc_Transmit(xMscCmdCnt_pcast->xMscCmd_ReadDiagReg67_uo))
            {
                /* Msc command transmit to actual CJ950 is not successful -- Set Flag to indicate an Error */
                rba_IoExtCj950_Prv_VarChipInfo_ast[idxChip_u8].xKeepAlvErrIni_b = TRUE;
                /* Set flag to indicate queue / communication failure which is evaluated in the first 10 ms proc*/
                rba_IoExtCj950_Prv_VarChipInfo_ast[idxChip_u8].xQueueErrorFlags_u8 |=
                                                                         (uint8)RBA_IOEXTCJ950_SEND_DIAG_SEQ_FAIL_MASK;
                retVal_uo = E_NOT_OK;
            }
            /* Transmit the first diagnosis sequence to read the diagnosis
             * register which will be evaluated in the first 10 ms proc */
            if(E_NOT_OK == rba_Msc_Transmit(xMscCmdCnt_pcast->xMscCmd_RdDiag_uo))
            {
                /* Set flag to indicate queue / communication failure which is evaluated in the first 10 ms proc*/
                rba_IoExtCj950_Prv_VarChipInfo_ast[idxChip_u8].xQueueErrorFlags_u8 |=
                                                                         (uint8)RBA_IOEXTCJ950_SEND_DIAG_SEQ_FAIL_MASK;
                retVal_uo = E_NOT_OK;
            }
#if(RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
            if(E_OK != retVal_uo)
            {
                (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                    RBA_IOEXTCJ950_INSTANCE_ID,
                                    RBA_IOEXTCJ950_SERVICE_ID_DEVICE_INI,
                                    RBA_IOEXTCJ950_E_MSC_TX_FAILED);
            }
#endif /* End of #if (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON) */

        }/* end of for loop for Chip Validation */
#if (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON)
#if (RBA_IOEXTCJ950_MAX_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO)
        /* This loop will execute based on number of devices present in the system */
        for(Idx_Signal_u8 = RBA_IOEXTCJ950_VALUE_ZERO; Idx_Signal_u8 < RBA_IOEXTCJ950_MAX_SIGNALS; Idx_Signal_u8++)
        {
            /* Get the PowerStage number of requested signal */
            xPwrStgNumber_u8 = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[Idx_Signal_u8].pwrStgNum_u8;
            /*Check signal is valid on another post build but not on current working post build*/
            if(xPwrStgNumber_u8 != RBA_IOEXTCJ950_NOT_VALID_POWERSTAGE)
            {
                /* Get the chip number of requested signal */
                xChipNumber_u8   = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[Idx_Signal_u8].chipNum_u8;
                xChipNumber_u8 --;
                xPwrStgNumber_u8 --;
                Idx_Powerstage_u8 = ((xChipNumber_u8)* RBA_IOEXTCJ950_NUMPWRSTG)+xPwrStgNumber_u8;
                /* If valid IoExtLib signal is present ,then update it to PowerStage Specific Structure */
                if(RBA_IOEXTLIB_UNDEFINED_SIGNAL !=
                    rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[Idx_Signal_u8].idxExtLibSignal_u16)
                {
                    rba_IoExtCj950_Prv_DiagStage_ast[Idx_Powerstage_u8].idxExtLibSig_u16 =
                            rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[Idx_Signal_u8].idxExtLibSignal_u16;
                }
                /* Update the Configured OL Diag information (only for Out 11 -18)to PowerStage Specific structure */
                if((xPwrStgNumber_u8 >= (RBA_IOEXTCJ950_DIAC_MIN_PWRSTGNUM-1u)) &&
                   (xPwrStgNumber_u8 < RBA_IOEXTCJ950_DIAC_MAX_PWRSTGNUM))
                {
                    // Check if open load diagnosis is disabled
                    if(rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[Idx_Signal_u8].isOlDiagnosisDisabled_b)
                    {
                        /* Get the power stage parallel connection Info */
                        xParalleStageInfo_u32 = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[Idx_Signal_u8].
                                                                       xParallelStageInfo_u32;
                        // Check for parallel connection
                        if(xParalleStageInfo_u32 != (uint32)((uint32)RBA_IOEXTCJ950_VALUE_ONE << xPwrStgNumber_u8))
                        {
                            // Parallel power stage is configured for the signal
                            for(pwrStgCntr_u8 = (RBA_IOEXTCJ950_DIAC_MIN_PWRSTGNUM-1u);
                                    pwrStgCntr_u8 < RBA_IOEXTCJ950_DIAC_MAX_PWRSTGNUM; pwrStgCntr_u8++)
                            {
                                if(0u !=
                                  (xParalleStageInfo_u32 & (uint32)((uint32)RBA_IOEXTCJ950_VALUE_ONE << pwrStgCntr_u8)))
                                {
                                    // Update in both slave and parallel
                                    Idx_Powerstage_u8 = ((xChipNumber_u8)* RBA_IOEXTCJ950_NUMPWRSTG)+pwrStgCntr_u8;
                                    rba_IoExtCj950_Prv_DiagStage_ast[Idx_Powerstage_u8].isOlDiagnosisDisabled_b =
                                            rba_IoExtCj950_Prv_PbConfig_pcst->
                                                SignalConfig_pcast[Idx_Signal_u8].isOlDiagnosisDisabled_b;
                                }
                            }
                        } /*end of if(xParalleStageInfo_u32 != (uint32)(RBA_IOEXTCJ950_VALUE_ONE << xPwrStgNumber_u8))*/
                        else
                        {
                            rba_IoExtCj950_Prv_DiagStage_ast[Idx_Powerstage_u8].isOlDiagnosisDisabled_b =
                            rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[Idx_Signal_u8].isOlDiagnosisDisabled_b;
                        }
                    } /* end of if(rba_IoExtCj950_Prv_DiagStage_ast[Idx_Powerstage_u8].isOlDiagnosisDisabled_b) */
                }
            }
        } /* end of for(Idx_Signal_u8 = 0; Idx_Signal_u8 < RBA_IOEXTCJ950_MAX_SIGNALS; Idx_Signal_u8++) */
#else /* #if (RBA_IOEXTCJ950_MAX_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO)*/
     (void)Idx_Signal_u8;
     (void)xParalleStageInfo_u32;
     (void)xChipNumber_u8;
     (void)pwrStgCntr_u8;
#endif /* End of #if (RBA_IOEXTCJ950_MAX_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO) */
#endif /* End of #if (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON) */
    } /* end of if (rba_IoExtCj950_Prv_PbConfig_pcst != NULL_PTR) */
# if(RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
    else
    {
        /* Pointer to selected post-build configuration data set not initialized -> illegal init scheduling */
        (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                            RBA_IOEXTCJ950_INSTANCE_ID,
                            RBA_IOEXTCJ950_SERVICE_ID_DEVICE_INI,
                            RBA_IOEXTCJ950_E_NO_INIT);
    }
# endif /* End of #if (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON) */
}
#define  RBA_IOEXTCJ950_STOP_SEC_CODE
#include RBA_IOEXTCJ950_MEMMAP_H

#endif

