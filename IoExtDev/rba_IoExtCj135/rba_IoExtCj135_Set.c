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

#define  RBA_IOEXTCJ135_START_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H

/**
 **********************************************************************************************************************
 *
 *    This interface function provides the CJ135 register write access for external functions.
 * \n Since this is a function with AUTOSAR conform return type, the function returns the state informations
 *    using a reference to *retVal_cpu32.
 *
 * A Register write access demand is accepted for the dedicated system states:
 *
 * - RBA_IOEXTCJ135_ACPTREQ_IDLE_E
 * - RBA_IOEXTCJ135_ACPTREQ_ACTV_E only.
 *
 * \n The function adds the desired register content to the appropriate SPI buffer (channel).
 *    The physical transmission is triggered by take data command.
 *    Then a request is send to the main function rba_IoExtCj135_Ctrl using exclusive global variables.
 *    As long as the transmission and evaluation has not finished a new Register write access is not accepted
 *
 * <b>Return value *retVal_cpu32 description:</b>
 *                       - Bit 0:  Request accepted bit
 * \n                              -> 0 = Request is not accepted
 * \n                              -> 1 = Request is accepted
 *                       - Bit 1:  Invalid Mode requested or invalid register is requested
 * \n                              -> 1 = Invalid mode was requested
 *                       - Bit 2:  Cannot accept any request as the take data bit is already set
 * \n                              -> 1 = Take data bit is already set
 *                       - Bit 3:  Transmit request was for virtual register
 * \n                              -> 1 = Data for virtual register has been written
 *                       - Bit 4:  Transmit request has been rejected by main task
 * \n                              -> 1 = Transmit did not occur
 *
 * \note                   The Bit4 information is available on cycle later only
 *                         this means if a set command is executed the rejected information
 *                         is the result from the previous set command!
 *
 * \param[out]    *retVal_cpu32    Pointer to return value
 * \param[in]     bitmsk_cu16      Bit mask, if the value belongs to part of the register.
 * \param[in]     val_cu16         Value of register or part of register to be set.
 * \param[in]     regIdx_cu8       Register or register part to be set
 * \param[in]     idxSpiCha_cu8    SPI Channel index
 * \param[in]     numChip_cu8      Number of selected chip (starts with 1 for device index 0)
 * \return        Std_ReturnType   E_OK in case desired chip exists else E_NOT_OK
 **********************************************************************************************************************
 */
