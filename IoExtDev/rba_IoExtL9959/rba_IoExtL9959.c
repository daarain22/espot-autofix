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
 *************************************************************************
</RBHead>*/

/*
***********************************************************************************************************************
* Includes
***********************************************************************************************************************
*/
#include "rba_IoExtL9959.h"

#if (RBA_IOEXTL9959_CFG_MODULE_ACTIVE == STD_ON)

# include "rba_IoExtL9959_Prv.h"
# include "rba_IoExtL9959_PBcfg.h"
# include "rba_IoExtL9959_Cfg_SchM.h"

/*
***********************************************************************************************************************
* Code
***********************************************************************************************************************
*/
/*
 **********************************************************************************************************************
 * L9959_Proc_2ms
 *
 * fast cyclic call of state machine
 * If an error is diagnosed, the chip is disabled internally. For the chip to restart the disable
 * line of chip needs to be toggled.
 *
 **********************************************************************************************************************
*/
# define  RBA_IOEXTL9959_START_SEC_CODE_FAST
# include RBA_IOEXTL9959_MEMMAP_H

void rba_IoExtL9959_Proc_2ms(void)
{
    uint8_least cntrSig_qu8;                // loop counter
    uint8_least idxDevice_qu8;              // index extracted out of post build structure to hit the correct device

    rba_IoExtL9959_States_ten state_en;

    if(NULL_PTR != rba_IoExtL9959_Prv_PbConfig_pcst)
    {
        // Loop over all signals
       for (cntrSig_qu8 = 0; cntrSig_qu8 < (uint8_least)RBA_IOEXTL9959_MAXNUM_HBRSIGS; cntrSig_qu8++)
       {
           /* Device index */
           idxDevice_qu8 = rba_IoExtL9959_Prv_PbConfig_pcst->SignalTable_cpcu8[cntrSig_qu8];

           if(rba_IoExtL9959_DummyDevice != idxDevice_qu8)
           {
               state_en = rba_IoExtL9959_Device_ast[idxDevice_qu8].state_en;

               if((rba_IoExtL9959_Endisr_Req_e == state_en)
               || (rba_IoExtL9959_Endisr_Run_e == state_en))
               {    // Ignore of return, because if we miss the queue entry we try next 1ms task, if still needed.
                    //   The ENDISR will take 2ms instead of 1ms, but 2ms is as good as the Mx17 implementation
                    if(E_OK == rba_IoExtL9959_SetQueueEntry((uint32)idxDevice_qu8,
                            rba_IoExtL9959_QueueEntry_Run_EnDisr_e))
                    {
                       rba_IoExtL9959_StateMachine((uint32)idxDevice_qu8);
                    }
                    else
                    {
# if(RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
                        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                                               RBA_IOEXTL9959_INSTANCE_ID,
                                               RBA_IOEXTL9959_SERVICE_ID_PROC_2MS,
                                               RBA_IOEXTL9959_E_SET_Q_ENTRY);
# endif
                    }
               }
           }
        }
    }
}
# define  RBA_IOEXTL9959_STOP_SEC_CODE_FAST
# include RBA_IOEXTL9959_MEMMAP_H

