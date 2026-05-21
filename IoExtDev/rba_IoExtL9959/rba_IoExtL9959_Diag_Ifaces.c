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
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/
#include "rba_IoExtL9959.h"

#if (RBA_IOEXTL9959_CFG_MODULE_ACTIVE == STD_ON)

# include "rba_IoExtL9959_Prv.h"
# include "rba_IoExtL9959_Cfg_SchM.h"

/*
**********************************************************************************************************************
* Constants
**********************************************************************************************************************
*/
# if (RBA_IOEXTL9959_CFG_DIAG_API == STD_ON)
# define  RBA_IOEXTL9959_START_SEC_CONST_UNSPECIFIED
# include RBA_IOEXTL9959_MEMMAP_H
const rba_IoDiagHbr_DeviceInterface_tst rba_IoExtL9959_DiagInterface_cst =
{
    &rba_IoExtL9959_GetDiagInfo,
    &rba_IoExtL9959_ReqTstPulse,
    &rba_IoExtL9959_ReqSwtOffMode_Diag,
    &rba_IoExtL9959_StSwtOffModeDiag
};
# define  RBA_IOEXTL9959_STOP_SEC_CONST_UNSPECIFIED
# include RBA_IOEXTL9959_MEMMAP_H

/*
***********************************************************************************************************************
* Code
***********************************************************************************************************************
*/
/*
 **********************************************************************************************************************
 * \rba_IoExtL9959_GetDiagInfo
 * \brief This function is used to read the diagonsic information of the H-Bridge.
 *
 * It indicates the error status, tested status and the test-pulse status both during the normal
 * mode and the test-pulse mode. The result pointer information is bit-coded and once the information is
 * read through this interface the internal buffers of the device driver holding the information are
 * cleared. If there is a requirement to clear the error info status inside HWE then call this
 * function and discard the return value.
 *
 * \param[in]       idSignal_u16    Signal identifier on the device driver layer.
 * \param[in]       stDiagMode_en   Mode of request.
 * \param[in,out]   stDiagInfo_pu32 Result pointer .
 *
 * \retval E_OK     Result pointer contains a    valid value.
 * \retval E_NOT_OK Result pointer contains an invalid value.
 *
 * stDiagInfo_pu32:
 *                                                          COM Error
 *                new error or test pulse state change      | CurrRed
 *                | Test Pulse                              | | CurrLim
 *                | Finished since last call                | | | UV
 *                | | Running                               | | | | OT
 *                | | | Requested                           | | | | | OL
 *                | | | | Aborted                           | | | | | | SCL
 *                | | | | |                                 | | | | | | |
 *                | | | | |                                 | | | | | | | SCG - OUT2
 *                | | | | |   Switch Off mode Diagnosis     | | | | | | | | SCB - OUT2
 *                | | | | |   Requested                     | | | | | | | | | SCG - OUT1
 *                | | | | |   | Aborted                     | | | | | | | | | | SCB - OUT1
 *                | | | | |   | |                           | | | | | | | | | | |
 *                | | | | |   | |                           | | | | | | | | | | |
 *                | | | | |   | |   TestedFlags             | | | | | | | | | | |
 *                | | | | |   | |   OT                      | | | | | | | | | | |
 *                | | | | |   | |   | OL                    | | | | | | | | | | |
 *                | | | | |   | |   | | SCL                 | | | | | | | | | | |
 *                | | | | |   | |   | | | SCG2              | | | | | | | | | | |
 *                | | | | |   | |   | | | | SCB2            | | | | | | | | | | |
 *                | | | | |   | |   | | | | | SCG1          | | | | | | | | | | |
 *                | | | | |   | |   | | | | | | SCB1        | | | | | | | | | | |
 *                | | | | |   | |   | | | | | | |           | | | | | | | | | | |
 *                V V V V V   V V   V V V V V V V           V V V V V V V V V V V
 *               +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 * Retval_u32    |N| | | | |0| | |0| | | | | | | |0|0|0|0|0| | | | | | | | | | | | valReturn
 *               +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 *               |       |       |       |       |       |       |       |       |
 *               3130292827262524....                          ...7 6 5 4 3 2 1 0
 **********************************************************************************************************************
 */
