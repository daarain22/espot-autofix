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

/*!
 * \rba_comp rba_IoExtCj135
 *  @{
 */

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
 */
#include "rba_IoExtCj135.h"
#include "rba_IoExtCj135_Prv.h"

#if (RBA_IOEXTCJ135_MAX_NUM_DEV > 0)

#define  RBA_IOEXTCJ135_START_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H
/**
 **********************************************************************************************************************
 *
 *    This function returns register bank value in DSP of the chip. The DSP in the Chip cannot be read.
 * \n Hence, after writing into the register bank, and after an IRQ toggle, it is assumed that the data
 *    transmitted is not copied to the DSP of the chip.
 *
 * <b>Return value *retVal_cpu32 description:</b>
 *            - Bit 0: Not used.
 *            - Bit 1: Validity of requested parameter.
 * \n                    -> 0 = Request is not valid. It could be that the register value
 *                              requested does not exist or it could be that the first read
 *                              of this register is yet to take place.
 * \n                    -> 1 = Request is valid.
 *            - Bit 2: SPI error info of the requested register. (Parity check)
 * \n                    -> 0 = No SPI errors were seen while the writing into register bank.
 * \n                    -> 1 = SPI error was seen while writing into the register bank.
 *            - Bit 8 to 23: SPI error information of all 15 registers.(ACTMODE and VREG does not have this info)
 * \n                    -> 0 = No SPI errors were seen in the write sequences of Reg Bank.
 * \n                    -> 1 = SPI error was seen in the write sequences of Reg Bank.
 *
 * \param[out] *retVal_cpu32    Pointer to return value
 * \param[out] *addr_cpu16      Pointer to register value buffer
 * \param[in]  bitMsk_cu16      Mask of register data to be read (in case of Reg Part)
 * \param[in]  bitPos_u16       Start bit position in register data to be read (in case of Reg Part)
 * \param[in]  regIdx_cu8       Register (index) to be read
 * \param[in]  numChip_cu8      Number of selected chip (starts with 1 for device index 0)
 * \return     Std_ReturnType   E_OK in case desired chip exists else E_NOT_OK
 **********************************************************************************************************************
 */
