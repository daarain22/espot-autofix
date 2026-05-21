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
 * Includes
 ***************************************************************************************************
 */

#include "rba_IoExtCy327.h"

#if (RBA_IOEXTCY327_CFG_MODULE_ACTIVE == STD_ON)
#if (RBA_IOEXTCY327_CFG_MRLY_DIAG_MODULE_ACTIVE == STD_ON )
#include "rba_IoExtCy327_Prv.h"

/**
 ***************************************************************************************************
 * rba_IoExtCy327_Diag_Testimpulse
 *
 * First  check if there is a result  of T2. T1, T0
 * Second check if there is a request of T2. T1, T0
 *
 *
 *
 *
 * Used T0 Testimpulse Sequence (located in cy327.process.pm)
 *
 *      [{UNLOCK       => 0,   },
 *                                 # ----   OL/SCG detection
 *       {WR_MR0       => 0x01,},  #        set  MR_PU/PD = 01 (prepare OL/SCGdetection)
 *       {WR_STATUS_OFF=> 0,   },  #      x switch off NL bit  (deactivate MR)
 *       {RD_STATUS    => 0,   },  # off    -> get EIN    bit  (wait 20 micros)
 *       {RD_MR_OLSCG  => 0,   },  # off    -> get MR_OL/SCG bit
 *                                 # ----   SCB detection
 *       {WR_STATUS_ON => 0,   },  # off  x switch on NL bit   (activate MR)
 *       {RD_WAK       => 0,   },  # on     -> get WAK bits    (wait 20 micros )
 *       {RD_MR_SCB    => 0,   },  # on     -> get MR_SCB bit  (SCB-Error  )
 *       {WR_STATUS_ORI=> 0,   },  # on   x switch NL to original value
 *       {WR_MR1       => 0x00,},  #        set  MR_PU/PD = 00
 *
 *       {LOCK         => 0,   },
 *      ],
 *
 *
 * \param           void
 * \return          bool          indication if action done
 * \retval                        true : action done
 * \retval                        false: action NOT done
 *
 ***************************************************************************************************
 */
#define  RBA_IOEXTCY327_START_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H

