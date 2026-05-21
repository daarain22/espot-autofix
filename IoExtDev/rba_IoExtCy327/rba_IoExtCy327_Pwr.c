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

//--------------------------------------------------------------------------------------------------------------------
//! \rba_comp rba_IoExtCy327
//! @{
//-------
/*
 ***************************************************************************************************
 *
 * rba_IoExtCy327_PowerSet
 * rba_IoExtCy327_PowerGet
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
#include "rba_IoExtCy327_Cfg_SchM.h"


//--------------------------------------------------------------------------------------------------------------------
// Constants
//--------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTCY327_START_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H

const rba_IoSigPwr_PwrDeviceInterface_tst rba_IoExtCy327_PwrInterface_cst =
{
    &rba_IoExtCy327_OpenMrly,
    &rba_IoExtCy327_CloseMrly,
    &rba_IoExtCy327_SwitchOnPwrSply,
    &rba_IoExtCy327_SwitchOffPwrSply,
    &rba_IoExtCy327_GetWakeUpSource,
    &rba_IoExtCy327_EnableWakeUp,
    &rba_IoExtCy327_FinishWakeUp,
    &rba_IoExtCy327_ReadPwrFailStatus,
    &rba_IoExtCy327_SwitchToPollMode,
    &rba_IoExtCy327_PwrSetCanWakCond
};

#define  RBA_IOEXTCY327_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H

/*-------------------------------------------------------------------------------------------------------------------*
 * Globals
 *------------------------------------------------------------------------------------------------------------------*/

#define  RBA_IOEXTCY327_START_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H

uint8   rba_IoExtCy327_xNvramBuffer_u8[RBA_IOEXTCY327_NVRAM_SIZE];      /* global buffer for the stop-counter */


#define  RBA_IOEXTCY327_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H


#define  RBA_IOEXTCY327_START_SEC_VAR_CLEARED_BOOLEAN
#include RBA_IOEXTCY327_MEMMAP_H

static boolean rba_IoExtCy327_IsFinishWakeupPending_b;
boolean rba_IoExtCy327_osHasStarted_b;

#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
/* bit(if TRUE) signifies that Abstract APIs are in use */
/* Declare and define only if DET is enabled, otherwise this bit is not used anywhere*/
boolean rba_IoExtCy327_isAbstractPwrApiInUse_b;
#endif

#define  RBA_IOEXTCY327_STOP_SEC_VAR_CLEARED_BOOLEAN
#include RBA_IOEXTCY327_MEMMAP_H

#define  RBA_IOEXTCY327_START_SEC_VAR_CLEARED_8BIT
#include RBA_IOEXTCY327_MEMMAP_H

uint8 rba_IoExtCy327_xPowerFailed_u8;

#define  RBA_IOEXTCY327_STOP_SEC_VAR_CLEARED_8BIT
#include RBA_IOEXTCY327_MEMMAP_H

#if (RBA_IOEXTCY327_CFG_STC_API ==  STD_ON)
#define  RBA_IOEXTCY327_START_SEC_POWER_ON_CLEARED_16
#include RBA_IOEXTCY327_MEMMAP_H

/* variable in PROT-RAM-area which stores the Stc mode in NVM RAM */
uint16 rba_IoExtCy327_StcMode_Nvm_Prv_u16[RBA_IOEXTCY327_PRV_STC_NVM_BUFLEN];

#define  RBA_IOEXTCY327_STOP_SEC_POWER_ON_CLEARED_16
#include RBA_IOEXTCY327_MEMMAP_H
#endif

//--------------------------------------------------------------------------------------------------------------------
// Code
//--------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTCY327_START_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H

// Abstract API Start section-----------------------------------------------------------------------------------------

//--------------------------------------------------------------------------------------------------------------------

//--------------------------------------------------------------------------------------------------------------------
//! \brief rba_IoExtCy327_OpenMrly function for the abstract PWR interface
//
//! This function Opens the MainRelay
//! It works in polling mode (Ini/Shtdwn ) and interrupt mode.
//
//! \rba_notreentrant
//! \rba_sync
//
//! \retval rba_IoSigPwr_stComplete_e    Main-relay can be opened
//! \retval rba_IoSigPwr_stPending_e    (Current impl, no pending state)execution is in process to open the main-realy
//! \retval  rba_IoSigPwr_stFailed_e     Comm error, rba_IoExtCy327_OpenMrly routine failed

//--------------------------------------------------------------------------------------------------------------------

rba_IoSigPwr_ReturnType_ten rba_IoExtCy327_OpenMrly(void)
{
    uint8                                 xValue_u8;
    uint16                                xStatReg_u16;
    Spi_SequenceType                      SeqId_u8;
    rba_IoSigPwr_ReturnType_ten         retVal = rba_IoSigPwr_stComplete_e;

    /*Abstract API is in use, Set the Flag rba_IoExtCy327_isAbstractPwrApiInUse_b to TRUE.
     * Corresponding Bit access APIs(i.e wirte to FIN_WAK, NL etc) should not be used.
     * if both abstract API and bit access APIs are used then DET will appear with Ids 254, 135, 12, 96
     */
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
    rba_IoExtCy327_isAbstractPwrApiInUse_b = TRUE;
#endif

    /** Read ST from the the hw register **/
    xValue_u8 = rba_IoExtCy327_PowerGet( RBA_IOEXTCY327_RP_IDX_RD_STATUS ,RBA_IOEXTCY327_STAT_ST_MSK );
    if( xValue_u8 == RBA_IOEXTCY327_PRV_COM_ERR)
    {

        /* comm error, ST status could not be read successfully*/
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
        (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                         RBA_IOEXTCY327_INSTANCE_ID,
                         RBA_IOEXTCY327_SERVICE_ID_OPEN_MRLY,
                         RBA_IOEXTCY327_E_COM_SPI );
#endif
        retVal = rba_IoSigPwr_stFailed_e;
    }

    /** check the state of ST **/
    else if(xValue_u8 == RBA_IOEXTCY327_PRV_ST_ON)
    {
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
            (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                             RBA_IOEXTCY327_INSTANCE_ID,
                             RBA_IOEXTCY327_SERVICE_ID_OPEN_MRLY,
                             RBA_IOEXTCY327_E_OPEN_MRLY_ST_ON );
#endif

        /** Main-relay can't be opened as ST(T15) is ON**/
        retVal = rba_IoSigPwr_stFailed_e;
    }
    else /**START -- no read error and ST(T15) is off**/
    {


        const rba_IoExtCy327_Device_ct  * Dev_cps            = rba_IoExtCy327_Prv_PbConfig_pcst->Device_cast;
        const rba_IoExtCy327_PbDevice_ct* const DevPb_cpcst= rba_IoExtCy327_Prv_PbConfig_pcst->DevicePb_cpcst;
        Spi_DataType * xTxData_puo                          = Dev_cps->MRSet_s.Ch_cps->Tx_puo;
        Spi_DataType *  xRxData_puo                         = Dev_cps->MRSet_s.Ch_cps->Rx_puo;
        Spi_DataType *  xDataORI_puo;
        Spi_DataType *  xCheckByte_puo;

        /**Read the value of R_SetMr bit***/
        xValue_u8 = rba_IoExtCy327_PowerGet( RBA_IOEXTCY327_RP_IDX_RD_MR ,RBA_IOEXTCY327_MR_RSETMR_MSK   ) ;

      if(xValue_u8 != RBA_IOEXTCY327_INVALID_VALUE)
      {
        if( xValue_u8  == RBA_IOEXTCY327_PRV_RSETMR_SET )
        {

            /**read the Rx buffer of pwrset transmission, will be used to check the last pwrset TX success**/
            xCheckByte_puo  = DevPb_cpcst->PWRSet_s.Ch_cps->Rx_puo;

            /**check if last pwrset transmission was successful**/
            if( ( xCheckByte_puo[RBA_IOEXTCY327_WP_IDX_WR_STATUS] & RBA_IOEXTCY327_CHECK_BYTE_MASK) ==
                                                                                    RBA_IOEXTCY327_CHECK_BYTE_VALUE )
            {


                /**START - Core lock for Pwrset buffer update**/
                SchM_Enter_rba_IoExtCy327_GlobalVariables();

            /*Read pwrset Tx buf to read STAT_REG register(last successful Tx), to store Fin_wak bit current status*
             *latch value will be used to restore the status of Fin_wak later                                      */

                    xDataORI_puo    = DevPb_cpcst->PWRSet_s.Ch_cps->Tx_puo;
                    xStatReg_u16     = xDataORI_puo[RBA_IOEXTCY327_WP_IDX_WR_STATUS];

                    /** Set Fin_wak in the MRSET SPI sequence to reset R_SETMR, required to open the MRLY**/
                    xTxData_puo[RBA_IOEXTCY327_MR_IDX_WR_FIN_WAK]= (xStatReg_u16 |
                                                                   (uint16)RBA_IOEXTCY327_STAT_FINWAK_MSK);


                    /** Restore the previous state of Fin_wak and Set NL in the MRSET SPI sequence**/
                    xTxData_puo[RBA_IOEXTCY327_MR_IDX_WR_STATUS]= (xStatReg_u16 | (uint16)RBA_IOEXTCY327_STAT_NL_SET);

                    /**update pwrset buffer, to copy NL status same as in MRSET seq                 **/
                    /**so that next Tx of pwrset can't change NL status(if not intended to)         **/
                    rba_IoExtCy327_xPowerSetBuffer_auo[RBA_IOEXTCY327_WP_IDX_WR_STATUS] |=
                                                                            (Spi_DataType)RBA_IOEXTCY327_STAT_NL_SET;

                /**pwrset update done, release core lock**/
                SchM_Exit_rba_IoExtCy327_GlobalVariables();

                if(rba_IoExtCy327_stSpiInterruptMode_b == FALSE)
                {
                    /**API running in ini or shtdwn phase, polling mode**/
                    SeqId_u8 = Dev_cps->MRSet_s.Id_cu8;

                    if (Spi_RbTransmit(SeqId_u8) == E_OK)
                    {
                        while (Spi_GetSequenceResult(SeqId_u8) == SPI_SEQ_PENDING)
                        {

                        }
                        /**Read Rx buffer of MrSet_s sequence**/
                        xRxData_puo  = Dev_cps->MRSet_s.Ch_cps->Rx_puo;

                        if( (xRxData_puo[RBA_IOEXTCY327_MR_IDX_WR_STATUS] & RBA_IOEXTCY327_CHECK_BYTE_MASK) !=
                                                                                     RBA_IOEXTCY327_CHECK_BYTE_VALUE )
                        {
                            retVal = rba_IoSigPwr_stFailed_e;
                        }
                    }
                    else
                    {
                        retVal = rba_IoSigPwr_stFailed_e;
                    }
                }
                else
                {
                    /* Scheduling is running and so the sequence will be send by the cy327_proc. */
                    rba_IoExtCy327_VarChipInfo_s.ActSeq_u8 |= RBA_IOEXTCY327_REQ_MRSET;   /*activate sending Tx  */
                }

            }/*End of pwrset Tx success check*/
            else
            {
                /*SPI transmission while sending last pwrset sequence                       *
                 *(this pwrset Tx is being read to get the current status of Fin_wak hw bit)*/
                retVal = rba_IoSigPwr_stFailed_e;
            }
        }/** END -- if( xValue_u8  == RBA_IOEXTCY327_PRV_RSETMR_SET ) **/
        else
        {
            /**if R_SETMR is not set, Fin_wak remain unchanged. Open Main Relay**/
            rba_IoExtCy327_PowerSet ( RBA_IOEXTCY327_WP_IDX_WR_STATUS ,RBA_IOEXTCY327_STAT_NL_MSK,
                                                                                         RBA_IOEXTCY327_STAT_NL_MSK );

            /**if API is running in ini phase, check if CommErr**/
            if( (rba_IoExtCy327_stSpiInterruptMode_b == FALSE) &&
                    (rba_IoExtCy327_ComErr_ini != RBA_IOEXTCY327_PRV_NO_COM_ERR))
            {
                /**comm error in ini phase**/
                retVal =  rba_IoSigPwr_stFailed_e;
            }
        }
      }
      else
      {
          retVal = rba_IoSigPwr_stFailed_e;
      }
    }/**END -- no read error and ST(T15) is off**/

    return retVal;
}



