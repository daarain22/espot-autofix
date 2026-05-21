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
 * rba_IoExtFscSrv_WRStartReg         - main function
 * rba_IoExtFscSrv_Str_Callback       - callback after SPI transmission
 * rba_IoExtFscSrv_WRStartRegError    - report errors which are occured during the execution
 * rba_IoExtFscSrv_RDStartReg         - return current value of register mirror
 *--------------------------------------------------------------------------------------------------------------------
 */

/*
 *********************************************************************************************************************
 * Includes
 *********************************************************************************************************************
 */

#include "rba_IoExtFscSrv.h"
#ifdef RBA_IOEXTFSCSRV_ACTIVE
#include "rba_IoExtFscSrv_Prv.h"

/*
 *********************************************************************************************************************
 * Code
 *********************************************************************************************************************
 */

/**
 *********************************************************************************************************************
 * \brief       rba_IoExtFscSrv_WRStartReg - bit access to Start register
 *
 *              The new value is bit coded by value and mask. Nevertheless the access to the register must be done
 *              via word access. Therefore the new bit value will be first written to the last sent
 *              word value and transfered afterward to the register.
 *
 *              The parameter value/mask is bit coded
 *
 *              |<-- start sensitivity seq 1 -->|<-- start sensitivity seq 0 -->|
 *              +---+---+---+---+---+---+---+---+---+---+---+---+---+---+---+---+
 *              |(8)|(7)| 6 | 5 | 4 | 3 | 2 | 1 |(8)|(7)| 6 | 5 | 4 | 3 | 2 | 1 |
 *              +---+---+---+---+---+---+---+---+---+---+---+---+---+---+---+---+
 *              :                               :                               :
 *              :                               :                               :
 *              |<-- start sensitivity seq 1 -->|<-- start sensitivity seq 0 -->|
 *              +---+---+---+---+---+---+---+---+---+---+---+---+---+---+---+---+
 *  eg: 3325    | 8 | 7 | 6 | 5 | 4 | 3 | 2 | 1 | 8 | 7 | 6 | 5 | 4 | 3 | 2 | 1 |
 *              +---+---+---+---+---+---+---+---+---+---+---+---+---+---+---+---+
 *              :                               :                               :
 *              :................               :........                       :
 *                              :                       :                       :
 *                              |<- start sensi seq 1 ->|<- start sensi seq 0 ->|
 *              +---+---+---+---+---+---+---+---+---+---+---+---+---+---+---+---+
 *  eg: 625     |   |   |   |   | 6 | 5 | 4 | 3 | 2 | 1 | 6 | 5 | 4 | 3 | 2 | 1 |
 *              +---+---+---+---+---+---+---+---+---+---+---+---+---+---+---+---+
 *
 *
 * \note        Only the bits witch are given by the xMask_u16 are updated with the bits given by xValue_u16
 *
 * \note        The register is locked after init. Therfore the register must be unlocked before the write
 *              and locked afterwards.
 *
 * \param [in]  uint16          xDev_u16,              first chip    is 0
 * \param [in]  uint16          xCha_u16,              first channel is 1
 * \param [in]  uint16          xValue_u16,            bit coded value
 * \param [in]  uint16          xMask_u16,             bit coded update mask
 * \param [in]  void   (* const xCallback_pfct)(void)  pointer to callback routine
 *
 * \return      Std_ReturnType
 * \retval      E_OK     = no error
 * \retval      E_NOT_OK = error during execution
 *********************************************************************************************************************
 */
