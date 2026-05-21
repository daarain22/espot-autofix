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
#if (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON)
/**********************************************************************************************************************
* Code
**********************************************************************************************************************
*/
#define  RBA_IOEXTCJ950_START_SEC_CODE
#include RBA_IOEXTCJ950_MEMMAP_H
/**
 ******************************************************************************************************************
 *    rba_IoExtCJ950_Prv_TestPulse
 *
 *    search for the testimpulse request and start them.
 *    the search loop over the signal config (which hold all DIO,PWM,CDRV...signals).
 *
 *    Parameters : None
 *
 *    Return Value : Std_ReturnType
 *                  E_OK : Test pulse is requested for any one of the signal
 *                  E_NOT_OK : Test pulse is not requested for any signal
 *
 *******************************************************************************************************************
 */
Std_ReturnType rba_IoExtCj950_Prv_TestPulse(void)
{
    rba_IoExtCj950_DiagStage_tst *xDiagStage_past;
    Std_ReturnType retValue_uo = E_NOT_OK;
    uint8 xMaxValue_u8;
    uint8 xStartValue_u8;
    uint8 xStageFlags_u8;
    uint8 xChipNumber_u8;
    uint8 xPwrStgNumber_u8;
    uint8 idxPwrStage_u8;

    if(rba_IoExtCj950_Prv_GlobalTstPulse_st.xServedSignalId_u8 != RBA_IOEXTCJ950_INVALID_SERVED_SIG_ID)
    {
        /*  fetch the testpulse served Chip number  */
         xChipNumber_u8 = rba_IoExtCj950_Prv_PbConfig_pcst->
                               SignalConfig_pcast[rba_IoExtCj950_Prv_GlobalTstPulse_st.xServedSignalId_u8].chipNum_u8;
         xChipNumber_u8 --;
         /* If signal is pending then do not abort test pulse*/
         if(((rba_IoExtCj950_Prv_VarChipInfo_ast[xChipNumber_u8].xQueueErrorFlags_u8)
                                                            & ((uint8)RBA_IOEXTCJ950_SEND_DIAG_SEQ_PEND_MASK)) == 0u)
         {
             /*  fetch the testpulse served PowerStage number  */
             xPwrStgNumber_u8 = rba_IoExtCj950_Prv_PbConfig_pcst->
                              SignalConfig_pcast[rba_IoExtCj950_Prv_GlobalTstPulse_st.xServedSignalId_u8].pwrStgNum_u8;
             xPwrStgNumber_u8--;
             /* Get the power stage array index */
             idxPwrStage_u8 = ((xChipNumber_u8 * RBA_IOEXTCJ950_NUMPWRSTG)+ xPwrStgNumber_u8);
             xDiagStage_past = &rba_IoExtCj950_Prv_DiagStage_ast[idxPwrStage_u8];
             SchM_Enter_rba_IoExtCj950_GlobalVariables();
             /* Clear DIAREQ,DIARUN,RUN */
             xDiagStage_past->xStageFlags_u8 &= (uint8)~(RBA_IOEXTCJ950_STAGEFLAG_DIAREQ |
                                                         RBA_IOEXTCJ950_STAGEFLAG_DIARUN |
                                                         RBA_IOEXTCJ950_STAGEFLAG_RUN);
             rba_IoExtCj950_Prv_GlobalTstPulse_st.xServedSignalId_u8 = RBA_IOEXTCJ950_INVALID_SERVED_SIG_ID;
             /* Set Abort flag */
             xDiagStage_past->xStageFlags_u8 |= RBA_IOEXTCJ950_STAGEFLAG_ABORT;
             SchM_Exit_rba_IoExtCj950_GlobalVariables();
         }
    }
    /* If any signal has requested for test pulse*/
    if((rba_IoExtCj950_Prv_GlobalTstPulse_st.xTstPulseReqCnt_u8 > 0u)
     &&(rba_IoExtCj950_Prv_GlobalTstPulse_st.xServedSignalId_u8 == RBA_IOEXTCJ950_INVALID_SERVED_SIG_ID))
    {
        xMaxValue_u8 = rba_IoExtCj950_Prv_GlobalTstPulse_st.xMaxValueLoop_u8;
        xStartValue_u8 = rba_IoExtCj950_Prv_GlobalTstPulse_st.xStartValueLoop_u8;
        while ((xMaxValue_u8 > 0) && (retValue_uo == E_NOT_OK))
        {
            /* check range of the stage counter-------------------------------------------------------*/
            if (xStartValue_u8 >= rba_IoExtCj950_Prv_GlobalTstPulse_st.xMaxValueLoop_u8)
            {
                /* reset loopcounter */
                xStartValue_u8 = 0u;
            }
            xChipNumber_u8 = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[xStartValue_u8].chipNum_u8;
            xPwrStgNumber_u8 = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[xStartValue_u8].pwrStgNum_u8;
            /* Chip Number starts with zero */
            xChipNumber_u8--;

            /*Check signal is valid on another post build but not on current working post build*/
            /* Check if a diagnosis command is pending already on the current chip */
            if((xPwrStgNumber_u8 != RBA_IOEXTCJ950_NOT_VALID_POWERSTAGE)
            && (((rba_IoExtCj950_Prv_VarChipInfo_ast[xChipNumber_u8].xQueueErrorFlags_u8)
                                                            & ((uint8)RBA_IOEXTCJ950_SEND_DIAG_SEQ_PEND_MASK)) == 0u))
            {
                /* Powerstage Number starts with zero */
                xPwrStgNumber_u8--;
                /* Get the power stage array index */
                idxPwrStage_u8 = (xChipNumber_u8 * RBA_IOEXTCJ950_NUMPWRSTG)+xPwrStgNumber_u8;
                /* Get the stage flags of the signal */
                xStageFlags_u8 = rba_IoExtCj950_Prv_DiagStage_ast[idxPwrStage_u8].xStageFlags_u8;
                /*   check if testimpulse requested for this signal      */
                if ((xStageFlags_u8 & (RBA_IOEXTCJ950_STAGEFLAG_REQ|
                                       RBA_IOEXTCJ950_STAGEFLAG_RUN|
                                       RBA_IOEXTCJ950_STAGEFLAG_DIAREQ|
                                       RBA_IOEXTCJ950_STAGEFLAG_DIARUN))  == RBA_IOEXTCJ950_STAGEFLAG_REQ )
                {
                    /* Check if timer is available */
                   if (rba_IoExtLib_Timer_Fetch(rba_IoExtCj950_Prv_PbConfig_pcst->extLibTimerId,
                                                rba_IoExtCj950_Prv_GlobalTstPulse_st.xTstPulseReqCnt_u8,
                                                0x2710uL) == E_OK )                      /* use timeout 10ms*/
                   {

                        /* store served id */
                       rba_IoExtCj950_Prv_GlobalTstPulse_st.xServedSignalId_u8 = xStartValue_u8;
                       retValue_uo = E_OK;     /* ok, testimpulse handling started */
                       /* test pulse served --> clear request bit, set Running Bit         */
                       SchM_Enter_rba_IoExtCj950_GlobalVariables();

                       rba_IoExtCj950_Prv_DiagStage_ast[idxPwrStage_u8].xStageFlags_u8
                                                        |= RBA_IOEXTCJ950_STAGEFLAG_RUN;
                       rba_IoExtCj950_Prv_DiagStage_ast[idxPwrStage_u8].xStageFlags_u8 &=
                                                        (uint8)~RBA_IOEXTCJ950_STAGEFLAG_REQ;
                       /* testimpulse served --> decrement request counter  */
                       rba_IoExtCj950_Prv_GlobalTstPulse_st.xTstPulseReqCnt_u8 --;

                       SchM_Exit_rba_IoExtCj950_GlobalVariables();
                       /* Test Pulse start function call*/
                       rba_IoExtCj950_TstPlsActiveState();
                   }
                }
            }
            xMaxValue_u8--;      /* testimpulse served decrement Max Signal request counter */
            xStartValue_u8++;    /* set counter to next power stage(or Signal) */
        } /* end of while ((xMaxValue_u8 > 0) && (retValue_uo == E_NOT_OK))*/
        rba_IoExtCj950_Prv_GlobalTstPulse_st.xStartValueLoop_u8 = xStartValue_u8;
    } /* end of if(rba_IoExtCj950_Prv_GlobalTstPulse_st.xTstPulseReqCnt_u8 > 0) */

    else
    {
        /* no testimpulse request --> nothing to do */
        retValue_uo = E_NOT_OK;
    }
    return retValue_uo;
}
#endif

#define  RBA_IOEXTCJ950_STOP_SEC_CODE
#include RBA_IOEXTCJ950_MEMMAP_H

#endif