# define  RBA_IOEXTL9959_START_SEC_CODE
# include RBA_IOEXTL9959_MEMMAP_H
Std_ReturnType rba_IoExtL9959_GetDiagInfo(rba_IoDiagHbr_idSignal_tu16 idSignal_u16,
                                          rba_IoDiagHbr_DeviceDiagMode_ten stDiagMode_en,
                                          uint32 *stDiagInfo_pu32)
{
    Std_ReturnType retval_uo = E_NOT_OK;
    boolean isQueueEntryTriggered_b = FALSE;
    uint16 ErrorFlags_u16;
    uint8_least idxDevice_qu8;
    uint8 TestedFlags_u8;
    uint8 TestPulseFlags_u8;

    if (NULL_PTR == rba_IoExtL9959_Prv_PbConfig_pcst)
    {/* PbConfig struct not initialized                                                                             */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_GETDIAGINFO,
                               RBA_IOEXTL9959_E_NO_INIT);
# endif
    }
    else if ( RBA_IOEXTL9959_MAXNUM_HBRSIGS <= idSignal_u16)
    {/* Wrong 1st parameter "signal ID" out of range */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_GETDIAGINFO,
                               RBA_IOEXTL9959_E_1ST_PARAM);
# endif
    }
    else if ( rba_IoExtL9959_DummyDevice == rba_IoExtL9959_Prv_PbConfig_pcst->SignalTable_cpcu8[idSignal_u16])
    {/* Wrong 1st parameter "signal ID" */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_GETDIAGINFO,
                               RBA_IOEXTL9959_E_1ST_PARAM);
# endif
    }
    else if (    (rba_IoDiagHbr_stTestPulseDiag_e != stDiagMode_en)
              && (rba_IoDiagHbr_stNormDiag_e      != stDiagMode_en))
    {/* Wrong 2nd parameter "caller mode" */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_GETDIAGINFO,
                               RBA_IOEXTL9959_E_2ND_PARAM);
# endif
    }
    else if ( NULL_PTR == stDiagInfo_pu32)
    {/* Wrong 3rd parameter */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_GETDIAGINFO,
                               RBA_IOEXTL9959_E_3RD_PARAM);