FUNC(Std_ReturnType, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_Get_RegVal ( CONSTP2VAR(uint32, AUTOMATIC, RBA_IOEXTCJ135_APPL_DATA) retVal_cpu32
                                                                     ,CONSTP2VAR(uint16, AUTOMATIC, RBA_IOEXTCJ135_APPL_DATA) addr_cpu16
                                                                     ,const uint16 bitMsk_cu16
                                                                     ,const uint16 bitPos_u16
                                                                     ,const uint8  regIdx_cu8
                                                                     ,const uint8  numChip_cu8
                                                                    )
{
    const rba_IoExtCj135_Pb_tst * Pb_pcst          = rba_IoExtCj135_Pb_pcst;  /* pointer to post build variant  */
    uint32                        retVal_u32       = 0;
    uint32                        seqIdBitPos_cu32 = 0;                       /* SPI Sequence bit position */
    uint32                        spiErr_u32       = 0;
    uint8                         idxDev_u8        = 0;
    uint8                         idxRegEvalBuf_u8 = 0;
    Std_ReturnType                xRetVal_u8       = E_OK;

    /* check pointer to result buffer */
    if(  ( NULL_PTR == addr_cpu16)
       ||( NULL_PTR == retVal_cpu32)
      )
    {
        /* set return value to E_NOT_OK invalid pointer value */
        xRetVal_u8 = E_NOT_OK;
        /* set DET error */
        RBA_IOEXTCJ135_DET_REPORTERROR( RBA_IOEXTCJ135_APP_ID_GET_REGVAL
                                       ,RBA_IOEXTCJ135_E_PARAM_NULL
                                       ,(numChip_cu8-1)
                                      )
    }
    else
    {
        /* external interface, check for valid chip number */
        if ( Efx_IntervalClosed_u32_u8( (uint32)1
                                       ,(uint32)numChip_cu8
                                       ,(uint32)Pb_pcst->numDev_cu8
                                      )
           )
        {
            /* Naming correction as DE uses 1 as first chip and we use 0                    */
            /* decrement numChip_cu8 of the requested device for later usage as array index */
            idxDev_u8 = numChip_cu8 - 1;

            /* check if the device was successfully initialized during normal Ini function */
            if(rba_IoExtCj135_MskNoMatch_u8( rba_IoExtCj135_ChipError_aen[idxDev_u8][RBA_IOEXTCJ135_CHIPERR_DIAG_E]
                                               ,RBA_IOEXTCJ135_REGFAIL_INIT_E
                                              )
              )
            {
                /* set actual bank to last read bank */
                rba_IoExtCj135_SetEvalBuf(rba_IoExtCj135_RegBnk_ast,idxDev_u8);

                /* get actual reg bank */
                idxRegEvalBuf_u8 = rba_IoExtCj135_GetEvalBuf(rba_IoExtCj135_RegBnk_ast,idxDev_u8);

                /* set old SPI errors */
                spiErr_u32 = rba_IoExtCj135_RegBnk_ast[idxDev_u8][idxRegEvalBuf_u8].seqSpiErr_u32;

                /* Check the validity of the register value. Was it written at least once? */
                if(rba_IoExtCj135_TstBitSet_u32( rba_IoExtCj135_RegBnk_ast[idxDev_u8][idxRegEvalBuf_u8].chValidity_u32
                                                ,((uint32)1 << (uint32)regIdx_cu8)
                                               )
                  )
                {
                    /* Information is valid */
                    retVal_u32 |= (uint32)RBA_IOEXTCJ135_REGBNK_STVALIDITY_MSK;
                }

                /* get content of a Chip Register */
                if(regIdx_cu8 < (uint8)RBA_IOEXTCJ135_REG_ACTMODE_E)
                {
                    /* copy desired register value to target address */
                    *addr_cpu16 = ((rba_IoExtCj135_DspMirror_aun[idxDev_u8][idxRegEvalBuf_u8].reg_st.reg_au16[regIdx_cu8] & bitMsk_cu16) >> bitPos_u16);

                    /* get bit position of the sequence used by this channel */
                    seqIdBitPos_cu32 = rba_IoExtCj135_RegCh_cas[idxDev_u8][regIdx_cu8].SeqIdBitPos_cu32;

                    /* Check for SPI error only if the register is other than ACTMODE and not the Virtual register. */
                    /* set the SPI error bit for the requested register */
                    if(rba_IoExtCj135_TstBitSet_u32(spiErr_u32,seqIdBitPos_cu32))
                    {
                        /* SPI error exists. */
                        retVal_u32 |= (uint32)RBA_IOEXTCJ135_REGBNK_STSPIERROR_REQREG_MSK;
                    }
                }
                else /* the Act mode register shall be read */
                {
                    /* check if content to be read is not the virtual register */
                    if(regIdx_cu8 == (uint8)RBA_IOEXTCJ135_REG_ACTMODE_E)
                    {
                        /* copy desired register value to target address */
                        *addr_cpu16 = (uint16)((rba_IoExtCj135_DspMirror_aun[idxDev_u8][idxRegEvalBuf_u8].reg_st.actmode_u16 & bitMsk_cu16) >> bitPos_u16);
                        /* Requested register is act mode register */
                        /* Get the SPI error info from DIAG sequence SPI error stored in chip error variable.*/
                        if(rba_IoExtCj135_TstBitSet_u8( rba_IoExtCj135_ChipError_aen[idxDev_u8][RBA_IOEXTCJ135_CHIPERR_DIAG_E]
                                                       ,RBA_IOEXTCJ135_CHIPERR_SPIERR_VAL
                                                      )
                          )
                        {
                            retVal_u32 |= (uint32)(RBA_IOEXTCJ135_REGBNK_STSPIERROR_REQREG_MSK);
                        }
                    }
                    else /* get the content of virtual register */
                    {
                        /* copy desired register value to target address */
                        *addr_cpu16 = ((rba_IoExtCj135_DspMirror_aun[idxDev_u8][idxRegEvalBuf_u8].reg_st.virtual_u16 & bitMsk_cu16) >> bitPos_u16);
                    }
                }

                /* copy the SPI error info of registers from 24th to 31st bit in the return value */
                retVal_u32 |= spiErr_u32 << RBA_IOEXTCJ135_REGBNK_STSPIERROR_ALLREG_BP;
            }
            else
            {
                /* set return value to E_NOT_OK, unknown signal has been selected */
                xRetVal_u8 = E_NOT_OK;
                /* set DET error */
                RBA_IOEXTCJ135_DET_REPORTERROR( RBA_IOEXTCJ135_APP_ID_GET_REGVAL
                                               ,RBA_IOEXTCJ135_E_INIT_FAILED
                                               ,idxDev_u8
                                              )
            }
        }
        else
        {
            /* set return value to E_NOT_OK, unknown signal has been selected */
            xRetVal_u8 = E_NOT_OK;
            /* set DET error */
            RBA_IOEXTCJ135_DET_REPORTERROR( RBA_IOEXTCJ135_APP_ID_GET_REGVAL
                                           ,RBA_IOEXTCJ135_E_PARAM_SIGNAL
                                           ,(numChip_cu8-1)
                                          )
        }

        /* copy return value to return pointer value */
        (*retVal_cpu32) = retVal_u32;
    }

    return (xRetVal_u8);
}/* end of function rba_IoExtCj135_GetRegVal()*/

#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H


#define  RBA_IOEXTCJ135_START_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H
/**
 **********************************************************************************************************************
 *
 * CJ135 interface for reading measurement values of CJ135
 * This function returns the last evaluated measurement values.
 *
 * <b>Return value *retVal_cpu32 description:</b>
 *            - Bit 0: Read status of mode value.
 * \n                   -> 0 = Mode is not read,
 * \n                   -> 1 = Mode is already read.
 *            - Bit 1: Validity of requested parameter.
 * \n                   -> 0 = Request is not valid. It could be that the measurement value
 *                             requested does not belong to the measurement mode or it could
 *                             be that the first read of the RAM bank is yet to take place.
 * \n                   -> 1 = Request is valid.
 *            - Bit 2: SPI error information. (Parity check)
 * \n                   -> 0 = No SPI errors were seen in the read sequences of Ram Bank.
 * \n                   -> 1 = SPI error was seen in at least one of the read sequences of Ram Bank.
 *            - Bit 3: Ram failure information.
 * \n                   -> 0 = All measurements were successful.
 * \n                   -> 1 = At least one measurement has failed. RAM failure exists
 *            - Bit 4: Data lost bit
 * \n                   -> 0 = The Ram Bank values read in the previous interrupt was read by the
 *                             higher software layer. (At least the mode information was requested).
 * \n                   -> 1 = The Ram Bank values read in the previous interrupt was not read by
 *                             the higher software layer.
 *            - Bit 24 to 31:  Number of words copied to addr_cpu16
 *
 * \param[out] *retVal_cpu32   Pointer to return value
 * \param[out] *addr_cpu16     Pointer to read value buffer
 * \param[in]  ramIdx_en       RAM Value (index) to be read
 * \param[in]  numChip_cu8     Number of selected chip (starts with 1 for device index 0)
 * \return     Std_ReturnType  E_OK in case desired chip exists else E_NOT_OK
 **********************************************************************************************************************
 */
FUNC(Std_ReturnType, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_Get_RamMeas( CONSTP2VAR(uint32, AUTOMATIC, RBA_IOEXTCJ135_APPL_DATA) retVal_cpu32
                                                                     ,CONSTP2VAR(uint16, AUTOMATIC, RBA_IOEXTCJ135_APPL_DATA) addr_cpu16
                                                                     ,const rba_IoExtCj135_MeasVal_ten ramIdx_en
                                                                     ,const uint8  numChip_cu8
                                                                    )
{
    const rba_IoExtCj135_Pb_tst * Pb_pcst          = rba_IoExtCj135_Pb_pcst;  /* pointer to post build variant */
    uint16                      * ramRxBuf_pau16   = NULL_PTR;
    uint32                        retVal_u32       = 0;
    uint32                        tiCpy_u32        = 0;
    uint8                         idxEvalRamBuf_u8 = 0;
    uint8                         numValues_u8     = 0;
    uint8                         idxDev_u8        = 0;
    Std_ReturnType                xRetVal_u8       = E_OK;

    /* check pointer to result value */
    if(  ( NULL_PTR == addr_cpu16)
       ||( NULL_PTR == retVal_cpu32)
      )
    {
        /* set return value to E_NOT_OK invalid pointer value */
        xRetVal_u8 = E_NOT_OK;
        /* set DET error */
        RBA_IOEXTCJ135_DET_REPORTERROR( RBA_IOEXTCJ135_APP_ID_GET_RAMMEAS
                                       ,RBA_IOEXTCJ135_E_PARAM_NULL
                                       ,(numChip_cu8-1)
                                      )
    }
    else
    {
        /* external interface, check for valid chip number */
        if ( Efx_IntervalClosed_u32_u8( (uint32)1
                                       ,(uint32)numChip_cu8
                                       ,(uint32)Pb_pcst->numDev_cu8
                                      )
           )
        {
            /* Naming correction as DE uses 1 as first chip and we use 0                    */
            /* decrement numChip_cu8 of the requested device for later usage as array index */
            idxDev_u8 = numChip_cu8 - 1;

            /* check if the device was successfully initialized during normal Ini function */
            if(rba_IoExtCj135_MskNoMatch_u8( rba_IoExtCj135_ChipError_aen[idxDev_u8][RBA_IOEXTCJ135_CHIPERR_DIAG_E]
                                               ,RBA_IOEXTCJ135_REGFAIL_INIT_E
                                              )
              )
            {
                /* set actual bank to last read bank */
                rba_IoExtCj135_SetEvalBuf(rba_IoExtCj135_RamMeas_Info_ast,idxDev_u8);

                /* get actual ram bank */
                idxEvalRamBuf_u8 = rba_IoExtCj135_GetEvalBuf(rba_IoExtCj135_RamMeas_Info_ast,idxDev_u8);

                /* load pointer to receive buffer */
                ramRxBuf_pau16 = (uint16*)&rba_IoExtCj135_RamBnk_cas[idxDev_u8][idxEvalRamBuf_u8].rx_au16[1];

                switch(ramIdx_en)
                {
                    case RBA_IOEXTCJ135_MEAS_TIME_E:
                    {
                        /* make a copy of the time stamp */
                        tiCpy_u32     = rba_IoExtCj135_RamMeas_Info_ast[idxDev_u8][idxEvalRamBuf_u8].tiEvalTStmp_u32;

                        /* requested value is time stamp */
                        addr_cpu16[0] = (uint16)(tiCpy_u32 &  (uint32)0x0000FFFF);
                        addr_cpu16[1] = (uint16)(tiCpy_u32 >> (uint32)16);

                        /* Copy the status bits to the return value.*/
                        retVal_u32 = (uint32)rba_IoExtCj135_RamMeas_Info_ast[idxDev_u8][idxEvalRamBuf_u8].stTStmpRead_u8;

                        /* Only if the time stamp is valid, set the read status bit. */
                        if(   rba_IoExtCj135_RamMeas_Info_ast[idxDev_u8][idxEvalRamBuf_u8].stTStmpRead_u8
                           == RBA_IOEXTCJ135_TIMESTAMP_STVALIDITY_SET
                          )
                        {
                            /* time stamp is valid. */
                            /* Set the read status bit.*/
                            rba_IoExtCj135_RamMeas_Info_ast[idxDev_u8][idxEvalRamBuf_u8].stTStmpRead_u8
                                = (  RBA_IOEXTCJ135_TIMESTAMP_STREAD_SET
                                   | RBA_IOEXTCJ135_TIMESTAMP_STVALIDITY_SET
                                  );
                        }
                        numValues_u8 = 2;
                    }
                    break;

                    case RBA_IOEXTCJ135_MEAS_PHI_E:
                    {
                        /* make a copy of the time stamp */
                        tiCpy_u32     = rba_IoExtCj135_RamMeas_Info_ast[idxDev_u8][idxEvalRamBuf_u8].phiEvalTStmp_u32;

                        /* requested value is time stamp */
                        addr_cpu16[0] = (uint16)(tiCpy_u32 &  (uint32)0x0000FFFF);
                        addr_cpu16[1] = (uint16)(tiCpy_u32 >> (uint32)16);

                        /* Copy the status bits to the return value.*/
                        retVal_u32 = (uint32)rba_IoExtCj135_RamMeas_Info_ast[idxDev_u8][idxEvalRamBuf_u8].stPhiTStmpRead_u8;

                        /* Only if the time stamp is valid, set the read status bit. */
                        if(    rba_IoExtCj135_RamMeas_Info_ast[idxDev_u8][idxEvalRamBuf_u8].stPhiTStmpRead_u8
                            == RBA_IOEXTCJ135_PHISTAMP_STVALIDITY_SET
                          )
                        {
                            /* time stamp is valid. */
                            /* Set the read status bit to one.*/
                            rba_IoExtCj135_RamMeas_Info_ast[idxDev_u8][idxEvalRamBuf_u8].stPhiTStmpRead_u8
                                = (  RBA_IOEXTCJ135_PHISTAMP_STREAD_SET
                                   | RBA_IOEXTCJ135_PHISTAMP_STVALIDITY_SET
                                  );
                        }
                        numValues_u8 = 2;
                    }
                    break;

                    case RBA_IOEXTCJ135_MEAS_NUMFAILPOS_E:
                    {
                        /* requested value is failure position */
                        *addr_cpu16 = (uint16)(rba_IoExtCj135_RamMeas_Info_ast[idxDev_u8][idxEvalRamBuf_u8].failpos_u8);
                        /* Copy the status bits to return value. */
                        retVal_u32 = (uint32)( rba_IoExtCj135_GetBit_u8( rba_IoExtCj135_RamMeas_Info_ast[idxDev_u8][idxEvalRamBuf_u8].stflags_u8
                                                                        ,RBA_IOEXTCJ135_RAMBNK_STATUS_MSK
                                                                       )
                                             );

                        numValues_u8 = 1;
                    }
                    break;

                    default:
                    {
                        /* Copy the status bits to return value. */
                        retVal_u32 = (uint32)( rba_IoExtCj135_GetBit_u8( rba_IoExtCj135_RamMeas_Info_ast[idxDev_u8][idxEvalRamBuf_u8].stflags_u8
                                                                        ,RBA_IOEXTCJ135_RAMBNK_STATUS_MSK
                                                                       )
                                             );

                        /* mode register value */
                        /* MR12 RULE 10.5,10.8 VIOLATION: cast to enum value is a confirmed operation in the GetMode Macro here */
                        switch(rba_IoExtCj135_GetMode(ramRxBuf_pau16[RBA_IOEXTCJ135_RAM_ADR_00]))
                        {
                            case RBA_IOEXTCJ135_MODE_SWTON_E:
                            {
                                numValues_u8 = rba_IoExtCj135_GetRamMeas_SwtOn(addr_cpu16, ramIdx_en, idxEvalRamBuf_u8, idxDev_u8);
                            }
                            break;

                            case RBA_IOEXTCJ135_MODE_NORM1_E:
                            {
                                numValues_u8 = rba_IoExtCj135_GetRamMeas_Normal1(addr_cpu16, ramIdx_en, idxEvalRamBuf_u8, idxDev_u8);
                            }
                            break;

                            case RBA_IOEXTCJ135_MODE_NORM2_E:
                            {
                                numValues_u8 = rba_IoExtCj135_GetRamMeas_Normal2(addr_cpu16, ramIdx_en, idxEvalRamBuf_u8, idxDev_u8);
                            }
                            break;

                            case RBA_IOEXTCJ135_MODE_NORM3_E:
                            {
                                numValues_u8 = rba_IoExtCj135_GetRamMeas_Normal3(addr_cpu16, ramIdx_en, idxEvalRamBuf_u8, idxDev_u8);
                            }
                            break;

                            case RBA_IOEXTCJ135_MODE_WRMUP_E:
                            {
                                numValues_u8 = rba_IoExtCj135_GetRamMeas_WrmUp(addr_cpu16, ramIdx_en, idxEvalRamBuf_u8, idxDev_u8);
                            }
                            break;

                            case RBA_IOEXTCJ135_MODE_RST_E:
                            case RBA_IOEXTCJ135_MODE_IDLE_E:
                            case RBA_IOEXTCJ135_MODE_FAIL_E:
                            default:
                            {
                                /* Ideally should not come here */
                                /* set DET error */
                                RBA_IOEXTCJ135_DET_REPORTERROR(RBA_IOEXTCJ135_APP_ID_GET_RAMMEAS,RBA_IOEXTCJ135_E_WRONG_MODE,idxDev_u8)
                            }
                            break;
                        } /*end of switch(mode)*/
                    }
                    break;
                }

                if(ramIdx_en == RBA_IOEXTCJ135_MEAS_MODE_E)
                {
                    /* the mode is read, so set the status of mode read*/
                    rba_IoExtCj135_SetBit_u8( rba_IoExtCj135_RamMeas_Info_ast[idxDev_u8][idxEvalRamBuf_u8].stflags_u8
                                             ,RBA_IOEXTCJ135_RAMBNK_STMODEREAD
                                            );
                }
                else
                {
                    /* check if read bit has been cleared */
                    if(rba_IoExtCj135_TstBitClr_u8( rba_IoExtCj135_RamMeas_Info_ast[idxDev_u8][idxEvalRamBuf_u8].stflags_u8
                                                   ,RBA_IOEXTCJ135_RAMBNK_STMODEREAD
                                                  )
                      )
                    {
                        retVal_u32 |= RBA_IOEXTCJ135_RAMBNK_STDATALOST;
                    }
                }

                if(numValues_u8 == 0)
                {
                    /* if the number of values returned is 0, then indicate that the request is invalid. */
                    rba_IoExtCj135_ClrBit_u32(retVal_u32,(uint32)RBA_IOEXTCJ135_RAMBNK_STVALIDITY);
                }

                /* The number of measurement values returned is stubbed from the 24th to 31st bit of the return value*/
                retVal_u32 |= (uint32)numValues_u8 << RBA_IOEXTCJ135_RAMBNK_NUMMEASVAL_BP;
            }
            else
            {
                /* set return value to E_NOT_OK, unknown signal has been selected */
                xRetVal_u8 = E_NOT_OK;
                /* set DET error */
                RBA_IOEXTCJ135_DET_REPORTERROR( RBA_IOEXTCJ135_APP_ID_GET_RAMMEAS
                                               ,RBA_IOEXTCJ135_E_INIT_FAILED
                                               ,idxDev_u8
                                              )
            }
        }
        else
        {
            /* set return value to E_NOT_OK, unknown signal has been selected */
            xRetVal_u8 = E_NOT_OK;
            /* set DET error */
            RBA_IOEXTCJ135_DET_REPORTERROR( RBA_IOEXTCJ135_APP_ID_GET_RAMMEAS
                                           ,RBA_IOEXTCJ135_E_PARAM_SIGNAL
                                           ,(numChip_cu8-1)
                                          )
        }

        /* copy return value to return pointer value */
        (*retVal_cpu32) = retVal_u32;
    }

    return(xRetVal_u8);
}
#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H


#define  RBA_IOEXTCJ135_START_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H
/**
 **********************************************************************************************************************
 *
 * CJ135 interface for reading revision information of CJ135
 *
 * \param[out]   *retVal_cpu32   Pointer to return value
 * \param[in]    numChip_cu8     Number of selected chip (starts with 1 for device index 0)
 * \return       Std_ReturnType  E_OK in case desired chip exists else E_NOT_OK
 **********************************************************************************************************************
 */
FUNC(Std_ReturnType, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_GetRev( CONSTP2VAR(uint32, AUTOMATIC, RBA_IOEXTCJ135_APPL_DATA) retVal_cpu32
                                                                ,const uint8  numChip_cu8
                                                               )
{
    const rba_IoExtCj135_Pb_tst * Pb_pcst     = rba_IoExtCj135_Pb_pcst;  /* pointer to post build variant */
    uint32                        xRetVal_u32 = 0;
    uint8                         idxDev_u8   = 0;
    Std_ReturnType                xRetVal_u8  = E_OK;

    if( NULL_PTR == retVal_cpu32)
    {
        /* set return value to E_NOT_OK invalid pointer value */
        xRetVal_u8 = E_NOT_OK;
        /* set DET error */
        RBA_IOEXTCJ135_DET_REPORTERROR( RBA_IOEXTCJ135_APP_ID_GET_REV
                                       ,RBA_IOEXTCJ135_E_PARAM_NULL
                                       ,(numChip_cu8-1)
                                      )
    }
    else
    {
        /* external interface, check for valid chip number */
        if ( Efx_IntervalClosed_u32_u8( (uint32)1
                                       ,(uint32)numChip_cu8
                                       ,(uint32)Pb_pcst->numDev_cu8
                                      )
           )
        {
            /* Naming correction as DE uses 1 as first chip and we use 0                    */
            /* decrement numChip_cu8 of the requested device for later usage as array index */
            idxDev_u8 = numChip_cu8 - 1;

            /* check if the device was successfully initialized during normal Ini function */
            if(rba_IoExtCj135_MskNoMatch_u8( rba_IoExtCj135_ChipError_aen[idxDev_u8][RBA_IOEXTCJ135_CHIPERR_DIAG_E]
                                               ,RBA_IOEXTCJ135_REGFAIL_INIT_E
                                              )
              )
            {
                /* copy the values read at initialisation sequence to the return value */
                xRetVal_u32  = rba_IoExtCj135_Rev_au8[idxDev_u8];
                xRetVal_u32 |= ((uint32)rba_IoExtCj135_HWRev_au8[idxDev_u8] << RBA_IOEXTCJ135_HWREV_POS);
                xRetVal_u32 |= ((uint32)rba_IoExtCj135_ChipId_au8[idxDev_u8] << RBA_IOEXTCJ135_CHIPID_POS);
            }
            else
            {
                /* set return value to E_NOT_OK, unknown signal has been selected */
                xRetVal_u8 = E_NOT_OK;
                /* set DET error */
                RBA_IOEXTCJ135_DET_REPORTERROR( RBA_IOEXTCJ135_APP_ID_GET_REV
                                               ,RBA_IOEXTCJ135_E_INIT_FAILED
                                               ,idxDev_u8
                                              )
            }
        }
        else
        {
            /* set return value to E_NOT_OK, unknown signal has been selected */
            xRetVal_u8 = E_NOT_OK;
            /* set DET error */
            RBA_IOEXTCJ135_DET_REPORTERROR( RBA_IOEXTCJ135_APP_ID_GET_REV
                                           ,RBA_IOEXTCJ135_E_PARAM_SIGNAL
                                           ,(numChip_cu8-1)
                                          )
        }
        /* return the found revision information */
        (*retVal_cpu32) = xRetVal_u32;
    }

    return (xRetVal_u8);
} /* end of function rba_IoExtCj135_GetRev */

#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H

/* #endif #if (RBA_IOEXTCJ135_MAX_NUM_DEV > 0) */
#endif

/*! @} */
