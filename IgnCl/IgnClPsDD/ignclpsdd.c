/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************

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
 * $Generated_:$
 *************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
 </RBHead>*/
#define     IGNCLPSDD_ModId         /* Module Identifier                     */

/* #################### */
/* ### header files ### */
/* #################### */

#include "common.h"
#include "ignclpsdd_dat.h"         /* DAMOS definitions and declarations    */
#include "ignclps_msg.h"         /* MCOP definitions and declarations    */
#include "ignclps_pubconf.h"
#include "srvb.h"               /* Basic service library. */
#include "srvx.h"
#include "rba_MemLay.h"

#ifdef IGNCLPS_TPT_TEST
    #include "ignclps_ecco.h"
#else
    #include "Spi.h"
#endif

#include "rba_IoDiagPs.h"       /* Macros for L9779/CJ721 IoExt usage */
#include "ignclpsdd_priv.h"    /* Private Header-file for IGNCLPS driver       */

#ifndef IGNCLPS_CONF_CK_MODE
    #if (IGNCLPS_CONF_IC_TYPE == IGNCLPS_CONST_IC_L9779)
        #include "rba_IoExtL9779.h"
    #elif (IGNCLPS_CONF_IC_TYPE == IGNCLPS_CONST_IC_CJ721)
        #include "rba_IoExtCJ721.h"
    #else
    #endif
#endif

/* ############################# */
/* ### Configuration for IC0 ### */
/* ############################# */

#ifdef IGNCLPS_CONF_CK_MODE

RBA_MEMLAY_USE_RAM_DMA_BUFFER(  Spi_DataType,
                            IgnClPs_DataSPI_RXBuf[IGNCLPS_CONF_IC_CNT][IGNCLPS_CONF_SEQCNT][IGNCLPS_CONF_CHLEN]);

RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER( Spi_DataType,
                                IgnClPs_DataSPI_TXBuf[IGNCLPS_CONF_IC_CNT][IGNCLPS_CONF_SEQCNT][IGNCLPS_CONF_CHLEN]) =
{
        IGNCLPS_CONF_IC_SEQDEF,
#if (IGNCLPS_CONF_IC_CNT > 1)
        IGNCLPS_CONF_IC_SEQDEF,
#if (IGNCLPS_CONF_IC_CNT > 2)
        IGNCLPS_CONF_IC_SEQDEF
#endif
#endif
};

