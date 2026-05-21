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
 * rba_IoExtFscSrv_ActvMethod          - read dram area out of the chip
 * rba_IoExtFscSrv_ActvMethodCallback  - callback after finished SPI transmission
 * rba_IoExtFscSrv_GetMethodError      - report errors which are occured during the method execution
 *--------------------------------------------------------------------------------------------------------------------
 */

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
 * \brief       rba_IoExtFscSrv_ActvMethod - transfer data to/from the chip RAM/Register
 *
 *              This function execute the selected method. This can be a read or write operation to chip dram area.
 *
 *              Ram areas:       eMGS625             eMGS3325
 *
 *                               0x000....0x03F      0x000....0x03F Data Ram Channel1
 *                               0x040....0x07F      0x040....0x07F Data Ram Channel2
 *                                                   0x080....0x0BF Data Ram Channel3
 *                               0x080....0x0FF      0x0C0....0x0FF free
 *                               0x100....0x11F      0x100....0x11F channel 1 register
 *                               0x120....0x13f      0x120....0x13f channel 2 register
 *                                                   0x140....0x153 channel 3 register
 *                               0x140....           0x154....      device register
 *
 *
 *              Read-Operation:  set spi command with given dram offset to each spi channel buffer
 *                               start spi transmission
 *                               later on in the callback the received data will be copied to the user buffer
 *
 *              Write-Operation: set spi command with given dram offset to each spi channel buffer
 *                               copy user buffer content to each spi channel of the spi sequence
 *                               start spi transmission
 *
 * \note        The dram offset can be changed during runtime.
 *              The user buffer location and transfer length is given during configuration time
 *              For the data transfer we use spi sequence with minimum 1 spi channel depending on the user buffer
 *              length.
 *
 * \param [in]  rba_IoExtFscSrv_MethodId_ten   idxMethod_en,         - index to used method
 * \param [in]  uint16                         idxDram_u16,          - word address of dram/register area
 * \param [in]  void                  (* const xCallback_pfct)(void) - callback after completion
 *
 * \return      Std_ReturnType
 * \retval      E_OK     = no error
 * \retval      E_NOT_OK = error during execution
 *********************************************************************************************************************
 */
