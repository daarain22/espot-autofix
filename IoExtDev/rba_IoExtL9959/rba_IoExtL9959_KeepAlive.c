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
* Code
**********************************************************************************************************************
*/
# define  RBA_IOEXTL9959_START_SEC_CODE
# include RBA_IOEXTL9959_MEMMAP_H
Std_ReturnType rba_IoExtL9959_KeepAliveErrorIni(uint32 idxDev_u32, boolean* isAliveErr_pb)
{
    Std_ReturnType retval_uo = E_NOT_OK;
    boolean isAliveErr_b = FALSE;

    if (NULL_PTR == rba_IoExtL9959_Prv_PbConfig_pcst)
    {/* PbConfig struct not initialized */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_KEEPALIVE,
                               RBA_IOEXTL9959_E_NO_INIT);
# endif
    }
    else if( idxDev_u32 >= rba_IoExtL9959_Prv_PbConfig_pcst->nrDevices_cu8 )
    {
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_KEEPALIVE,
                               RBA_IOEXTL9959_E_1ST_PARAM);
# endif
    }
    else if (NULL_PTR == isAliveErr_pb)
    {/* Wrong 2nd parameter */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_KEEPALIVE,
                               RBA_IOEXTL9959_E_2ND_PARAM);
# endif
    }
    else
    {
        retval_uo = E_OK;
        if( rba_IoExtL9959_MonReset_e < rba_IoExtL9959_Device_ast[idxDev_u32].state_en )
        {/* state is big than last ini state => no error */
            isAliveErr_b = FALSE;
        }
        else
        {
            isAliveErr_b = TRUE;
        }
        *isAliveErr_pb = isAliveErr_b;
    }
    return retval_uo;
}

Std_ReturnType rba_IoExtL9959_KeepAliveError(uint32 idxDev_u32, boolean* isAliveErr_pb)
{
    Std_ReturnType retval_uo = E_NOT_OK;

    uint8 regRdDia1_u8;
    uint8 regRdDia2_u8;
    uint16 regRdConf_u16;

    boolean isDia1MirrorValid_b;
    boolean isDia2MirrorValid_b;
    boolean isComError_b = FALSE;
    boolean isAliveErr_b = FALSE;

    uint8_least idxDevPreComp_qu8;

    rba_IoExtL9959_States_ten state_en;
    Spi_SeqResultType SequenceResult_en;

    if (NULL_PTR == rba_IoExtL9959_Prv_PbConfig_pcst)
    {/* PbConfig struct not initialized */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_KEEPALIVE,
                               RBA_IOEXTL9959_E_NO_INIT);
# endif
    }
    else if( idxDev_u32 >= rba_IoExtL9959_Prv_PbConfig_pcst->nrDevices_cu8 )
    {
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_KEEPALIVE,
                               RBA_IOEXTL9959_E_1ST_PARAM);
# endif
    }
    else if (NULL_PTR == isAliveErr_pb)
    {/* Wrong 2nd parameter */
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_KEEPALIVE,
                               RBA_IOEXTL9959_E_2ND_PARAM);
