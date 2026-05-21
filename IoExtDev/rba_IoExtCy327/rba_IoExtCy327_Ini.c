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

//--------------------------------------------------------------------------------------------------------------------
// Includes
//--------------------------------------------------------------------------------------------------------------------

#include "rba_IoExtCy327.h"

#if (RBA_IOEXTCY327_CFG_MODULE_ACTIVE == STD_ON)
#include "rba_IoExtCy327_Prv.h"

#if (RBA_IOEXTCY327_CFG_STC_API ==  STD_ON)
#define  RBA_IOEXTCY327_START_SEC_POWER_ON_CLEARED_16
#include RBA_IOEXTCY327_MEMMAP_H

/* variable in PROT-RAM-area which stores the Stc mode in NVM RAM */
uint16 rba_IoExtCy327_StcMode_Prv_u16;

#define  RBA_IOEXTCY327_STOP_SEC_POWER_ON_CLEARED_16
#include RBA_IOEXTCY327_MEMMAP_H
#endif
//--------------------------------------------------------------------------------------------------------------------
// Code
//--------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTCY327_START_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H

/**
 ***************************************************************************************************
 * Process to handle the initialization of the CY327
 *
 * This process sends the following sequences(if they exists) in the following order:
 *  Connection of Spi channels with corresponding TxRx buffer
 *  Setup of  all global data owned by this module PowerGet
 *  Cy327_Init-SequencePWRSet
 *  PowerGet
 * \param           -
 * \return          -
 * \retval          -
 * \seealso         Initialization concept for peripheral chips
 * \usedresources
 ***************************************************************************************************
 */