//--------------------------------------------------------------------------------------------------------------------
//! \brief GetWakeUpSource function for the abstract PWR interface
//
//! This function retrieves the states of the wake-up sources
//! It works in polling mode (Ini ) and interrupt mode.
//
//! \rba_notreentrant
//! \rba_sync
//
//! \param [out] stSources_pu8  Pointer to the bit-field for the states of the wake-up sources
//
//! \retval E_OK      Getting the states of the wake-up sources finished successful
//! \retval E_NOT_OK  Invalid parameters or SPI communication failed

/* Function prameter *stSources_pu8 provide the info about wakeup sources
 * =================================================================================================
 *
 *   reserved
 *   | reserved
 *   | | STC wakeup active
 *   | | | reserved
 *   | | | |
 *   | | | | wakeup source PIN3
 *   | | | | | wakeup source PIN2
 *   | | | | | | wakeup source PIN1
 *   | | | | | | | wakeup source CAN
 *   | | | | | | | |

 *  +-+-+-+-+-+-+-+-+
 *  | | | | | | | | |
 *  +-+-+-+-+-+-+-+-+
 *  |7 6 5 4|3 2 1 0|
 *  Todo: This structure is defined by IoSigPwr and should be followed by all Stabies,
 *        if this get updated/changed in IoSigPwr then it should be updated here as well.
 *        here the pictorial view given for quick view only
 */


Std_ReturnType rba_IoExtCy327_GetWakeUpSource(rba_IoSigPwr_stWakeUpSources_tu8 *stSources_pu8)
{
    uint8          xSpiData_u8;
    uint16         xValue_u16;
#if (RBA_IOEXTCY327_CFG_CAN_WAKEUP_LOCK_ENABLE_API == STD_ON)
    uint16         xValue_RD_WAK_CAN_REG_u16;
    Std_ReturnType  xreturnValue_IoMcuDio_Get_b;
#endif /* RBA_IOEXTCY327_CFG_CAN_WAKEUP_LOCK_ENABLE_API == STD_ON */

    Spi_SequenceType SeqId_u8;
    const rba_IoExtCy327_Device_ct* Dev_cps   = rba_IoExtCy327_Prv_PbConfig_pcst->Device_cast;
    rba_IoSigPwr_stWakeUpSources_tu8 wakSources_u8 ;
    Std_ReturnType retVal = E_OK;

    if ( NULL_PTR == stSources_pu8 )
    {
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
        (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                         RBA_IOEXTCY327_INSTANCE_ID,
                         RBA_IOEXTCY327_SERVICE_ID_PWR_GET_WAK_SRC,
                         RBA_IOEXTCY327_E_PARAM_NULL );
#endif
        retVal = E_NOT_OK;
    }
    else
    {
        if(rba_IoExtCy327_stSpiInterruptMode_b == TRUE)
        {
            /**OS is running, PowerGetBuffer is already updated in 10ms proc**/

            xValue_u16 = (uint16)rba_IoExtCy327_xPowerGetBuffer_auo[RBA_IOEXTCY327_RP_IDX_RD_WAK];/* get rx value   */

        }
        else
        {
#if (RBA_IOEXTCY327_CFG_CAN_WAKEUP_LOCK_ENABLE_API == STD_ON)

            //Start section - read CAN port first
           xreturnValue_IoMcuDio_Get_b = rba_IoMcuDio_Get( RBA_IOEXTCY327_CAN_RX_XMCUDIO,&rba_IoExtCy327_CanRx_en);
		   //Stop section - read CAN port first

#endif /* RBA_IOEXTCY327_CFG_CAN_WAKEUP_LOCK_ENABLE_API == STD_ON */

           /** Trigger a SPI Tx if Os is not running and update PowerGetBuffer based on the data received over SPI **/
            SeqId_u8 = Dev_cps->PWRGet_s.Id_cu8;

            if (Spi_RbTransmit(SeqId_u8) == E_OK)
            {
                while (Spi_GetSequenceResult(SeqId_u8) == SPI_SEQ_PENDING)
                {

                }
            }
            /**core locking to protect global array update in case of parallel processing in non Os area**/
            SchM_Enter_rba_IoExtCy327_GlobalVariables();
            rba_IoExtCy327_UpdatePowerGetBuffer();
            xValue_u16 = (uint16)rba_IoExtCy327_xPowerGetBuffer_auo[RBA_IOEXTCY327_RP_IDX_RD_WAK]; /* get rx value */
            SchM_Exit_rba_IoExtCy327_GlobalVariables();

#if (RBA_IOEXTCY327_CFG_CAN_WAKEUP_LOCK_ENABLE_API == STD_ON)
			// Start Section
			xValue_RD_WAK_CAN_REG_u16 = (uint16)rba_IoExtCy327_xPowerGetBuffer_auo[RBA_IOEXTCY327_RP_IDX_RD_WAK_CAN];

			if(((xValue_RD_WAK_CAN_REG_u16 & RBA_IOEXTCY327_CHECK_BYTE_MASK) == RBA_IOEXTCY327_CHECK_BYTE_VALUE)
			            && (xreturnValue_IoMcuDio_Get_b != E_NOT_OK))
			{
				if (( (uint8)(xValue_RD_WAK_CAN_REG_u16 & RBA_IOEXTCY327_CANWAK_LOCK_MSK) == 0) &&
				        ( rba_IoExtCy327_CanRx_en == rba_IoSigDio_stIdle_e) )
				{
				    /* CAN wakeup lock is detected */
					SeqId_u8 = Dev_cps->CANMODESet_s.Id_cu8;
					/* Send spi seq to unlock CAN wakeups */
					if (Spi_RbTransmit(SeqId_u8) == E_OK)
					{
						while (Spi_GetSequenceResult(SeqId_u8) == SPI_SEQ_PENDING)
						{

						}
						if(rba_IoExtCy327_CanWakeUpLock_Ctr_u8 < 0xFF)
						{
						  rba_IoExtCy327_CanWakeUpLock_Ctr_u8 = rba_IoExtCy327_CanWakeUpLock_Ctr_u8 + 1;
						}
					}
					else
					{
            /*Comm err, SPI transmission wasn't successful*/
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
    (void) Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                     RBA_IOEXTCY327_INSTANCE_ID,
                     RBA_IOEXTCY327_SERVICE_ID_CANMODE_FLIP,
                     RBA_IOEXTCY327_E_CANMODE_FLIP );
#endif
					}
				}
			}
			//end section -
#endif /* RBA_IOEXTCY327_CFG_CAN_WAKEUP_LOCK_ENABLE_API == STD_ON */

        }

        if ((xValue_u16 & RBA_IOEXTCY327_CHECK_BYTE_MASK) != RBA_IOEXTCY327_CHECK_BYTE_VALUE)
        {
            /*COM-Error while reading the wakup register content*/

            /*Just return the error code. Do not copy the register bit into the referenced variable*/
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
            (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                             RBA_IOEXTCY327_INSTANCE_ID,
                             RBA_IOEXTCY327_SERVICE_ID_PWR_GET_WAK_SRC,
                             RBA_IOEXTCY327_E_COM_SPI );
#endif
            retVal = E_NOT_OK;
        }
        else
        {
            /*data read successfully, extract 8bit data */
            xSpiData_u8 = (uint8)xValue_u16;
            /*make the bit field i.e stSources_pu8*/
            /*Local copy wakSources_u8 used for bitfield to have data consistency */
            wakSources_u8 = RBA_IOSIGPWR_MSK_WAKEUPSOURCE_NONE; /* clear sw buffer or bit-field*/

            /* Extract all wakeup sources and check if wakeup is there only then make bit-field *
             * otherwise bit-field will be empty                                                */
            if ( RBA_IOSIGPWR_MSK_WAKEUPSOURCE_NONE != (uint8)(xSpiData_u8 & RBA_IOEXTCY327_WAK_SRC_MASK) )
            {
                /*wakeup present, start preparing Bit field defined by IoSigPwr*/
                if ( TRUE == Bfx_TstBitMask_u8u8_u8( xSpiData_u8, RBA_IOEXTCY327_WAK_RWAKCAN_MSK ) )
                {
                    Bfx_SetBitMask_u8u8( &wakSources_u8, RBA_IOSIGPWR_MSK_WAKEUPSOURCE_CAN );
                }
                if ( TRUE == Bfx_TstBitMask_u8u8_u8( xSpiData_u8, RBA_IOEXTCY327_WAK_RWAKPIN1_MSK ) )
                {
                    Bfx_SetBitMask_u8u8( &wakSources_u8, RBA_IOSIGPWR_MSK_WAKEUPSOURCE_PIN1 );
                }
                if ( TRUE == Bfx_TstBitMask_u8u8_u8( xSpiData_u8, RBA_IOEXTCY327_WAK_RWAKPIN2_MSK ) )
                {
                    Bfx_SetBitMask_u8u8( &wakSources_u8, RBA_IOSIGPWR_MSK_WAKEUPSOURCE_PIN2 );
                }
                if ( TRUE == Bfx_TstBitMask_u8u8_u8( xSpiData_u8, RBA_IOEXTCY327_WAK_RWAKPIN3_MSK ) )
                {
                    Bfx_SetBitMask_u8u8( &wakSources_u8, RBA_IOSIGPWR_MSK_WAKEUPSOURCE_PIN3 );
                }
                if ( TRUE == Bfx_TstBitMask_u8u8_u8( xSpiData_u8, RBA_IOEXTCY327_WAK_RWAKSTC_MSK ) )
                {
                    Bfx_SetBitMask_u8u8( &wakSources_u8, RBA_IOSIGPWR_MSK_WAKEUPSOURCE_TIMER );
                }
            }
            else
            {
                /* Bit-field will be empty */
            }
            /*update bit field i.e stSources_pu8 only once with wakeup source(s) info*/
            *stSources_pu8 = wakSources_u8;
        }
    }

    return ( retVal );
}


