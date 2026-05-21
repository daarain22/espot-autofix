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
#include "rba_IoExtFscSrv_Prv.h"

/*
 ***************************************************************************************************
 * Code
 ***************************************************************************************************
 */

/**
 *********************************************************************************************************************
 * \brief   rba_IoExtFscSrv_Proc - scheduled process to get current chip status
 *
 *          The used SPI sequence read a couple of chip register and chip ram
 +          This received data will be evaluated and checked against errors.
 *          So we get the current chip status
 *
 * \ingroup grp_Proc_Cycl
 *
 *********************************************************************************************************************
 */
#define  RBA_IOEXTFSCSRV_START_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"
void rba_IoExtFscSrv_Proc(void)
{
    Spi_DataType                  * dataRx_puo;                       /* ptr to RX buffer                  */

    uint16_least                    stSpiReceive_qu16;
    uint16_least                    stCerr_qu16;                      /* common diagnosis bits             */
    uint16_least                    i;

    uint16_least                    xDev_qu16;                        /* loop counter */

    /*----------------------------------------------------------------------------------------------------*/

    /*----------------------------------------------------------------------------------------------------*/
    /* first evaluate the result of the last sent sequence (but not in the first and second schedule      */
    /*----------------------------------------------------------------------------------------------------*/
    if ( RBA_IOEXTFSCSRV_STATE_READY_2 == rba_IoExtFscSrv_stDriver_en )
    {
        for ( xDev_qu16 = 0 ; xDev_qu16 < rba_IoExtFscSrv_Pb_pcst->nrDev_u16 ; xDev_qu16++ )
        {
		    /* reset error info */
            stCerr_qu16 = 0;

            /* setup pointer to received data of first channel of Sta sequence */
            dataRx_puo = rba_IoExtFscSrv_Pb_pcst->Dev_pca[xDev_qu16].SeqSta_st.Ch_pcst->dataRx_puo;

            /* update errors from chip ( OT,UVBOOST,UVUCC5,UVVCCP ) from driver status register*/
            stCerr_qu16 |= dataRx_puo[1] & RBA_IOEXTFSCSRV_REG_DSR_ERROR1_MSK;

            /* get current SPI error state */
            stSpiReceive_qu16 = dataRx_puo[0];

            /* setup pointer to received data of third channel of Sta sequence */
            dataRx_puo = rba_IoExtFscSrv_Pb_pcst->Dev_pca[xDev_qu16].SeqSta_st.Ch_pcst->nextCh_pcst->nextCh_pcst->dataRx_puo;

            /* update errors from chip ( LOSSCLK ) from driver status register*/
            stCerr_qu16 |= (uint16)( (dataRx_puo[1] & RBA_IOEXTFSCSRV_REG_BCR_LOC_MSK)
                                      <<
                                     (RBA_IOEXTFSCSRV_CERR_LOSSCLK_POS - RBA_IOEXTFSCSRV_REG_BCR_LOC_POS )
                                   );

            /* get current SPI error state */
            stSpiReceive_qu16 |= dataRx_puo[0];

            /* update spi errors from current transfers */
            stCerr_qu16 |= (uint16)( (stSpiReceive_qu16 & RBA_IOEXTFSCSRV_REG_SER_WORD_ERR_MSK)
                                      <<
                                     (RBA_IOEXTFSCSRV_CERR_SPI_WORD_POS - RBA_IOEXTFSCSRV_REG_SER_WORD_ERR_POS)
                                   );
            stCerr_qu16 |= (uint16)( (stSpiReceive_qu16 & RBA_IOEXTFSCSRV_REG_SER_FRAME_ERR_MSK)
                                      <<
                                     (RBA_IOEXTFSCSRV_CERR_SPI_FRAME_POS - RBA_IOEXTFSCSRV_REG_SER_FRAME_ERR_POS)
                                   );
            stCerr_qu16 |= (uint16)( (stSpiReceive_qu16 & RBA_IOEXTFSCSRV_REG_SER_CLOCK_ERR_MSK)
                                      <<
                                     (RBA_IOEXTFSCSRV_CERR_SPI_CKSYS_POS - RBA_IOEXTFSCSRV_REG_SER_CLOCK_ERR_POS)
                                   );

            /*----------------------------------------------------------------------------------------*/
            /* store errors for the rba_IoExtFscSrv_GetDiagInfo interface                             */
            /*----------------------------------------------------------------------------------------*/
            /* lock is outside the loop because of runtime in case of spinlock */
            SchM_Enter_rba_IoExtFscSrv_DiagInfo();

            /* copy the error information to several instances of central errors */
            for ( i = 0; i < rba_IoExtFscSrv_Pb_pcst->nrDiag_u16; i++ )
            {
                /* Check if current instance uses this device */
                if ( 0u != ( rba_IoExtFscSrv_Pb_pcst->Diag_pca[i].Map_u16 & (uint16)(1uL << xDev_qu16) ) )
                {
                    rba_IoExtFscSrv_Diag_ast[i].stCerr_u16 |= (uint16)stCerr_qu16;
                }
            }

            SchM_Exit_rba_IoExtFscSrv_DiagInfo();
        }
    }
    else if ( RBA_IOEXTFSCSRV_STATE_READY_1 == rba_IoExtFscSrv_stDriver_en )
    {
        /* nothing to evaluate at the second call of the process   */
        /* because returned data hold expected error from ini time */
        /* which ar not important for the user                     */
        rba_IoExtFscSrv_stDriver_en = RBA_IOEXTFSCSRV_STATE_READY_2;
    }
    else if ( RBA_IOEXTFSCSRV_STATE_READY == rba_IoExtFscSrv_stDriver_en )
    {
        /* nothing to evaluate at the first call of the process  */
        /* because no sequence is sent before                    */
        rba_IoExtFscSrv_stDriver_en = RBA_IOEXTFSCSRV_STATE_READY_1;
    }
    else
    {
        /* else is only a ERROR state which is never reached - only for MISRA  */
    }

    /*----------------------------------------------------------------------------------------------------*/
    /* second send next sequence                                                                          */
    /*----------------------------------------------------------------------------------------------------*/
    if ( RBA_IOEXTFSCSRV_STATE_READY <= rba_IoExtFscSrv_stDriver_en )
    {
        for ( xDev_qu16 = 0 ; xDev_qu16 < rba_IoExtFscSrv_Pb_pcst->nrDev_u16 ; xDev_qu16++ )
        {
            if ( E_OK != Spi_RbTransmit(rba_IoExtFscSrv_Pb_pcst->Dev_pca[xDev_qu16].SeqSta_st.Id_cu8) )
            {
                /* set error indication because chip status cannot be detected */
                rba_IoExtFscSrv_SetCommonError( RBA_IOEXTFSCSRV_SERVICE_ID_PROC,
                                                RBA_IOEXTFSCSRV_ERROR_PROC_POS);
            }
        }

        #ifdef RBA_IOEXTFSCSRV_CFG_REGMON_ENABLE
        /* Register monitoring */
        rba_IoExtFscSrv_RegMon();
        #endif
    }
}
#define RBA_IOEXTFSCSRV_STOP_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"


/* RBA_IOEXTFSCSRV_ACTIVE */
#endif
