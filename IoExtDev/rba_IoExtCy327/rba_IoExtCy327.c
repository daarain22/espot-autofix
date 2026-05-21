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
// Includes
//--------------------------------------------------------------------------------------------------------------------

#include "rba_IoExtCy327.h"


#if (RBA_IOEXTCY327_CFG_MODULE_ACTIVE == STD_ON)
#include "rba_IoExtCy327_Prv.h"
#include "rba_IoExtCy327_Cfg_SchM.h"


#define  RBA_IOEXTCY327_START_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H

rba_IoExtCy327_ChipError_tst rba_IoExtCy327_Prv_MainRelayDiag_st;

#if (RBA_IOEXTCY327_CFG_CAN_WAKEUP_LOCK_ENABLE_API == STD_ON)
rba_IoSigDio_stSignal_ten rba_IoExtCy327_CanRx_en;
#endif /* RBA_IOEXTCY327_CFG_CAN_WAKEUP_LOCK_ENABLE_API == STD_ON */

#define  RBA_IOEXTCY327_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H

#if (RBA_IOEXTCY327_CFG_CAN_WAKEUP_LOCK_ENABLE_API == STD_ON)

#define  RBA_IOEXTCY327_START_SEC_POWER_ON_CLEARED_8
#include RBA_IOEXTCY327_MEMMAP_H

/* variable in PROT-RAM-area which stores the number of times the Can wake up lock has occured  */
uint8 rba_IoExtCy327_CanWakeUpLock_Ctr_u8;

#define  RBA_IOEXTCY327_STOP_SEC_POWER_ON_CLEARED_8
#include RBA_IOEXTCY327_MEMMAP_H

#define  RBA_IOEXTCY327_START_SEC_VAR_CLEARED_8BIT
#include RBA_IOEXTCY327_MEMMAP_H

static uint8     rba_IoExtCy327_debounce_ctr_u8 = 0;

#define  RBA_IOEXTCY327_STOP_SEC_VAR_CLEARED_8BIT
#include RBA_IOEXTCY327_MEMMAP_H

#define  RBA_IOEXTCY327_START_SEC_VAR_CLEARED_BOOLEAN
#include RBA_IOEXTCY327_MEMMAP_H

static boolean rba_IoExtCy327_CanWakeup_Lock_Flag = FALSE;

#define  RBA_IOEXTCY327_STOP_SEC_VAR_CLEARED_BOOLEAN
#include RBA_IOEXTCY327_MEMMAP_H

#endif /* RBA_IOEXTCY327_CFG_CAN_WAKEUP_LOCK_ENABLE_API == STD_ON */

/**
 ***************************************************************************************************
 * Process to handle the communication with the CY327.
 *
 * This process is responsible for the following actions:
 * 1. RegAccess (Read/Write)
 * 3. Diagnose
 * 4. Register observation
 *
 * \param           void
 * \return          void
 * \seealso         concept for the CY327
 ***************************************************************************************************
 */
