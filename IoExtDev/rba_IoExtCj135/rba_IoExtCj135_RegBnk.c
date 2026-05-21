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
 * local static variables
 **********************************************************************************************************************
 */

#define  RBA_IOEXTCJ135_START_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H

static VAR(rba_IoExtCj135_Mode_ten, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_DesiredMode_aen[RBA_IOEXTCJ135_MAX_NUM_DEV];

#define  RBA_IOEXTCJ135_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H

#define  RBA_IOEXTCJ135_START_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H

/**
 **********************************************************************************************************************
 *
 * This function transmits all the register bank sequences which were requested and those who
 * experienced an SPI error in the previous transmission.
 *
 * \param[in]    idxDev_cu8       Index of selected device
 * \return     - none
 **********************************************************************************************************************
 */
FUNC(void, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_RegBnk_Tx(const uint8 idxDev_cu8)
{
    uint32 spiSeqToBeSend_u32 = 0;
    uint8  regSeqCnt_u8       = 0;
    uint8  idxAvlRegBuf_u8    = 0;

    /* The sequences with SPI errors (from former transmission) should also be transmitted again.
       Hence add the sequences to be transmitted from SPI error variable and requested variable. */

    /* get available bank for reading old register data */
    idxAvlRegBuf_u8 = rba_IoExtCj135_GetAvlBuf(rba_IoExtCj135_RegBnk_ast,idxDev_cu8);

    spiSeqToBeSend_u32 = (   rba_IoExtCj135_RegBnkSeq_Req_au32[idxDev_cu8]
                           | rba_IoExtCj135_RegBnk_ast[idxDev_cu8][idxAvlRegBuf_u8].seqSpiErr_u32
                         );

    /* Loop through each SPI sequence */
    for(regSeqCnt_u8 = 0; regSeqCnt_u8 < (uint8)RBA_IOEXTCJ135_NUM_REG_SEQS_E; regSeqCnt_u8++)
    {
        /* check if the sequence shall be transmitted (Skip mode sequence) */
        if(   (rba_IoExtCj135_TstBitSet_u32( spiSeqToBeSend_u32, rba_IoExtCj135_RegSeq_cas[idxDev_cu8][regSeqCnt_u8].SeqIdBitPos_cu32))
           && (regSeqCnt_u8 != (uint8)RBA_IOEXTCJ135_SEQ_MODE_E)
          )
        {
            /* Register sequence was either requested or encountered an SPI error
               The sequence needs to be transmitted now. */
            if(Spi_RbTransmit(rba_IoExtCj135_RegSeq_cas[idxDev_cu8][regSeqCnt_u8].SeqId_cu16) != E_OK)
            {
                /* do not set SPI error. as it will be set in eval function when received bit is checked.*/
                /* set DET error */
                RBA_IOEXTCJ135_DET_REPORTERROR(RBA_IOEXTCJ135_APP_ID_REGBNK,RBA_IOEXTCJ135_E_SPI_TRANSMIT,idxDev_cu8)
            }
        } /* end of checking if request bit is set */
    } /* end of For loop of all registers (SPI sequences) */

    /* the mode sequence (take data) needs to be the last sequence transmitted */
    if(rba_IoExtCj135_TstBitSet_u32( spiSeqToBeSend_u32, rba_IoExtCj135_RegSeq_cas[idxDev_cu8][RBA_IOEXTCJ135_SEQ_MODE_E].SeqIdBitPos_cu32))
    {
        /* Just in case the function is called in chip state SPI error -> Set Take Data bit */
        rba_IoExtCj135_SetBit_u16( rba_IoExtCj135_RegCh_cas[idxDev_cu8][RBA_IOEXTCJ135_CH_MODE_E].Tx_cpu16[RBA_IOEXTCJ135_LOWBYTE]
                                  ,RBA_IOEXTCJ135_TAKEDATA_REG_BIT
                                 );

        /* Register sequence was either requested or encountered an SPI error
           The sequence needs to be transmitted now. */
        if(Spi_RbTransmit(rba_IoExtCj135_RegSeq_cas[idxDev_cu8][RBA_IOEXTCJ135_SEQ_MODE_E].SeqId_cu16) != E_OK)
        {
            /* do not set SPI error. as it will be set in eval function when received bit is checked.*/
            /* set DET error */
            RBA_IOEXTCJ135_DET_REPORTERROR(RBA_IOEXTCJ135_APP_ID_REGBNK,RBA_IOEXTCJ135_E_SPI_TRANSMIT,idxDev_cu8)
        }
        else /* prepare Heater mode */
        {
            /* read mode information to be send */
            /* MR12 RULE 10.5,10.8 VIOLATION: cast to enum value is a confirmed operation in the GetMode Macro here */
            rba_IoExtCj135_DesiredMode_aen[idxDev_cu8] = rba_IoExtCj135_GetMode(
                rba_IoExtCj135_RegCh_cas[idxDev_cu8][RBA_IOEXTCJ135_CH_MODE_E].Tx_cpu16[RBA_IOEXTCJ135_LOWBYTE]);

            /* call heater sub function for setting up the new operation mode */
            /* The MODE in the TX buffer will get activated in the next interrupt by the CJ135 */
            rba_IoExtCj135_Htr_SetMode(rba_IoExtCj135_DesiredMode_aen[idxDev_cu8], idxDev_cu8);
        }
    }
} /* end of function rba_IoExtCj135_RegBnk_Tx() */

#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H


#define  RBA_IOEXTCJ135_START_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H
/**
 **********************************************************************************************************************
 *
 *    This function evaluates the received buffer of the register bank sequences.
 * \n It checks for SPI errors and copies the successfully transmitted values into the software DSP mirror.
 *
 * \param[in]    idxDev_cu8       Index of selected device
 * \return     - none
 **********************************************************************************************************************
 */
FUNC(void, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_RegBnk_EvalRx (const uint8 idxDev_cu8)
{
    uint32  seqIdBitPos_cu32     = 0; /* SPI Sequence bit position                          */
    uint32  spiSeqToEvaluate_u32 = 0; /* SPI Sequences to be evaluated (bit coded variable) */
    uint32  spiSeqReceived_u32   = 0; /* SPI Sequences received (bit coded variable)        */
    uint32  spiErr_u32           = 0;
    uint16 *spiRxBuf_pau16       = NULL_PTR; /* Pointer to SPI receive buffer               */
    uint16 *spiTxBuf_pau16       = NULL_PTR; /* Pointer to SPI send buffer                  */
    uint8   regCha_cnt_u8        = 0; /* SPI Channel index                                  */
    uint8   regSeqCnt_u8         = 0; /* SPI Sequence index                                 */
    uint8   idxActRegBuf_u8      = 0;
    uint8   idxAvlRegBuf_u8      = 0;

    /************ Validate the received information of previously transmitted sequences ***********/

    /* set new bank for next cycle */
    rba_IoExtCj135_SetActBuf(rba_IoExtCj135_RegBnk_ast,idxDev_cu8);

    /* get new bank for storing register data */
    idxActRegBuf_u8 = rba_IoExtCj135_GetActBuf(rba_IoExtCj135_RegBnk_ast,idxDev_cu8);

    /* get available bank for reading old register data */
    idxAvlRegBuf_u8 = rba_IoExtCj135_GetAvlBuf(rba_IoExtCj135_RegBnk_ast,idxDev_cu8);

    /* make a copy of SPI error state prevents read modify write access */
    spiErr_u32 = rba_IoExtCj135_RegBnk_ast[idxDev_cu8][idxAvlRegBuf_u8].seqSpiErr_u32;

    /* copy all validity state bits from previous cycle */
    rba_IoExtCj135_SetBit_u32( rba_IoExtCj135_RegBnk_ast[idxDev_cu8][idxActRegBuf_u8].chValidity_u32
                              ,rba_IoExtCj135_RegBnk_ast[idxDev_cu8][idxAvlRegBuf_u8].chValidity_u32
                             );

    /* The sequences with SPI errors would have been transmitted in the previous raster.
       Hence accumulating the transmitted sequences from SPI error variable and requested variable. */
    spiSeqToEvaluate_u32 = rba_IoExtCj135_RegBnkSeq_Req_au32[idxDev_cu8] | spiErr_u32;

    /* check received Sequences */
    for(regSeqCnt_u8 = 0; regSeqCnt_u8 < (uint8)RBA_IOEXTCJ135_NUM_REG_SEQS_E; regSeqCnt_u8++)
    {
        seqIdBitPos_cu32 = rba_IoExtCj135_RegSeq_cas[idxDev_cu8][regSeqCnt_u8].SeqIdBitPos_cu32;

        /* check if sequence has to be evaluated */
        if(rba_IoExtCj135_TstBitSet_u32(spiSeqToEvaluate_u32,seqIdBitPos_cu32))
        {
            /* check if received bit is set*/
            if (Spi_GetSequenceResult(rba_IoExtCj135_RegSeq_cas[idxDev_cu8][regSeqCnt_u8].SeqId_cu16) == SPI_SEQ_OK)
            {
                /* set message as received */
                rba_IoExtCj135_SetBit_u32( spiSeqReceived_u32
                                          ,seqIdBitPos_cu32
                                         );
                /* Request bit for the sequence used by this channel is set -> Clear request bit */
                rba_IoExtCj135_ClrBit_u32( rba_IoExtCj135_RegBnkSeq_Req_au32[idxDev_cu8]
                                          ,seqIdBitPos_cu32
                                         );
            }
            else
            {
                /* set SPI error bit for the sequence not received */
                /* modify the copy to prevent read modify write access */
                rba_IoExtCj135_SetBit_u32( spiErr_u32
                                          ,seqIdBitPos_cu32
                                         );

                /* set DET error */
                RBA_IOEXTCJ135_DET_REPORTERROR(RBA_IOEXTCJ135_APP_ID_REGBNK,RBA_IOEXTCJ135_E_SPI_SEQUENCERESULT,idxDev_cu8)
            }
        }
    }

    /* Start validating the SPI channels of the previously transmitted register sequence */
    for(regCha_cnt_u8 = 0; regCha_cnt_u8 < RBA_IOEXTCJ135_NUM_REG_CHS; regCha_cnt_u8++)
    {
        /* get bit position of the sequence used by this channel */
        seqIdBitPos_cu32 = rba_IoExtCj135_RegCh_cas[idxDev_cu8][regCha_cnt_u8].SeqIdBitPos_cu32;

        /* check if received bit is set*/
        if(rba_IoExtCj135_TstBitSet_u32(spiSeqReceived_u32, seqIdBitPos_cu32))
        {
            /* Register sequence containing the actual channel was requested and received.
               so this channel is received and can be evaluated now. */

            /* set offset 1 for RX data since RX buffer [0] contains the value from former transmit */
            spiRxBuf_pau16 = &(rba_IoExtCj135_RegCh_cas[idxDev_cu8][regCha_cnt_u8].Rx_cpu16[1]);
            spiTxBuf_pau16 = &(rba_IoExtCj135_RegCh_cas[idxDev_cu8][regCha_cnt_u8].Tx_cpu16[0]);

            /* Check if the received check byte is correct and check if the received data is same as transmitted data */
            if(   (rba_IoExtCj135_TstCheckByte(spiRxBuf_pau16[RBA_IOEXTCJ135_HIGHBYTE]))
               && (rba_IoExtCj135_TstCheckByte(spiRxBuf_pau16[RBA_IOEXTCJ135_LOWBYTE]))
               && ((spiRxBuf_pau16[RBA_IOEXTCJ135_HIGHBYTE] & (uint16)0x00FF) == (spiTxBuf_pau16[RBA_IOEXTCJ135_HIGHBYTE] & (uint16)0x00FF))
               && ((spiRxBuf_pau16[RBA_IOEXTCJ135_LOWBYTE]  & (uint16)0x00FF) == (spiTxBuf_pau16[RBA_IOEXTCJ135_LOWBYTE]  & (uint16)0x00FF))
              )
            {
                /* NO SPI error */
                /* clear previous SPI error in case any error was set before */
                /* modify the copy to prevent read modify write access */
                rba_IoExtCj135_ClrBit_u32( spiErr_u32
                                          ,seqIdBitPos_cu32
                                         );

                /* copy the successfully transmitted data into DSP mirror. */
                rba_IoExtCj135_DspMirror_aun[idxDev_cu8][idxActRegBuf_u8].reg_st.reg_au16[regCha_cnt_u8] =
                    (  ((uint16)((spiRxBuf_pau16[RBA_IOEXTCJ135_HIGHBYTE] & (uint16)0x00FF) << (uint16)8))
                      |((uint16)( spiRxBuf_pau16[RBA_IOEXTCJ135_LOWBYTE]  & (uint16)0x00FF))
                    );

                /* Set the validity bit for this register value.*/
                rba_IoExtCj135_SetBit_u32( rba_IoExtCj135_RegBnk_ast[idxDev_cu8][idxActRegBuf_u8].chValidity_u32
                                          ,((uint32)1 << regCha_cnt_u8)
                                         );
            }
            else
            {
                /* set SPI error bit for the sequence */
                /* modify the copy to prevent read modify write access */
                rba_IoExtCj135_SetBit_u32( spiErr_u32
                                          ,seqIdBitPos_cu32
                                         );
                /* set DET error */
                RBA_IOEXTCJ135_DET_REPORTERROR(RBA_IOEXTCJ135_APP_ID_REGBNK,RBA_IOEXTCJ135_E_SPI_CHECKBYTE,idxDev_cu8)
            }
        } /* End of Received bit set and validating the previously transmitted register sequence */
        else /* channel has not been received in this cycle */
        {
            /* check if the value was valid -> copy content from old bank to new bank */
            if(rba_IoExtCj135_TstBitSet_u32( rba_IoExtCj135_RegBnk_ast[idxDev_cu8][idxActRegBuf_u8].chValidity_u32
                                            ,((uint32)1 << regCha_cnt_u8)
                                           )
              )
            {
                /* copy DSP mirror */
                rba_IoExtCj135_DspMirror_aun[idxDev_cu8][idxActRegBuf_u8].reg_st.reg_au16[regCha_cnt_u8] =
                    rba_IoExtCj135_DspMirror_aun[idxDev_cu8][idxAvlRegBuf_u8].reg_st.reg_au16[regCha_cnt_u8];
            }
        }
    } /*End of For loop of SPI sequence of Register Bank. */

    /* to ensure act mode register content check Act mode validity and Copy DSP Mirror content */
    if(rba_IoExtCj135_TstBitSet_u32( rba_IoExtCj135_RegBnk_ast[idxDev_cu8][idxAvlRegBuf_u8].chValidity_u32
                                    ,((uint32)1 << (uint32)RBA_IOEXTCJ135_REG_ACTMODE_E)
                                   )
      )
    {
        /* copy DSP mirror Act Mode entry */
        rba_IoExtCj135_DspMirror_aun[idxDev_cu8][idxActRegBuf_u8].reg_st.actmode_u16 =
            rba_IoExtCj135_DspMirror_aun[idxDev_cu8][idxAvlRegBuf_u8].reg_st.actmode_u16;
    }

    /* copy virtual register entry */
    rba_IoExtCj135_DspMirror_aun[idxDev_cu8][idxActRegBuf_u8].reg_st.virtual_u16 = rba_IoExtCj135_Req_Virtual_au16[idxDev_cu8];
    /* Set the validity bit for this register value.*/
    rba_IoExtCj135_SetBit_u32( rba_IoExtCj135_RegBnk_ast[idxDev_cu8][idxActRegBuf_u8].chValidity_u32
                              ,((uint32)1 << (uint32)RBA_IOEXTCJ135_REG_VIRTUAL1_E)
                             );

    /* copy SPI error information */
    rba_IoExtCj135_RegBnk_ast[idxDev_cu8][idxActRegBuf_u8].seqSpiErr_u32 = spiErr_u32;

    /* copy actual bank information to last bank information -> New data available */
    rba_IoExtCj135_SetAvlBuf(rba_IoExtCj135_RegBnk_ast,idxDev_cu8);

} /* end of validating register bank sequences transmitted previously.[rba_IoExtCj135_RegBnk_EvalRx()] */

#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H

/* #endif #if (RBA_IOEXTCJ135_MAX_NUM_DEV > 0) */
#endif

/*! @} */