# endif
    }
    else
    { /* PbConfig struct initialized                                                                                */
      /* Parameter ok => Lets go!                                                                                   */
        retval_uo = E_OK;

        idxDevice_qu8 = rba_IoExtL9959_Prv_PbConfig_pcst->SignalTable_cpcu8[idSignal_u16];

        /*Multicore handling needed because of reading cyclic written values in this asynchronous API */
        SchM_Enter_rba_IoExtL9959_GlobalVariables();
        if(rba_IoDiagHbr_stTestPulseDiag_e == stDiagMode_en)
        {/*Test pulse result requested */
            /* copy test pulse diag data to return val. */
            *stDiagInfo_pu32 = rba_IoExtL9959_TestPulse_ast[idxDevice_qu8].dataTestPulseResult_u32;
            rba_IoExtL9959_TestPulse_ast[idxDevice_qu8].dataTestPulseResult_u32 = 0;
        }
        else
        {/* cyclic test result requested */
            /* Copy Chip error */
            TestedFlags_u8 = rba_IoExtL9959_Diag_ast[idxDevice_qu8].TestedFlags_u8 & RBA_IOEXTL9959_TESTEDFLAG_VAL;
            ErrorFlags_u16 = rba_IoExtL9959_Diag_ast[idxDevice_qu8].ErrorFlags_u16;

            *stDiagInfo_pu32  =  (uint32)(ErrorFlags_u16 & RBA_IOEXTL9959_ERR_VAL);
            *stDiagInfo_pu32 |= ((uint32)(ErrorFlags_u16 & RBA_IOEXTL9959_ERR_NEW_VAL)) << RBA_IOEXTL9959_ERR_NEW_SHIFT;
            *stDiagInfo_pu32 |=  ((uint32)TestedFlags_u8 << (uint32)RBA_IOEXTL9959_TESTEDFLAG_SHIFT);

            /* New tested flags concept */
            rba_IoExtL9959_Diag_ast[idxDevice_qu8].ErrorFlags_u16 = 0;
            rba_IoExtL9959_Diag_ast[idxDevice_qu8].TestedFlags_u8 = 0;

            isQueueEntryTriggered_b = TRUE;
        }
        /* copy status of Test pulse from Chipflags_u8 */
        TestPulseFlags_u8 = rba_IoExtL9959_Diag_ast[idxDevice_qu8].TestPulseFlags_u8;
        /* Test pulse flags correspond to swtoff diag and test pulse status */
        *stDiagInfo_pu32 |=
                ((uint32)(TestPulseFlags_u8 & RBA_IOEXTL9959_DIAGFLAG_MASK) << RBA_IOEXTL9959_DIAGFLAG_SHIFT);
        rba_IoExtL9959_Diag_ast[idxDevice_qu8].TestPulseFlags_u8 = 0;
        SchM_Exit_rba_IoExtL9959_GlobalVariables();

        if(TRUE == isQueueEntryTriggered_b)
        {
            if((*stDiagInfo_pu32 & RBA_IOEXTL9959_OL_TEST_ERRFLAG) == RBA_IOEXTL9959_OL_TEST_ERRFLAG)
            {// check whethrer OL was testable set by Ppty
                if(E_OK == rba_IoExtL9959_SetQueueEntry((uint32)idxDevice_qu8, rba_IoExtL9959_QueueEntry_GetError_e))
                {/*Resetting of "switchOff" variable only makes sense in switch off mode.
                   But to simplify code always reset OL no matter if in switch on or off state*/
                   rba_IoExtL9959_DiagOL_ast[idxDevice_qu8].hasSwOffErrorDetected_b = FALSE;
                   rba_IoExtL9959_StateMachine((uint32)idxDevice_qu8);
                }
                else
                {
# if(RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
                    (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                                           RBA_IOEXTL9959_INSTANCE_ID,
                                           RBA_IOEXTL9959_SERVICE_ID_GETDIAGINFO,
                                           RBA_IOEXTL9959_E_SET_Q_ENTRY);
# endif
                }
            }
        }
    }
    return retval_uo;
}

/*
 **********************************************************************************************************************
 * \rba_IoExtL9959_ReqSwtOffMode_Diag
 * \brief This function is used to start the switch off test.
 *
 * \param[in]       idSignal_u16    Signal identifier on the device driver layer.
 *
 * \retval E_OK     Successful adding of the request "start-switch-off test" into the state machine queue.
 * \retval E_NOT_OK Failed adding.
 **********************************************************************************************************************
 */
Std_ReturnType rba_IoExtL9959_ReqSwtOffMode_Diag(rba_IoDiagHbr_idSignal_tu16 idSignal_u16)
{
    Std_ReturnType retval_uo = E_NOT_OK;
    uint8_least idxDevice_qu8;

    if (NULL_PTR == rba_IoExtL9959_Prv_PbConfig_pcst)
    {/* PbConfig struct not initialized                                                                             */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_REQSWTOFFDIAG,
                               RBA_IOEXTL9959_E_NO_INIT);
# endif
    }
    else if ( RBA_IOEXTL9959_MAXNUM_HBRSIGS <= idSignal_u16)
    {/* Wrong 1st parameter "signal ID" out of range */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_REQSWTOFFDIAG,
                               RBA_IOEXTL9959_E_1ST_PARAM);
