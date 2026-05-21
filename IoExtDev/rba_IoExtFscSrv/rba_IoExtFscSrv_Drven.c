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
 * rba_IoExtFscSrv_RDDrven          - main function
 * rba_IoExtFscSrv_Dve_Callback     - callback after SPI transmission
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
 * \brief       rba_IoExtFscSrv_RDDrven - return status of DriveEnable pin
 *
 *              activate SPI transmission to read Status register which hold the DRVEN bit
 *              store status of drive enable line by overwriting the old content
 *
 *              driver_status register (0x1D2)
 *              +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+
 *              | 15  | 14  | 13  | 12  | 11  | 10  |  9  |  8  |  7  |  6  |  5  |  4  |  3  |  2  |  1  |  0  |
 *              +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+=====+-----+-----+-----+-----+
 *              |                                                     |loss |DrvEn|DrvEn|Over |Uv   |Uv   |Uv   |
 *              |<-------------------- 00000000 --------------------->|of   |latch|value|temp |boost|ucc5 |vccp |
 *              |                                                     |clock|     |     |     |     |     |     |
 *              +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+=====+-----+-----+-----+-----+
 *                                                                                   |
 *                                                                                   +------------------------+
 *                                                                                                            |
 *                                                                                                            V
 *              +--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+
 *              | 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0|  |
 *              +--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+
 *               31                   24 23                   16 15                    8  7                    0
 *
 * \param [in]  uint32        xDev_u16,              - device number ( 0 for the first device)
 * \param [in]  sint32 *      datUserBuf_ps32,       - data buffer for the result
 * \param [in]  void  (*const xCallback_pfct)(void)  - user callback (NULL_PTR in case of no callback)
 *
 * \note        In case something wrong during transmission the user buffer will not be updated
 *
 * \return      Std_ReturnType
 * \retval      E_OK     = no error
 * \retval      E_NOT_OK = error during execution
 *********************************************************************************************************************
 */
#define  RBA_IOEXTFSCSRV_START_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"
Std_ReturnType rba_IoExtFscSrv_RDDrven( uint16  xDev_u16,
                                        sint32* datUserBuf_ps32,
                                        void   (* const xCallback_pfct)(void))
{
    const rba_IoExtFscSrv_DeviceC_tst  * Dev_pcst;     /* ptr to device structure  */
    rba_IoExtFscSrv_DrvenStatus_tst    * Drven_pst;    /* ptr to drven structure   */

    Std_ReturnType                       staExec_en = E_NOT_OK;
    /* -------------------------------------------------------------------------------------------------- */

    /* Make sure we are initialized */
    if ( RBA_IOEXTFSCSRV_STATE_INIEND1_DONE <= rba_IoExtFscSrv_stDriver_en )
    {
        /* Make sure we get valid input parameter */
        if (   ( rba_IoExtFscSrv_Pb_pcst->nrDev_u16 > xDev_u16 )
            && ( NULL_PTR                          != datUserBuf_ps32 )
           )
        {
            /* setup pointer to device control structures FLASH */
            Dev_pcst = &rba_IoExtFscSrv_Pb_pcst->Dev_pca[xDev_u16];

            /* setup pointer to drven control structures RAM */
            Drven_pst = &rba_IoExtFscSrv_Pb_pcst->Dev_pa[xDev_u16].DrvEn_st;

            /* ------------------------------------------------------------------------------------------ */
            /* check if method is free - will be cleared by callback routine after completion             */
            /* ------------------------------------------------------------------------------------------ */
            SchM_Enter_rba_IoExtFscSrv_DrvenStatus();
            if( RBA_IOEXTFSCSRV_ITF_FREE == Drven_pst->stItf_u16 )
            {
                /* method free - then lock the method */
                Drven_pst->stItf_u16 = RBA_IOEXTFSCSRV_ITF_LOCK;

                /* set indication to start the spi transmission */
                staExec_en = E_OK;
            }
            SchM_Exit_rba_IoExtFscSrv_DrvenStatus();

            /* check if exec indication was set before */
            if( E_OK == staExec_en )
            {
                /* store the user callback */
                Drven_pst->xCallback_pfct = xCallback_pfct ;

                /* store the user buffer pointer datUserBuf_pv */
                Drven_pst->datUserBuf_ps32 = datUserBuf_ps32 ;

                /* -------------------------------------------------------------------------------------- */
                /* activate the SPI transmission                                                          */
                /* -------------------------------------------------------------------------------------- */
                staExec_en = Spi_RbTransmit(Dev_pcst->SeqDve_st.Id_cu8);

                if ( E_OK != staExec_en )
                {
                    /* Transmission not started - clear the LOCK indication */
                    Drven_pst->stItf_u16 = RBA_IOEXTFSCSRV_ITF_FREE;
                }
            } /* if( E_OK == staExec_en ) */
        }

        if ( E_OK != staExec_en )
        {
            /* -------------------------------------------------------------------------------------------------- */
            /* error during interface execution - set internal error bit                                          */
            /* - spi not started                                                                                  */
            /* - input parameter is out of range                                                                  */
            /* - interface called befor driver is ready                                                           */
            /* -------------------------------------------------------------------------------------------------- */
            rba_IoExtFscSrv_SetCommonError( RBA_IOEXTFSCSRV_SERVICE_ID_RDDRVEN,
                                            RBA_IOEXTFSCSRV_ERROR_DRVEN_POS);
        }
    } /* if ( RBA_IOEXTFSCSRV_STATE_INIEND1_DONE <= rba_IoExtFscSrv_stDriver_en ) */

    return(staExec_en);
}
#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"

