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

#ifndef SPI_TYPES_H
#define SPI_TYPES_H


/*
 ***********************************************************************************************************************
 * Type definitions
 ***********************************************************************************************************************
*/

//! \brief Data type that is used for data buffer sizes and transfer word counts.
typedef uint16 Spi_NumberOfDataType;

//! \brief Data type used to identify a hardware unit.
typedef uint8 Spi_HWUnitType;

//! \brief Data buffer type as of AR4.1
typedef uint8 Spi_DataBufferType;

//! \brief Data type select between the supported buffer types.
typedef enum
{
  SPI_CHANNEL_EB,           //!< External buffer selector.
  SPI_CHANNEL_IB            //!< Internal buffer selector.
} Spi_ChannelBufferType;

//! \brief This data type describes the possible driver states.
typedef enum
{
  SPI_UNINIT,               //!< Driver is not initialized.
  SPI_IDLE,                 //!< There is no ongoing transfer.
  SPI_BUSY                  //!< At least one transfer is in progress.
} Spi_StatusType;

//! \brief This data type describes the possible job results.
typedef enum
{
  SPI_JOB_OK,               //!< Job transfer complete.
  SPI_JOB_PENDING,          //!< Job transfer is pending.
  SPI_JOB_FAILED            //!< Job transfer has failed.
} Spi_JobResultType;

//! \brief This data type describes the possible sequence results.
typedef enum
{
  SPI_SEQ_OK,               //!< Sequence transfer complete.
  SPI_SEQ_PENDING,          //!< Sequence transfer pending.
  SPI_SEQ_FAILED,           //!< Sequence transfer has failed.
  SPI_SEQ_CANCELED,         //!< Sequence was canceled.
  SPI_SEQ_CANCEL_PENDING    //!< Cancel was requested but not yet executed.
} Spi_SeqResultType;

//! \brief This data type describes the possible asynchronous modes.
typedef enum
{
  SPI_POLLING_MODE,         //!< Asynchronous transfer is ensured by polling.
  SPI_INTERRUPT_MODE        //!< Asynchronous transfer is ensured by interrupts.
} Spi_AsyncModeType;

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
