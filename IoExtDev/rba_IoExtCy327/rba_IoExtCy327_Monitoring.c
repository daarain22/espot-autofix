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

//-------------------------------------------------------------------------------------------------------------------
//! \rba_comp rba_IoExtCy327
//! @{
//-------

/*
 ***************************************************************************************************
 *
 * rba_IoExtCy327_GetRequest
 * rba_IoExtCy327_SetResponse
 * rba_IoExtCy327_SetResponse
 * rba_IoExtCy327_SetRespTime
 * rba_IoExtCy327_Transmit
 * rba_IoExtCy327__WD_Ini
 * rba_IoExtCy327_WD_Hdl
 * rba_IoExtCy327_WD_Answer
 *
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */


#include "rba_IoExtCy327.h"


#if (RBA_IOEXTCY327_CFG_MODULE_ACTIVE == STD_ON)
#include "rba_IoExtCy327_Prv.h"

#define  RBA_IOEXTCY327_START_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H

/*
 ***************************************************************************************************
 * Variables used by routine rba_IoExtCy327_WD_Hdl()
 ***************************************************************************************************
 */
/* must be global because content must be saved to the next schedule */
uint32  rba_IoExtCy327_tiRespTime_u32;       /* current response time in CPU ticks       */
boolean rba_IoExtCy327_stTranOn_b   = FALSE; /* flag to activate transmission to rba_IoExtCy327   */
boolean rba_IoExtCy327_stInitDone_b = FALSE; /* flag used to initialise watchdog         */
boolean rba_IoExtCy327_stValidSpi_b = FALSE; /* flag used to check valid SPI seq         */
rba_IoExtCy327_Request_t rba_IoExtCy327_xRequest_s;           /* result of MM response                    */

#define  RBA_IOEXTCY327_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H


#define  RBA_IOEXTCY327_START_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H

/**
 ***************************************************************************************************
 * rba_IoExtCy327_GetRequest
 *
 * Retrieve current request from monitoring module. This date is extracted out of the last
 * received sequence from the CY327. The extracted data is written to the structure which is given
 * as parameter.
 *
 * \param           rba_IoExtCy327_MM_Request_t (IN/OUT)
 * \return          boolean
 * \retval          E_OK  if data received
 * \retval          E_NOT_OK if NO data received
 ***************************************************************************************************
 */
