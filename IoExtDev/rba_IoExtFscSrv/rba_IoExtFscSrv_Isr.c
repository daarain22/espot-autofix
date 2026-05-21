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
 * rba_IoExtFscSrv_Isr_T0_Callback[DEV) - convert register content to generic format
 * rba_IoExtFscSrv_Isr_T1_Callback[DEV) - convert register content to generic format
 * rba_IoExtFscSrv_Isr_Handler[DEV)     - handle generic data
 *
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
 * \brief rba_IoExtFscSrv_Isr_T0_Callback - Callback to evaluate the Interrupt source of a eMGS625 device
 *
 *        The interrupt system consist of many functions.
 *
 *        rba_IoExtFscSrv_Dev0_Isr_Proc()            - chip specific ISR routine which is called by the SRN.
 *                                                     Here the spi transmission will be started
 *
 *        rba_IoExtFscSrv_0_0_Isr_Callback_wrapper() - chip specific ISR callback which is called after completion
 *                                                     of the SPI transfer. This calls the generic part which
 *                                                     chip number as parameter
 *
 *        rba_IoExtFscSrv_Isr_T0_Callback(dev)       - type specific callback which bring the CHIP data into
 *                                                     generic format
 *
 *        rba_IoExtFscSrv_Isr_Handler(dev,...)       - evalaute the interrupt source
 *
 *        This routine will be triggered when the SPI transmission is completed by the SPI subsystem.
 *        the routine evaluate the reason of the interrupt and do necessary action.
 *
 *        Interrupt Register 0x1D4
 *        +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+
 *        | 15  | 14  | 13  | 12  | 11  | 10  |  9  |  8  |  7  |  6  |  5  |  4  |  3  |  2  |  1  |  0  |
 *        +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+
 *        |                 |check|check|loss |SPI  |drv  |halt |halt |halt |halt |DIAG |DIAG |DIAG |DIAG |
 *        |    reserved     |SUM  |SUM  |of   |irq  |irq  |CH2  |CH2  |CH1  |CH1  |CH2  |CH2  |CH1  |CH1  |
 *        |                 |CH2  |CH1  |CLK  |     |     |SEQ1 |SEQ0 |SEQ1 |SEQ0 |SEQ1 |SEQ0 |SEQ1 |SEQ0 |
 *        +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+
 *
 *        The used SPI sequence is fix and similar for each device
 *        Most important is the second spi channel(ISR02) which hold the main error of the chip
 *        and the interrupt source.
 *        For more details about the spi sequences look to the perl script rba_IoExtFscSrv_Spi.pm
 *
 *        0xBA45, <--         # read 0x1d2 - 0x1d6
 *        0x0000,             # 0x1d2 - driver status
 *        0x0000, <--         # 0x1d3 - spi error
 *        0x0000, <--         # 0x1d4 - interrupt register
 *        0x0000,             # 0x1d5 - id register
 *        0x0000,             # 0x1d6 - reset source
 *
 * \note  In special case reset of the ECU is asserted
 *        - blocked device (chip return always 0xFFFF instead of valid data)
 *        - clock interrupt
 *
 * \note  A callback is always expcted because of the further activation by the user interface
 *        Therefore noch check is required to avoid bad calls.
 *
 * \param [in] uint16 xDev_u16
 *
 *********************************************************************************************************************
 */
#ifdef RBA_IOEXTFSCSRV_T0_USED_IN_SYSTEM