IgnClPs_DataSPI_t IgnClPs_DataSPI [IGNCLPS_CONF_IC_CNT][IGNCLPS_CONF_SEQCNT] =
{
        {
                {
                        SpiConf_SpiSequence_IgnClPs_IC0_Seq0_RdId,
                        SpiConf_SpiJob_IgnClPs_IC0_Seq0_Job0_RdId,
                        SpiConf_SpiChannel_IgnClPs_IC0_Seq0_Ch0_RdId,
                        IgnClPs_DataSPI_TXBuf[0][0],  /* pointer */
                        IgnClPs_DataSPI_RXBuf[0][0],
                },
                {
                        SpiConf_SpiSequence_IgnClPs_IC0_Seq1_RdDiag,
                        SpiConf_SpiJob_IgnClPs_IC0_Seq1_Job0_RdDiag,
                        SpiConf_SpiChannel_IgnClPs_IC0_Seq1_Ch0_RdDiag,
                        IgnClPs_DataSPI_TXBuf[0][1],
                        IgnClPs_DataSPI_RXBuf[0][1],
                },
#if ((defined IGNCLPS_CONF_ENAINIT) && (IGNCLPS_CONF_IC_TYPE == IGNCLPS_CONST_IC_CK200))
                {
                        SpiConf_SpiSequence_IgnClPs_IC0_Seq2_RdInit,
                        SpiConf_SpiJob_IgnClPs_IC0_Seq2_Job0_RdInit,
                        SpiConf_SpiChannel_IgnClPs_IC0_Seq2_Ch0_RdInit,
                        IgnClPs_DataSPI_TXBuf[0][2],
                        IgnClPs_DataSPI_RXBuf[0][2]
                },
                {
                        SpiConf_SpiSequence_IgnClPs_IC0_Seq3_WrInit,
                        SpiConf_SpiJob_IgnClPs_IC0_Seq3_Job0_WrInit,
                        SpiConf_SpiChannel_IgnClPs_IC0_Seq3_Ch0_WrInit,
                        IgnClPs_DataSPI_TXBuf[0][3],
                        IgnClPs_DataSPI_RXBuf[0][3]
                },
#if ((defined IGNCLPS_CONF_ENACOIL) && (IGNCLPS_CONF_IC_TYPE == IGNCLPS_CONST_IC_CK200))
                {
                        SpiConf_SpiSequence_IgnClPs_IC0_Seq4_WrClk,
                        SpiConf_SpiJob_IgnClPs_IC0_Seq4_Job0_WrClk,
                        SpiConf_SpiChannel_IgnClPs_IC0_Seq4_Ch0_WrClk,
                        IgnClPs_DataSPI_TXBuf[0][4],
                        IgnClPs_DataSPI_RXBuf[0][4]
                }
#endif
#endif
        },
#if (IGNCLPS_CONF_IC_CNT > 1)
        {
                {
                        SpiConf_SpiSequence_IgnClPs_IC1_Seq0_RdId,
                        SpiConf_SpiJob_IgnClPs_IC1_Seq0_Job0_RdId,
                        SpiConf_SpiChannel_IgnClPs_IC1_Seq0_Ch0_RdId,
                        IgnClPs_DataSPI_TXBuf[1][0],
                        IgnClPs_DataSPI_RXBuf[1][0]
                },
                {
                        SpiConf_SpiSequence_IgnClPs_IC1_Seq1_RdDiag,
                        SpiConf_SpiJob_IgnClPs_IC1_Seq1_Job0_RdDiag,
                        SpiConf_SpiChannel_IgnClPs_IC1_Seq1_Ch0_RdDiag,
                        IgnClPs_DataSPI_TXBuf[1][1],
                        IgnClPs_DataSPI_RXBuf[1][1],
                },
#if ((defined IGNCLPS_CONF_ENAINIT) && (IGNCLPS_CONF_IC_TYPE == IGNCLPS_CONST_IC_CK200))
                {
                        SpiConf_SpiSequence_IgnClPs_IC1_Seq2_RdInit,
                        SpiConf_SpiJob_IgnClPs_IC1_Seq2_Job0_RdInit,
                        SpiConf_SpiChannel_IgnClPs_IC1_Seq2_Ch0_RdInit,
                        IgnClPs_DataSPI_TXBuf[1][2],
                        IgnClPs_DataSPI_RXBuf[1][2]
                },
                {
                        SpiConf_SpiSequence_IgnClPs_IC1_Seq3_WrInit,
                        SpiConf_SpiJob_IgnClPs_IC1_Seq3_Job0_WrInit,
                        SpiConf_SpiChannel_IgnClPs_IC1_Seq3_Ch0_WrInit,
                        IgnClPs_DataSPI_TXBuf[1][3],
                        IgnClPs_DataSPI_RXBuf[1][3]
                },
#if ((defined IGNCLPS_CONF_ENACOIL) && (IGNCLPS_CONF_IC_TYPE == IGNCLPS_CONST_IC_CK200))
                {
                        SpiConf_SpiSequence_IgnClPs_IC1_Seq4_WrClk,
                        SpiConf_SpiJob_IgnClPs_IC1_Seq4_Job0_WrClk,
                        SpiConf_SpiChannel_IgnClPs_IC1_Seq4_Ch0_WrClk,
                        IgnClPs_DataSPI_TXBuf[1][4],
                        IgnClPs_DataSPI_RXBuf[1][4]
                }
#endif
#endif
        },
#if (IGNCLPS_CONF_IC_CNT > 2)
        {
                {
                        SpiConf_SpiSequence_IgnClPs_IC2_Seq0_RdId,
                        SpiConf_SpiJob_IgnClPs_IC2_Seq0_Job0_RdId,
                        SpiConf_SpiChannel_IgnClPs_IC2_Seq0_Ch0_RdId,
                        IgnClPs_DataSPI_TXBuf[2][0],
                        IgnClPs_DataSPI_RXBuf[2][0]
                },
                {
                        SpiConf_SpiSequence_IgnClPs_IC2_Seq1_RdDiag,
                        SpiConf_SpiJob_IgnClPs_IC2_Seq1_Job0_RdDiag,
                        SpiConf_SpiChannel_IgnClPs_IC2_Seq1_Ch0_RdDiag,
                        IgnClPs_DataSPI_TXBuf[2][1],
                        IgnClPs_DataSPI_RXBuf[2][1]
                },
#if ((defined IGNCLPS_CONF_ENAINIT) && (IGNCLPS_CONF_IC_TYPE == IGNCLPS_CONST_IC_CK200))
                {
                        SpiConf_SpiSequence_IgnClPs_IC2_Seq2_RdInit,
                        SpiConf_SpiJob_IgnClPs_IC2_Seq2_Job0_RdInit,
                        SpiConf_SpiChannel_IgnClPs_IC2_Seq2_Ch0_RdInit,
                        IgnClPs_DataSPI_TXBuf[2][2],
                        IgnClPs_DataSPI_RXBuf[2][2]
                },
                {
                        SpiConf_SpiSequence_IgnClPs_IC2_Seq3_WrInit,
                        SpiConf_SpiJob_IgnClPs_IC2_Seq3_Job0_WrInit,
                        SpiConf_SpiChannel_IgnClPs_IC2_Seq3_Ch0_WrInit,
                        IgnClPs_DataSPI_TXBuf[2][3],
                        IgnClPs_DataSPI_RXBuf[2][3]
                },
#if ((defined IGNCLPS_CONF_ENACOIL) && (IGNCLPS_CONF_IC_TYPE == IGNCLPS_CONST_IC_CK200))
                {
                        SpiConf_SpiSequence_IgnClPs_IC2_Seq4_WrClk,
                        SpiConf_SpiJob_IgnClPs_IC2_Seq4_Job0_WrClk,
                        SpiConf_SpiChannel_IgnClPs_IC2_Seq4_Ch0_WrClk,
                        IgnClPs_DataSPI_TXBuf[2][4],
                        IgnClPs_DataSPI_RXBuf[2][4]
                }
#endif
#endif
        }
#endif
#endif
};