//--------------------------------------------------------------------------------------------------------------------
//! \brief rba_IoExtCy327_SwitchOnPwrSply function for the abstract PWR interface
//
//! This function Switch the power supply ON i.e. VPR, VDDx, Gx
//! It works in polling mode (Ini/shtdwn ) and interrupt mode.
//
//! \rba_notreentrant
//! \rba_sync
//
//! \retval rba_IoSigPwr_stComplete_e   rba_IoExtCy327_SwitchOnPwrSply routine instructions are added in SPI queue
//! \retval  rba_IoSigPwr_stFailed_e   --Comm error, rba_IoExtCy327_SwitchOnPwrSply routine failed


rba_IoSigPwr_ReturnType_ten rba_IoExtCy327_SwitchOnPwrSply(void)
{
    rba_IoSigPwr_ReturnType_ten retVal = rba_IoSigPwr_stComplete_e;
    const rba_IoExtCy327_DeviceConfig_tst* const Device_cacst = rba_IoExtCy327_Prv_PbConfig_pcst->Device_cpcst;
    boolean isPermSply_b = Device_cacst->isPremSplSys_b;
    uint16                      xBitMask_u16 = 0;
    uint16                      xBitValue_u16 = 0;

    /*Abstract API is in use, Set the Flag rba_IoExtCy327_isAbstractPwrApiInUse_b to TRUE.
     * Corresponding Bit access APIs(i.e wirte to FIN_WAK, NL etc) should not be used.
     * if both abstract API and bit access APIs are used then DET will appear with Ids 254, 135, 12, 96
     */
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
    rba_IoExtCy327_isAbstractPwrApiInUse_b = TRUE;
#endif


    /*switch on power supply -- PSOFF --> Low */

    /*check if system is NPSS */
    if (isPermSply_b == RBA_IOEXTCY327_PRV_NPSS)
    {
        /** For NPSS system, Switch ON pwr supply and Close the Main-relay **/
        xBitMask_u16 = ((uint16)(RBA_IOEXTCY327_STAT_PSOFF_MSK | RBA_IOEXTCY327_STAT_NL_MSK));

    }
    else
    {
        /** For PSS system, Switch ON pwr supply only  **/
        xBitMask_u16 = (uint16)RBA_IOEXTCY327_STAT_PSOFF_MSK ;
    }

    /**send the Pwrset seq to switch on pwrsupply and (if NPSS)close main relay**/
    /**that is why xBitValue_u16 is zero                                       **/
    rba_IoExtCy327_PowerSet ( RBA_IOEXTCY327_WP_IDX_WR_STATUS , xBitMask_u16, xBitValue_u16 );

    /**if API is running in ini phase, check if CommErr**/
  if( (rba_IoExtCy327_stSpiInterruptMode_b  == FALSE) && (rba_IoExtCy327_ComErr_ini != RBA_IOEXTCY327_PRV_NO_COM_ERR))
  {
        /**comm error in ini phase**/
        retVal =  rba_IoSigPwr_stFailed_e;
  }
    /* if SPI is running in interrupt mode, pwrset-seq will be scheduled for Tx Proc           */
    /* in case SeQ is rejected, DET error will appear                                          */
    /* (see the code where pwrset is added in SPI queue in Cy327_Tx_Proc)                      */
    /* if SPI si running in Polling mode, pwerset-seq will be sent immdeatily                  */
    return retVal;

}

//--------------------------------------------------------------------------------------------------------------------
//! \brief rba_IoExtCy327_SwitchOffPwrSply function for the abstract PWR interface
//
//! This function Switch the power supply OFF
//! It works in polling mode (Ini/shtdwn ) and interrupt mode.
//
//! \rba_notreentrant
//! \rba_sync
//
//! \retval rba_IoSigPwr_stComplete_e   rba_IoExtCy327_SwitchOffPwrSply routine instructions are added in SPI queue
//! \retval  rba_IoSigPwr_stFailed_e   --Comm error, rba_IoExtCy327_SwitchOffPwrSply routine failed