Std_ReturnType rba_IoExtCy327_GetRequest(rba_IoExtCy327_Request_t *xRequest_ps)
{
    /* variables depending on the last send sequence: Wd_Transmit or WrRespTime                   */
    uint8                 idxRequLo_u8;          /* index in the RxRAM (RequLo-Reg)               */
    uint8                 idxRequHi_u8;          /* index in the RxRAM (RequHi-Reg)               */
    uint8                 idxRespTime_u8;        /* index in the RxRAM (RespTime-Reg)             */
    uint32                tiStamp_u32;

    const rba_IoExtCy327_Device_ct  * Dev_cps   = rba_IoExtCy327_Prv_PbConfig_pcst->Device_cast;

    Spi_DataType *  xRxData_puo    = Dev_cps->PWRGet_s.Ch_cps->Rx_puo;
    Spi_SequenceType SeqId_u8;

    Std_ReturnType   retVal = E_NOT_OK; /* initvalue used if no evaluation is done       */

    /*--------------------------------------------------------------------------------------------*/

    /* do processing dependent on type of last transaction                                        */
    switch (rba_IoExtCy327_numLastTrans_u8)
    {
        /* last transaction was a standard monitoring module transmission                         */
        case RBA_IOEXTCY327_TRANSMIT_E:
        {
            SeqId_u8 = Dev_cps->ASWSet_s.Id_cu8;
            xRxData_puo    = Dev_cps->ASWSet_s.Ch_cps->Rx_puo;
            tiStamp_u32     = ASWSettiStamp_u32;
            rba_IoExtCy327_stValidSpi_b = TRUE;
            idxRequLo_u8   = RBA_IOEXTCY327_WR_IDX_RD_REQULO;       /* setup indices for values in RxRAM   */
            idxRequHi_u8   = RBA_IOEXTCY327_WR_IDX_RD_REQUHI;
            idxRespTime_u8 = RBA_IOEXTCY327_WR_IDX_RD_RESP_TIME;
        } break;

        /* last transaction was "write response time"                                             */
        case RBA_IOEXTCY327_RESPTIME_E:
        {
            SeqId_u8 = Dev_cps->TIMSet_s.Id_cu8;
            xRxData_puo    = Dev_cps->TIMSet_s.Ch_cps->Rx_puo;
            tiStamp_u32     = TIMSettiStamp_u32;
            rba_IoExtCy327_stValidSpi_b = TRUE;
            idxRequLo_u8   = RBA_IOEXTCY327_WT_IDX_RD_REQULO;       /* setup indices for values in RxRAM   */
            idxRequHi_u8   = RBA_IOEXTCY327_WT_IDX_RD_REQUHI;
            idxRespTime_u8 = RBA_IOEXTCY327_WT_IDX_RD_RESP_TIME;
        } break;

        /* last transaction was "request query"                                                   */
        case RBA_IOEXTCY327_REQQUERY_E:
        {
            SeqId_u8 = Dev_cps->QERGet_s.Id_cu8;
            xRxData_puo    = Dev_cps->QERGet_s.Ch_cps->Rx_puo;
            tiStamp_u32     = QERGettiStamp_u32;
            rba_IoExtCy327_stValidSpi_b = TRUE;
            idxRequLo_u8   = RBA_IOEXTCY327_RQ_IDX_RD_REQULO;       /* setup indices for values in RxRAM   */
            idxRequHi_u8   = RBA_IOEXTCY327_RQ_IDX_RD_REQUHI;
            idxRespTime_u8 = RBA_IOEXTCY327_RQ_IDX_RD_RESP_TIME;
        } break;

        /* no SPI transaction took place yet, do nothing, return FALSE                            */
        /* THIS STATE COULD NORMALY NOT REACHED, SET AN ERROR AFTER INTEGRATION THE DIAGNOSE!     */
        default:
        {
            rba_IoExtCy327_stValidSpi_b = FALSE;
            /*The SeqId_u8 is assigned with NULL, just to avoid compiler warning, As this will not be
             exceuted in the below If condition */
            SeqId_u8 = 0;
            tiStamp_u32     = 0;
            idxRequLo_u8   = 0;
            idxRequHi_u8   = 0;
            idxRespTime_u8 = 0;
        } break;
    }

    /* check if last SPI transmission is already done                                             */
    /* MISRA RULE 12.4 VIOLATION: No functional effect */
    if ((rba_IoExtCy327_stValidSpi_b != FALSE) &&
        (Spi_GetSequenceResult(SeqId_u8) == SPI_SEQ_OK))
    {

        if (((xRxData_puo[idxRequLo_u8]   & RBA_IOEXTCY327_CHECK_BYTE_MASK) == RBA_IOEXTCY327_CHECK_BYTE_VALUE) &&
            ((xRxData_puo[idxRequHi_u8]   & RBA_IOEXTCY327_CHECK_BYTE_MASK) == RBA_IOEXTCY327_CHECK_BYTE_VALUE) &&
            ((xRxData_puo[idxRespTime_u8] & RBA_IOEXTCY327_CHECK_BYTE_MASK) == RBA_IOEXTCY327_CHECK_BYTE_VALUE) )
        {
            /*------------------------------------------------------------------------------------*/
            /* build return structure                                                             */
            /*------------------------------------------------------------------------------------*/

            // To do
            //add a code for callback of time stamp.

            xRequest_ps->tiStampLastTx_u32 =        tiStamp_u32;
            /*------------------------------------------------------------------------------------*/
            xRequest_ps->tiResp_u32      = (uint32)( (xRxData_puo[idxRespTime_u8] &
                                                      RBA_IOEXTCY327_RETI_TIME_MASK          ) *
                                                      RBA_IOEXTCY327_MICROSECPERTICK              );
            /*------------------------------------------------------------------------------------*/
            xRequest_ps->xCurrReq_u8     = (uint8) ( (xRxData_puo[idxRequLo_u8]   &
                                                      RBA_IOEXTCY327_REQULO_REQUEST_MASK     ) >>
                                                      RBA_IOEXTCY327_REQULO_REQUEST_BP            );
            /*------------------------------------------------------------------------------------*/
            xRequest_ps->cntrErr_u8      = (uint8) ( (xRxData_puo[idxRequLo_u8]   &
                                                      RBA_IOEXTCY327_REQULO_ERRCNT_MASK      ) >>
                                                      RBA_IOEXTCY327_REQULO_ERRCNT_BP             );
            /*------------------------------------------------------------------------------------*/
            xRequest_ps->stMm_u8         = (uint8) ( (xRxData_puo[idxRequHi_u8]   &
                                                      RBA_IOEXTCY327_REQUHI_MASK)                 );
            /*------------------------------------------------------------------------------------*/
            retVal = E_OK;
        }
    }

    /* if no new data has been received, retVal is still E_NOT_OK                                   */
    return (retVal);
}