void rba_IoExtCy327_RxProc(void)
{

    boolean isComError_b = FALSE;
    const rba_IoExtCy327_Device_ct*           dev_cps   = rba_IoExtCy327_Prv_PbConfig_pcst->Device_cast;
    const rba_IoExtCy327_PbDevice_ct* const DevPb_cpcst = rba_IoExtCy327_Prv_PbConfig_pcst->DevicePb_cpcst;
    Spi_SequenceType                          seqId_uo  = dev_cps->PWRGet_s.Id_cu8;
    Spi_DataType *                            xData_puo = dev_cps->PWRGet_s.Ch_cps->Rx_puo;
    uint16  xValue_u16;
    uint8                                     itr_u8;
    Spi_SequenceType SeqId_auo;
#if (RBA_IOEXTCY327_CFG_CAN_WAKEUP_LOCK_ENABLE_API == STD_ON)
    Std_ReturnType        xValue_uo;
#endif /* RBA_IOEXTCY327_CFG_CAN_WAKEUP_LOCK_ENABLE_API == STD_ON */


#if (RBA_IOEXTCY327_CFG_MRLY_DIAG_MODULE_ACTIVE == STD_ON )
     /*Collect the information for SCB Mrly into the Global buffer*/
     uint32 *xMainRelay_pu32 =  &rba_IoExtCy327_VarChipInfo_s.diagMainRelay_u32;
     uint32 xdiagMainRly_u32 =0;
     uint8  xMrReg_u8           = (uint8)xData_puo[RBA_IOEXTCY327_RP_IDX_RD_MR];
     uint8  xStatus_u8          = (uint8)xData_puo[RBA_IOEXTCY327_RP_IDX_RD_STATUS];
#endif
    if(rba_IoExtCy327_stSpiInterruptMode_b == FALSE)
    {
        // We need to know for the NVM write in StcSetMode if we have already started with the OS.
        rba_IoExtCy327_osHasStarted_b = TRUE;
    }

    // Use the switch parameter to decide whether we can switch to interrupt mode.
    // Note: This check is necessary because there is a certain probability that our cyclic process will be called
    //       by the OS during the transition to shutdown. But during that transition our device driver must switch
    //       to interrupt mode at a defined moment. After switching to polling mode it must not switch back.
    //       The only way for switching back to interrupt mode is a reset plus call of our Ini function.
    rba_IoExtCy327_stSpiInterruptMode_b = rba_IoExtCy327_switchToIntrptMode_b;

    /* Put the received SPI data for into the local buffers                                       */
    SchM_Enter_rba_IoExtCy327_GlobalVariables();
    rba_IoExtCy327_UpdatePowerGetBuffer();
    SchM_Exit_rba_IoExtCy327_GlobalVariables();

    /*For sensor supply diagnosis*/
    (void)rba_IoExtCy327_Diag_Sequence();

    /* Put the local buffer data into the TX buffer                                       */
    SchM_Enter_rba_IoExtCy327_GlobalVariables();
    rba_IoExtCy327_CopyBackPowerSetInitRegBuffer();
    SchM_Exit_rba_IoExtCy327_GlobalVariables();

    /**********************************************************************************************/
    /* Check if it is necessary to send the Cy327_PWRSetInitReg_cs-sequence                              */
    /**********************************************************************************************/
    if ( ((rba_IoExtCy327_VarChipInfo_s.ActSeq2_u8 & RBA_IOEXTCY327_REQ_POWERSETINITREG)
                                      == RBA_IOEXTCY327_REQ_POWERSETINITREG) )
    {
        /*lock during diag*/
        SeqId_auo = DevPb_cpcst->PWRSetInitReg_s.Id_cu8;
        if (Spi_RbTransmit(SeqId_auo) == E_OK)
        {
            rba_IoExtCy327_VarChipInfo_s.ActSeq2_u8 &= (uint8) ~RBA_IOEXTCY327_REQ_POWERSETINITREG;
        }
        else
        {
            /*Comm err, SPI transmission wasn't successful*/
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
            (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                     RBA_IOEXTCY327_INSTANCE_ID,
                     RBA_IOEXTCY327_SERVICE_ID_PWRSETINITREG,
                     RBA_IOEXTCY327_E_SEQ_SPI );
#endif
        }
    }

    /* To send the diag seq 4ms after previous sequence received data is validated */
    if(rba_IoExtCy327_spiDiagSeqDelayFlag_b == FALSE)
    {
        /* Set Cy327_spiDiagSeqDelayFlag_u8 = 1, to send the diag sequence after 4ms */
        rba_IoExtCy327_spiDiagSeqDelayFlag_b = TRUE;
        /* Update spi diagseq delay counter */
        rba_IoExtCy327_ctSpiDiagSeq_u8 = RBA_IOEXTCY327_SPI_DIAGSEQ_DLY_CNTR;
    }



    /*reading to latch wakup event ( at wak pin 1,2,3)*/
    xValue_u16 = (uint16)rba_IoExtCy327_xPowerGetBuffer_auo[RBA_IOEXTCY327_RP_IDX_RD_REGOV];


    if ((xValue_u16 & RBA_IOEXTCY327_CHECK_BYTE_MASK) == RBA_IOEXTCY327_CHECK_BYTE_VALUE)
    {
        /* Data read successfully */
        SchM_Enter_rba_IoExtCy327_GlobalVariables();
        /**** latching will be done if wakup event occured ( at wak pin 1,2,3)******/
        if( ( (uint8)(xValue_u16 & RBA_IOEXTCY327_REGOV_RWAK1EVENT_MSK) == RBA_IOEXTCY327_REGOV_RWAK1EVENT_MSK) &&
                                                                (rba_IoExtCy327_wak1_u8 == RBA_IOEXTCY327_WAK_RESET) )
        {
            rba_IoExtCy327_wak1_u8 = RBA_IOEXTCY327_WAK_SET; /* emulation of start latch buffer */
        }
        if( ( (uint8)(xValue_u16 & RBA_IOEXTCY327_REGOV_RWAK2EVENT_MSK) == RBA_IOEXTCY327_REGOV_RWAK2EVENT_MSK) &&
                                                               (rba_IoExtCy327_wak2_u8 == RBA_IOEXTCY327_WAK_RESET) )
        {
            rba_IoExtCy327_wak2_u8 = RBA_IOEXTCY327_WAK_SET; /* emulation of start latch buffer */
        }
        if( ( (uint8)(xValue_u16 & RBA_IOEXTCY327_REGOV_RWAK3EVENT_MSK) == RBA_IOEXTCY327_REGOV_RWAK3EVENT_MSK) &&
                                                                  (rba_IoExtCy327_wak3_u8 == RBA_IOEXTCY327_WAK_RESET))
        {
            rba_IoExtCy327_wak3_u8 = RBA_IOEXTCY327_WAK_SET; /* emulation of start latch buffer */
        }

        SchM_Exit_rba_IoExtCy327_GlobalVariables();
    }
    else
    {

        /* The controlbyte of the read command was wrong, COM-Error  */
        /**** no update in latch label (rba_IoExtCy327_wak(i)_u8) ****/

    }
    /* if rba_IoExtCy327_AllowStcApi is set to ture  only then the STC interfaces are available  */
#if (RBA_IOEXTCY327_CFG_STC_API ==  STD_ON)
    SchM_Enter_rba_IoExtCy327_GlobalVariables();
    rba_IoExtCy327_UpdateStcGetBuffer();
    SchM_Exit_rba_IoExtCy327_GlobalVariables();
#endif

    SchM_Enter_rba_IoExtCy327_GlobalVariables();
    rba_IoExtCy327_UpdateNvramBuffer();
    SchM_Exit_rba_IoExtCy327_GlobalVariables();

    /*********************************************************************************************/

    xValue_u16 = (uint16)rba_IoExtCy327_xPowerGetBuffer_auo[RBA_IOEXTCY327_RP_IDX_RD_CAN_DIAG];


    if( ( (uint8)(xValue_u16 & RBA_IOEXTCY327_CANDIAG_CANTOUT_MSK) != RBA_IOEXTCY327_CANDIAG_CANTOUT_MSK) &&
                                                                           (rba_IoExtCy327_CanTout_b == FALSE) )
    {
        rba_IoExtCy327_CanTout_b = TRUE; /* emulation of start latch buffer */
    }

    /* Peripheral Monitoring */
    /**********************************************************************************************/

    /** check if last PWRGet_s transmission was successful**/
    if (Spi_GetSequenceResult(seqId_uo) == SPI_SEQ_OK)
    {
      /** check the recieved data for sequence PWRGet_s and incase of error set a COM Error flag **/
      for(itr_u8=0;itr_u8<RBA_IOEXTCY327_PWRGET_LEN;itr_u8++)
      {
         if ((xData_puo[itr_u8] & RBA_IOEXTCY327_CHECK_BYTE_MASK) != RBA_IOEXTCY327_CHECK_BYTE_VALUE )
        {
          isComError_b = TRUE;
        }
      }

    }
    else
    {
        /* Set flag to indicate com error */
        isComError_b = TRUE;
    }

    /*Decrement the Com Error only if it is greater than zero and No communication error */
    if(isComError_b == FALSE)
    {
        if(rba_IoExtCy327_ctComErr_au8[RBA_IOEXTCY327_CHIP_ONE] > RBA_IOEXTCY327_NO_COM_ERR)
        {
            rba_IoExtCy327_ctComErr_au8[RBA_IOEXTCY327_CHIP_ONE]--;
        }
    }
    else
    {
        /* Increment the Com Error only if it is less than or equal to the Com error limit */
        if(rba_IoExtCy327_ctComErr_au8[RBA_IOEXTCY327_CHIP_ONE] <= RBA_IOEXTCY327_COM_ERRCTR_LIMIT )
        {
          rba_IoExtCy327_ctComErr_au8[RBA_IOEXTCY327_CHIP_ONE]+= RBA_IOEXTCY327_COM_ERRCTR_INCRMNT ;
        }
    }

#if (RBA_IOEXTCY327_CFG_CAN_WAKEUP_LOCK_ENABLE_API == STD_ON)

	/*can wakeup lock detection and detection-debounce logic if occur due to hw issue -- START section */
	if(isComError_b == FALSE)
    {

		xValue_u16 = (uint16)rba_IoExtCy327_xPowerGetBuffer_auo[RBA_IOEXTCY327_RP_IDX_RD_WAK_CAN];
		xValue_uo = rba_IoMcuDio_Get( RBA_IOEXTCY327_CAN_RX_XMCUDIO, &rba_IoExtCy327_CanRx_en);

		if( ( (uint8)(xValue_u16 & RBA_IOEXTCY327_CANWAK_LOCK_MSK) == 0) && ( xValue_uo!= E_NOT_OK)  &&
		        ( rba_IoExtCy327_CanRx_en == rba_IoSigDio_stIdle_e) )
		{
		/* R_WAK_CAN, CAN_STBY & CAN port are low, may be a CAN lock, do debouncing*/
		    rba_IoExtCy327_debounce_ctr_u8++;
		    if( rba_IoExtCy327_debounce_ctr_u8 >= 2)
		  {
		  /* debouncing finished and CAN lock found, set flag to trigger SPI seq to flip CAN mode */
			 rba_IoExtCy327_CanWakeup_Lock_Flag = TRUE;
		  }
		}
	   	else
		{
			rba_IoExtCy327_debounce_ctr_u8 = 0;
			rba_IoExtCy327_CanWakeup_Lock_Flag = FALSE;
		}
	}
	else
	{ /* previous read has some problem, decesion on CAN wakeup lock can be done*/
		rba_IoExtCy327_debounce_ctr_u8 = 0;
		rba_IoExtCy327_CanWakeup_Lock_Flag = FALSE;
	}
	/*can wakeup lock detection and detection-debounce logic if occur due to hw issue -- STOP section */

#endif /* RBA_IOEXTCY327_CFG_CAN_WAKEUP_LOCK_ENABLE_API == STD_ON */


    /* check if communication error is completely healed */
    if(rba_IoExtCy327_ctComErr_au8[RBA_IOEXTCY327_CHIP_ONE] == RBA_IOEXTCY327_NO_COM_ERR)
    {

        /* Reset the flag indicating the COM error healing status */
         rba_IoExtCy327_stComErrHeal_ab[RBA_IOEXTCY327_CHIP_ONE] = FALSE;

    }
    /* Check that the error limit is exceeded or if com error is healing */
    else
    {
        if( (rba_IoExtCy327_ctComErr_au8[RBA_IOEXTCY327_CHIP_ONE] > RBA_IOEXTCY327_COM_ERRCTR_LIMIT )
               || ( (rba_IoExtCy327_ctComErr_au8[RBA_IOEXTCY327_CHIP_ONE] > RBA_IOEXTCY327_NO_COM_ERR)
                               && (rba_IoExtCy327_stComErrHeal_ab[RBA_IOEXTCY327_CHIP_ONE] != FALSE )) )
        {
            /* Set flag to indicate that, there is Peripheral Error */
            rba_IoExtCy327_KeepAliveDrvErr_ab[RBA_IOEXTCY327_CHIP_ONE] = TRUE;

            /* Set the flag indicating that the COM error is now ready for healing  */
            rba_IoExtCy327_stComErrHeal_ab[RBA_IOEXTCY327_CHIP_ONE] = TRUE;

        }
    }/* END of Peripheral Monitoring */


    /*------------------------------------------------------------------------------------*/
    /* evaluate the Main relay register and the Status register                           */
    /*------------------------------------------------------------------------------------*/
/**Deactivate the Portion of code if Main Relay is not onfigured**/
#if (RBA_IOEXTCY327_CFG_MRLY_DIAG_MODULE_ACTIVE == STD_ON )

        /**Check if any COM Error is there for PWRGet Sequence */
        if(isComError_b == FALSE)
        {
            /** Main Relay test request is not completed then go and check for errors */
            if( (*xMainRelay_pu32 & RBA_IOEXTCY327_DIAGMR_TSTFIN) == 0uL)
            {
                xdiagMainRly_u32 &= ~(RBA_IOEXTCY327_DIAGMR_SCB_VALID | RBA_IOEXTCY327_DIAGMR_SCB |
                                      RBA_IOEXTCY327_DIAGMR_SCG_VALID | RBA_IOEXTCY327_DIAGMR_SCG |
                                      RBA_IOEXTCY327_DIAGMR_OL_VALID  | RBA_IOEXTCY327_DIAGMR_OL   );

                /* check NL bit  to check if the main relay is open */
                if ((xStatus_u8 & RBA_IOEXTCY327_STAT_NL_MSK) == RBA_IOEXTCY327_STAT_NL_SET)
                {
                    xdiagMainRly_u32 |= (RBA_IOEXTCY327_DIAGMR_SCG_VALID | RBA_IOEXTCY327_DIAGMR_OL_VALID);

                    if ((xMrReg_u8 & RBA_IOEXTCY327_MR_OLSCG_MSK) == RBA_IOEXTCY327_MR_OLSCG_ERROR)
                    {
                        xdiagMainRly_u32 |= (RBA_IOEXTCY327_DIAGMR_SCG  | RBA_IOEXTCY327_DIAGMR_OL);
                    }
                }
                else /**Check if the SCB is present then update the local variable for MRly **/
                {
                    xdiagMainRly_u32 |= RBA_IOEXTCY327_DIAGMR_SCB_VALID;
                    if ((xMrReg_u8 & RBA_IOEXTCY327_MR_SCB_MSK) == RBA_IOEXTCY327_MR_SCB_ERROR)
                    {
                        xdiagMainRly_u32 |= RBA_IOEXTCY327_DIAGMR_SCB;
                    }
                }
            }
        }
        else
        {
            /**COM Error for the PWRGet check byte failure**/
            xdiagMainRly_u32 |= RBA_IOEXTCY327_DIAGMR_COM;
        }

    /**Update New flag for any change in data**/
    xdiagMainRly_u32 |= (RBA_IOEXTCY327_DIAGMR_NEW);
    /**Core lock for updation of global variable**/
    SchM_Enter_rba_IoExtCy327_GlobalVariables();
    *xMainRelay_pu32 |= xdiagMainRly_u32;
    SchM_Exit_rba_IoExtCy327_GlobalVariables();
#endif /**End of #if (RBA_IOEXTCY327_CFG_MRLY_DIAG_MODULE_ACTIVE == STD_ON )*/
    /* END of Peripheral Monitoring */
}