rba_IoSigPwr_ReturnType_ten rba_IoExtCy327_SwitchOffPwrSply(void)
{
    Std_ReturnType                               stdReturnVal_uo;
    uint8                                 xValue_u8;
    uint16                                xStatReg_u16;
    rba_IoSigPwr_stWakeUpSources_tu8      stSources_pu8;
    Spi_SequenceType                      SeqId_u8;
    rba_IoSigPwr_ReturnType_ten         retVal = rba_IoSigPwr_stComplete_e;

    /*Abstract API is in use, Set the Flag rba_IoExtCy327_isAbstractPwrApiInUse_b to TRUE.
     * Corresponding Bit access APIs(i.e wirte to FIN_WAK, NL etc) should not be used.
     * if both abstract API and bit access APIs are used then DET will appear with Ids 254, 135, 12, 96
     */
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
    rba_IoExtCy327_isAbstractPwrApiInUse_b = TRUE;
#endif

    /** Read ST from the the hw register **/
    xValue_u8 = rba_IoExtCy327_PowerGet( RBA_IOEXTCY327_RP_IDX_RD_STATUS ,RBA_IOEXTCY327_STAT_ST_MSK );
    if( xValue_u8 == RBA_IOEXTCY327_PRV_COM_ERR)
    {

        /* comm error, ST status could not be read successfully*/
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
        (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                         RBA_IOEXTCY327_INSTANCE_ID,
                         RBA_IOEXTCY327_SERVICE_ID_PSOFF,
                         RBA_IOEXTCY327_E_COM_SPI );
#endif
        retVal = rba_IoSigPwr_stFailed_e;
    }
    /** check the state of ST **/
    else if(xValue_u8 == RBA_IOEXTCY327_PRV_ST_ON)
    {
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
            (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                             RBA_IOEXTCY327_INSTANCE_ID,
                             RBA_IOEXTCY327_SERVICE_ID_PSOFF,
                             RBA_IOEXTCY327_E_PSOFF );
#endif
        /** Main-relay can't be opened as ST(T15) is ON**/
        retVal = rba_IoSigPwr_stFailed_e;
    }
    else
    {
        /**No Comm error while reading data and ST(T15) is off, check other dependancies**/

        const rba_IoExtCy327_Device_ct  * Dev_cps   = rba_IoExtCy327_Prv_PbConfig_pcst->Device_cast;
        const rba_IoExtCy327_PbDevice_ct* const DevPb_cpcst= rba_IoExtCy327_Prv_PbConfig_pcst->DevicePb_cpcst;
        Spi_DataType *  xTxData_puo    = Dev_cps->PSOFSet_s.Ch_cps->Tx_puo;
        Spi_DataType *  xRxData_puo    = Dev_cps->PSOFSet_s.Ch_cps->Rx_puo;
        Spi_DataType *  xDataORI_puo;
        Spi_DataType *  xCheckByte_puo;

        /**Read the value of R_SetMr bit***/
        xValue_u8 = rba_IoExtCy327_PowerGet( RBA_IOEXTCY327_RP_IDX_RD_MR ,RBA_IOEXTCY327_MR_RSETMR_MSK   ) ;

        /* Read wakeup sources, also return value ignored as before reaching this point COM err is already checked */
        stdReturnVal_uo = rba_IoExtCy327_GetWakeUpSource( &stSources_pu8 );

    if((xValue_u8 != RBA_IOEXTCY327_INVALID_VALUE) && (stdReturnVal_uo != E_NOT_OK))
    {
        /** check if R_SETMR is SET   OR    any wake up is active**/
        if( (xValue_u8  == RBA_IOEXTCY327_PRV_RSETMR_SET ) || (stSources_pu8 !=RBA_IOSIGPWR_MSK_WAKEUPSOURCE_NONE) )
        {

            /**read the Rx buffer of pwrset transmission, will be used to check the last pwrset TX success**/
            xCheckByte_puo  = DevPb_cpcst->PWRSet_s.Ch_cps->Rx_puo;

            /**check if last pwrset transmission was successful**/
            if( ( xCheckByte_puo[RBA_IOEXTCY327_WP_IDX_WR_STATUS] & RBA_IOEXTCY327_CHECK_BYTE_MASK) ==
                                                                                    RBA_IOEXTCY327_CHECK_BYTE_VALUE )
            {


                /**START - Core lock for Pwrset buffer update**/
                SchM_Enter_rba_IoExtCy327_GlobalVariables();

              /*Read pwrset Tx buf to read STAT_REG register(last successful Tx),to store Fin_wak bit current status*
               *latch value will be used to restore the status of Fin_wak later                                     */

                    xDataORI_puo    = DevPb_cpcst->PWRSet_s.Ch_cps->Tx_puo;
                    xStatReg_u16     = xDataORI_puo[RBA_IOEXTCY327_WP_IDX_WR_STATUS];

                    /** Set Fin_wak in the MRSET SPI sequence to reset R_SETMR, required to open the MRLY**/
                    xTxData_puo[RBA_IOEXTCY327_PSOF_IDX_WR_FIN_WAK]= (xStatReg_u16 |
                                                                             (uint16)RBA_IOEXTCY327_STAT_FINWAK_MSK);

                    /** Restore the previous state of Fin_wak(i.e value in xStatReg_u16 ) and            **
                     ** Set NL(open mrly) and PSOFF(switchOff pwr supply) in the MRSET SPI sequence      **/
                    xTxData_puo[RBA_IOEXTCY327_PSOF_IDX_WR_STATUS]= (xStatReg_u16 |
                                             ((uint16)(RBA_IOEXTCY327_STAT_NL_SET | RBA_IOEXTCY327_STAT_PSOFF_MSK)));

                    /**update pwrset buffer, to copy NL and PSOFF status same as in PSOFSET seq               **/
                    /**so that next Tx of pwrset can't change NL and PSOFF status(if not intended to)         **/
                    rba_IoExtCy327_xPowerSetBuffer_auo[RBA_IOEXTCY327_WP_IDX_WR_STATUS] |=
                                       ((Spi_DataType)( RBA_IOEXTCY327_STAT_NL_SET | RBA_IOEXTCY327_STAT_PSOFF_MSK));

                /**pwrset update done, release core lock**/
                SchM_Exit_rba_IoExtCy327_GlobalVariables();

                if(rba_IoExtCy327_stSpiInterruptMode_b  == FALSE)
                {
                    /**API running in ini or shtdwn phase, polling mode**/
                    SeqId_u8 = Dev_cps->PSOFSet_s.Id_cu8;

                    if (Spi_RbTransmit(SeqId_u8) == E_OK)
                    {
                        while (Spi_GetSequenceResult(SeqId_u8) == SPI_SEQ_PENDING)
                        {

                        }
                        /**Read Rx buffer of MrSet_s sequence**/
                        xRxData_puo  = Dev_cps->PSOFSet_s.Ch_cps->Rx_puo;
                        if( (xRxData_puo[RBA_IOEXTCY327_PSOF_IDX_WR_STATUS] & RBA_IOEXTCY327_CHECK_BYTE_MASK) !=
                                                                                    RBA_IOEXTCY327_CHECK_BYTE_VALUE )
                        {
                           /**Comm Err**/
                            retVal = rba_IoSigPwr_stFailed_e;
                        }
                    }
                    else
                    {
                        /**Seq was not added successfully**/
                        retVal = rba_IoSigPwr_stFailed_e;
                    }
                }
                else
                {
                    /* Scheduling is running and so the sequence will be send by the cy327_proc. */
                    rba_IoExtCy327_VarChipInfo_s.ActSeq_u8 |= RBA_IOEXTCY327_REQ_PSOFSET;   /* activate Tx  */
                }

            }/**END --CHECK BYTE CHECK Success**/
            else
            {
                /**SPI transmission while sending last pwrset sequence                       **
                 **(this pwrset Tx is being read to get the current status of Fin_wak hw bit)**/
                retVal = rba_IoSigPwr_stFailed_e;
            }
        }/** END -- if( xValue_u8  == RBA_IOEXTCY327_PRV_RSETMR_SET ) **/
        else
        {
            /**if R_SETMR is not set, Fin_wak remain unchanged. Open Main Relay and switch off power supply**/
            rba_IoExtCy327_PowerSet (RBA_IOEXTCY327_WP_IDX_WR_STATUS,
                                    (RBA_IOEXTCY327_STAT_NL_MSK | RBA_IOEXTCY327_STAT_PSOFF_MSK),
                                    (RBA_IOEXTCY327_STAT_NL_MSK | RBA_IOEXTCY327_STAT_PSOFF_MSK) );

            /**if API is running in ini phase, check if CommErr**/
            if( (rba_IoExtCy327_stSpiInterruptMode_b == FALSE) &&
                    (rba_IoExtCy327_ComErr_ini != RBA_IOEXTCY327_PRV_NO_COM_ERR) )
            {
                /**comm error in ini phase**/
                retVal =  rba_IoSigPwr_stFailed_e;
            }
        }
      }
      else
      {
          retVal = rba_IoSigPwr_stFailed_e;
      }
    }/**END -- no read error and ST(T15) is off**/

    return retVal;
}

//--------------------------------------------------------------------------------------------------------------------
//! \brief rba_IoExtCy327_FinishWakeUp function for the abstract PWR interface
//
//! This function finish the wakeup if any
//! It works in polling mode (Ini ) and interrupt mode.
//
//! \rba_notreentrant
//! \rba_sync
//
//
//! \retval  rba_IoSigPwr_stFailed_e   --Comm error, rba_IoExtCy327_FinishWakeUp routine failed
//! \        rba_IoSigPwr_stComplete_e --rba_IoExtCy327_FinishWakeUp routine instructions are added in SPI queue