#else

IgnClPs_DataIoExt_t IgnClPs_DataIoExt[IGNCLPS_CONF_IGN_CNT] =
{
        {
                0,
                IGNCLPS_CONF_IOEXTSIG_IGNCH0
        },
#if (IGNCLPS_CONF_IGN_CNT > 1)
        {
                0,
                IGNCLPS_CONF_IOEXTSIG_IGNCH1
        },
#if (IGNCLPS_CONF_IGN_CNT > 2)
        {
                0,
                IGNCLPS_CONF_IOEXTSIG_IGNCH2
        },
#if (IGNCLPS_CONF_IGN_CNT > 3)
        {
                0,
                IGNCLPS_CONF_IOEXTSIG_IGNCH3
        }
#endif
#endif
#endif
};



#endif

/* ############################# */
/* ### General configuration ### */
/* ############################# */

IgnClPs_DataIC_t IgnClPs_DataIC[IGNCLPS_CONF_IC_CNT] =
{
        {
#ifdef IGNCLPS_CONF_CK_MODE
                IgnClPs_DataSPI[0],
                NULL,
#else
                NULL,
                IgnClPs_DataIoExt,
#endif
                (uint8)IGNCLPS_CONF_IC_TYPE,
                0,
                0
        },
#if (IGNCLPS_CONF_IC_CNT > 1)
        {
                IgnClPs_DataSPI[1],
                NULL,
                (uint8)IGNCLPS_CONF_IC_TYPE,
                0,
                0
        },
#if (IGNCLPS_CONF_IC_CNT > 2)
        {
                IgnClPs_DataSPI[2],
                NULL,
                (uint8)IGNCLPS_CONF_IC_TYPE,
                0,
                0
        }
#endif
#endif
};

/* ########################### */
/* ### function definition ### */
/* ########################### */