/**
 ***************************************************************************************************
 * rba_IoExtCy327_SetResponse Set the response to be transmitted to monitoring module.
 *
 * This function writes the 4 response bytes to the TxRAM of the SPI sequence.
 * No actual SPI transmission is performed. This has to be triggered using the Mm_Transmit()
 * function.
 *
 * \param xResponse_u32 - 4 byte response for monitoring module
 * \return error status
 * \retval E_Ok - response has been successfully written to TxRAM
 * \seealso Mm_Transmit()
 * \usedresources
 ***************************************************************************************************
 */

Std_ReturnType rba_IoExtCy327_SetResponse(uint32 xResponse_u32)

{
    Std_ReturnType retVal;
    const rba_IoExtCy327_Device_ct  * Dev_cps   = rba_IoExtCy327_Prv_PbConfig_pcst->Device_cast;
    Spi_DataType *  xtxSeq_pcs    = Dev_cps->ASWSet_s.Ch_cps->Tx_puo;
    /*--------------------------------------------------------------------------------------------*/
    xtxSeq_pcs[RBA_IOEXTCY327_WR_IDX_WR_RESP3] = (uint16)(RBA_IOEXTCY327_WR_RESP | RBA_IOEXTCY327_SETRESP_BIT_24);
    xtxSeq_pcs[RBA_IOEXTCY327_WR_IDX_WR_RESP2] = (uint16)(RBA_IOEXTCY327_WR_RESP | RBA_IOEXTCY327_SETRESP_BIT_16);
    xtxSeq_pcs[RBA_IOEXTCY327_WR_IDX_WR_RESP1] = (uint16)(RBA_IOEXTCY327_WR_RESP | RBA_IOEXTCY327_SETRESP_BIT_8);
    xtxSeq_pcs[RBA_IOEXTCY327_WR_IDX_WR_RESP0] = (uint16)(RBA_IOEXTCY327_WR_RESP | RBA_IOEXTCY327_SETRESP_BIT_0);
    retVal = E_OK;
    return retVal;
}

/**
 ***************************************************************************************************
 * rba_IoExtCy327_SetRespTime Set the response time of the monitoring module.
 *
 * This function writes the response time to the TxRAM of the SPI sequence and
 * performs a SPI transmission for the "write response time" sequence.
 * New response time is valid after SPI transaction has been processed by the SSC hardware.
 *
 * \param tiResp_u32 - response time in microseconds
 * \return error status of SPI transmit function
 * \retval E_OK - SPI sequence has been sucessfully added to transmit queue
 * \retval E_NOT_OK - failed to add SPI sequence to transmit queue
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

Std_ReturnType rba_IoExtCy327_SetRespTime(uint32 tiResp_u32)
{
    uint16 regRespTime_u16;     /* Register Value                                                 */
    Spi_SequenceType SeqId_u8;
    const rba_IoExtCy327_Device_ct  * Dev_cps   =rba_IoExtCy327_Prv_PbConfig_pcst->Device_cast;

    Spi_DataType *  xTxData_puo    = Dev_cps->TIMSet_s.Ch_cps->Tx_puo;
    /*--------------------------------------------------------------------------------------------*/

    /* Calculate register value from time                                                         */
    regRespTime_u16 = ((uint16) (tiResp_u32 / RBA_IOEXTCY327_MICROSECPERTICK) ) & 0xFFu;

    /* Write register value to SPI TxRAM                                                          */
    /* MISRA RULE 43 VIOLATION: implicit conversion is ok                                         */

    xTxData_puo[RBA_IOEXTCY327_WT_IDX_WR_RESP_TIME] = (Spi_DataType)(RBA_IOEXTCY327_WR_RESP_TIME | regRespTime_u16);

    /* Activate SPI Transmission via Queue                                                        */
    rba_IoExtCy327_numLastTrans_u8 = RBA_IOEXTCY327_RESPTIME_E;

    /* return result of SPI transmission activation                                               */
    SeqId_u8 = Dev_cps->TIMSet_s.Id_cu8;

    rba_IoExtCy327_stInitDone_b = TRUE;

    if (Spi_RbTransmit(SeqId_u8) == E_OK)
    {
        return (E_OK);
    }
    else
    {
        return (E_NOT_OK);
    }
}