/**
 ***************************************************************************************************
 * Process to handle the communication with the CY327.
 *
 * This process is responsible for the following actions:
 * 1. RegAccess (Read/Write)
 * 3. Diagnose
 * 4. Register observation
 *
 * \param           void
 * \return          void
 * \seealso         concept for the CY327
 ***************************************************************************************************
 */
void rba_IoExtCy327_TxProc(void)
{

#if (RBA_IOEXTCY327_CFG_MRLY_DIAG_MODULE_ACTIVE == STD_ON )
     /*Collect the information for SCB Mrly into the Global buffer*/
     uint32*  xMainRelay_pu32 =  &rba_IoExtCy327_VarChipInfo_s.diagMainRelay_u32;
#endif
    Spi_SequenceType SeqId_u8;
#if (RBA_IOEXTCY327_CFG_MEM_API ==  STD_ON)
    uint8              xWrErrOcc_u8 = RBA_IOEXTCY327_MEMWR_STATUS_PASSED;
#endif
    const rba_IoExtCy327_PbDevice_ct* const DevPb_cpcst = rba_IoExtCy327_Prv_PbConfig_pcst->DevicePb_cpcst;
    const rba_IoExtCy327_Device_ct  * Dev_cps   = rba_IoExtCy327_Prv_PbConfig_pcst->Device_cast;

    // Use the switch parameter to decide whether we can switch to interrupt mode.
    // Note: This check is necessary because there is a certain probability that our cyclic process will be called
    //       by the OS during the transition to shutdown. But during that transition our device driver must switch
    //       to interrupt mode at a defined moment. After switching to polling mode it must not switch back.
    //       The only way for switching back to interrupt mode is a reset plus call of our Ini function.
    rba_IoExtCy327_stSpiInterruptMode_b = rba_IoExtCy327_switchToIntrptMode_b;
    /* ****************************************************************************************** */

    /* ****************************************************************************************** */
    /* Check if it is necessary to send the testimpulse-sequence-- Main relay diagnosis           */
    /* ****************************************************************************************** */
#if (RBA_IOEXTCY327_CFG_MRLY_DIAG_MODULE_ACTIVE == STD_ON )
     rba_IoExtCy327_Diag_Testimpulse();
#endif


    /* Copy local buffers to SPI Tx buffers                                                       */
    SchM_Enter_rba_IoExtCy327_GlobalVariables();
    rba_IoExtCy327_CopyBackPowerSetBuffer();
    SchM_Exit_rba_IoExtCy327_GlobalVariables();
 /* if rba_IoExtCy327_AllowStcApi is set to ture  only then the STC interfaces are available  */
#if (RBA_IOEXTCY327_CFG_STC_API ==  STD_ON)
    SchM_Enter_rba_IoExtCy327_GlobalVariables();
    rba_IoExtCy327_CopyBackStcSetBuffer();
    SchM_Exit_rba_IoExtCy327_GlobalVariables();

    /* Put the received SPI data for into the local buffers                                       */
    SchM_Enter_rba_IoExtCy327_GlobalVariables();
    rba_IoExtCy327_CopyBackSTCRegSetBuffer();
    SchM_Exit_rba_IoExtCy327_GlobalVariables();


#endif



    SchM_Enter_rba_IoExtCy327_GlobalVariables();
    rba_IoExtCy327_CopyBackNvramWriteBuffer();
    SchM_Exit_rba_IoExtCy327_GlobalVariables();
    /* ****************************************************************************************** */

    /**********************************************************************************************/
    /* Send the RegAccess Read-sequence                                                            */
    /**********************************************************************************************/

    SeqId_u8 = Dev_cps->PWRGet_s.Id_cu8;
#if (RBA_IOEXTCY327_CFG_MRLY_DIAG_MODULE_ACTIVE == STD_ON )
    if (Spi_RbTransmit(SeqId_u8) != E_OK)
    {

        SchM_Enter_rba_IoExtCy327_GlobalVariables();
        *xMainRelay_pu32 |= ( RBA_IOEXTCY327_DIAGMR_COM | RBA_IOEXTCY327_DIAGMR_NEW );
        SchM_Exit_rba_IoExtCy327_GlobalVariables();
    }
#else
    /*To transmit the PWRGet Sequence if Main Relay is not active*/
    (void) Spi_RbTransmit(SeqId_u8);
#endif
 /* if rba_IoExtCy327_AllowStcApi is set to ture  only then the STC interfaces are available  */
#if (RBA_IOEXTCY327_CFG_STC_API ==  STD_ON)
    /**********************************************************************************************/
    /* Send the STOP-COUNTER Read-sequence                                                        */
    /**********************************************************************************************/

    SeqId_u8 = Dev_cps->STCGet_s.Id_cu8;
    (void)Spi_RbTransmit(SeqId_u8);
#endif

#if (RBA_IOEXTCY327_CFG_CAN_WAKEUP_LOCK_ENABLE_API == STD_ON)

		/*can wakeup lock removal logic if occur due to hw issue -- START section */
	if ( TRUE == rba_IoExtCy327_CanWakeup_Lock_Flag )
    {
        SeqId_u8 = Dev_cps->CANMODESet_s.Id_cu8;
        if (Spi_RbTransmit(SeqId_u8) == E_OK)
        {
            rba_IoExtCy327_CanWakeup_Lock_Flag = FALSE;
			rba_IoExtCy327_debounce_ctr_u8 = 0;

			if( rba_IoExtCy327_CanWakeUpLock_Ctr_u8 < 0xFF )
			{
			  rba_IoExtCy327_CanWakeUpLock_Ctr_u8 = rba_IoExtCy327_CanWakeUpLock_Ctr_u8 + 1;
			}
        }
        else
        {
            /*Comm err, SPI transmission wasn't successful*/
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
    (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                     RBA_IOEXTCY327_INSTANCE_ID,
                     RBA_IOEXTCY327_SERVICE_ID_CANMODE_FLIP,
                     RBA_IOEXTCY327_E_CANMODE_FLIP );
#endif
        }
    }

#endif /* RBA_IOEXTCY327_CFG_CAN_WAKEUP_LOCK_ENABLE_API == STD_ON */

    /**********************************************************************************************/
    /* Check if it is necessary to send the Cy327_MRSet_s-sequence                              */
    /**********************************************************************************************/
    if ( ((rba_IoExtCy327_VarChipInfo_s.ActSeq_u8 & RBA_IOEXTCY327_REQ_MRSET) == RBA_IOEXTCY327_REQ_MRSET))
    {

        SeqId_u8 = Dev_cps->MRSet_s.Id_cu8;
        if (Spi_RbTransmit(SeqId_u8) == E_OK)
        {
            rba_IoExtCy327_VarChipInfo_s.ActSeq_u8 &= (uint8) ~RBA_IOEXTCY327_REQ_MRSET;
        }
        else
        {
            /*Comm err, SPI transmission wasn't successful*/
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
    (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                     RBA_IOEXTCY327_INSTANCE_ID,
                     RBA_IOEXTCY327_SERVICE_ID_OPEN_MRLY,
                     RBA_IOEXTCY327_E_SEQ_SPI );
#endif
        }
    }

   /**********************************************************************************************/
   /* Check if it is necessary to send the Cy327_CUAdr_cs-sequence for memory access             */
   /**********************************************************************************************/
#if (RBA_IOEXTCY327_CFG_MEM_API ==  STD_ON)

    if ( ((rba_IoExtCy327_VarChipInfo_s.ActSeq_u8 & RBA_IOEXTCY327_REQ_NVR_WRSEQ) == RBA_IOEXTCY327_REQ_NVR_WRSEQ))
    {

        // For sequence 1: with address from 0x00 to 0x04
        SeqId_u8 = Dev_cps->NVRwr1_s.Id_cu8;
        if (Spi_RbTransmit(SeqId_u8) != E_OK)
        {
            xWrErrOcc_u8 = RBA_IOEXTCY327_MEMWR_STATUS_FAILED;
        }

        // For sequence 2: with address from 0x05 to 0x09
        if(xWrErrOcc_u8 == RBA_IOEXTCY327_MEMWR_STATUS_PASSED)
        {
            SeqId_u8 = Dev_cps->NVRwr2_s.Id_cu8;
            if (Spi_RbTransmit(SeqId_u8) != E_OK)
            {
                xWrErrOcc_u8 = RBA_IOEXTCY327_MEMWR_STATUS_FAILED;
            }
        }

        // For sequence 3: with address from 0x0A to 0x0E
        if(xWrErrOcc_u8 == RBA_IOEXTCY327_MEMWR_STATUS_PASSED)
        {
            SeqId_u8 = Dev_cps->NVRwr3_s.Id_cu8;
            if (Spi_RbTransmit(SeqId_u8) != E_OK)
            {
                xWrErrOcc_u8 = RBA_IOEXTCY327_MEMWR_STATUS_FAILED;
            }
        }

        // Update all the 3 sequences result to system control buffer
        rba_IoExtCy327_GlobalMemAdr_st.xWrErrOcc_u8    = xWrErrOcc_u8;

        // To check all the 3 sequences transmitted successfully or not
        if (xWrErrOcc_u8 != RBA_IOEXTCY327_MEMWR_STATUS_PASSED)
        {
            //Communication error, SPI transmission was not successful
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
            (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                             RBA_IOEXTCY327_INSTANCE_ID,
                             RBA_IOEXTCY327_SERVICE_ID_MEMWR_API,
                             RBA_IOEXTCY327_E_SEQ_SPI );
#endif
        }
        else
        {
            // After all the 3 sequences transmitted successfully reset the flag for next cycle
            rba_IoExtCy327_VarChipInfo_s.ActSeq_u8 &= (uint8) ~RBA_IOEXTCY327_REQ_NVR_WRSEQ;

        }
    }
#endif /**End of -- #if (RBA_IOEXTCY327_CFG_MEM_API == STD_ON) **/

    /**********************************************************************************************/
    /* Check if it is necessary to send the Cy327_PSOFFSet_s-sequence                              */
    /**********************************************************************************************/
    if ( ((rba_IoExtCy327_VarChipInfo_s.ActSeq_u8 & RBA_IOEXTCY327_REQ_PSOFSET) == RBA_IOEXTCY327_REQ_PSOFSET))
    {

        SeqId_u8 = Dev_cps->PSOFSet_s.Id_cu8;
        if (Spi_RbTransmit(SeqId_u8) == E_OK)
        {
            rba_IoExtCy327_VarChipInfo_s.ActSeq_u8 &= (uint8) ~RBA_IOEXTCY327_REQ_PSOFSET;
        }
        else
        {

            /*Comm err, SPI transmission wasn't successful*/
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
    (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                     RBA_IOEXTCY327_INSTANCE_ID,
                     RBA_IOEXTCY327_SERVICE_ID_PSOFF,
                     RBA_IOEXTCY327_E_SEQ_SPI );
#endif
        }
    }

    /* The order of the below mentioned three sequence (StcConSet_s, STCSet_s ,PWRSet_s  )must not be changed
     * then must be transmitted in the same order as below to support transmission STC, Stop -> load-> Start in a
     * single 1-0ms raster  */

 /* if rba_IoExtCy327_AllowStcApi is set to ture  only then the STC interfaces are available  */
#if (RBA_IOEXTCY327_CFG_STC_API ==  STD_ON)
    /**********************************************************************************************/
    /* Check if it is necessary to send the Cy327_StcConSet_cs-sequence                              */
    /**********************************************************************************************/
    if ((rba_IoExtCy327_VarChipInfo_s.ActSeq2_u8 & RBA_IOEXTCY327_REQ_STCCONSET) == RBA_IOEXTCY327_REQ_STCCONSET)
    {
        /*copy the data from the powerset buffer to the STC con buffer  */
        SeqId_u8 = Dev_cps->StcConSet_s.Id_cu8;
        if (Spi_RbTransmit(SeqId_u8) == E_OK)
        {
            /* MISRA RULE 37 VIOLATION: bitwise operation on unsigned data  */
            rba_IoExtCy327_VarChipInfo_s.ActSeq2_u8 &= (uint8) ~RBA_IOEXTCY327_REQ_STCCONSET;
        }
        else
        {
             /*Comm err, SPI trasnmission was not successful*/
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
    (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                    RBA_IOEXTCY327_INSTANCE_ID,
                    RBA_IOEXTCY327_SERVICE_ID_STOP_STC,
                    RBA_IOEXTCY327_E_SEQ_SPI );
#endif
        }
    }

    /**********************************************************************************************/
    /* Check if it is necessary to send the Cy327_STCSet_cs-sequence                              */
    /**********************************************************************************************/
    if ((rba_IoExtCy327_VarChipInfo_s.ActSeq_u8 & RBA_IOEXTCY327_REQ_STCSET) == RBA_IOEXTCY327_REQ_STCSET)
    {
        SeqId_u8 = Dev_cps->STCSet_s.Id_cu8;
        if (Spi_RbTransmit(SeqId_u8) == E_OK)
        {
            /* MISRA RULE 37 VIOLATION: bitwise operation on unsigned data  */
            rba_IoExtCy327_VarChipInfo_s.ActSeq_u8 &= (uint8) ~RBA_IOEXTCY327_REQ_STCSET;
        }
        else
        {
            /*Comm err, SPI trasnmission was not successful*/
        }
    }
#endif

    /**********************************************************************************************/
    /* Check if it is necessary to send the Cy327_STCRegSet_cs-sequence                              */
    /**********************************************************************************************/
    if ( ((rba_IoExtCy327_VarChipInfo_s.ActSeq2_u8 & RBA_IOEXTCY327_REQ_STCREGSET)
                                      == RBA_IOEXTCY327_REQ_STCREGSET) )
    {
        /*lock during diag*/
        SeqId_u8 = DevPb_cpcst->STCRegSet_s.Id_cu8;
        if (Spi_RbTransmit(SeqId_u8) == E_OK)
        {
            rba_IoExtCy327_VarChipInfo_s.ActSeq2_u8 &= (uint8) ~RBA_IOEXTCY327_REQ_STCREGSET;
        }
        else
        {
            /*Comm err, SPI transmission wasn't successful*/
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
            (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                     RBA_IOEXTCY327_INSTANCE_ID,
                     RBA_IOEXTCY327_SERVICE_ID_STCREGSET,
                     RBA_IOEXTCY327_E_SEQ_SPI );
#endif
        }
    }

    /**********************************************************************************************/
    /* Check if it is necessary to send the Cy327_PWRSet_cs-sequence                              */
    /**********************************************************************************************/
    if ( ((rba_IoExtCy327_VarChipInfo_s.ActSeq_u8 & RBA_IOEXTCY327_REQ_POWERSET) == RBA_IOEXTCY327_REQ_POWERSET) )
    {
        /*lock during diag*/
        SeqId_u8 = DevPb_cpcst->PWRSet_s.Id_cu8;
        if (Spi_RbTransmit(SeqId_u8) == E_OK)
        {
            rba_IoExtCy327_VarChipInfo_s.ActSeq_u8 &= (uint8) ~RBA_IOEXTCY327_REQ_POWERSET;
        }
        else
        {
            /*Comm err, SPI transmission wasn't successful*/
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
    (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                     RBA_IOEXTCY327_INSTANCE_ID,
                     RBA_IOEXTCY327_SERVICE_ID_PWRSET,
                     RBA_IOEXTCY327_E_SEQ_SPI );
#endif
        }
    }



    /**********************************************************************************************/
    /* Check if it is necessary to send the Cy327_CUAdr_cs-sequence                              */
    /**********************************************************************************************/
    if ((rba_IoExtCy327_VarChipInfo_s.ActSeq_u8 & RBA_IOEXTCY327_REQ_NVRWR)  == RBA_IOEXTCY327_REQ_NVRWR)
    {
        SeqId_u8 = Dev_cps->NVRwr_s.Id_cu8;
        if (Spi_RbTransmit(SeqId_u8) == E_OK)
        {
            /* MISRA RULE 37 VIOLATION: bitwise operation on unsigned data  */
            rba_IoExtCy327_VarChipInfo_s.ActSeq_u8 &= (uint8) ~RBA_IOEXTCY327_REQ_NVRWR;
        }
        else
        {
            /*Comm err, SPI trasnmission was not successful*/
        }
    }

}

#define  RBA_IOEXTCY327_STOP_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H
#endif /** End of -- #if (RBA_IOEXTCY327_CFG_MODULE_ACTIVE == STD_ON) **/