uint8 IgnClPsDD_ChkLineDiag(uint8 Ign)
{
    uint8 tmpRes;

#ifdef IGNCLPS_CONF_CK_MODE
    uint8 tmpIC = IgnClPs_AsgnICId_Cur_Get(Ign);
    uint8 tmpHwCh = IgnClPs_AsgnICHwCh_Cur_Get(Ign);
    uint8 tmpICtype = IgnClPs_DataIC[tmpIC].ICtype;

    /* Decrement HwCh by 1 - this is because CKxxx hardware channel numeration starts with 1 in the datasheet
       There is no channel 0 and it is FORBIDDEN to calibrate channel 0 within IgnClPs_AsgnICHwCh_Cur */
    if(tmpHwCh != 0)
    {
        tmpHwCh--;
    }

    if ((tmpICtype == ((uint8) IGNCLPS_CONST_IC_CK200)) || (tmpICtype == ((uint8) IGNCLPS_CONST_IC_CK260)))
    {
        tmpRes =    (uint8) SrvB_GetBitField(
                    IgnClPsDD_GetSeqData(tmpIC,IGNCLPS_SEQIDX_RDDIAG),
                    (tmpHwCh*(uint8) IGNCLPS_LEN_CK200_DIAG_HWCH),(uint8) IGNCLPS_LEN_CK_LINE_HWCH);
    }
    else
    {
        tmpRes =    (uint8) SrvB_GetBitField(
                    IgnClPsDD_GetSeqData(tmpIC,IGNCLPS_SEQIDX_RDDIAG),
                    (tmpHwCh*(uint8) IGNCLPS_LEN_CK240_DIAG_HWCH),(uint8) IGNCLPS_LEN_CK_LINE_HWCH);
    }

#else

#if (IGNCLPS_CONF_IC_TYPE == IGNCLPS_CONST_IC_L9779)
    rba_IoExtL9779_CdrvGetDiagInfo(IgnClPs_DataIC[0].IoExt[Ign].SigID,IgnClPs_DataIC[0].IoExt[Ign].Buf);
#elif (IGNCLPS_CONF_IC_TYPE == IGNCLPS_CONST_IC_CJ721)
    rba_IoExtCJ721_CdrvGetDiagInfo(IgnClPs_DataIC[0].IoExt[Ign].SigID,IgnClPs_DataIC[0].IoExt[Ign].Buf);
#else
    #error +++  CJ721/L9779 invalid configuration!
#endif

    if  (((IgnClPs_DataIC[0].IoExt[Ign].Buf & RBA_IODIAGPS_RB_COM_MSK) != RBA_IODIAGPS_RB_COM_MSK) || \
        ((IgnClPs_DataIC[0].IoExt[Ign].Buf & RBA_IODIAGPS_RB_SPI_MSK) != RBA_IODIAGPS_RB_SPI_MSK))
    {
        tmpRes = IGNCLPS_LINEDIAG_COMERROR;
    }
    else
    {
        if ((IgnClPs_DataIC[0].IoExt[Ign].Buf & RBA_IODIAGPS_RB_ERR_SCB_MSK) != RBA_IODIAGPS_RB_ERR_SCB_MSK)
        {
            tmpRes = IGNCLPS_LINEDIAG_SCTOUBATT;
        }
        else if ((IgnClPs_DataIC[0].IoExt[Ign].Buf & RBA_IODIAGPS_RB_ERR_SCG_MSK) != RBA_IODIAGPS_RB_ERR_SCG_MSK)
        {
            tmpRes = IGNCLPS_LINEDIAG_SCTOGND;
        }
        else if ((IgnClPs_DataIC[0].IoExt[Ign].Buf & RBA_IODIAGPS_RB_ERR_OL_MSK) != RBA_IODIAGPS_RB_ERR_OL_MSK)
        {
            tmpRes = IGNCLPS_LINEDIAG_OPENLOAD;
        }
        else
        {
            tmpRes = IGNCLPS_LINEDIAG_OK;
        }
    }
#endif

    return tmpRes;
}

uint8 IgnClPsDD_GetICtype(uint8 IC)
{
    return IgnClPs_DataIC[IC].ICtype;
}