#define  RBA_IOEXTFSCSRV_START_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"
Std_ReturnType rba_IoExtFscSrv_ActvMethod ( rba_IoExtFscSrv_MethodId_ten  idxMethod_en,
                                            uint16                        idxDram_u16,
                                            void                 (* const xCallback_pfct)(void)
                                          )
{
    uint16                             * datUserBuf_pv;                      /* ptr user buffer                      */
    const rba_IoExtFscSrv_MethodC_tst  * Method_pcst;                        /* ptr const method structure           */
    rba_IoExtFscSrv_Method_tst         * Method_pst;                         /* ptr var method structure             */
    const rba_IoExtFscSrv_RamCh_tst    * Ch_pcst;                            /* ptr first SPI channel                */

    uint16_least                         idxUserBuffer_qu16;
    uint16_least                         idxTXram_qu16;
    uint16_least                         idxDramPart_qu16;
    Std_ReturnType                       staExec_en = E_NOT_OK;

    /* ------------------------------------------------------------------------------------------------------------ */

    /* Make sure we are initialized */
    if ( RBA_IOEXTFSCSRV_STATE_INIEND1_DONE <= rba_IoExtFscSrv_stDriver_en )
    {
        /* Make sure we get valid input parameter */
        if ( rba_IoExtFscSrv_Pb_pcst->nrMethod_u16 > (uint16)idxMethod_en )
        {
            /* setup pointer to method control structures */
            Method_pcst = &rba_IoExtFscSrv_Pb_pcst->Method_pca[idxMethod_en];
            Method_pst  = &rba_IoExtFscSrv_Pb_pcst->Method_pa[idxMethod_en];

            /* get user buffer pointer of this method */
            /* MR12 RULE 11.5 VIOLATION:  user buffer are always 16bit alligned but they use diffent datatypes */
            datUserBuf_pv = (uint16 *)Method_pcst->datUserBuf_pv;

            /* Check if Method is valid - user buffer pointer is used as valid indication */
            if ( NULL_PTR != datUserBuf_pv)
            {
                /* -------------------------------------------------------------------------------------- */
                /* check if method is free - will be cleared by callback routine after completion         */
                /* -------------------------------------------------------------------------------------- */
                SchM_Enter_rba_IoExtFscSrv_MethodStatus();
                if( RBA_IOEXTFSCSRV_ITF_FREE == Method_pst->stItf_u16 )
                {
                    /* method free - then lock the method */
                    Method_pst->stItf_u16 = RBA_IOEXTFSCSRV_ITF_LOCK;

                    /* set indication to start the spi transmission */
                    staExec_en = E_OK;
                }
                SchM_Exit_rba_IoExtFscSrv_MethodStatus();

                /* check if exec indication was set before */
                if( E_OK == staExec_en )
                {
                    /* store the user callback */
                    Method_pst->xCallback_pfct = xCallback_pfct ;

                    /* setup chip dram index of first transmission part */
                    idxDramPart_qu16 = idxDram_u16;

                    /* setup user buffer index to first word of user buffer */
                    idxUserBuffer_qu16 = 0;

                    /* setup pointer to first SPI Channel of the method SPI sequence */
                    Ch_pcst = Method_pcst->Seq_st.Ch_pcst;

                    /* setup all SPI channel of the spi sequence for this method */
                    do
                    {
                        /* ------------------------------------------------------------------------------ */
                        /* update SPI command with the given chip DRAM address offset                     */
                        /* ------------------------------------------------------------------------------ */
                        /* clear offset part of the command */
                        Ch_pcst->dataTx_puo[0] &= (uint16)~RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_MSK;
                        /* set new offset part of the command */
                        Ch_pcst->dataTx_puo[0] |= (  (uint16)(idxDramPart_qu16 << RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_SHIFT)
                                                    & RBA_IOEXTFSCSRV_SPI_CMD_OFFSET_MSK
                                                  );
                        /* ------------------------------------------------------------------------------ */
                        /* if write method --> copy data from user buffer to spi buffer of the channel    */
                        /* ------------------------------------------------------------------------------ */
                        if ( RBA_IOEXTFSCSRV_SPI_CMD_WR_VAL == (  Ch_pcst->dataTx_puo[0]
                                                                & RBA_IOEXTFSCSRV_SPI_CMD_RW_MSK) )
                        {
                            /* set index to first data word behind the cmd inside the spi buffer */
                            idxTXram_qu16 = 1;

                            do
                            {
                                /* copy data from the user buffer to spi buffer*/
                                Ch_pcst->dataTx_puo[idxTXram_qu16] = datUserBuf_pv[idxUserBuffer_qu16];

                                idxUserBuffer_qu16++;
                                idxTXram_qu16++;
                            }
                            while (idxTXram_qu16 < (Ch_pcst->NumData_u16));
                        }

                        /* setup chip dram index for next spi channel - independent of usage */
                        idxDramPart_qu16 += (uint16)( Ch_pcst->NumData_u16 - 1 );

                        /* setup pointer to next channel of th sequence */
                        Ch_pcst = Ch_pcst->nextCh_pcst;
                    }
                    while ( NULL_PTR != Ch_pcst );  /* check if there is a next channel */

                    /* ---------------------------------------------------------------------------------- */
                    /* activate the SPI transmission                                                      */
                    /* ---------------------------------------------------------------------------------- */
                    staExec_en = Spi_RbTransmit(Method_pcst->Seq_st.Id_cu8);

                    if ( E_OK != staExec_en )
                    {
                        /* Transmission not started - clear the LOCK indication */
                        Method_pst->stItf_u16 = RBA_IOEXTFSCSRV_ITF_FREE;
                    }
                } /* if( E_OK == staExec_en ) */
            }  /* if ( NULL_PTR != datUserBuf_pv) */
        } /* if ( rba_IoExtFscSrv_Pb_pcst->nrMethod_u16 > idxMethod_en ) */

        /* -------------------------------------------------------------------------------------------------- */
        /* error during interface execution - set internal error bit                                          */
        /* - spi not started                                                                                  */
        /* - input parameter id is not suported in this config set                                            */
        /* - input parameter id is out of range                                                               */
        /* - interface called befor driver is ready                                                           */
        /* -------------------------------------------------------------------------------------------------- */
        if ( E_OK != staExec_en )
        {
            rba_IoExtFscSrv_SetCommonError( RBA_IOEXTFSCSRV_SERVICE_ID_ACTVMETHOD,
                                            RBA_IOEXTFSCSRV_ERROR_METHOD_POS);
        }
    } /* if ( RBA_IOEXTFSCSRV_STATE_INIEND1_DONE <= rba_IoExtFscSrv_stDriver_en ) */

    return(staExec_en);
}
#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"

/**
 *********************************************************************************************************************
 * \brief       rba_IoExtFscSrv_ActvMethod_Callback - evaluate finished spi transfer for the method
 *
 *              The function called after spi transmission of the method was finished.
 *              Check if the data was transfered successfully.
 *              In case of a read transfer the data is copied to the user buffer
 *              At least the optional user callback is called.
 *
 * \note        This function is running in the interrupt content of the SPI.
 *              It is call via a auto-generated callback which then call this routine with the correct
 *              Method id. So no check to method id is required.
 *
 * \note        A callback is always expcted because of the further activation by the user interface
 *              Therefore noch check is required to avoid bad calls.
 *
 * \param [in]  rba_IoExtFscSrv_MethodId_ten  idxMethod_en
 *
 *********************************************************************************************************************
 */