# endif
    }
    else if ( rba_IoExtL9959_DummyDevice == rba_IoExtL9959_Prv_PbConfig_pcst->SignalTable_cpcu8[idSignal_u16])
    {/* Wrong 1st parameter "signal ID" */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_REQSWTOFFDIAG,
                               RBA_IOEXTL9959_E_1ST_PARAM);
# endif
    }
    else
    { /* PbConfig struct initialized                                                                                */
      /* Parameter ok => Lets go!                                                                                   */
        retval_uo = rba_IoExtL9959_SwitchOff(idSignal_u16, RBA_IOEXTL9959_NORMMODE);

        if(E_OK == retval_uo)
        {
            idxDevice_qu8 = rba_IoExtL9959_Prv_PbConfig_pcst->SignalTable_cpcu8[idSignal_u16];

            /*Multicore handling needed because asynchronous API calls on two different bit operation possible*/
            SchM_Enter_rba_IoExtL9959_GlobalVariables();
            rba_IoExtL9959_Diag_ast[idxDevice_qu8].TestPulseFlags_u8 &= (uint8)~(RBA_IOEXTL9959_DIAGFLAG_SWOFFDIAG_ABB);
            rba_IoExtL9959_Diag_ast[idxDevice_qu8].TestPulseFlags_u8 |= (uint8) (RBA_IOEXTL9959_DIAGFLAG_SWOFFDIAG_REQ
                                                                               | RBA_IOEXTL9959_DIAGFLAG_NEW);
            SchM_Exit_rba_IoExtL9959_GlobalVariables();
        }
    }
    return retval_uo;
}

/*
 **********************************************************************************************************************
 * \rba_IoExtL9959_ReqTstPulse
 * \brief This function starts the test pulse.
 *
 * \param[in]   idSignal_u16    Signal identifier on the device driver layer.
 *
 * \retval E_OK     Successful adding of request "test pulse" to the state machine queue.
 * \retval E_NOT_OK Failed adding.
 **********************************************************************************************************************
 */
Std_ReturnType rba_IoExtL9959_ReqTstPulse(rba_IoDiagHbr_idSignal_tu16 idSignal_u16)
{
    Std_ReturnType retval_uo = E_NOT_OK;
    rba_IoExtL9959_States_ten state_en;
    uint8_least idxDevice_qu8;

    if (NULL_PTR == rba_IoExtL9959_Prv_PbConfig_pcst)
    {/* PbConfig struct not initialized                                                                             */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_REQTSTPULSE,
                               RBA_IOEXTL9959_E_NO_INIT);
# endif
    }
    else if ( RBA_IOEXTL9959_MAXNUM_HBRSIGS <= idSignal_u16)
    {/* Wrong 1st parameter "signal ID" out of range */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_REQTSTPULSE,
                               RBA_IOEXTL9959_E_1ST_PARAM);
# endif
    }
    else if ( rba_IoExtL9959_DummyDevice == rba_IoExtL9959_Prv_PbConfig_pcst->SignalTable_cpcu8[idSignal_u16])
    {/* Wrong 1st parameter "signal ID" */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_REQTSTPULSE,
                               RBA_IOEXTL9959_E_1ST_PARAM);
