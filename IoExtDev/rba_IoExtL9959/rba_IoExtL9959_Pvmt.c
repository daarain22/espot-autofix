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
* Extern declarations
**********************************************************************************************************************
*/
#include "rba_IoExtL9959.h"

#if (RBA_IOEXTL9959_CFG_MODULE_ACTIVE == STD_ON)

# include "rba_IoExtL9959_Prv.h"
# include "rba_IoExtL9959_Cfg_SchM.h"

/*
**********************************************************************************************************************
* Variables
**********************************************************************************************************************
*/
# if (RBA_IOEXTL9959_CFG_PVMT_API == STD_ON)
# define  RBA_IOEXTL9959_START_SEC_CONST_UNSPECIFIED
# include RBA_IOEXTL9959_MEMMAP_H

const rba_IoSigPwr_PvmtInterface_tst rba_IoExtL9959_PvmtInterface_cst =
{
    &rba_IoExtL9959_GetPvmtStatus,
    &rba_IoExtL9959_GetPvmtOperMode,
    &rba_IoExtL9959_SetPvmtOperMode,
    &rba_IoExtL9959_StartMonMode,
    &rba_IoExtL9959_StopMonMode,
    &rba_IoExtL9959_ReqUpdate,
    &rba_IoExtL9959_GetAbeStatus,
    /* MISRA RULE 11.1 VIOLATION: Cast needed to use one single rba_IoExtL9959_ENotOk function */
    (Std_ReturnType (*)(rba_IoSigPwr_idPvmtSignal_tu8 idSignal_u8, boolean isAbeDelayed_b)) &rba_IoExtL9959_ENotOk
};
# define  RBA_IOEXTL9959_STOP_SEC_CONST_UNSPECIFIED
# include RBA_IOEXTL9959_MEMMAP_H

/*
**********************************************************************************************************************
* Code
**********************************************************************************************************************
*/
# define  RBA_IOEXTL9959_START_SEC_CODE
# include RBA_IOEXTL9959_MEMMAP_H
Std_ReturnType rba_IoExtL9959_GetPvmtStatus(rba_IoSigPwr_idPvmtSignal_tu8 idSignal_u8,
                                            rba_IoSigPwr_PvmtSigStatus_ten *stSignal_pen)
{
    Std_ReturnType            retval_uo = E_NOT_OK;
    rba_IoExtL9959_States_ten state_en;
    uint8_least               idxDevPreComp_qu8;
    uint8_least               idxDevice_qu8;
    uint8_least               data_qu8;

    const rba_IoExtL9959_Spi_tst* xSpi_cpcst;

    if (NULL_PTR == rba_IoExtL9959_Prv_PbConfig_pcst)
    {/* PbConfig struct not initialized                                                                             */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_GETPVMTSTATUS,
                               RBA_IOEXTL9959_E_NO_INIT);
# endif
    }
    else if ( RBA_IOEXTL9959_MAXNUM_PVMTSIGS <= idSignal_u8)
    {/* Wrong 1st parameter "signal ID" out of range */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_GETPVMTSTATUS,
                               RBA_IOEXTL9959_E_1ST_PARAM);
# endif
    }
    else if ( rba_IoExtL9959_DummyDevice == rba_IoExtL9959_Prv_PbConfig_pcst->PvmtSignalTable_cpcu8[idSignal_u8])
    {/* Wrong 1st parameter "signal ID" */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_GETPVMTSTATUS,
                               RBA_IOEXTL9959_E_1ST_PARAM);
# endif
    }
    else if (NULL_PTR == stSignal_pen)
    {/* Wrong 2nd parameter */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_GETPVMTSTATUS,
                               RBA_IOEXTL9959_E_2ND_PARAM);
