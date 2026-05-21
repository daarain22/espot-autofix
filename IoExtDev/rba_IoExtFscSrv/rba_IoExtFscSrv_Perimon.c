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

/*--------------------------------------------------------------------------------------------------------------------
 * Content
 *
 * rba_IoExtFscSrv_CheckPmErrorIni
 * rba_IoExtFscSrv_CheckPmErrorRun
 *--------------------------------------------------------------------------------------------------------------------
 */
/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "rba_IoExtFscSrv.h"
#ifdef RBA_IOEXTFSCSRV_ACTIVE
#ifdef RBA_IOEXTFSCSRV_CFG_PERIMON_ENABLE
#include "rba_IoExtFscSrv_Prv.h"

/*
 ***************************************************************************************************
 * Code
 ***************************************************************************************************
 */

/**
 *********************************************************************************************************************
 * \brief       rba_IoExtFscSrv_CheckPmErrorIni - report error status during initialization
 *
 *              Check if there was any error during initialization.
 *              - check driver error status
 *              - check spi transmission during init time
 *
 * \param [in]   uint32           xDev_u32       index to used device (start with 0)
 * \param [out]  boolean        * xErrState_pb   pointer to result buffer (value is boolean) -> TRUE = Error
 *
 * \return      Std_ReturnType
 * \retval      E_OK     = no error
 * \retval      E_NOT_OK = error during execution
 *********************************************************************************************************************
 */
#define  RBA_IOEXTFSCSRV_START_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"
Std_ReturnType rba_IoExtFscSrv_CheckPmErrorIni (uint32 xDev_u32, boolean * xErrState_pb)
{
    const rba_IoExtFscSrv_RomCh_tst * Ch_pcst;                           /* ptr to first SPI channel */
    Std_ReturnType                    staExec_en = E_NOT_OK;

    /* ------------------------------------------------------------------------------------------------------------ */

    /* Make sure we are initialized */
    if ( RBA_IOEXTFSCSRV_STATE_INIT_DONE <= rba_IoExtFscSrv_stDriver_en )
    {
        /* Make sure we get valid input parameter */
        if (   ( rba_IoExtFscSrv_Pb_pcst->nrDev_u16 > xDev_u32 )
            && ( NULL_PTR != xErrState_pb)
           )
        {
            /* ptr to first SPI channel of last ini sequence */
            Ch_pcst = rba_IoExtFscSrv_Pb_pcst->Dev_pca[xDev_u32].SeqExe_st.Ch_pcst;

            /* clear error state before loop */
            *xErrState_pb = FALSE;

            /* check each cmd part of the EXE sequence against return pattern errors */
            do
            {
                if ( RBA_IOEXTFSCSRV_SPI_CHECK_WORD_OK != (  Ch_pcst->dataRx_puo[0]
                                                           & RBA_IOEXTFSCSRV_SPI_CHECK_WORD_MSK )
                   )
                {
                    *xErrState_pb = TRUE ;  /* report error */
                }
                /* load pointer of next channel of the sequence */
                Ch_pcst = Ch_pcst->nextCh_pcst;
            }
            /* check if last channel checked */
            while (Ch_pcst != NULL_PTR);

            /* set valid indication */
            staExec_en = E_OK;
        }

        /* -------------------------------------------------------------------------------------------------- */
        /* error during interface execution - set internal error bit                                          */
        /* - input parameter is out of range                                                                  */
        /* - interface called befor driver is ready                                                           */
        /* -------------------------------------------------------------------------------------------------- */
        if ( E_OK != staExec_en )
        {
            rba_IoExtFscSrv_SetCommonError( RBA_IOEXTFSCSRV_SERVICE_ID_CHECKPMERRORINI,
                                            RBA_IOEXTFSCSRV_ERROR_PERIMON_POS);
        }
    } /* if ( RBA_IOEXTFSCSRV_STATE_INIT_DONE <= rba_IoExtFscSrv_stDriver_en ) */


    return (staExec_en);
}
#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"

/**
 *********************************************************************************************************************
 * \brief  rba_IoExtFscSrv_CheckPmErrorRun - Check the partial reset status of FscSrv
 *
 *         This is done by checking the content of the SPI-config register
 *         against the reset value
 *
 *         !! be carefull: the routine evaluate the content of the SPI_CONFIG register
 *         !!              This content must be available in the data buffer of the second channel
 *         !!              at the second word inside the STA sequence.
 *
 * \param [in]   uint32           xDev_u32       index to used device (start with 0)
 * \param [out]  boolean        * xErrState_pb   pointer to result buffer (value is boolean) -> TRUE = Error
 *
 * \return      Std_ReturnType
 * \retval      E_OK     = no error
 * \retval      E_NOT_OK = error during execution
 *********************************************************************************************************************
 */