#define  RBA_IOEXTFSCSRV_START_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"
Std_ReturnType rba_IoExtFscSrv_WRStartReg( uint16          xDev_u16,
                                           uint16          xCha_u16,
                                           uint16          xValue_u16,
                                           uint16          xMask_u16,
                                           void   (* const xCallback_pfct)(void)
                                         )
{
    const rba_IoExtFscSrv_DeviceC_tst   * Dev_pcst;              /* ptr to device array element                     */
    rba_IoExtFscSrv_StartReg_tst        * StartReg_pst;          /* ptr to startreg array element                   */
    const rba_IoExtFscSrv_StartRegC_tst * StartReg_pcst;         /* ptr to startreg array element                   */
    Spi_DataType                        * dataTx_puo;            /* ptr to spi transmit buffer                      */
    uint16                                xRegValue_u16;
    uint16                                xRegMask_u16;

    Spi_DataType                          dataTxReq_uo;          /* hold new value for startreg                     */
    Std_ReturnType                        staExec_en = E_NOT_OK;
    /* ------------------------------------------------------------------------------------------------------------ */

    /* Make sure we are initialized */
    if ( RBA_IOEXTFSCSRV_STATE_READY <= rba_IoExtFscSrv_stDriver_en )
    {
        /* Make sure we get valid device parameter */
        if ( rba_IoExtFscSrv_Pb_pcst->nrDev_u16 > xDev_u16)
        {
            /* setup pointer to device control structure */
            Dev_pcst = &rba_IoExtFscSrv_Pb_pcst->Dev_pca[xDev_u16];

            /* Make sure we get valid channel parameter */
            if (   ( 0                   <  xCha_u16 )
                && ( Dev_pcst->nrCha_u16 >= xCha_u16 )
               )
            {
                /* setup pointer to startreg control structure */
                StartReg_pst  = &Dev_pcst->Cha_pa[xCha_u16-1].StartReg_st;
                StartReg_pcst = &Dev_pcst->Cha_pca[xCha_u16-1].StartReg_st;

                /* -------------------------------------------------------------------------------------------- */
                /* translate the input values to register values                                                */
                /* -------------------------------------------------------------------------------------------- */
                /* first translate values for sequencer 0 */
                xRegValue_u16  = xValue_u16 & StartReg_pcst->mskSeq0_u16;
                xRegMask_u16   = xMask_u16  & StartReg_pcst->mskSeq0_u16;

                /* second translate values for sequencer 1 */
                xRegValue_u16 |= (xValue_u16 >> StartReg_pcst->shftSeq1_u16) & StartReg_pcst->mskSeq1_u16;
                xRegMask_u16  |= (xMask_u16  >> StartReg_pcst->shftSeq1_u16) & StartReg_pcst->mskSeq1_u16;

                /* -------------------------------------------------------------------------------------------- */
                /* check if method is free - will be cleared by callback routine after completion               */
                /* -------------------------------------------------------------------------------------------- */
                SchM_Enter_rba_IoExtFscSrv_StartRegStatus(); /*#################################################*/
                if( RBA_IOEXTFSCSRV_ITF_FREE == StartReg_pst->stItf_u16 )
                {
                    /* method not used - then lock the method */
                    StartReg_pst->stItf_u16 = RBA_IOEXTFSCSRV_ITF_LOCK;

                    /* set indication to start the spi transmission */
                    staExec_en = E_OK;
                }
                SchM_Exit_rba_IoExtFscSrv_StartRegStatus(); /*##################################################*/

                /* check if exec indication was set before */
                if( E_OK == staExec_en )
                {
                    /* store the user callback */
                    StartReg_pst->xCallback_pfct = xCallback_pfct;

                    /* Make sure channel is in use */
                    if( NULL_PTR != Dev_pcst->Cha_pca[xCha_u16-1].SeqStr_st.Ch_pcst )
                    {
#ifdef RBA_IOEXTFSCSRV_CFG_REGLOCK_ON
                        /* setup access to used spi sequence depending on the device channel */
                        dataTx_puo = Dev_pcst->Cha_pca[xCha_u16-1].SeqStr_st.Ch_pcst->nextCh_pcst->dataTx_puo;
#endif
#ifdef RBA_IOEXTFSCSRV_CFG_REGLOCK_OFF
                        /* setup access to used spi sequence depending on the device channel */
                        dataTx_puo = Dev_pcst->Cha_pca[xCha_u16-1].SeqStr_st.Ch_pcst->dataTx_puo;
#endif
                        /* calculate requested startreg value for spi transmit buffer */
                        dataTxReq_uo  = dataTx_puo[1];
                        dataTxReq_uo &= (uint16)~xRegMask_u16;            /* 1. clear masked bits in original value */
                        dataTxReq_uo |= (xRegValue_u16 & xRegMask_u16);   /* 2. write masked bits to original value */

                        /* ---------------------------------------------------------------------------------------- */
                        /* check if SPI transmission is required - only done if requested value for startreg        */
                        /* ---------------------------------------------------------------------------------------- */
                        if (dataTx_puo[1] == dataTxReq_uo )
                        {
                            /* no SPI transmission - requested value similar to register content */

                            /* ------------------------------------------------------------------------------------ */
                            /* call the configured callback of the caller                                           */
                            /* ------------------------------------------------------------------------------------ */
                            if ( NULL_PTR != StartReg_pst->xCallback_pfct )
                            {
                                (StartReg_pst->xCallback_pfct)();
                            }

                            /* ------------------------------------------------------------------------------------ */
                            /* clear the LOCK indication                                                            */
                            /* ------------------------------------------------------------------------------------ */
                            StartReg_pst->stItf_u16 = RBA_IOEXTFSCSRV_ITF_FREE;
                        }
                        else
                        {
                            /* transmission required  - requested value for the startreg */
                            dataTx_puo[1] = dataTxReq_uo;

                            staExec_en = Spi_RbTransmit(Dev_pcst->Cha_pca[xCha_u16-1].SeqStr_st.Id_cu8);

                            if ( E_OK != staExec_en )
                            {
                                /* clear the LOCK indication */
                                StartReg_pst->stItf_u16 = RBA_IOEXTFSCSRV_ITF_FREE;
                            }
                        }
                    }
                } /* if( E_OK == staExec_en ) */

            } /*  if (   ( 0                  <  xCha_u16 ) */
        } /*  if ( rba_IoExtFscSrv_Pb_pcst->nrDev_u16 > xDev_u16) */

        /* ------------------------------------------------------------------------------------------------------------ */
        /* error during interface execution - set internal error bit                                                    */
        /* - spi not started                                                                                            */
        /* - input parameter is out of range                                                                            */
        /* - interface called before driver is ready                                                                    */
        /* ------------------------------------------------------------------------------------------------------------ */
        if ( E_OK != staExec_en )
        {
            rba_IoExtFscSrv_SetCommonError( RBA_IOEXTFSCSRV_SERVICE_ID_WRSTARTREG,
                                            RBA_IOEXTFSCSRV_ERROR_WRSTARTREG_POS);
        }
    } /* if ( RBA_IOEXTFSCSRV_STATE_READY <= rba_IoExtFscSrv_stDriver_en ) */

    return(staExec_en);
}
#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"