#define  RBA_IOEXTFSCSRV_START_SEC_CODE_FAST
#include "rba_IoExtFscSrv_MemMap.h"
void rba_IoExtFscSrv_ActvMethod_Callback(rba_IoExtFscSrv_MethodId_ten  idxMethod_en)
{
    uint16                             * datUserBuf_pv;                      /* ptr user buffer            */
    const rba_IoExtFscSrv_MethodC_tst  * Method_pcst;                        /* ptr const method structure */
    rba_IoExtFscSrv_Method_tst         * Method_pst;                         /* ptr var method structure   */
    const rba_IoExtFscSrv_RamCh_tst    * Ch_pcst;                            /* ptr first SPI channel      */

    uint16_least                         idxUserBuffer_qu16;
    uint16_least                         idxRXram_qu16;
    uint16_least                         xError_qu16 = RBA_IOEXTFSCSRV_SPI_ERROR_OK ;
#ifdef RBA_IOEXTFSCSRV_CFG_DEBUG_CALLBACK_ENABLE
    uint32                               tiClbkStart_u32 = MCU_RB_TIM0TICKS_TO_US( Mcu_Rb_GetSysTicks() );
#endif
    /* ------------------------------------------------------------------------------------------ */

    /* setup pointer to method control structures */
    Method_pcst = &rba_IoExtFscSrv_Pb_pcst->Method_pca[idxMethod_en];
    Method_pst  = &rba_IoExtFscSrv_Pb_pcst->Method_pa[idxMethod_en];

    /* get user buffer pointer of this method */
    /* MR12 RULE 11.5 VIOLATION:  user buffer are always 16bit alligned but they use diffent datatypes */
    datUserBuf_pv = (uint16 *)Method_pcst->datUserBuf_pv;

    /* set index to begin of user buffer */
    idxUserBuffer_qu16 = 0;

    /* setup pointer to first SPI Channel of the method SPI sequence */
    Ch_pcst = Method_pcst->Seq_st.Ch_pcst;

    /* loop over all spi channel of the spi sequence for this method */
    do
    {
        /* check always first received data word */
        if ( RBA_IOEXTFSCSRV_SPI_CHECK_WORD_OK != (Ch_pcst->dataRx_puo[0] & RBA_IOEXTFSCSRV_SPI_CHECK_WORD_MSK ) )
        {
            /* set SPI error bits*/
            xError_qu16 |= ( Ch_pcst->dataRx_puo[0] & RBA_IOEXTFSCSRV_SPI_ERROR_MSK );
        }

        /* set index to first data word behind the cmd inside the spi buffer */
        idxRXram_qu16 = 1;

        /* check if read or write command */
        if ( RBA_IOEXTFSCSRV_SPI_CMD_WR_VAL == ( Ch_pcst->dataTx_puo[0] & RBA_IOEXTFSCSRV_SPI_CMD_RW_MSK )  )
        {
            /* write command --> check all other received words of the spi channel against the  the check byte */
            do
            {
                if ( RBA_IOEXTFSCSRV_SPI_CHECK_WORD_OK != (  Ch_pcst->dataRx_puo[idxRXram_qu16]
                                                           & RBA_IOEXTFSCSRV_SPI_CHECK_WORD_MSK )
                   )
                {
                    /* set SPI error bits*/
                    xError_qu16 |= ( Ch_pcst->dataRx_puo[idxRXram_qu16] & RBA_IOEXTFSCSRV_SPI_ERROR_MSK );
                }
                idxRXram_qu16++;
            }
            while (idxRXram_qu16 < (Ch_pcst->NumData_u16));
        }
        else
        {
            /* read command --> copy received data to the user buffer */
            do
            {
                datUserBuf_pv[idxUserBuffer_qu16] = Ch_pcst->dataRx_puo[idxRXram_qu16];

                idxUserBuffer_qu16++;
                idxRXram_qu16++;
            }
            while (idxRXram_qu16 < (Ch_pcst->NumData_u16));
        }

        /* set pointer to next channel of the sequence */
        Ch_pcst = Ch_pcst->nextCh_pcst;

    }
    while ( NULL_PTR != Ch_pcst ); /* loop in case of next channel */

    /* ------------------------------------------------------------------------------------------ */
    /* store collected errors                                                                     */
    /* ------------------------------------------------------------------------------------------ */
    Method_pst->xError_u16 = (uint16)xError_qu16;

    /* ------------------------------------------------------------------------------------------ */
    /* call the configured user callback                                                          */
    /* ------------------------------------------------------------------------------------------ */
    if ( Method_pst->xCallback_pfct != NULL_PTR )
    {
        (Method_pst->xCallback_pfct)();
    }

    /* ------------------------------------------------------------------------------------------ */
    /* calculate complete callback time (including the time of the user callback)                 */
    /* ------------------------------------------------------------------------------------------ */
#ifdef RBA_IOEXTFSCSRV_CFG_DEBUG_CALLBACK_ENABLE
    Method_pst->tiClbk_u32 = MCU_RB_TIM0TICKS_TO_US( Mcu_Rb_GetSysTicks() ) - tiClbkStart_u32;
    if( Method_pst->tiClbk_u32 > Method_pst->tiClbkMax_u32 )
    {
        Method_pst->tiClbkMax_u32 = Method_pst->tiClbk_u32;
    }
#endif
    /* ------------------------------------------------------------------------------------------ */
    /* clear the LOCK indication                                                                  */
    /* ------------------------------------------------------------------------------------------ */
    Method_pst->stItf_u16 = RBA_IOEXTFSCSRV_ITF_FREE;
}
#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE_FAST
#include "rba_IoExtFscSrv_MemMap.h"

