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
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "rba_IoExtFscSrv.h"
#ifdef RBA_IOEXTFSCSRV_ACTIVE
#ifdef RBA_IOEXTFSCSRV_CFG_REGMON_ENABLE
#include "rba_IoExtFscSrv_Prv.h"

/*
 ***************************************************************************************************
 * Global / Static variables
 ***************************************************************************************************
 */
#define RBA_IOEXTFSCSRV_START_SEC_VAR_INIT_UNSPECIFIED
#include "rba_IoExtFscSrv_MemMap.h"
rba_IoExtFscSrv_RegMon_tst rba_IoExtFscSrv_RegMon_st = { RBA_IOEXTFSCSRV_REGMON_TST_NULL };
#define RBA_IOEXTFSCSRV_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "rba_IoExtFscSrv_MemMap.h"

/*
 ***************************************************************************************************
 * Code
 ***************************************************************************************************
 */

/**
 *********************************************************************************************************************
 * \brief   rba_IoExtFscSrv_RegMon - Register monitoring:
 *
 *          - request of SPI transmission to read content of registers to be monitored
 *
 *          This function is called by rba_IoExtFscSrv_Proc every 10ms.
 *          After an SPI transmission the corresponding callback function is called.
 *
 * \note    no check against initialisation because internaly called function
 *
 *********************************************************************************************************************
 */