/**
 *********************************************************************************************************************
 * \brief       rba_IoExtFscSrv_Str_Callback - called via SPI Interrupt after transmission
 *
 *              The function is called by SPI if the method transmission is finished.
 *              The first received byte is checked against SPI error
 *
 * \note        This function is running in the interrupt content of the SPI.
 *              It is call via a auto-generated callback which then call this routine with the correct
 *              device,channel . So no check to device,channel is required.
 *
 * \note        A callback is always expcted because of the further activation by the user interface
 *              Therefore noch check is required to avoid bad calls.
 *
 * \param [in]  uint16  xDev_u16,  first chip    is 0
 * \param [in]  uint16  xCha_u16,  first channel is 1
 *
 *********************************************************************************************************************
 */
#define  RBA_IOEXTFSCSRV_START_SEC_CODE_FAST
#include "rba_IoExtFscSrv_MemMap.h"
void rba_IoExtFscSrv_Str_Callback( uint16    xDev_u16,
                                   uint16    xCha_u16
                                 )
{
    const rba_IoExtFscSrv_DeviceC_tst   * Dev_pcst;              /* ptr to device array element                     */

    rba_IoExtFscSrv_StartReg_tst        * StartReg_pst;          /* ptr to startreg array element                   */
    Spi_DataType                        * dataRx_puo ;           /* ptr to spi receive buffer                       */

    uint16_least                          xError_qu16     = RBA_IOEXTFSCSRV_SPI_ERROR_OK ;

#ifdef RBA_IOEXTFSCSRV_CFG_DEBUG_CALLBACK_ENABLE
    uint32                                tiClbkStart_u32 = MCU_RB_TIM0TICKS_TO_US( Mcu_Rb_GetSysTicks() );
#endif
    /* ------------------------------------------------------------------------------------------------------------ */

    /* setup pointer to device control structure */
    Dev_pcst = &rba_IoExtFscSrv_Pb_pcst->Dev_pca[xDev_u16];

    /* setup pointer to startreg control structure */
    StartReg_pst = &Dev_pcst->Cha_pa[xCha_u16-1].StartReg_st;

#ifdef RBA_IOEXTFSCSRV_CFG_REGLOCK_ON
    /* setup pointer to received spi data - second channel of the spi sequence */
    dataRx_puo = Dev_pcst->Cha_pca[xCha_u16-1].SeqStr_st.Ch_pcst->nextCh_pcst->dataRx_puo;
#endif
#ifdef RBA_IOEXTFSCSRV_CFG_REGLOCK_OFF
    /* setup pointer to received spi data - second channel of the spi sequence */
    dataRx_puo = Dev_pcst->Cha_pca[xCha_u16-1].SeqStr_st.Ch_pcst->dataRx_puo;
#endif

    /* ------------------------------------------------------------------------------------------------------------ */
    /* check the received data against SPI error - both words of the spi-channel can be checked                     */
    /* ------------------------------------------------------------------------------------------------------------ */
    if (   ( RBA_IOEXTFSCSRV_SPI_CHECK_WORD_OK != (dataRx_puo[0] & RBA_IOEXTFSCSRV_SPI_CHECK_WORD_MSK ) )
        || ( RBA_IOEXTFSCSRV_SPI_CHECK_WORD_OK != (dataRx_puo[1] & RBA_IOEXTFSCSRV_SPI_CHECK_WORD_MSK ) )
       )
    {
        /* set SPI error bits */
        xError_qu16 |= ( dataRx_puo[0] & RBA_IOEXTFSCSRV_SPI_ERROR_MSK );
    }

    /* ------------------------------------------------------------------------------------------------------------ */
    /* store collected errors                                                                                       */
    /* ------------------------------------------------------------------------------------------------------------ */
    StartReg_pst->xError_u16 = (uint16)xError_qu16;

    /* ------------------------------------------------------------------------------------------------------------ */
    /* call the configured callback of the caller                                                                   */
    /* ------------------------------------------------------------------------------------------------------------ */
    if ( NULL_PTR != StartReg_pst->xCallback_pfct )
    {
        (StartReg_pst->xCallback_pfct)();
    }

    /* ------------------------------------------------------------------------------------------------------------ */
    /* calculate complete callback time (including the time of the user callback)                                   */
    /* ------------------------------------------------------------------------------------------------------------ */
#ifdef RBA_IOEXTFSCSRV_CFG_DEBUG_CALLBACK_ENABLE
    StartReg_pst->tiClbk_u32 = MCU_RB_TIM0TICKS_TO_US( Mcu_Rb_GetSysTicks() ) - tiClbkStart_u32;
    if( StartReg_pst->tiClbk_u32 > StartReg_pst->tiClbkMax_u32)
    {
        StartReg_pst->tiClbkMax_u32 = StartReg_pst->tiClbk_u32;
    }
#endif
    /* ------------------------------------------------------------------------------------------------------------ */
    /* clear the LOCK indication                                                                                    */
    /* ------------------------------------------------------------------------------------------------------------ */
    StartReg_pst->stItf_u16 = RBA_IOEXTFSCSRV_ITF_FREE;
}
#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE_FAST
#include "rba_IoExtFscSrv_MemMap.h"