# define  RBA_IOEXTL9959_START_SEC_CODE
# include RBA_IOEXTL9959_MEMMAP_H
/*
 *********************************************************************************************************************
 * 10ms processes
 *********************************************************************************************************************
*/
void rba_IoExtL9959_Proc_10ms(void)
{
    Std_ReturnType  temp_uo = E_NOT_OK;
    uint8_least cntrSig_qu8;                // loop counter
    uint8_least idxDevPreComp_qu8;
    uint8_least idxDevice_qu8;              // index extracted out of post build structure to hit the correct device

    if(NULL_PTR != rba_IoExtL9959_Prv_PbConfig_pcst)
    {
        for (cntrSig_qu8 = 0; cntrSig_qu8 < (uint8_least)RBA_IOEXTL9959_MAXNUM_HBRSIGS; cntrSig_qu8++)
        {
            idxDevice_qu8 = rba_IoExtL9959_Prv_PbConfig_pcst->SignalTable_cpcu8[cntrSig_qu8];

            idxDevPreComp_qu8 = rba_IoExtL9959_Prv_PbConfig_pcst->Device_cpcst[idxDevice_qu8].idxDevPreComp_cu8;

            if(rba_IoExtL9959_DummyDevice != idxDevice_qu8)
            {
                /* Check for Switch off counter enabled */
                if ((rba_IoExtL9959_Device_ast[idxDevice_qu8].state_en == rba_IoExtL9959_Switch_Off_ActDeb_e) ||
                    (rba_IoExtL9959_Device_ast[idxDevice_qu8].state_en == rba_IoExtL9959_Switch_Off_ActDeb_Rest_e))
                {
                    SchM_Enter_rba_IoExtL9959_GlobalVariables();
                    if(TRUE == rba_IoExtL9959_DiagOL_ast[idxDevice_qu8].isSwOffTaskCounterEnabled_b)
                    {// Increment SwOff counter if active
                        if(    rba_IoExtL9959_DiagOL_ast[idxDevice_qu8].cntrSwOffTask_u16
                            <= rba_IoExtL9959_DiagOL_ast[idxDevice_qu8].nrMaxSwOffTask_u16)
                        {
                            rba_IoExtL9959_DiagOL_ast[idxDevice_qu8].cntrSwOffTask_u16++;
                        }
                    }
                    SchM_Exit_rba_IoExtL9959_GlobalVariables();
                }

                switch ( rba_IoExtL9959_Device_ast[idxDevice_qu8].state_en )
                {
                    case rba_IoExtL9959_Switch_On_e:
                    case rba_IoExtL9959_Switch_Off_e:
                    case rba_IoExtL9959_Switch_Off_ActDeb_e:
                    case rba_IoExtL9959_Switch_Off_ActDeb_Rest_e:
                    {
                      rba_IoExtL9959_EvalDia((uint32)idxDevice_qu8);     // Cyclic Rx handling

                      /* New tested flag concept */
                      (void)rba_IoExtLib_TstdFlg_MeasurementEnd( rba_IoExtLib_Dev_L9959, (uint16)idxDevice_qu8 );

                      /* Transmit SPI command to read the register */
                      temp_uo = Spi_RbTransmit(rba_IoExtL9959_Prv_PbConfig_pcst->
                                Spi_cpcst->ReadDiaSeq_cacst[idxDevPreComp_qu8].idSequence_cuo); //Cyclic Tx handling

                      if(E_OK != temp_uo)
                      {   // Read Diag-register
# if(RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
                            (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                                                   RBA_IOEXTL9959_INSTANCE_ID,
                                                   RBA_IOEXTL9959_SERVICE_ID_PROC_10MS,
                                                   RBA_IOEXTL9959_E_SPI_TX);
# endif
                      }

                      if ((rba_IoExtL9959_Device_ast[idxDevice_qu8].state_en == rba_IoExtL9959_Switch_Off_ActDeb_Rest_e)
                          || (rba_IoExtL9959_Device_ast[idxDevice_qu8].state_en == rba_IoExtL9959_Switch_Off_ActDeb_e))
                      {
                          SchM_Enter_rba_IoExtL9959_GlobalVariables();
                          if(rba_IoExtL9959_DiagOL_ast[idxDevice_qu8].nrMaxSwOffTask_u16
                            < rba_IoExtL9959_DiagOL_ast[idxDevice_qu8].cntrSwOffTask_u16)
                          {
                             rba_IoExtL9959_DiagOL_ast[idxDevice_qu8].nrMaxSwOffTask_u16 = RBA_IOEXTL9959_SWOFFOLHWTIME;
                              rba_IoExtL9959_Device_ast[idxDevice_qu8].state_en = rba_IoExtL9959_Switch_Off_e;
                          }
                          SchM_Exit_rba_IoExtL9959_GlobalVariables();
                        }
                    }
                    break;
                    case rba_IoExtL9959_Tstpls_Req_e:
                    {
                      /* Assign priority for test pulse request */
                      SchM_Enter_rba_IoExtL9959_GlobalVariables();
                      if (rba_IoExtL9959_idxTestPulsePrio[idxDevice_qu8] < 255)
                      {
                          rba_IoExtL9959_idxTestPulsePrio[idxDevice_qu8]++;
                      }
                      SchM_Exit_rba_IoExtL9959_GlobalVariables();

                      // Start Test pulse in the next 10ms task after request API was triggered
                      if(E_OK == rba_IoExtL9959_SetQueueEntry((uint32)idxDevice_qu8, rba_IoExtL9959_QueueEntry_10ms_e) )
                      {
                          rba_IoExtL9959_StateMachine((uint32)idxDevice_qu8); // Testpulse handling
                      }
                    }
                    break;
                    case rba_IoExtL9959_Tstpls_FW_Low_2_e:
                    case rba_IoExtL9959_Tstpls_Analysis_e:
                    {
                          (void)rba_IoExtL9959_SetQueueEntry((uint32)idxDevice_qu8, rba_IoExtL9959_QueueEntry_10ms_e);
                          rba_IoExtL9959_StateMachine((uint32)idxDevice_qu8);
                    }
                    break;
                    case rba_IoExtL9959_Endisr_End_e:
                    {
                        rba_IoExtL9959_Device_ast[(uint32)idxDevice_qu8].state_en = rba_IoExtL9959_Switch_On_e;
                    }
                    break;
                    default:
                    break;
                }
            }
        }
    }
}
# define  RBA_IOEXTL9959_STOP_SEC_CODE
# include RBA_IOEXTL9959_MEMMAP_H

#endif