void rba_IoExtCy327_Ini(void)
{

    uint16                  xValue_u16;
    uint8                   nrLocal_u8;
    uint8                   nrTemp_u8;
    uint8                   xDev_u8;
    uint8                   xRevReg_u8;
#if (RBA_IOEXTCY327_CFG_STC_API ==  STD_ON)
    NvM_RequestResultType   resultPtr;
    Std_ReturnType          retVal = E_OK;
    uint8                   stStcUnderFlowBit_u8;
#endif
    Spi_SequenceType        SeqId_u8;
    Spi_DataType            xPowerSetInitRegBufferGx_uo;

    const rba_IoExtCy327_DeviceConfig_tst* const Device_cacst   = rba_IoExtCy327_Prv_PbConfig_pcst->Device_cpcst;
    const rba_IoExtCy327_PbDevice_ct*      const DevPb_cpcst   = rba_IoExtCy327_Prv_PbConfig_pcst->DevicePb_cpcst;
    const rba_IoExtCy327_VarChipInfo_t*    const rba_IoExtCy327_VarChipInfoLocal_s =
                                                                      rba_IoExtCy327_Prv_PbConfig_pcst->Chip_cpcst;
    const rba_IoExtCy327_Device_ct*              Dev_cps   = rba_IoExtCy327_Prv_PbConfig_pcst->Device_cast;
    Spi_DataType*                                xRxDataIniSet_puo = Dev_cps->INISet_s.Ch_cps->Rx_puo;
    boolean                                      isPwrFlrBitRst_b     = Device_cacst->isPwrFlrBitRst_b;
    Spi_DataType*                                xTxData_puo        = DevPb_cpcst->PWRSet_s.Ch_cps->Tx_puo;
    Spi_DataType*                                xRxData_puo        = Dev_cps->PWRGet_s.Ch_cps->Rx_puo;
    Spi_DataType*                                xRxDataInitReg_puo;
    Spi_DataType*                                xTxDataInitReg_puo        = DevPb_cpcst->PWRSetInitReg_s.Ch_cps->Tx_puo;
    Spi_DataType*                                xTxDataStcReg_puo        = DevPb_cpcst->STCRegSet_s.Ch_cps->Tx_puo;
    Spi_DataType*                                xRxDataStcReg_puo;
    boolean                                      isSSG1_b     = Device_cacst->isSSG1_b;
    boolean                                      isSSG2_b     = Device_cacst->isSSG2_b;
    boolean                                      isSSG3_b     = Device_cacst->isSSG3_b;
    boolean                                      stCanStandby_b = Device_cacst->isCanStbyNoChng_b;



#if (RBA_IOEXTCY327_CFG_EVT_MODULE_ACTIVE ==  STD_ON)
    boolean xInversion_b = Device_cacst->isInversionEnb_b;
    rba_IoExtCy327_xMcuDio_u16 = Device_cacst->idSignal_u16;
    rba_IoExtCy327_EvtPortCtrlNumTstpls_u8 = Device_cacst->xTstPlsNumMax_u8;/*configured no. of testpulses*/
    rba_IoExtCy327_EvtTstPlsOnTimeBegin_u16= Device_cacst->xTstPlsOfftime_u16;
    /*below calcualtion cannot overflow as one operand is limited to 60000 and another one to 255*/
    rba_IoExtCy327_EvtTstPlsOnTimeEnd_u16 =
            ((Device_cacst->xTstPlsOntime_u16) + rba_IoExtCy327_EvtTstPlsOnTimeBegin_u16);
    if (xInversion_b == TRUE)
    {
        rba_IoExtCy327_xEvtPinStActive_e = rba_IoSigDio_stIdle_e;
        rba_IoExtCy327_xEvtPinStIdle_e = rba_IoSigDio_stActive_e;
    }
    else
    {
        rba_IoExtCy327_xEvtPinStActive_e = rba_IoSigDio_stActive_e ;
        rba_IoExtCy327_xEvtPinStIdle_e = rba_IoSigDio_stIdle_e;
    }
#endif
#if (RBA_IOEXTCY327_CFG_MEM_API ==  STD_ON)
    rba_IoExtCy327_GlobalMemAdr_st.xRdWasSucc_u8 = RBA_IOEXTCY327_MEMRD_STATUS_PASSED;
#endif
    rba_IoExtCy327_PwrLen_u16    = DevPb_cpcst->PWRSet_s.Ch_cps->NumData_u16;
    rba_IoExtCy327_PwrSetInitRegLen_u16    = DevPb_cpcst->PWRSetInitReg_s.Ch_cps->NumData_u16;
    rba_IoExtCy327_STCRegSetLen_u16 = DevPb_cpcst->STCRegSet_s.Ch_cps->NumData_u16;
    rba_IoExtCy327_VarChipInfo_s = *rba_IoExtCy327_VarChipInfoLocal_s;


    /*update power set buffer from Tx buffer of pwrset*/
    for (nrTemp_u8 = 0; nrTemp_u8 < rba_IoExtCy327_PwrLen_u16; nrTemp_u8++)
    {
        rba_IoExtCy327_xPowerSetBuffer_auo[nrTemp_u8]= xTxData_puo[nrTemp_u8];
    }

    /*update power set buffer from Tx buffer of pwrsetRegIni*/
    for (nrTemp_u8 = 0; nrTemp_u8 < rba_IoExtCy327_PwrSetInitRegLen_u16; nrTemp_u8++)
    {
        rba_IoExtCy327_xPowerSetInitRegBuffer_auo[nrTemp_u8]= xTxDataInitReg_puo[nrTemp_u8];
    }

    /* Copy the local PowerSet Tx buffer to SPI Tx buffer                                     */
    for (nrTemp_u8 = 0 ; nrTemp_u8 <  rba_IoExtCy327_STCRegSetLen_u16 ; nrTemp_u8++ )
    {

        rba_IoExtCy327_xStcRegSetBuffer_auo[nrTemp_u8] = xTxDataStcReg_puo[nrTemp_u8];
    }

    /*update sensor supply status based on Signal correcponding to Gx are defined in Pwr for both config set */
    /*Copy INIT_REG register of PowerSet buffer into Local buffer  */
    xPowerSetInitRegBufferGx_uo = rba_IoExtCy327_xPowerSetInitRegBuffer_auo[RBA_IOEXTCY327_PSIR_IDX_WR_INIT];

    /* Read the Configuration for Sensor Supply */

    if(isSSG1_b == TRUE)
    {
        /*enable sensor supply by setting correspoinding bit to 0*/
        xPowerSetInitRegBufferGx_uo &= (Spi_DataType)~((Spi_DataType)RBA_IOEXTCY327_INIT_G1_MSK);
    }
    else
    {
        /*disable sensor supply by setting correspoinding bit to 1*/
        xPowerSetInitRegBufferGx_uo |= RBA_IOEXTCY327_INIT_G1_MSK;
    }
    if(isSSG2_b == TRUE)
    {
        /*enable sensor supply by setting correspoinding bit to 0*/
        xPowerSetInitRegBufferGx_uo &= (Spi_DataType)~((Spi_DataType)RBA_IOEXTCY327_INIT_G2_MSK);
    }
    else
    {
        /*disable sensor supply by setting correspoinding bit to 1*/
        xPowerSetInitRegBufferGx_uo |= RBA_IOEXTCY327_INIT_G2_MSK;
    }
    if(isSSG3_b == TRUE)
    {
        /*enable sensor supply by setting correspoinding bit to 0*/
        xPowerSetInitRegBufferGx_uo &= (Spi_DataType)~((Spi_DataType)RBA_IOEXTCY327_INIT_G3_MSK);
    }
    else
    {
        /*disable sensor supply by setting correspoinding bit to 1*/
        xPowerSetInitRegBufferGx_uo |= RBA_IOEXTCY327_INIT_G3_MSK;
    }
    /*Copy back local buffer into INIT_REG into Local buffer, to update the sensor supply status  */
    rba_IoExtCy327_xPowerSetInitRegBuffer_auo[RBA_IOEXTCY327_PSIR_IDX_WR_INIT] = xPowerSetInitRegBufferGx_uo;


    for (xDev_u8 = 0; xDev_u8 < RBA_IOEXTCY327_NUM_CHIPS; xDev_u8++)
    {

        /* -------------------------------------------------------------------------------------- */
        /* setup all SPI stuff  (autogenerate  function)                                          */
        /* extern Std_ReturnType Spi_SetupEB(Spi_ChannelType      Ch_u8,                          */
        /*                                   const                Spi_DataType *DataTx_pcuo,      */
        /*                                   Spi_DataType         *DataRx_puo,                    */
        /*                                   Spi_NumberOfDataType NumData_u16);                   */
        /* -------------------------------------------------------------------------------------- */
        (Dev_cps->SetupSpiEb_fp)();
        (DevPb_cpcst->SetupPbSpiEb_fp)();

        /* -------------------------------------------------------------------------------------- */
        /*   sendthe INIT sequence - return value not evaluated                                   */
        /* -------------------------------------------------------------------------------------- */
        SeqId_u8 = Dev_cps->INISet_s.Id_cu8;

        if (Spi_RbTransmit(SeqId_u8) == E_OK)
        {
            while (Spi_GetSequenceResult(SeqId_u8) == SPI_SEQ_PENDING)
            {

            }
        }

        /*Detecting if CY327 Chip is A-Step or Not*/
        xRevReg_u8 = (uint8)(xRxDataIniSet_puo[RBA_IOEXTCY327_IN_IDX_RD_REV] & RBA_IOEXTCY327_REV_SWR_MSK);
        rba_IoExtCy327_ChipStep_u8 = (xRevReg_u8 == RBA_IOEXTCY327_REGVAL_NOT_SET) ? RBA_IOEXTCY327_STEP_A :
                                                                                     RBA_IOEXTCY327_STEP_B ;


    }

    /* This piece of code read powerfail status from hw bit, store in global buffer and clear the */
    /* HW bit this global buffer is used in API rba_IoExtCy327_ReadPwrFailStatus, refer rba_IoExtCy327.c file */

    if( isPwrFlrBitRst_b == TRUE)
    {
        xValue_u16 = (uint16)xRxDataIniSet_puo[RBA_IOEXTCY327_IN_IDX_RD_STC_CON];

        /** To read powerfail info in ini from hw bit R_PF_U_SUP **/
        if ((xValue_u16 & RBA_IOEXTCY327_CHECK_BYTE_MASK) == RBA_IOEXTCY327_CHECK_BYTE_VALUE)
        {

                if(  (uint8 )(xValue_u16 & RBA_IOEXTCY327_STCCON_RPFUSUP_MSK) == RBA_IOEXTCY327_STCCON_RPFUSUP_MSK )
                {
                    rba_IoExtCy327_xPowerFailed_u8 = RBA_IOEXTCY327_REGVAL_SET; /* latch buffer */

                    /** read and clear powerfail bit if congfig tag isPwrFlrBitRst_b is TRUE **/
                    /** Reading is done by Iniset and clearing is done here                  **/
                    /** make sure that pwrget should Tx 1st and then pwrset Tx              **/
                    rba_IoExtCy327_xStcRegSetBuffer_auo[RBA_IOEXTCY327_SRS_IDX_WR_STC_CON] |=
                                                                         ((uint16)RBA_IOEXTCY327_STCCON_CRPFUSUP_MSK);
                }
                else
                {
                    rba_IoExtCy327_xPowerFailed_u8 = RBA_IOEXTCY327_REGVAL_NOT_SET;
                }

        }
        else
        {
            /* Set that we have a problem during initialzation */
             rba_IoExtCy327_xPowerFailed_u8 = RBA_IOEXTCY327_PRV_COM_ERR;
             rba_IoExtCy327_stIniErr_ab[RBA_IOEXTCY327_CHIP_ONE] = TRUE ;
        }

    }
    /* --------------------------------START NVM Read for STC-------------------------------------------------------- */
 /* if rba_IoExtCy327_AllowStcApi is set to ture  only then the STC interfaces are available  */
#if (RBA_IOEXTCY327_CFG_STC_API ==  STD_ON)

    //Read STC mode, wak_dis, Stc_off from the NVM
    // NOTE: Can only be called after Memstack init
if(rba_IoExtCy327_StcMode_Prv_u16 != RBA_IOEXTCY327_STCMODE_PRV_BIT15_SET)
{
    /* Set the 15th bit of prot ram buffer if it is not an softreset or software reset*/
    rba_IoExtCy327_StcMode_Prv_u16 = RBA_IOEXTCY327_STCMODE_PRV_BIT15_SET;
    retVal = NvM_ReadBlock(NvMConf_NvMBlockDescriptor_rba_IoExtCy327_Blk, &rba_IoExtCy327_StcMode_Nvm_Prv_u16);

        if(retVal == E_OK)
        {
            // Order was accepted, loop until the NvM order is finished
            do
            {
                // Call the NvM main function and get its status
                NvM_MainFunction();
                // Call main functions of the underlying SW components
                MemIf_Rb_MainFunction();
                // get status
                (void)NvM_GetErrorStatus(NvMConf_NvMBlockDescriptor_rba_IoExtCy327_Blk, &resultPtr);
            }
            while(resultPtr == NVM_REQ_PENDING);

            // Success of order is not relevant, Ram will be initialized if not successfull
            // and updated in Shutdown before writing

            /* Check if the NVM read was OK  */
            if(resultPtr == NVM_REQ_OK)
            {

                /* Get the stop counter underflow bit */
                stStcUnderFlowBit_u8 = rba_IoExtCy327_PowerGet(RBA_IOEXTCY327_RP_IDX_RD_REGOV,
                                                 RBA_IOEXTCY327_REGOV_STCUF_MSK);

              /* To detect if at all wakeup is due to STC */
              /* Check if the STC counter is zero and Mode earlier set was rba_IoSigRtc_EcuWakeUp_e Done in STC GET API */

              /* Check if NVM was written with rba_IoSigRtc_EcuWakeUp_e mode */
             if((rba_IoExtCy327_StcMode_Nvm_Prv_u16[RBA_IOEXTCY327_PRV_STC_NVM_BUF0]==
                              RBA_IOEXTCY327_WAKINI_STCOFFDIS_MSK)
                && (rba_IoExtCy327_StcMode_Nvm_Prv_u16[RBA_IOEXTCY327_PRV_STC_NVM_BUF1]==
                          RBA_IOEXTCY327_STCCON_SRSTCMODE) && (stStcUnderFlowBit_u8 == RBA_IOEXTCY327_REGVAL_SET))
                {

                     /* Set a global Variable to indiacate the Wakeup is due to STC EcuWakeup */
                      rba_IoExtCy327_Stc_EcuWakeUp_b = TRUE ;

                      /*To avoid the cyclic wake up
                       Set STC to rba_IoSigRtc_FreeRunngTimr_e
                       Write WAKPIN_INI */
                      rba_IoExtCy327_StcMode_Nvm_Prv_u16[RBA_IOEXTCY327_PRV_STC_NVM_BUF0] =
                              (RBA_IOEXTCY327_WAKINI_STCOFFDIS_MSK |RBA_IOEXTCY327_WAKINI_STCWAKDIS_MSK);
                      /* Write STC_CON */
                     rba_IoExtCy327_StcMode_Nvm_Prv_u16[RBA_IOEXTCY327_PRV_STC_NVM_BUF1] =
                                 RBA_IOEXTCY327_STCCON_CRSTCMODE;

                     /*Stc Get should return the fake mode */
                     rba_IoExtCy327_FakeStcMode_b = TRUE;
                     /*Indicate the STC mode in the previous drive cycle*/
                     rba_IoExtCy327_Previous_STC_Mode_WakeUpMode_b = TRUE;

                }

              /*Check if the STC mode was ECU switch off mode */
               else if((rba_IoExtCy327_StcMode_Nvm_Prv_u16[RBA_IOEXTCY327_PRV_STC_NVM_BUF0]== RBA_IOEXTCY327_VAL_ZERO)
                && (rba_IoExtCy327_StcMode_Nvm_Prv_u16[RBA_IOEXTCY327_PRV_STC_NVM_BUF1]==
                       RBA_IOEXTCY327_STCCON_CRSTCMODE)&& (stStcUnderFlowBit_u8 == RBA_IOEXTCY327_REGVAL_SET))
                {
                      /*To avoid the cyclic Shut down
                       Set STC to rba_IoSigRtc_FreeRunngTimr_e
                      Write WAKPIN_INI */

                      rba_IoExtCy327_StcMode_Nvm_Prv_u16[RBA_IOEXTCY327_PRV_STC_NVM_BUF0] =
                              (RBA_IOEXTCY327_WAKINI_STCOFFDIS_MSK|RBA_IOEXTCY327_WAKINI_STCWAKDIS_MSK);
                      /* Write STC_CON */
                     rba_IoExtCy327_StcMode_Nvm_Prv_u16[RBA_IOEXTCY327_PRV_STC_NVM_BUF1] =
                                RBA_IOEXTCY327_STCCON_CRSTCMODE;

                     /*Stc Get should return the fake mode */
                     rba_IoExtCy327_FakeStcMode_b = TRUE;
                     /*Indicate the STC mode in the previous drive cycle*/
                     rba_IoExtCy327_Previous_STC_Mode_WakeUpMode_b = FALSE;
                }
                else
                {

                }
            }
            else
            {
                /* NVM failed so bring STC to some defined value */

                /* Also at first start of a new ECU there are no valid values stored in NvRam.
                   In this case it needs to be ensured by the device drivers that the stopcounter
                   is brought to a well defined state. */

                /* Set STC to rba_IoSigRtc_FreeRunngTimr_e */
                /* Write WAKPIN_INI */
                rba_IoExtCy327_StcMode_Nvm_Prv_u16[RBA_IOEXTCY327_PRV_STC_NVM_BUF0] =
                        (RBA_IOEXTCY327_WAKINI_STCOFFDIS_MSK  |RBA_IOEXTCY327_WAKINI_STCWAKDIS_MSK);
                /* Write STC_CON */
                rba_IoExtCy327_StcMode_Nvm_Prv_u16[RBA_IOEXTCY327_PRV_STC_NVM_BUF1] = RBA_IOEXTCY327_STCCON_CRSTCMODE;

                /*As the read from NVM is not failed block the STC api untill the next set */
                rba_IoExtCy327_Block_Stc_Read_Start_b = TRUE;

            }

            // Check if we have to set our block NvmWriteAll so that it is written during shutdown by SyC.
            if(E_NOT_OK == NvM_SetRamBlockStatus(NvMConf_NvMBlockDescriptor_rba_IoExtCy327_Blk, TRUE))
            {
                /*DET Error: for setting the RAM block status of an NVRAM block*/
    #if (RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON)
                (void)Det_ReportError(RBA_IOEXTCY327_MODULE_ID,
                                    RBA_IOEXTCY327_INSTANCE_ID,
                                    RBA_IOEXTCY327_SERVICE_ID_SET_STC,
                                    RBA_IOEXTCY327_E_NVRAMBLK_SETTING_NOK);
    #endif
            }

        }
        else
        {
            /* Order was not accepted -> NVM Failed */
            /* Set a global variable used to block the STC set and get functionality */
            rba_IoExtCy327_Stc_NvmFail_b = TRUE ;

            /* Also Clear the STC Variables being used */
            rba_IoExtCy327_StcMode_Nvm_Prv_u16[RBA_IOEXTCY327_PRV_STC_NVM_BUF0] = (uint16)RBA_IOEXTCY327_VAL_ZERO;
            rba_IoExtCy327_StcMode_Nvm_Prv_u16[RBA_IOEXTCY327_PRV_STC_NVM_BUF1] = (uint16)RBA_IOEXTCY327_VAL_ZERO;

#if (RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON)
            (void)Det_ReportError(RBA_IOEXTCY327_MODULE_ID,
                                RBA_IOEXTCY327_INSTANCE_ID,
                                RBA_IOEXTCY327_SERVICE_ID_SET_STC,
                                RBA_IOEXTCY327_E_NVM_READ_NOK);
#endif

        }
}

  /*Update Powersetbuffer with NVRAM stored values to be updated in HW reg WAK_INI(bits STC_OFF_DIS and STC_WAK_DIS)*/
  /* and Reg STC_CON_REG( bits S_R_STC_MODE and C_R_STC_MODE)*/

    /*clear bit positions*/
    rba_IoExtCy327_xStcRegSetBuffer_auo[RBA_IOEXTCY327_SRS_IDX_WR_WAKPIN_INI] &=
        ((Spi_DataType)( ~ (Spi_DataType)( RBA_IOEXTCY327_WAKINI_STCOFFDIS_MSK|RBA_IOEXTCY327_WAKINI_STCWAKDIS_MSK)));
    /*update bit positions, value read from NVRAM */
    rba_IoExtCy327_xStcRegSetBuffer_auo[RBA_IOEXTCY327_SRS_IDX_WR_WAKPIN_INI] |=
                                                 rba_IoExtCy327_StcMode_Nvm_Prv_u16[RBA_IOEXTCY327_PRV_STC_NVM_BUF0];
    /*clear bit positions*/
    rba_IoExtCy327_xStcRegSetBuffer_auo[RBA_IOEXTCY327_SRS_IDX_WR_STC_CON] &=
         ((Spi_DataType)(~((Spi_DataType)(RBA_IOEXTCY327_STCCON_CRSTCMODE|RBA_IOEXTCY327_STCCON_SRSTCMODE))));
    /*update bit positions, value read from NVRAM */
    rba_IoExtCy327_xStcRegSetBuffer_auo[RBA_IOEXTCY327_SRS_IDX_WR_STC_CON] |=
                                                 rba_IoExtCy327_StcMode_Nvm_Prv_u16[RBA_IOEXTCY327_PRV_STC_NVM_BUF1];

#endif
/* ------------------------------------STOP NVM Read for STC-------------------------------------------------------- */

    /*--------------------------------------------------------------------------------------------*/
    /*To get current NVRAM data from CUI_ADR register                                                             */
    /*--------------------------------------------------------------------------------------------*/
#if (RBA_IOEXTCY327_CFG_MEM_API ==  STD_ON)

    xTxData_puo    = Dev_cps->NVRrd1_s.Ch_cps->Tx_puo;
    xRxData_puo    = Dev_cps->NVRrd1_s.Ch_cps->Rx_puo;

    for (nrLocal_u8 = 0 ; nrLocal_u8 < RBA_IOEXTCY327_MAX_MEM_AVAL ; nrLocal_u8++ )
    {
        xTxData_puo[2*nrLocal_u8]= (Spi_DataType)(RBA_IOEXTCY327_WR_CUI_ADR | ((uint16)(nrLocal_u8)));

        xTxData_puo[(2*nrLocal_u8)+1]= (Spi_DataType)(RBA_IOEXTCY327_RD_CUI);

    }

    /* Transmit all the 15bytes of data to be read from CUI_ADR register */
    SeqId_u8 = Dev_cps->NVRrd1_s.Id_cu8;

    if (Spi_RbTransmit(SeqId_u8) == E_OK)
    {
        while (Spi_GetSequenceResult(SeqId_u8) == SPI_SEQ_PENDING)
        {

        }
    }


    for(nrLocal_u8 = 0 ; nrLocal_u8 < RBA_IOEXTCY327_MAX_MEM_AVAL ; nrLocal_u8++)
    {
        if (( (xRxData_puo[(2*nrLocal_u8)+1] & RBA_IOEXTCY327_CHECK_BYTE_MASK) != RBA_IOEXTCY327_CHECK_BYTE_VALUE )||
                ( (xRxData_puo[2*nrLocal_u8] & RBA_IOEXTCY327_CHECK_BYTE_MASK) != RBA_IOEXTCY327_CHECK_BYTE_VALUE ))
        {
            /* Set that we have a problem during initialzation */
            rba_IoExtCy327_GlobalMemAdr_st.xRdWasSucc_u8 = RBA_IOEXTCY327_MEMRD_STATUS_FAILED ;
                rba_IoExtCy327_stIniErr_ab[RBA_IOEXTCY327_CHIP_ONE] = TRUE ;
        }

        /*  collect the data to Ram buffer. Data consistency for CY327 is only as a block of 15 bytes
         * If caller needs to know whether the data is consistent, he will have to check for the flag
         * xRdWasSucc_u8, which says whether the read is successfully done or not. */
        rba_IoExtCy327_GlobalMemAdr_st.xMemData_au8[nrLocal_u8] =(uint8)((xRxData_puo[(2*nrLocal_u8)+1]));

    }


#endif/**End of -- #if (RBA_IOEXTCY327_CFG_MEM_API == STD_ON) **/

    xTxData_puo    = rba_IoExtCy327_xPowerSetBuffer_auo;
    xTxDataInitReg_puo    = rba_IoExtCy327_xPowerSetInitRegBuffer_auo;

    /* ****************************************************************************************** */
    /* Copy local STC Reg Set buffer to SPI Tx buffer
     */
    rba_IoExtCy327_CopyBackSTCRegSetBuffer();
    /* ****************************************************************************************** */

    /*--------------------------------------------------------------------------------------------*/
    /* check if softreset and if INIT done before                                                 */
    /*--------------------------------------------------------------------------------------------*/
    /* IGNORE RULE 3415: the MISRA warning makes no sense because there is no modifing action!    */
    if (((rba_Reset_SoftResetDetected())!= FALSE) &&
        ( rba_IoExtCy327_Init_u8 == RBA_IOEXTCY327_INI_SUCCESSFUL))
    {
        /* there was a softreset --> prepare some bits of power set sequence for init             */
        /* NL , PSOFF bit inside the INIT register and                                            */
        /* RSTC_UV    bit inside the STATUS register                                              */
        /* CAN_STBY   bit inside the WAK register (configurable)                                  */
        /* must not be set to the init values (they must hold the actual value)                   */

        /*----------------------------------------------------------------------------------------*/
        /* clear bits of STATUS inside the tx buffer                                              */

        xTxData_puo[RBA_IOEXTCY327_WP_IDX_WR_STATUS] &=  ((Spi_DataType)(~((Spi_DataType)(RBA_IOEXTCY327_STAT_PSOFF_MSK
                                                                |RBA_IOEXTCY327_STAT_NL_MSK))));

        /* set   bits of STATUS inside the tx buffer with bits from rx buffer                     */

        xTxData_puo[RBA_IOEXTCY327_WP_IDX_WR_STATUS] |= xRxDataIniSet_puo[RBA_IOEXTCY327_IN_IDX_RD_STATUS] &
                                                    (uint16)(RBA_IOEXTCY327_STAT_PSOFF_MSK |
                                                            RBA_IOEXTCY327_STAT_NL_MSK);
        /*----------------------------------------------------------------------------------------*/
        /* clear bits of INIT inside the tx buffer                                                */

        xTxDataInitReg_puo[RBA_IOEXTCY327_PSIR_IDX_WR_INIT]   &=
                                         ((Spi_DataType)(~((Spi_DataType)RBA_IOEXTCY327_INIT_RSTCUV_MSK)));

        /* set   bits of INIT inside the tx buffer with bits from rx buffer                       */

        xTxDataInitReg_puo[RBA_IOEXTCY327_PSIR_IDX_WR_INIT]   |= xRxDataIniSet_puo[RBA_IOEXTCY327_IN_IDX_RD_INIT] &
                                                    (Spi_DataType)(RBA_IOEXTCY327_INIT_RSTCUV_MSK);
        /*----------------------------------------------------------------------------------------*/
        if(stCanStandby_b == TRUE)
        {

           /* clear bits of WAK_REG inside the tx buffer                                         */
           xTxData_puo[RBA_IOEXTCY327_WP_IDX_WR_WAK_CAN]   &=
                                   ((Spi_DataType)(~((Spi_DataType)RBA_IOEXTCY327_WAKCAN_CANSTBY_MSK)));

           /* set   bits of WAK_REG inside the tx buffer with bits from rx buffer                */

           xTxData_puo[RBA_IOEXTCY327_WP_IDX_WR_WAK_CAN]   |= xRxDataIniSet_puo[RBA_IOEXTCY327_IN_IDX_RD_WAK_CAN] &
                                                      (Spi_DataType)(RBA_IOEXTCY327_WAKCAN_CANSTBY_MSK);
        }
    }


    /* ****************************************************************************************** */
    /* Copy local PowerSet buffer to SPI Tx buffer                                                */
    rba_IoExtCy327_CopyBackPowerSetBuffer();
    /* ****************************************************************************************** */

    /*--------------------------------------------------------------------------------------------*/
    /* send power set to setup the chip  with the newest values                                   */
    /*--------------------------------------------------------------------------------------------*/
    /* send the Power sequence */

    SeqId_u8 = DevPb_cpcst->PWRSet_s.Id_cu8;
    if (Spi_RbTransmit(SeqId_u8) == E_OK)
     {
         while (Spi_GetSequenceResult(SeqId_u8) == SPI_SEQ_PENDING)
         {

         }
     }

    xRxData_puo    = DevPb_cpcst->PWRSet_s.Ch_cps->Rx_puo;

    /* Check that the "checkbytes" are correct */
    for (nrLocal_u8 = 0 ; nrLocal_u8 < rba_IoExtCy327_PwrLen_u16 ; nrLocal_u8++ )
    {
        if ( (xRxData_puo[nrLocal_u8] & RBA_IOEXTCY327_CHECK_BYTE_MASK) != RBA_IOEXTCY327_CHECK_BYTE_VALUE )
        {
           /* Set that we have a problem during initialzation */
            rba_IoExtCy327_stIniErr_ab[RBA_IOEXTCY327_CHIP_ONE] = TRUE ;
        }
    }

    /* send the PowerSetInitReg sequence */

    SeqId_u8 = DevPb_cpcst->PWRSetInitReg_s.Id_cu8;
    if (Spi_RbTransmit(SeqId_u8) == E_OK)
     {
         while (Spi_GetSequenceResult(SeqId_u8) == SPI_SEQ_PENDING)
         {

         }
     }

    xRxDataInitReg_puo   = DevPb_cpcst->PWRSetInitReg_s.Ch_cps->Rx_puo;

    /* Check that the "checkbytes" are correct */
    for (nrLocal_u8 = 0 ; nrLocal_u8 < rba_IoExtCy327_PwrSetInitRegLen_u16 ; nrLocal_u8++ )
    {
        if ( (xRxDataInitReg_puo[nrLocal_u8] & RBA_IOEXTCY327_CHECK_BYTE_MASK) != RBA_IOEXTCY327_CHECK_BYTE_VALUE )
        {
           /* Set that we have a problem during initialzation */
            rba_IoExtCy327_stIniErr_ab[RBA_IOEXTCY327_CHIP_ONE] = TRUE ;
        }
    }

    /* send the STCRegSet sequence */

    SeqId_u8 = DevPb_cpcst->STCRegSet_s.Id_cu8;
    if (Spi_RbTransmit(SeqId_u8) == E_OK)
     {
         while (Spi_GetSequenceResult(SeqId_u8) == SPI_SEQ_PENDING)
         {

         }
     }

    xRxDataStcReg_puo   = DevPb_cpcst->STCRegSet_s.Ch_cps->Rx_puo;

    /* Check that the "checkbytes" are correct */
    for (nrLocal_u8 = 0 ; nrLocal_u8 < rba_IoExtCy327_STCRegSetLen_u16 ; nrLocal_u8++ )
    {
        if ( (xRxDataStcReg_puo[nrLocal_u8] & RBA_IOEXTCY327_CHECK_BYTE_MASK) != RBA_IOEXTCY327_CHECK_BYTE_VALUE )
        {
           /* Set that we have a problem during initialzation */
            rba_IoExtCy327_stIniErr_ab[RBA_IOEXTCY327_CHIP_ONE] = TRUE ;
        }
    }


    /*--------------------------------------------------------------------------------------------*/
    /* Check if the initialization is correct or not by reading the register back                 */
    /* Also Latch the data from the ASIC that is Cleared once Read                                */
    /*--------------------------------------------------------------------------------------------*/

    /* send the Power GET sequence */
    SeqId_u8 = Dev_cps->PWRGet_s.Id_cu8;

    if (Spi_RbTransmit(SeqId_u8) == E_OK)
     {
         while (Spi_GetSequenceResult(SeqId_u8) == SPI_SEQ_PENDING)
         {

         }
     }

     xRxData_puo    = Dev_cps->PWRGet_s.Ch_cps->Rx_puo;

     /* Check that the "checkbytes" are correct */
     for (nrLocal_u8 = 0 ; nrLocal_u8 < RBA_IOEXTCY327_PWRGET_LEN ; nrLocal_u8++ )
     {
         if ( (xRxData_puo[nrLocal_u8] & RBA_IOEXTCY327_CHECK_BYTE_MASK) != RBA_IOEXTCY327_CHECK_BYTE_VALUE )
         {
            /* Set that we have a problem during initialzation */
             rba_IoExtCy327_stIniErr_ab[RBA_IOEXTCY327_CHIP_ONE] = TRUE ;
         }
     }



     /* Put the received SPI data for PowerGet into the local buffers                             */
     rba_IoExtCy327_UpdatePowerGetBuffer();

     /*Since CAN time out info is "clear after read" in hw, so latching of hw value into sw buffer is done */
     xValue_u16 = (uint16)rba_IoExtCy327_xPowerGetBuffer_auo[RBA_IOEXTCY327_RP_IDX_RD_CAN_DIAG];

     if ((xValue_u16 & RBA_IOEXTCY327_CHECK_BYTE_MASK) == RBA_IOEXTCY327_CHECK_BYTE_VALUE)
     {

         if( ( (uint8)(xValue_u16 & RBA_IOEXTCY327_CANDIAG_CANTOUT_MSK) != RBA_IOEXTCY327_CANDIAG_CANTOUT_MSK) &&
                                                                            (rba_IoExtCy327_CanTout_b == FALSE) )
         {
             rba_IoExtCy327_CanTout_b = TRUE; /* emulation of start latch buffer */
         }
     }
     else
     {
         /* Set that we have a problem during initialzation */
          rba_IoExtCy327_stIniErr_ab[RBA_IOEXTCY327_CHIP_ONE] = TRUE ;
     }

     /*reading to latch wakup event ( at wak pin 1,2,3)*/
     xValue_u16 = (uint16)rba_IoExtCy327_xPowerGetBuffer_auo[RBA_IOEXTCY327_RP_IDX_RD_REGOV];

     if ((xValue_u16 & RBA_IOEXTCY327_CHECK_BYTE_MASK) == RBA_IOEXTCY327_CHECK_BYTE_VALUE)
     {
         /* Data read successfully */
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
                                                                (rba_IoExtCy327_wak3_u8 == RBA_IOEXTCY327_WAK_RESET) )
         {
             rba_IoExtCy327_wak3_u8 = RBA_IOEXTCY327_WAK_SET; /* emulation of start latch buffer */
         }

     }
     else
     {

         /* The controlbyte of the read command was wrong, COM-Error  */
         /**** no update in latch label (rba_IoExtCy327_wak(i)_u8) ****/
         /* Set that we have a problem during initialzation */
          rba_IoExtCy327_stIniErr_ab[RBA_IOEXTCY327_CHIP_ONE] = TRUE ;
     }


    /* Check whether the initialization is correct or not */
    if(
        ((xTxData_puo[RBA_IOEXTCY327_WP_IDX_WR_STATUS] & RBA_IOEXTCY327_INIT_PM_STATUS_MSK)      /* STATUS REGISTER */
                       != (xRxData_puo[RBA_IOEXTCY327_RP_IDX_RD_STATUS] & RBA_IOEXTCY327_INIT_PM_STATUS_MSK)) ||
        ((xTxDataInitReg_puo[RBA_IOEXTCY327_PSIR_IDX_WR_INIT] & RBA_IOEXTCY327_INIT_PM_INIT_MSK)  /* INIT REGISTER   */
                       != (xRxData_puo[RBA_IOEXTCY327_RP_IDX_RD_INIT] & RBA_IOEXTCY327_INIT_PM_INIT_MSK))   ||
        ((xTxDataStcReg_puo[RBA_IOEXTCY327_SRS_IDX_WR_WAKPIN_INI] & RBA_IOEXTCY327_INIT_PM_WAKPIN_MSK)  /* WAK REGISTER    */
                       != (xRxData_puo[RBA_IOEXTCY327_RP_IDX_RD_WAKPIN_INI] & RBA_IOEXTCY327_INIT_PM_WAKPIN_MSK))   ||
        ((xRxData_puo[RBA_IOEXTCY327_RP_IDX_RD_STATUS] & RBA_IOEXTCY327_INIT_PM_LOCK_MSK) == 0u)  /* INIT_ST BIT     */
      )
    {
         /* Set that we have a problem during initialzation */
        rba_IoExtCy327_stIniErr_ab[RBA_IOEXTCY327_CHIP_ONE] = TRUE;
    }

    /* This label is only used for debugging purpose as of now*/
    /* flag to inidicate complete execution of init */
    rba_IoExtCy327_Init_u8 = RBA_IOEXTCY327_INI_SUCCESSFUL;

    // This statement is always set after our Ini has run through, as we know then
    // that we will be switching to Interrupt mode once reach to drive phase
    rba_IoExtCy327_switchToIntrptMode_b = TRUE;

}



#define  RBA_IOEXTCY327_STOP_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H

#endif /**End of -- #if (RBA_IOEXTCY327_CFG_MODULE_ACTIVE == STD_ON) **/

//! @}