/**
 ***************************************************************************************************
 * rba_IoExtCy327_Transmit Activate SPI transmission to the monitoring module.
 *
 * This function activates the transmission of the monitoring module "standard" SPI sequence.
 * Register changes come into effect after SPI transaction has been processed by the SSC hardware.
 *
 * \param -
 * \return error status of SPI transmit function
 * \retval E_OK - SPI sequence has been sucessfully added to transmit queue
 * \retval E_NOT_OK - failed to add SPI sequence to transmit queue
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
Std_ReturnType rba_IoExtCy327_Transmit(void)
{

    const rba_IoExtCy327_Device_ct  * Dev_cps   = rba_IoExtCy327_Prv_PbConfig_pcst->Device_cast;
    Spi_SequenceType SeqId_u8;

    /* set last transaction marker to "standard" transmission                                     */
    rba_IoExtCy327_numLastTrans_u8 = RBA_IOEXTCY327_TRANSMIT_E;
    SeqId_u8 = Dev_cps->ASWSet_s.Id_cu8;
    /* return result of SPI transmission activation                                               */

    if (Spi_RbTransmit(SeqId_u8) == E_OK)
    {
        return (E_OK);
    }
    else
    {
        return (E_NOT_OK);
    }
}


/**
 ***************************************************************************************************
 * rba_IoExtCy327_RequestQuery
 *
 * This functions send's a rba_IoExtCy327 sequence which reads the current question again. This is done
 * without incrementing the internal error counter. The function returns if sending of the
 * sequence was possible or not.
 *
 * \param -
 * \return error status of SPI transmit function
 * \retval E_OK - SPI sequence has been sucessfully added to transmit queue
 * \retval E_NOT_OK - failed to add SPI sequence to transmit queue
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
Std_ReturnType rba_IoExtCy327_RequestQuery (void)
{
    Spi_SequenceType SeqId_u8;
    const rba_IoExtCy327_Device_ct  * Dev_cps   = rba_IoExtCy327_Prv_PbConfig_pcst->Device_cast;

    /* set last transaction marker to "standard" transmission                                     */
    rba_IoExtCy327_numLastTrans_u8 = RBA_IOEXTCY327_REQQUERY_E;
    SeqId_u8 = Dev_cps->QERGet_s.Id_cu8;
    /* return result of SPI transmission activation                                               */

    if (Spi_RbTransmit(SeqId_u8) == E_OK)
    {
        return (E_OK);
    }
    else
    {
        return (E_NOT_OK);
    }
}


/**
 ***************************************************************************************************
 * rba_IoExtCy327_WD_Hdl  Process to handle the watchdog of the CY327
 *
 *   the routine check if a transmit is required or not
 *
 * \param           -
 * \return          -
 * \retval          -
 ***************************************************************************************************
 */
