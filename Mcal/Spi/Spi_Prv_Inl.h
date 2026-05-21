/*<RBHead>
 ***********************************************************************************************************************
 *                                                                                                                     *
 *                                                  ROBERT BOSCH GMBH                                                  *
 *                                                      STUTTGART                                                      *
 *                                                                                                                     *
 *                                    Alle Rechte vorbehalten - All rights reserved                                    *
 *                                                                                                                     *
 ***********************************************************************************************************************

 ***********************************************************************************************************************
 * Administrative information (automatically filled in by eASEE)
 ***********************************************************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 ***********************************************************************************************************************
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 * $Generated_:$
 ***********************************************************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 ***********************************************************************************************************************
</RBHead>*/

#ifndef SPI_PRV_INL_H
#define SPI_PRV_INL_H

/*
 ***********************************************************************************************************************
 * Includes
 ***********************************************************************************************************************
*/

#include "Spi.h"


/*
 ***********************************************************************************************************************
 * Inline function prototypes
 ***********************************************************************************************************************
*/

LOCAL_INLINE uint32 Spi_PrvGetTxData(const void * dataTx_pcv,
                                     uint32       xTrfTyp_u32,
                                     uint32       idxTxBuf_u32,
                                     uint32       xDftData_u32);

LOCAL_INLINE void Spi_PrvStoreRxData(uint32 dataRx_u32,
                                     void * dataRx_pv,
                                     uint32 xTrfTyp_u32,
                                     uint32 idxRxBuf_u32);

LOCAL_INLINE uint32 Spi_PrvSwapTxData(uint32 dataTx_u32);


/*
 ***********************************************************************************************************************
 * Inline function definitions
 ***********************************************************************************************************************
*/
/*!
 ***********************************************************************************************************************
 * \rba_internal
 * \brief Get transmit data depending on the TX buffer pointer and transfer type.
 *
 * \param[in] dataTx_pcv        Pointer to a transmit data buffer.
 *                              If the pointer is ::NULL_PTR xDftData_uo is used as transmit data.
 * \param[in] xTrfTyp_u32       Transfer type (uint8, uint16 or uint32).
 * \param[in] idxTxBuf_u32      Index of TX buffer.
 * \param[in] xDftData_u32      Default data to be used if dataTx_pcv is ::NULL_PTR.
 *
 * \retval uint32   TX data.
 ***********************************************************************************************************************
 */
LOCAL_INLINE uint32 Spi_PrvGetTxData(const void * dataTx_pcv,
                                     uint32       xTrfTyp_u32,
                                     uint32       idxTxBuf_u32,
                                     uint32       xDftData_u32)
{
    uint32 dataTx_u32;

    // prevent compiler warning in case only one transfer type is present
    (void)xTrfTyp_u32;

    // get TX data
    if (dataTx_pcv != NULL_PTR)
    {
        // get TX data depending on transfer type
        // -> match 16bit transfer type 1st because it is the most likely transfer type
        // -> second is 32bit
        // -> last is 8bit transfer type because it is the least likely transfer type
#if (defined(SPI_CFG_ENA_TRF_TYP_UINT16))
#if (defined(SPI_CFG_ENA_TRF_TYP_UINT32) || defined(SPI_CFG_ENA_TRF_TYP_UINT8))
        if (xTrfTyp_u32 == SPI_PRV_TRF_TYP_UINT16)
#endif
        {
            // 16bit transfer type, use uint16 cast
            /* MR12 RULE 11.5 VIOLATION:
               Cast is necessary to support flexible buffer type depending on data width. */
            dataTx_u32 = ((const uint16 *)dataTx_pcv)[idxTxBuf_u32];
        }
#if (defined(SPI_CFG_ENA_TRF_TYP_UINT32) || defined(SPI_CFG_ENA_TRF_TYP_UINT8))
        else
#endif
#endif
#if (defined(SPI_CFG_ENA_TRF_TYP_UINT32))
#if (defined(SPI_CFG_ENA_TRF_TYP_UINT8))
        if (xTrfTyp_u32 == SPI_PRV_TRF_TYP_UINT32)
#endif
        {
            // 32bit transfer type, use uint32 cast
            /* MR12 RULE 11.5 VIOLATION:
               Cast is necessary to support flexible buffer type depending on data width. */
            dataTx_u32 = ((const uint32 *)dataTx_pcv)[idxTxBuf_u32];
        }
#if (defined(SPI_CFG_ENA_TRF_TYP_UINT8))
        else
#endif
#endif
#if (defined(SPI_CFG_ENA_TRF_TYP_UINT8))
        {
            // 8bit transfer type, use uint8 cast
            /* MR12 RULE 11.5 VIOLATION:
               Cast is necessary to support flexible buffer type depending on data width. */
            dataTx_u32 = ((const uint8 *)dataTx_pcv)[idxTxBuf_u32];
        }
#endif
    }
    else
    {
        // use default data since TX data pointer is set to NULL_PTR
        dataTx_u32 = xDftData_u32;
    }

    return(dataTx_u32);
}