#define  RBA_IOEXTFSCSRV_START_SEC_CODE_FAST
#include "rba_IoExtFscSrv_MemMap.h"
void rba_IoExtFscSrv_Isr_T0_Callback(uint16 xDev_u16)
{
    Spi_DataType                            * dataRx_puo;                /* ptr to RX ISR_00              */
    uint16                                    spiErr_u16;         /* content Register spi-error-reg       */
    uint32                                    srcIsr_u32 = 0;     /* content Register interrupt-reg       */

    /* -------------------------------------------------------------------------------------------------- */

    /* -------------------------------------------------------------------------------------------------- */
    /* get spi errors                                                                                     */
    /* -------------------------------------------------------------------------------------------------- */
    /* setup pointer to received data of second (.._Isr_01) spi channel of this sequence */
    dataRx_puo = rba_IoExtFscSrv_Pb_pcst->Dev_pca[xDev_u16].SeqIsr_st.Ch_pcst->nextCh_pcst->dataRx_puo;

    spiErr_u16  = dataRx_puo[0];                        /* cmd                                           */
    spiErr_u16 |= dataRx_puo[1];                        /* 0x1d3 - spi error register                    */

    /* ------------------------------------------------------------------------------------------------- */
    /* get interrupt source (and bring them into standard 32bit format)                                  */
    /*                                                                                                   */
    /*                                                 +--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+ */
    /*                                                 |xx|xx|xx|12|11|  |  | 8| 7|  |  | 4| 3|  |  | 0| */
    /*                                                 +--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+ */
    /*                                                          |              |           |           | */
    /*          +-------------------------------<< 16-----------+              |           |           | */
    /*          |              +----------------<< 16--------------------------+           |           | */
    /*          |              |                                               |           |           | */
    /*          |              |                                   +----<< 4---+           |           | */
    /*          |              |                                   |           +---<< 4----+           | */
    /*          |              |                                   |           |           |           | */
    /* +--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+ */
    /* |xx|xx|xx|28|27|  |  |24|xx|xx|xx|xx|xx|xx|xx|xx|xx|xx|xx|xx|11|  |  | 8|xx|xx|xx|xx| 3|  |  | 0| */
    /* +--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+ */
    /* |                       |                       |                       |                         */
    /*                                                                                                   */
    /*                                                                                                   */
    /*                                                                                                   */
    /*                                                                                                   */
    /* ------------------------------------------------------------------------------------------------- */
    /* setup pointer to received data of third (.._Isr_02) spi channel of this sequence */
    dataRx_puo = rba_IoExtFscSrv_Pb_pcst->Dev_pca[xDev_u16].SeqIsr_st.Ch_pcst->nextCh_pcst->nextCh_pcst->dataRx_puo;

    srcIsr_u32 |= ((uint32)(dataRx_puo[3] & 0x000fu));             /* halt                               */
    srcIsr_u32 |= ((uint32)(dataRx_puo[3] & 0x00f0u) << 4u);       /* diag                               */
    srcIsr_u32 |= ((uint32)(dataRx_puo[3] & 0x1f00u) << 16u);      /* sum ,cksys, SPI, DRVEN             */

    /* ------------------------------------------------------------------------------------------------- */
    /* call the handler to evalaute the interrupt source                                                 */
    /* ------------------------------------------------------------------------------------------------- */
    rba_IoExtFscSrv_Isr_Handler(xDev_u16, spiErr_u16, srcIsr_u32 );

}
#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE_FAST
#include "rba_IoExtFscSrv_MemMap.h"

/* RBA_IOEXTFSCSRV_T0_USED_IN_SYSTEM */
#endif

