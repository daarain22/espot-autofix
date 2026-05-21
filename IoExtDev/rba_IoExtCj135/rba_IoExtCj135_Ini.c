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

/*!
 * \rba_comp rba_IoExtCj135
 *  @{
 */

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
 */

#include "rba_IoExtCj135.h"
#include "rba_IoExtCj135_Prv.h"

#if (RBA_IOEXTCJ135_MAX_NUM_DEV > 0)

/**
 **********************************************************************************************************************
 * local static Variables
 **********************************************************************************************************************
 */

#define  RBA_IOEXTCJ135_START_SEC_VAR_CLEARED_8
#include RBA_IOEXTCJ135_MEMMAP_H

static VAR(boolean, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_IniErr_ab[RBA_IOEXTCJ135_MAX_NUM_DEV];

#define  RBA_IOEXTCJ135_STOP_SEC_VAR_CLEARED_8
#include RBA_IOEXTCJ135_MEMMAP_H


#define  RBA_IOEXTCJ135_START_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H
/**
 **********************************************************************************************************************
 *
 * Init Process for CJ135 driver
 * This function can be called for reset the function and is therefore not located to the slow code section
 *
 * \param      - none
 * \return     - none
 **********************************************************************************************************************
 */
FUNC(void, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_Proc_Ini(void)
{
    const rba_IoExtCj135_Pb_tst * Pb_pcst      = rba_IoExtCj135_Pb_pcst;  /* ptr to post-build variant */
    Spi_SequenceType              SeqId_u16    = 0;
    uint8                         idxDev_u8    = 0;
    Std_ReturnType                valUnused_uo = E_OK;

    /* check root of init -> if not a soft reset request */
    if(rba_IoExtCj135_SysState_en == RBA_IOEXTCJ135_SYS_PWR_ON_E)
    {
        /* Heater related initialisation stuff                                                        */
        for(idxDev_u8 = 0; idxDev_u8 < Pb_pcst->numDev_cu8; idxDev_u8++)
        {
            /* clear desired duty cycle buffers */
            valUnused_uo = rba_IoExtCj135_SetHtrDty(0,idxDev_u8 + 1);
            /* set old mode to reset mode to indicate first invocation for the heater function */
            rba_IoExtCj135_CfgHtr_ast[idxDev_u8].currMode_en = RBA_IOEXTCJ135_MODE_RST_E;
            /* initially set heater mode */
            rba_IoExtCj135_Htr_SetMode(RBA_IOEXTCJ135_MODE_IDLE_E, idxDev_u8);
            /* reset virtual register content */
            rba_IoExtCj135_Req_Virtual_au16[idxDev_u8] = 0;

#if (RBA_IOEXTCJ135_CFG_STANDARD_DIAG == STD_ON)
            /* init diag info reset request */
            rba_IoExtCj135_StgDiagData_ast[idxDev_u8].stgDiagDataRead_b = TRUE;
            /* set default de bouncing to zero */
            rba_IoExtCj135_StgDiagData_ast[idxDev_u8].stgDiagDataCntDeb_u8 = 0;
#endif
        }
    }

    /* check for post build init failure */
    if(rba_IoExtCj135_SysState_en != RBA_IOEXTCJ135_SYS_PBINITFAIL_E)
    {
        /* Activate the initialization sequence for all configured CJ135 devices */
        for(idxDev_u8 = 0; idxDev_u8 < Pb_pcst->numDev_cu8; idxDev_u8++)
        {
            /* check if Init bit is set for the selected chip (could be a single reset requested by soft reset function) */
            if(rba_IoExtCj135_TstBitSet_u16(  rba_IoExtCj135_RstCtrl_en
                                            ,((uint16)RBA_IOEXTCJ135_RST_INI_0_E << (uint16)idxDev_u8)
                                           )
              )
            {
                /* call init of SPI Buffers */
                rba_IoExtCj135_Spi_Ini(idxDev_u8);

                /* read sequence ID */
                SeqId_u16 = rba_IoExtCj135_IniSeq_cas[idxDev_u8][RBA_IOEXTCJ135_SEQ_INI_E].SeqId_cu16;

                /* Initialise the local variable to no error */
                rba_IoExtCj135_IniErr_ab[idxDev_u8] = FALSE;

                /* Activate the Diagnosis sequence of CJ135 */
                if (Spi_RbTransmit(SeqId_u16) != E_OK)
                {
                    /* sequence has not been accepted by Spi_RbTransmit */
                    /* Set Initialization error in diagnostic sequence */
                    rba_IoExtCj135_IniErr_ab[idxDev_u8] = TRUE;

                    /* set DET error */
                    RBA_IOEXTCJ135_DET_REPORTERROR(RBA_IOEXTCJ135_APP_ID_INI,RBA_IOEXTCJ135_E_SPI_TRANSMIT,idxDev_u8)
                }

                /* check root of init -> if not a re-init caused by soft reset request */
                if(rba_IoExtCj135_SysState_en == RBA_IOEXTCJ135_SYS_PWR_ON_E)
                {
                    /* call eval Ini function */
                    rba_IoExtCj135_IniErr_ab[idxDev_u8] = rba_IoExtCj135_EvalIni(idxDev_u8);

                    /* clear Init request */
                    /* MR12 RULE 10.1,10.3 VIOLATION: cast to enum value is a confirmed operation in the ClrBit Macro here */
                    rba_IoExtCj135_ClrBit_u16( rba_IoExtCj135_RstCtrl_en
                                              ,((uint16)RBA_IOEXTCJ135_RST_INI_0_E << (uint16)idxDev_u8)
                                             );

                    /* only when all chips are handled change to RBA_IOEXTCJ135_SYS_RESET_E */
                    if(idxDev_u8 == (Pb_pcst->numDev_cu8 - 1))
                    {
                        /* set system state reset */
                        rba_IoExtCj135_SysState_en = RBA_IOEXTCJ135_SYS_RESET_E;
                    }
                }
                else
                {
                    /* clear soft reset request */
                    /* MR12 RULE 10.1,10.3 VIOLATION: cast to enum value is a confirmed operation in the ClrBit Macro here */
                    rba_IoExtCj135_ClrBit_u16( rba_IoExtCj135_RstCtrl_en
                                              ,((uint16)RBA_IOEXTCJ135_RST_REQ_0_E << (uint16)idxDev_u8)
                                             );
                }

                /* Disable Bank switch Error check */
                rba_IoExtCj135_EvalBankSwErr_aen[idxDev_u8] = RBA_IOEXTCJ135_EVAL_OFF_E;
            }
        } /* End of For(each chip)*/

        /* check for full reset */
        if(rba_IoExtCj135_SysState_en == RBA_IOEXTCJ135_SYS_RESET_E)
        {

/* for debugging only */
#ifdef RBA_IOEXTCJ135_CFG_DEBUG
            /* init value maximum time difference for interrupt monitoring for debug only */
            rba_IoExtCj135_Debug_st.tiEvalMaxDur_u32        = MFX_MINUINT32;
            /* init value minimum time difference for interrupt monitoring for debug only */
            rba_IoExtCj135_Debug_st.tiEvalMinDur_u32        = MFX_MAXUINT32;
            /* init value maximum time difference for interrupt monitoring for debug only */
            rba_IoExtCj135_Debug_st.tiEvalMaxDif_u32        = MFX_MINUINT32;
            /* init value minimum time difference for interrupt monitoring for debug only */
            rba_IoExtCj135_Debug_st.tiEvalMinDif_u32        = MFX_MAXUINT32;
            /* init value maximum time difference for interrupt monitoring for debug only */
            rba_IoExtCj135_Debug_st.tiIrqMaxDif_u32         = MFX_MINUINT32;
            /* init value minimum time difference for interrupt monitoring for debug only */
            rba_IoExtCj135_Debug_st.tiIrqMinDif_u32         = MFX_MAXUINT32;
#endif
            /* switch port pin to input for possible enabling interrupt detection */
            valUnused_uo = rba_IoMcuDio_SetDir( rba_IoMcuDioConf_rba_IoMcuDio_SignalDio_rba_IoExtCj135_Isr_Toggle_Pin
                                               ,rba_IoSigDio_stDirectionIn_e
                                              );
            /* clear of IRQErr */
            rba_IoExtCj135_IrqErr_en   = RBA_IOEXTCJ135_IRQ_OK_E;

            /* set system state Idle */
            rba_IoExtCj135_SysState_en = RBA_IOEXTCJ135_SYS_IDLE_E;
        }

        /* call Toggle pin to prepare the correct Pin status at toggle pin */
        rba_IoExtCj135_ToggleIntPin4Sync();

#ifdef RBA_IOEXTCJ135_DISCRETE_DIAG
        /* Discrete diagnosis Irq signal pulse delay */
        valUnused_uo = rba_Gtm_SyncPwm_SetChDly( rba_Gtm_SyncPwm_rba_IoExtCj135_HtrCtrl
                                                ,rba_Gtm_SyncPwmOut_rba_IoExtCj135_DiagIsr
                                                ,10
                                               );

        /* Discrete diagnosis Irq signal pulse duration = 0 */
        valUnused_uo = rba_Gtm_SyncPwm_SetChPls( rba_Gtm_SyncPwm_rba_IoExtCj135_HtrCtrl
                                                ,rba_Gtm_SyncPwmOut_rba_IoExtCj135_DiagIsr
                                                ,0
                                               );
        /* set queue index start value */
        rba_IoExtCj135_ctQueueIdx_vu8 = (Pb_pcst->numDev_cu8 - 1);
        /* set queue empty status = TRUE */
        rba_IoExtCj135_stQueueEmpty_b = TRUE;
#endif
        /* call GTM set Internal sync mode period duration */
        valUnused_uo = rba_Gtm_SyncPwm_SetSyncIntPer( rba_Gtm_SyncPwm_rba_IoExtCj135_HtrCtrl
                                                     ,RBA_IOEXTCJ135_GTM_SYNCINT_PER_US
                                                    );

        /* call GTM set Group Mode function to activate Sync mode */
        valUnused_uo = rba_Gtm_SyncPwm_SetGroupMode( rba_Gtm_SyncPwm_rba_IoExtCj135_HtrCtrl
                                                    ,RBA_GTM_SYNCPWM_MODE_DSBL_E
                                                   );

        /* idle irq in sync int mode is switched off */
        rba_IoExtCj135_IntSyncIrqOn_b = FALSE;

        /* check if PWM averaging is switched on */
        if(Pb_pcst->st_pwmAvgOn_cu8 != 0)
        {
            rba_IoExtCj135_CfgHtrAvgOn_b = TRUE;
        }
        else
        {
            rba_IoExtCj135_CfgHtrAvgOn_b = FALSE;
        }

        /* copy the heater frequency multiplication
           (no check necessary since this is a generated value) */
        rba_IoExtCj135_numSpan_u8 = Pb_pcst->numSpan_cu8;

        /* activate the diagnosis sequences of all configured CJ135 devices for avoiding error entries  */
        /* when runtime process is scheduled first time and rba_IoExtCj135_EvalDia is called first time */
        rba_IoExtCj135_DiagStatusReg_Tx();
    }

    (void)valUnused_uo; /* Avoid unused variable warning */

} /* End of Ini() */

#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H


#define  RBA_IOEXTCJ135_START_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H

/**
 **********************************************************************************************************************
 *
 * Helper function for Init process
 *
 * \param[in]  idxDev_u8       Number of selected device (starts with 0! for device index 0)
 * \return     uint8           TRUE in case of any SPI problem/failure
 **********************************************************************************************************************
 */
FUNC(boolean, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_EvalIni(const uint8 idxDev_cu8)
{
    const rba_IoExtCj135_Pb_tst *Pb_pcst         = rba_IoExtCj135_Pb_pcst;  /* ptr to post build variant */
    uint16                      *spiRxBuf_pau16  = NULL_PTR;
    Spi_SequenceType            SeqId_u16        = 0;
    rba_IoExtCj135_RegFail_ten  chipErr_en       = RBA_IOEXTCJ135_REG_OK_E;
    Std_ReturnType              valUnused_uo     = E_OK;
    uint8                       bankInit_u8      = 0;
    uint8                       dspMirrorInit_u8 = 0;
    boolean                     iniErr_b         = FALSE;

    /* read sequence ID */
    SeqId_u16 = rba_IoExtCj135_IniSeq_cas[idxDev_cu8][RBA_IOEXTCJ135_SEQ_INI_E].SeqId_cu16;

    if(rba_IoExtCj135_IniErr_ab[idxDev_cu8] == FALSE)
    {
        /* check if SPI Sequence has been received */
        if (Spi_GetSequenceResult(SeqId_u16) == SPI_SEQ_OK)
        {
            spiRxBuf_pau16 = &(rba_IoExtCj135_IniCh_cas[idxDev_cu8][RBA_IOEXTCJ135_CH_INI_E].Rx_cpu16[0]);

            /* evaluate the contents of the received data of the diagnostic sequence */
            if(   (rba_IoExtCj135_TstCheckByte(spiRxBuf_pau16[RBA_IOEXTCJ135_INI_SEQ_RDID_ANSWER_POS]))
               && (rba_IoExtCj135_TstCheckByte(spiRxBuf_pau16[RBA_IOEXTCJ135_INI_SEQ_RDREV_ANSWER_POS]))
               && (rba_IoExtCj135_TstCheckByte(spiRxBuf_pau16[RBA_IOEXTCJ135_INI_SEQ_RDHWREV_ANSWER_POS]))
               && (rba_IoExtCj135_TstCheckByte(spiRxBuf_pau16[RBA_IOEXTCJ135_INI_SEQ_CHIPST_ANSWER_POS]))
               && (rba_IoExtCj135_TstCheckByte(spiRxBuf_pau16[RBA_IOEXTCJ135_INI_SEQ_ANSWER_POS_HB_IDLEREQ]))
               && (rba_IoExtCj135_TstCheckByte(spiRxBuf_pau16[RBA_IOEXTCJ135_INI_SEQ_ANSWER_POS_LB_IDLEREQ]))
               && (rba_IoExtCj135_TstCheckByte(spiRxBuf_pau16[RBA_IOEXTCJ135_INI_SEQ_ANSWER_POS_ADR_MODE]))
              )
            {
                /* write the already send Idle command to the SPI channel buffer,
                   to get the correct mode information in DSP mirror at first take data command */
                rba_IoExtCj135_SetBit_u16( rba_IoExtCj135_RegCh_cas[idxDev_cu8][RBA_IOEXTCJ135_CH_MODE_E].Tx_cpu16[RBA_IOEXTCJ135_LOWBYTE]
                                          ,((uint16)RBA_IOEXTCJ135_MODE_IDLE_E << RBA_IOEXTCJ135_MODE_REG_POS)
                                         );

                /* copy the received ID and revision information to the appropriate memory */
                rba_IoExtCj135_ChipId_au8[idxDev_cu8] = (uint8)(spiRxBuf_pau16[RBA_IOEXTCJ135_INI_SEQ_RDID_ANSWER_POS]    & (uint16)0x00FF);
                rba_IoExtCj135_Rev_au8[idxDev_cu8]    = (uint8)(spiRxBuf_pau16[RBA_IOEXTCJ135_INI_SEQ_RDREV_ANSWER_POS]   & (uint16)0x00FF);
                rba_IoExtCj135_HWRev_au8[idxDev_cu8]  = (uint8)(spiRxBuf_pau16[RBA_IOEXTCJ135_INI_SEQ_RDHWREV_ANSWER_POS] & (uint16)0x00FF);

                /* check the received device identifier (CJ135 ASIC ?)*/
                if(rba_IoExtCj135_ChipId_au8[idxDev_cu8] == RBA_IOEXTCJ135_CJ135_DEVICE_ID)
                {
                    /* check for BA Step */
                    if(rba_IoExtCj135_Rev_au8[idxDev_cu8] == RBA_IOEXTCJ135_CJ135_BA_REV)
                    {
                        /* to prevent compiler warning this statement has been commented out
                         * && (rba_IoExtCj135_HWRev_au8[idxDev_cu8] >= RBA_IOEXTCJ135_CJ135_BA_HWREV)
                         * (this is always TRUE) */

                        /* show this is a BA step */
                        rba_IoExtCj135_ChipStep_aen[idxDev_cu8] = RBA_IOEXTCJ135_CJ135_BA_E;
                    } /* check for CA Step */
                    else if(rba_IoExtCj135_Rev_au8[idxDev_cu8] == RBA_IOEXTCJ135_CJ135_CA_REV)
                    {
                        /* to prevent compiler warning this statement has been commented out
                         * && (rba_IoExtCj135_HWRev_au8[idxDev_cu8] >= RBA_IOEXTCJ135_CJ135_CA_HWREV)
                         * (this is always TRUE) */

                        /* show this is a CA step */
                        rba_IoExtCj135_ChipStep_aen[idxDev_cu8] = RBA_IOEXTCJ135_CJ135_CA_E;
                    }
                    else if(rba_IoExtCj135_Rev_au8[idxDev_cu8] == RBA_IOEXTCJ135_CJ135_DA_REV)
                    {
                        /* to prevent compiler warning this statement has been commented out
                         * && (rba_IoExtCj135_HWRev_au8[idxDev_cu8] >= RBA_IOEXTCJ135_CJ135_DA_HWREV)
                         * (this is always TRUE) */

                        /* show this is a DA step */
                        rba_IoExtCj135_ChipStep_aen[idxDev_cu8] = RBA_IOEXTCJ135_CJ135_DA_E;
                    }
                    else if(rba_IoExtCj135_Rev_au8[idxDev_cu8] >= RBA_IOEXTCJ135_CJ135_EA_REV)
                    {
                        /* to prevent compiler warning this statement has been commented out
                         * && (rba_IoExtCj135_HWRev_au8[idxDev_cu8] >= RBA_IOEXTCJ135_CJ135_EA_HWREV)
                         * (this is always TRUE) */

                        /* show this is a DA step */
                        rba_IoExtCj135_ChipStep_aen[idxDev_cu8] = RBA_IOEXTCJ135_CJ135_EA_E;
                    }
                    else /* invalid Device detected */
                    {
                        /* show this is a unknown step */
                        rba_IoExtCj135_ChipStep_aen[idxDev_cu8] = RBA_IOEXTCJ135_UNKNOWN_E;
                        /* Set chip error */
                        /* MR12 RULE 10.1,10.3 VIOLATION: cast to enum value is a confirmed operation in the SetBit Macro here */
                        rba_IoExtCj135_SetBit_u8(chipErr_en,RBA_IOEXTCJ135_REGFAIL_WRONGCHIP_E);
                        /* Set Initialization error */
                        iniErr_b = TRUE;
                        /* set DET error */
                        RBA_IOEXTCJ135_DET_REPORTERROR(RBA_IOEXTCJ135_APP_ID_INI,RBA_IOEXTCJ135_E_DEVICE_NOT_SUPPORTED,idxDev_cu8)
                    }
                } /* check the received device identifier (CJ136 ASIC ?)*/
                else if(rba_IoExtCj135_ChipId_au8[idxDev_cu8] == RBA_IOEXTCJ135_CJ136_DEVICE_ID)
                {
                    /* check for valid Chip revision */
                    if(rba_IoExtCj135_HWRev_au8[idxDev_cu8] >= RBA_IOEXTCJ135_CJ136_HWREV)
                    {
                        /* to prevent compiler warning this statement has been commented out
                         * && (rba_IoExtCj135_Rev_au8[idxDev_cu8] >= RBA_IOEXTCJ135_CJ136_REV)
                         * (this is always TRUE) */

                        /* show this is a CA step */
                        rba_IoExtCj135_ChipStep_aen[idxDev_cu8] = RBA_IOEXTCJ135_CJ136_DEVICE_E;
                    }
                    else /* invalid Device detected */
                    {
                        /* show this is a unknown step */
                        rba_IoExtCj135_ChipStep_aen[idxDev_cu8] = RBA_IOEXTCJ135_UNKNOWN_E;
                        /* Set chip error */
                        /* MR12 RULE 10.1,10.3 VIOLATION: cast to enum value is a confirmed operation in the SetBit Macro here */
                        rba_IoExtCj135_SetBit_u8(chipErr_en,RBA_IOEXTCJ135_REGFAIL_WRONGCHIP_E);
                        /* Set Initialization error */
                        iniErr_b = TRUE;
                        /* set DET error */
                        RBA_IOEXTCJ135_DET_REPORTERROR(RBA_IOEXTCJ135_APP_ID_INI,RBA_IOEXTCJ135_E_DEVICE_NOT_SUPPORTED,idxDev_cu8)
                    }
                }
                else
                {
                    /* show this is a unknown step */
                    rba_IoExtCj135_ChipStep_aen[idxDev_cu8] = RBA_IOEXTCJ135_UNKNOWN_E;
                    /* Set chip error */
                    /* MR12 RULE 10.1,10.3 VIOLATION: cast to enum value is a confirmed operation in the SetBit Macro here */
                    rba_IoExtCj135_SetBit_u8(chipErr_en,RBA_IOEXTCJ135_REGFAIL_WRONGCHIP_E);
                    /* Set Initialization error */
                    iniErr_b = TRUE;
                    /* set DET error */
                    RBA_IOEXTCJ135_DET_REPORTERROR(RBA_IOEXTCJ135_APP_ID_INI,RBA_IOEXTCJ135_E_DEVICE_NOT_SUPPORTED,idxDev_cu8)
                } /* End of if(chip id is not correct) */
            } /* End of else => Check byte of all the commands are correct */
            else
            {   /* Received data is invalid -> Set Initialization error  */
                iniErr_b = TRUE;
                /* set DET error */
                RBA_IOEXTCJ135_DET_REPORTERROR(RBA_IOEXTCJ135_APP_ID_INI,RBA_IOEXTCJ135_E_SPI_CHECKBYTE,idxDev_cu8)
            }
        } /* End of if(received bit is set) */
        else
        {   /* no data received */
            iniErr_b = TRUE;
            /* set DET error */
            RBA_IOEXTCJ135_DET_REPORTERROR(RBA_IOEXTCJ135_APP_ID_INI,RBA_IOEXTCJ135_E_SPI_SEQUENCERESULT,idxDev_cu8)
        }
    }
    else
    {   /* ini sequence could not be transmitted */
        iniErr_b = TRUE;
    }

    if(iniErr_b != FALSE)
    {
        /* Set Initialization error */
        /* MR12 RULE 10.5 VIOLATION: cast to enum value is a confirmed operation here */
        rba_IoExtCj135_ChipError_aen[idxDev_cu8][RBA_IOEXTCJ135_CHIPERR_DIAG_E] = (rba_IoExtCj135_RegFail_ten)(uint8)((uint8)RBA_IOEXTCJ135_REGFAIL_INIT_E | (uint8)chipErr_en);

        /* Set the state to INI . */
        rba_IoExtCj135_ChipState_aen[idxDev_cu8]       = RBA_IOEXTCJ135_INI_E;
        rba_IoExtCj135_SetReq_aen[idxDev_cu8]          = RBA_IOEXTCJ135_SET_NOT_READY_E;

        /* Set new diag information available for GetErrStatInfo function */
        rba_IoExtCj135_DiaReq_aen[idxDev_cu8]          = RBA_IOEXTCJ135_DIA_NEWDATA_E;
        /* Set dummy value for keep Alive monitoring */
        rba_IoExtCj135_Reg_KeepAlive_au16[idxDev_cu8]  = 0xDEAD;
    }
    else /* Set the state to RBA_IOEXTCJ135_ACPTREQ_IDLE_E. */
    {
        /* init no test pulse request */
        rba_IoExtCj135_TstPlsReq_aen[idxDev_cu8]       = RBA_IOEXTCJ135_TSTPLS_NONE_E;
        /* set chip state to accept request idle */
        rba_IoExtCj135_ChipState_aen[idxDev_cu8]       = RBA_IOEXTCJ135_ACPTREQ_IDLE_E;
        /* Set accept write request for SET function */
        rba_IoExtCj135_SetReq_aen[idxDev_cu8]          = RBA_IOEXTCJ135_SET_ACPT_WRREQ_E;
        /* Set no diag information available for GetErrStatInfo function */
        rba_IoExtCj135_DiaReq_aen[idxDev_cu8]          = RBA_IOEXTCJ135_DIA_READ_E;
        /* Set dummy value for keep Alive monitoring */
        rba_IoExtCj135_Reg_KeepAlive_au16[idxDev_cu8]  = 0x5AFE;
        /* reset Diagnosis sequence SPI TX error flags */
        rba_IoExtCj135_ChipError_aen[idxDev_cu8][RBA_IOEXTCJ135_CHIPERR_DIATX_E] = RBA_IOEXTCJ135_REG_OK_E;

        /* copy slope shift data (but check if a configuration is available) */
        if(Pb_pcst->tiSlopeSft_cpcast != NULL_PTR)
        {
            /* copy configuration values for enter area */
            rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiSftOfsEnterUs_u16 = Pb_pcst->tiSlopeSft_cpcast[idxDev_cu8].tiSftOfsEnterUs_cu16;
            /* copy configuration values for leave area */
            rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiSftOfsLeaveUs_u16 = Pb_pcst->tiSlopeSft_cpcast[idxDev_cu8].tiSftOfsLeaveUs_cu16;
        }
        else
        {
            /* set default values for enter area */
            rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiSftOfsEnterUs_u16 = 60;
            /* set default values for leave area */
            rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiSftOfsLeaveUs_u16 = 0;
        }

        for(bankInit_u8 = 0; bankInit_u8 < RBA_IOEXTCJ135_NUMBUF; bankInit_u8 ++)
        {
            /* Prepare bank information for Diag Bank handling */
            rba_IoExtCj135_DiagStatus_Reg_ast[idxDev_cu8][bankInit_u8].buf_u8  = 0;

            /* Prepare bank information for Reg Bank handling */
            rba_IoExtCj135_RegBnk_ast[idxDev_cu8][bankInit_u8].buf_u8          = 0;

            rba_IoExtCj135_RegBnk_ast[idxDev_cu8][bankInit_u8].chValidity_u32  = 0;
            rba_IoExtCj135_RegBnk_ast[idxDev_cu8][bankInit_u8].seqSpiErr_u32   = 0;

            /* Prepare bank information for Ram Bank handling */
            rba_IoExtCj135_RamMeas_Info_ast[idxDev_cu8][bankInit_u8].buf_u8    = 0;
            /* Set Ram Bank read for init */
            rba_IoExtCj135_RamMeas_Info_ast[idxDev_cu8][bankInit_u8].stflags_u8 = RBA_IOEXTCJ135_RAMBNK_STMODEREAD;

            for(dspMirrorInit_u8 = 0;dspMirrorInit_u8 < (RBA_IOEXTCJ135_NUM_REG_CHS); dspMirrorInit_u8 ++)
            {
                rba_IoExtCj135_DspMirror_aun[idxDev_cu8][bankInit_u8].reg_st.reg_au16[dspMirrorInit_u8] = 0;
            }

            /* set act mode in DSP mirror to reset. (The enum "RESET" from rba_IoExtCj135_DspMode_ten is not used
               since the enumerator values shall be used for debugger only (no set command allowed due to violation of
               naming conventions -> possibly a wrong value could be set by pre-processor in case of redeclaration)) */
            rba_IoExtCj135_DspMirror_aun[idxDev_cu8][bankInit_u8].reg_st.actmode_u16 = 0x0000;
        }
    }

    /* independent of ini state (fail or passed) set duty (pulse duration) = 0 */
    valUnused_uo = rba_Gtm_SyncPwm_SetChPls( rba_Gtm_SyncPwm_rba_IoExtCj135_HtrCtrl
                                            ,rba_IoExtCj135_HtrSig_caen[idxDev_cu8]
                                            ,0
                                           );

#ifdef RBA_IOEXTCJ135_DISCRETE_DIAG
    /* check if a diagnosis is configured for this ASIC */
    if(rba_IoExtCj135_DisDiagSigVDivOut_cauo[idxDev_cu8] != (uint16)RBA_IOMCUDIO_PORT_PIN_ID_UNKNOWN)
    {
        /* init heal counter to prevent wrong diagnosis results after start of the system */
        rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].ctHeal_u8 = RBA_IOEXTCJ135_CT_HEAL;

        /* reset diagnosis request state */
        rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stDiagIrq_en = RBA_IOEXTCJ135_DIA_IRQ_RDY_E;

        /* switch voltage divider port on (configured as open Drain, no Pull Up) pin idle = low
           (NOTE: even this is a open drain Pin, the state Idle is correct to switch on the power stage) */
        valUnused_uo = rba_IoMcuDio_Set( rba_IoExtCj135_DisDiagSigVDivOut_cauo[idxDev_cu8]
                                        ,rba_IoSigDio_stIdle_e
                                       );

        /* check if diagnosis post build data set is present */
        if(Pb_pcst->tiDiaLtcy_cpcast != NULL_PTR)
        {
            /* check if out signal condition test shall be disabled */
            if(Pb_pcst->tiDiaLtcy_cpcast[idxDev_cu8].ctDiaRty_cu16 == 0)
            {
                rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stOutSigTst_b = FALSE;
            }
            else /* test is enabled */
            {
                rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stOutSigTst_b = TRUE;
            }

            /* check if power stage protection is enabled */
            if(FALSE != Pb_pcst->tiDiaLtcy_cpcast[idxDev_cu8].stDiaOutProt_cb)
            {
                rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stStgOutProtEn_b = TRUE;
            }
            else /* test is enabled */
            {
                rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].stStgOutProtEn_b = FALSE;
            }
        }

        /* check test pulse post build data set is present for this power stage */
        if(Pb_pcst->tiTstPls_cpcast  != NULL_PTR)
        {
            /* use test pulse length for diagnosis threshold */
            rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].tiTstPlsAct_u32 = (uint32)Pb_pcst->tiTstPls_cpcast[idxDev_cu8].tiTstPlsActUs_cu16;
            rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].tiTstPlsIdle_u32 = (uint32)Pb_pcst->tiTstPls_cpcast[idxDev_cu8].tiTstPlsIdleUs_cu16;
        }
        else /* should not happen but for safety reasons set default values here */
        {
            rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].tiTstPlsAct_u32 = RBA_IOEXTCJ135_MIN_HIGH;
            rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].tiTstPlsIdle_u32 = RBA_IOEXTCJ135_MIN_LOW;
        }
    }
    else
    {
        /* to prevent a lock of a testpulse request for integrated power stages (in case of non empty queue)
          ,set second call indicator to TRUE. This saves a additional if statement in rba_IoExtCj135_Htr_ExecTestPulse function */
        rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].st2NdTestPulse_b = TRUE;
    }