# endif
    }
    else
    { /* PbConfig struct initialized                                                                                */
      /* Parameter ok => Lets go!                                                                                   */
        idxDevice_qu8 = rba_IoExtL9959_Prv_PbConfig_pcst->PvmtSignalTable_cpcu8[idSignal_u8];
        idxDevPreComp_qu8 = rba_IoExtL9959_Prv_PbConfig_pcst->Device_cpcst[idxDevice_qu8].idxDevPreComp_cu8;
        state_en = rba_IoExtL9959_Device_ast[idxDevice_qu8].state_en;

        xSpi_cpcst = rba_IoExtL9959_Prv_PbConfig_pcst->Spi_cpcst;
        data_qu8   = 0;

        if(    (rba_IoExtL9959_Mon_Switch_On_e  == state_en)
            || (rba_IoExtL9959_Mon_Switch_Off_e == state_en))
        {
            SchM_Enter_rba_IoExtL9959_SpiValidation();
            if(Spi_GetSequenceResult(xSpi_cpcst->MonReadDiaSeq_cacst[idxDevPreComp_qu8].idSequence_cuo) == SPI_SEQ_OK)
            {
                if ((xSpi_cpcst->MonReadDiaSeq_cacst[idxDevPreComp_qu8].dataRx_pauo[1]
                      & (Spi_DataType)RBA_IOEXTL9959_CHECK_BYTE_MASK) == (Spi_DataType)RBA_IOEXTL9959_CHECK_BYTE_VALUE)
                {/* Seq received and valid */
                    data_qu8 = (uint8_least)(xSpi_cpcst->MonReadDiaSeq_cacst[idxDevPreComp_qu8].dataRx_pauo[1]
                                                                                       & RBA_IOEXTL9959_PVMT_STATE_MSK);
                    retval_uo = E_OK;
                }
            }
            SchM_Exit_rba_IoExtL9959_SpiValidation();
        }
        else
        {
            SchM_Enter_rba_IoExtL9959_SpiValidation();
            if(TRUE == rba_IoExtL9959_SpiMirror_ast[idxDevice_qu8].isStatconMirrorValid_b)
            {
                data_qu8 = (uint8_least)(rba_IoExtL9959_SpiMirror_ast[idxDevice_qu8].regStatcon_u8
                                                                                       & RBA_IOEXTL9959_PVMT_STATE_MSK);
                retval_uo = E_OK;
            }
            SchM_Exit_rba_IoExtL9959_SpiValidation();
        }
        if(retval_uo == E_OK)
        {
            if(RBA_IOEXTL9959_PVMT_VLTG_OK == data_qu8)
            {
                *stSignal_pen = rba_IoSigPwr_stVltgOk_e;
            }
            else if(RBA_IOEXTL9959_PVMT_UNDERVLTG == data_qu8)
            {
                *stSignal_pen = rba_IoSigPwr_stUnderVltg_e;
            }
            else if(RBA_IOEXTL9959_PVMT_OVERVLTG  == data_qu8)
            {
                *stSignal_pen = rba_IoSigPwr_stOverVltg_e;
            }
            else
            {
                retval_uo = E_NOT_OK;
            }
        }
    }
        return retval_uo;
}

Std_ReturnType rba_IoExtL9959_GetPvmtOperMode(rba_IoSigPwr_idPvmtSignal_tu8 idSignal_u8,
                                              rba_IoSigPwr_PvmtOperMode_ten *stOperMode_pen)
{
    Std_ReturnType            retval_uo = E_NOT_OK;
    rba_IoExtL9959_States_ten state_en;
    uint8_least               idxDevPreComp_qu8;
    uint8_least               idxDevice_qu8;
    uint8_least               data_qu8;

    const rba_IoExtL9959_Spi_tst* xSpi_cpcst;

    if (NULL_PTR == rba_IoExtL9959_Prv_PbConfig_pcst)
    {/* PbConfig struct not initialized                                                                             */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_GETPVMTOPERMODE,
                               RBA_IOEXTL9959_E_NO_INIT);
# endif
    }
    else if ( RBA_IOEXTL9959_MAXNUM_PVMTSIGS <= idSignal_u8)
    {/* Wrong 1st parameter "signal ID" out of range */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_GETPVMTOPERMODE,
                               RBA_IOEXTL9959_E_1ST_PARAM);