#define  RBA_IOEXTFSCSRV_START_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"
void rba_IoExtFscSrv_RegMon(void)
{
    const rba_IoExtFscSrv_RegMonC_tst * RegMon_pcst;           /* ptr to const regmon array element                 */
    Spi_DataType                      * dataRxTx_puo ;         /* ptr to spi transmit buffer                        */
    uint32                              i;

    /* ------------------------------------------------------------------------------------------------------------ */

    /* ------------------------------------------------------------------------------------------------------------ */
    /*                                                                                                              */
    /* Evaluate the last register check                                                                             */
    /*                                                                                                              */
    /* ------------------------------------------------------------------------------------------------------------ */
    /* setup pointer to currently handled regmon element */
    RegMon_pcst = &rba_IoExtFscSrv_Pb_pcst->RegMon_pca[rba_IoExtFscSrv_RegMon_st.idxCurr_u16];

    /* Get pointer to received SPI data */
    dataRxTx_puo = rba_IoExtFscSrv_Pb_pcst->Dev_pca[RegMon_pcst->idxDev_u8].SeqRegMon_st.Ch_pcst->dataRx_puo;

    /* check if REGMON sequence sent before **/
    if( rba_IoExtFscSrv_RegMon_st.stItf_u16 == RBA_IOEXTFSCSRV_ITF_LOCK )
    {
        /* CLEAR the send indication */
        rba_IoExtFscSrv_RegMon_st.stItf_u16 = RBA_IOEXTFSCSRV_ITF_FREE;

        /* Check if SPI transmission was successful and content of register match to expected value */
        if(   ( RBA_IOEXTFSCSRV_SPI_CHECK_WORD_OK !=  dataRxTx_puo[0] )
           || ( RegMon_pcst->regExpt_u16          != (dataRxTx_puo[1] & RegMon_pcst->dataMask_u16) )
          )
        {
            /* Received data don't match to expected values - store error */

            /* Save index and value if this was the first failure */
            if( 0xFFFFu == rba_IoExtFscSrv_RegMon_st.idxFailedFirst_u16 )
            {
                /* store first error */
                rba_IoExtFscSrv_RegMon_st.idxFailedFirst_u16 = rba_IoExtFscSrv_RegMon_st.idxCurr_u16;
                rba_IoExtFscSrv_RegMon_st.regFailedFirst_u16 = dataRxTx_puo[1];
            }
            else
            {
                /* store last error */
                rba_IoExtFscSrv_RegMon_st.idxFailedLst_u16 = rba_IoExtFscSrv_RegMon_st.idxCurr_u16;
                rba_IoExtFscSrv_RegMon_st.regFailedLst_u16 = dataRxTx_puo[1];
            }

            /* ==================================================================================================== */
            /* Set register monitoring error bit for all involved diagnosis instances                               */
            /* which use the device the register was read from                                                      */
            /* ==================================================================================================== */
            /* lock is outside the loop because of runtime in case of spinlock */
            SchM_Enter_rba_IoExtFscSrv_DiagInfo();

            for(i = 0; i < rba_IoExtFscSrv_Pb_pcst->nrDiag_u16; i++ )
            {
                /* Check if current instance uses this device */
                if( 0u != (rba_IoExtFscSrv_Pb_pcst->Diag_pca[i].Map_u16 & (uint16)(1uL << RegMon_pcst->idxDev_u8) ) )
                {
                    rba_IoExtFscSrv_Diag_ast[i].stCerr_u16 |= RBA_IOEXTFSCSRV_CERR_REGMON_MSK;
                }
            }

            SchM_Exit_rba_IoExtFscSrv_DiagInfo();
        }
        else
        {
            /* REGMON sequence not sent before                        */
            /* typically reached for the first call after ini         */
            /* --> nothing to do                                      */
        }
    }

    /* ------------------------------------------------------------------------------------------------------------ */
    /*                                                                                                              */
    /* prepare the next check                                                                                       */
    /*                                                                                                              */
    /*------------------------------------------------------------------------------------------------------------- */
    /* check if REGMON sequence can be send */
    if( rba_IoExtFscSrv_RegMon_st.stItf_u16 == RBA_IOEXTFSCSRV_ITF_FREE )
    {
        /* Select next register */
        rba_IoExtFscSrv_RegMon_st.idxCurr_u16++;

        /* check range of the regmon instances */
        if( (rba_IoExtFscSrv_Pb_pcst->nrRegMon_u16) <= rba_IoExtFscSrv_RegMon_st.idxCurr_u16 )
        {
            rba_IoExtFscSrv_RegMon_st.idxCurr_u16 = 0u;
        }

        /* -------------------------------------------------------------------------------------------------------- */
        /* setup pointer to currently handled regmon element                                                        */
        /*--------------------------------------------------------------------------------------------------------- */
        RegMon_pcst = &rba_IoExtFscSrv_Pb_pcst->RegMon_pca[rba_IoExtFscSrv_RegMon_st.idxCurr_u16];

        /* Get pointer to command SPI data */
        dataRxTx_puo = rba_IoExtFscSrv_Pb_pcst->Dev_pca[RegMon_pcst->idxDev_u8].SeqRegMon_st.Ch_pcst->dataTx_puo;

        /* Generate SPI-Read command from low byte of register address and store it in TX buffer */
        /* CMD  =   READ                                                                         */
        /*        | REGISTER_ADDRESS                                                             */
        /*        | TRANSFER_LENGTH                                                              */
        dataRxTx_puo[0] = (uint16)(  RBA_IOEXTFSCSRV_SPI_CMD_RD_VAL
                                   | (uint16)(   (0x100u + (uint16)RegMon_pcst->adrReg_u8)
                                              <<  RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT
                                             )
                                   | 0x0001u
                                  );

        if ( E_OK == Spi_RbTransmit(rba_IoExtFscSrv_Pb_pcst->Dev_pca[RegMon_pcst->idxDev_u8].SeqRegMon_st.Id_cu8) )
        {
            /* REGMON sequence transfered */
            rba_IoExtFscSrv_RegMon_st.stItf_u16 = RBA_IOEXTFSCSRV_ITF_LOCK;
        }
        else
        {
            /* set error indication because sequence not sent */
            rba_IoExtFscSrv_SetCommonError( RBA_IOEXTFSCSRV_SERVICE_ID_REGMON,
                                            RBA_IOEXTFSCSRV_ERROR_REGMON_POS);
        }
    }
    else
    {
        /* REGMON sequence not evaluated before              */
        /* probably scheduling to fast or the device to slow */
        /* --> nothing to do                                 */
    }
}
#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"

/* RBA_IOEXTFSCSRV_CFG_REGMON_ENABLE */
#endif
/* RBA_IOEXTFSCSRV_ACTIVE */
#endif
