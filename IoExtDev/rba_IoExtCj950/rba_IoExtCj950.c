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
#include "rba_IoExtCj950_Prv.h"

#if (RBA_IOEXTCJ950_CFG_MODULE_ACTIVE == STD_ON)
/*
**********************************************************************************************************************
* Variables
**********************************************************************************************************************
*/
#define  RBA_IOEXTCJ950_START_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCJ950_MEMMAP_H
// Variable to hold the chip error info.
rba_IoExtCj950_VarChipInfo_tst rba_IoExtCj950_Prv_VarChipInfo_ast[RBA_IOEXTCJ950_MAX_DEVICES];

#define  RBA_IOEXTCJ950_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCJ950_MEMMAP_H

#define  RBA_IOEXTCJ950_START_SEC_VAR_INIT_BOOLEAN
#include RBA_IOEXTCJ950_MEMMAP_H

//Variable for distinction between polling mode and interrupt mode
boolean rba_IoExtCj950_Prv_UsePollingMode_b = TRUE;

#define  RBA_IOEXTCJ950_STOP_SEC_VAR_INIT_BOOLEAN
#include RBA_IOEXTCJ950_MEMMAP_H

/*
**********************************************************************************************************************
* Code
**********************************************************************************************************************
*/
#define  RBA_IOEXTCJ950_START_SEC_CODE
#include RBA_IOEXTCJ950_MEMMAP_H
/**
 ******************************************************************************************************************
 *    void rba_IoExtCj950_Proc(void)
 *
 *    This is a cyclic proc and all the cyclic tasks of driver are processed here
 *
 *    Parameters : None
 *
 *    Return Value : None
 *
 *******************************************************************************************************************
 */