/**
 *********************************************************************************************************************
 * \brief rba_IoExtFscSrv_Isr_T1_Callback - Callback to evaluate the Interrupt source of a eMGS3325 device
 *
 *        The interrupt system consist of many functions.
 *
 *        rba_IoExtFscSrv_Dev0_Isr_Proc()            - chip specific ISR routine which is called by the SRN.
 *                                                     Here the spi transmission will be started
 *
 *        rba_IoExtFscSrv_0_0_Isr_Callback_wrapper() - chip specific ISR callback which is called after completion
 *                                                     of the SPI transfer. This calls the generic part which
 *                                                     chip number as parameter
 *
 *        rba_IoExtFscSrv_Isr_T1_Callback(dev)       - type specific callback which bring the CHIP data into
 *                                                     generic format
 *
 *        rba_IoExtFscSrv_Isr_Handler(dev,...)       - evaluate the interrupt source
 *
 *        This routine will be triggered when the SPI transmission is completed by the SPI subsystem.
 *        the routine evaluate the reason of the interrupt and do necessary action.
 *
 *        Interrupt Register Part1 0x1B4
 *        +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+
 *        | 15  | 14  | 13  | 12  | 11  | 10  |  9  |  8  |  7  |  6  |  5  |  4  |  3  |  2  |  1  |  0  |
 *        +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+
 *        |           |DIAG |DIAG |DIAG |DIAG |DIAG |DIAG |           |halt |halt |halt |halt |halt |halt |
 *        |  reserved |CH3  |CH3  |CH2  |CH2  |CH1  |CH1  | reserved  |CH3  |CH3  |CH2  |CH2  |CH1  |CH1  |
 *        |           |SEQ1 |SEQ0 |SEQ1 |SEQ0 |SEQ1 |SEQ0 |           |SEQ1 |SEQ0 |SEQ1 |SEQ0 |SEQ1 |SEQ0 |
 *        +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+
 *
 *        Interrupt Register Part2 0x1B5
 *        +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+
 *        | 15  | 14  | 13  | 12  | 11  | 10  |  9  |  8  |  7  |  6  |  5  |  4  |  3  |  2  |  1  |  0  |
 *        +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+
 *        |                 |check|check|loss |SPI  |drv  |                                               |
 *        |    reserved     |SUM  |SUM  |of   |irq  |irq  |                   reserved                    |
 *        |                 |CH2  |CH1  |CLK  |     |     |                                               |
 *        +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+
 *
 *         The used SPI sequence is fix and similar for each device
 *         Most important is the second spi channel(ISR02) which hold the main error of the chip
 *         for more details about the spi sequences look to the perl script rba_IoExtFscSrv_Spi.pm
 *
 *         0xBA45, <--         # read 0x1d2 - 0x1d7
 *         0x0000,             # 0x1d2 - driver status
 *         0x0000, <--         # 0x1d3 - spi error
 *         0x0000, <--         # 0x1d4 - interrupt register
 *         0x0000, <--         # 0x1d4 - interrupt register
 *         0x0000,             # 0x1d5 - id register
 *         0x0000,             # 0x1d6 - reset source
 *
 * \note  In special case reset of the ECU is asserted
 *        - blocked device (chip return always 0xFFFF instead of valid data)
 *        - clock interrupt
 *
 *
 * \note  A callback is always expcted because of the further activation by the user interface
 *        Therefore noch check is required to avoid bad calls.
 *
 * \param [in] uint16 xDev_u16
 *
 *********************************************************************************************************************
 */
#ifdef RBA_IOEXTFSCSRV_T1_USED_IN_SYSTEM

#define  RBA_IOEXTFSCSRV_START_SEC_CODE_FAST
#include "rba_IoExtFscSrv_MemMap.h"
void rba_IoExtFscSrv_Isr_T1_Callback(uint16 xDev_u16)
{
    Spi_DataType                            * dataRx_puo;                /* ptr to RX ISR_00          */
    uint16                                    spiErr_u16;         /* content Register spi-error-reg   */
    uint32                                    srcIsr_u32 = 0;     /* content Register interrupt-reg   */

    /* ---------------------------------------------------------------------------------------------- */

    /* ---------------------------------------------------------------------------------------------- */
    /* get spi errors                                                                                 */
    /* ---------------------------------------------------------------------------------------------- */
    /* setup pointer to received data of second (.._Isr_01) spi channel of this sequence */
    dataRx_puo = rba_IoExtFscSrv_Pb_pcst->Dev_pca[xDev_u16].SeqIsr_st.Ch_pcst->nextCh_pcst->dataRx_puo;

    spiErr_u16  = dataRx_puo[0];                       /* cmd                                         */
    spiErr_u16 |= dataRx_puo[1];                       /* 0x1d3 - spi error register                  */

    /* ---------------------------------------------------------------------------------------------- */
    /* get interrupt source (and bring them into standard 32bit format)                               */
    /* ---------------------------------------------------------------------------------------------- */
    /* setup pointer to received data of third (.._Isr_02) spi channel of this sequence */
    dataRx_puo = rba_IoExtFscSrv_Pb_pcst->Dev_pca[xDev_u16].SeqIsr_st.Ch_pcst->nextCh_pcst->nextCh_pcst->dataRx_puo;
    srcIsr_u32 |=  (uint32)dataRx_puo[3];              /* halt diag                                   */
    srcIsr_u32 |= ((uint32)dataRx_puo[4] << 16u);      /* other                                       */

    /* ---------------------------------------------------------------------------------------------- */
    /* call the handler to evalaute the interrupt source                                              */
    /* ---------------------------------------------------------------------------------------------- */
    rba_IoExtFscSrv_Isr_Handler(xDev_u16, spiErr_u16, srcIsr_u32 );

}
#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE_FAST
#include "rba_IoExtFscSrv_MemMap.h"

/* RBA_IOEXTFSCSRV_T1_USED_IN_SYSTEM */
#endif