rba_IoSigPwr_ReturnType_ten rba_IoExtCy327_FinishWakeUp(void)
{

    Spi_DataType *                            xCheckByte_puo;
    rba_IoSigPwr_stWakeUpSources_tu8          stSources_pu8;
    uint8                                     xSpiData_u8;
    uint16                                    xBitMask_u16         = RBA_IOEXTCY327_STAT_FINWAK_MSK;
    uint16                                    xBitValue_u16        = RBA_IOEXTCY327_STAT_FINWAK_MSK;
    const rba_IoExtCy327_PbDevice_ct*         const DevPb_cpcst   = rba_IoExtCy327_Prv_PbConfig_pcst->DevicePb_cpcst;
    const rba_IoExtCy327_Device_ct  *         Dev_cps              = rba_IoExtCy327_Prv_PbConfig_pcst->Device_cast;
    const rba_IoExtCy327_DeviceConfig_tst*    const Device_cacst   = rba_IoExtCy327_Prv_PbConfig_pcst->Device_cpcst;
    boolean                                   isPermSply_b         = Device_cacst->isPremSplSys_b;
    rba_IoSigPwr_ReturnType_ten             retVal               = rba_IoSigPwr_stPending_e;
    Spi_DataType *                            xRxData_puo         = Dev_cps->PWRGet_s.Ch_cps->Rx_puo;
    uint8                                     stSources_u8         = RBA_IOEXTCY327_MSK_WAKEUPSOURCE_NONE;

    /*Abstract API is in use, Set the Flag rba_IoExtCy327_isAbstractPwrApiInUse_b to TRUE.
     * Corresponding Bit access APIs(i.e wirte to FIN_WAK, NL etc) should not be used.
     * if both abstract API and bit access APIs are used then DET will appear with Ids 254, 135, 12, 96
     */
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
    rba_IoExtCy327_isAbstractPwrApiInUse_b = TRUE;
#endif

    if(rba_IoExtCy327_IsFinishWakeupPending_b == FALSE)
    {
        /** check if System is NPSS **/
        if (isPermSply_b == RBA_IOEXTCY327_PRV_NPSS)
        {
            /** For NPSS system, Switch ON pwr supply and Close the Main-relay **/
            xBitMask_u16 |= (RBA_IOEXTCY327_STAT_PSOFF_MSK | RBA_IOEXTCY327_STAT_NL_MSK);

        }
        else
        {
            /** For PSS system, Switch ON pwr supply only and main-relay must remain unchanged  **/
            xBitMask_u16 |= RBA_IOEXTCY327_STAT_PSOFF_MSK ;
        }

        rba_IoExtCy327_PowerSet ( RBA_IOEXTCY327_WP_IDX_WR_STATUS , xBitMask_u16,  xBitValue_u16 );

        /**Case API called in ini/shtdown phase **/
        if (rba_IoExtCy327_stSpiInterruptMode_b  == FALSE)
        {
            /* MISRA RULE 12.4 VIOLATION: No functional effect */
            if ( (rba_IoExtCy327_ComErr_ini == RBA_IOEXTCY327_PRV_NO_COM_ERR) &&
                                                          (rba_IoExtCy327_GetWakeUpSource(&stSources_pu8) == E_OK)  )
            {
                /* in case of any of the following possibility occur, failed status would appear     */
                /* 1. Comm err while transmitting pwrset seq for fin_wak                             */
                /* 2. Comm err while reading wakeup reg(Hw) via SPI                                  */
                /* 3. wakup reg is not cleared i.e. wakups are not finished                         */
                if(RBA_IOSIGPWR_MSK_WAKEUPSOURCE_NONE == stSources_pu8)
                {
                    retVal = rba_IoSigPwr_stComplete_e;
                }
                else
                {
                   /* wakup reg is not cleared i.e. wakups are not finished*/
                    retVal =  rba_IoSigPwr_stFailed_e;
                }
            }
            else
            {
                /* Com err while read/write */
                retVal =  rba_IoSigPwr_stFailed_e;
            }
        }
        else
        {
            /* Scheduling is running, sequence will be sent by Tx Proc, exit with Pending state*/
            /* (hint: see the code where pwrset is added in SPI queue in Cy327_Tx_Proc)        */
            /* API has to be called again to get Complete/Failed status                        */
            rba_IoExtCy327_IsFinishWakeupPending_b = TRUE;
        }

    }
    else
    {
        xCheckByte_puo  = DevPb_cpcst->PWRSet_s.Ch_cps->Rx_puo;

        /**check if last pwrset transmission was successful**/
        if( ( xCheckByte_puo[RBA_IOEXTCY327_WP_IDX_WR_STATUS] & RBA_IOEXTCY327_CHECK_BYTE_MASK) ==
                                                                                    RBA_IOEXTCY327_CHECK_BYTE_VALUE )
        {
            /**check if Fin_wak bit is set or not**/
            if( (uint8)(xRxData_puo[RBA_IOEXTCY327_RP_IDX_RD_STATUS] & RBA_IOEXTCY327_STAT_FINWAK_MSK ) ==
                                                                                     RBA_IOEXTCY327_STAT_FINWAK_MSK )
            {
                /**Fin_wak bit is set, read PwrGet buffer to read wakup sources **/
                xRxData_puo    = Dev_cps->PWRGet_s.Ch_cps->Rx_puo;
                xSpiData_u8     = (uint8)xRxData_puo[RBA_IOEXTCY327_RP_IDX_RD_WAK];

                /**extract all wakeup sources**/
                stSources_u8 = (uint8)(xSpiData_u8 & RBA_IOEXTCY327_WAK_SRC_MASK);

                /**Check if wakeups are there**/
                if(   RBA_IOEXTCY327_MSK_WAKEUPSOURCE_NONE    !=   stSources_u8   )
                {
                    /**wakup(s) still there, not cleared. Return failed status and come out of pending state**/
                    retVal =  rba_IoSigPwr_stFailed_e;
                    rba_IoExtCy327_IsFinishWakeupPending_b = FALSE;
                }
                else
                {
                    /** All wakups are cleared, Return Complete status and come out of pending state**/
                    retVal =  rba_IoSigPwr_stComplete_e;
                    rba_IoExtCy327_IsFinishWakeupPending_b = FALSE;
                }

            }/**If Fin_wak bit is not set, exit with Pending state.     **
              **API has to be called again to get Complete/Failed status**/
        }
        else
        {
            /** Last pwrset Tx failed, Return failed status and come out of pending state**/
            retVal =  rba_IoSigPwr_stFailed_e;
            rba_IoExtCy327_IsFinishWakeupPending_b = FALSE;
        }
    }
    return retVal;
}


//--------------------------------------------------------------------------------------------------------------------
//! \brief rba_IoExtCy327_EnableWakeUp function for the abstract PWR interface
//
//! This function enable the wakeups back
//! It works in polling mode (Ini ) and interrupt mode.
//
//! \rba_notreentrant
//! \rba_sync
//
//
//! \retval  rba_IoSigPwr_stFailed_e   --Comm error, rba_IoExtCy327_FinishWakeUp routine failed
//! \        rba_IoSigPwr_stComplete_e --rba_IoExtCy327_FinishWakeUp routine instruction s are added in SPI queue



rba_IoSigPwr_ReturnType_ten rba_IoExtCy327_EnableWakeUp(void)
{
    rba_IoSigPwr_ReturnType_ten retVal = rba_IoSigPwr_stComplete_e;

    /*Abstract API is in use, Set the Flag rba_IoExtCy327_isAbstractPwrApiInUse_b to TRUE.
     * Corresponding Bit access APIs(i.e wirte to FIN_WAK, NL etc) should not be used.
     * if both abstract API and bit access APIs are used then DET will appear with Ids 254, 135, 12, 96
     */
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
    rba_IoExtCy327_isAbstractPwrApiInUse_b = TRUE;
#endif

    rba_IoExtCy327_PowerSet ( RBA_IOEXTCY327_WP_IDX_WR_STATUS , RBA_IOEXTCY327_STAT_FINWAK_MSK,
                                                                                         RBA_IOEXTCY327_PRV_FINWAK );

    /**if API is running in ini phase, check if CommErr**/
    if( (rba_IoExtCy327_stSpiInterruptMode_b == FALSE) &&
            (rba_IoExtCy327_ComErr_ini != RBA_IOEXTCY327_PRV_NO_COM_ERR) )
    {
        /**comm error in ini phase**/
        retVal =  rba_IoSigPwr_stFailed_e;
    }

    /* as here we are only scheduling pwrset seq for next Tx Proc (if OS is running - drv phase) */
    /* in case SeQ is rejected, DET error will appear in Tx_Proc                                 */
    /* (see the code where pwrset is added in SPI queue in Cy327_Tx_Proc)                        */
    return retVal;
}

rba_IoSigPwr_ReturnType_ten rba_IoExtCy327_CloseMrly(void)
{
    rba_IoSigPwr_ReturnType_ten retVal = rba_IoSigPwr_stComplete_e;

    /*Abstract API is in use, Set the Flag rba_IoExtCy327_isAbstractPwrApiInUse_b to TRUE.
     * Corresponding Bit access APIs(i.e wirte to FIN_WAK, NL etc) should not be used.
     * if both abstract API and bit access APIs are used then DET will appear with Ids 254, 135, 12, 96
     */
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
    rba_IoExtCy327_isAbstractPwrApiInUse_b = TRUE;
#endif

    rba_IoExtCy327_PowerSet ( RBA_IOEXTCY327_WP_IDX_WR_STATUS ,RBA_IOEXTCY327_STAT_NL_MSK,
                                                                                     RBA_IOEXTCY327_PRV_CLOSE_MRLY );

    /**if API is running in ini phase, check if CommErr**/
    if( (rba_IoExtCy327_stSpiInterruptMode_b  == FALSE) &&
            (rba_IoExtCy327_ComErr_ini != RBA_IOEXTCY327_PRV_NO_COM_ERR) )
    {
        /**comm error in ini phase**/
        retVal =  rba_IoSigPwr_stFailed_e;
    }

    /* as here we are only scheduling pwrset seq for next Tx Proc (if OS is running - drv phase) */
    /* in case SeQ is rejected, DET error will appear in Tx_Proc                                 */
    /* (see the code where pwrset is added in SPI queue in Cy327_Tx_Proc)                        */
    return retVal;
}

/**
 ***************************************************************************************************
 * rba_IoExtCy327_ReadPwrFailStatus   Read whether the powerfailure had occured or not in the system
 * \param           *hasfailed     - will let us know whether the power reset has happened or not
 * \
 * \return          Std_ReturnType - E_OK or E_NOT_OK
 ***************************************************************************************************
 */