void rba_IoExtCy327_Diag_Testimpulse(void)
{
    Spi_DataType*   xData_puo;
    Spi_DataType*   xDataORI_puo;
    Spi_DataType*   xDataRP_puo;
    uint16 xMrReg_u16;
    uint16    itr_u16;
    Spi_SequenceType SeqId_u8;
    boolean isMrlyOLSCG_b ;
    boolean isPermSply_b ;
    uint32*   xMainRelay_u32    = &rba_IoExtCy327_VarChipInfo_s.diagMainRelay_u32;
    uint32   xdiagMainRly_u32 = 0 ;
    uint8 stFaultCOM_ui     = RX_COMM_ERR_NOTPRESENT;
    boolean xTestImpulseT0Flg_b = FALSE;
    const rba_IoExtCy327_DeviceConfig_tst* const Device_cacst = rba_IoExtCy327_Prv_PbConfig_pcst->Device_cpcst;
    const rba_IoExtCy327_PbDevice_ct* const DevPb_cpcst = rba_IoExtCy327_Prv_PbConfig_pcst->DevicePb_cpcst;
    const rba_IoExtCy327_Device_ct  * Dev_cps   = rba_IoExtCy327_Prv_PbConfig_pcst->Device_cast;
    isMrlyOLSCG_b = Device_cacst->isMrlyOlscgDist_b;
    isPermSply_b = Device_cacst->isPremSplSys_b;
    SeqId_u8 = DevPb_cpcst->TI2Set_s.Id_cu8;
    /*Core lock for reading of global variable*/
    SchM_Enter_rba_IoExtCy327_GlobalVariables();
    xdiagMainRly_u32 = (*xMainRelay_u32 & RBA_IOEXTCY327_DIAGMR_TSTPLSS);
    SchM_Exit_rba_IoExtCy327_GlobalVariables();
    /*--------------------------------------------------------------------------------------------*/
    /* check if T2 sequence finished  (distinguish OL/SCG if EIN=off , MRLY=off)                  */
    /*--------------------------------------------------------------------------------------------*/
    if(( xdiagMainRly_u32 & RBA_IOEXTCY327_DIAGMR_T2_TSTRUN ) == RBA_IOEXTCY327_DIAGMR_T2_TSTRUN)
    {
        if(Spi_GetSequenceResult(SeqId_u8) == SPI_SEQ_OK)
        {
            /* setup pointer to RX ram */
            xData_puo = DevPb_cpcst->TI2Set_s.Ch_cps->Rx_puo;

            /*------------Length of the TI2Set_s sequence------------------------ */
            rba_IoExtCy327_TI2Len_u16 = DevPb_cpcst->TI2Set_s.Ch_cps->NumData_u16;
            /*- Check if incomming data is valid ------------------------------------------------ */
            for (itr_u16 = 0 ; itr_u16 < rba_IoExtCy327_TI2Len_u16 ; itr_u16++ )
            {
                if ( (xData_puo[itr_u16] & RBA_IOEXTCY327_CHECK_BYTE_MASK) != RBA_IOEXTCY327_CHECK_BYTE_VALUE )
                {
                    stFaultCOM_ui    = RX_COMM_ERR_PRESENT;                 /* set COM error    */
                    xdiagMainRly_u32 |= RBA_IOEXTCY327_DIAGMR_COM;
                }
            }
            /*- distinguish OL/SCG error -------------------------------------------------------- */
            if (stFaultCOM_ui == RX_COMM_ERR_NOTPRESENT)                    /* check COM error      */
            {
                /* check if detection is still possible - */
                if(( (xData_puo[RBA_IOEXTCY327_T2_IDX_RD_MR_OLSCG] & RBA_IOEXTCY327_MR_RSETMR_MSK ) ==
                      RBA_IOEXTCY327_BIT_NOT_SET) &&
                   ((xData_puo[RBA_IOEXTCY327_T2_IDX_RD_STATUS] & RBA_IOEXTCY327_STAT_ST_MSK) ==
                      RBA_IOEXTCY327_BIT_NOT_SET))
                {
                    /* check if OL or SCG error detected */
                    if ((xData_puo[RBA_IOEXTCY327_T2_IDX_RD_MR_OLSCG] & RBA_IOEXTCY327_MR_OLSCG_MSK) ==
                                                                              RBA_IOEXTCY327_MR_OLSCG_ERROR)
                    {
                        xdiagMainRly_u32 |= (RBA_IOEXTCY327_DIAGMR_SCG       |
                                              RBA_IOEXTCY327_DIAGMR_SCG_VALID |
                                              RBA_IOEXTCY327_DIAGMR_OL_VALID  );
                    }
                    else
                    {
                        xdiagMainRly_u32 |= (RBA_IOEXTCY327_DIAGMR_OL        |
                                              RBA_IOEXTCY327_DIAGMR_SCG_VALID |
                                              RBA_IOEXTCY327_DIAGMR_OL_VALID  );
                    }
                    SchM_Enter_rba_IoExtCy327_GlobalVariables();
                    /*To prevent the latching of both SCG and OL errors in case of Mrly is open in PSS system*/
                    *xMainRelay_u32 &= ~(RBA_IOEXTCY327_DIAGMR_OL | RBA_IOEXTCY327_DIAGMR_SCG|
                                         RBA_IOEXTCY327_DIAGMR_SCG_VALID | RBA_IOEXTCY327_DIAGMR_OL_VALID );
                    SchM_Exit_rba_IoExtCy327_GlobalVariables();
                }
            }
            /* set the finished flag  */
            xdiagMainRly_u32 |= (RBA_IOEXTCY327_DIAGMR_NEW | RBA_IOEXTCY327_DIAGMR_TSTFIN);
            /* clear T2 running */
            xdiagMainRly_u32  &= ~(RBA_IOEXTCY327_DIAGMR_T2_TSTRUN);
        }
    } /* if T2 finished */
    /*--------------------------------------------------------------------------------------------*/
    /* check if T1 sequence finished  (OL/SCG) (check again OL/SCG if MR_RSETMR=off , MRLY=off)         */
    /*--------------------------------------------------------------------------------------------*/
    else if(( xdiagMainRly_u32 & RBA_IOEXTCY327_DIAGMR_T1_TSTRUN ) == RBA_IOEXTCY327_DIAGMR_T1_TSTRUN)
    {
        SeqId_u8 = DevPb_cpcst->TI1Set_s.Id_cu8;
        if(Spi_GetSequenceResult(SeqId_u8) == SPI_SEQ_OK)
        {
            /* setup pointer to RX ram */
            xData_puo = DevPb_cpcst->TI1Set_s.Ch_cps->Rx_puo;
            /*------------Length of the TI1Set_s sequence------------------------ */
            rba_IoExtCy327_TI1Len_u16 = DevPb_cpcst->TI1Set_s.Ch_cps->NumData_u16;
            /*- Check if incomming data is valid ------------------------------------------------ */
            for (itr_u16 = 0 ; itr_u16 < rba_IoExtCy327_TI1Len_u16 ; itr_u16++ )
            {
                if ( (xData_puo[itr_u16] & RBA_IOEXTCY327_CHECK_BYTE_MASK) != RBA_IOEXTCY327_CHECK_BYTE_VALUE )
                {
                    stFaultCOM_ui    = RX_COMM_ERR_PRESENT;              /* set COM error       */
                    xdiagMainRly_u32 |= RBA_IOEXTCY327_DIAGMR_COM;
                }
            }
            /*- evaluate OL/SCG error ----------------------------------------------------------- */
            if (stFaultCOM_ui == RX_COMM_ERR_NOTPRESENT)                    /* check COM error      */
            {
                /* check if detection is still possible */
                if(( (xData_puo[RBA_IOEXTCY327_T1_IDX_RD_MR_OLSCG] & RBA_IOEXTCY327_MR_RSETMR_MSK ) ==
                     RBA_IOEXTCY327_BIT_NOT_SET) &&
                     ((xData_puo[RBA_IOEXTCY327_T1_IDX_RD_STATUS] & RBA_IOEXTCY327_STAT_ST_MSK) ==
                      RBA_IOEXTCY327_BIT_NOT_SET))
                {
                    /* check if OL/SCG error detected */
                    if ((xData_puo[RBA_IOEXTCY327_T1_IDX_RD_MR_OLSCG] & RBA_IOEXTCY327_MR_OLSCG_MSK) ==
                                                                              RBA_IOEXTCY327_MR_OLSCG_ERROR)
                    {
                        /*Check if distinction is requested*/
                        if(TRUE == isMrlyOLSCG_b )
                        {
                            xdiagMainRly_u32 |=  RBA_IOEXTCY327_DIAGMR_T2_TSTREQ ;
                        }
                        else
                        {
                            /*Distinction is not required Both SCG and OL Flags are set along with tested flags*/
                            xdiagMainRly_u32 |= (RBA_IOEXTCY327_DIAGMR_SCG | RBA_IOEXTCY327_DIAGMR_OL  );
                            xdiagMainRly_u32 |= (RBA_IOEXTCY327_DIAGMR_SCG_VALID | RBA_IOEXTCY327_DIAGMR_OL_VALID );
                        }
                    }
                    else
                    {
                        /* no error found */
                        xdiagMainRly_u32 |= (RBA_IOEXTCY327_DIAGMR_SCG_VALID |
                                             RBA_IOEXTCY327_DIAGMR_OL_VALID  |
                                             RBA_IOEXTCY327_DIAGMR_NEW       |
                                             RBA_IOEXTCY327_DIAGMR_TSTFIN     );
                    }
                }
                else
                {
                    /* set the finished flag and error indication*/
                    xdiagMainRly_u32 |= (RBA_IOEXTCY327_DIAGMR_NEW | RBA_IOEXTCY327_DIAGMR_TSTFIN );
                }
            }
            else
            {
                /* set the finished flag  */
                xdiagMainRly_u32 |= (RBA_IOEXTCY327_DIAGMR_NEW | RBA_IOEXTCY327_DIAGMR_TSTFIN);
            }
            /* clear T1 running */
            xdiagMainRly_u32  &= ~(RBA_IOEXTCY327_DIAGMR_T1_TSTRUN);
        }
    } /* if T1 finished */
    /*--------------------------------------------------------------------------------------------*/
    /* check if T0 sequence finished (SCB/OL/SCG)                                                 */
    /*--------------------------------------------------------------------------------------------*/
    else if(( xdiagMainRly_u32 & RBA_IOEXTCY327_DIAGMR_T0_TSTRUN ) == RBA_IOEXTCY327_DIAGMR_T0_TSTRUN)
    {
        SeqId_u8 = Dev_cps->TI0Set_s.Id_cu8;
        if(Spi_GetSequenceResult(SeqId_u8) == SPI_SEQ_OK)
        {
            /* setup pointer to RX ram */
            xData_puo = Dev_cps->TI0Set_s.Ch_cps->Rx_puo;
            /*- Check if incomming data is valid ------------------------------------------------ */
            for (itr_u16 = 0 ; itr_u16 < RBA_IOEXTCY327_TI0SET_LEN ; itr_u16++ )
            {
                if ( (xData_puo[itr_u16] & RBA_IOEXTCY327_CHECK_BYTE_MASK) != RBA_IOEXTCY327_CHECK_BYTE_VALUE )
                {
                    stFaultCOM_ui    = RX_COMM_ERR_PRESENT;                 /* set COM error    */
                    xdiagMainRly_u32 |= RBA_IOEXTCY327_DIAGMR_COM;
                }
            }
            if (stFaultCOM_ui == RX_COMM_ERR_NOTPRESENT)                        /* check COM error  */
            {
                /*- CHECK SCB error --------------------------------------------------------------*/
                /**TIOSet has two RD_MR commands in the sequence one for reading OL/SCG and one for SCB Errors.
                 * SCB error in RD_MR register is latched. So once the SCB error is read the SCB error will be
                 * erased. So to avoid loss of information of SCB Error we are reading both read commands RD_MR
                 * for SCB as well as RD_MR for OL/SCG */
                if ((xData_puo[RBA_IOEXTCY327_T0_IDX_RD_MR_SCB] &
                    RBA_IOEXTCY327_MR_SCB_MSK) == RBA_IOEXTCY327_MR_SCB_ERROR)
                {
                    xdiagMainRly_u32 |= RBA_IOEXTCY327_DIAGMR_SCB;
                }
                if ((xData_puo[RBA_IOEXTCY327_T0_IDX_RD_MR_OLSCG] &
                    RBA_IOEXTCY327_MR_SCB_MSK) == RBA_IOEXTCY327_MR_SCB_ERROR)
                {
                    xdiagMainRly_u32 |= RBA_IOEXTCY327_DIAGMR_SCB;
                }
                xdiagMainRly_u32 |= (RBA_IOEXTCY327_DIAGMR_NEW | RBA_IOEXTCY327_DIAGMR_SCB_VALID);

                /*- CHECK OL/SCG error -----------------------------------------------------------*/
                /* check if evaluation of OL/SCG error possible */
                if (((xData_puo[RBA_IOEXTCY327_T0_IDX_RD_STATUS] & RBA_IOEXTCY327_STAT_ST_MSK) ==
                      RBA_IOEXTCY327_BIT_NOT_SET) &&
                        ( (xData_puo[RBA_IOEXTCY327_T0_IDX_RD_MR_SCB ] & RBA_IOEXTCY327_MR_RSETMR_MSK ) ==
                            RBA_IOEXTCY327_BIT_NOT_SET))
                {
                    /* OL/SCG detection possible */
                    xDataORI_puo = Dev_cps->TI0Set_s.Ch_cps->Tx_puo;
                    /* check if the MRLY is switch on */
                    if ((xDataORI_puo[RBA_IOEXTCY327_T0_IDX_WR_STATUS_ORI] & RBA_IOEXTCY327_STAT_NL_MSK) ==
                                                                                RBA_IOEXTCY327_STAT_NL_SET)
                    {
                        /*------------MRLY switched OFF (NL = 1)                                                 */
                        /* check OL/SCG again in with T1 sequence (if MRLY=off,EIN=off)           */
                        xdiagMainRly_u32 |=  RBA_IOEXTCY327_DIAGMR_T1_TSTREQ ;
                    }
                    else
                    {
                        /*------------MRLY switched ON (NL = 0) -> pre/postdrive*/
                        /* check if OL or SCG error detected */
                      if(isMrlyOLSCG_b == TRUE)
                      {
                          if ((xData_puo[RBA_IOEXTCY327_T0_IDX_RD_MR_OLSCG] & RBA_IOEXTCY327_MR_OLSCG_MSK) ==
                                                                                 RBA_IOEXTCY327_MR_OLSCG_ERROR)
                           {
                               /* Distinction between OL and SCG is allowed allowed */
                               /* MRLY switched on (NL = 0)                                          */
                               /* distinction OL/SCG with T2 sequence                                */
                              xdiagMainRly_u32 |= RBA_IOEXTCY327_DIAGMR_T2_TSTREQ ;
                           }
                           else
                           {
                              xdiagMainRly_u32  |= (RBA_IOEXTCY327_DIAGMR_SCG_VALID | RBA_IOEXTCY327_DIAGMR_OL_VALID|
                                                    RBA_IOEXTCY327_DIAGMR_NEW | RBA_IOEXTCY327_DIAGMR_TSTFIN  );
                           }
                      }
                      else
                      {
                         if ((xData_puo[RBA_IOEXTCY327_T0_IDX_RD_MR_OLSCG] & RBA_IOEXTCY327_MR_OLSCG_MSK) ==
                                                                                 RBA_IOEXTCY327_MR_OLSCG_ERROR)
                          {
                               /* NO distinction between OL and SCG because the MR_PD is not allowed */
                               /* --> set OL/SCG error bits simultaneously                      */
                             xdiagMainRly_u32 |= (RBA_IOEXTCY327_DIAGMR_SCG | RBA_IOEXTCY327_DIAGMR_OL  );
                          }
                          xdiagMainRly_u32 |= (RBA_IOEXTCY327_DIAGMR_SCG_VALID | RBA_IOEXTCY327_DIAGMR_OL_VALID );
                          xdiagMainRly_u32     |= (RBA_IOEXTCY327_DIAGMR_NEW | RBA_IOEXTCY327_DIAGMR_TSTFIN );
                      }
                    }
                }
                else
                {
                    /* no OL/SCG possible -> set finished flag */
                    xdiagMainRly_u32 |= (RBA_IOEXTCY327_DIAGMR_NEW | RBA_IOEXTCY327_DIAGMR_TSTFIN);
                }
            }
            else
            {
                /* set the finished flag  */
                xdiagMainRly_u32 |= (RBA_IOEXTCY327_DIAGMR_NEW | RBA_IOEXTCY327_DIAGMR_TSTFIN);
            }

            /* clear T0 running flags, error bits and valid flags */
            xdiagMainRly_u32  &= ~(RBA_IOEXTCY327_DIAGMR_T0_TSTRUN);
        }

    } /* if T0 finished */

    else
    {
        /* Satisfy MISRA check                                                                    */
    }

    /*--------------------------------------------------------------------------------------------*/
    /* check if T2 testimpulse sequence requested (set by T1 sequence evaluation)                 */
    /* (used only for MRLY=off and EIN=off to detect OL/SCG and error found during T1             */
    /* sequence is completely setup by configuration                                              */
    /*--------------------------------------------------------------------------------------------*/
    if((xdiagMainRly_u32 & RBA_IOEXTCY327_DIAGMR_T2_TSTREQ) == RBA_IOEXTCY327_DIAGMR_T2_TSTREQ)
    {
        /* get original value of status register from Power set sequence */
        xDataORI_puo = DevPb_cpcst->PWRSet_s.Ch_cps->Tx_puo;
        xMrReg_u16    = (uint16) xDataORI_puo[RBA_IOEXTCY327_WP_IDX_WR_STATUS];
        xData_puo    = DevPb_cpcst->TI2Set_s.Ch_cps->Tx_puo;
        xData_puo[RBA_IOEXTCY327_T2_IDX_WR_STATUS_OFF]= xMrReg_u16 |  RBA_IOEXTCY327_STAT_NL_MSK; /*1 = OFF */
        xData_puo[RBA_IOEXTCY327_T2_IDX_WR_STATUS_ORI]= xMrReg_u16;                         /*original*/
        SeqId_u8 = DevPb_cpcst->TI2Set_s.Id_cu8;
        /* check if sequence is free */
        if(Spi_GetSequenceResult(SeqId_u8) == SPI_SEQ_OK)
        {
            /* start the sequences */
            if (Spi_RbTransmit(SeqId_u8) != E_OK)
            {
                /* SPI sequence not accepted    */
                xdiagMainRly_u32 |= (RBA_IOEXTCY327_DIAGMR_NEW  ); /* set error flag         */
                xdiagMainRly_u32 |= RBA_IOEXTCY327_DIAGMR_COM;
            }
            else
            {
                /* SPI sequence accepted    */
                xdiagMainRly_u32 |= RBA_IOEXTCY327_DIAGMR_T2_TSTRUN;              /* set running flag       */
                xdiagMainRly_u32 &= ~( RBA_IOEXTCY327_DIAGMR_T2_TSTREQ );        /* clear request flag     */
            }
        }
    } /* if T2 requested */
    /*--------------------------------------------------------------------------------------------*/
    /* check if T1 testimpulse sequence requested (set by TO sequence evaluation)                 */
    /* (used only for MRLY=off and EIN=off to detect OL/SCG                                       */
    /* sequence is completely setup by configuration                                              */
    /*--------------------------------------------------------------------------------------------*/
    else if((xdiagMainRly_u32 & RBA_IOEXTCY327_DIAGMR_T1_TSTREQ) == RBA_IOEXTCY327_DIAGMR_T1_TSTREQ)
    {
        /* get original value of status register from Power set sequence */
        xDataORI_puo = DevPb_cpcst->PWRSet_s.Ch_cps->Tx_puo;
        xMrReg_u16    = (uint16)xDataORI_puo[RBA_IOEXTCY327_WP_IDX_WR_STATUS];
        xData_puo    = DevPb_cpcst->TI1Set_s.Ch_cps->Tx_puo;
        xData_puo[RBA_IOEXTCY327_T1_IDX_WR_STATUS_OFF]= xMrReg_u16 |  RBA_IOEXTCY327_STAT_NL_MSK; /*1 = OFF */
        xData_puo[RBA_IOEXTCY327_T1_IDX_WR_STATUS_ORI]= xMrReg_u16;                         /*original*/
        /* check if sequence is free */
        SeqId_u8 = DevPb_cpcst->TI1Set_s.Id_cu8;
        /* check if sequence is transmitted successfully*/
        if(Spi_GetSequenceResult(SeqId_u8) == SPI_SEQ_OK)
        {
            /* start the sequences */
            if (Spi_RbTransmit(SeqId_u8) != E_OK)
            {
                /* SPI sequence not accepted    */
                xdiagMainRly_u32 |= ( RBA_IOEXTCY327_DIAGMR_NEW  );                 /* set error flag         */
               /* SPI sequence not accepted    */
               xdiagMainRly_u32 |= RBA_IOEXTCY327_DIAGMR_COM;                   /* set error flag          */
            }
            else
            {
                /* SPI sequence accepted    */
                xdiagMainRly_u32 |= RBA_IOEXTCY327_DIAGMR_T1_TSTRUN;              /* set running flag       */
                xdiagMainRly_u32 &= ~(RBA_IOEXTCY327_DIAGMR_T1_TSTREQ );         /* clear request flag     */
            }
        }
    } /* if T1 requested */
    /*--------------------------------------------------------------------------------------------*/
    /* check if T0 testimpulse sequence requested                                                 */
    /*--------------------------------------------------------------------------------------------*/
    else if( ( (*xMainRelay_u32 & RBA_IOEXTCY327_DIAGMR_T0_TSTREQ) == RBA_IOEXTCY327_DIAGMR_T0_TSTREQ))
    {
        if((Spi_GetSequenceResult(Dev_cps->TI0Set_s.Id_cu8) == SPI_SEQ_OK))
        {
            if(isPermSply_b == FALSE)
            {
              xDataRP_puo = Dev_cps->PWRGet_s.Ch_cps->Rx_puo;
              /*Check if Main relay was turned ON */
              if ( ( (xDataRP_puo[RBA_IOEXTCY327_RP_IDX_RD_MR] & RBA_IOEXTCY327_MR_RSETMR_MSK ) ==
                      RBA_IOEXTCY327_BIT_NOT_SET) &&
                   ((xDataRP_puo[RBA_IOEXTCY327_RP_IDX_RD_STATUS] & RBA_IOEXTCY327_STAT_ST_MSK) ==
                      RBA_IOEXTCY327_BIT_NOT_SET))
              {
                  xTestImpulseT0Flg_b = TRUE;
              }
              else
              {
                /* clear T0 running flags, error bits and valid flags */
                  xdiagMainRly_u32  &= ~(RBA_IOEXTCY327_DIAGMR_T0_TSTRUN |
                                         RBA_IOEXTCY327_DIAGMR_SCB       |
                                         RBA_IOEXTCY327_DIAGMR_SCG       |
                                         RBA_IOEXTCY327_DIAGMR_OL        |
                                         RBA_IOEXTCY327_DIAGMR_SCB_VALID |
                                         RBA_IOEXTCY327_DIAGMR_SCG_VALID |
                                         RBA_IOEXTCY327_DIAGMR_OL_VALID   );
                /* keinen Testimpuls absetzen und "ungultig" melden */
                  xdiagMainRly_u32 |=  (RBA_IOEXTCY327_DIAGMR_NEW);
              }
          }
          else
          {
            xTestImpulseT0Flg_b = TRUE;
          }
          if(xTestImpulseT0Flg_b == TRUE)
          {
            xTestImpulseT0Flg_b = FALSE;
            /* until the running flag is set, then the PWRSet will be locked to avoid changes in
            original valuies which are copied from these sequence                              */
            xdiagMainRly_u32 |= RBA_IOEXTCY327_DIAGMR_T0_TSTRUN;                  /* set running flag       */
            /* get original value of status register from Power set sequence */
            xDataORI_puo =  DevPb_cpcst->PWRSet_s.Ch_cps->Tx_puo;
            xMrReg_u16    = (uint16)xDataORI_puo[RBA_IOEXTCY327_WP_IDX_WR_STATUS];
            /* MISRA RULE 37 VIOLATION: bitwise operation on unsigned data  */
            xData_puo    = Dev_cps->TI0Set_s.Ch_cps->Tx_puo;
            xData_puo[RBA_IOEXTCY327_T0_IDX_WR_STATUS_OFF] = xMrReg_u16 |  RBA_IOEXTCY327_STAT_NL_MSK; /*1 = OFF*/
            xData_puo[RBA_IOEXTCY327_T0_IDX_WR_STATUS_ON] = xMrReg_u16 &
                                        ((Spi_DataType)(~((Spi_DataType)RBA_IOEXTCY327_STAT_NL_MSK))); /*0 = ON  */
            xData_puo[RBA_IOEXTCY327_T0_IDX_WR_STATUS_ORI] = xMrReg_u16;                         /*original*/
            /* start the sequences */
            if(Spi_RbTransmit(Dev_cps->TI0Set_s.Id_cu8) != E_OK)
            {
                /* SPI sequence not accepted    */
                xdiagMainRly_u32 |= ( RBA_IOEXTCY327_DIAGMR_COM | RBA_IOEXTCY327_DIAGMR_NEW ); /* set error flag  */
                xdiagMainRly_u32 &= ~RBA_IOEXTCY327_DIAGMR_T0_TSTRUN;          /* clear T0 running flag      */
            }
            else
            {
                /* SPI sequence accepted    */
                /* clear request flag */
                xdiagMainRly_u32 &= ~RBA_IOEXTCY327_DIAGMR_T0_TSTREQ;
            }
          }
        }
        else
        {
            /* SPI sequence not accepted    */
            xdiagMainRly_u32 |= RBA_IOEXTCY327_DIAGMR_COM;                   /* set error flag          */
            /* unlock the set sequence if start of testimpulse sequence failed */
            xdiagMainRly_u32 &= ~RBA_IOEXTCY327_DIAGMR_T0_TSTRUN;            /* clear running flag      */
            /* Set the New data Available flag */
            xdiagMainRly_u32 |=  (RBA_IOEXTCY327_DIAGMR_NEW);               /*Set New data available flag*/
        }
    } /* if T0 requested */
    /*--------------------------------------------------------------------------------------------*/
    /* else (no action)                                                                           */
    /*--------------------------------------------------------------------------------------------*/
    else
    {

    }
    SchM_Enter_rba_IoExtCy327_GlobalVariables();
    *xMainRelay_u32 &= ~(RBA_IOEXTCY327_DIAGMR_TSTPLSS);
    *xMainRelay_u32 |= xdiagMainRly_u32 ;
    SchM_Exit_rba_IoExtCy327_GlobalVariables();

}

#define  RBA_IOEXTCY327_STOP_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H
#endif //#if (RBA_IOEXTCY327_CFG_MRLY_DIAG_MODULE_ACTIVE == STD_ON )
#endif //#if (RBA_IOEXTCY327_CFG_MODULE_ACTIVE == STD_ON)

//! @}