/**
 *********************************************************************************************************************
 * \brief   rba_IoExtFscSrv_WRStartRegError - return the current error state of the WRStartReg interface
 *
 * \param [in]   uint16           xDev_u16      index to used device (start with 0)
 * \param [in]   uint16           xCha_u16      index to used device (start with 1)
 * \param [out]  uint32         * xError_pu32   pointer to result buffer (value is bit coded)
 *
 *                                           +--> RBA_IOEXTFSCSRV_STARTREG_ERROR_WORD -------------+
 *      RBA_IOEXTFSCSRV_STARTREG_ERROR_MSK---+--> RBA_IOEXTFSCSRV_STARTREG_ERROR_FRAME ---------+  |
 *                                           +--> RBA_IOEXTFSCSRV_STARTREG_ERROR_CHKSYS  ----+  |  |
 *                                                                                           |  |  |
 *                                                                                           V  V  V
 *  +--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+
 *  | 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0|  |  |  |
 *  +--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+
 *   31                                              15                    8  7                    0
 *
 * \return      Std_ReturnType
 * \retval      E_OK     = no error
 * \retval      E_NOT_OK = error during WRStartReg execution
 *********************************************************************************************************************
 */
#define  RBA_IOEXTFSCSRV_START_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"
Std_ReturnType rba_IoExtFscSrv_WRStartRegError ( uint16    xDev_u16,
                                                 uint16    xCha_u16,
                                                 uint32*   xError_pu32
                                               )
{
    const rba_IoExtFscSrv_DeviceC_tst   * Dev_pcst;              /* ptr to device array element                     */
    rba_IoExtFscSrv_StartReg_tst        * StartReg_pst;          /* ptr to startreg array element                   */
    Std_ReturnType                        staExec_en = E_NOT_OK;
    /* ------------------------------------------------------------------------------------------------------------ */

    /* Make sure we are initialized */
    if ( RBA_IOEXTFSCSRV_STATE_READY <= rba_IoExtFscSrv_stDriver_en )
    {
        /* Make sure we get valid device parameter */
        if ( rba_IoExtFscSrv_Pb_pcst->nrDev_u16 > xDev_u16)
        {
            /* setup pointer to device control structure */
            Dev_pcst = &rba_IoExtFscSrv_Pb_pcst->Dev_pca[xDev_u16];

            /* Make sure we get valid channel parameter */
            if (   ( 0                   <  xCha_u16 )
                && ( Dev_pcst->nrCha_u16 >= xCha_u16 )
               )
            {
                /* setup pointer to startreg control structure */
                StartReg_pst = &Dev_pcst->Cha_pa[xCha_u16-1].StartReg_st;

                SchM_Enter_rba_IoExtFscSrv_StartRegError();  /*#####################################################*/

                /* copy error to user buffer */
                *xError_pu32 = (uint32)StartReg_pst->xError_u16;

                /* clear error after read */
                StartReg_pst->xError_u16 = 0u;

                SchM_Exit_rba_IoExtFscSrv_StartRegError(); /*#######################################################*/

                staExec_en = E_OK;
            }
        }

        if ( E_OK != staExec_en )
        {
            /* -------------------------------------------------------------------------------------------------------- */
            /* error during interface execution - set internal error bit                                                */
            /* - wrong input parameter                                                                                  */
            /* - wrong driver state                                                                                     */
            /* -------------------------------------------------------------------------------------------------------- */
            rba_IoExtFscSrv_SetCommonError( RBA_IOEXTFSCSRV_SERVICE_ID_WRSTARTREGERROR,
                                            RBA_IOEXTFSCSRV_ERROR_WRSTARTREGERROR_POS);
        }
    } /* if ( RBA_IOEXTFSCSRV_STATE_READY <= rba_IoExtFscSrv_stDriver_en ) */

    return(staExec_en);
}