rba_IoSigPwr_ReturnType_ten rba_IoExtCy327_ReadPwrFailStatus(boolean  *hasFailed_pb)
{
    uint8 stSignal_pu8 =0;
    const rba_IoExtCy327_DeviceConfig_tst* const Device_cacst   = rba_IoExtCy327_Prv_PbConfig_pcst->Device_cpcst;
    boolean isPwrFlrBitRst_b     = Device_cacst->isPwrFlrBitRst_b;
    rba_IoSigPwr_ReturnType_ten retVal = rba_IoSigPwr_stComplete_e;

    /*Check whether the pwrfail bit reset feature has been enabled or not*/
    if(isPwrFlrBitRst_b == FALSE)
    {
        /** Always read from the hw bit **/
        stSignal_pu8  = rba_IoExtCy327_PowerGet( RBA_IOEXTCY327_RP_IDX_RD_STC_CON ,
                                                                              RBA_IOEXTCY327_STCCON_RPFUSUP_MSK );
    }
    else
    {
        /** Clearing of R_PF_U_SUP bit by making C_R_PF_U_SUP bit high is done in rba_IoExtCy327_ini.c -file      **
         ** If congfig tag is set to True then powerfail info will be read from hw,                               **
         ** stored in global sw buffer(rba_IoExtCy327_xPowerFailed_u16) and then earased from hw in ini phase     **
         ** everytime API called, sw latched value will be provided.                                              **/
        stSignal_pu8 = rba_IoExtCy327_xPowerFailed_u8;
    }

    if(stSignal_pu8 != RBA_IOEXTCY327_PRV_COM_ERR)
    {
      if(stSignal_pu8 != RBA_IOEXTCY327_VAL_ZERO_8)
      {
        *hasFailed_pb = TRUE;
      }
      else
      {
        *hasFailed_pb = FALSE;
      }
    }
    else
    {
      retVal = rba_IoSigPwr_stFailed_e;
    }

    return retVal;
}

Std_ReturnType rba_IoExtCy327_PwrSetCanWakCond( rba_IoSigPwr_CanWakeCond_ten stSignal_en )
{
    uint16    xWrWakCan_u16 = 0;
    uint16    xBitMask_u16 = 0;
    Std_ReturnType         retVal = E_OK;
    const rba_IoExtCy327_DeviceConfig_tst* const Device_cacst   = rba_IoExtCy327_Prv_PbConfig_pcst->Device_cpcst;
    boolean isCanWakeUpSetAllowed_b     = Device_cacst->isCanWakeUpSetAllowed_b;


    if ( NULL_PTR == rba_IoExtCy327_Prv_PbConfig_pcst )
    {

#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
        (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                         RBA_IOEXTCY327_INSTANCE_ID,
                         RBA_IOEXTCY327_SERVICE_ID_PWR_SET_CAN_WAK_COND,
                         RBA_IOEXTCY327_E_SEQ_NO_INIT );
#endif
        retVal = E_NOT_OK;
    }

   /* If the tag rba_IoExtCy327_AllowCanWakupSetting is TRUE only then the CAN WAKEUP mode can be set */
    if( isCanWakeUpSetAllowed_b == FALSE)
    {
        /*Can wakup setting is not allowed via APIs  */
        retVal = E_NOT_OK;
    }

    if ( E_OK == retVal )
    {
        if ( stSignal_en == rba_IoSigPwr_stDisable_e )
        {
            xWrWakCan_u16 = RBA_IOEXTCY327_MSK_CAN_WAKEUP_DIS;
        }
        else if ( stSignal_en == rba_IoSigPwr_stConditionA_e )
        {
            xWrWakCan_u16 = RBA_IOEXTCY327_MSK_CAN_WAKEUP_A;
        }
        else if ( stSignal_en == rba_IoSigPwr_stConditionB_e )
        {
            xWrWakCan_u16 = RBA_IOEXTCY327_MSK_CAN_WAKEUP_B;
        }
        else if ( stSignal_en == rba_IoSigPwr_stConditionC_e )
        {
            xWrWakCan_u16 = RBA_IOEXTCY327_MSK_CAN_WAKEUP_C;
        }
        else
        {
            // The enumerator is in a state which is not supported by this API.
            retVal = E_NOT_OK;
        }
    }
    if ( E_OK == retVal )
    {
        //calculate mask
        xBitMask_u16 = (RBA_IOEXTCY327_WAKCAN_SCANWAKCOND_MSK | RBA_IOEXTCY327_WAKCAN_CCANWAKCOND_MSK |
                         RBA_IOEXTCY327_WAKCAN_SCANWAKEN_MSK | RBA_IOEXTCY327_WAKCAN_CCANWAKEN_MSK);

        // Modify WAK_CAN_REG
        rba_IoExtCy327_PowerSet( RBA_IOEXTCY327_WP_IDX_WR_WAK_CAN, xBitMask_u16, xWrWakCan_u16 );
        retVal = E_OK;
    }
    return ( retVal );
}

// Abstract API End section-------------------------------------------------------------------------------------------


//--------------------------------------------------------------------------------------------------------------------
//! \brief Switches the internal operation mode to polling mode (needed in transition to Shutdown)
//
//! \note Calling this function will NOT lock the abstract power supply API.
//
//! \rba_service_id NONE
//! \rba_notreentrant
//! \rba_sync
//--------------------------------------------------------------------------------------------------------------------

void rba_IoExtCy327_SwitchToPollMode ( void )
{
    // Disallow the switch back to interrupt mode in case the OS calls the cyclic process again after this function
    rba_IoExtCy327_switchToIntrptMode_b = FALSE;
    // Set the internal variable to polling mode
    rba_IoExtCy327_stSpiInterruptMode_b = FALSE;
}

/**
 ***************************************************************************************************
 * rba_IoExtCy327_PowerSet   set values in the register of the CY327 via the buffered SPI sequence
 *                  rba_IoExtCy327_PowerSetSeq_cs
 *
 * \param           SeqIdx_u16    - index in the sequnece
 * \param           bitMask_u16   - bit mask of the interrested bits
 * \param           bitValue_u16  - new value for the interrested bits
 * \return          void
 ***************************************************************************************************
 */
void rba_IoExtCy327_PowerSet (uint16 SeqIdx_u16, uint16 bitMask_u16, uint16 bitValue_u16)
{
    uint16 xValue_u16;
    Spi_SequenceType SeqId_u8;

    const rba_IoExtCy327_PbDevice_ct* const DevPb_cpcst = rba_IoExtCy327_Prv_PbConfig_pcst->DevicePb_cpcst;
    Spi_DataType *  xTxData_puo    = DevPb_cpcst->PWRSet_s.Ch_cps->Tx_puo;
    Spi_DataType *  xRxData_puo    = DevPb_cpcst->PWRSet_s.Ch_cps->Rx_puo;

    SchM_Enter_rba_IoExtCy327_GlobalVariables();
    xValue_u16    = (uint16) rba_IoExtCy327_xPowerSetBuffer_auo[SeqIdx_u16];

    bitValue_u16 &= bitMask_u16;             /* mask bits in input value to avoid side effects            */
    xValue_u16   &= (uint16)~bitMask_u16;    /* clear the bits inside the original value          */
    xValue_u16   |= bitValue_u16;            /* set the new value                                 */

    rba_IoExtCy327_xPowerSetBuffer_auo[SeqIdx_u16] = xValue_u16;
    SchM_Exit_rba_IoExtCy327_GlobalVariables();

// Trigger a SPI Tx if in Ini state as 10ms Proc is not available in Ini
    if(rba_IoExtCy327_stSpiInterruptMode_b == FALSE)
    {

        xTxData_puo[SeqIdx_u16] = xValue_u16;

        SeqId_u8 = DevPb_cpcst->PWRSet_s.Id_cu8;

        if (Spi_RbTransmit(SeqId_u8) == E_OK)
        {
            while (Spi_GetSequenceResult(SeqId_u8) == SPI_SEQ_PENDING)
            {

            }
            /** check for SPI transmission success, if failed  rba_IoExtCy327_ComErr_ini.0 will be set **/
            xRxData_puo    = DevPb_cpcst->PWRSet_s.Ch_cps->Rx_puo;
            if( (xRxData_puo[SeqIdx_u16] & RBA_IOEXTCY327_CHECK_BYTE_MASK) != RBA_IOEXTCY327_CHECK_BYTE_VALUE )
            {
                rba_IoExtCy327_ComErr_ini |= RBA_IOEXTCY327_PRV_E_COM_SPI;
            }
            else
            {
                rba_IoExtCy327_ComErr_ini &= (uint8)~RBA_IOEXTCY327_PRV_E_COM_SPI;
            }
            /** sequence added in SPI queue successfully, rba_IoExtCy327_ComErr_ini.1 will be reset **/
            rba_IoExtCy327_ComErr_ini  &= (uint8)~RBA_IOEXTCY327_PRV_E_SEQ_SPI;
        }
        else
        {
            rba_IoExtCy327_ComErr_ini |= RBA_IOEXTCY327_PRV_E_SEQ_SPI;
        }
    }

    else
    {
        /* the scheduling is running and so the sequence will be send by the cy327_proc. */
        rba_IoExtCy327_VarChipInfo_s.ActSeq_u8 |= RBA_IOEXTCY327_REQ_POWERSET;   /* activate sending of the seq.  */
    }
}

/**
 ***************************************************************************************************
 * rba_IoExtCy327_PowerSetInitReg   set values in the register of the CY327 via the buffered SPI sequence
 *                  rba_IoExtCy327_PWRSetInitRegSeq_cs
 *
 * \param           SeqIdx_u16    - index in the sequnece
 * \param           bitMask_u16   - bit mask of the interrested bits
 * \param           bitValue_u16  - new value for the interrested bits
 * \return          void
 ***************************************************************************************************
 */