# endif
    }
    else if ( rba_IoExtL9959_DummyDevice == rba_IoExtL9959_Prv_PbConfig_pcst->PvmtSignalTable_cpcu8[idSignal_u8])
    {/* Wrong 1st parameter "signal ID" */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_GETPVMTOPERMODE,
                               RBA_IOEXTL9959_E_1ST_PARAM);
# endif
    }
   else if (NULL_PTR == stOperMode_pen)
    {/* Wrong 2nd parameter */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
       (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                              RBA_IOEXTL9959_INSTANCE_ID,
                              RBA_IOEXTL9959_SERVICE_ID_GETPVMTOPERMODE,
                              RBA_IOEXTL9959_E_2ND_PARAM);
# endif
    }
    else
    { /* PbConfig struct initialized                                                                                */
      /* Parameter ok => Lets go!                                                                                   */
        idxDevice_qu8 = rba_IoExtL9959_Prv_PbConfig_pcst->PvmtSignalTable_cpcu8[idSignal_u8];
        idxDevPreComp_qu8 = rba_IoExtL9959_Prv_PbConfig_pcst->Device_cpcst[idxDevice_qu8].idxDevPreComp_cu8;
        state_en = rba_IoExtL9959_Device_ast[idxDevice_qu8].state_en;

        xSpi_cpcst = rba_IoExtL9959_Prv_PbConfig_pcst->Spi_cpcst;
        data_qu8 = 0;

        if((rba_IoExtL9959_Mon_Switch_On_e  == state_en)
        || (rba_IoExtL9959_Mon_Switch_Off_e == state_en))
        {
            SchM_Enter_rba_IoExtL9959_SpiValidation();
            if(SPI_SEQ_OK == Spi_GetSequenceResult(xSpi_cpcst->MonReadDiaSeq_cacst[idxDevPreComp_qu8].idSequence_cuo))
            {
                if (    RBA_IOEXTL9959_CHECK_BYTE_VALUE
                     == (xSpi_cpcst->MonReadDiaSeq_cacst[idxDevPreComp_qu8].dataRx_pauo[1]
                                                                       & (Spi_DataType)RBA_IOEXTL9959_CHECK_BYTE_MASK))
                {/* Seq received and valid */
                    data_qu8 = (uint8_least)(xSpi_cpcst->MonReadDiaSeq_cacst[idxDevPreComp_qu8].dataRx_pauo[1]
                                                                                       & RBA_IOEXTL9959_PVMT_CONF_MSK);
                    retval_uo = E_OK;
                }
            }
            SchM_Exit_rba_IoExtL9959_SpiValidation();
        }
        else
        {
            SchM_Enter_rba_IoExtL9959_SpiValidation();
            if(TRUE == rba_IoExtL9959_SpiMirror_ast[idxDevice_qu8].isStatconMirrorValid_b)
            {
                data_qu8 = (uint8_least)(rba_IoExtL9959_SpiMirror_ast[idxDevice_qu8].regStatcon_u8
                                                                                        & RBA_IOEXTL9959_PVMT_CONF_MSK);
                retval_uo = E_OK;
            }
            SchM_Exit_rba_IoExtL9959_SpiValidation();
        }
        if(retval_uo == E_OK)
        {
            if(RBA_IOEXTL9959_PVMTNOLATCH_VAL == (data_qu8 & RBA_IOEXTL9959_PVMT_LIMIT_MSK))

            {
                *stOperMode_pen = rba_IoSigPwr_stPvmtNoLatch_e;
            }
            else if(RBA_IOEXTL9959_PVMTLATCH_VAL == (data_qu8 & RBA_IOEXTL9959_PVMT_LIMIT_MSK))
            {
                *stOperMode_pen = rba_IoSigPwr_stPvmtLatch_e;
            }
            else if(RBA_IOEXTL9959_PVMTLOLIM_VAL == data_qu8)
            {
                *stOperMode_pen = rba_IoSigPwr_stPvmtLoLimActv_e;
            }
            else if(RBA_IOEXTL9959_PVMTUPLIM_VAL == data_qu8)
            {
                *stOperMode_pen = rba_IoSigPwr_stPvmtUpLimActv_e;
            }
            else
            {
                retval_uo = E_NOT_OK;
            }
        }
    }
    return retval_uo;
}