#define  RBA_IOEXTFSCSRV_START_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"
Std_ReturnType rba_IoExtFscSrv_CheckPmErrorRun (uint32 xDev_u32, boolean * xErrState_pb)
{
    const rba_IoExtFscSrv_DeviceC_tst   * Dev_pcst;                 /* ptr to device array element                  */
    Spi_DataType                        * dataRx_puo;               /* ptr to spi receive buffer                    */
    Std_ReturnType                        staExec_en  = E_NOT_OK;

    /* ------------------------------------------------------------------------------------------------------------ */

    /* Make sure we are initialized */
    if ( RBA_IOEXTFSCSRV_STATE_INIT_DONE <= rba_IoExtFscSrv_stDriver_en )
    {
        /* Make sure we get valid input parameter */
        if (   ( rba_IoExtFscSrv_Pb_pcst->nrDev_u16 > xDev_u32 )
            && ( NULL_PTR != xErrState_pb)
           )
        {
            Dev_pcst = &rba_IoExtFscSrv_Pb_pcst->Dev_pca[xDev_u32];

#ifdef RBA_IOEXTFSCSRV_CFG_SPIMODE_B
            /* setup pointer to received data of second channel of .._STA_..sequence */
            dataRx_puo = Dev_pcst->SeqSta_st.Ch_pcst->nextCh_pcst->dataRx_puo;
            /* Check if SPI_config register hold the reset value instead of the init value                   */
            /* this value is initialized once and not configurable                                           */
            /* reset  value = 0x000A                                                                         */
            /* config value = 0xXX21                                                                         */
            /* used mask    = 0x003F only check the lower 6 bits                                             */
            if (   (     0x0000u                           != (dataRx_puo[0] | dataRx_puo[1]) ) /* NO error if SPI never done before   */
                && (   ( RBA_IOEXTFSCSRV_SPI_CHECK_WORD_OK !=  dataRx_puo[0] )                  /* error if SPI checkbyte wrong        */
                    || ( Dev_pcst->regSpiConf_u16          !=  dataRx_puo[1] )                  /* error if value is not config        */
                   )
               )
            {
                *xErrState_pb = TRUE ;  /* report error */
            }
            else
            {
                *xErrState_pb = FALSE;  /* no error */
            }
#endif
#ifdef RBA_IOEXTFSCSRV_CFG_SPIMODE_A
            /* setup pointer to received data of second channel of .._STA_..sequence */
            dataRx_puo = Dev_pcst->SeqSta_st.Ch_pcst->dataRx_puo;
            /* Check if SPI_config register hold the reset value instead of the init value                   */
            /* this value is initialized once and not configurable                                           */
            /* reset  value = 0x000A                                                                         */
            /* config value = 0xXX21                                                                         */
            /* used mask    = 0x003F only check the lower 6 bits                                             */
            if (   (     0x0000u                           != (dataRx_puo[2] | dataRx_puo[3]) ) /* NO error if SPI never done before   */
                && (   ( RBA_IOEXTFSCSRV_SPI_CHECK_WORD_OK !=  dataRx_puo[2] )                  /* error if SPI checkbyte wrong        */
                    || ( Dev_pcst->regSpiConf_u16          !=  dataRx_puo[3] )                  /* error if value is not config        */
                   )
               )
            {
                *xErrState_pb = TRUE ;  /* report error */
            }
            else
            {
                *xErrState_pb = FALSE;  /* no error */
            }
#endif

            /* set valid indication */
            staExec_en = E_OK;
        }

        /* -------------------------------------------------------------------------------------------------- */
        /* error during interface execution - set internal error bit                                          */
        /* - input parameter is out of range                                                                  */
        /* - interface called befor driver is ready                                                           */
        /* -------------------------------------------------------------------------------------------------- */
        if ( E_OK != staExec_en )
        {
            rba_IoExtFscSrv_SetCommonError( RBA_IOEXTFSCSRV_SERVICE_ID_CHECKPMERRORRUN,
                                            RBA_IOEXTFSCSRV_ERROR_PERIMON_POS);
        }
    } /* if ( RBA_IOEXTFSCSRV_STATE_INIT_DONE <= rba_IoExtFscSrv_stDriver_en ) */

    return (staExec_en);
}
#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"

/* #ifdef RBA_IOEXTFSCSRV_CFG_PERIMON_ENABLE */
#endif
/* #ifdef RBA_IOEXTFSCSRV_ACTIVE */
#endif