/**
 *********************************************************************************************************************
 * \brief       rba_IoExtFscSrv_Dve_Callback - get the current status of the drive enable line
 *
 *              The function called after spi transmission of the Dve sequence was finished.
 *              Check if the data was transferred successfully.
 *              In case of a successful transfer the data is copied to the user buffer
 *              At least the optional user callback is called.
 *
 * \note        This function is running in the interrupt content of the SPI.
 *              It is call via a auto-generated callback which then call this routine with the correct
 *              device. So no check to device is required.
 *
 * \note        A callback is always expected because of the further activation by the user interface
 *              Therefore no check is required to avoid bad calls.
 *
 * \param [in]  uint16 xDev_u16
 *
 *********************************************************************************************************************
 */
#define  RBA_IOEXTFSCSRV_START_SEC_CODE_FAST
#include "rba_IoExtFscSrv_MemMap.h"
void rba_IoExtFscSrv_Dve_Callback(uint16 xDev_u16)
{
    rba_IoExtFscSrv_DrvenStatus_tst    * Drven_pst;         /* ptr var drven structure                     */
    Spi_DataType                       * dataRx_puo;        /* ptr to RX buffer                            */

#ifdef RBA_IOEXTFSCSRV_CFG_DEBUG_CALLBACK_ENABLE
    uint32                               tiClbkStart_u32 = MCU_RB_TIM0TICKS_TO_US( Mcu_Rb_GetSysTicks() );
#endif
    /* -------------------------------------------------------------------------------------------------- */

    /* setup pointer to drven control structures RAM */
    Drven_pst = &rba_IoExtFscSrv_Pb_pcst->Dev_pa[xDev_u16].DrvEn_st;

    /* setup pointer to received spi data */
    dataRx_puo = rba_IoExtFscSrv_Pb_pcst->Dev_pca[xDev_u16].SeqDve_st.Ch_pcst->dataRx_puo;

    /* check the received data against SPI error - but only first word can be checked  */
    if ( RBA_IOEXTFSCSRV_SPI_CHECK_WORD_OK != (dataRx_puo[0] & RBA_IOEXTFSCSRV_SPI_CHECK_WORD_MSK ) )
    {
        /* set SPI error bits*/
        Drven_pst->xError_u16 = ( dataRx_puo[0] & RBA_IOEXTFSCSRV_SPI_ERROR_MSK ) ;
    }
    else
    {
        /* copy current driver enable state to user buffer */
        /* MR12 RULE 10.8 VIOLATION:  casting to signed required because of interface */
        *(Drven_pst->datUserBuf_ps32) = (sint32)( (uint32)( (uint16)dataRx_puo[1] & RBA_IOEXTFSCSRV_REG_DSR_DRVEN_VALUE_MSK )
                                                   >>
                                                   RBA_IOEXTFSCSRV_REG_DSR_DRVEN_VALUE_POS
                                                ) ;
    }

    /* ------------------------------------------------------------------------------------------ */
    /* call the configured callback of the caller                                                 */
    /* ------------------------------------------------------------------------------------------ */
    if ( NULL_PTR != Drven_pst->xCallback_pfct )
    {
        (Drven_pst->xCallback_pfct)();
    }

    /* ------------------------------------------------------------------------------------------ */
    /* calculate complete callback time (including the time of the user callback)                 */
    /* ------------------------------------------------------------------------------------------ */
#ifdef RBA_IOEXTFSCSRV_CFG_DEBUG_CALLBACK_ENABLE
    Drven_pst->tiClbk_u32 = MCU_RB_TIM0TICKS_TO_US( Mcu_Rb_GetSysTicks() ) - tiClbkStart_u32;
    if( Drven_pst->tiClbk_u32 > Drven_pst->tiClbkMax_u32 )
    {
        Drven_pst->tiClbkMax_u32 = Drven_pst->tiClbk_u32;
    }
#endif
    /* ------------------------------------------------------------------------------------------ */
    /* clear the LOCK indication                                                                  */
    /* ------------------------------------------------------------------------------------------ */
    Drven_pst->stItf_u16 = RBA_IOEXTFSCSRV_ITF_FREE;
}
#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE_FAST
#include "rba_IoExtFscSrv_MemMap.h"

/* RBA_IOEXTFSCSRV_ACTIVE */
#endif