Std_ReturnType rba_IoExtL9959_SetPvmtOperMode(rba_IoSigPwr_idPvmtSignal_tu8 idSignal_u8,
                                              rba_IoSigPwr_PvmtOperMode_ten stOperMode_en)
{
    Std_ReturnType            retval_uo = E_NOT_OK;
    uint16                    data_u16;
    uint8_least               idxDevice_qu8;
    uint8_least               idxDevPreComp_qu8;
    const rba_IoExtL9959_Spi_tst* xSpi_cpcst;

    if (NULL_PTR == rba_IoExtL9959_Prv_PbConfig_pcst)
    {/* PbConfig struct not initialized                                                                             */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_SETPVMTOPERMODE,
                               RBA_IOEXTL9959_E_NO_INIT);
# endif
    }
    else if ( RBA_IOEXTL9959_MAXNUM_PVMTSIGS <= idSignal_u8)
    {/* Wrong 1st parameter "signal ID" out of range */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_SETPVMTOPERMODE,
                               RBA_IOEXTL9959_E_1ST_PARAM);
# endif
    }
    else if ( rba_IoExtL9959_DummyDevice == rba_IoExtL9959_Prv_PbConfig_pcst->PvmtSignalTable_cpcu8[idSignal_u8])
    {/* Wrong 1st parameter "signal ID" */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_SETPVMTOPERMODE,
                               RBA_IOEXTL9959_E_1ST_PARAM);
# endif
    }
    else if (    ( stOperMode_en <= rba_IoSigPwr_stPvmtMinOperMode_e)
              || ( rba_IoSigPwr_numPvmtOperModes_e <= stOperMode_en))
    {/* Wrong 2nd parameter */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_SETPVMTOPERMODE,
                               RBA_IOEXTL9959_E_2ND_PARAM);
# endif
    }
    else
    { /* PbConfig struct initialized                                                                                */
      /* Parameter ok => Lets go!                                                                                   */
        idxDevice_qu8 = rba_IoExtL9959_Prv_PbConfig_pcst->PvmtSignalTable_cpcu8[idSignal_u8];
        idxDevPreComp_qu8 = rba_IoExtL9959_Prv_PbConfig_pcst->Device_cpcst[idxDevice_qu8].idxDevPreComp_cu8;
        xSpi_cpcst = rba_IoExtL9959_Prv_PbConfig_pcst->Spi_cpcst;
        data_u16  = 0;

        retval_uo = E_OK;

        if (rba_IoSigPwr_stPvmtNoLatch_e == stOperMode_en)
        {
            data_u16 = RBA_IOEXTL9959_PVMTNOLATCH;
        }
        else if (rba_IoSigPwr_stPvmtLatch_e == stOperMode_en)
        {
            data_u16 = RBA_IOEXTL9959_PVMTLATCH;
        }
        else if (rba_IoSigPwr_stPvmtLoLimActv_e == stOperMode_en)
        {
            data_u16 = RBA_IOEXTL9959_PVMTLOLIM;
        }
        else if (rba_IoSigPwr_stPvmtUpLimActv_e == stOperMode_en)
        {
            data_u16 = RBA_IOEXTL9959_PVMTUPLIM;
        }
        else
        {
            retval_uo = E_NOT_OK;
        }
        if(retval_uo == E_OK)
        {
            if( FALSE == rba_IoExtL9959_Device_ast[idxDevice_qu8].isSpiHwBug_b )
            {
                xSpi_cpcst->MonWrStatconSeq_cacst[idxDevPreComp_qu8].dataTx_pauo[0] = (Spi_DataType)data_u16;
                retval_uo = Spi_RbTransmit(xSpi_cpcst->MonWrStatconSeq_cacst[idxDevPreComp_qu8].idSequence_cuo);
            }
            else
            {
                xSpi_cpcst->MonWrStatconBugSeq_cacst[idxDevPreComp_qu8].dataTx_pauo[0] = (Spi_DataType)data_u16;
                xSpi_cpcst->MonWrStatconBugSeq_cacst[idxDevPreComp_qu8].dataTx_pauo[1] = (Spi_DataType)data_u16;
                xSpi_cpcst->MonWrStatconBugSeq_cacst[idxDevPreComp_qu8].dataTx_pauo[2] = (Spi_DataType)data_u16;
                xSpi_cpcst->MonWrStatconBugSeq_cacst[idxDevPreComp_qu8].dataTx_pauo[3] = (Spi_DataType)data_u16;
                retval_uo = Spi_RbTransmit(xSpi_cpcst->MonWrStatconBugSeq_cacst[idxDevPreComp_qu8].idSequence_cuo);
            }
        }
    }
        return retval_uo;
}