uint8 IgnClPsDD_GetIgnIC(uint8 Ign)
{
#ifdef IGNCLPS_CONF_CK_MODE
    return IgnClPs_AsgnICId_Cur_Get(Ign);
#else
    return Ign;
#endif
}

#ifdef IGNCLPS_CONF_CK_MODE

Std_ReturnType IgnClPsDD_InitTx(void)
{
    Std_ReturnType resultVal;
    Std_ReturnType returnVal = E_OK;
    uint8 tmpChLen;
    uint8 i,j;

    for (i=0; i < IGNCLPS_CONF_IC_CNT; i++)
    {
        if (IgnClPs_DataIC[i].ICtype == IGNCLPS_CONST_IC_CK240)
        {
            tmpChLen = IGNCLPS_CONST_CHLEN_CK240;
        }
        else
        {
            tmpChLen = IGNCLPS_CONST_CHLEN_CK200;
        }

        for (j=0; j < IGNCLPS_CONF_SEQCNT; j++)
        {
            resultVal = Spi_SetupEB(   IgnClPs_DataIC[i].SPI[j].ChID,
                                        IgnClPs_DataIC[i].SPI[j].TXBuf,
                                        IgnClPs_DataIC[i].SPI[j].RXBuf,
                                        tmpChLen);

            if(resultVal != E_OK)
            {
                returnVal = E_NOT_OK;
            }
        }
    }
    return returnVal;
}

Std_ReturnType IgnClPsDD_ChkICId(uint8 IC)
{
    uint32 tmpReg;
    uint8 tmpVal;
    uint8 tmpIC = IgnClPs_DataIC[IC].ICtype;
    Std_ReturnType returnVal = E_OK;

    tmpReg = IgnClPsDD_GetSeqData(IC,IGNCLPS_SEQIDX_RDID);

    if (tmpIC == (uint8) IGNCLPS_CONST_IC_CK240)
    {
        tmpVal = (uint8) SrvB_GetBitField(tmpReg,IGNCLPS_POS_CK240_ID,IGNCLPS_LEN_CK_IDENT);
    }
    else
    {
        tmpVal = (uint8) SrvB_GetBitField(tmpReg,IGNCLPS_POS_CK200_ID,IGNCLPS_LEN_CK_IDENT);
    }

    if (tmpVal != tmpIC)
    {
        returnVal = E_NOT_OK;
    }

    return returnVal;
}

#ifdef IGNCLPS_CONF_ENACOIL

uint8 IgnClPs_ChkCoilDiag(uint8 Ign)
{
    uint8 tmpIC = IgnClPs_AsgnICId_Cur_Get(Ign);
    uint8 tmpHwCh = IgnClPs_AsgnICHwCh_Cur_Get(Ign) - 1;
    uint8 tmpRes;

    tmpRes =    (uint8) SrvB_GetBitField(
            IgnClPsDD_GetSeqData(tmpIC,IGNCLPS_SEQIDX_RDDIAG),
            ((tmpHwCh*IGNCLPS_LEN_CK200_DIAG_HWCH)+IGNCLPS_POS_CK200_COIL_OFFSET),
            IGNCLPS_LEN_CK200_COIL);

    return tmpRes;
}

Std_ReturnType IgnClPsDD_ChkOscCal(uint8 IC)
{
    uint32 tmpRxData;
    uint8 tmpOscVal;
    Std_ReturnType returnVal;

        tmpRxData = IgnClPsDD_GetSeqData(IC,IGNCLPS_SEQIDX_RDID);
        tmpOscVal = (uint8) SrvB_GetBitField(tmpRxData,IGNCLPS_POS_CK200_OCT,IGNCLPS_LEN_CK200_OCT);

        if ((tmpOscVal < ((uint8) IGNCLPS_CALC_CK200_FREQ_MINVAL)) ||
            (tmpOscVal > ((uint8)IGNCLPS_CALC_CK200_FREQ_MAXVAL)))
        {
            returnVal = E_NOT_OK;
        }
        else
        {
            returnVal = E_OK;
        }

        IgnClPs_DataIC[IC].Osc_Val = tmpOscVal;

    return returnVal;
}