void rba_IoExtCj950_Proc(void)
{
    const rba_IoExtCj950_MscCmdCnt_tst * xMscCmdCnt_pcast;
#ifdef rba_IoExtLib_Dev_Cj950
    uint16 extLibDevIdx_u16;
#endif
    uint8 xMaxChips_u8;
    uint8 xChipInfo_u8;
    uint8 idxChip_u8;

#if (RBA_IOEXTCJ950_MAXCDRV_SIGNALS > 0)
    uint8 idxCdrvSig_u8;
#endif
    /* check whether driver is initialized */
    if (NULL_PTR != rba_IoExtCj950_Prv_PbConfig_pcst)
    {
        /* Change the mode from Msc PollingMode to interrupt mode. */
        rba_IoExtCj950_Prv_UsePollingMode_b = FALSE;
        /* fetch the Total number of chips in the selected configuration set */
        xMaxChips_u8 = rba_IoExtCj950_Prv_PbConfig_pcst->numChips_u8;
        for(idxChip_u8=0; idxChip_u8 < xMaxChips_u8; idxChip_u8++)
        {
            xMscCmdCnt_pcast = &rba_IoExtCj950_MscCmdCnt_cast[idxChip_u8];
            xChipInfo_u8 = 0;
            /* Send Out1516 cmd only if this cmd is not in the Msc queue. This cmd is already requested
             * in interface function,  so no need to request once again */
            if(E_OK == rba_IoExtCj950_Prv_CmdErr_Analysis(xMscCmdCnt_pcast->xMscCmd_WrConReg1516_uo, NULL_PTR))
            {
                /*Get the WR_OUT1516 register content from xWrOut1516State_uo and transmit*/
                if(E_NOT_OK != rba_Msc_SetCmdVal(xMscCmdCnt_pcast->xMscCmd_WrConReg1516_uo ,
                                                  (rba_IoExtCj950_Prv_VarChipInfo_ast[idxChip_u8].xWrOut1516State_uo )))
                {
                    if(E_OK != rba_Msc_Transmit(xMscCmdCnt_pcast->xMscCmd_WrConReg1516_uo))
                    {
                        /* Sending failed, set MSC error */
                        xChipInfo_u8 |= RBA_IOEXTCJ950_CHIPERROR_COM;
                    }
                }
            } /* end of if(E_OK == rba_IoExtCj950_Prv_CmdErr_Analysis(xMscCmdCnt_pcast->xMscCmd_WrConReg1516_uo)) */

            /* Write into WR_OUT1516. This command is transmitted above unconditionally to control PS 15 and 16.
             *  Hence need not be transmitted again for SCB Mode change and SwOffDiag Commad */

            /* Transmit OL Diag change cmd configuration if a new request exists */
            if (rba_IoExtCj950_Prv_VarChipInfo_ast[idxChip_u8].xActivateSwOffDiagCmd_b == TRUE)
            {
                if (E_OK != rba_Msc_Transmit(xMscCmdCnt_pcast->xMscCmd_WrConReg3_uo))
                {
                    /* Sending failed, set MSC error */
                    xChipInfo_u8 |= RBA_IOEXTCJ950_CHIPERROR_COM;
                }
                else
                {
                    rba_IoExtCj950_Prv_VarChipInfo_ast[idxChip_u8].xActivateSwOffDiagCmd_b = FALSE;
                }
            } /* end if (rba_IoExtCj950_Prv_VarChipInfo_ast[idxChip_u8].xActivateSwOffDiagCmd_b == TRUE)*/

            /* Transmit SCB mode configuration if a new request exists */
            if (rba_IoExtCj950_Prv_VarChipInfo_ast[idxChip_u8].xActScbSeq_b == TRUE)
            {
                /* Write into Conreg1 corresponds to PS 1-8*/
                /*MISRA RULE 12.4 VIOLATION: Based on Rule 1-4D from coding guideline document, the function in the
                 * right hand operator has no direct side effects on CJ950 driver variables. Hence this usage in
                 * this context is allowed and not critical.*/
                if ((E_OK == rba_Msc_Transmit(xMscCmdCnt_pcast->xMscCmd_WrConReg1_uo))
                    /* Write into Conreg2 corresponds to PS 9-14,17,18*/
                &&  (E_OK == rba_Msc_Transmit(xMscCmdCnt_pcast->xMscCmd_WrConReg2_uo)))
                {
                   rba_IoExtCj950_Prv_VarChipInfo_ast[idxChip_u8].xActScbSeq_b = FALSE;
                }
                else
                {
                    /* Sending failed, set MSC error */
                    xChipInfo_u8 |= RBA_IOEXTCJ950_CHIPERROR_COM;
                }
            } /* end if (rba_IoExtCj950_Prv_VarChipInfo_ast[idxChip_u8].xActScbSeq_b == TRUE)*/

            SchM_Enter_rba_IoExtCj950_GlobalVariables(); // Lock
            rba_IoExtCj950_Prv_VarChipInfo_ast[idxChip_u8].chipErrorInfo_u8 |= xChipInfo_u8;
            SchM_Exit_rba_IoExtCj950_GlobalVariables(); // Unlock

            /* Analyze the diagnosis byte received over MSC for errors     */
            rba_IoExtCj950_Prv_EvalDiagSequence(idxChip_u8);

            /* Stop the measurement and calculate the tested flags for Period n, then store the calculation result*/
#ifdef rba_IoExtLib_Dev_Cj950
            /* Check if ExtLib device Id is valid */
            extLibDevIdx_u16 = rba_IoExtCj950_Prv_PbConfig_pcst->ExtLibDeviceIds_pcast[idxChip_u8].idxExtLibDevice_u16;
            if(RBA_IOEXTCJ950_NO_TSTDFLG_SIGNAL != extLibDevIdx_u16)
            {
                /* Check for com error or diagnosis request command pending in queue and do not call End Measurement*/
                if((rba_IoExtCj950_Prv_VarChipInfo_ast[idxChip_u8].xQueueErrorFlags_u8
                                                        & RBA_IOEXTCJ950_SEND_DIAG_SEQ_ERR_MASK) == 0u)
                {
                    (void)rba_IoExtLib_TstdFlg_MeasurementEnd(rba_IoExtLib_Dev_Cj950,extLibDevIdx_u16);
                }
            }
#endif

            /* Check PM error by Analyze the diagnosis byte received over MSC for errors     */
            rba_IoExtCj950_Prv_UpdKeepAlvErr(idxChip_u8);

            /* Analyze the conreg4 byte received over MSC for errors     */
            rba_IoExtCj950_Prv_EvalConreg4Sequence(idxChip_u8);

        } /* end of for(idxChip_u8=0; idxChip_u8 < xMaxChips_u8; idxChip_u8++) */
#if (RBA_IOEXTCJ950_MAXCDRV_SIGNALS > 0)
        /* If CDRV Signals are present, this CallBack function of the CDRV signals are called*/
        for(idxCdrvSig_u8 = 0; idxCdrvSig_u8 < RBA_IOEXTCJ950_MAXCDRV_SIGNALS; idxCdrvSig_u8++)
        {
            if(NULL_PTR != (&rba_IoExtCj950_Prv_PbConfig_pcst->Cdrv_past[idxCdrvSig_u8])->cdrvCallBack_cfp)
            {
                (&rba_IoExtCj950_Prv_PbConfig_pcst->Cdrv_past[idxCdrvSig_u8])->cdrvCallBack_cfp();
            }
        } /* end of for(idxCdrvSig_u8 = 0; idxCdrvSig_u8 < RBA_IOEXTCJ950_MAXCDRV_SIGNALS; idxCdrvSig_u8++) */
#endif
        /*--------------------------------------------------------------------------------------------*/
        /* check if any testpulse is requested                                                        */
        /*--------------------------------------------------------------------------------------------*/
#if (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON)
        if(rba_IoExtCj950_Prv_TestPulse()== E_NOT_OK)
#endif   /* end of #if (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON) */
        {
            rba_IoExtCj950_Prv_SendDiagSequence(); /* Send the diagsequence if no testpulse is requested */
        } /* end of if(rba_IoExtCj950_Prv_TestPulse()== E_NOT_OK) */
    } /* end of if (NULL_PTR != rba_IoExtCj950_Prv_PbConfig_pcst) */

}

#define  RBA_IOEXTCJ950_STOP_SEC_CODE
#include RBA_IOEXTCJ950_MEMMAP_H

#endif