Std_ReturnType rba_IoExtL9959_StartMonMode(rba_IoSigPwr_idPvmtSignal_tu8 idSignal_u8)
{
    Std_ReturnType            retval_uo = E_NOT_OK;
    rba_IoExtL9959_States_ten state_en;
    uint8_least               idxDevice_qu8;

    if (NULL_PTR == rba_IoExtL9959_Prv_PbConfig_pcst)
    {/* PbConfig struct not initialized                                                                             */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_STARTMONMODE,
                               RBA_IOEXTL9959_E_NO_INIT);
# endif
    }
    else if ( RBA_IOEXTL9959_MAXNUM_PVMTSIGS <= idSignal_u8)
    {/* Wrong 1st parameter "signal ID" out of range */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_STARTMONMODE,
                               RBA_IOEXTL9959_E_1ST_PARAM);
# endif
    }
    else if ( rba_IoExtL9959_DummyDevice == rba_IoExtL9959_Prv_PbConfig_pcst->PvmtSignalTable_cpcu8[idSignal_u8])
    {/* Wrong 1st parameter "signal ID" */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_STARTMONMODE,
                               RBA_IOEXTL9959_E_1ST_PARAM);
# endif
    }
    else
    { /* PbConfig struct initialized                                                                                */
      /* Parameter ok => Lets go!                                                                                   */
        idxDevice_qu8 = rba_IoExtL9959_Prv_PbConfig_pcst->PvmtSignalTable_cpcu8[idSignal_u8];
        state_en = rba_IoExtL9959_Device_ast[idxDevice_qu8].state_en;

        if( rba_IoExtL9959_MonReset_e < state_en )
        {
            retval_uo = rba_IoExtL9959_SetQueueEntry((uint32)idxDevice_qu8, rba_IoExtL9959_QueueEntry_Mon_Start_e);
            rba_IoExtL9959_StateMachine((uint32)idxDevice_qu8);
        }
    }
    return retval_uo;
}

Std_ReturnType rba_IoExtL9959_StopMonMode(rba_IoSigPwr_idPvmtSignal_tu8 idSignal_u8)
{
    Std_ReturnType            retval_uo = E_NOT_OK;
    uint8_least               idxDevice_qu8;

    if (NULL_PTR == rba_IoExtL9959_Prv_PbConfig_pcst)
    {/* PbConfig struct not initialized                                                                             */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_STOPMONMODE,
                               RBA_IOEXTL9959_E_NO_INIT);
# endif
    }
    else if ( RBA_IOEXTL9959_MAXNUM_PVMTSIGS <= idSignal_u8)
    {/* Wrong 1st parameter "signal ID" out of range */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_STOPMONMODE,
                               RBA_IOEXTL9959_E_1ST_PARAM);
