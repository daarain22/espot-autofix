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

/**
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
 *    This function returns the last read value of diag0, diag1, chipstat, dspstat register values.
 * \n It also gives the error information related to interrupts, initialization of the chip,
 *    mode toggle and bank switch errors.
 *
 * <b>Return value *retVal_cpu32 description:</b>
 *               -  bit 0: Availability of new information.
 * \n                     -> 1 = New information available.
 * \n                     -> 0 = No new info available.
 *               -  bit 1: Not used
 *               -  bit 2: SPI error. It is valid only for Diag0, Diag1, CHIP_STAT and DSPSTAT values.
 * \n                     -> 0 = No SPI errors were seen while reading the above mentioned registers.
 * \n                     -> 1 = SPI error occurred while reading the above mentioned registers.
 *
 * <b>Return value *addr_cpu8 description:</b>
 *               -  addr_cpu8[0] = Diag0
 *               -  addr_cpu8[1] = Diag1
 *               -  addr_cpu8[2] = CHIP_STAT
 *               -  addr_cpu8[3] = DSPSTAT
 *               -  addr_cpu8[4] = CHIPERROR - This bit coded information is maintained by the software.
 * \n                            -> 1 = ERROR
 * \n                            -> 0 = No ERROR for all the bits described below.
 *                               - Bit 0: RBA_IOEXTCJ135_CHIPERR_INITFAIL_VAL - Initialization failed i.e.,
 *                                        A SPI error was seen in the initialization sequence.
 *                               - Bit 1: RBA_IOEXTCJ135_CHIPERR_MODEFAIL_VAL - The mode in the ACTMODE register
 *                                        different from what is expected to be present in DSP.
 *                               - Bit 2: RBA_IOEXTCJ135_CHIPERR_BNKSWT_VAL - Every time the RAM measurements are
 *                                        read, the bank index should alternate. If the same bank index
 *                                        is seen during two consecutive interrupts, then there is a bank
 *                                        switch error.
 *               -  addr_cpu8[5] = SysError -> Errors related to the interrupt signal generated
 *                               by CJ135 in system. This error is related to the system and
 *                               not a particular chip.
 *                               - Bit 0: RBA_IOEXTCJ135_IRQErr_STSYS_VAL System status.
 * \n                            -> 1 = System is in active interrupt  mode.
 * \n                            -> 0 = System is in in-active interrupt mode.
 *                               - Bit 1: RBA_IOEXTCJ135_IRQErr_INTSLOW_VAL - The interrupt interval (10msec)
 *                                      is greater than the upper threshold configured.
 * \n                            -> 1 = ERROR
 * \n                            -> 0 = No ERROR
 *                               - Bit 2: RBA_IOEXTCJ135_IRQErr_INTFAST_VAL - The interrupt interval (10msec)
 *                                      is lesser than the lower threshold configured.
 * \n                            -> 1 = ERROR
 * \n                            -> 0 = No ERROR
 *                               - Bit 3: RBA_IOEXTCJ135_IRQErr_NOINT_VAL At least one chip is in an interrupt
 *                                      active mode,
 * \n                            -> 1 = ERROR
 * \n                            -> 0 = No ERROR
 *                               but the controller is not getting the interrupt signal.
 *                               There could be a hardware problem.
 *
 * \param[out]   *retVal_cpu32   Pointer to return value
 * \param[out]   *addr_cpu8      Pointer to which the requested values are copied.
 * \param[in]    numChip_cu8     Number of selected chip (starts with 1 for device 0)
 * \return       Std_ReturnType  E_OK in case desired chip exists else E_NOT_OK
 **********************************************************************************************************************
 */