void rba_IoExtCy327_PowerSetInitReg (uint16 SeqIdx_u16, uint16 bitMask_u16, uint16 bitValue_u16)
{
    uint16 xValue_u16;
    Spi_SequenceType SeqId_auo;

    const rba_IoExtCy327_PbDevice_ct* const DevPb_cpcst = rba_IoExtCy327_Prv_PbConfig_pcst->DevicePb_cpcst;
    Spi_DataType *  xTxDataInitReg_puo    = DevPb_cpcst->PWRSetInitReg_s.Ch_cps->Tx_puo;
    Spi_DataType *  xRxDataInitReg_puo    = DevPb_cpcst->PWRSetInitReg_s.Ch_cps->Rx_puo;

    SchM_Enter_rba_IoExtCy327_GlobalVariables();
    xValue_u16    = (uint16) rba_IoExtCy327_xPowerSetInitRegBuffer_auo[SeqIdx_u16];

    bitValue_u16 &= bitMask_u16;             /* mask bits in input value to avoid side effects            */
    xValue_u16   &= (uint16)~bitMask_u16;    /* clear the bits inside the original value          */
    xValue_u16   |= bitValue_u16;            /* set the new value                                 */

    rba_IoExtCy327_xPowerSetInitRegBuffer_auo[SeqIdx_u16] = xValue_u16;
    SchM_Exit_rba_IoExtCy327_GlobalVariables();

// Trigger a SPI Tx if in Ini state as 10ms Proc is not available in Ini
    if(rba_IoExtCy327_stSpiInterruptMode_b == FALSE)
    {

        xTxDataInitReg_puo[SeqIdx_u16] = xValue_u16;

        SeqId_auo = DevPb_cpcst->PWRSetInitReg_s.Id_cu8;

        if (Spi_RbTransmit(SeqId_auo) == E_OK)
        {
            while (Spi_GetSequenceResult(SeqId_auo) == SPI_SEQ_PENDING)
            {

            }
            /** check for SPI transmission success, if failed  rba_IoExtCy327_ComErrInitReg_ini.0 will be set **/

            if( (xRxDataInitReg_puo[SeqIdx_u16] & RBA_IOEXTCY327_CHECK_BYTE_MASK) != RBA_IOEXTCY327_CHECK_BYTE_VALUE )
            {
                rba_IoExtCy327_ComErrInitReg_ini |= RBA_IOEXTCY327_PRV_E_COM_SPI;
            }
            else
            {
                rba_IoExtCy327_ComErrInitReg_ini &= (uint8) ~RBA_IOEXTCY327_PRV_E_COM_SPI;
            }
            /** sequence added in SPI queue successfully, rba_IoExtCy327_ComErrInitReg_ini.1 will be reset **/
            rba_IoExtCy327_ComErrInitReg_ini  &= (uint8)~RBA_IOEXTCY327_PRV_E_SEQ_SPI;
        }
        else
        {
            rba_IoExtCy327_ComErrInitReg_ini |= RBA_IOEXTCY327_PRV_E_SEQ_SPI;
        }
    }

    else
    {
        /* the scheduling is running and so the sequence will be send by the cy327_proc. */
        rba_IoExtCy327_VarChipInfo_s.ActSeq2_u8 |= RBA_IOEXTCY327_REQ_POWERSETINITREG;
    }
}
/**
 ***************************************************************************************************
 * rba_IoExtCy327_STCRegSet   set values in the register of the CY327 via the buffered SPI sequence
 *                  rba_IoExtCy327_STCRegSetSeq_cs
 *
 * \param           SeqIdx_u16    - index in the sequnece
 * \param           bitMask_u16   - bit mask of the interrested bits
 * \param           bitValue_u16  - new value for the interrested bits
 * \return          void
 ***************************************************************************************************
 */
void rba_IoExtCy327_STCRegSet (uint16 SeqIdx_u16, uint16 bitMask_u16, uint16 bitValue_u16)
{
    uint16 xValue_u16;
    Spi_SequenceType SeqId_auo;

    const rba_IoExtCy327_PbDevice_ct* const DevPb_cpcst = rba_IoExtCy327_Prv_PbConfig_pcst->DevicePb_cpcst;
    Spi_DataType *  xTxDataInitReg_puo    = DevPb_cpcst->STCRegSet_s.Ch_cps->Tx_puo;
    Spi_DataType *  xRxDataInitReg_puo    = DevPb_cpcst->STCRegSet_s.Ch_cps->Rx_puo;

    SchM_Enter_rba_IoExtCy327_GlobalVariables();
    xValue_u16    = (uint16) rba_IoExtCy327_xStcRegSetBuffer_auo[SeqIdx_u16];

    bitValue_u16 &= bitMask_u16;             /* mask bits in input value to avoid side effects            */
    xValue_u16   &= (uint16)~bitMask_u16;    /* clear the bits inside the original value          */
    xValue_u16   |= bitValue_u16;            /* set the new value                                 */

    rba_IoExtCy327_xStcRegSetBuffer_auo[SeqIdx_u16] = xValue_u16;
    SchM_Exit_rba_IoExtCy327_GlobalVariables();

// Trigger a SPI Tx if in Ini state as 10ms Proc is not available in Ini
    if(rba_IoExtCy327_stSpiInterruptMode_b == FALSE)
    {

        xTxDataInitReg_puo[SeqIdx_u16] = xValue_u16;

        SeqId_auo = DevPb_cpcst->STCRegSet_s.Id_cu8;

        if (Spi_RbTransmit(SeqId_auo) == E_OK)
        {
            while (Spi_GetSequenceResult(SeqId_auo) == SPI_SEQ_PENDING)
            {

            }
            /** check for SPI transmission success, if failed  rba_IoExtCy327_ComErrInitReg_ini.0 will be set **/

            if( (xRxDataInitReg_puo[SeqIdx_u16] & RBA_IOEXTCY327_CHECK_BYTE_MASK) != RBA_IOEXTCY327_CHECK_BYTE_VALUE )
            {
                rba_IoExtCy327_ComErrInitReg_ini |= RBA_IOEXTCY327_PRV_E_COM_SPI;
            }
            else
            {
                rba_IoExtCy327_ComErrInitReg_ini &= (uint8) ~RBA_IOEXTCY327_PRV_E_COM_SPI;
            }
            /** sequence added in SPI queue successfully, rba_IoExtCy327_ComErrInitReg_ini.1 will be reset **/
            rba_IoExtCy327_ComErrInitReg_ini  &= (uint8)~RBA_IOEXTCY327_PRV_E_SEQ_SPI;
        }
        else
        {
            rba_IoExtCy327_ComErrInitReg_ini |= RBA_IOEXTCY327_PRV_E_SEQ_SPI;
        }
    }

    else
    {
        /* the scheduling is running and so the sequence will be send by the cy327_proc. */
        rba_IoExtCy327_VarChipInfo_s.ActSeq2_u8 |= RBA_IOEXTCY327_REQ_STCREGSET;
    }
}

/**
 ***************************************************************************************************
 * Update the local PowerGet buffer with the received SPI data
 *
 * \param           void
 * \return          void
 * \seealso
 ***************************************************************************************************
 */
void rba_IoExtCy327_UpdatePowerGetBuffer(void)
{
    uint8 cntrTemp_u8;
    const rba_IoExtCy327_Device_ct  * Dev_cps   = rba_IoExtCy327_Prv_PbConfig_pcst->Device_cast;
    Spi_DataType * xRxData_puo    = Dev_cps->PWRGet_s.Ch_cps->Rx_puo;
    /* ************************************************************************************** */
    /* Copy the SPI receive buffer into the PowerGet snapshot buffer                          */
    for (cntrTemp_u8 = 0 ; cntrTemp_u8 <  RBA_IOEXTCY327_PWRGET_LEN ; cntrTemp_u8++ )
    {
        rba_IoExtCy327_xPowerGetBuffer_auo[cntrTemp_u8] = xRxData_puo[cntrTemp_u8];
    }
    /* ************************************************************************************** */
}

/**
 ***************************************************************************************************
 * rba_IoExtCy327_PowerGet   read values from the register of the CY327 via the PowerGet buffer
 *                  (which is a snapshot of the SPI sequence rba_IoExtCy327_PowerGetSeq_cs)
 *
 * \param           SeqIdx_u16    - index in the sequence
 * \param           bitMask_u16   - bit mask of the interrested bits
 * \return          uint8         - desired bits, 0xFF in case of SPI transmission error
 ***************************************************************************************************
 */