# endif
    }
    else if ( rba_IoExtL9959_DummyDevice == rba_IoExtL9959_Prv_PbConfig_pcst->PvmtSignalTable_cpcu8[idSignal_u8])
    {/* Wrong 1st parameter "signal ID" */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_STOPMONMODE,
                               RBA_IOEXTL9959_E_1ST_PARAM);
# endif
    }
    else
    { /* PbConfig struct initialized                                                                                */
      /* Parameter ok => Lets go!                                                                                   */
        idxDevice_qu8 = rba_IoExtL9959_Prv_PbConfig_pcst->PvmtSignalTable_cpcu8[idSignal_u8];

        if( rba_IoExtL9959_MonReset_e < rba_IoExtL9959_Device_ast[idxDevice_qu8].state_en )
        {
            retval_uo = rba_IoExtL9959_SetQueueEntry((uint32)idxDevice_qu8, rba_IoExtL9959_QueueEntry_Mon_Stop_e);
            rba_IoExtL9959_StateMachine((uint32)idxDevice_qu8);
        }
    }
    return retval_uo;
}

Std_ReturnType rba_IoExtL9959_ReqUpdate(rba_IoSigPwr_idPvmtSignal_tu8 idSignal_u8)
{
    Std_ReturnType            retval_uo = E_NOT_OK;
    rba_IoExtL9959_States_ten state_en;
    uint8_least               idxDevice_qu8;
    uint8_least               idxDevPreComp_qu8;


    const rba_IoExtL9959_Spi_tst* xSpi_cpcst;

    if (NULL_PTR == rba_IoExtL9959_Prv_PbConfig_pcst)
    {/* PbConfig struct not initialized                                                                             */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_REQUPDATE,
                               RBA_IOEXTL9959_E_NO_INIT);
# endif
    }
    else if ( RBA_IOEXTL9959_MAXNUM_PVMTSIGS <= idSignal_u8)
    {/* Wrong 1st parameter "signal ID" out of range */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_REQUPDATE,
                               RBA_IOEXTL9959_E_1ST_PARAM);
# endif
    }
    else if ( rba_IoExtL9959_DummyDevice == rba_IoExtL9959_Prv_PbConfig_pcst->PvmtSignalTable_cpcu8[idSignal_u8])
    {/* Wrong 1st parameter "signal ID" */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_REQUPDATE,
                               RBA_IOEXTL9959_E_1ST_PARAM);
# endif
    }
    else
    { /* PbConfig struct initialized                                                                                */
      /* Parameter ok => Lets go!                                                                                   */
        idxDevice_qu8 = rba_IoExtL9959_Prv_PbConfig_pcst->PvmtSignalTable_cpcu8[idSignal_u8];
        idxDevPreComp_qu8 = rba_IoExtL9959_Prv_PbConfig_pcst->Device_cpcst[idxDevice_qu8].idxDevPreComp_cu8;
        state_en = rba_IoExtL9959_Device_ast[idxDevice_qu8].state_en;

        xSpi_cpcst = rba_IoExtL9959_Prv_PbConfig_pcst->Spi_cpcst;

        if(    (rba_IoExtL9959_Mon_Switch_On_e  == state_en)
            || (rba_IoExtL9959_Mon_Switch_Off_e == state_en))
        {
            retval_uo = Spi_RbTransmit(xSpi_cpcst->MonReadDiaSeq_cacst[idxDevPreComp_qu8].idSequence_cuo);
        }
    }
    return retval_uo;
}

Std_ReturnType rba_IoExtL9959_GetAbeStatus(rba_IoSigPwr_idPvmtSignal_tu8 idSignal_u8, boolean *isActive_pb)
{
    Std_ReturnType            retval_uo = E_NOT_OK;
    rba_IoExtL9959_States_ten state_en;
    uint8_least               idxDevice_qu8;
    uint8_least               idxDevPreComp_qu8;
    const rba_IoExtL9959_Spi_tst* xSpi_cpcst;

    if (NULL_PTR == rba_IoExtL9959_Prv_PbConfig_pcst)
    {/* PbConfig struct not initialized                                                                             */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_GETABESTATUS,
                               RBA_IOEXTL9959_E_NO_INIT);
# endif
    }
    else if ( RBA_IOEXTL9959_MAXNUM_PVMTSIGS <= idSignal_u8)
    {/* Wrong 1st parameter "signal ID" out of range */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_GETABESTATUS,
                               RBA_IOEXTL9959_E_1ST_PARAM);