/*!
 ***********************************************************************************************************************
 * \rba_internal
 * \brief Store receive data depending on the RX buffer pointer and transfer type.
 *
 * \param[in] dataRx_u32        Receive data to be stored.
 * \param[in] dataRx_pv         Pointer to the receive data buffer.
 *                              If the pointer is ::NULL_PTR the receive data dataRx_u32 will be discarded.
 * \param[in] xTrfTyp_u32       Transfer type (uint8, uint16 or uint32).
 * \param[in] idxRxBuf_u32      Index of RX buffer.
 ***********************************************************************************************************************
 */
LOCAL_INLINE void Spi_PrvStoreRxData(uint32 dataRx_u32,
                                     void * dataRx_pv,
                                     uint32 xTrfTyp_u32,
                                     uint32 idxRxBuf_u32)
{
    // prevent compiler warning in case only one transfer type is present
    (void)xTrfTyp_u32;

    // store RX data
    if (dataRx_pv != NULL_PTR)
    {
        // store RX data depending on transfer type
        // -> match 16bit transfer type 1st because it is the most likely transfer type
        // -> second is 32bit
        // -> last is 8bit transfer type because it is the least likely transfer type
#if (defined(SPI_CFG_ENA_TRF_TYP_UINT16))
#if (defined(SPI_CFG_ENA_TRF_TYP_UINT32) || defined(SPI_CFG_ENA_TRF_TYP_UINT8))
        if (xTrfTyp_u32 == SPI_PRV_TRF_TYP_UINT16)
#endif
        {
            // 16bit transfer type, use uint16 cast
            /* MR12 RULE 11.5 VIOLATION:
               Cast is necessary to support flexible buffer type depending on data width. */
            ((uint16 *)dataRx_pv)[idxRxBuf_u32] = (uint16)dataRx_u32;
        }
#if (defined(SPI_CFG_ENA_TRF_TYP_UINT32) || defined(SPI_CFG_ENA_TRF_TYP_UINT8))
        else
#endif
#endif
#if (defined(SPI_CFG_ENA_TRF_TYP_UINT32))
#if (defined(SPI_CFG_ENA_TRF_TYP_UINT8))
        if (xTrfTyp_u32 == SPI_PRV_TRF_TYP_UINT32)
#endif
        {
            // 32bit transfer type, use uint32 cast
            /* MR12 RULE 11.5 VIOLATION:
               Cast is necessary to support flexible buffer type depending on data width. */
            ((uint32 *)dataRx_pv)[idxRxBuf_u32] = dataRx_u32;
        }
#if (defined(SPI_CFG_ENA_TRF_TYP_UINT8))
        else
#endif
#endif
#if (defined(SPI_CFG_ENA_TRF_TYP_UINT8))
        {
            // 8bit transfer type, use uint8 cast
            /* MR12 RULE 11.5 VIOLATION:
               Cast is necessary to support flexible buffer type depending on data width. */
            ((uint8 *)dataRx_pv)[idxRxBuf_u32] = (uint8)dataRx_u32;
        }
#endif
    }
    else
    {
        // in case the RX buffer pointer is a NULL_PTR discard the received data
        (void)dataRx_u32;
    }
}


/*!
 ***********************************************************************************************************************
 * \rba_internal
 * \brief Swap Tx data to prepare for 32bit transmission with XSPI mode.
 *
 * To be able to transfer 32bit Tx data using DMA in XSPI mode the data needs to be swapped at the 16bit boundary.
 *
 * \param[in] dataTx_u32        Transmit data to be swapped.
 *
 * \retval uint32   Swapped TX data.
 ***********************************************************************************************************************
 */
LOCAL_INLINE uint32 Spi_PrvSwapTxData(uint32 dataTx_u32)
{
    return((dataTx_u32 << 16uL) | (dataTx_u32 >> 16uL));
}


// #ifndef SPI_PRV_INL_H
#endif

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/

/*<RBHead>
 ***********************************************************************************************************************
 * End of header file: $Name______:$
 ***********************************************************************************************************************
</RBHead>*/