void IgnClPsDD_StrtOscCal(uint8 IC)
{
    uint32 tmpData = (uint32) IgnClPs_DataIC[IC].SPI[IGNCLPS_SEQIDX_WRCLK].TXBuf[1];
    sint16 tmpClkVal = IgnClPs_DataIC[IC].Clk_Val + (sint16) ((sint32)(((sint16)(IGNCLPS_CALC_CK200_FREQ_NORMVAL)
                                                    - IgnClPs_DataIC[IC].Osc_Val)*4)/5);

    if (tmpClkVal <= (sint16) IGNCLPS_CONF_CK200_OSC_MIN_CALVAL)
    {
        tmpClkVal = (sint16) IGNCLPS_CONF_CK200_OSC_MIN_CALVAL;
    }
    else if (tmpClkVal >= (sint16) IGNCLPS_CONF_CK200_OSC_MAX_CALVAL)
    {
        tmpClkVal = (sint16) IGNCLPS_CONF_CK200_OSC_MAX_CALVAL;
    }
    else
    {
        /* use calculated value */
    }

    SrvB_PutBitFieldU32(  &tmpData,(uint32)IGNCLPS_POS_CK200_OSCCAL,
                        (uint32)IGNCLPS_LEN_CK200_OSCCAL,(uint32) tmpClkVal);

    IgnClPs_DataIC[IC].SPI[IGNCLPS_SEQIDX_WRCLK].TXBuf[1] = (Spi_DataType) tmpData;
    IgnClPs_DataIC[IC].Clk_Val = (uint8) tmpClkVal;

    IgnClPsDD_StrtSeqTx(IC,IGNCLPS_SEQIDX_WRCLK);
}
#endif

#ifdef IGNCLPS_CONF_ENAINIT

Std_ReturnType IgnClPsDD_ChkICInit(uint8 IC)
{
    uint32 tmpRxData;
    uint32 tmpTxData = (uint32) IgnClPs_DataIC[IC].SPI[IGNCLPS_SEQIDX_WRINIT].TXBuf[1];
    Std_ReturnType returnVal;

    tmpRxData = IgnClPsDD_GetSeqData(IC,IGNCLPS_SEQIDX_RDINIT);

    if((tmpRxData & IGNCLPS_MSK_CK200_HW_RESET) == 0)
    {
        returnVal = E_NOT_OK;
    }
    else
    {
        if ((tmpRxData && IGNCLPS_MSK_CK200_INIT_DATA) == (tmpTxData && IGNCLPS_MSK_CK200_INIT_DATA))
        {
            returnVal = E_OK;
        }
        else
        {
            returnVal = E_NOT_OK;
        }
    }

    return returnVal;
}

Std_ReturnType IgnClPsDD_ChkInitSeq(uint8 IC)
{
    Std_ReturnType returnVal = E_OK;

    if (IgnClPsDD_GetSeqRes(IC,IGNCLPS_SEQIDX_RDINIT) != E_OK)
    {
        returnVal = E_NOT_OK;
    }

    return returnVal;
}

void IgnClPsDD_StrtICInit(uint8 IC)
{
    uint32 tmpData = (uint32) IgnClPs_DataIC[IC].SPI[IGNCLPS_SEQIDX_WRINIT].TXBuf[1];

    SrvB_PutBitFieldU32(   &tmpData,(uint32)IGNCLPS_POS_CK200_IMODE,
                        (uint32)IGNCLPS_LEN_CK200_IMODE,(uint32)IgnClPs_iMode_C);
    SrvB_PutBitFieldU32(   &tmpData,(uint32)IGNCLPS_POS_CK200_LSSWITCH,
                        (uint32)IGNCLPS_LEN_CK200_LSSWITCH,(uint32)IgnClPs_lsSwitch_C);
    SrvB_PutBitFieldU32(   &tmpData,(uint32)IGNCLPS_POS_CK200_ITH,
                        (uint32)IGNCLPS_LEN_CK200_ITH,(uint32)IgnClPs_iTh_C);
    SrvB_PutBitFieldU32(   &tmpData,(uint32)IGNCLPS_POS_CK200_TCOMP,
                        (uint32)IGNCLPS_LEN_CK200_TCOMP,(uint32)IgnClPs_tComp_C);

    IgnClPs_DataIC[IC].SPI[IGNCLPS_SEQIDX_WRINIT].TXBuf[1] = (Spi_DataType) tmpData;

    IgnClPsDD_StrtSeqTx(IC,IGNCLPS_SEQIDX_WRINIT);
}

