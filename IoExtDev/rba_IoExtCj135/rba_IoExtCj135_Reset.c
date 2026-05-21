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
 *    This interface function reads the soft reset state.
 * \n If a soft reset was requested from external function this interface can be used to get the actual state
 *    (see return value).
 *
 * \note If an invalid chip number is requested the return value is set to E_NOT_OK also.
 *
 * \param[in]    numChip_cu8    Chip to be reset (Chip 1 .. 4)
 *                              if numChip_cu8 is set = 0 all chips available are reset.
 * \return       Std_ReturnType E_OK  if chip is available else
 *                              E_NOT_OK  if the chip is not jet available after reset request
 *                              or the chip does not exist.
 **********************************************************************************************************************
 */
FUNC(Std_ReturnType, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_SoftRstGetInfo(const uint8 numChip_cu8)
{
    const rba_IoExtCj135_Pb_tst * Pb_pcst    = rba_IoExtCj135_Pb_pcst;  /* pointer to post build variant */
    uint16                        rstDev_u16 = (uint16)rba_IoExtCj135_RstCtrl_en;
    uint8                         idxDev_u8  = 0;
    Std_ReturnType                xRetVal_u8 = E_OK;

    /* check if reset state of all chips shall be read */
    if(numChip_cu8 == 0)
    {
        /* loop over all devices in system */
        for(idxDev_u8 = 0; idxDev_u8 < Pb_pcst->numDev_cu8; idxDev_u8++)
        {
            /* and check state of reset bit for the selected chip */
            if(   (rba_IoExtCj135_TstBitSet_u16(rstDev_u16,((uint16)RBA_IOEXTCJ135_RST_REQ_0_E << (uint16)idxDev_u8)))
               || (rba_IoExtCj135_TstBitSet_u16(rstDev_u16,((uint16)RBA_IOEXTCJ135_RST_INI_0_E << (uint16)idxDev_u8)))
              )
            {
                /* chip reset not finished */
                xRetVal_u8 = E_NOT_OK;
            }
        }
    }
    else
    {
        /* external interface, check for valid chip number */
        if (numChip_cu8 <= Pb_pcst->numDev_cu8)
        {
            /* Naming correction as DE uses 1 as first chip and we use 0                    */
            /* decrement numChip_cu8 of the requested device for later usage as array index */
            idxDev_u8 = numChip_cu8 - 1;

            /* and check state of reset bit for the selected chip */
            if(   (rba_IoExtCj135_TstBitSet_u16(rstDev_u16,((uint16)RBA_IOEXTCJ135_RST_REQ_0_E << (uint16)idxDev_u8)))
               || (rba_IoExtCj135_TstBitSet_u16(rstDev_u16,((uint16)RBA_IOEXTCJ135_RST_INI_0_E << (uint16)idxDev_u8)))
              )
            {
                /* chip reset not finished */
                xRetVal_u8 = E_NOT_OK;
            }
        }
        else
        {
            /* chip not present */
            xRetVal_u8 = E_NOT_OK;
        }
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
 * This interface function is for request of a soft reset.
 *
 * \param[in]    numChip_cu8    Chip to be reset (Chip 1 .. 4)
 *                              if numChip_cu8 is set = 0 all chips available are reset
 * \return       Std_ReturnType E_OK if chip exists else E_NOT_OK if chip does not exist
 **********************************************************************************************************************
 */
FUNC(Std_ReturnType, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_SoftRst(const uint8 numChip_cu8)
{
    const rba_IoExtCj135_Pb_tst * Pb_pcst    = rba_IoExtCj135_Pb_pcst;  /* pointer to post build variant */
    uint16                        rstDev_u16 = (uint16)RBA_IOEXTCJ135_RST_NONE_E;
    uint8                         idxDev_u8  = 0;
    Std_ReturnType                xRetVal_u8 = E_OK;

    if(rba_IoExtCj135_RstCtrl_en == RBA_IOEXTCJ135_RST_NONE_E)
    {
        /* check if all chips shall be reset */
        if(numChip_cu8 == 0)
        {
            /* loop over all devices in system */
            for(idxDev_u8 = 0; idxDev_u8 < Pb_pcst->numDev_cu8; idxDev_u8++)
            {
                /* and set reset request */
                rba_IoExtCj135_SetBit_u16( rstDev_u16
                                          ,((uint16)RBA_IOEXTCJ135_RST_REQ_0_E << (uint16)idxDev_u8)
                                         );
                /* lock set function (will be unlocked with next INI) */
                rba_IoExtCj135_SetReq_aen[idxDev_u8] = RBA_IOEXTCJ135_SET_SOFT_RESET_E;
            }
        }
        else
        {
            /* external interface, check for valid chip number */
            if (numChip_cu8 <= Pb_pcst->numDev_cu8)
            {
                /* Naming correction as DE uses 1 as first chip and we use 0                    */
                /* decrement numChip_cu8 of the requested device for later usage as array index */
                idxDev_u8 = numChip_cu8 - 1;

                /* and set reset request */
                rba_IoExtCj135_SetBit_u16( rstDev_u16
                                          ,((uint16)RBA_IOEXTCJ135_RST_REQ_0_E << (uint16)idxDev_u8)
                                         );
                /* lock set function (will be unlocked with next INI) */
                rba_IoExtCj135_SetReq_aen[idxDev_u8] = RBA_IOEXTCJ135_SET_SOFT_RESET_E;
            }
            else
            {
                /* chip not present */
                xRetVal_u8 = E_NOT_OK;
            }
        }

        /* write final reset request */
        /* MR12 RULE 10.5 VIOLATION: cast to enum value is a confirmed operation here */
        rba_IoExtCj135_RstCtrl_en = (rba_IoExtCj135_Rst_ten)rstDev_u16;
    }
    else
    {
        /* already a reset request pending */
        xRetVal_u8 = E_NOT_OK;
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
 *    This function executes a soft reset if required
 * \n The function checks the desired soft reset state.
 * \n If a soft reset shall be executed the function sets the appropriate request and triggers to
 *    send the reset frame over SPI.
 * \n Then a re-init sequence is triggered at next call of this function.
 * \n The function detects if all chips have to be reset.
 * \n If so a full reset of all CJ135 chips is performed.
 *
 * \param        - none
 * \return       - none
 **********************************************************************************************************************
 */
FUNC(void, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_SoftReset(void)
{
    const rba_IoExtCj135_Pb_tst * Pb_pcst     = rba_IoExtCj135_Pb_pcst;  /* pointer to post build variant */
    uint16                        rstDev_u16  = (uint16)RBA_IOEXTCJ135_RST_NONE_E;
    uint8                         idxDev_u8   = 0;
    boolean                       valUnused_b = FALSE;

    /* check if a reset request has been processed -> call Init function */
    if(   (rba_IoExtCj135_TstBitSet_u16(rba_IoExtCj135_RstCtrl_en,RBA_IOEXTCJ135_RST_INI_0_1_2_3_E))
       && (rba_IoExtCj135_TstBitSet_u16(rba_IoExtCj135_RstCtrl_en,RBA_IOEXTCJ135_RST_REQ_0_1_2_3_E))
      )
    {
        /* call init function */
        rba_IoExtCj135_Proc_Ini();
    }
    else
    {
        /* loop over all devices in system */
        for(idxDev_u8 = 0; idxDev_u8 < Pb_pcst->numDev_cu8; idxDev_u8++)
        {
            /* prepare bit mask for later check of full reset */
            rba_IoExtCj135_SetBit_u16(  rstDev_u16
                                      ,((uint16)1 << (uint16)idxDev_u8)
                                     );

            /* check if a reset request has been processed clear Init request */
            if(rba_IoExtCj135_TstBitSet_u16(rba_IoExtCj135_RstCtrl_en,((uint16)RBA_IOEXTCJ135_RST_INI_0_E << (uint16)idxDev_u8)))
            {
                /* call eval ini function */
                valUnused_b = rba_IoExtCj135_EvalIni(idxDev_u8);
                /* clear init request */
                /* MR12 RULE 10.1,10.3 VIOLATION: cast to enum value is a confirmed operation in the ClrBit Macro here */
                rba_IoExtCj135_ClrBit_u16( rba_IoExtCj135_RstCtrl_en
                                          ,((uint16)RBA_IOEXTCJ135_RST_INI_0_E << (uint16)idxDev_u8)
                                         );
            }

            /* check if a reset request is present */
            if(rba_IoExtCj135_TstBitSet_u16(rba_IoExtCj135_RstCtrl_en,((uint16)RBA_IOEXTCJ135_RST_REQ_0_E << (uint16)idxDev_u8)))
            {
                /* transmit SPI soft reset request */
                /* check if SPI transmit request has been accepted */
                if(Spi_RbTransmit(rba_IoExtCj135_SoftrstSeq_cas[idxDev_u8][RBA_IOEXTCJ135_SEQ_DIAG_E].SeqId_cu16)==E_OK)
                {
                    /* Disable Bank switch Error check */
                    rba_IoExtCj135_EvalBankSwErr_aen[idxDev_u8] = RBA_IOEXTCJ135_EVAL_OFF_E;
                    /* set init request */
                    /* MR12 RULE 10.1,10.3 VIOLATION: cast to enum value is a confirmed operation in the SetBit Macro here */
                    rba_IoExtCj135_SetBit_u16( rba_IoExtCj135_RstCtrl_en
                                              ,((uint16)RBA_IOEXTCJ135_RST_INI_0_E << (uint16)idxDev_u8)
                                             );
                }
                else /* SPI transfer failed */
                {
                    /* clear reset request */
                    /* MR12 RULE 10.1,10.3 VIOLATION: cast to enum value is a confirmed operation in the ClrBit Macro here */
                    rba_IoExtCj135_ClrBit_u16( rba_IoExtCj135_RstCtrl_en
                                              ,((uint16)RBA_IOEXTCJ135_RST_REQ_0_E << (uint16)idxDev_u8)
                                             );
                    /* unlock lock set function (Ini is not called) */
                    rba_IoExtCj135_SetReq_aen[idxDev_u8] = RBA_IOEXTCJ135_SET_ACPT_WRREQ_E;

                    /* set DET error */
                    RBA_IOEXTCJ135_DET_REPORTERROR(RBA_IOEXTCJ135_APP_ID_SOFTRESET,RBA_IOEXTCJ135_E_SPI_TRANSMIT,idxDev_u8)
                }
            }
        }
    }

    /* since rba_IoExtCj135_SysState_en can be modified by different tasks suspend interrupts */
    /* Enter global Interrupt suspension (Spinlock) */
    SchM_Enter_rba_IoExtCj135_GlobalVariables();

    /* check for full reset */
    if(   (rstDev_u16 != (uint16)RBA_IOEXTCJ135_RST_NONE_E)
       && (rba_IoExtCj135_MskMatch_u16(rba_IoExtCj135_RstCtrl_en,rstDev_u16))
      )
    {
        rba_IoExtCj135_SysState_en = RBA_IOEXTCJ135_SYS_RESET_E;
    }

    /* Release global Interrupt suspension (Spinlock) */
    SchM_Exit_rba_IoExtCj135_GlobalVariables();

    (void)valUnused_b; /* Avoid unused variable warning */
}
#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H

/* #endif #if (RBA_IOEXTCJ135_MAX_NUM_DEV > 0) */
#endif

/*! @} */