# endif
    }
    else
    {
        state_en = rba_IoExtL9959_Device_ast[idxDev_u32].state_en;

        idxDevPreComp_qu8 = rba_IoExtL9959_Prv_PbConfig_pcst->Device_cpcst[idxDev_u32].idxDevPreComp_cu8;
        retval_uo = E_OK;
        if(    ( rba_IoExtL9959_Mon_Switch_On_e == state_en )
            || ( rba_IoExtL9959_Mon_Switch_On_e == state_en ))
        { /* We are in monitoring mode => no "normal" 10ms TxRx => no new valid data => therefore return: no error */
          /* nothing to be done retval_uo = E_OK already set */
        }
        else if( rba_IoExtL9959_Device_ast[idxDev_u32].state_en <= rba_IoExtL9959_MonReset_e )
        { /* Invalide state still in ini-substate this is already reported in _KeepAliveErrorIni*/
            isAliveErr_b = TRUE;
        }
        else
        { /* We are in normal mode => 10ms TxRx => check data */
            SequenceResult_en = Spi_GetSequenceResult(   rba_IoExtL9959_Prv_PbConfig_pcst
                                                       ->Spi_cpcst
                                                       ->ReadConfSeq_cacst[idxDevPreComp_qu8].idSequence_cuo);
            regRdConf_u16 = (uint16)rba_IoExtL9959_Prv_PbConfig_pcst
                                ->Spi_cpcst
                                ->ReadConfSeq_cacst[idxDevPreComp_qu8].dataRx_pauo[0];
            SchM_Enter_rba_IoExtL9959_SpiValidation();
            regRdDia1_u8 = rba_IoExtL9959_SpiMirror_ast[idxDev_u32].regDia1_u8;
            regRdDia2_u8 = rba_IoExtL9959_SpiMirror_ast[idxDev_u32].regDia2_u8;
            isDia1MirrorValid_b= rba_IoExtL9959_SpiMirror_ast[idxDev_u32].isDia1MirrorValid_b;
            isDia2MirrorValid_b= rba_IoExtL9959_SpiMirror_ast[idxDev_u32].isDia2MirrorValid_b;
            SchM_Exit_rba_IoExtL9959_SpiValidation();

            /* Check DIA_REG1 */
            if (TRUE == isDia1MirrorValid_b)
            {
                if(RBA_IOEXTL9959_DIA1_ALIVE_VAL != (regRdDia1_u8 & RBA_IOEXTL9959_DIA1_ALIVE_MSK))
                {
                    isAliveErr_b = TRUE;
                }
            }
            else
            {
                isComError_b = TRUE;
            }
            /* Check DIA_REG1 */
            if (TRUE == isDia2MirrorValid_b)
            {
                if(RBA_IOEXTL9959_DIA2_ALIVE_VAL != (regRdDia2_u8 & RBA_IOEXTL9959_DIA2_ALIVE_MSK))
                {
                    isAliveErr_b = TRUE;
                }
            }
            else
            {
                isComError_b = TRUE;
            }
            /* Check CONFIG_REG */
            if(SPI_SEQ_OK == SequenceResult_en)
            {
                if((regRdConf_u16 & (uint16)RBA_IOEXTL9959_CHECK_BYTE_MASK) == (uint16)RBA_IOEXTL9959_CHECK_BYTE_VALUE)
                {
                    if(    rba_IoExtL9959_Prv_PbConfig_pcst->Device_cpcst[idxDev_u32].dataConfig_cu8
                        != (uint8)regRdConf_u16)
                    {
                        isAliveErr_b = TRUE;
                    }
                }
                else
                { /* checksum failure */
                    isComError_b = TRUE;
                }
            }
            else
            {/* timeout failure */
                isComError_b = TRUE;
            }

            if(isComError_b != FALSE)
            {
                /* Increment the Comm Error only if it is less than the limit */
                /* We freeze the error counter at the maximum limit */
                if(rba_IoExtL9959_DiagAlive_ast[idxDev_u32].cntrComError_u8 <= RBA_IOEXTL9959_COM_ERRCTR_LIMIT)
                {
                    /* Increment error counter */
                    rba_IoExtL9959_DiagAlive_ast[idxDev_u32].cntrComError_u8 =
                            (uint8)(rba_IoExtL9959_DiagAlive_ast[idxDev_u32].cntrComError_u8 + 2);
                }
            }
            else
            {
                /* Decrement only if the error counter is > 0 */
                if(rba_IoExtL9959_DiagAlive_ast[idxDev_u32].cntrComError_u8 > 0)
                {
                    /* Decrement in case of no error */
                    rba_IoExtL9959_DiagAlive_ast[idxDev_u32].cntrComError_u8--;
                }
            }
            /* Check that the error limit is exceeded or COM error is healing is not finished */
            if(    (rba_IoExtL9959_DiagAlive_ast[idxDev_u32].cntrComError_u8 >  RBA_IOEXTL9959_COM_ERRCTR_LIMIT)
                || ((    rba_IoExtL9959_DiagAlive_ast[idxDev_u32].cntrComError_u8 > 0)
                      && (rba_IoExtL9959_DiagAlive_ast[idxDev_u32].isComErrorHealing_b != FALSE)))
            {
                /* Report Error */
                isAliveErr_b = TRUE;
                /* Set the flag to indicate the COM error is reported now
                   and it is ready for healing */
                rba_IoExtL9959_DiagAlive_ast[idxDev_u32].isComErrorHealing_b = TRUE;
            }
            /* When the communication error is completely healed */
            if(rba_IoExtL9959_DiagAlive_ast[idxDev_u32].cntrComError_u8 == 0)
            {
                /* Reset the flag to indicating the COM error healing*/
                rba_IoExtL9959_DiagAlive_ast[idxDev_u32].isComErrorHealing_b = FALSE;
            }
            /* Transmit the SPI sequence to read the value of Config Register */
            if(E_OK != Spi_RbTransmit(  rba_IoExtL9959_Prv_PbConfig_pcst
                                          ->Spi_cpcst
                                          ->ReadConfSeq_cacst[idxDevPreComp_qu8].idSequence_cuo))
            {
# if(RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
                (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                                       RBA_IOEXTL9959_INSTANCE_ID,
                                       RBA_IOEXTL9959_SERVICE_ID_KEEPALIVE,
                                       RBA_IOEXTL9959_E_SPI_TX);
# endif
            }
        }
        *isAliveErr_pb = isAliveErr_b;
    }
    return retval_uo;
}

# define  RBA_IOEXTL9959_STOP_SEC_CODE
# include RBA_IOEXTL9959_MEMMAP_H

#endif