/**
 *********************************************************************************************************************
 * \brief   rba_IoExtFscSrv_RDStartReg - return the current value of the StartReg mirror
 *
 *          The function return the last sent value. There is no read of the register
 *          But you get only a value after minimum one successful write.
 *
 *                              |<- start sensi seq 1 ->|<- start sensi seq 0 ->|
 *              +---+---+---+---+---+---+---+---+---+---+---+---+---+---+---+---+
 *  eg: 625     |   |   |   |   | 6 | 5 | 4 | 3 | 2 | 1 | 6 | 5 | 4 | 3 | 2 | 1 | start_config_reg 625
 *              +---+---+---+---+---+---+---+---+---+---+---+---+---+---+---+---+
 *                              :                       :                       :
 *              ................:               ........:                       :
 *              :                               :                               :
 *              |<-- start sensitivity seq 1 -->|<-- start sensitivity seq 0 -->|
 *              +---+---+---+---+---+---+---+---+---+---+---+---+---+---+---+---+
 *  eg: 3325    | 8 | 7 | 6 | 5 | 4 | 3 | 2 | 1 | 8 | 7 | 6 | 5 | 4 | 3 | 2 | 1 | start_config_reg 3325
 *              +---+---+---+---+---+---+---+---+---+---+---+---+---+---+---+---+
 *              :                               :                               :
 *              +---+---+---+---+---+---+---+---+---+---+---+---+---+---+---+---+
 *  generic     |(8)|(7)| 6 | 5 | 4 | 3 | 2 | 1 |(8)|(7)| 6 | 5 | 4 | 3 | 2 | 1 |
 *              +---+---+---+---+---+---+---+---+---+---+---+---+---+---+---+---+
 *              |<-- start sensitivity seq 1 -->|<-- start sensitivity seq 0 -->|
 *
 * \param [in]  uint16  xDev_u16      - first chip    is 0
 * \param [in]  uint16  xCha_u16      - first channel is 1
 * \param [out] uint16* xDestPtr_pu16 - location to store result
 *
 * \return      Std_ReturnType
 * \retval      E_OK     = no error
 * \retval      E_NOT_OK = error during execution
 *********************************************************************************************************************
 */