#endif

#ifdef RBA_IOEXTCJ135_ADC_CFG
    /* copy ADC trigger data (but check if a configuration is available) */
    if(Pb_pcst->tiAdcTrig_cpcast != NULL_PTR)
    {
        /* copy configuration values */
        rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiAdcTrigMinUs_u32 = Pb_pcst->tiAdcTrig_cpcast[idxDev_cu8].tiAdcTrigMinUs_cu32;
        rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiAdcTrigOfsUs_u32 = Pb_pcst->tiAdcTrig_cpcast[idxDev_cu8].tiAdcTrigOfsUs_cu32;
    }
    else
    {   /* set zero to indicate disabled ADC trigger */
        rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiAdcTrigMinUs_u32 = 0;
        rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiAdcTrigOfsUs_u32 = 0;
    }

    /* check if a trigger signal is configured */
    if(rba_IoExtCj135_AdcTrigSig_caen[idxDev_cu8] < RBA_GTM_NUM_SYNCPWMOUT_E)
    {
        /* independent of ini state (fail or passed) set duty (pulse duration) = 0 */
        valUnused_uo = rba_Gtm_SyncPwm_SetChPls( rba_Gtm_SyncPwm_rba_IoExtCj135_HtrCtrl
                                                ,rba_IoExtCj135_AdcTrigSig_caen[idxDev_cu8]
                                                ,0
                                               );
    }
#endif

    (void)valUnused_uo; /* Avoid unused variable warning */

    return (iniErr_b);
}
#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H

/* #endif #if (RBA_IOEXTCJ135_MAX_NUM_DEV > 0) */
#endif

/*! @} */