FUNC(Std_ReturnType, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_Set( CONSTP2VAR(uint32, AUTOMATIC, RBA_IOEXTCJ135_APPL_DATA) retVal_cpu32
                                                             ,const uint16 bitMsk_cu16
                                                             ,const uint16 val_cu16
                                                             ,const uint8  idxSpiCha_cu8
                                                             ,const uint8  regIdx_cu8
                                                             ,const uint8  numChip_cu8
                                                            )
{
    const rba_IoExtCj135_Pb_tst * Pb_pcst         = rba_IoExtCj135_Pb_pcst; /* pointer to post build variant */
    rba_IoExtCj135_SetReq_ten     req_en          = RBA_IOEXTCJ135_SET_ACPT_WRREQ_E;
    rba_IoExtCj135_Mode_ten       mode_en         = RBA_IOEXTCJ135_MODE_RST_E;
    uint16                        stWrReq_u16     = RBA_IOEXTCJ135_WR_REQ_NEW;
    uint8                         idxDev_u8       = 0;
    uint8                         idxAvlRegBuf_u8 = 0;
    Std_ReturnType                xRetVal_u8      = E_OK;

    /* external interface, check for valid chip number */
    if ( Efx_IntervalClosed_u32_u8( (uint32)1
                                   ,(uint32)numChip_cu8
                                   ,(uint32)Pb_pcst->numDev_cu8
                                  )
       )
    {
        /* Naming correction as DE uses 1 as first chip and we use 0                    */
        /* decrement numChip_cu8 of the requested device for later usage as array index */
        idxDev_u8 = numChip_cu8 - 1;

        /* in case the request has bee rejected from main task */
        if(rba_IoExtCj135_SetReq_aen[idxDev_u8] == RBA_IOEXTCJ135_SET_REJECTED_E)
        {
            /* set DET error */
            RBA_IOEXTCJ135_DET_REPORTERROR(RBA_IOEXTCJ135_APP_ID_SET,RBA_IOEXTCJ135_E_REJECTED,idxDev_u8)

            /* It could be that operation mode has changed to Idle mode.
               In case a request was pending for the active mode this request is rejected.
               So reset the request variable if any bits were set. */
            rba_IoExtCj135_RegBnkSeq_Req_au32[idxDev_u8] = 0;

            /* show rejected condition in return value */
            rba_IoExtCj135_SetBit_u16( stWrReq_u16
                                      ,RBA_IOEXTCJ135_WR_REQ_REJECTED
                                     );
            /* reset state to accept requests */
            rba_IoExtCj135_SetReq_aen[idxDev_u8] = RBA_IOEXTCJ135_SET_ACPT_WRREQ_E;
        }

        /* use the own **_SetReq_ae[] for execution decision before checking the global chip state in case
           statement. This is necessary since the global chip state can be modified by other process on other Core */
        if(rba_IoExtCj135_TstBitSet_u8(rba_IoExtCj135_SetReq_aen[idxDev_u8],RBA_IOEXTCJ135_SET_ACPT_WRREQ_E))
        {
            switch (rba_IoExtCj135_ChipState_aen[idxDev_u8])
            {
                /* switch to the current chip state */
                case RBA_IOEXTCJ135_ACPTREQ_IDLE_E:
                case RBA_IOEXTCJ135_TX_ERROR_IDLE_E:
                {
                    /* chip is in a non interrupt state*/
                    switch(regIdx_cu8)
                    {
                        case (uint8) RBA_IOEXTCJ135_CH_MODE_E:
                        case (uint8) RBA_IOEXTCJ135_REGPART_MODE_E:
                        {
                            /* Mode is requested */
                            /* check if the requested mode is valid */

                            /* Get the mode value */
                            /* MR12 RULE 10.5,10.8 VIOLATION: cast to enum value is a confirmed operation in the GetMode Macro here */
                            mode_en = rba_IoExtCj135_GetMode(val_cu16);

                            /* Only an Idle or a switch on mode can be requested.*/
                            if(!(    (mode_en == RBA_IOEXTCJ135_MODE_IDLE_E)
                                  || (mode_en == RBA_IOEXTCJ135_MODE_SWTON_E)
                                )
                              )
                            {
                                /* Requested mode is not Idle or SwitchON. Request is rejected.*/
                                rba_IoExtCj135_SetBit_u16( stWrReq_u16
                                                          ,RBA_IOEXTCJ135_WR_REQ_MODEERR
                                                         );
                                rba_IoExtCj135_SetReq_aen[idxDev_u8] = RBA_IOEXTCJ135_SET_MODE_ERROR_E;

                                /* replace the mode information by idle mode */
                                /* first clear mode information in send buffer */
                                rba_IoExtCj135_ClrBit_u16( rba_IoExtCj135_RegCh_cas[idxDev_u8][idxSpiCha_cu8].Tx_cpu16[RBA_IOEXTCJ135_LOWBYTE]
                                                          ,RBA_IOEXTCJ135_MODE_MSK
                                                         );
                                /* write idle mode back to the spi buffer */
                                rba_IoExtCj135_SetBit_u16(  rba_IoExtCj135_RegCh_cas[idxDev_u8][idxSpiCha_cu8].Tx_cpu16[RBA_IOEXTCJ135_LOWBYTE]
                                                          , ((uint16)RBA_IOEXTCJ135_MODE_IDLE_E << RBA_IOEXTCJ135_MODE_REG_POS)
                                                         );

                                /* set DET error */
                                RBA_IOEXTCJ135_DET_REPORTERROR(RBA_IOEXTCJ135_APP_ID_SET,RBA_IOEXTCJ135_E_MODE,idxDev_u8)
                            }
                        }
                        break;

                        case (uint8) RBA_IOEXTCJ135_REGPART_TAKEDATA_E:
                        {
                            /* Requested parameter is to set the take data bit */
                            /* After this no more requests can be made. Hence chip state should change to transmission state */
                            req_en = RBA_IOEXTCJ135_SET_TXREQ_IDLE_PENDING_E;
                        }
                        break;

                        /* virtual register */
                        case (uint8) RBA_IOEXTCJ135_REG_VIRTUAL1_E:
                        {
                            /* show this was a virtual write access  */
                            rba_IoExtCj135_SetBit_u16( stWrReq_u16
                                                      ,RBA_IOEXTCJ135_WR_REQ_VIRTUAL
                                                     );
                        }
                        break;

                        default:
                        {
                            /* virtual register parts (located to the end of the rba_IoExtCj135_RegVal_ten enumerator */
                            if(regIdx_cu8 >= (uint8)RBA_IOEXTCJ135_REGPART_N3MEASACTV_E)
                            {
                                /* show this was a virtual write access  */
                                rba_IoExtCj135_SetBit_u16( stWrReq_u16
                                                          ,RBA_IOEXTCJ135_WR_REQ_VIRTUAL
                                                         );
                            }
                            /* else default case used for all other requests */
                        }
                        break;
                    }
                }
                break;

                case RBA_IOEXTCJ135_ACPTREQ_ACTV_E:
                case RBA_IOEXTCJ135_TX_ERROR_ACTV_E:
                {
                    /* chip is in interrupt state*/
                    switch(regIdx_cu8)
                    {
                        case (uint8) RBA_IOEXTCJ135_CH_MODE_E:
                        case (uint8) RBA_IOEXTCJ135_REGPART_MODE_E:
                        {
                            /* Mode is requested */
                            /* check if the requested mode is valid */
                            /* prevent to switch to Normal3 mode for BA-Step */

                            /* Get the mode value */
                            /* MR12 RULE 10.5,10.8 VIOLATION: cast to enum value is a confirmed operation in the GetMode Macro here */
                            mode_en = rba_IoExtCj135_GetMode(val_cu16);

                            if(    (mode_en == RBA_IOEXTCJ135_MODE_FAIL_E)
                                || (mode_en == RBA_IOEXTCJ135_MODE_RST_E)
                                || (   (mode_en == RBA_IOEXTCJ135_MODE_NORM3_E)
                                    && (rba_IoExtCj135_IsBAStep(idxDev_u8))
                                   )
                              )
                            {
                                /* Invalid Mode is requested */
                                rba_IoExtCj135_SetBit_u16( stWrReq_u16
                                                          ,RBA_IOEXTCJ135_WR_REQ_MODEERR
                                                         );
                                /* set Mode error indicator */
                                rba_IoExtCj135_SetReq_aen[idxDev_u8] = RBA_IOEXTCJ135_SET_MODE_ERROR_E;

                                /* replace the mode information by actual mode information */
                                /* first clear mode information in send buffer */
                                rba_IoExtCj135_ClrBit_u16( rba_IoExtCj135_RegCh_cas[idxDev_u8][idxSpiCha_cu8].Tx_cpu16[RBA_IOEXTCJ135_LOWBYTE]
                                                          ,RBA_IOEXTCJ135_MODE_MSK
                                                         );
                                /* get actual reg bank */
                                idxAvlRegBuf_u8 = rba_IoExtCj135_GetAvlBuf(rba_IoExtCj135_RegBnk_ast,idxDev_u8);
                                /* read former mode and write mode information back to the spi buffer */
                                rba_IoExtCj135_SetBit_u16(  rba_IoExtCj135_RegCh_cas[idxDev_u8][idxSpiCha_cu8].Tx_cpu16[RBA_IOEXTCJ135_LOWBYTE]
                                                          , (uint16)(  rba_IoExtCj135_DspMirror_aun[idxDev_u8][idxAvlRegBuf_u8].reg_st.reg_au16[RBA_IOEXTCJ135_CH_MODE_E]
                                                                     & RBA_IOEXTCJ135_MODE_MSK
                                                                    )
                                                         );
                                /* set DET error */
                                RBA_IOEXTCJ135_DET_REPORTERROR(RBA_IOEXTCJ135_APP_ID_SET,RBA_IOEXTCJ135_E_WRONG_MODE,idxDev_u8)
                            }
                        }
                        break;

                        case (uint8) RBA_IOEXTCJ135_REGPART_TAKEDATA_E:
                        {
                            /* Take data bit is requested -> check the mode requested */
                            /* MR12 RULE 10.5,10.8 VIOLATION: cast to enum value is a confirmed operation in the GetMode Macro here */
                            if(   rba_IoExtCj135_GetMode(rba_IoExtCj135_RegCh_cas[idxDev_u8][RBA_IOEXTCJ135_CH_MODE_E].Tx_cpu16[RBA_IOEXTCJ135_LOWBYTE])
                               == RBA_IOEXTCJ135_MODE_IDLE_E
                              )
                            {
                                /* Mode Idle is requested */
                                /* After requesting for the take data bit, no more requests can be placed.
                                Change the state of chip to transmission state. */

                                req_en = RBA_IOEXTCJ135_SET_TXREQ_IDLE_PENDING_E;
                            }
                            else
                            {
                                /* A mode other than Idle is requested.*/
                                /* After requesting for the take data bit, no more requests can be placed.
                                Change the state of chip to transmission state. */

                                req_en = RBA_IOEXTCJ135_SET_TXREQ_ACTV_PENDING_E;
                            }
                        }
                        break;

                        /* virtual register */
                        case (uint8) RBA_IOEXTCJ135_REG_VIRTUAL1_E:
                        {
                            /* show this was a virtual write access  */
                            rba_IoExtCj135_SetBit_u16( stWrReq_u16
                                                      ,RBA_IOEXTCJ135_WR_REQ_VIRTUAL
                                                     );
                        }
                        break;

                        default:
                        {
                            /* virtual register parts (located to the end of the rba_IoExtCj135_RegVal_ten enumerator */
                            if(regIdx_cu8 >= (uint8)RBA_IOEXTCJ135_REGPART_N3MEASACTV_E)
                            {
                                /* show this was a virtual write access  */
                                rba_IoExtCj135_SetBit_u16( stWrReq_u16
                                                          ,RBA_IOEXTCJ135_WR_REQ_VIRTUAL
                                                         );
                            }

                            /* else default case used for all other requests */
                        }
                        break;
                    }
                }
                break;

                case RBA_IOEXTCJ135_TXREQ_IDLE_E:
                case RBA_IOEXTCJ135_RETX_IDLE_E:
                case RBA_IOEXTCJ135_EVALRX_IDLE_E:
                case RBA_IOEXTCJ135_TXREQ_ACTV_E:
                case RBA_IOEXTCJ135_RETX_ACTV_E:
                case RBA_IOEXTCJ135_EVALRX_ACTV_E:
                {
                    /* The take data bit was already set. No more requests can be made until the transmitted
                       values are evaluated. */
                    rba_IoExtCj135_SetBit_u16( stWrReq_u16
                                              ,RBA_IOEXTCJ135_WR_REQ_TDBSY
                                             );
                    /* MR12 RULE 10.1,10.3 VIOLATION: cast to enum value is a confirmed operation in the SetBit Macro here */
                    rba_IoExtCj135_SetBit_u8( rba_IoExtCj135_SetReq_aen[idxDev_u8]
                                             ,RBA_IOEXTCJ135_SET_BUSY_E
                                            );
                    /* set DET error */
                    RBA_IOEXTCJ135_DET_REPORTERROR(RBA_IOEXTCJ135_APP_ID_SET,RBA_IOEXTCJ135_E_BUSY,idxDev_u8)
                }
                break;

                case RBA_IOEXTCJ135_INI_E:
                case RBA_IOEXTCJ135_RAM_FAILURE_E:
                default:
                {
                    rba_IoExtCj135_SetBit_u16( stWrReq_u16
                                              ,RBA_IOEXTCJ135_WR_REQ_MODEERR
                                             );
                    rba_IoExtCj135_SetReq_aen[idxDev_u8] = RBA_IOEXTCJ135_SET_NOT_READY_E;
                    /* set DET error */
                    RBA_IOEXTCJ135_DET_REPORTERROR(RBA_IOEXTCJ135_APP_ID_SET,RBA_IOEXTCJ135_E_NOT_READY,idxDev_u8)
                }
                break;
            }
        }
        else
        {
            /* The take data bit was already set. No more requests can be made until the transmitted
               values are evaluated.*/
            rba_IoExtCj135_SetBit_u16( stWrReq_u16
                                      ,RBA_IOEXTCJ135_WR_REQ_TDBSY
                                     );
            /* set DET error */
            RBA_IOEXTCJ135_DET_REPORTERROR(RBA_IOEXTCJ135_APP_ID_SET,RBA_IOEXTCJ135_E_BUSY,idxDev_u8)
        }

        if(rba_IoExtCj135_TstBitClr_u16(stWrReq_u16,(RBA_IOEXTCJ135_WR_REQ_MODEERR | RBA_IOEXTCJ135_WR_REQ_TDBSY)))
        {
            /* Requested data is accepted */
            /* check if this was a non virtual request (else do not write data to the SPI Buffer) */
            if(rba_IoExtCj135_TstBitClr_u16(stWrReq_u16,RBA_IOEXTCJ135_WR_REQ_VIRTUAL))
            {
                /* Data can be written without interrupt suspension
                   since: is used in RBA_IOEXTCJ135_EVALRX_IDLE_E mode -> then not modified here
                          is used in rba_IoExtCj135_Get_RegVal but only the fixed value what is not changed here
                          is used in rba_IoExtCj135_RegBnk_Tx what is possible after data has been written here only
                          is used in rba_IoExtCj135_RegBnk_EvalRx  -> then not modified here */

                /* set high Byte to be send */
                /* clear bits to be set */
                rba_IoExtCj135_ClrBit_u16( rba_IoExtCj135_RegCh_cas[idxDev_u8][idxSpiCha_cu8].Tx_cpu16[RBA_IOEXTCJ135_HIGHBYTE]
                                          ,(bitMsk_cu16 >> (uint16)8)
                                         );
                /* write bits to be set */
                rba_IoExtCj135_SetBit_u16( rba_IoExtCj135_RegCh_cas[idxDev_u8][idxSpiCha_cu8].Tx_cpu16[RBA_IOEXTCJ135_HIGHBYTE]
                                          ,((val_cu16 & bitMsk_cu16) >> (uint16)8)
                                         );

                /* set low Byte to be send */
                /* clear bits to be set */
                rba_IoExtCj135_ClrBit_u16( rba_IoExtCj135_RegCh_cas[idxDev_u8][idxSpiCha_cu8].Tx_cpu16[RBA_IOEXTCJ135_LOWBYTE]
                                          ,(bitMsk_cu16 & (uint16)0x00FF)
                                         );
                /* write bits to be set */
                rba_IoExtCj135_SetBit_u16( rba_IoExtCj135_RegCh_cas[idxDev_u8][idxSpiCha_cu8].Tx_cpu16[RBA_IOEXTCJ135_LOWBYTE]
                                          ,((val_cu16 & bitMsk_cu16) & (uint16)0x00FF)
                                         );

                /* Set the transmit request bit for the SPI sequence */
                rba_IoExtCj135_SetBit_u32( rba_IoExtCj135_RegBnkSeq_Req_au32[idxDev_u8]
                                          ,rba_IoExtCj135_RegCh_cas[idxDev_u8][idxSpiCha_cu8].SeqIdBitPos_cu32
                                         );
            }
            else  /* this was a virtual register write request */
            {
                /* clear bits according to the bit mask */
                rba_IoExtCj135_ClrBit_u16(rba_IoExtCj135_Req_Virtual_au16[idxDev_u8],bitMsk_cu16);
                /* write bits */
                rba_IoExtCj135_SetBit_u16(rba_IoExtCj135_Req_Virtual_au16[idxDev_u8],(val_cu16 & bitMsk_cu16));
            }

            /* Set the new state to the chip */
            rba_IoExtCj135_SetReq_aen[idxDev_u8] = req_en;
            /* Set the accept bit */
            rba_IoExtCj135_SetBit_u16( stWrReq_u16
                                      ,RBA_IOEXTCJ135_WR_REQ_ACCPT
                                     );
        }
    }
    else
    {
        /* set return value to E_NOT_OK, unknown signal has been selected */
        xRetVal_u8 = E_NOT_OK;
        /* set DET error */
        RBA_IOEXTCJ135_DET_REPORTERROR( RBA_IOEXTCJ135_APP_ID_SET
                                       ,RBA_IOEXTCJ135_E_PARAM_SIGNAL
                                       ,(numChip_cu8-1)
                                      )
    }

    if( NULL_PTR == retVal_cpu32 )
    {
        /* set return value to E_NOT_OK invalid pointer */
        xRetVal_u8 = E_NOT_OK;
        /* set DET error */
        RBA_IOEXTCJ135_DET_REPORTERROR( RBA_IOEXTCJ135_APP_ID_SET
                                       ,RBA_IOEXTCJ135_E_PARAM_NULL
                                       ,(numChip_cu8-1)
                                      )
    }
    else
    {
        /* return value is set here (in case of E_NOT_OK value is = 0) */
        (*retVal_cpu32) = (uint32)stWrReq_u16;
    }

    return(xRetVal_u8);
} /* end of rba_IoExtCj135_Set */

#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H

/* #endif #if (RBA_IOEXTCJ135_MAX_NUM_DEV > 0) */
#endif

/*! @} */