void rba_IoExtCy327_WD_Hdl(void)
{
    uint32 tiSystemTimeDiff_u32;
    Std_ReturnType retVal = E_OK;
    /*------------------------------------------------------------*/

    /* first run -> set response time and get first request                                       */
    if (rba_IoExtCy327_stInitDone_b == FALSE)
    {
        /* set response time */
        if (rba_IoExtCy327_SetRespTime(RBA_IOEXTCY327_RESPONSETIME) != E_NOT_OK)
        {
            rba_IoExtCy327_stInitDone_b = TRUE;
        }
    }
    else
    {
        /* init is done                                                                           */
        /* get the request and status of the watchdog sequence                                    */
        if (rba_IoExtCy327_stTranOn_b == FALSE)
        {
            if (rba_IoExtCy327_GetRequest(&rba_IoExtCy327_xRequest_s) != E_NOT_OK)
            {
                /* calc. response time for next watchdog transmission time in system timer ticks  */
                /* Added 1.04ms to shift the response towards the middle of the response window to*/
                /* take care the clock tolerance of +4%                                           */
                rba_IoExtCy327_tiRespTime_u32 = MCU_RB_US_TO_TIM0TICKS(((rba_IoExtCy327_xRequest_s.tiResp_u32 *
                                                               RBA_IOEXTCY327_CLK_TOLERANCE)/RBA_IOEXTCY327_CONVFAC));

                /* set response                                                                   */
                retVal  = rba_IoExtCy327_SetResponse(rba_IoExtCy327_WD_Answer(rba_IoExtCy327_xRequest_s.xCurrReq_u8));

                /* set trigger to activate transmission */
                rba_IoExtCy327_stTranOn_b = TRUE;
            }
        }
        else
        {
            /* calculate elapsed time since last transmission                                     */
            tiSystemTimeDiff_u32 = (Mcu_Rb_GetSysTicks()) - rba_IoExtCy327_xRequest_s.tiStampLastTx_u32;

            /* check if the response time has already elapsed                                     */
            if (tiSystemTimeDiff_u32 > rba_IoExtCy327_tiRespTime_u32)
            {
                /* send watchdog sequence                                                         */
                if (rba_IoExtCy327_Transmit() != E_NOT_OK)
                {
                    /* reset trigger for activation of watchdog transmission                      */
                    rba_IoExtCy327_stTranOn_b = FALSE;
                }
            }
        }
    }
    RBA_IOEXTCY327_PARAM_UNUSED(retVal);
}

/**
 ***************************************************************************************************
 * rba_IoExtCy327_WD_Answer  - generates the answer to the CY327 question
 *
 * The complete answer is calculated by XOR - combination of part 1, part 2 and 0xFF
 * It is a requirement from the monitoring team that there is no table which contains the complete
 * answer list!
 *
 * \param   numQuery_u32: WD Query from CY327
 * \return              : answer to query
 *
 ***************************************************************************************************
*/
uint32 rba_IoExtCy327_WD_Answer(uint8 xQuery_u8)
{
    static const uint32 S_Cy327Answ1_cu32[] =
    {
        0x42894292uL, 0xED837D07uL, 0x179978E2uL, 0x9CB76353uL,
        0x0C466C32uL, 0x944C64A7uL, 0x1D161202uL, 0x83701CFBuL,
        0x99E90662uL, 0x01D30EC7uL, 0xF55905B2uL, 0x5E673E13uL,
        0xC0663F82uL, 0x4F1C2067uL, 0xB75627D2uL, 0xA050A04BuL
    };
    static const uint32 S_Cy327Answ2_cu32[] =
    {
        0xBD86B26DuL, 0x5DC3C2B7uL, 0xFE809E0BuL, 0x3AE1CAF5uL,
        0x79C31647uL, 0xAE86519DuL, 0x7E857E61uL, 0xAFAC3FD7uL,
        0x4BCBDBB0uL, 0x9CBE9C5AuL, 0x316DCE76uL, 0xD51CBA98uL,
        0x98CE68DAuL, 0x58FB3870uL, 0xF9E8669CuL, 0xA1A1AE4AuL
    };
    uint32 S_Cy327Answ_u32 = 0xFFFF0000uL;

    /*------------------------------------------------------------*/
    if(xQuery_u8 < RBA_IOEXTCY327_MAX_SIZE)
    {   /* get the correct answer for the current query */
        S_Cy327Answ_u32 = (S_Cy327Answ1_cu32[xQuery_u8] ^ S_Cy327Answ2_cu32[xQuery_u8] ^ RBA_IOEXTCY327_MASK_BYTE);
    }
    return  S_Cy327Answ_u32;
}

uint32 rba_IoExtCy327_Timestamp(void)
{
    return(Mcu_Rb_GetSysTicks());
}

#define  RBA_IOEXTCY327_STOP_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H
#endif /**End of -- #if (RBA_IOEXTCY327_CFG_MODULE_ACTIVE == STD_ON)**/

//! @}