Std_ReturnType rba_IoExtFscSrv_RDStartReg ( uint16    xDev_u16,
                                            uint16    xCha_u16,
                                            uint16 *  xDestPtr_pu16
                                          )
{
    const rba_IoExtFscSrv_DeviceC_tst   * Dev_pcst;              /* ptr to device array element                     */
    const rba_IoExtFscSrv_StartRegC_tst * StartReg_pcst;         /* ptr to startreg array element                   */
    Spi_DataType                        * dataRx_puo;            /* ptr to spi receive buffer                       */
    Spi_DataType                        * dataTx_puo;            /* ptr to spi transmit buffer                      */
    uint16                                xValue_u16;            /* translated return values                        */

    Std_ReturnType                        staExec_en = E_NOT_OK;

    /* ------------------------------------------------------------------------------------------------------------ */

    /* Make sure we are initialized */
    if ( RBA_IOEXTFSCSRV_STATE_READY <= rba_IoExtFscSrv_stDriver_en )
    {
        /* Make sure we get valid device parameter */
        if (    (rba_IoExtFscSrv_Pb_pcst->nrDev_u16 > xDev_u16)
             && ( NULL_PTR != xDestPtr_pu16 )
           )
        {
            /* setup pointer to device control structure */
            Dev_pcst = &rba_IoExtFscSrv_Pb_pcst->Dev_pca[xDev_u16];

            /* Make sure we get valid channel parameter */
            if (   ( 0                   <  xCha_u16 )
                && ( Dev_pcst->nrCha_u16 >= xCha_u16 )
               )
            {
                StartReg_pcst = &Dev_pcst->Cha_pca[xCha_u16-1].StartReg_st;

                /* Make sure channel is in use */
                if( NULL_PTR != Dev_pcst->Cha_pca[xCha_u16-1].SeqStr_st.Ch_pcst )
                {

#ifdef RBA_IOEXTFSCSRV_CFG_REGLOCK_ON
                    /* setup access to used spi sequence depending on the device channel */
                    dataRx_puo = Dev_pcst->Cha_pca[xCha_u16-1].SeqStr_st.Ch_pcst->nextCh_pcst->dataRx_puo;
                    dataTx_puo = Dev_pcst->Cha_pca[xCha_u16-1].SeqStr_st.Ch_pcst->nextCh_pcst->dataTx_puo;
#endif
#ifdef RBA_IOEXTFSCSRV_CFG_REGLOCK_OFF
                    /* setup access to used spi sequence depending on the device channel */
                    dataRx_puo = Dev_pcst->Cha_pca[xCha_u16-1].SeqStr_st.Ch_pcst->dataRx_puo;
                    dataTx_puo = Dev_pcst->Cha_pca[xCha_u16-1].SeqStr_st.Ch_pcst->dataTx_puo;
#endif
                    /* ------------------------------------------------------------------------------------------------ */
                    /* returnval ok if there was no write transmit before (initvalues used)                             */
                    /* or  the last transmit was successful                                                             */
                    /* in all others cases we did not know the value of the chip and return E_NOT_OK and noq values     */
                    /* ------------------------------------------------------------------------------------------------ */
                    if (   (   ( 0x0000u                           ==  dataRx_puo[0]                                        )
                            && ( 0x0000u                           ==  dataRx_puo[1]                                        )
                           )
                        || (   ( RBA_IOEXTFSCSRV_SPI_CHECK_WORD_OK == (dataRx_puo[0] & RBA_IOEXTFSCSRV_SPI_CHECK_WORD_MSK ) )
                            && ( RBA_IOEXTFSCSRV_SPI_CHECK_WORD_OK == (dataRx_puo[1] & RBA_IOEXTFSCSRV_SPI_CHECK_WORD_MSK ) )
                           )
                       )
                    {
                        /* -------------------------------------------------------------------------------------------- */
                        /* translate the register values to generic output format                                       */
                        /* -------------------------------------------------------------------------------------------- */
                        /* first translate values for sequencer 0 */
                        xValue_u16  = (dataTx_puo[1] & StartReg_pcst->mskSeq0_u16);

                        /* second translate values for sequencer 1 */
                        xValue_u16 |= (uint16)((dataTx_puo[1] & StartReg_pcst->mskSeq1_u16) << StartReg_pcst->shftSeq1_u16);

                        /* -------------------------------------------------------------------------------------------- */
                        /* return last written register content                                                         */
                        /* -------------------------------------------------------------------------------------------- */
                        *xDestPtr_pu16 = xValue_u16;

                        staExec_en = E_OK;
                    }
                }
            }
        }

        if ( E_OK != staExec_en )
        {
            /* -------------------------------------------------------------------------------------------------------- */
            /* error during interface execution - set internal error bit                                                */
            /* - wrong input parameter                                                                                  */
            /* - wrong driver state                                                                                     */
            /* -------------------------------------------------------------------------------------------------------- */
            rba_IoExtFscSrv_SetCommonError( RBA_IOEXTFSCSRV_SERVICE_ID_RDSTARTREG,
                                            RBA_IOEXTFSCSRV_ERROR_RDSTARTREG_POS);
        }
    } /* if ( RBA_IOEXTFSCSRV_STATE_READY <= rba_IoExtFscSrv_stDriver_en ) */

    return(staExec_en);
}

#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"

/* RBA_IOEXTFSCSRV_ACTIVE */
#endif