/**
 *********************************************************************************************************************
 * \brief       rba_IoExtFscSrv_GetMethodError  - return the current error state of the method
 *
 * \param [in]  rba_IoExtFscSrv_MethodId_ten   idxMethod_en, - index to used method
 * \param [out] uint32*                        xError_pu32   - location to store errors
 *
 *                                             +--> RBA_IOEXTFSCSRV_METHOD_ERROR_WORD -------------+
 *          RBA_IOEXTFSCSRV_METHOD_ERROR_MSK---+--> RBA_IOEXTFSCSRV_METHOD_ERROR_FRAME ---------+  |
 *                                             +--> RBA_IOEXTFSCSRV_METHOD_ERROR_CHKSYS  ----+  |  |
 *                                                                                           |  |  |
 *                                                                                           V  V  V
 *  +--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+
 *  | 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0|  |  |  |
 *  +--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+
 *   31                                              15                    8  7                    0
 *
 * \return      Std_ReturnType
 * \retval      E_OK     = no error
 * \retval      E_NOT_OK = error during execution
 *********************************************************************************************************************
 */
#define  RBA_IOEXTFSCSRV_START_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"
Std_ReturnType rba_IoExtFscSrv_GetMethodError (rba_IoExtFscSrv_MethodId_ten   idxMethod_en,
                                               uint32*                        xError_pu32
                                              )
{
    Std_ReturnType               staExec_en = E_NOT_OK;

    /* -------------------------------------------------------------------------------------------------- */

    /* Make sure we are initialized */
    if ( RBA_IOEXTFSCSRV_STATE_INIEND1_DONE <= rba_IoExtFscSrv_stDriver_en )
    {
        /* Make sure we get valid input parameter */
        if (   ( rba_IoExtFscSrv_Pb_pcst->nrMethod_u16 > (uint16)idxMethod_en )
            && ( NULL_PTR != xError_pu32)
           )
        {
            /* Check if Method is valid - user buffer pointer is used as valid indication */
            if ( NULL_PTR != rba_IoExtFscSrv_Pb_pcst->Method_pca[idxMethod_en].datUserBuf_pv)
            {
                SchM_Enter_rba_IoExtFscSrv_MethodError();

                /* copy error to user buffer */
                *xError_pu32 = (uint32)rba_IoExtFscSrv_Method_ast[idxMethod_en].xError_u16;

                /* clear error after read */
                rba_IoExtFscSrv_Method_ast[idxMethod_en].xError_u16 = 0u;

                SchM_Exit_rba_IoExtFscSrv_MethodError();

                staExec_en = E_OK;
            }
        }

        /* -------------------------------------------------------------------------------------------------- */
        /* error during interface execution - set internal error bit                                          */
        /* - input parameter is not used in htis config set                                                   */
        /* - input parameter is out of range                                                                  */
        /* - interface called befor driver is ready                                                           */
        /* -------------------------------------------------------------------------------------------------- */
        if ( E_OK != staExec_en )
        {
            rba_IoExtFscSrv_SetCommonError( RBA_IOEXTFSCSRV_SERVICE_ID_GETMETHODERROR,
                                            RBA_IOEXTFSCSRV_ERROR_GETMETHODERROR_POS);
        }
    } /* if ( RBA_IOEXTFSCSRV_STATE_INIEND1_DONE <= rba_IoExtFscSrv_stDriver_en ) */

    return(staExec_en);
}
#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"

/* RBA_IOEXTFSCSRV_ACTIVE */
#endif