# endif
    }
    else
    { /* PbConfig struct initialized                                                                                */
      /* Parameter ok => Lets go!                                                                                   */
        idxDevice_qu8 = rba_IoExtL9959_Prv_PbConfig_pcst->SignalTable_cpcu8[idSignal_u16];
        state_en = rba_IoExtL9959_Device_ast[idxDevice_qu8].state_en;

        if(    (rba_IoExtL9959_Switch_On_e              == state_en)
            || (rba_IoExtL9959_Switch_Off_ActDeb_e      == state_en)
            || (rba_IoExtL9959_Switch_Off_ActDeb_Rest_e == state_en)
            || (rba_IoExtL9959_Switch_Off_e             == state_en)
            || (rba_IoExtL9959_Switch_Off_OL_e          == state_en)
            || (rba_IoExtL9959_Endisr_Req_e             == state_en)
            || (rba_IoExtL9959_Endisr_Run_e             == state_en)
            || (rba_IoExtL9959_Endisr_End_e             == state_en))
        {
            retval_uo = rba_IoExtL9959_SetQueueEntry((uint32)idxDevice_qu8, rba_IoExtL9959_QueueEntry_Req_TstPls_e);
            if ( E_OK == retval_uo )
            {
                rba_IoExtL9959_StateMachine((uint32)idxDevice_qu8);
            }
        }
    }
    return retval_uo;
}

/*
 **********************************************************************************************************************
 * \rba_IoExtL9959_StSwtOffDiag
 * \brief Function returns the info if switch off diagnosis for error detection is needed
 *
 * \param[in]       idSignal_u16        Signal identifier on the device driver layer.
 * \param[in,out]   stModeSwOffTest_pu8 result pointer contains
 *                                      0x00 - Switch-off diagnosis for open load not needed
 *                                      0x01 - Switch-off diagnosis for open load     needed
 *
 * \retval E_OK     Result pointer contains a    valid value.
 * \retval E_NOT_OK Result pointer contains an invalid value.
 **********************************************************************************************************************
 */
Std_ReturnType rba_IoExtL9959_StSwtOffModeDiag(rba_IoDiagHbr_idSignal_tu16 idSignal_u16, uint8 *stModeSwOffTest_pu8)
{
    Std_ReturnType retval_uo = E_NOT_OK;
    uint8_least idxDevice_qu8;

    if (NULL_PTR == rba_IoExtL9959_Prv_PbConfig_pcst)
    {/* PbConfig struct not initialized                                                                             */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_STSWTOFFDIAG,
                               RBA_IOEXTL9959_E_NO_INIT);
# endif
    }
    else if ( RBA_IOEXTL9959_MAXNUM_HBRSIGS <= idSignal_u16)
    {/* Wrong 1st parameter "signal ID" out of range */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_STSWTOFFDIAG,
                               RBA_IOEXTL9959_E_1ST_PARAM);
# endif
    }
    else if ( rba_IoExtL9959_DummyDevice == rba_IoExtL9959_Prv_PbConfig_pcst->SignalTable_cpcu8[idSignal_u16])
    {/* Wrong 1st parameter "signal ID" */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_STSWTOFFDIAG,
                               RBA_IOEXTL9959_E_1ST_PARAM);
# endif
    }
    else if ( NULL_PTR == stModeSwOffTest_pu8)
    {/* Wrong 1st parameter */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_STSWTOFFDIAG,
                               RBA_IOEXTL9959_E_2ND_PARAM);
# endif
    }
    else
    { /* PbConfig struct initialized                                                                                */
      /* Parameter ok => Lets go!                                                                                   */
        idxDevice_qu8 = rba_IoExtL9959_Prv_PbConfig_pcst->SignalTable_cpcu8[idSignal_u16];

        if((rba_IoExtL9959_Prv_PbConfig_pcst->Device_cpcst[idxDevice_qu8].dataConfig_cu8
            & RBA_IOEXTL9959_CONFIG_OLDA_MSK) == RBA_IOEXTL9959_CONFIG_OLDA_VAL)
        {
            *stModeSwOffTest_pu8 = RBA_IOEXTL9959_NO_OLSWOFF;
        }
        else
        {
            *stModeSwOffTest_pu8 = RBA_IOEXTL9959_OLSWOFF;
        }
        retval_uo = E_OK;
    }
    return retval_uo;
}
# define  RBA_IOEXTL9959_STOP_SEC_CODE
# include RBA_IOEXTL9959_MEMMAP_H

# endif // RBA_IOEXTL9959_CFG_DIAG_API == STD_ON

#endif