void IgnClPsDD_GetICInit(uint8 IC)
{
    IgnClPsDD_StrtSeqTx(IC,IGNCLPS_SEQIDX_RDINIT);
}
#endif

Std_ReturnType IgnClPsDD_ChkIdDiaSeq(uint8 IC)
{
    Std_ReturnType returnVal = E_OK;

    if (IgnClPsDD_GetSeqRes(IC, IGNCLPS_SEQIDX_RDID) != E_OK)
    {
        returnVal = E_NOT_OK;
    }
    else
    {
        if (IgnClPsDD_GetSeqRes(IC, IGNCLPS_SEQIDX_RDDIAG) != E_OK)
        {
            returnVal = E_NOT_OK;
        }
    }

    return returnVal;
}

void IgnClPsDD_GetRdId(uint8 IC)
{
    IgnClPsDD_StrtSeqTx(IC,IGNCLPS_SEQIDX_RDID);
}

void IgnClPsDD_GetRdDiag(uint8 IC)
{
    IgnClPsDD_StrtSeqTx(IC,IGNCLPS_SEQIDX_RDDIAG);
}

void IgnClPsDD_StrtSeqTx(uint8 IC, uint8 SeqIdx)
{
    if (Spi_RbTransmit(IgnClPs_DataIC[IC].SPI[SeqIdx].SeqID) != E_OK)
    {
        if(IgnClPsDD_CntSpiTxErr[IC] < MAXUINT8)
        {
            IgnClPsDD_CntSpiTxErr[IC]++;
        }
    }
}

Std_ReturnType IgnClPsDD_GetSeqRes(uint8 IC, uint8 SeqIdx)
{
    uint8 tmpVerif = 0;
    Std_ReturnType returnVal = E_OK;

    if (Spi_GetSequenceResult(IgnClPs_DataIC[IC].SPI[SeqIdx].SeqID) != SPI_SEQ_OK)
    {
        returnVal = E_NOT_OK;
    }
    else
    {
        tmpVerif = (uint8) SrvB_GetBitField(IgnClPs_DataIC[IC].SPI[SeqIdx].RXBuf[0],IGNCLPS_POS_CK_VERIF,IGNCLPS_LEN_CK_VERIF);

        if (tmpVerif != IGNCLPS_MSK_SPI_VERIF)
        {
            returnVal = E_NOT_OK;
        }
    }

    return returnVal;
}

uint32 IgnClPsDD_GetSeqData(uint8 IC, uint8 SeqIdx)
{
    uint32 returnVal;

    if (IgnClPs_DataIC[IC].ICtype == (uint8) IGNCLPS_CONST_IC_CK240)
    {
        returnVal = (uint32) SrvB_GetBitField(  IgnClPs_DataIC[IC].SPI[SeqIdx].RXBuf[0],
                                                IGNCLPS_POS_CK240_DATA,IGNCLPS_LEN_CK240_DATA);
    }
    else
    {
        returnVal = (uint32) SrvB_GetBitField(  IgnClPs_DataIC[IC].SPI[SeqIdx].RXBuf[0],
                                                IGNCLPS_POS_CK200_DATA,IGNCLPS_LEN_CK200_DATAUP);
        returnVal = returnVal << IGNCLPS_MSK_SPI_SHIFT16;
        returnVal = returnVal & IGNCLPS_MSK_SPI_32_16UP;
        returnVal = returnVal | (uint32) SrvB_GetBitField(  IgnClPs_DataIC[IC].SPI[SeqIdx].RXBuf[1],
                                                            IGNCLPS_POS_CK200_DATA,IGNCLPS_LEN_CK200_DATALOW);
    }

    return returnVal;
}

#endif