# endif
    }
    else if ( rba_IoExtL9959_DummyDevice == rba_IoExtL9959_Prv_PbConfig_pcst->PvmtSignalTable_cpcu8[idSignal_u8])
    {/* Wrong 1st parameter "signal ID" */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_GETABESTATUS,
                               RBA_IOEXTL9959_E_1ST_PARAM);
# endif
    }
    else if ( NULL_PTR == isActive_pb )
    {/* Wrong 2nd parameter */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_GETABESTATUS,
                               RBA_IOEXTL9959_E_2ND_PARAM);
# endif
    }
    else
    { /* PbConfig struct initialized                                                                                */
      /* Parameter ok => Lets go!                                                                                   */
        idxDevice_qu8 = rba_IoExtL9959_Prv_PbConfig_pcst->PvmtSignalTable_cpcu8[idSignal_u8];
        idxDevPreComp_qu8 = rba_IoExtL9959_Prv_PbConfig_pcst->Device_cpcst[idxDevice_qu8].idxDevPreComp_cu8;
        state_en = rba_IoExtL9959_Device_ast[idxDevice_qu8].state_en;

        xSpi_cpcst = rba_IoExtL9959_Prv_PbConfig_pcst->Spi_cpcst;

        if(    (rba_IoExtL9959_Mon_Switch_On_e  == state_en)
            || (rba_IoExtL9959_Mon_Switch_Off_e == state_en))
        {
            SchM_Enter_rba_IoExtL9959_SpiValidation();
            if(Spi_GetSequenceResult(xSpi_cpcst->MonReadDiaSeq_cacst[idxDevPreComp_qu8].idSequence_cuo) == SPI_SEQ_OK)
            {
                if (    (xSpi_cpcst->MonReadDiaSeq_cacst[idxDevPreComp_qu8].dataRx_pauo[1]
                                                                      & (Spi_DataType)RBA_IOEXTL9959_CHECK_BYTE_MASK)
                     == (Spi_DataType)RBA_IOEXTL9959_CHECK_BYTE_VALUE)
                {
                    if(0x0u == (xSpi_cpcst->MonReadDiaSeq_cacst[idxDevPreComp_qu8].dataRx_pauo[1]
                                                                       & (Spi_DataType)RBA_IOEXTL9959_STATCON_ABE_MSK))
                    {/* Invert physical level 0/1 => logical level TRUE/FALSE */
                        *isActive_pb = TRUE;
                    }
                    else
                    {
                        *isActive_pb = FALSE;
                    }
                    retval_uo = E_OK;
                }
            }
            SchM_Exit_rba_IoExtL9959_SpiValidation();
        }
        else
        {
            SchM_Enter_rba_IoExtL9959_SpiValidation();
            if(TRUE == rba_IoExtL9959_SpiMirror_ast[idxDevice_qu8].isStatconMirrorValid_b)
            {
                if(0x0u == (rba_IoExtL9959_SpiMirror_ast[idxDevice_qu8].regStatcon_u8
                                                                             & (uint8)RBA_IOEXTL9959_STATCON_ABE_MSK))
                {/* Invert physical level 0/1 => logical level TRUE/FALSE */
                    *isActive_pb = TRUE;
                }
                else
                {
                    *isActive_pb = FALSE;
                }
                retval_uo = E_OK;
            }
            SchM_Exit_rba_IoExtL9959_SpiValidation();
        }
    }
        return retval_uo;
}
# define  RBA_IOEXTL9959_STOP_SEC_CODE
# include RBA_IOEXTL9959_MEMMAP_H
# endif

#endif


