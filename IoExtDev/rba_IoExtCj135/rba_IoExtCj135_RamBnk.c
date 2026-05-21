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


/*
 **********************************************************************************************************************
 * Local function declaration
 **********************************************************************************************************************
 */

#define  RBA_IOEXTCJ135_START_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H

static FUNC(boolean, RBA_IOEXTCJ135_CODE)        rba_IoExtCj135_IsOddParity(uint16 value_u16);

#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H


#define  RBA_IOEXTCJ135_START_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H
/**
 **********************************************************************************************************************
 *
 *    This function evaluates the received RAM bank measurement values.
 * \n It checks if a RAM failure exists and sets the request for call the RAM search function.
 * \n If RAM failure is not seen then it calls the RAM Bank evaluation function directly.
 *
 * \param[in]    idxDev_cu8       Index of selected device
 * \return     - none
 **********************************************************************************************************************
 */
FUNC(void, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_RamBnk_Rx(const uint8 idxDev_cu8)
{
    uint16 *ramRxBuf_pau16  = NULL_PTR;
    uint8   idxActRamBuf_u8 = 0;

    /* evaluate the formerly received data */

    /* first check whether the sequence transmitted has been received */
    /* At this point, a minimum of 10msec has elapsed from the transmission of
       RAM sequences in the last interrupt service.
       Thus the transmitted sequences must have been received. */

    /* get new receive ram bank */
    idxActRamBuf_u8 = rba_IoExtCj135_GetActBuf(rba_IoExtCj135_RamMeas_Info_ast,idxDev_cu8);
    /* load pointer to receive buffer */
    ramRxBuf_pau16 = (uint16*)&rba_IoExtCj135_RamBnk_cas[idxDev_cu8][idxActRamBuf_u8].rx_au16[1];

    /* check whether the sequence has been transmitted and this is a new TX/RX sequence */
    if (   (   Spi_GetSequenceResult(rba_IoExtCj135_RamSeq_cas[idxDev_cu8][RBA_IOEXTCJ135_SEQ_RDRAM_E].SeqId_cu16)
            == SPI_SEQ_OK
           )
        && (rba_IoExtCj135_MskMatch_u8( rba_IoExtCj135_RamMeas_Info_ast[idxDev_cu8][idxActRamBuf_u8].stflags_u8
                                           ,RBA_IOEXTCJ135_RAMBNK_STREQNEWDATA
                                          )
           )
       )
    {
        /* Clear bit of RAM TX request */
        rba_IoExtCj135_ClrBit_u8( rba_IoExtCj135_RamMeas_Info_ast[idxDev_cu8][idxActRamBuf_u8].stflags_u8
                                 ,RBA_IOEXTCJ135_RAMBNK_STREQNEWDATA
                                );

        /***************************************************************************************************/
        /* Remove the read ID command what has to be send at the end of each RAM read transfer block       */
        /***************************************************************************************************/
        /*                                                                                                 */
        /*           Replace         Replace         Replace        redundant                              */
        /*            Chip            Chip            Chip            read                                 */
        /*             ID              ID              ID            values                                */
        /*   [0..15]  (16)  [17..32]  (33)  [34..49]  (50)  [51..63] [64=RAM 50] [65=RAM 33] [66=RAM 16]   */
        /*             |               |               |                  |           |           |        */
        /*             |               |                ------------------            |           |        */
        /*             |                ----------------------------------------------            |        */
        /*              --------------------------------------------------------------------------         */
        /*                              <----- COPY RAM Values from redundant location                     */
        /*                                                                                                 */
        /***************************************************************************************************/

        /* restore corrupted Chip ID position with correct RAM Content at address 16, 33, 50               */
        ramRxBuf_pau16[RBA_IOEXTCJ135_RAM_ADR_16] = ramRxBuf_pau16[RBA_IOEXTCJ135_RAM_ADR_16_RDNT_VAL_IDX];
        ramRxBuf_pau16[RBA_IOEXTCJ135_RAM_ADR_33] = ramRxBuf_pau16[RBA_IOEXTCJ135_RAM_ADR_33_RDNT_VAL_IDX];
        ramRxBuf_pau16[RBA_IOEXTCJ135_RAM_ADR_50] = ramRxBuf_pau16[RBA_IOEXTCJ135_RAM_ADR_50_RDNT_VAL_IDX];

        /***************************************************************************************************/

        /* Check for RAM measurement failure.*/
        if(   ((ramRxBuf_pau16[RBA_IOEXTCJ135_RAM_ADR_63]) == (uint16)0x0000)
           || ((ramRxBuf_pau16[RBA_IOEXTCJ135_RAM_ADR_63]) == (uint16)0xFFFF)
          )
        {
            /* Ram measurement failure exists -> Switch state to RAM_FAILURE state.*/
            rba_IoExtCj135_ChipState_aen[idxDev_cu8] = RBA_IOEXTCJ135_RAM_FAILURE_E;
        } /* end of RAM failure */
        else
        {
            /* No RAM measure failure is seen */
            /* Check for parity bit and store in RAM mirror*/
            rba_IoExtCj135_RamBnk_Eval(idxDev_cu8);
        } /* end of NO RAM failure */
    } /* end of if(all sequences are received)*/
    else
    {
        /* At least one sequence is not received
           The RAM bank sequences are transmitted in the previous interrupt routine.
           There is a minimum of 10msec interval before the received buffer is evaluated. This time
           is sufficient for the transmission to be completed.

           The possibilities for received bit not being set are,

           1. At least one sequence was not accepted into the queue.
              The SPI error bit for this error is set at the time of transmission.
           2. RAM bank sequences were not transmitted at all.
              When the chip state changes from RBA_IOEXTCJ135_xyz_IDLE to RBA_IOEXTCJ135_xyz_ACTV
           3. The request for evaluation has been cleared during handling of register bank RBA_IOEXTCJ135_EVALRX_IDLE_E
              if act mode is RBA_IOEXTCJ135_MODE_SWTON_E */

#if (RBA_IOEXTCJ135_CFG_DEV_ERROR_DETECT == STD_ON)
        /* extra if statement when DET is activated only */
        /* only in case a new sequence (request) was started by rba_IoExtCj135_RamBnk_Tx */
        if( rba_IoExtCj135_MskMatch_u8( rba_IoExtCj135_RamMeas_Info_ast[idxDev_cu8][idxActRamBuf_u8].stflags_u8
                                           ,RBA_IOEXTCJ135_RAMBNK_STREQNEWDATA
                                          )
          )
        {
            /* set DET error */
            RBA_IOEXTCJ135_DET_REPORTERROR(RBA_IOEXTCJ135_APP_ID_RAMBNK,RBA_IOEXTCJ135_E_SPI_SEQUENCERESULT,idxDev_cu8)
        }
#endif
    } /* end of at least one sequence is not received.*/
} /* end of rba_IoExtCj135_RamBnk_Rx() */

#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H


#define  RBA_IOEXTCJ135_START_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H
/**
 **********************************************************************************************************************
 *
 *    This function Activates the SPI sequence of RAM bank.
 * \n If the sequence is not accepted into the SPI queue, then SPI error bit is set.
 *
 * \param[in]    idxDev_cu8       Index of selected device
 * \return     - none
 **********************************************************************************************************************
 */
FUNC(void, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_RamBnk_Tx(const uint8 idxDev_cu8)
{
    uint16 *ramRxBuf_pau16  = NULL_PTR;
    uint8   idxActRamBuf_u8 = 0;

    /* set new RX buffer for next SPI cycle */
    rba_IoExtCj135_SetActBuf(rba_IoExtCj135_RamMeas_Info_ast,idxDev_cu8);

    /* again read act buffer (this is now the new act buffer) */
    idxActRamBuf_u8 = rba_IoExtCj135_GetActBuf(rba_IoExtCj135_RamMeas_Info_ast,idxDev_cu8);

    /* set RAM bank data for SPI transfer */
    rba_IoExtCj135_Set_RamBank(idxDev_cu8, idxActRamBuf_u8);

    /* load pointer to receive buffer */
    ramRxBuf_pau16 = (uint16*)&rba_IoExtCj135_RamBnk_cas[idxDev_cu8][idxActRamBuf_u8].rx_au16[1];

    /* since the information at location of State03_u16 is used for check of communication
       destroy information at these locations */
    ramRxBuf_pau16[39] = ~(ramRxBuf_pau16[39]);
    ramRxBuf_pau16[45] = ~(ramRxBuf_pau16[45]);
    ramRxBuf_pau16[60] = ~(ramRxBuf_pau16[60]);
    ramRxBuf_pau16[63] = ~(ramRxBuf_pau16[63]);

    /* The following SPI sequence will read the complete RAM of CJ135 (64 16 bit values) */
    if (Spi_RbTransmit(rba_IoExtCj135_RamSeq_cas[idxDev_cu8][RBA_IOEXTCJ135_SEQ_RDRAM_E].SeqId_cu16) != E_OK)
    {
        /* The sequence was not accepted */
        /* SPI error will be set while checking for the received bit in the next raster. So no need to set it here */

        /* Set Ram sequence SPI Failure bit*/
        rba_IoExtCj135_SetBit_u8( rba_IoExtCj135_RamMeas_Info_ast[idxDev_cu8][idxActRamBuf_u8].stflags_u8
                                 ,RBA_IOEXTCJ135_RAMBNK_STSPIERROR
                                );

        /* Set the Data Valid bit -> data is read */
        rba_IoExtCj135_SetBit_u8( rba_IoExtCj135_RamMeas_Info_ast[idxDev_cu8][idxActRamBuf_u8].stflags_u8
                                 ,RBA_IOEXTCJ135_RAMBNK_STVALIDITY
                                );

        /* Clear receive bit of RAM read sequence */
        rba_IoExtCj135_ClrBit_u8( rba_IoExtCj135_RamMeas_Info_ast[idxDev_cu8][idxActRamBuf_u8].stflags_u8
                                 ,RBA_IOEXTCJ135_RAMBNK_STREQNEWDATA
                                );

        /* set DET error */
        RBA_IOEXTCJ135_DET_REPORTERROR(RBA_IOEXTCJ135_APP_ID_RAMBNK,RBA_IOEXTCJ135_E_SPI_TRANSMIT,idxDev_cu8)
    }
    else
    {
        /* Set Indicator sequence needs to be Send  */
        rba_IoExtCj135_SetBit_u8( rba_IoExtCj135_RamMeas_Info_ast[idxDev_cu8][idxActRamBuf_u8].stflags_u8
                                 ,RBA_IOEXTCJ135_RAMBNK_STREQNEWDATA
                                );
    }
}/* end of rba_IoExtCj135_RamBnk_Tx() */

#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H


#define  RBA_IOEXTCJ135_START_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H
/**
 **********************************************************************************************************************
 *
 *    This function checks the received measurement values for SPI errors.
 * \n If all the values are received correctly they are copied to the RAM mirror maintained in software for each chip.
 *
 * \param[in]    idxDev_cu8       Index of selected device
 * \return     - none
 **********************************************************************************************************************
 */
FUNC(void, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_RamBnk_Eval(const uint8 idxDev_cu8)
{
    rba_IoExtCj135_Mode_ten  mode_en = RBA_IOEXTCJ135_MODE_RST_E;
    uint16 *ramRxBuf_pau16           = NULL_PTR;
    uint16  prev_stateWord3_u16      = 0;
    uint16  curr_stateWord3_u16      = 0;
    uint8   indx_u8                  = 0;
    uint8   spiErr_u8                = 0;
    uint8   idxAvlRamBuf_u8          = 0;
    uint8   idxActRamBuf_u8          = 0;

    /************************* Check for bank switch error ****************************/
    /* load pointer to Ram measurement array */
    /* This is done outside the if() to avoid the MISRA warning "dereferencing Null pointer" when used
       in the second half of the function below.*/

    /* load last actually used data first (this is the data what has been received at previous cycle) */
    /* get actual ram bank */
    idxAvlRamBuf_u8 = rba_IoExtCj135_GetAvlBuf(rba_IoExtCj135_RamMeas_Info_ast,idxDev_cu8);

    /* load pointer with offset 1 since rx_au16[0] contains data from previous transmit on this buffer */
    ramRxBuf_pau16 = (uint16*)&rba_IoExtCj135_RamBnk_cas[idxDev_cu8][idxAvlRamBuf_u8].rx_au16[1];

    if(rba_IoExtCj135_EvalBankSwErr_aen[idxDev_cu8] == RBA_IOEXTCJ135_EVAL_ACTIVE_E)
    {
        /* Bank switch error check is enabled.*/
        /* To check for Bank switch ERROR. Extract the bank index from the previous RAM read. */
        /* MR12 RULE 10.5,10.8 VIOLATION: cast to enum value is a confirmed operation in the GetMode Macro here */
        mode_en = rba_IoExtCj135_GetMode(ramRxBuf_pau16[RBA_IOEXTCJ135_RAM_ADR_00]);

        switch(mode_en)
        {
            /* Copy the available RAM values into the RAM mirror */

            case RBA_IOEXTCJ135_MODE_SWTON_E:
            {
                /* MR12 RULE 11.3 VIOLATION: Casting to different object pointer type.
                   It is ensured that the pointers fit together            */
                prev_stateWord3_u16 = ((rba_IoExtCj135_RamMapSwtOn_tst*)ramRxBuf_pau16)->State03_u16;
            }
            break;

            case RBA_IOEXTCJ135_MODE_WRMUP_E:
            {
                /* MR12 RULE 11.3 VIOLATION: Casting to different object pointer type.
                   It is ensured that the pointers fit together            */
                prev_stateWord3_u16 = ((rba_IoExtCj135_RamMapWrmUp_tst*)ramRxBuf_pau16)->State03_u16;
            }
            break;

            case RBA_IOEXTCJ135_MODE_NORM1_E:
            {
                /* MR12 RULE 11.3 VIOLATION: Casting to different object pointer type.
                   It is ensured that the pointers fit together            */
               prev_stateWord3_u16 = ((rba_IoExtCj135_RamMapNorm1_tst*)ramRxBuf_pau16)->State03_u16;
            }
            break;

            case RBA_IOEXTCJ135_MODE_NORM2_E:
            {
                /* MR12 RULE 11.3 VIOLATION: Casting to different object pointer type.
                   It is ensured that the pointers fit together            */
                prev_stateWord3_u16 = ((rba_IoExtCj135_RamMapNorm2_tst*)ramRxBuf_pau16)->State03_u16;
            }
            break;

            case RBA_IOEXTCJ135_MODE_NORM3_E:
            {
                /* MR12 RULE 11.3 VIOLATION: Casting to different object pointer type.
                   It is ensured that the pointers fit together            */
                prev_stateWord3_u16 = ((rba_IoExtCj135_RamMapNorm3_tst*)ramRxBuf_pau16)->State03_u16;
            }
            break;

            case RBA_IOEXTCJ135_MODE_RST_E:
            case RBA_IOEXTCJ135_MODE_IDLE_E:
            case RBA_IOEXTCJ135_MODE_FAIL_E:
            default:
            {
                /* Not a valid measurement mode no DET entry! */
            }
            break;

        }/*end of switch(mode)*/
    }/* end of if(bank switching error check enabled)*/

    /************ Evaluate received values of Ram Bank  *************/

    /* get new receive ram bank */
    idxActRamBuf_u8 = rba_IoExtCj135_GetActBuf(rba_IoExtCj135_RamMeas_Info_ast,idxDev_cu8);

    /* since bank index has changed -> reload pointer */
    ramRxBuf_pau16 = (uint16*)&rba_IoExtCj135_RamBnk_cas[idxDev_cu8][idxActRamBuf_u8].rx_au16[1];

    /* Validate the received measurement values for SPI */
    for(indx_u8 = (uint8)RBA_IOEXTCJ135_RAM_ADR_00; indx_u8 <= (uint8)RBA_IOEXTCJ135_RAM_ADR_63; indx_u8++)
    {
        /* check parity for all data */
        if(rba_IoExtCj135_IsOddParity(ramRxBuf_pau16[indx_u8]) == FALSE)
        {
            /* Even parity is seen. Communication error exists */
            spiErr_u8 = RBA_IOEXTCJ135_RAMBNK_STSPIERROR;
        }
    } /* end of for loop */

    if(spiErr_u8 == 0) /* No SPI error */
    {
        /* Clear SPI error bit */
        rba_IoExtCj135_ClrBit_u8( rba_IoExtCj135_RamMeas_Info_ast[idxDev_cu8][idxActRamBuf_u8].stflags_u8
                                 ,RBA_IOEXTCJ135_RAMBNK_STSPIERROR
                                );

        /************************* Check for bank switch error ****************************/

        if(rba_IoExtCj135_EvalBankSwErr_aen[idxDev_cu8] == RBA_IOEXTCJ135_EVAL_ACTIVE_E)
        {
            /* Bank switch error check is enabled.*/
            /* MR12 RULE 10.5,10.8 VIOLATION: cast to enum value is a confirmed operation in the GetMode Macro here */
            mode_en = rba_IoExtCj135_GetMode(ramRxBuf_pau16[RBA_IOEXTCJ135_RAM_ADR_00]);

            switch(mode_en)
            {
                /* Copy the available RAM values into the RAM mirror */
                case RBA_IOEXTCJ135_MODE_SWTON_E:
                {
                    /* MR12 RULE 11.3 VIOLATION: Casting to different object pointer type.
                       It is ensured that the pointers fit together        */
                    curr_stateWord3_u16 = ((rba_IoExtCj135_RamMapSwtOn_tst*)ramRxBuf_pau16)->State03_u16;
                }
                break;

                case RBA_IOEXTCJ135_MODE_WRMUP_E:
                {
                    /* MR12 RULE 11.3 VIOLATION: Casting to different object pointer type.
                       It is ensured that the pointers fit together         */
                    curr_stateWord3_u16 = ((rba_IoExtCj135_RamMapWrmUp_tst*)ramRxBuf_pau16)->State03_u16;
                }
                break;

                case RBA_IOEXTCJ135_MODE_NORM1_E:
                {
                   /* MR12 RULE 11.3 VIOLATION: Casting to different object pointer type.
                      It is ensured that the pointers fit together          */
                   curr_stateWord3_u16 = ((rba_IoExtCj135_RamMapNorm1_tst*)ramRxBuf_pau16)->State03_u16;
                }
                break;

                case RBA_IOEXTCJ135_MODE_NORM2_E:
                {
                   /* MR12 RULE 11.3 VIOLATION: Casting to different object pointer type.
                      It is ensured that the pointers fit together            */
                   curr_stateWord3_u16 = ((rba_IoExtCj135_RamMapNorm2_tst*)ramRxBuf_pau16)->State03_u16;
                }
                break;

                case RBA_IOEXTCJ135_MODE_NORM3_E:
                {
                   /* MR12 RULE 11.3 VIOLATION: Casting to different object pointer type.
                      It is ensured that the pointers fit together            */
                   curr_stateWord3_u16 = ((rba_IoExtCj135_RamMapNorm3_tst*)ramRxBuf_pau16)->State03_u16;
                }
                break;

                case RBA_IOEXTCJ135_MODE_RST_E:
                case RBA_IOEXTCJ135_MODE_IDLE_E:
                case RBA_IOEXTCJ135_MODE_FAIL_E:
                default:
                {
                    /* Not a valid measurement mode no DET entry! */
                }
                break;
            } /*end of switch(mode)*/

            /* Extract the Active bank index information from the current and previous status-word3
               and compare the values.*/
            if (   (curr_stateWord3_u16 & RBA_IOEXTCJ135_STATWRD3_BNKINDX_MSK)
                == (prev_stateWord3_u16 & RBA_IOEXTCJ135_STATWRD3_BNKINDX_MSK)
               )
            {
                /* Enter global Interrupt suspension (Spinlock) */
                SchM_Enter_rba_IoExtCj135_GlobalVariables();

                /* there is a bank switch error -> Indicate this error in Chip error variable*/
                /* MR12 RULE 10.1,10.3 VIOLATION: cast to enum value is a confirmed operation in the SetBit Macro here */
                rba_IoExtCj135_SetBit_u8( rba_IoExtCj135_ChipError_aen[idxDev_cu8][RBA_IOEXTCJ135_CHIPERR_DIAG_E]
                                         ,RBA_IOEXTCJ135_REGFAIL_BNKSWT_E
                                        );

                /* Release global Interrupt suspension (Spinlock) */
                SchM_Exit_rba_IoExtCj135_GlobalVariables();

                /* set DET error */
                RBA_IOEXTCJ135_DET_REPORTERROR(RBA_IOEXTCJ135_APP_ID_RAMBNK,RBA_IOEXTCJ135_E_BNKSWT,idxDev_cu8)
            }
        } /* End of if the bank switch error checking was enabled.*/
        else
        {
            /* enable bank switch error check from the next read of Ram bank.*/
            rba_IoExtCj135_EvalBankSwErr_aen[idxDev_cu8] = RBA_IOEXTCJ135_EVAL_ACTIVE_E;
        }

    } /* End of no SPI error */
    else
    {
        /* SPI error exists*/
        rba_IoExtCj135_SetBit_u8( rba_IoExtCj135_RamMeas_Info_ast[idxDev_cu8][idxActRamBuf_u8].stflags_u8
                                 ,RBA_IOEXTCJ135_RAMBNK_STSPIERROR
                                );

        /* Disable Bank switch Error check. As there was a SPI error, enable the checking only
           from the second read of Ram bank from now.*/
        rba_IoExtCj135_EvalBankSwErr_aen[idxDev_cu8] = RBA_IOEXTCJ135_EVAL_OFF_E;

        /* set DET error */
        RBA_IOEXTCJ135_DET_REPORTERROR(RBA_IOEXTCJ135_APP_ID_RAMBNK,RBA_IOEXTCJ135_E_SPI_CHECKPARITY,idxDev_cu8)
    }

    /* Set the Data Valid bit -> data is read */
    rba_IoExtCj135_SetBit_u8( rba_IoExtCj135_RamMeas_Info_ast[idxDev_cu8][idxActRamBuf_u8].stflags_u8
                             ,RBA_IOEXTCJ135_RAMBNK_STVALIDITY
                            );

    /* Clear the RAM failure bit */
    rba_IoExtCj135_ClrBit_u8( rba_IoExtCj135_RamMeas_Info_ast[idxDev_cu8][idxActRamBuf_u8].stflags_u8
                             ,RBA_IOEXTCJ135_RAMBNK_STFAILURE
                            );

    /* clear the value stored in the failure position variable */
    rba_IoExtCj135_RamMeas_Info_ast[idxDev_cu8][idxActRamBuf_u8].failpos_u8 = 0;

    /* Show new set of measurement values are available. Clear Mode Read bit */
    rba_IoExtCj135_ClrBit_u8( rba_IoExtCj135_RamMeas_Info_ast[idxDev_cu8][idxActRamBuf_u8].stflags_u8
                             ,RBA_IOEXTCJ135_RAMBNK_STMODEREAD
                            );

    /* Store the time stamp of RAM measurement values */
    rba_IoExtCj135_RamMeas_Info_ast[idxDev_cu8][idxActRamBuf_u8].tiEvalTStmp_u32   = rba_IoExtCj135_TiTStmp_st.tiEvalBegin_u32;
    /* Set Data valid */
    rba_IoExtCj135_RamMeas_Info_ast[idxDev_cu8][idxActRamBuf_u8].stTStmpRead_u8    = RBA_IOEXTCJ135_TIMESTAMP_STVALIDITY_SET;
    /* Store the the current engine position time stamp */
    rba_IoExtCj135_RamMeas_Info_ast[idxDev_cu8][idxActRamBuf_u8].phiEvalTStmp_u32  = rba_IoExtCj135_TiTStmp_st.phiLastTStmp_u32;
    /* Set Data valid */
    rba_IoExtCj135_RamMeas_Info_ast[idxDev_cu8][idxActRamBuf_u8].stPhiTStmpRead_u8 = RBA_IOEXTCJ135_PHISTAMP_STVALIDITY_SET;

    /* set actual buffer information to available buffer information */
    rba_IoExtCj135_SetAvlBuf(rba_IoExtCj135_RamMeas_Info_ast,idxDev_cu8);
}/* End of rba_IoExtCj135_RamBnk_Eval()*/

#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H


#define  RBA_IOEXTCJ135_START_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H
/**
 **********************************************************************************************************************
 *
 *    This function does the sequence of actions when the chip state is in RAM_FAILURE state.
 * \n The function is common for both the System states, namely:
 *    - RBA_IOEXTCJ135_SYS_INACTV (No interrupt state)
 *    - RBA_IOEXTCJ135_SYS_ACTV (Interrupt Active state)
 *
 * \param[in]    idxDev_cu8       Index of selected device
 * \return     - none
 **********************************************************************************************************************
 */
FUNC(void, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_ChipState_RamFail(const uint8 idxDev_cu8)
{
    uint16  *ramRxBuf_pau16  = NULL_PTR;
    uint8    idxActRamBuf_u8 = 0;

    /* evaluate the formerly received data */

    /* get new received ram bank */
    idxActRamBuf_u8 = rba_IoExtCj135_GetActBuf(rba_IoExtCj135_RamMeas_Info_ast,idxDev_cu8);

    /* first check whether the sequence has been transmitted and this is a new TX/RX sequence */
    if (    Spi_GetSequenceResult(rba_IoExtCj135_RamSeq_cas[idxDev_cu8][RBA_IOEXTCJ135_SEQ_RDRAM_E].SeqId_cu16)
         == SPI_SEQ_OK
       )
    {
        /* only in case a new sequence (request) was started by rba_IoExtCj135_RamBnk_Tx */
        if( rba_IoExtCj135_MskMatch_u8( rba_IoExtCj135_RamMeas_Info_ast[idxDev_cu8][idxActRamBuf_u8].stflags_u8
                                           ,RBA_IOEXTCJ135_RAMBNK_STREQNEWDATA
                                          )
          )
        {
            /* The sequence has been received */
            /* Clear bit of RAM TX request */
            rba_IoExtCj135_ClrBit_u8( rba_IoExtCj135_RamMeas_Info_ast[idxDev_cu8][idxActRamBuf_u8].stflags_u8
                                     ,RBA_IOEXTCJ135_RAMBNK_STREQNEWDATA
                                    );

            /* load pointer to receive buffer */
            ramRxBuf_pau16 = (uint16*)&rba_IoExtCj135_RamBnk_cas[idxDev_cu8][idxActRamBuf_u8].rx_au16[1];

            /***************************************************************************************************/
            /* Remove the read ID command what has to be send at the end of each RAM read transfer block       */
            /***************************************************************************************************/
            /*                                                                                                 */
            /*           Replace         Replace         Replace        redundant                              */
            /*            Chip            Chip            Chip            read                                 */
            /*             ID              ID              ID            values                                */
            /*   [0..15]  (16)  [17..32]  (33)  [34..49]  (50)  [51..63] [64=RAM 50] [65=RAM 33] [66=RAM 16]   */
            /*             |               |               |                  |           |           |        */
            /*             |               |                ------------------            |           |        */
            /*             |                ----------------------------------------------            |        */
            /*              --------------------------------------------------------------------------         */
            /*                              <----- COPY RAM Values from redundant location                     */
            /*                                                                                                 */
            /***************************************************************************************************/

            /* restore corrupted Chip ID position with correct RAM Content at address 16, 33, 50               */
            ramRxBuf_pau16[RBA_IOEXTCJ135_RAM_ADR_16] = ramRxBuf_pau16[RBA_IOEXTCJ135_RAM_ADR_16_RDNT_VAL_IDX];
            ramRxBuf_pau16[RBA_IOEXTCJ135_RAM_ADR_33] = ramRxBuf_pau16[RBA_IOEXTCJ135_RAM_ADR_33_RDNT_VAL_IDX];
            ramRxBuf_pau16[RBA_IOEXTCJ135_RAM_ADR_50] = ramRxBuf_pau16[RBA_IOEXTCJ135_RAM_ADR_50_RDNT_VAL_IDX];

            /***************************************************************************************************/

            /* Check for RAM measurement failure.*/
            if(   ((ramRxBuf_pau16[RBA_IOEXTCJ135_RAM_ADR_63]) == (uint16)0x0000)
               || ((ramRxBuf_pau16[RBA_IOEXTCJ135_RAM_ADR_63]) == (uint16)0xFFFF)
              )
            {
                /* RAM measurement failure is seen -> Evaluate the failed RAM */
                rba_IoExtCj135_RamSearch(idxDev_cu8);
            }
            else
            {
                /* RAM measurement failure is not seen.*/
                /* Check for parity bit and copy the measurement values into RAM mirror*/
                rba_IoExtCj135_RamBnk_Eval(idxDev_cu8);
            }
        }
    } /* end of if (all sequences are received) */
    else
    {
        /* Received bit for at least one sequence is not set.*/
        /* Set Ram sequence SPI Failure bit */
        rba_IoExtCj135_SetBit_u8( rba_IoExtCj135_RamMeas_Info_ast[idxDev_cu8][idxActRamBuf_u8].stflags_u8
                                 ,RBA_IOEXTCJ135_RAMBNK_STSPIERROR
                                );
        /* Set the Data Valid bit -> data is read */
        rba_IoExtCj135_SetBit_u8( rba_IoExtCj135_RamMeas_Info_ast[idxDev_cu8][idxActRamBuf_u8].stflags_u8
                                 ,RBA_IOEXTCJ135_RAMBNK_STVALIDITY
                                );

        /* Show new set of measurement values are available. Clear Mode Read bit */
        rba_IoExtCj135_ClrBit_u8( rba_IoExtCj135_RamMeas_Info_ast[idxDev_cu8][idxActRamBuf_u8].stflags_u8
                                 ,RBA_IOEXTCJ135_RAMBNK_STMODEREAD
                                );
        /* set actual buffer information to available buffer information */
        rba_IoExtCj135_SetAvlBuf(rba_IoExtCj135_RamMeas_Info_ast,idxDev_cu8);

        /* set DET error */
        RBA_IOEXTCJ135_DET_REPORTERROR(RBA_IOEXTCJ135_APP_ID_RAMFAIL,RBA_IOEXTCJ135_E_SPI_SEQUENCERESULT,idxDev_cu8)

    } /* end of else -> received bit is not set */

    /* This could be the first or second failed attempt to read the RAM bank
       Stop further transmission of RAM bank sequences.
       Switch to ACPTREQ_IDLE mode to allow the higher layers to request for
       changing the register bank values.*/

    rba_IoExtCj135_ChipState_aen[idxDev_cu8] = RBA_IOEXTCJ135_ACPTREQ_IDLE_E;

}/* end of rba_IoExtCj135_ChipState_RamFail()*/

#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H


#define  RBA_IOEXTCJ135_START_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H
/**
 **********************************************************************************************************************
 *
 *    CJ135 help function for searching the state words at the RAM when a RAM failure is seen.
 * \n This function searches from the end of the RAM for the state words (1 - 3) and stores them at the
 *    corresponding locations in RAM Buffer.
 *
 * \param[in]    idxDev_cu8       Index of selected device
 * \return     - none
 **********************************************************************************************************************
 */
FUNC(void, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_RamSearch(const uint8 idxDev_cu8)
{
    rba_IoExtCj135_Mode_ten  mode_en = RBA_IOEXTCJ135_MODE_RST_E;
    uint16     *ramRxBuf_pau16       = NULL_PTR;
    uint16      stateWord1_u16       = 0;
    uint16      stateWord2_u16       = 0;
    uint16      stateWord3_u16       = 0;
    uint8       indx_u8              = 0;
    uint8       rxBuf_idx_u8         = 0;
    uint8       spiErr_u8            = 0;
    uint8       idxRxBufPos_u8       = 0;
    uint8       ramFailpos_u8        = 0;
    uint8       idxActRamBuf_u8      = 0;

    /* get new receive ram bank */
    idxActRamBuf_u8 = rba_IoExtCj135_GetActBuf(rba_IoExtCj135_RamMeas_Info_ast,idxDev_cu8);

    /* load pointer to receive buffer */
    ramRxBuf_pau16 = (uint16*)&rba_IoExtCj135_RamBnk_cas[idxDev_cu8][idxActRamBuf_u8].rx_au16[1];

    /******************************************************************/
    /* MODE register value at RAM address 0; operation mode: FAILURE  */
    /******************************************************************/
    /* Get the mode of the measurement values irrespective of the failure position */
    /* validate for SPI errors */
    if(rba_IoExtCj135_IsOddParity(ramRxBuf_pau16[RBA_IOEXTCJ135_RAM_ADR_00]) == FALSE)
    {
        /* Even parity is seen. Communication error exists */
        spiErr_u8 = 1;
    }
    else
    {
        /* search from end of RAM until a value is unequal 0x0000 */
        for(rxBuf_idx_u8 = (uint8)RBA_IOEXTCJ135_RAM_ADR_63; rxBuf_idx_u8 > 0; rxBuf_idx_u8 --)
        {
            if(   (ramRxBuf_pau16[rxBuf_idx_u8] != (uint16)0x0000)
               && (ramRxBuf_pau16[rxBuf_idx_u8] != (uint16)0xFFFF)
              )
            {
                /* The position of last value unequal 0x0000 must be greater than 3           */
                /* (3 state words and at least one ADC value must be present at the RAM).     */
                /* HINT: Also the value 0xFFFF can be filled by CJ135 into an invalid RAM !!! */

                if( rxBuf_idx_u8 > 3)
                {
                    /* the found RAM content is unequal 0x0000, this must be state word 3 !!! */

                    /***********************************************************************/
                    /* Status word 3 value at RAM; operation mode: FAILURE                 */
                    /***********************************************************************/
                    if(rba_IoExtCj135_IsOddParity(ramRxBuf_pau16[rxBuf_idx_u8]) == FALSE)
                    {
                        /* Even parity is seen. Communication error exists */
                        spiErr_u8 = 1;
                    }
                    else
                    {
                        /* NO SPI Error*/
                        /* copy the validated status word 3 to local variable */
                        stateWord3_u16 = ramRxBuf_pau16[rxBuf_idx_u8];
                    }

                    /* from now on it is necessary to check whether the following RX positions belong */
                    /* to the answers of the read identifier command. In this case the index must be  */
                    /* decreased by another position in RX buffer.                                    */
                    idxRxBufPos_u8 = (rxBuf_idx_u8 - 1);

                    /***********************************************************************/
                    /* Status word 2 value at RAM; operation mode: FAILURE                 */
                    /***********************************************************************/
                    if(rba_IoExtCj135_IsOddParity(ramRxBuf_pau16[idxRxBufPos_u8]) == FALSE)
                    {
                        /* Even parity is seen. Communication error exists */
                        spiErr_u8 = 1;
                    }
                    else
                    {
                        /* NO SPI ERROR */
                        /* copy the validated status word 2 to the local variable */
                        stateWord2_u16 = ramRxBuf_pau16[idxRxBufPos_u8];
                    }

                    /* it is necessary to check whether the following RX positions belong             */
                    /* to the answers of the read identifier command. In this case the index must be  */
                    /* decreased by another position in RX buffer.                                    */
                    idxRxBufPos_u8--;

                    /***********************************************************************/
                    /* Status word 1 value at RAM; operation mode: FAILURE                 */
                    /***********************************************************************/
                    if(rba_IoExtCj135_IsOddParity(ramRxBuf_pau16[idxRxBufPos_u8]) == FALSE)
                    {
                        /* Even parity is seen. Communication error exists */
                        spiErr_u8 = 1;
                    }
                    else
                    {
                        /* NO SPI ERROR */
                        /* copy the validated status word 1 to the local variable */
                        stateWord1_u16 = ramRxBuf_pau16[idxRxBufPos_u8];
                    }

                    if (spiErr_u8 == 0)
                    {
                        /* NO SPI Error save last stored ADC value position in RAM (Failure Position) */
                        ramFailpos_u8 = idxRxBufPos_u8 - 1;

                        /* Only Validation of the measurement values is done here */
                        for(indx_u8 = (uint8)RBA_IOEXTCJ135_RAM_ADR_01; indx_u8 < ramFailpos_u8; indx_u8++)
                        {
                            if(rba_IoExtCj135_IsOddParity(ramRxBuf_pau16[indx_u8]) == FALSE)
                            {
                                /* Even parity is seen. Communication error exists */
                                spiErr_u8 = 1;
                                /* Exit For loop */
                                break;
                            }
                        } /* end of For loop (all  measurement values other than mode and status words */
                    } /* end of if(SPI error = FALSE) */

                    /* RAM search is completed */

                } /* end of if(rxBuf_idx_u8 > 3)*/
                else
                {
                    /* The found number of values in RAM (3 state words, even 1 ADC value and MODE   */
                    /* was not correct. Therefore no reliable data is in RAM.  */
                    /* Only set failure position to 1 and update new flag for mode,
                       without reading value from RAM address 0 (request of DE) */

                    /******************************************************************/
                    /* FAIL POSITION in any mode and operation mode: FAILURE          */
                    /******************************************************************/
                    ramFailpos_u8 = 1;
                    /* No valid measurement value information available */

                } /* End of rxBuf_idx_u8 < 3 */

                /* Exit For loop. End the RAM search.
                   A index with a non zero value is found and evaluated. */
                break;

            }/* end of else if(value != 0x00 && value != 0xFFFF) => An index with a non zero value is found*/
            else
            {
                /*This else is to avoid MISRA warning */
                /*do nothing*/
            }
        } /* end of FOR loop for searching RAM*/
    } /* end of No SPI error found in Mode value.*/

    /*********************** Now set all the status bits of the Evaluated RAM **********************/

    if(spiErr_u8 == 0)
    {
        /* NO SPI error -> use the validated mode value to extract the mode information from the 16bit info */
        /* MR12 RULE 10.5,10.8 VIOLATION: cast to enum value is a confirmed operation in the GetMode Macro here */
        mode_en = rba_IoExtCj135_GetMode(ramRxBuf_pau16[RBA_IOEXTCJ135_RAM_ADR_00]);

        switch(mode_en)
        {
            /* Copy the available RAM values into the RAM mirror */

            case RBA_IOEXTCJ135_MODE_SWTON_E:
            {
                /* MR12 RULE 11.3 VIOLATION: Casting to different object pointer type.
                   It is ensured that the pointers fit together            */
                ((rba_IoExtCj135_RamMapSwtOn_tst*)ramRxBuf_pau16)->State03_u16 = stateWord3_u16;

                /* MR12 RULE 11.3 VIOLATION: Casting to different object pointer type.
                   It is ensured that the pointers fit together            */
                ((rba_IoExtCj135_RamMapSwtOn_tst*)ramRxBuf_pau16)->State02_u16 = stateWord2_u16;

                /* MR12 RULE 11.3 VIOLATION: Casting to different object pointer type.
                   It is ensured that the pointers fit together            */
                ((rba_IoExtCj135_RamMapSwtOn_tst*)ramRxBuf_pau16)->State01_u16 = stateWord1_u16;
            }
            break;

            case RBA_IOEXTCJ135_MODE_WRMUP_E:
            {
                /* MR12 RULE 11.3 VIOLATION: Casting to different object pointer type.
                   It is ensured that the pointers fit together            */
                ((rba_IoExtCj135_RamMapWrmUp_tst*)ramRxBuf_pau16)->State03_u16 = stateWord3_u16;

                /* MR12 RULE 11.3 VIOLATION: Casting to different object pointer type.
                   It is ensured that the pointers fit together            */
                ((rba_IoExtCj135_RamMapWrmUp_tst*)ramRxBuf_pau16)->State02_u16 = stateWord2_u16;

                /* MR12 RULE 11.3 VIOLATION: Casting to different object pointer type.
                   It is ensured that the pointers fit together            */
                ((rba_IoExtCj135_RamMapWrmUp_tst*)ramRxBuf_pau16)->State01_u16 = stateWord1_u16;
            }
            break;

            case RBA_IOEXTCJ135_MODE_NORM1_E:
            {
               /* MR12 RULE 11.3 VIOLATION: Casting to different object pointer type.
                  It is ensured that the pointers fit together             */
               ((rba_IoExtCj135_RamMapNorm1_tst*)ramRxBuf_pau16)->State03_u16 = stateWord3_u16;

               /* MR12 RULE 11.3 VIOLATION: Casting to different object pointer type.
                  It is ensured that the pointers fit together             */
               ((rba_IoExtCj135_RamMapNorm1_tst*)ramRxBuf_pau16)->State02_u16 = stateWord2_u16;

               /* MR12 RULE 11.3 VIOLATION: Casting to different object pointer type.
                  It is ensured that the pointers fit together             */
               ((rba_IoExtCj135_RamMapNorm1_tst*)ramRxBuf_pau16)->State01_u16 = stateWord1_u16;
            }
            break;

            case RBA_IOEXTCJ135_MODE_NORM2_E:
            {
               /* MR12 RULE 11.3 VIOLATION: Casting to different object pointer type.
                  It is ensured that the pointers fit together             */
               ((rba_IoExtCj135_RamMapNorm2_tst*)ramRxBuf_pau16)->State03_u16 = stateWord3_u16;

               /* MR12 RULE 11.3 VIOLATION: Casting to different object pointer type.
                  It is ensured that the pointers fit together             */
               ((rba_IoExtCj135_RamMapNorm2_tst*)ramRxBuf_pau16)->State02_u16 = stateWord2_u16;

               /* MR12 RULE 11.3 VIOLATION: Casting to different object pointer type.
                  It is ensured that the pointers fit together             */
               ((rba_IoExtCj135_RamMapNorm2_tst*)ramRxBuf_pau16)->State01_u16 = stateWord1_u16;
            }
            break;

            case RBA_IOEXTCJ135_MODE_NORM3_E:
            {
               /* MR12 RULE 11.3 VIOLATION: Casting to different object pointer type.
                  It is ensured that the pointers fit together             */
               ((rba_IoExtCj135_RamMapNorm3_tst*)ramRxBuf_pau16)->State03_u16 = stateWord3_u16;

               /* MR12 RULE 11.3 VIOLATION: Casting to different object pointer type.
                  It is ensured that the pointers fit together             */
               ((rba_IoExtCj135_RamMapNorm3_tst*)ramRxBuf_pau16)->State02_u16 = stateWord2_u16;

               /* MR12 RULE 11.3 VIOLATION: Casting to different object pointer type.
                  It is ensured that the pointers fit together             */
               ((rba_IoExtCj135_RamMapNorm3_tst*)ramRxBuf_pau16)->State01_u16 = stateWord1_u16;
            }
            break;

            default:
            {
               /* this case will be executed if failure position is one */
            }
            break;
        }

        /* Clear SPI error bit */
        rba_IoExtCj135_ClrBit_u8( rba_IoExtCj135_RamMeas_Info_ast[idxDev_cu8][idxActRamBuf_u8].stflags_u8
                                 ,RBA_IOEXTCJ135_RAMBNK_STSPIERROR
                                );

    }/* End of no SPI error */
    else
    {
        /* SPI error exists -> set SPI error */
        rba_IoExtCj135_SetBit_u8( rba_IoExtCj135_RamMeas_Info_ast[idxDev_cu8][idxActRamBuf_u8].stflags_u8
                                 ,RBA_IOEXTCJ135_RAMBNK_STSPIERROR
                                );

        /* set DET error */
        RBA_IOEXTCJ135_DET_REPORTERROR(RBA_IOEXTCJ135_APP_ID_RAMFAILPOS,RBA_IOEXTCJ135_E_SPI_CHECKPARITY,idxDev_cu8)
    }

    /* Set the Status Flags of the Ram Bank evaluated. */
    rba_IoExtCj135_SetBit_u8( rba_IoExtCj135_RamMeas_Info_ast[idxDev_cu8][idxActRamBuf_u8].stflags_u8
                             ,RBA_IOEXTCJ135_RAMBNK_STVALIDITY
                            );

    /* Set the RAM failure bit */
    rba_IoExtCj135_SetBit_u8( rba_IoExtCj135_RamMeas_Info_ast[idxDev_cu8][idxActRamBuf_u8].stflags_u8
                             ,RBA_IOEXTCJ135_RAMBNK_STFAILURE
                            );

    /* Store the failure position */
    if(ramFailpos_u8 != 0)
    {
        rba_IoExtCj135_RamMeas_Info_ast[idxDev_cu8][idxActRamBuf_u8].failpos_u8 = ramFailpos_u8;
        /* set DET error */
        RBA_IOEXTCJ135_DET_REPORTERROR(RBA_IOEXTCJ135_APP_ID_RAMFAILPOS,ramFailpos_u8,0)
    }

    /* Show new set of measurement values are available. Clear Mode Read bit */
    rba_IoExtCj135_ClrBit_u8( rba_IoExtCj135_RamMeas_Info_ast[idxDev_cu8][idxActRamBuf_u8].stflags_u8
                             ,RBA_IOEXTCJ135_RAMBNK_STMODEREAD
                            );
    /* Store the time stamp of RAM measurement values */
    rba_IoExtCj135_RamMeas_Info_ast[idxDev_cu8][idxActRamBuf_u8].tiEvalTStmp_u32   = rba_IoExtCj135_TiTStmp_st.tiEvalBegin_u32;
    /* Set Data valid */
    rba_IoExtCj135_RamMeas_Info_ast[idxDev_cu8][idxActRamBuf_u8].stTStmpRead_u8    = RBA_IOEXTCJ135_TIMESTAMP_STVALIDITY_SET;
    /* Store the the current engine position time stamp */
    rba_IoExtCj135_RamMeas_Info_ast[idxDev_cu8][idxActRamBuf_u8].phiEvalTStmp_u32  = rba_IoExtCj135_TiTStmp_st.phiLastTStmp_u32;
    /* Set Data valid */
    rba_IoExtCj135_RamMeas_Info_ast[idxDev_cu8][idxActRamBuf_u8].stPhiTStmpRead_u8 = RBA_IOEXTCJ135_PHISTAMP_STVALIDITY_SET;
    /* set actual buffer information to available buffer information */
    rba_IoExtCj135_SetAvlBuf(rba_IoExtCj135_RamMeas_Info_ast,idxDev_cu8);
} /* end of function rba_IoExtCj135_RamSearch */

#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H


#define  RBA_IOEXTCJ135_START_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H
/**
 **********************************************************************************************************************
 *
 * CJ135 help function for checking the parity of a 16 bit value
 *
 * \param[in]    value_u16  16 bit value which should be checked for odd parity
 * \return       boolean    FALSE -> even parity,
 *                          TRUE  -> odd parity
 **********************************************************************************************************************
 */
static FUNC(boolean, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_IsOddParity(uint16 value_u16)
{
    value_u16 = value_u16 ^ (uint16)(value_u16 >> (uint16)0x0008);
    value_u16 = value_u16 ^ (uint16)(value_u16 >> (uint16)0x0004);
    value_u16 = value_u16 ^ (uint16)(value_u16 >> (uint16)0x0002);
    value_u16 = value_u16 ^ (uint16)(value_u16 >> (uint16)0x0001);
    return ((boolean)((value_u16 & (uint16)0x0001)!=(uint16)0));
}
#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H

/* #endif #if (RBA_IOEXTCJ135_MAX_NUM_DEV > 0) */
#endif

/*! @} */