FUNC(Std_ReturnType, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_GetErrStat_Info( CONSTP2VAR(uint32, AUTOMATIC, RBA_IOEXTCJ135_APPL_DATA) retVal_cpu32
                                                                         ,CONSTP2VAR(uint8, AUTOMATIC, RBA_IOEXTCJ135_APPL_DATA) addr_cpu8
                                                                         ,const uint8  numChip_cu8
                                                                        )
{
    const  rba_IoExtCj135_Pb_tst * Pb_pcst           = rba_IoExtCj135_Pb_pcst;  /* pointer to post build variant */
    rba_IoExtCj135_RegFail_ten     chipError_en      = RBA_IOEXTCJ135_REG_OK_E;
    rba_IoExtCj135_IrqMon_ten      irqErr_en         = RBA_IOEXTCJ135_IRQ_OK_E;
    uint32                         retVal_u32        = 0;
    uint8                          idxDev_u8         = 0;
    uint8                          idxEvalDiaBuf_u8  = 0;
    boolean                        stNewData_b       = FALSE;
    Std_ReturnType                 xRetVal_u8        = E_OK;

    /* check pointer to result buffer */
    if(  ( NULL_PTR == addr_cpu8 )
       ||( NULL_PTR == retVal_cpu32 )
      )
    {
        /* set return value to E_NOT_OK invalid pointer value */
        xRetVal_u8 = E_NOT_OK;
        /* set DET error */
        RBA_IOEXTCJ135_DET_REPORTERROR( RBA_IOEXTCJ135_APP_ID_GET_ERRSTAT_INFO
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

            /* set actual bank */
            rba_IoExtCj135_SetEvalBuf(rba_IoExtCj135_DiagStatus_Reg_ast,idxDev_u8);

            /* copy actual diag status bank */
            idxEvalDiaBuf_u8 = rba_IoExtCj135_GetEvalBuf(rba_IoExtCj135_DiagStatus_Reg_ast,idxDev_u8);

            /***************** content of DIA0 register ****************/
            addr_cpu8[RBA_IOEXTCJ135_DIAG0_INDEX_E] = rba_IoExtCj135_DiagStatus_Reg_ast[idxDev_u8][idxEvalDiaBuf_u8].diag0_u8;

            /***************** content of DIA1 register ****************/
            addr_cpu8[RBA_IOEXTCJ135_DIAG1_INDEX_E] = rba_IoExtCj135_DiagStatus_Reg_ast[idxDev_u8][idxEvalDiaBuf_u8].diag1_u8;

            /***************** content of CHIPSTAT register ************/
            addr_cpu8[RBA_IOEXTCJ135_CHIPSTAT_INDEX_E] = rba_IoExtCj135_DiagStatus_Reg_ast[idxDev_u8][idxEvalDiaBuf_u8].chipstat_u8;

            /***************** content of DSPSTAT register *************/
            addr_cpu8[RBA_IOEXTCJ135_DSPSTAT_INDEX_E] = rba_IoExtCj135_DiagStatus_Reg_ast[idxDev_u8][idxEvalDiaBuf_u8].dspstat_u8;

            /* Enter global Interrupt suspension (Spinlock) */
            SchM_Enter_rba_IoExtCj135_GlobalVariables();

            /****************** Check if New info is available  ******************/
            if(rba_IoExtCj135_DiaReq_aen[idxDev_u8] == RBA_IOEXTCJ135_DIA_NEWDATA_E)
            {
                /****************** content of Chip Error ******************/
                /* Copy chip error (contains SPI TX errors and Ram Bank Errors) */
                chipError_en  = rba_IoExtCj135_ChipError_aen[idxDev_u8][RBA_IOEXTCJ135_CHIPERR_DIAG_E];

                /****************** content of IRQ Error ******************/
                /* get part from DiagStatusReg_Eval (this value is cleared with next call of DiagStatusReg_Eval) */
                irqErr_en = rba_IoExtCj135_IrqErr_en;

                /* clear the IRQ error bits in the global variable */
                rba_IoExtCj135_IrqErr_en = RBA_IOEXTCJ135_IRQ_OK_E;

                /* Except InitError and except the SPI error info, clear the error bits in the global variable */
                /* The SPI error info. This bit is also used by the ACTMode register.*/
                /* MR12 RULE 10.1,10.3 VIOLATION: cast to enum value is a confirmed operation in the ClrBit Macro here */
                rba_IoExtCj135_ClrBit_u8(  rba_IoExtCj135_ChipError_aen[idxDev_u8][RBA_IOEXTCJ135_CHIPERR_DIAG_E]
                                         ,(  ((uint8) RBA_IOEXTCJ135_REGFAIL_MODE_E)
                                           | ((uint8) RBA_IOEXTCJ135_REGFAIL_BNKSWT_E)
                                          )
                                        );


                /* Show diag Data read */
                rba_IoExtCj135_DiaReq_aen[idxDev_u8] = RBA_IOEXTCJ135_DIA_READ_E;

                /* set New Data flag */
                stNewData_b = TRUE;

            }/* End of new info available.*/

            /* Release global Interrupt suspension (Spinlock) */
            SchM_Exit_rba_IoExtCj135_GlobalVariables();

            /* to save run time within the locked section this values are written depend on New Data flag information*/
            if(stNewData_b == TRUE)
            {
                /****************** Set New info bit in return value ******************/
                rba_IoExtCj135_SetBit_u32( retVal_u32
                                          ,RBA_IOEXTCJ135_GETERRSTAT_NEWINFO_MSK
                                         );

                /****************** Set SPI error info in return value ******************/
                if(rba_IoExtCj135_TstBitSet_u8(chipError_en,RBA_IOEXTCJ135_CHIPERR_SPIERR_VAL))
                {
                    rba_IoExtCj135_SetBit_u32( retVal_u32
                                              ,RBA_IOEXTCJ135_GETERRSTAT_SPIERR_MSK
                                             );
                }
            }

            /* build return value */
            addr_cpu8[RBA_IOEXTCJ135_IRQERR_INDEX_E] = (uint8)((uint8)irqErr_en & (uint8)(RBA_IOEXTCJ135_IRQErr_MSK));

            /* Copy all except the new information bit and except the SPI error bit */
            addr_cpu8[RBA_IOEXTCJ135_CHIPERR_INDEX_E] = (uint8)((uint8)chipError_en & (uint8)RBA_IOEXTCJ135_CHIPERR_MSK);
        }
        else
        {
            /* set return value to E_NOT_OK, unknown signal has been selected */
            xRetVal_u8 = E_NOT_OK;
            /* set DET error */
            RBA_IOEXTCJ135_DET_REPORTERROR( RBA_IOEXTCJ135_APP_ID_GET_ERRSTAT_INFO
                                           ,RBA_IOEXTCJ135_E_PARAM_SIGNAL
                                           ,(numChip_cu8-1)
                                          )
        }
        /* copy return value to return pointer value */
        (*retVal_cpu32) = retVal_u32;
    }

    return(xRetVal_u8);

}/* End of rba_IoExtCj135_GetErrStat_Info()*/

#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H

/* #endif #if (RBA_IOEXTCJ135_MAX_NUM_DEV > 0) */
#endif

/*! @} */