/**
 *********************************************************************************************************************
 * \brief rba_IoExtFscSrv_Isr_Handler - Generic handler to evaluate the Interrupt source
 *
 *        1) evaluate the interrupt source
 *        2) copy error bit tho global error intsnces
 *        3) call he configured error handler of higher SW modules
 *
 * \note  Only called  by rba_IoExtFscSrv_Isr_T0_Callback
 *                    and rba_IoExtFscSrv_Isr_T1_Callback
 *
 * \note  In special case reset of the ECU is asserted
 *        - blocked device (chip return always 0xFFFF instead of valid data)
 *        - clock interrupt
 *
 * \param [in] uint16 xDev_u16
 * \param [in] uint16 spiErr_u16
 * \param [in] uint32 srcIsr_u32
 *
 *********************************************************************************************************************
 */
#define  RBA_IOEXTFSCSRV_START_SEC_CODE_FAST
#include "rba_IoExtFscSrv_MemMap.h"
void rba_IoExtFscSrv_Isr_Handler(uint16  xDev_u16,
                                 uint16  spiErr_u16,
                                 uint32  srcIsr_u32
                                )
{
    rba_IoExtFscSrv_Device_tst             * Dev_pst;               /* ptr to device structure       */
    const rba_IoExtFscSrv_IsrCallbackC_tst * Isr_pcst;              /* ptr to interrupt structure    */
    uint16                                   stCerr_u16 = 0u;
    uint16                                   i;

    /* ---------------------------------------------------------------------------------------------- */

    /* setup ptr to device structure    */
    Dev_pst = &rba_IoExtFscSrv_Pb_pcst->Dev_pa[xDev_u16];

    /* setup ptr to interrupt structure */
    Isr_pcst = rba_IoExtFscSrv_Pb_pcst->Dev_pca[xDev_u16].IsrCallback_pcst;

    /* increment interrupt counter - debugging purpose */
    Dev_pst->cntIsr_u8++;

    /* ============================================================================================== */
    /* evaluate interrupt source                                                                      */
    /* ============================================================================================== */
    /* ---------------------------------------------------------------------------------------------- */
    /* first check if the device is internally blocked (sometimes for older silicon variants)         */
    /* ---------------------------------------------------------------------------------------------- */
    if (   ( 0xFFFFu      == spiErr_u16 )
        && ( 0xFFFFFFFFuL == srcIsr_u32 )
       )
    {
        /* Generate Reset to bring the HW in a stable state */
        rba_Reset_Request(RBA_RESET_RBA_IOEXTFSCSRV_SPI_E,
                          RBA_RESET_RBA_IOEXTFSCSRV_SPI_ERROR_E,
                          spiErr_u16
                         );
    }
    /* ---------------------------------------------------------------------------------------------- */
    /* CKSYS - lost external clock (force reset , no callback possible)                               */
    /* ---------------------------------------------------------------------------------------------- */
    if ( 0uL != (srcIsr_u32 & RBA_IOEXTFSCSRV_ISR_CKSYS_MSK) )
    {
        /* Generate Reset to bring the HW in a stable state */
        rba_Reset_Request(RBA_RESET_RBA_IOEXTFSCSRV_CLK_E,
                          RBA_RESET_RBA_IOEXTFSCSRV_CLK_ERROR_E,
                          (uint16)( srcIsr_u32 >> 16u )
                         );
    }

    /* SPI ------------------------------------------------------------------------------------------ */
    if (   ( 0uL                               != (srcIsr_u32 & RBA_IOEXTFSCSRV_ISR_SPI_MSK    ))
        || ( RBA_IOEXTFSCSRV_SPI_CHECK_WORD_OK != (spiErr_u16 & RBA_IOEXTFSCSRV_SPI_CHECK_WORD_MSK ))
       )
    {
        /* set error flag */
        stCerr_u16 |= RBA_IOEXTFSCSRV_CERR_SPI_MSK;
    }
    /* DIAG10 --------------------------------------------------------------------------------------- */
    if ( 0uL != (srcIsr_u32 & RBA_IOEXTFSCSRV_ISR_DIAG10_MSK) )
    {
        /* set error flag */
        stCerr_u16 |= RBA_IOEXTFSCSRV_CERR_DIAG10_MSK;
    }
    /* DIAG11 --------------------------------------------------------------------------------------- */
    if ( 0uL != (srcIsr_u32 & RBA_IOEXTFSCSRV_ISR_DIAG11_MSK) )
    {
        /* set error flag */
        stCerr_u16 |= RBA_IOEXTFSCSRV_CERR_DIAG11_MSK;
    }
    /* DIAG20 --------------------------------------------------------------------------------------- */
    if ( 0uL != (srcIsr_u32 & RBA_IOEXTFSCSRV_ISR_DIAG20_MSK) )
    {
        /* set error flag */
        stCerr_u16 |= RBA_IOEXTFSCSRV_CERR_DIAG20_MSK;
    }
    /* DIAG21 --------------------------------------------------------------------------------------- */
    if ( 0uL != (srcIsr_u32 & RBA_IOEXTFSCSRV_ISR_DIAG21_MSK) )
    {
        /* set error flag */
        stCerr_u16 |= RBA_IOEXTFSCSRV_CERR_DIAG21_MSK;
    }
    /* DIAG30 --------------------------------------------------------------------------------------- */
#ifdef RBA_IOEXTFSCSRV_T1_USED_IN_SYSTEM
    if ( 0uL != (srcIsr_u32 & RBA_IOEXTFSCSRV_ISR_DIAG30_MSK) )
    {
        /* set error flag */
        stCerr_u16 |= RBA_IOEXTFSCSRV_CERR_DIAG30_MSK;
    }
    /* DIAG31 --------------------------------------------------------------------------------------- */
    if ( 0uL != (srcIsr_u32 & RBA_IOEXTFSCSRV_ISR_DIAG31_MSK) )
    {
        /* set error flag */
        stCerr_u16 |= RBA_IOEXTFSCSRV_CERR_DIAG31_MSK;
    }
#endif
    /* CODE10 --------------------------------------------------------------------------------------- */
    if ( 0uL != (srcIsr_u32 & RBA_IOEXTFSCSRV_ISR_CODE10_MSK) )
    {
        /* set error flag */
        stCerr_u16 |= RBA_IOEXTFSCSRV_CERR_CODE_MSK;
    }
    /* CODE11 --------------------------------------------------------------------------------------- */
    if ( 0uL != (srcIsr_u32 & RBA_IOEXTFSCSRV_ISR_CODE11_MSK) )
    {
        /* set error flag */
        stCerr_u16 |= RBA_IOEXTFSCSRV_CERR_CODE_MSK;
    }
    /* CODE20 --------------------------------------------------------------------------------------- */
    if ( 0uL != (srcIsr_u32 & RBA_IOEXTFSCSRV_ISR_CODE20_MSK) )
    {
        /* set error flag */
        stCerr_u16 |= RBA_IOEXTFSCSRV_CERR_CODE_MSK;
    }
    /* CODE21 --------------------------------------------------------------------------------------- */
    if ( 0uL != (srcIsr_u32 & RBA_IOEXTFSCSRV_ISR_CODE21_MSK) )
    {
        /* set error flag */
        stCerr_u16 |= RBA_IOEXTFSCSRV_CERR_CODE_MSK;
    }
    /* CODE30 --------------------------------------------------------------------------------------- */
#ifdef RBA_IOEXTFSCSRV_T1_USED_IN_SYSTEM
    if ( 0uL != (srcIsr_u32 & RBA_IOEXTFSCSRV_ISR_CODE30_MSK) )
    {
        /* set error flag */
        stCerr_u16 |= RBA_IOEXTFSCSRV_CERR_CODE_MSK;
    }
    /* CODE31 --------------------------------------------------------------------------------------- */
    if ( 0uL != (srcIsr_u32 & RBA_IOEXTFSCSRV_ISR_CODE31_MSK) )
    {
        /* set error flag */
        stCerr_u16 |= RBA_IOEXTFSCSRV_CERR_CODE_MSK;
    }
#endif
    /* DRVEN ---------------------------------------------------------------------------------------- */
    if ( 0uL != (srcIsr_u32 & RBA_IOEXTFSCSRV_ISR_DRVEN_MSK) )
    {
        /* set error flag */
        stCerr_u16 |= RBA_IOEXTFSCSRV_CERR_DRVEN_MSK;
    }
    /* CRC1 ----------------------------------------------------------------------------------------- */
    if ( 0uL != (srcIsr_u32 & RBA_IOEXTFSCSRV_ISR_CRC1_MSK) )
    {
        /* set error flag */
        stCerr_u16 |= RBA_IOEXTFSCSRV_CERR_CHKSUM_MSK;
    }
    /* CRC2 ----------------------------------------------------------------------------------------- */
    if ( 0uL != (srcIsr_u32 & RBA_IOEXTFSCSRV_ISR_CRC2_MSK) )
    {
        /* set error flag */
        stCerr_u16 |= RBA_IOEXTFSCSRV_CERR_CHKSUM_MSK;
    }
    /* CRC3 ----------------------------------------------------------------------------------------- */
#ifdef RBA_IOEXTFSCSRV_T1_USED_IN_SYSTEM
    if ( 0uL != (srcIsr_u32 & RBA_IOEXTFSCSRV_ISR_CRC3_MSK) )
    {
        /* set error flag */
        stCerr_u16 |= RBA_IOEXTFSCSRV_CERR_CHKSUM_MSK;
    }
#endif

    /* ============================================================================================== */
    /* copy the error information to several instances of central errors                              */
    /* ============================================================================================== */
    /* lock is outside the loop because of runtime in case of spinlock */
    SchM_Enter_rba_IoExtFscSrv_DiagInfo();

    for (i = 0; i < rba_IoExtFscSrv_Pb_pcst->nrDiag_u16; i++)
    {
        /* check if the current entry gets errors from current device */
        if (0u != (rba_IoExtFscSrv_Pb_pcst->Diag_pca[i].Map_u16 & (uint16)(1uL << xDev_u16) ) )
        {
            rba_IoExtFscSrv_Diag_ast[i].stCerr_u16 |= stCerr_u16;
        }
    }

    SchM_Exit_rba_IoExtFscSrv_DiagInfo();

    /* ============================================================================================== */
    /* call the configured user callbacks                                                             */
    /* ============================================================================================== */

    /* SPI ------------------------------------------------------------------------------------------ */
    if (   ( 0u       != (uint16)( stCerr_u16 & RBA_IOEXTFSCSRV_CERR_SPI_MSK ) )
        && ( NULL_PTR != Isr_pcst->IsrSpi_pfct )
       )
    {
        (Isr_pcst->IsrSpi_pfct)();
    }

    /* DIAG10 --------------------------------------------------------------------------------------- */
    if (   ( 0uL      != ( stCerr_u16 & RBA_IOEXTFSCSRV_CERR_DIAG10_MSK ) )
        && ( NULL_PTR != Isr_pcst->IsrDiag10_pfct )
       )
    {
            (Isr_pcst->IsrDiag10_pfct)();
    }
    /* DIAG11 --------------------------------------------------------------------------------------- */
    if (   ( 0uL      != ( stCerr_u16 & RBA_IOEXTFSCSRV_CERR_DIAG11_MSK ) )
        && ( NULL_PTR != Isr_pcst->IsrDiag11_pfct )
       )
    {
        (Isr_pcst->IsrDiag11_pfct)();
    }
    /* DIAG20 --------------------------------------------------------------------------------------- */
    if (   ( 0uL      != ( stCerr_u16 & RBA_IOEXTFSCSRV_CERR_DIAG20_MSK ) )
        && ( NULL_PTR != Isr_pcst->IsrDiag20_pfct )
       )
    {
        (Isr_pcst->IsrDiag20_pfct)();
    }
    /* DIAG21 --------------------------------------------------------------------------------------- */
    if (   ( 0uL      != ( stCerr_u16 & RBA_IOEXTFSCSRV_CERR_DIAG21_MSK ) )
        && ( NULL_PTR != Isr_pcst->IsrDiag21_pfct )
       )
    {
        (Isr_pcst->IsrDiag21_pfct)();
    }
    /* DIAG30 --------------------------------------------------------------------------------------- */
#ifdef RBA_IOEXTFSCSRV_T1_USED_IN_SYSTEM
    if (   ( 0uL      != ( stCerr_u16 & RBA_IOEXTFSCSRV_CERR_DIAG30_MSK ) )
        && ( NULL_PTR != Isr_pcst->IsrDiag30_pfct )
       )
    {
        (Isr_pcst->IsrDiag30_pfct)();
    }
    /* DIAG31 --------------------------------------------------------------------------------------- */
    if (   ( 0uL      != ( stCerr_u16 & RBA_IOEXTFSCSRV_CERR_DIAG31_MSK ) )
        && ( NULL_PTR != Isr_pcst->IsrDiag31_pfct )
       )
    {
        (Isr_pcst->IsrDiag31_pfct)();
    }
#endif
    /* CODE10 !!check srcIsr_u32 instead stCerr_u16 because no distinguish between the sequencer ---- */
    if (   ( 0uL      != (srcIsr_u32 & RBA_IOEXTFSCSRV_ISR_CODE10_MSK) )
        && ( NULL_PTR != Isr_pcst->IsrCode10_pfct )
       )
    {
        (Isr_pcst->IsrCode10_pfct)();
    }
    /* CODE11 !!check srcIsr_u32 instead stCerr_u16 because no distinguish between the sequencer ---- */
    if (   ( 0uL      != (srcIsr_u32 & RBA_IOEXTFSCSRV_ISR_CODE11_MSK) )
        && ( NULL_PTR != Isr_pcst->IsrCode11_pfct )
       )
    {
        (Isr_pcst->IsrCode11_pfct)();
    }
    /* CODE20 !!check srcIsr_u32 instead stCerr_u16 because no distinguish between the sequencer ---- */
    if (   ( 0uL      != (srcIsr_u32 & RBA_IOEXTFSCSRV_ISR_CODE20_MSK) )
        && ( NULL_PTR != Isr_pcst->IsrCode20_pfct )
       )
    {
        (Isr_pcst->IsrCode20_pfct)();
    }
    /* CODE21 !!check srcIsr_u32 instead stCerr_u16 because no distinguish between the sequencer ---- */
    if (   ( 0uL      != (srcIsr_u32 & RBA_IOEXTFSCSRV_ISR_CODE21_MSK) )
        && ( NULL_PTR != Isr_pcst->IsrCode21_pfct )
       )
    {
        (Isr_pcst->IsrCode21_pfct)();
    }
    /* CODE30 !!check srcIsr_u32 instead stCerr_u16 because no distinguish between the sequencer ---- */
#ifdef RBA_IOEXTFSCSRV_T1_USED_IN_SYSTEM
    if (   ( 0uL      != (srcIsr_u32 & RBA_IOEXTFSCSRV_ISR_CODE30_MSK) )
        && ( NULL_PTR != Isr_pcst->IsrCode30_pfct )
       )
    {
        (Isr_pcst->IsrCode30_pfct)();
    }
    /* CODE31 !!check srcIsr_u32 instead stCerr_u16 because no distinguish between the sequencer ---- */
    if (   ( 0uL       != (srcIsr_u32 & RBA_IOEXTFSCSRV_ISR_CODE31_MSK) )
        && ( NULL_PTR != Isr_pcst->IsrCode31_pfct )
       )
    {
        (Isr_pcst->IsrCode31_pfct)();
    }
#endif
    /* DRVEN ---------------------------------------------------------------------------------------- */
    if (   ( 0uL      != ( stCerr_u16 & RBA_IOEXTFSCSRV_CERR_DRVEN_MSK ) )
        && ( NULL_PTR != Isr_pcst->IsrDrvEn_pfct )
       )
    {
        (Isr_pcst->IsrDrvEn_pfct)();
    }
    /* CRC1   !!check srcIsr_u32 instead stCerr_u16 because no distinguish between the sequencer ---- */
    if (   ( 0uL      != (srcIsr_u32 & RBA_IOEXTFSCSRV_ISR_CRC1_MSK) )
        && ( NULL_PTR != Isr_pcst->IsrCrc1_pfct )
       )
    {
        (Isr_pcst->IsrCrc1_pfct)();
    }
    /* CRC2   !!check srcIsr_u32 instead stCerr_u16 because no distinguish between the sequencer ---- */
    if (   ( 0uL      != (srcIsr_u32 & RBA_IOEXTFSCSRV_ISR_CRC2_MSK) )
        && ( NULL_PTR != Isr_pcst->IsrCrc2_pfct )
       )
    {
            (Isr_pcst->IsrCrc2_pfct)();
    }
    /* CRC3  !!check srcIsr_u32 instead stCerr_u16 because no distinguish between the sequencer ---- */
#ifdef RBA_IOEXTFSCSRV_T1_USED_IN_SYSTEM
    if (   ( 0uL      != (srcIsr_u32 & RBA_IOEXTFSCSRV_ISR_CRC3_MSK) )
        && ( NULL_PTR != Isr_pcst->IsrCrc3_pfct )
       )
    {
        (Isr_pcst->IsrCrc3_pfct)();
    }
#endif
}
#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE_FAST
#include "rba_IoExtFscSrv_MemMap.h"

/* RBA_IOEXTFSCSRV_ACTIVE */
#endif