uint8 rba_IoExtCy327_PowerGet(uint16 SeqIdx_u16, uint16 bitMask_u16)
{
    uint16  xValue_u16;
    uint8   xReturn_u8;
    Spi_SequenceType SeqId_u8;
    const rba_IoExtCy327_Device_ct  * Dev_cps   = rba_IoExtCy327_Prv_PbConfig_pcst->Device_cast;
    /*--------------------------------------------------------------------------------------------*/
    if(rba_IoExtCy327_stSpiInterruptMode_b == TRUE)
    {
        /**OS is running, PowerGetBuffer is already updated in 10ms proc**/

        xValue_u16 =(uint16) rba_IoExtCy327_xPowerGetBuffer_auo[SeqIdx_u16];             /* get rx value          */

    }
    else
    {
        /**Trigger a SPI Tx if Os is not running and update PowerGetBuffer based on the data received over SPI**/
        SeqId_u8 = Dev_cps->PWRGet_s.Id_cu8;

        if (Spi_RbTransmit(SeqId_u8) == E_OK)
        {
            while (Spi_GetSequenceResult(SeqId_u8) == SPI_SEQ_PENDING)
            {

            }
        }
        /**core locking to protect global array update in case of parallel processing in non Os area**/
        SchM_Enter_rba_IoExtCy327_GlobalVariables();
        rba_IoExtCy327_UpdatePowerGetBuffer();
        xValue_u16 =(uint16) rba_IoExtCy327_xPowerGetBuffer_auo[SeqIdx_u16];               /* get rx value          */
        SchM_Exit_rba_IoExtCy327_GlobalVariables();
    }

    if ((xValue_u16 & RBA_IOEXTCY327_CHECK_BYTE_MASK) != RBA_IOEXTCY327_CHECK_BYTE_VALUE)
    {
        /* The controlbyte of the read command was wrong --> insert a COM-Error into the IC-State */
        xReturn_u8 = 0xFF;
    }
    else
    {
        xReturn_u8    = (uint8)(xValue_u16 & bitMask_u16) ;

        while ((bitMask_u16 & RBA_IOEXTCY327_MASK_BIT) == 0u)   /* shift interested bits to position 0               */
        {
            xReturn_u8  >>= RBA_IOEXTCY327_SHIFT_RIGHT_BY_1;
            bitMask_u16 >>= RBA_IOEXTCY327_SHIFT_RIGHT_BY_1;
        }
    }
    return (xReturn_u8);
}

/**
 ***************************************************************************************************
 * rba_IoExtCy327_PowerGetReg   read values from the register of the CY327 via the PowerGet buffer
 *                  (which is a snapshot of the SPI sequence rba_IoExtCy327_PowerGetSeq_cs)
 *
 * \param           SeqIdx_u16    - index in the sequence
 * \return          uint16        - Lower 8bits is the desired register content,
 *                                  0xFFFF in case of SPI transmission error
 ***************************************************************************************************
 */
Std_ReturnType rba_IoExtCy327_PowerGetReg(uint16 SeqIdx_u16, uint8* xSpiData_u8)
{
    uint16  xValue_u16;
    Spi_SequenceType SeqId_u8;
    const rba_IoExtCy327_Device_ct* Dev_cps   = rba_IoExtCy327_Prv_PbConfig_pcst->Device_cast;
    /*--------------------------------------------------------------------------------------------*/
    // Trigger a SPI Tx if in Ini state as 10ms Proc is not available in Ini
    if(rba_IoExtCy327_stSpiInterruptMode_b == FALSE)
    {
        SeqId_u8 = Dev_cps->PWRGet_s.Id_cu8;

        if (Spi_RbTransmit(SeqId_u8) == E_OK)
        {
            while (Spi_GetSequenceResult(SeqId_u8) == SPI_SEQ_PENDING)
            {

            }
        }
        rba_IoExtCy327_UpdatePowerGetBuffer();
    }

    xValue_u16 = (uint16)rba_IoExtCy327_xPowerGetBuffer_auo[SeqIdx_u16];        /* get rx value                   */


    if ((xValue_u16 & RBA_IOEXTCY327_CHECK_BYTE_MASK) != RBA_IOEXTCY327_CHECK_BYTE_VALUE)
    {
        /* The controlbyte of the read command was wrong --> insert a COM-Error into the IC-State */
        return E_NOT_OK;
    }
    else
    {
        *xSpiData_u8 = (uint8)xValue_u16;
        return E_OK;

    }

}


/**
 ***************************************************************************************************
 * Update the local NVRam buffer with the received SPI data
 *
 * \param           void
 * \return          void
 * \seealso
 ***************************************************************************************************
 */
void rba_IoExtCy327_UpdateNvramBuffer(void)
{

    uint8 adr_u8;
    uint8 data_u8;
    const rba_IoExtCy327_Device_ct  * Dev_cps   = rba_IoExtCy327_Prv_PbConfig_pcst->Device_cast;
    Spi_DataType *  xRxData_puo    = Dev_cps->PWRGet_s.Ch_cps->Rx_puo;
    adr_u8   = (uint8)(xRxData_puo[RBA_IOEXTCY327_RP_IDX_RD_CUI_ADR] & RBA_IOEXTCY327_MASK_BYTE) ;
    data_u8  = (uint8)(xRxData_puo[RBA_IOEXTCY327_RP_IDX_RD_CUI] & RBA_IOEXTCY327_MASK_BYTE);

    if(adr_u8 < RBA_IOEXTCY327_NVRAM_SIZE)
    {
        rba_IoExtCy327_xNvramBuffer_u8[adr_u8] = data_u8;
    }

}


/**
 ***************************************************************************************************
 * Copy the local PowerSet Tx buffer to SPI Tx buffer
 *
 * \param           void
 * \return          void
 * \seealso
 ***************************************************************************************************
 */
void rba_IoExtCy327_CopyBackPowerSetBuffer(void)
{
    uint8 cntrTemp_u8;
    const rba_IoExtCy327_PbDevice_ct* const DevPb_cpcst = rba_IoExtCy327_Prv_PbConfig_pcst->DevicePb_cpcst;
    Spi_DataType *  xTxData_puo    = DevPb_cpcst->PWRSet_s.Ch_cps->Tx_puo;
    /* ************************************************************************************** */
    /* Copy the local PowerSet Tx buffer to SPI Tx buffer                                     */
    for (cntrTemp_u8 = 0 ; cntrTemp_u8 < ((uint8) rba_IoExtCy327_PwrLen_u16) ; cntrTemp_u8++ )
    {

        xTxData_puo[cntrTemp_u8] = rba_IoExtCy327_xPowerSetBuffer_auo[cntrTemp_u8];
    }
    /* ************************************************************************************** */
}


/**
 ***************************************************************************************************
 * Copy the local PowerSetInitReg Tx buffer to SPI Tx buffer
 *
 * \param           void
 * \return          void
 * \seealso
 ***************************************************************************************************
 */
void rba_IoExtCy327_CopyBackPowerSetInitRegBuffer(void)
{
    uint8 cntrTemp_u8;
    const rba_IoExtCy327_PbDevice_ct* const DevPb_cpcst = rba_IoExtCy327_Prv_PbConfig_pcst->DevicePb_cpcst;
    Spi_DataType *  xTxDataInitReg_puo    = DevPb_cpcst->PWRSetInitReg_s.Ch_cps->Tx_puo;
    /* ************************************************************************************** */
    /* Copy the local PowerSet Tx buffer to SPI Tx buffer                                     */
    for (cntrTemp_u8 = 0 ; cntrTemp_u8 < ((uint8) rba_IoExtCy327_PwrSetInitRegLen_u16) ; cntrTemp_u8++ )
    {

        xTxDataInitReg_puo[cntrTemp_u8] = rba_IoExtCy327_xPowerSetInitRegBuffer_auo[cntrTemp_u8];
    }
    /* ************************************************************************************** */
}

/**
 ***************************************************************************************************
 * Copy the local PowerSetInitReg Tx buffer to SPI Tx buffer
 *
 * \param           void
 * \return          void
 * \seealso
 ***************************************************************************************************
 */
void rba_IoExtCy327_CopyBackSTCRegSetBuffer(void)
{
    uint8 cntrTemp_u8;
    const rba_IoExtCy327_PbDevice_ct* const DevPb_cpcst = rba_IoExtCy327_Prv_PbConfig_pcst->DevicePb_cpcst;
    Spi_DataType *  xTxDataInitReg_puo    = DevPb_cpcst->STCRegSet_s.Ch_cps->Tx_puo;
    /* ************************************************************************************** */
    /* Copy the local PowerSet Tx buffer to SPI Tx buffer                                     */
    for (cntrTemp_u8 = 0 ; cntrTemp_u8 < ((uint8) rba_IoExtCy327_STCRegSetLen_u16 ); cntrTemp_u8++ )
    {

        xTxDataInitReg_puo[cntrTemp_u8] = rba_IoExtCy327_xStcRegSetBuffer_auo[cntrTemp_u8];
    }
    /* ************************************************************************************** */
}


/**
 ***************************************************************************************************
 * Copy the local NVRam write buffer to SPI Tx buffer
 *
 * \param           void
 * \return          void
 * \seealso
 ***************************************************************************************************
 */
void rba_IoExtCy327_CopyBackNvramWriteBuffer(void)
{
    uint16 cntrTemp_u16;
    const rba_IoExtCy327_Device_ct  * Dev_cps   = rba_IoExtCy327_Prv_PbConfig_pcst->Device_cast;
    Spi_DataType * xTxData_puo    = Dev_cps->NVRwr_s.Ch_cps->Tx_puo;
    /* ************************************************************************************** */
    /* Copy the local Stopcounter Tx buffer to SPI Tx buffer                                  */
    for (cntrTemp_u16 = 0 ; cntrTemp_u16 <  RBA_IOEXTCY327_NVRWR_LEN ; cntrTemp_u16++ )
    {
        xTxData_puo[cntrTemp_u16] = rba_IoExtCy327_xNvramWriteBuffer_auo[cntrTemp_u16];
    }
    /* ************************************************************************************** */
}



#define  RBA_IOEXTCY327_STOP_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H
#endif /** End of -- #if (RBA_IOEXTCY327_CFG_MODULE_ACTIVE == STD_ON)**/

//! @}
