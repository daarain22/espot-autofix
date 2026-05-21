/*<RBHead>
*************************************************************************
* *
* ROBERT BOSCH GMBH *
* STUTTGART *
* *
* Alle Rechte vorbehalten - All rights reserved *
* *
*************************************************************************
*************************************************************************
* Administrative Information (automatically filled in by eASEE) *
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

/************************************************************************************************************/
/* Includes                                                                                                 */
/************************************************************************************************************/
#include "common.h"                                                             /* common project specifics */

/************************************************************************************************************/
/* Component Includes                                                                                       */
/************************************************************************************************************/

#include "diaactr_elechbrdgdiag_inf.h"                                                       /* own include */
#include "diaactr_elechbrdgdiag_priv.h"                                               /* own private header */

/************************************************************************************************************/
/*                                                                                                          */
/* DiaActr_ElecHBrdgDiag_RstDfcDeb -- Reset all DFC's except open load DFC                                  */
/* Input parameter - Signal object (pDiagSignal)                                                            */
/*                                                                                                          */
/************************************************************************************************************/
void DiaActr_ElecHBrdgDiag_RstDfcDeb(const DiaActr_ElecHBrdgDiagSigClass_t  * pDiagSignal)
{
    uint8 i_index;

    /* Loop through all error elements */
    for (i_index=0;((i_index < pDiagSignal->nrDiagErr) &&
        (i_index < DIAACTR_ELCHBRDGDIAG_ERRNRMAX) &&
        (pDiagSignal->DiagHBrdgErr[i_index].ErrTyp != DIAACTR_ELECHBRDGDIAG_ERRNONE));i_index++)
    {
        /* DFC's other than open load DFC */
        if (pDiagSignal->DiagHBrdgErr[i_index].ErrTyp != DIAACTR_ELECHBRDGDIAG_ERROPENLOAD)
        {
            /* Debounce reset */
            DSM_ResetDebounce(pDiagSignal->DiagHBrdgErr[i_index].DFCTyp);
        }
        else
        {
            /* do nothing */
        }
    }
}

/************************************************************************************************************/
/*                                                                                                          */
/* DiaActr_ElecHBrdgDiag_RstOLDfcDeb -- Reset Open load DFC                                                 */
/* Input parameter - Signal object  (pDiagSignal)                                                           */
/*                                                                                                          */
/************************************************************************************************************/
void DiaActr_ElecHBrdgDiag_RstOLDfcDeb(const DiaActr_ElecHBrdgDiagSigClass_t  * pDiagSignal)
{
    if (pDiagSignal->i_openload != DIAACTR_ELECHBRDGDIAG_ERRIDXMAX)
    {
        /* Reset DFC */
        DSM_ResetDebounce(pDiagSignal->DiagHBrdgErr[pDiagSignal->i_openload].DFCTyp);
    }
}

/************************************************************************************************************/
/*                                                                                                          */
/* DiaActr_ElecHBrdgDiag_SetOLAbortSt -- Set Open load abort state                                          */
/* Input parameter  - Signal object (pDiagSignal)                                                           */
/* Return value - void                                                                                      */
/*                                                                                                          */
/************************************************************************************************************/
void DiaActr_ElecHBrdgDiag_SetOLAbortSt(DiaActr_ElecHBrdgDiagSigClass_t  * pDiagSignal)
{
    /* Update the open load state with abort */
    pDiagSignal->stOLDiag = DIAACTR_ELECHBRDGDIAG_OLABORT;

    /* Clearing the abort request made from actuator */
    pDiagSignal->stOLAbortReq = FALSE;

    /* Reset DFC */
    DSM_ResetDebounce(pDiagSignal->DiagHBrdgErr[pDiagSignal->i_openload].DFCTyp);
}

/************************************************************************************************************/
/*                                                                                                          */
/* DiaActr_ElecHBrdgDiag_PrmntHotErr -- Determine Permanent error / preliminary heal                        */
/*                                      for short circuit / over temperature                                */
/*                                      called during diagnosis disable / 0x7FFF                            */
/* Input parameter  - Signal object  (pDiagSignal)                                                          */
/*                  - Test flag required (TstFlgReqd)                                                       */
/* Return value - FALSE  Permanent error not detected                                                       */
/* Return value - TRUE  Permanent error detected                                                            */
/*                                                                                                          */
/************************************************************************************************************/

bool DiaActr_ElecHBrdgDiag_PrmntHotErr(const DiaActr_ElecHBrdgDiagSigClass_t  * pDiagSignal,
             uint8 TstFlgReqd)                                  /* Tested flag required                     */
{
    /* Declare the variables */
    DSM_SFCType stDSMSFCTyp;                                    /* DSM SFC state                            */
    uint  stDebSts;                                             /* Debounce status                          */
    bool stPrmntErr;                                            /* Permanent error                          */
    uint8 i_index;                                              /* Array index                              */

    stPrmntErr = FALSE;                                         /* No perm error / pre heal                 */

    /* loop through all error elements */
    for (i_index=0;((i_index < pDiagSignal->nrDiagErr) &&
        (i_index < DIAACTR_ELCHBRDGDIAG_ERRNRMAX) && (stPrmntErr == FALSE));i_index++)
    {
        switch (pDiagSignal->DiagHBrdgErr[i_index].ErrTyp)
        {
            case (DIAACTR_ELECHBRDGDIAG_ERRSCB1):                                  /* SC to battery at OUT1 */
            case (DIAACTR_ELECHBRDGDIAG_ERRSCB2):                                  /* SC to battery at OUT2 */
            case (DIAACTR_ELECHBRDGDIAG_ERRSCG1):                                  /* SC to ground at OUT1  */
            case (DIAACTR_ELECHBRDGDIAG_ERRSCG2):                                  /* SC to ground at OUT2  */
            case (DIAACTR_ELECHBRDGDIAG_ERRSCOL):                                  /* SC over load          */
            case (DIAACTR_ELECHBRDGDIAG_ERROVERT):                                 /* Over temperature      */
            {
                /* Get debounce state */
                stDebSts = DSM_GetDebStatus(pDiagSignal->DiagHBrdgErr[i_index].DFCTyp);

                /* Get Fault Percent */
                stDSMSFCTyp = DSM_GetCheckStatus( pDiagSignal->DiagHBrdgErr[i_index].DFCTyp );

                /* Permanent error / preliminary heal and tested flag not required or DFC tested flag set */
                if (((stDebSts & (DSM_ST_DEB_DEFECT_MSK | DSM_ST_DEB_PRELIM_HEAL_MSK)) != FALSE ) &&
                    ((TstFlgReqd == FALSE) || ((DSM_GetSFCTst(stDSMSFCTyp))== DSM_TST_READY )))
                {
                    stPrmntErr = TRUE; /* Permanent error / preliminary heal */
                }
                else
                {
                    /* do nothing */
                }
                break;
            }
            default:
                break;
        }/* End of Switch case */
    } /* End of for loop */
    return (stPrmntErr);
}

/************************************************************************************************************/
/*                                                                                                          */
/* DiaActr_ElecHBrdgDiag_ErrSts -- Determine error status for short circuit / over temperature /            */
/*                                 open load in normal drive mode                                           */
/* Input parameter - Diagnosis info (tmp_HBrDiagInfo)                                                       */
/*                 - Error type  (ErrTyp)                                                                   */
/* Return value - FALSE  No error                                                                           */
/* Return value - TRUE   Error present                                                                      */
/*                                                                                                          */
/************************************************************************************************************/
bool DiaActr_ElecHBrdgDiag_ErrSts(uint32 tmp_HBrDiagInfo,uint8 ErrTyp)
{
    bool stErr;                                                                     /* Error Status         */

    stErr = FALSE;                                                                  /* No Error             */

    if (tmp_HBrDiagInfo != FALSE)
    {
        switch (ErrTyp)
        {
            /* Short circuit error to Battery at OUT1 */
            case (DIAACTR_ELECHBRDGDIAG_ERRSCB1):
            {
                if (((tmp_HBrDiagInfo & HBR_GEI_ERR_SCB1_MSK) != FALSE) &&
                ((tmp_HBrDiagInfo & HBR_GEI_TF_SCB1_MSK) != FALSE))
                {
                    stErr = TRUE;
                }
                break;
            }
            case (DIAACTR_ELECHBRDGDIAG_ERRSCB2):
            {
                if (((tmp_HBrDiagInfo & HBR_GEI_ERR_SCB2_MSK) != FALSE) &&      /* Short circuit to battery */
                ((tmp_HBrDiagInfo & HBR_GEI_TF_SCB2_MSK) != FALSE))
                {
                    stErr = TRUE;
                }
                break;
            }
            case (DIAACTR_ELECHBRDGDIAG_ERRSCG1):
            {
                if (((tmp_HBrDiagInfo & HBR_GEI_ERR_SCG1_MSK) != FALSE) &&      /* Short circuit to ground  */
                ((tmp_HBrDiagInfo & HBR_GEI_TF_SCG1_MSK) != FALSE))
                {
                    stErr = TRUE;
                }
                break;
            }
            case (DIAACTR_ELECHBRDGDIAG_ERRSCG2):
            {
                if (((tmp_HBrDiagInfo & HBR_GEI_ERR_SCG2_MSK) != FALSE) &&      /* Short circuit to ground  */
                ((tmp_HBrDiagInfo & HBR_GEI_TF_SCG2_MSK) != FALSE))
                {
                    stErr = TRUE;
                }
                break;
            }
            case (DIAACTR_ELECHBRDGDIAG_ERRSCOL):
            {
                if (((tmp_HBrDiagInfo & HBR_GEI_ERR_SCOL_MSK) != FALSE) &&      /* Short circuit overload   */
                ((tmp_HBrDiagInfo & HBR_GEI_TF_SCOL_MSK) != FALSE))
                {
                    stErr = TRUE;
                }
                break;
            }
            case (DIAACTR_ELECHBRDGDIAG_ERROVERT):
            {
                if (((tmp_HBrDiagInfo & HBR_GEI_ERR_OT_MSK) != FALSE) &&        /* Over temperature         */
                ((tmp_HBrDiagInfo & HBR_GEI_TF_OT_MSK) != FALSE))
                {
                    stErr = TRUE;
                }
                break;
            }
            case (DIAACTR_ELECHBRDGDIAG_ERROPENLOAD):
            {
                if (((tmp_HBrDiagInfo & HBR_GEI_ERR_OL_MSK) != FALSE) &&        /* Open load                */
                ((tmp_HBrDiagInfo & HBR_GEI_TF_OL_MSK) != FALSE))
                {
                    stErr = TRUE;
                }
                break;
            }
            default:
                break;
        }
    }
    else
    {
        /* Do Nothing */
    }
return (stErr);
}
/************************************************************************************************************/
/*                                                                                                          */
/* DiaActr_ElecHBrdgDiag_TestPls -- Test pulse related handling function                                    */
/* Input parameters - Signal object  (pDiagSignal)                                                          */
/*                  - Signal parameter object  (SigPrmStruct)                                               */
/*                  - HWE diagnosis info (tmp_HBrDiagInfo)                                                  */
/*                  - Test pulse status (stTestPlsFinshd)                                                   */
/*                                                                                                          */
/************************************************************************************************************/

void DiaActr_ElecHBrdgDiag_TestPls
            (DiaActr_ElecHBrdgDiagSigClass_t  * pDiagSignal,           /* Pointer to Signal object          */
             const DiaActr_ElecHBrdgDiagSigPrmClass_t * SigPrmStruct,  /* Pointer to signal para obj        */
             uint32 tmp_HBrDiagInfo,
             bool stTestPlsFinshd)                              /* Test pulse finished status               */

{
    DSM_SFCType stDSMSFCTyp;                                    /* DSM SFC state                            */
    uint  stCurrDebSts;                                         /* Current Debounce status of signal error  */
    uint stDFCDiMask;                                           /* DFC disable mask                         */
    sint16 tiBtwTest;                                           /* Time between test                        */
    uint8 i_index;                                              /* Array index                              */
    uint8 Reqtstpls;                                            /* Test pulse request                       */
    uint8 tmp_Sts;                                              /* Temprorary variable                      */
    bool tmp_loc;                                               /* Temp local variable                      */
    bool stHotErrtiBtwTest;                                     /* Status of Hot Error time between test    */                         

    Reqtstpls = FALSE;                                          /* Initial Test pulse not requested         */
    tmp_loc   = FALSE;
    stHotErrtiBtwTest = FALSE;                                  /* Initialise to No Hot Error               */

    /* Test pulse requested but not finished */
    if ((pDiagSignal->TestPlsReq != FALSE) && (stTestPlsFinshd == FALSE))
    {
        /* Stop the timer */
        SrvB_StopSWTmrS16(&(pDiagSignal->tmrTiBtwTest));

        /* Test pulse aborted by HWE */
        if (((tmp_HBrDiagInfo & HBR_GEI_TST_ABORT_MSK) != FALSE) || (pDiagSignal->stTestPlsRejctd != FALSE))
        {
            /* Request test pulse */
            tmp_loc = Hbr_ReqTstPulse(pDiagSignal->SigId);

            if (tmp_loc == FALSE)
            {
                /* Test pulse requested and accepted by HWE */
                pDiagSignal->stTestPlsRejctd = FALSE;
            }
            else
            {
                /* Test pulse requested and not accepted by HWE */
                pDiagSignal->stTestPlsRejctd = TRUE;
            }
        }
        else
        {
            /* do nothing */
        }
    }
    else
    {
        /* Test pulse request cleared*/
        pDiagSignal->TestPlsReq = FALSE;

        /* Stop the timer */
        SrvB_StopSWTmrS16(&(pDiagSignal->tmrTstPls));

        /* Clear the Test pulse requested and accepted by HWE */
        pDiagSignal->stTestPlsRejctd = FALSE;

        /* Initialise time between test */
        tiBtwTest = FALSE;

        /* Loop through the error elements */
        for (i_index=0;((i_index < pDiagSignal->nrDiagErr) &&
             (i_index < DIAACTR_ELCHBRDGDIAG_ERRNRMAX) ) ; i_index++)
        {
            switch (pDiagSignal->DiagHBrdgErr[i_index].ErrTyp)
            {
                case (DIAACTR_ELECHBRDGDIAG_ERRSCB1):                          /* SC to battery at OUT1 */
                case (DIAACTR_ELECHBRDGDIAG_ERRSCB2):                          /* SC to battery at OUT2 */
                case (DIAACTR_ELECHBRDGDIAG_ERRSCG1):                          /* SC to ground at OUT1  */
                case (DIAACTR_ELECHBRDGDIAG_ERRSCG2):                          /* SC to ground at OUT2  */
                case (DIAACTR_ELECHBRDGDIAG_ERRSCOL):                          /* SC over load          */
                case (DIAACTR_ELECHBRDGDIAG_ERROVERT):                         /* Over temperature      */
                case (DIAACTR_ELECHBRDGDIAG_ERROPENLOAD):                      /* Open Load active mode */
                {
                    if ((pDiagSignal->DiagHBrdgErr[i_index].ErrTyp ==          /* Open load error       */
                              DIAACTR_ELECHBRDGDIAG_ERROPENLOAD) &&            /* Switch off mode       */
                              (pDiagSignal->stOLDiagMode == DIAACTR_ELECHBRDGDIAG_OLMODSWTOFF))
                    {
                        /* do nothing */
                    }
                    else
                    {
                        /* Get Fault Percent */
                        stDSMSFCTyp = DSM_GetCheckStatus( pDiagSignal->DiagHBrdgErr[i_index].DFCTyp );

                        /* Get debounce status */
                        stCurrDebSts = DSM_GetDebStatus(pDiagSignal->DiagHBrdgErr[i_index].DFCTyp);

                        /* Check the status of Disable mask */
                        stDFCDiMask =
                           DSM_GetDFCDisblSt(DSM_DFCTypeToIdx(pDiagSignal->DiagHBrdgErr[i_index].DFCTyp));

                        /* DFC is disabled permanently or due to certain conditions  */
                        if ((((stCurrDebSts & (DSM_ST_DEB_PRELIM_DEF_MSK | DSM_ST_DEB_PRELIM_HEAL_MSK |
                                DSM_ST_DEB_DEFECT_MSK)) == FALSE)) &&
                                (((stDFCDiMask & DSM_ST_DFC_DYN_DISBL_MSK ) != FALSE) ||
                                ((stDFCDiMask & DSM_ST_DFC_STAT_DISBL_MSK) != FALSE)))
                        {
                            if (DiaActr_ElecHBrdgDiag_ErrSts(pDiagSignal->SigErrInfo,
                                        pDiagSignal->DiagHBrdgErr[i_index].ErrTyp) != FALSE)
                            {
                                /* If DFC is disabled and error in HWE then initially request test pulse*/
                                if (pDiagSignal->stIniTestPls == FALSE)
                                {
                                    tiBtwTest = FALSE;
                                    pDiagSignal->stIniTestPls = TRUE;
                                }
                                else
                                {
                                    /* Time between test during Preliminary error /Preliminary heal */
                                    tiBtwTest = SigPrmStruct->tiBtwTestPrel_C;
                                }
                                break;
                            }
                            else
                            {
                                /* Do nothing */
                            }
                        } /* preliminary error or preliminary heal or 100% fault but not permanent error*/
                        else if (((stCurrDebSts & (DSM_ST_DEB_PRELIM_DEF_MSK |
                                DSM_ST_DEB_PRELIM_HEAL_MSK)) != FALSE) ||
                                ((DSM_GetSFCErr( stDSMSFCTyp ) == DSM_FAULT_PERCENT_100) &&
                                ((stCurrDebSts & DSM_ST_DEB_DEFECT_MSK) == FALSE)))
                        {
                            /* Time between test during Preliminary error /Preliminary heal */
                            tiBtwTest = SigPrmStruct->tiBtwTestPrel_C;
                            break;
                        }       /* Permanent error and DFC tested flag not set and DFC is enabled */
                        else if  (((stCurrDebSts & DSM_ST_DEB_DEFECT_MSK) != FALSE) &&
                                  ((DSM_GetSFCTst(stDSMSFCTyp))== DSM_TST_NOT_READY ) && 
                                  ((stDFCDiMask & DSM_ST_DFC_DYN_DISBL_MSK ) == FALSE) &&
                                  ((stDFCDiMask & DSM_ST_DFC_STAT_DISBL_MSK) == FALSE))
                        {
                            /* Time between test during Preliminary error /Preliminary heal */
                            tiBtwTest = SigPrmStruct->tiBtwTestPrel_C;
                            break;
                        }
                        else if (((stCurrDebSts & DSM_ST_DEB_DEFECT_MSK) != FALSE) &&/* Permanent error */
                                (stHotErrtiBtwTest == FALSE))
                        {
                            if (pDiagSignal->DiagHBrdgErr[i_index].ErrTyp !=
                                DIAACTR_ELECHBRDGDIAG_ERROPENLOAD)
                            {
                                /* Time between test during Permanent error */
                                tiBtwTest = SigPrmStruct->tiBtwTestPrmnt_C;
                                
                                /* Set Hot Error time between test */
                                stHotErrtiBtwTest = TRUE;
                            }
                            else
                            {
                                /* Time between test for open load in active mode */
                                tiBtwTest = SigPrmStruct->tiBtwTestPrmntOL_C;
                            }
                        }
                        else
                        {
                            /* do nothing */
                        }
                        break;
                    }
                }
                default:
                    break;
            } /* End of switch case */
        } /* End of for loop */

        if ((tiBtwTest == FALSE) ||
            (pDiagSignal->TestPlsRqrd != FALSE))
        {
            /* Test pulse requested */
            Reqtstpls = TRUE;

            /* Stop the timer */
            SrvB_StopSWTmrS16(&(pDiagSignal->tmrTiBtwTest));

            /* Clear test pulse required */
            pDiagSignal->TestPlsRqrd = FALSE;
        }
        else
        {
            /* If timer for Time between test is running */
            if (SrvB_TestSWTmrS16(&(pDiagSignal->tmrTiBtwTest))==FALSE)
            {
                /* Check if time between test is over */
                if (SrvB_DiffSWTmrS16(&(pDiagSignal->tmrTiBtwTest)) >= tiBtwTest)
                {
                    /* Stop the timer */
                    SrvB_StopSWTmrS16(&(pDiagSignal->tmrTiBtwTest));

                    /* Test pulse requested */
                    Reqtstpls = TRUE;
                }
                else
                {
                    /* do nothing */
                }
            }
            else
            {
                /* Start the timer for Time between test */
                SrvB_StartSWTmrS16(&(pDiagSignal->tmrTiBtwTest));
            }
        }
        if (Reqtstpls != FALSE)
        {
            /* Request test pulse */
            tmp_Sts = Hbr_ReqTstPulse(pDiagSignal->SigId);

            /* Test pulse requested and accepted by HWE */
            pDiagSignal->stTestPlsRejctd = FALSE;

            if (tmp_Sts != FALSE)
            {
                /* Test pulse requested but rejected by HWE */
                pDiagSignal->stTestPlsRejctd = TRUE;
            }
            else
            {
                /* Do nothing */
            }

            /* Update test pulse request */
            pDiagSignal->TestPlsReq = TRUE;

            /* Start the timer for Test pulse */
            SrvB_StartSWTmrS16(&(pDiagSignal->tmrTstPls));
        }
        else
        {
            /* do nothing */
        }
    } /* Test Pulse finished */
}

/************************************************************************************************************/
/*                                                                                                          */
/* DiaActr_ElecHBrdgDiag_AnyHotErr - Check for any short circuit /OT error                                  */
/* Input parameter - Signal object (pDiagSignal)                                                            */
/*                 - HWE info (tmp_HBrDiagInfo)                                                             */
/* Interface returns the following values                                                                   */
/* Return value - FALSE - No error detected                                                                 */
/* Return value - TRUE - Error detected                                                                     */
/*                                                                                                          */
/************************************************************************************************************/

bool DiaActr_ElecHBrdgDiag_AnyHotErr
            (const DiaActr_ElecHBrdgDiagSigClass_t * pDiagSignal,           /* Pointer to Signal object     */
            uint32 tmp_HBrDiagInfo)                                         /* HWE diagnosis info           */
{
    /* Declare variables */
    DSM_SFCType stDSMSFCTyp;                                                /* DSM SFC state                */
    uint stDFCDiMask;                                                       /* DFC disable mask             */
    uint stCurrDebSts;                                                      /* Debounce status              */
    bool stAnyHotErr;                                                       /* Any hot error status         */
    uint8 i_index;                                                          /* Array index                  */

    /* Initialise variables */
    stAnyHotErr = FALSE;                                                    /* No hot error                 */

    /* Error elements should not exceed the maximum errors supported by diagnosis software */
    for (i_index=0;((i_index < pDiagSignal->nrDiagErr) &&
        (i_index < DIAACTR_ELCHBRDGDIAG_ERRNRMAX) && (stAnyHotErr==FALSE)) ; i_index++)
    {
        switch (pDiagSignal->DiagHBrdgErr[i_index].ErrTyp)
        {
            case (DIAACTR_ELECHBRDGDIAG_ERRSCB1):                                  /* SC to battery at OUT1 */
            case (DIAACTR_ELECHBRDGDIAG_ERRSCB2):                                  /* SC to battery at OUT2 */
            case (DIAACTR_ELECHBRDGDIAG_ERRSCG1):                                  /* SC to ground at OUT1  */
            case (DIAACTR_ELECHBRDGDIAG_ERRSCG2):                                  /* SC to ground at OUT2  */
            case (DIAACTR_ELECHBRDGDIAG_ERRSCOL):                                  /* SC over load          */
            case (DIAACTR_ELECHBRDGDIAG_ERROVERT):                                 /* Over temperature      */
            {
                /* Get debounce state */
                stCurrDebSts = DSM_GetDebStatus(pDiagSignal->DiagHBrdgErr[i_index].DFCTyp);

                /* Get Fault Percent */
                stDSMSFCTyp = DSM_GetCheckStatus(pDiagSignal->DiagHBrdgErr[i_index].DFCTyp );

                /* Check the status of Disable mask */
                stDFCDiMask =
                           DSM_GetDFCDisblSt(DSM_DFCTypeToIdx(pDiagSignal->DiagHBrdgErr[i_index].DFCTyp));

                /* No error and if DFC is disabled permanently or due to certain conditions  */
                if (((stCurrDebSts &(DSM_ST_DEB_PRELIM_DEF_MSK | DSM_ST_DEB_PRELIM_HEAL_MSK |
                        DSM_ST_DEB_DEFECT_MSK)) == FALSE) && (((stDFCDiMask &
                        DSM_ST_DFC_DYN_DISBL_MSK) != FALSE) ||
                        ((stDFCDiMask & DSM_ST_DFC_STAT_DISBL_MSK) != FALSE)))
                {
                    if (DiaActr_ElecHBrdgDiag_ErrSts(pDiagSignal->SigErrInfo,
                                pDiagSignal->DiagHBrdgErr[i_index].ErrTyp) != FALSE)
                    {
                        stAnyHotErr = TRUE;                                        /* Hot error present */
                    }
                    else if (((DSM_GetSFCErr( stDSMSFCTyp ) == DSM_FAULT_PERCENT_100) ||
                            (DSM_GetSFCErr( stDSMSFCTyp ) == DSM_FAULT_PERCENT_25)) &&
                            (pDiagSignal->TestPlsRqrd != FALSE) &&
                            (pDiagSignal->stDiagRes == DIAACTR_ELECHBRDGDIAG_RESOK))
                    {
                        stAnyHotErr = TRUE;                                        /* Hot error present */
                    }
                    else if ((pDiagSignal->stDiagRes != DIAACTR_ELECHBRDGDIAG_RESOK) &&
                            ((DiaActr_ElecHBrdgDiag_ErrSts(tmp_HBrDiagInfo,
                             pDiagSignal->DiagHBrdgErr[i_index].ErrTyp) != FALSE) ||
                             ((DSM_GetSFCErr( stDSMSFCTyp ) == DSM_FAULT_PERCENT_100) ||
                            (DSM_GetSFCErr( stDSMSFCTyp ) == DSM_FAULT_PERCENT_25))))
                    {
                        stAnyHotErr   = TRUE;                                      /* Hot error present */
                    }
                    else
                    {
                        /* Do nothing */
                    }
                }
                /* Preliminary error /preliminary heal /permanent error */
                else if ((stCurrDebSts & (DSM_ST_DEB_PRELIM_DEF_MSK | DSM_ST_DEB_PRELIM_HEAL_MSK |
                    DSM_ST_DEB_DEFECT_MSK)) != FALSE)
                {
                    stAnyHotErr   = TRUE;   /* Hot error present */
                }
                else if ((pDiagSignal->DiagHBrdgErr[i_index].ErrTyp !=           /* Short circuit Error */
                          DIAACTR_ELECHBRDGDIAG_ERROVERT) &&
                         (DSM_GetSFCErr( stDSMSFCTyp ) == DSM_FAULT_PERCENT_25))        /*Fault perc 25 */
                {
                    stAnyHotErr   = TRUE;   /* Hot error present */
                }
                else if (DSM_GetSFCErr( stDSMSFCTyp ) == DSM_FAULT_PERCENT_100)         /*Fault perc 100*/
                {
                    stAnyHotErr   = TRUE;   /* Hot error present */
                }
                else if (pDiagSignal->stDiagRes != DIAACTR_ELECHBRDGDIAG_RESOK)
                {
                    if (DiaActr_ElecHBrdgDiag_ErrSts(tmp_HBrDiagInfo,
                            pDiagSignal->DiagHBrdgErr[i_index].ErrTyp) != FALSE)
                    {
                        stAnyHotErr   = TRUE;                                      /* Hot error present */
                    }
                    else
                    {
                        /* Do nothing */
                    }
                }
                else
                {
                    /* do nothing */
                }
                break;
            }
            default:
                break;
        } /* End of switch */
    } /* End of while loop */
    return (stAnyHotErr);
}

/************************************************************************************************************/
/*                                                                                                          */
/* DiaActr_ElecHBrdgDiag_OpenLoad -- Internal function for open load diagnosis                              */
/* Input parameters - Signal object  (pDiagSignal)                                                          */
/*                  - Signal parameter object  (SigPrmStruct)                                               */
/*                  - Error information  (tmp_HBrDiagInfo)                                                  */
/*                  - OL abort reason  (OlAbortReas)                                                        */
/*                  - Scheduling time  (dT)                                                                 */
/* Return value - Indicates whether then H-Bridge output is controlled by diagnosis                         */
/*                            software or not (stDiagCtrl)                                                  */
/*                                                                                                          */
/************************************************************************************************************/

uint8 DiaActr_ElecHBrdgDiag_OpenLoad
            (DiaActr_ElecHBrdgDiagSigClass_t  * pDiagSignal,            /* Pointer to Signal object         */
             const DiaActr_ElecHBrdgDiagSigPrmClass_t * SigPrmStruct,         /* Pointer to signal para obj */
             uint32 *tmp_HBrDiagInfo,                                   /* Error information                */
             uint8 *OlAbortReas,                                        /* Open load abort reason           */
             sint32 dT)
{
    DSM_SFCType stDSMSFCTyp;                                            /* DSM SFC state                    */
    uint stCurrDebSts;                                                  /* Debounce status of error         */
    uint8 swtoffretval;                                                 /* Return value of switch off mode  */
    uint8 retval;                                                       /* Diagnosis control return         */
    bool stAbort;                                                       /* Open load abort status           */

    stAbort = FALSE;                                                      /* Open load diagnosis not aborted  */

    /* Diagnosis controlled by software */
    retval = DIAACTR_ELECHBRDGDIAG_CTRLSWTOFFDIAG;

    /* Read error information */
    *tmp_HBrDiagInfo = Hbr_GetDiagInfo(pDiagSignal->SigId,TRUE);

    if (pDiagSignal->TestPlsReq != FALSE)
    {
        /* Test pulse flag set or test flag aborted or bits related to test pulse is cleared */
        if (((*tmp_HBrDiagInfo & HBR_GEI_TST_FI_MSK) != FALSE) ||
            ((*tmp_HBrDiagInfo & HBR_GEI_TST_ABORT_MSK) != FALSE) ||
            ((*tmp_HBrDiagInfo & HBR_GEI_TST_MSK) == FALSE))
        {
            /* Clear test pulse request */
            pDiagSignal->TestPlsReq = FALSE;
        }
        else
        {
            /* do nothing */
        }
    }

    switch (pDiagSignal->stOLDiag)
    {
        case (DIAACTR_ELECHBRDGDIAG_OLREQD):                            /* Open load requested              */
        {
            /* Stop the timer for short circuit diagnosis */
            SrvB_StopSWTmrS16(&(pDiagSignal->tmrTiBtwTest));

            /* Stop the timer for test pulse */
            SrvB_StopSWTmrS16(&(pDiagSignal->tmrTstPls));

            /* Reset all DFC's except Open load DFC */
            DiaActr_ElecHBrdgDiag_RstDfcDeb(pDiagSignal);

            /* Clear status for test pulse running not complete */
            pDiagSignal->StsTestPlsRunngNotCmpl = FALSE;

            /* Test pulse requested and accepted by HWE */
            pDiagSignal->stTestPlsRejctd = FALSE;
            
            /* Clear status of initialise test pulse */
            pDiagSignal->stIniTestPls = FALSE;

            /* Test Pulse Required */
            pDiagSignal->TestPlsRqrd = FALSE;

            /* Call switch off mode diagnosis */
            swtoffretval = Hbr_ReqSwtOffMode_Diag(pDiagSignal->SigId);

            /* Clear normal error information */
            pDiagSignal->SigErrInfo = FALSE;

            /* Switch off mode diagnosis not accepted */
            if (swtoffretval == FALSE)
            {
                /* Set Open load diagnosis abort state */
                DiaActr_ElecHBrdgDiag_SetOLAbortSt(pDiagSignal);

                /*Update the reason for OL abort */
                *OlAbortReas = DIAACTR_ELECHBRDGDIAG_REAS_OLABORT_SWTOFFMODREQREJ;

                /* Abort Open load diagnosis */
                stAbort = TRUE;
            }
            else    /* Switch off mode diagnosis accepted */
            {
                /* Start the timer for normal diagnosis */
                SrvB_StartSWTmrS16(&(pDiagSignal->tmrTiBtwTest));

                /* OL diagnosis is running */
                pDiagSignal->stOLDiag = DIAACTR_ELECHBRDGDIAG_OLRUNNG;

                /* OL diagnosis in normal duration */
                pDiagSignal->stAddOLDiag = DIAACTR_ELECHBRDGDIAG_OLDIAGDURN;

                /* Clear */
                pDiagSignal->OLSigErrInfo = FALSE;
            }
            break;
        }
        case (DIAACTR_ELECHBRDGDIAG_OLRUNNG):                           /* Open load running                */
        {
            /* Open load tested flag from HWE is set */
            if (((*tmp_HBrDiagInfo) & HBR_GEI_TF_OL_MSK) != FALSE)
            {
                /* Store diagnosis information */
                pDiagSignal->OLSigErrInfo = *tmp_HBrDiagInfo;

                if (pDiagSignal->stOlTestFlg == FALSE)
                {
                    pDiagSignal->stOlTestFlg = TRUE;
                }
                else
                {
                    /* Do nothing */
                }
            }
            else
            {
                /* Discard the error information */
            }

            /* Communication error then clear previous result */
            if (((*tmp_HBrDiagInfo) & HBR_GEI_ERR_COM_MSK) != FALSE)
            {
                pDiagSignal->OLSigErrInfo = FALSE;
            }
            else
            {
                /* Do nothing */
            }

            /* Switch off mode diagnosis aborted */
            if (((*tmp_HBrDiagInfo) & HBR_GEI_SWOFF_ABORT_MSK) != FALSE)
            {
                /* Update the reason for OL abort */
                *OlAbortReas=DIAACTR_ELECHBRDGDIAG_REAS_OLABORT_SWTOFFMODABORT;
            }
            else if (pDiagSignal->stOLAbortReq == TRUE)
            {
                /* Update the reason for OL abort */
                *OlAbortReas = DIAACTR_ELECHBRDGDIAG_REAS_OLABORT_ABORTREQD;
            }
            else
            {
                /* Do nothing */
            }

            /* Open load abort requested  or switch off mode diagnosis aborted */
            if ((pDiagSignal->stOLAbortReq == TRUE)||(((*tmp_HBrDiagInfo) & HBR_GEI_SWOFF_ABORT_MSK) !=FALSE))
            {
               /* Set Open load diagnosis abort state */
                DiaActr_ElecHBrdgDiag_SetOLAbortSt(pDiagSignal);

                /* Clear Open load test flag */
                pDiagSignal->stOlTestFlg = FALSE;
            }
            else
            {
                /* Open load tested flag set from HWE is set */
                if ((pDiagSignal->OLSigErrInfo & HBR_GEI_TF_OL_MSK) != FALSE)
                {
                    stCurrDebSts=DSM_DebRepCheck(pDiagSignal->DiagHBrdgErr[pDiagSignal->i_openload].DFCTyp,
                        (((pDiagSignal->OLSigErrInfo & HBR_GEI_ERR_OL_MSK) == FALSE) ?
                        DSM_FAULT_PERCENT_00 : DSM_FAULT_PERCENT_100),
                        0,
                        (uint32) dT);
                }
                else
                {
                    /* Get the debounce state. */
                    stCurrDebSts =DSM_GetDebStatus(pDiagSignal->DiagHBrdgErr[pDiagSignal->i_openload].DFCTyp);
                    /* Tested flag for open load not set so NO reporting of errors */
                }

                /* Get Fault Percent */
                stDSMSFCTyp = DSM_GetCheckStatus(pDiagSignal->DiagHBrdgErr[pDiagSignal->i_openload].DFCTyp );

                /* Open load diagnosis in normal duration */
                if (pDiagSignal->stAddOLDiag == DIAACTR_ELECHBRDGDIAG_OLDIAGDURN)
                {
                    /* Check if the Open load diagnosis duration is elapsed */
                    if (SrvB_DiffSWTmrS16(&(pDiagSignal->tmrTiBtwTest)) >= SigPrmStruct->tiOpenLoadDiagDurn_C)
                    {
                        /* Tested flag from HWE for open load not set during the normal OL diagnosis*/
                        if (pDiagSignal->stOlTestFlg == FALSE)
                        {
                            /* OL diagnosis aborted */
                            pDiagSignal->stOLDiag = DIAACTR_ELECHBRDGDIAG_OLABORT;

                            /* Update reason for OL abort */
                            *OlAbortReas = DIAACTR_ELECHBRDGDIAG_REAS_OLABORT_OLTSTDFLGNOTSET;

                            /* Debounce reset */
                            DSM_ResetDebounce(pDiagSignal->DiagHBrdgErr[pDiagSignal->i_openload].DFCTyp);
                        }
                        else if (((stCurrDebSts & (DSM_ST_DEB_PRELIM_DEF_MSK |
                                DSM_ST_DEB_PRELIM_HEAL_MSK)) != FALSE) ||
                                ((DSM_GetSFCTst(stDSMSFCTyp)) == DSM_TST_NOT_READY ))/* DFC tst flag not set*/
                        {
                            /* Restart the timer for extended duration */
                            SrvB_StartSWTmrS16(&(pDiagSignal->tmrTiBtwTest));

                            /* OL diagnosis moving to extended duration */
                            pDiagSignal->stAddOLDiag = DIAACTR_ELECHBRDGDIAG_OLEXTDDURN;
                        }
                        else  /* Open load diagnosis is over */
                        {
                            /* OL diagnosis is over */
                            pDiagSignal->stOLDiag = DIAACTR_ELECHBRDGDIAG_OLOVER;
                        }
                        /* Clear Open load test flag */
                        pDiagSignal->stOlTestFlg = FALSE;
                    }
                    else
                    {
                        /* do nothing */
                    }
                }
                else if (pDiagSignal->stAddOLDiag == DIAACTR_ELECHBRDGDIAG_OLEXTDDURN)
                {
                    /* Check debounce is still active */
                    if (((stCurrDebSts & (DSM_ST_DEB_PRELIM_DEF_MSK |DSM_ST_DEB_PRELIM_HEAL_MSK)) != FALSE) ||
                        ((DSM_GetSFCTst(stDSMSFCTyp))== DSM_TST_NOT_READY )) /* DFC tst flag not set */
                    {
                        /* Check if the Open load diagnosis extended duration is elapsed */
                        if (SrvB_DiffSWTmrS16(&(pDiagSignal->tmrTiBtwTest)) >=
                            SigPrmStruct->tiExtdOpenLoadDiagDurn_C)
                        {
                            /* OL diagnosis aborted */
                            pDiagSignal->stOLDiag = DIAACTR_ELECHBRDGDIAG_OLABORT;

                            /* Update reason for OL abort */
                            *OlAbortReas = DIAACTR_ELECHBRDGDIAG_REAS_OLABORT_DEBACTVEXTD;

                            /* Debounce reset */
                            DSM_ResetDebounce(pDiagSignal->DiagHBrdgErr[pDiagSignal->i_openload].DFCTyp);
                        }
                        else
                        {
                            /* do nothing */
                        }
                    }
                    else  /* Debounce not active then stop open load diagnosis */
                    {
                        /* OL diagnosis is over */
                        pDiagSignal->stOLDiag = DIAACTR_ELECHBRDGDIAG_OLOVER;
                    }
                }
                else
                {
                    /* do nothing */
                }
            }

            if ((pDiagSignal->stOLDiag == DIAACTR_ELECHBRDGDIAG_OLOVER) ||
                (pDiagSignal->stOLDiag == DIAACTR_ELECHBRDGDIAG_OLABORT))
            {
                /* Stop the timer */
                SrvB_StopSWTmrS16(&(pDiagSignal->tmrTiBtwTest));

                /* OL diagnosis not running */
                pDiagSignal->stAddOLDiag = DIAACTR_ELECHBRDGDIAG_OLDIAGNOTRUNNG;

                /* Clear the error information */
                pDiagSignal->OLSigErrInfo = FALSE;

                /* To terminate switchoff mode diagnosis at HWE */
                PARAM_UNUSED(Hbr_SwitchOn(pDiagSignal->SigId));

                /* To keep the powerstage off at end of open load diagnosis */
                PARAM_UNUSED(Hbr_SwitchOff(pDiagSignal->SigId));

                /* Abort Open load diagnosis */
                stAbort = TRUE;
            }
            break;
        }
        default:
            break;
    }
    /* Aborting of Open load diagnosis */
    if (stAbort != FALSE)
    {
        /* Check for any SC/ OT error */
        if (DiaActr_ElecHBrdgDiag_AnyHotErr(pDiagSignal,*tmp_HBrDiagInfo))
        {
            /* Switch off */
            retval = DIAACTR_ELECHBRDGDIAG_CTRLSWTOFF;
        }
        else
        {
            /* Diagnosis not controlled by software */
            retval = DIAACTR_ELECHBRDGDIAG_CTRLNOT;
        }
        /* Open load diagnosis state and the error information from HWE is not OK */
        pDiagSignal->stDiagRes = DIAACTR_ELECHBRDGDIAG_RESNOTOK;
    }
    return (retval);
}

/************************************************************************************************************/
/*                                                                                                          */
/* DiaActr_ElecHBrdgDiag_HndlgDiagInfoDis -- Internal function for handling diagnosis info when             */
/*                                           diagnosis is disabled                                          */
/* Input parameter - Signal object  (pDiagSignal)                                                           */
/* Return type     - Error information                                                                      */
/*                                                                                                          */
/************************************************************************************************************/

uint32 DiaActr_ElecHBrdgDiag_HndlgDiagInfoDis(DiaActr_ElecHBrdgDiagSigClass_t  * pDiagSignal)
{
    uint32 SigErrInfo_loc;                                                          /* Error information    */

    if (pDiagSignal->TestPlsReq != FALSE)                                           /* Test pulse requested */
    {
        /* Read test pulse diagnosis information from H-Bridge through HWE HBr interface    */
        SigErrInfo_loc=Hbr_GetDiagInfo(pDiagSignal->SigId,FALSE);

        if (((SigErrInfo_loc & HBR_GEI_TST_FI_MSK) != FALSE) ||
           ((SigErrInfo_loc & HBR_GEI_TST_ABORT_MSK) != FALSE) ||
           ((SigErrInfo_loc & HBR_GEI_TST_MSK) == FALSE))
        {
            pDiagSignal->TestPlsReq = FALSE;                                    /* Clear test pulse request */
        }
        else
        {
            /* do nothing */
        }
    }
    else
    {
        /* Read Normal diagnosis error information from H-Bridge through HWE HBr interface  */
        /* Discard the error information */
        SigErrInfo_loc = Hbr_GetDiagInfo(pDiagSignal->SigId,TRUE);
    }

    /* Clear the error information */
     pDiagSignal->OLSigErrInfo = FALSE;

     return (SigErrInfo_loc);
}

/************************************************************************************************************/
/*                                                                                                          */
/* DiaActr_ElecHBrdgDiag_ErrRprt -- Error reporting                                                         */
/* Input parameter - Signal object  (pDiagSignal)                                                           */
/*                 - Scheduling time  (dT)                                                                  */
/*                                                                                                          */
/************************************************************************************************************/

void DiaActr_ElecHBrdgDiag_ErrRprt(const DiaActr_ElecHBrdgDiagSigClass_t  * pDiagSignal, sint32 dT)
{
    uint  RprtPerc;                                     /* Fault percent report                             */
    uint32 ErrData;                                     /* Error Data                                       */
    uint32 TstFlg;                                      /* Tested Flag                                      */
    uint8 i_index;                                      /* Signal index                                     */

    if (pDiagSignal->StsTestPlsRunngNotCmpl != FALSE)
    {
        /* No reporting as the time for test pulse completion is elapsed */
    }
    else
    {
        /* Loop through error elements for reporting/sending test pulse */
        for (i_index=0;((i_index < pDiagSignal->nrDiagErr) &&
            (i_index < DIAACTR_ELCHBRDGDIAG_ERRNRMAX));i_index++)
        {
            RprtPerc = DSM_FAULT_PERCENT_100;
            ErrData  = FALSE;
            TstFlg   = FALSE;

            switch (pDiagSignal->DiagHBrdgErr[i_index].ErrTyp)
            {
                /* Short circuit error to Battery at OUT1 */
                case (DIAACTR_ELECHBRDGDIAG_ERRSCB1):
                {
                    TstFlg = pDiagSignal->SigErrInfo & HBR_GEI_TF_SCB1_MSK;
                    /* Tested Flag set by HWE ? */
                    if (TstFlg != FALSE)
                    {
                        /* Error info */
                        ErrData = pDiagSignal->SigErrInfo & HBR_GEI_ERR_SCB1_MSK;
                        /*Test pulse not completed */
                        if ((pDiagSignal->SigErrInfo & HBR_GEI_TST_FI_MSK) == FALSE)
                        {
                            RprtPerc = DSM_FAULT_PERCENT_25;
                        }
                    }
                    break;
                }
                /* Short circuit error to Battery at OUT2 */
                case (DIAACTR_ELECHBRDGDIAG_ERRSCB2):
                {
                    TstFlg = pDiagSignal->SigErrInfo & HBR_GEI_TF_SCB2_MSK;
                    /* Tested Flag set by HWE ? */
                    if (TstFlg != FALSE)
                    {
                        ErrData = pDiagSignal->SigErrInfo & HBR_GEI_ERR_SCB2_MSK;
                        /*Test pulse not completed */
                        if ((pDiagSignal->SigErrInfo & HBR_GEI_TST_FI_MSK) == FALSE)
                        {
                            RprtPerc = DSM_FAULT_PERCENT_25;
                        }
                    }
                    break;
                }
                /* Short circuit error to Ground at OUT1 */
                case (DIAACTR_ELECHBRDGDIAG_ERRSCG1):
                {
                    TstFlg = pDiagSignal->SigErrInfo & HBR_GEI_TF_SCG1_MSK;
                    /* Tested Flag set by HWE ? */
                    if (TstFlg != FALSE)
                    {
                        ErrData = pDiagSignal->SigErrInfo & HBR_GEI_ERR_SCG1_MSK;
                        /*Test pulse not completed */
                        if ((pDiagSignal->SigErrInfo & HBR_GEI_TST_FI_MSK) == FALSE)
                        {
                            RprtPerc = DSM_FAULT_PERCENT_25;
                        }
                    }
                    break;
                }
                /* Short circuit error to Ground at OUT2 */
                case (DIAACTR_ELECHBRDGDIAG_ERRSCG2):
                {
                    TstFlg = pDiagSignal->SigErrInfo & HBR_GEI_TF_SCG2_MSK;
                    /* Tested Flag set by HWE ? */
                    if (TstFlg != FALSE)
                    {
                        ErrData = pDiagSignal->SigErrInfo & HBR_GEI_ERR_SCG2_MSK;
                        /*Test pulse not completed */
                        if ((pDiagSignal->SigErrInfo & HBR_GEI_TST_FI_MSK) == FALSE)
                        {
                            RprtPerc = DSM_FAULT_PERCENT_25;
                        }
                    }
                    break;
                }
                /* Short circuit over load */
                case (DIAACTR_ELECHBRDGDIAG_ERRSCOL):
                {
                    TstFlg = pDiagSignal->SigErrInfo & HBR_GEI_TF_SCOL_MSK;
                    /* Tested Flag set by HWE ? */
                    if (TstFlg != FALSE)
                    {
                        ErrData = pDiagSignal->SigErrInfo & HBR_GEI_ERR_SCOL_MSK;
                       /*Test pulse not completed */
                        if ((pDiagSignal->SigErrInfo & HBR_GEI_TST_FI_MSK) == FALSE)
                        {
                            RprtPerc = DSM_FAULT_PERCENT_25;
                        }
                    }
                    break;
                }
                /* Over temperature error */
                case (DIAACTR_ELECHBRDGDIAG_ERROVERT):
                {
                    TstFlg = pDiagSignal->SigErrInfo & HBR_GEI_TF_OT_MSK;
                    /* Tested Flag set by HWE ? */
                    if (TstFlg != FALSE)
                    {
                        ErrData = pDiagSignal->SigErrInfo & HBR_GEI_ERR_OT_MSK;
                    }
                    break;
                }
                /* Under voltage error */
                case (DIAACTR_ELECHBRDGDIAG_ERRUNDRU):
                {
                    TstFlg  = 1;
                    ErrData = pDiagSignal->SigErrInfo & HBR_GEI_ERR_UV_MSK;
                    break;
                }
                /* Current limitation error */
                case (DIAACTR_ELECHBRDGDIAG_ERRCURRLIMN):
                {
                    TstFlg  = 1;
                    ErrData = pDiagSignal->SigErrInfo & HBR_GEI_ERR_CL_MSK;
                    break;
                }
                /* Current reduction error */
                case (DIAACTR_ELECHBRDGDIAG_ERRCURRREDN):
                {
                    TstFlg  = 1;
                    ErrData = pDiagSignal->SigErrInfo & HBR_GEI_ERR_CR_MSK;
                    break;
                }
                /* Open Load error in Active mode */
                case (DIAACTR_ELECHBRDGDIAG_ERROPENLOAD):
                {
                    if (pDiagSignal->stOLDiagMode == DIAACTR_ELECHBRDGDIAG_OLMODACTV)
                    {
                        TstFlg = pDiagSignal->SigErrInfo & HBR_GEI_TF_OL_MSK;
                        /* Tested Flag set by HWE ? */
                        if (TstFlg != FALSE)
                        {
                            ErrData = pDiagSignal->SigErrInfo & HBR_GEI_ERR_OL_MSK;
                        }
                    }
                    else
                    {
                        /* do nothing */
                    }
                    break;
                }
                /* No error */
                default:
                    break;
            }/* End of switch case */

            /* Tested flag set */
            if (TstFlg != FALSE)
            {
                PARAM_UNUSED(DSM_DebRepCheck ( pDiagSignal->DiagHBrdgErr[i_index].DFCTyp,
                                ((ErrData == FALSE) ? DSM_FAULT_PERCENT_00 : RprtPerc),
                                  0,
                                (uint32) dT));
            }
        }/* End of for loop */
    }
}

/************************************************************************************************************/
/*                                                                                                          */
/* DiaActr_ElecHBrdgDiag_OLActvSwtOff - Checking of Switch Off required in case of OL active mode           */
/* Input parameter - Signal object (pDiagSignal)                                                            */
/* Interface returns the following values                                                                   */
/* Return value - FALSE - No Switch Off required                                                            */
/* Return value - TRUE - Switch Off required                                                                */
/*                                                                                                          */
/************************************************************************************************************/

bool DiaActr_ElecHBrdgDiag_OLActvSwtOff(const DiaActr_ElecHBrdgDiagSigClass_t  * pDiagSignal)
{
    /* Declare variables */
    uint stCurrDebSts;                                                      /* Debounce status              */
    bool stSwtOff;                                                          /* Status of Switch Off         */

    /* Initialise variables */
    stSwtOff = FALSE;                                                       /* Switch Off                   */

    if ((pDiagSignal->stOLDiagMode == DIAACTR_ELECHBRDGDIAG_OLMODACTV) &&
        (DiaActr_ElecHBrdgDiag_OlEnaSwtOff_C != FALSE) &&
        (pDiagSignal->i_openload != DIAACTR_ELECHBRDGDIAG_ERRIDXMAX))
    {
        /* Get debounce state */
        stCurrDebSts = DSM_GetDebStatus(pDiagSignal->DiagHBrdgErr[pDiagSignal->i_openload].DFCTyp);

        /* Preliminary heal /Permanent error  and Switchoff not enabled */
        if ((stCurrDebSts & (DSM_ST_DEB_PRELIM_HEAL_MSK | DSM_ST_DEB_DEFECT_MSK)) != FALSE)
        {
            stSwtOff = TRUE;   /* Switch Off */
        }
        else
        {
            /* do nothing */
        }
    }
    return (stSwtOff);
}

/************************************************************************************************************/
/*                                                                                                          */
/* DiaActr_ElecHBrdgDiag_OLActvTestPlsReqd - OL active mode check test pulse required during preliminary    */
/*                                      error / permanent error /preliminary heal                           */
/* Input parameter - Signal object (pDiagSignal)                                                            */
/* Interface returns the following values                                                                   */
/* Return value - FALSE - No Test Pulse required                                                            */
/* Return value - TRUE - Test Pulse required                                                                */
/*                                                                                                          */
/************************************************************************************************************/

bool DiaActr_ElecHBrdgDiag_OLActvTestPlsReqd(const DiaActr_ElecHBrdgDiagSigClass_t  * pDiagSignal)
{
    /* Declare variables */
    DSM_SFCType stDSMSFCTyp;                                                /* DSM SFC state                */
    uint stCurrDebSts;                                                      /* Debounce status              */
    bool stTestPls;                                                         /* Status of Test Pulse         */

    /* Initialise variables */
    stTestPls = FALSE;                                                      /* Test pulse                   */

    if ((pDiagSignal->stOLDiagMode == DIAACTR_ELECHBRDGDIAG_OLMODACTV) &&
        (pDiagSignal->i_openload != DIAACTR_ELECHBRDGDIAG_ERRIDXMAX))
    {
        /* Get debounce state */
        stCurrDebSts = DSM_GetDebStatus(pDiagSignal->DiagHBrdgErr[pDiagSignal->i_openload].DFCTyp);

        /* Get Fault Percent */
        stDSMSFCTyp = DSM_GetCheckStatus(pDiagSignal->DiagHBrdgErr[pDiagSignal->i_openload].DFCTyp );

        /* Preliminary heal /Permanent error  and Switchoff not enabled */
        if (((stCurrDebSts & (DSM_ST_DEB_PRELIM_DEF_MSK | DSM_ST_DEB_PRELIM_HEAL_MSK |
                    DSM_ST_DEB_DEFECT_MSK)) != FALSE) ||
              (DSM_GetSFCErr( stDSMSFCTyp ) == DSM_FAULT_PERCENT_100))
        {
            stTestPls = TRUE;   /* Test Pulse required */
        }
        else
        {
            /* do nothing */
        }
    }
    return (stTestPls);
}
/************************************************************************************************************/
/*                                                                                                          */
/* DiaActr_ElecHBrdgDiag_stWait - Diagnosis wait state during initialisation / open load diagnosis          */
/*                                to short circuit diagnosis / diagnosis re-enable                          */
/* Input parameter - Signal object (pDiagSignal)                                                            */
/* Interface returns the following values                                                                   */
/* Return value - void                                                                                      */
/*                                                                                                          */
/************************************************************************************************************/
void DiaActr_ElecHBrdgDiag_stWait(DiaActr_ElecHBrdgDiagSigClass_t  * pDiagSignal)
{
    if (pDiagSignal->stDiagRes == DIAACTR_ELECHBRDGDIAG_SECRES)
    {
        pDiagSignal->stDiagRes = DIAACTR_ELECHBRDGDIAG_RESOK;

        /* Test Pulse Required */
        pDiagSignal->TestPlsRqrd = TRUE;
    }
    else if (pDiagSignal->stDiagRes == DIAACTR_ELECHBRDGDIAG_FIRSTRES)
    {
        pDiagSignal->stDiagRes = DIAACTR_ELECHBRDGDIAG_SECRES;
    }
    else if(pDiagSignal->stDiagRes == DIAACTR_ELECHBRDGDIAG_RESNOTOK)
    {
        pDiagSignal->stDiagRes = DIAACTR_ELECHBRDGDIAG_FIRSTRES;
    }
    else if (pDiagSignal->stDiagRes == DIAACTR_ELECHBRDGDIAG_RESOK)
    {
        /* Clear Test Pulse Required */
        pDiagSignal->TestPlsRqrd = FALSE;
    }
    else
    {
        /* do nothing */
    }
}
/************************************************************************************************************/
/*                                                                                                          */
/* DiaActr_ElecHBrdgDiag -- Main service to perform diagnosis                                               */
/* Input parameters - Signal object (pDiagSignal)                                                           */
/*                  - Signal parameter object  (SigPrmStruct)                                               */
/*                  - Diagnosis enable / disable  (stDiagDi)                                                */
/*                  - scheduling time  (dT)                                                                 */
/* Return value - 0 - Signal not initialised, no diagnosis                                                  */
/*              - 1 - Signal initialised then do diagnosis                                                  */
/*                                                                                                          */
/************************************************************************************************************/

uint8 DiaActr_ElecHBrdgDiag
            (DiaActr_ElecHBrdgDiagSigClass_t  * pDiagSignal,            /* Pointer to Signal object         */
             const DiaActr_ElecHBrdgDiagSigPrmClass_t * SigPrmStruct,         /* Pointer to signal para obj */
             bool stDiagDi,                                             /* Diagnosis disable(1) /enable(0)  */
             sint32 dT)
{
    /* Declaration of local variables                                                                       */
    uint32 tmp_HBrDiagInfo;                             /* Temp error information                           */
    uint8 stDiagCtrl_loc;                               /* Diagnosis control state                          */
    uint8 retval;                                       /* Return value                                     */
    uint8 OlAbortReas;                                  /* Open load abort reason in active mode            */
    bool stTestPlsFinshd;                               /* Test pulse finished status                       */
    bool stOLRqrd;                                      /* Variable for Open load diagnosis needed/not      */
    bool stAnyHotErr;                                   /* Any Hot Error status                             */
    bool AbortReqd;                                     /* Abort Requested                                  */
    bool stPrmntErrtiBtwTestMax;                        /* Status of Permanent error when time between      */
                                                        /* test is calibrated to 0x7FFF                     */

    /* Local variables initialisation                                                                       */
    tmp_HBrDiagInfo = FALSE;
    OlAbortReas     = DIAACTR_ELECHBRDGDIAG_OLNOTABORT;  /* No abort of open load diagnosis                 */
    stDiagCtrl_loc  = DIAACTR_ELECHBRDGDIAG_CTRLNOT;     /* Initialise to diagnosis not controlled          */
    retval          = DIAACTR_ELECHBRDGDIAG_DIAG_OK;     /* Initialise to Diagnosis possible                */
    stTestPlsFinshd = FALSE;                             /* Test pulse not finished                         */
    AbortReqd       = FALSE;                             /* Abort requested                                 */
    stAnyHotErr     = FALSE;                             /* Status of Any Hot Error                         */
    stPrmntErrtiBtwTestMax = FALSE;

    /* Signal Initialised ? */
    if (pDiagSignal->SigIniSts == DIAACTR_ELECHBRDGDIAG_SIGINI)
    {
        /* Diagnosis is enabled                                                                             */
        if (stDiagDi == FALSE)
        {
            /************************************************************************************************/
            /*                              Open Load Diagnosis Section                                     */
            /************************************************************************************************/
            stOLRqrd=FALSE; /* Initialise to open load diagnosis not required */

            AbortReqd = pDiagSignal->stOLAbortReq;          /* Update Abort requested info                  */

            /* Open Load Diagnosis Requested or Running */
            if ((pDiagSignal->stOLDiag == DIAACTR_ELECHBRDGDIAG_OLREQD) ||
                (pDiagSignal->stOLDiag == DIAACTR_ELECHBRDGDIAG_OLRUNNG))
            {
                /* Open load abort requested */
                if ((pDiagSignal->stOLAbortReq != FALSE) &&
                    (pDiagSignal->stOLDiag == DIAACTR_ELECHBRDGDIAG_OLREQD))
                {
                    /* OL diagnosis is not running */
                    pDiagSignal->stAddOLDiag = DIAACTR_ELECHBRDGDIAG_OLDIAGNOTRUNNG;

                    /* Set Open load diagnosis abort state */
                    DiaActr_ElecHBrdgDiag_SetOLAbortSt(pDiagSignal);
                    
                    /* Update the reason for OL abort */
                    OlAbortReas = DIAACTR_ELECHBRDGDIAG_REAS_OLABORT_ABORTREQD;
                }
                else
                {
                    stOLRqrd = TRUE; /* Open load diagnosis required */
                }
            }
            /***********************End of Open Load Diagnosis Section **************************************/

            /************************************************************************************************/
            /*                              Normal Diagnosis Section                                        */
            /************************************************************************************************/
            if (stOLRqrd == FALSE) /* No open load diagnosis */
            {
                /* Discarding first two results from HWE, during the initialisation of h-Bridge or          */
                /* when diagnosis is re-enabled or                                                          */
                /* when coming back from open load diagnosis (disable mode) to short circuit diagnosis      */
                DiaActr_ElecHBrdgDiag_stWait(pDiagSignal);

                /* Clear open load tested flag */
                pDiagSignal->stOlTestFlg = FALSE;

                /********************************************************************************************/
                /*          Read HWE error information and store section                                    */
                /********************************************************************************************/
                if (pDiagSignal->TestPlsReq == FALSE) /* Test pulse not requested                               */
                {
                    /* Read normal diagnosis error information */
                    tmp_HBrDiagInfo = Hbr_GetDiagInfo(pDiagSignal->SigId,TRUE);

                    /* HWE valid information */
                    if (((DiaActr_ElecHBrdgDiag_AnyHotErr(pDiagSignal,tmp_HBrDiagInfo) == FALSE) &&
						(DiaActr_ElecHBrdgDiag_OLActvTestPlsReqd(pDiagSignal) == FALSE)) &&/* No err */
                        (pDiagSignal->stDiagRes == DIAACTR_ELECHBRDGDIAG_RESOK))
                    {
                        /* Store normal error information */
                        pDiagSignal->SigErrInfo = tmp_HBrDiagInfo;
                    }
                    else
                    {
                        /* Discard the error information [time between test]*/
                    }
                }
                else /* Test pulse requested */
                {
                    /* Read Test pulse diagnosis information */
                    tmp_HBrDiagInfo = Hbr_GetDiagInfo(pDiagSignal->SigId,FALSE);

                    if (pDiagSignal->stDiagRes == DIAACTR_ELECHBRDGDIAG_RESOK)
                    {
                        /* Test pulse completed */
                        if ((tmp_HBrDiagInfo & HBR_GEI_TST_FI_MSK) != FALSE)
                        {
                            /* Update the error information to the signal object */
                            pDiagSignal->SigErrInfo = tmp_HBrDiagInfo;
                            /* Test pulse completed */
                            stTestPlsFinshd = TRUE;

                            /* Stop the timer */
                            SrvB_StopSWTmrS16(&(pDiagSignal->tmrTstPls));

                            /* Clear status for test pulse running not complete */
                            pDiagSignal->StsTestPlsRunngNotCmpl = FALSE;
                        }
                        else /* Test pulse not completed */
                        {
                            /* Error information is discarded */

                            /*Check whether the test pulse timer is running */
                            if (SrvB_TestSWTmrS16(&(pDiagSignal->tmrTstPls)) == FALSE)
                            {
                                /* Check if Test pulse time is over */
                                if (SrvB_DiffSWTmrS16(&(pDiagSignal->tmrTstPls)) >
                                                    DIAACTR_ELECHBRDGDIAG_MAXTITSTPLS)
                                {
                                    /* Stop the timer */
                                    SrvB_StopSWTmrS16(&(pDiagSignal->tmrTstPls));

                                    /* Set status for test pulse running not complete */
                                    pDiagSignal->StsTestPlsRunngNotCmpl = TRUE;
                                }
                                else
                                {
                                    /* do nothing */
                                }
                            }
                            else
                            {
                                /* Do nothing */
                            }
                        }
                    }
                }/***********End of Read HWE error information and store section ****************************/

                /******************************** Error Reporting Section ***********************************/

                /* If tiBtwTestPrmnt_C == 0x7FFF and if there is permanent error in short circuit/          */
                /* over temperature error then error will not be healed                                     */

                /* Clear the error information which is for open load diagnosis */
                pDiagSignal->OLSigErrInfo = FALSE;

                if (SigPrmStruct->tiBtwTestPrmnt_C == MAXSINT16)
                {
                    stPrmntErrtiBtwTestMax = DiaActr_ElecHBrdgDiag_PrmntHotErr(pDiagSignal,TRUE);/*Prmnt err*/
                }
                else
                {
                    stPrmntErrtiBtwTestMax = FALSE;                                    /* Normal Diagnosis  */
                }

                if (stPrmntErrtiBtwTestMax)/* If permanent error then reset all DFC's only when time        */
                {                       /* between test is calibrated to 0x7FFF                             */
                    /* Reset all DFC's except Open load DFC */
                    DiaActr_ElecHBrdgDiag_RstDfcDeb(pDiagSignal);
                    
                    /* Reset Open Load DFC if Open load mode configured is active mode */
                    if (pDiagSignal->stOLDiagMode == DIAACTR_ELECHBRDGDIAG_OLMODACTV)
                    {
                        /* Reset DFC for OL */
                        DiaActr_ElecHBrdgDiag_RstOLDfcDeb(pDiagSignal);
                    }
                }
                else  /* Normal diagnosis */
                {
                    /* If valid result from HWE and no Communication error then start reporting to DFC */
                    if ((pDiagSignal->stDiagRes == DIAACTR_ELECHBRDGDIAG_RESOK) &&
                        (((pDiagSignal->SigErrInfo) & HBR_GEI_ERR_COM_MSK) == FALSE))
                    {
                        /* Reporting of errors through respective DFC's */
                        DiaActr_ElecHBrdgDiag_ErrRprt(pDiagSignal,dT);
                    }
                    else
                    {
                        /* Do nothing */
                    }
                }/* End of error reporting */

                /********************************************************************************************/
                /*            SwitchOff / Time between test / Test pulse Section                            */
                /********************************************************************************************/
                /* Check for Any Hot Error */
                stAnyHotErr = DiaActr_ElecHBrdgDiag_AnyHotErr(pDiagSignal,tmp_HBrDiagInfo);

                /* H-Bridge SwitchOff and diagnosis result is OK */
                if ((stAnyHotErr != FALSE) || (DiaActr_ElecHBrdgDiag_OLActvSwtOff(pDiagSignal) != FALSE))
                {
                    /* H-Bridge SwitchOff */
                    PARAM_UNUSED(Hbr_SwitchOff(pDiagSignal->SigId));

                    /* Controlled by diagnosis software */
                    stDiagCtrl_loc = DIAACTR_ELECHBRDGDIAG_CTRLSWTOFF;
                }
                else
                {
                    /* Do nothing */
                }/* End of Switchoff */

				/* Time betwen test calibrated to 0x7FFF */
				if (SigPrmStruct->tiBtwTestPrmnt_C == MAXSINT16)
                {
                    stPrmntErrtiBtwTestMax = DiaActr_ElecHBrdgDiag_PrmntHotErr(pDiagSignal,TRUE);/*Prmnt err*/
                }
                else
                {
                    stPrmntErrtiBtwTestMax = FALSE;                                    /* Normal Diagnosis  */
                }

                /* Test Pulse section */
                if (((stAnyHotErr != FALSE) || 
                    (DiaActr_ElecHBrdgDiag_OLActvTestPlsReqd(pDiagSignal) != FALSE)) &&
                    (pDiagSignal->stDiagRes == DIAACTR_ELECHBRDGDIAG_RESOK) &&
                    (stPrmntErrtiBtwTestMax == FALSE))
                {
                    /* Test pulse / Time between test */
                    DiaActr_ElecHBrdgDiag_TestPls(pDiagSignal,SigPrmStruct,tmp_HBrDiagInfo,stTestPlsFinshd);

                    if (pDiagSignal->TestPlsReq != FALSE)   /* Test pulse requested */
                    {
                        /* Controlled by diagnosis software */
                        stDiagCtrl_loc = DIAACTR_ELECHBRDGDIAG_CTRLTESTPLS;
                    }
                    else
                    {
                        /* do nothing */
                    }
                }
                else
                {
                    /* Stop timer */
                    SrvB_StopSWTmrS16(&(pDiagSignal->tmrTiBtwTest));

                    /* Test pulse not required */
                    pDiagSignal->TestPlsRqrd = FALSE;

                    /* Clear the status of initialise test pulse (DFC case) */
                    pDiagSignal->stIniTestPls = FALSE;
                    
                    /* Clear test pulse rejected */
                    pDiagSignal->stTestPlsRejctd = FALSE;

                    if (pDiagSignal->TestPlsReq != FALSE)
                    {
                        /* Test pulse flag set or test flag aborted or bits related to test pulse is cleared*/
                        if (((tmp_HBrDiagInfo & HBR_GEI_TST_FI_MSK) != FALSE) ||
                            ((tmp_HBrDiagInfo & HBR_GEI_TST_ABORT_MSK) != FALSE) ||
                            ((tmp_HBrDiagInfo & HBR_GEI_TST_MSK) == FALSE))
                        {
                            /* Clear test pulse request */
                            pDiagSignal->TestPlsReq = FALSE;

                            /* Clear status for test pulse running not complete */
                            pDiagSignal->StsTestPlsRunngNotCmpl = FALSE;

                            /* Stop the timer for test pulse */
                            SrvB_StopSWTmrS16(&(pDiagSignal->tmrTstPls));
                        }
                        else
                        {
                            /* do nothing */
                        }
                    }
                    else
                    {
                        /* do nothing */
                    }
                }/* End of H Bridge Test Pulse */
                /*********End of SwitchOff / Time between test / Test pulse Section *************************/
            } /* End of no open load diagnosis */
            else
            {
                /* Do open load diagnosis */
                stDiagCtrl_loc = DiaActr_ElecHBrdgDiag_OpenLoad(pDiagSignal,SigPrmStruct,
                &tmp_HBrDiagInfo,&OlAbortReas,dT);
            }
        }
        else    /* Diagnosis disabled */
        {
            /************************************************************************************************/
            /*                              Diagnosis Disabled Section                                      */
            /************************************************************************************************/
            /* Reset all DFC's except Open load DFC */
            DiaActr_ElecHBrdgDiag_RstDfcDeb(pDiagSignal);

            /* Reset open load DFC */
            DiaActr_ElecHBrdgDiag_RstOLDfcDeb(pDiagSignal);

            SrvB_StopSWTmrS16 (&(pDiagSignal->tmrTiBtwTest));                  /* Reset timer               */
            SrvB_StopSWTmrS16 (&(pDiagSignal->tmrTstPls));                     /* Reset timer for test pulse*/

            /* Open load in Requested state / Running state */
            if ((pDiagSignal->stOLDiag == DIAACTR_ELECHBRDGDIAG_OLREQD) ||
                (pDiagSignal->stOLDiag == DIAACTR_ELECHBRDGDIAG_OLRUNNG))
            {
                if (pDiagSignal->stOLDiag == DIAACTR_ELECHBRDGDIAG_OLRUNNG)
                {
                    /* To terminate switchoff mode diagnosis at HWE */
                    PARAM_UNUSED(Hbr_SwitchOn(pDiagSignal->SigId));

                    /* H-Bridge Switch Off at end of open load diagnosis*/
                    PARAM_UNUSED(Hbr_SwitchOff(pDiagSignal->SigId));
                }
                /* Set open load diagnosis state to ABORT */
                pDiagSignal->stOLDiag = DIAACTR_ELECHBRDGDIAG_OLABORT;

                /* Set open load diagnosis aborted due to diagnosis disable */
                OlAbortReas = DIAACTR_ELECHBRDGDIAG_REAS_OLABORT_DIAGDI;

                /* Clear open load abort request */
                pDiagSignal->stOLAbortReq = FALSE;

                /* Clear Open load test flag */
                pDiagSignal->stOlTestFlg = FALSE;
            }
            else
            {
                /* do nothing */
            }

            /* Open load set to NOTRUNNING */
            pDiagSignal->stAddOLDiag = DIAACTR_ELECHBRDGDIAG_OLDIAGNOTRUNNG;

            /* Diagnosis information handling */
            tmp_HBrDiagInfo = DiaActr_ElecHBrdgDiag_HndlgDiagInfoDis(pDiagSignal);

            /* Previous Diagnosis disabled state and the result is not OK */
            pDiagSignal->stDiagRes = DIAACTR_ELECHBRDGDIAG_RESNOTOK;

            /* Clear normal diagnosis error information */
            pDiagSignal->SigErrInfo = FALSE;
            
            /* Clear status of initialise test pulse */
            pDiagSignal->stIniTestPls = FALSE;

            /* Clear the Test pulse requested and accepted by HWE */
            pDiagSignal->stTestPlsRejctd = FALSE;

            /* Clear status for test pulse running not complete */
            pDiagSignal->StsTestPlsRunngNotCmpl = FALSE;

            /* Signal in permanent error / preliminary heal */
            if ((DiaActr_ElecHBrdgDiag_PrmntHotErr(pDiagSignal,FALSE)) ||
               (DiaActr_ElecHBrdgDiag_OLActvSwtOff(pDiagSignal)))
            {
                stDiagCtrl_loc = DIAACTR_ELECHBRDGDIAG_CTRLSWTOFF;

                /* H-Bridge Switch Off */
                PARAM_UNUSED(Hbr_SwitchOff(pDiagSignal->SigId));
            }
            else
            {
                /* do nothing */
            }
        } /* End of Diagnosis Enable /Disable */
        /**********************************End of Diagnosis Disable Section *********************************/

        /* Update the diagnosis control status */
        pDiagSignal->stDiagCtrl = stDiagCtrl_loc;

        /* Update the measuring points */
        DiaActr_ElecHBrdgDiag_UpdMeasPnt(pDiagSignal,stDiagDi,tmp_HBrDiagInfo,OlAbortReas,AbortReqd);
    }/* Signal Initialised */
    else
    {
        /* Diagnosis not possible reason Signal not initialised */
        retval = DIAACTR_ELECHBRDGDIAG_DIAG_TRO_SIGNOTINI;
    }
    return (retval);
}

/************************************************************************************************************/
/*                                                                                                          */
/* DiaActr_ElecHBrdgDiag_UpdMeasPnt -- Internal function to update the measurement points                   */
/* Input parameter - Signal object  (pDiagSignal)                                                           */
/*                 - Diagnosis Disable  (stDiagDi)                                                          */
/*                 - Error information  (HBrDiagInfo)                                                       */
/*                 - OL Abort reason  (OlAbortReas)                                                         */
/*                 - Abort requested (AbortReqd)                                                            */
/*                                                                                                          */
/************************************************************************************************************/

void DiaActr_ElecHBrdgDiag_UpdMeasPnt( const DiaActr_ElecHBrdgDiagSigClass_t * pDiagSignal,
                                        bool stDiagDi,
                                        uint32 HBrDiagInfo,
                                        uint8 OlAbortReas,
                                        uint8 AbortReqd)
{
    if (DiaActr_ElecHBrdgDiag_DbgSigId_C == (uint16)pDiagSignal->SigId )
    {
        /* Update the measurement points */

        /* Error information */
        DiaActr_ElecHBrdgDiag_SigErrInfo_mp     =   pDiagSignal->SigErrInfo;

        /* Diagnosis control status */
        DiaActr_ElecHBrdgDiag_stDiagCtrl_mp     =   pDiagSignal->stDiagCtrl;

        /* Open load abort request status */
        DiaActr_ElecHBrdgDiag_stOLAbortReq_mp   =   AbortReqd;

        /* Open load diagnosis mode */
        DiaActr_ElecHBrdgDiag_stOLDiagMode_mp   =   pDiagSignal->stOLDiagMode;

        /* Open load diagnosis state */
        DiaActr_ElecHBrdgDiag_stOLDiag_mp       =   pDiagSignal->stOLDiag;

        /* Open load additional information */
        DiaActr_ElecHBrdgDiag_stAddOLDiag_mp    =   pDiagSignal->stAddOLDiag;

        /* Test pulse requested status */
        DiaActr_ElecHBrdgDiag_TestPlsReq_mp     =   pDiagSignal->TestPlsReq;

        /* Number of errors */
        DiaActr_ElecHBrdgDiag_nrDiagErr_mp      =   pDiagSignal->nrDiagErr;

        /* Diagnosis disable */
        DiaActr_ElecHBrdgDiag_stDiagDi_mp       =   (uint8)stDiagDi;

        /* OL signal error information */
        DiaActr_ElecHBrdgDiag_OLSigErrInfo_mp   =   pDiagSignal->OLSigErrInfo;

        /* HWE Diagnosis register information */
        DiaActr_ElecHBrdgDiag_HBrDiagInfo_mp    =   HBrDiagInfo;

        /* Open load configured in Switchoff / Disable mode */
        if (pDiagSignal->stOLDiagMode == DIAACTR_ELECHBRDGDIAG_OLMODSWTOFF)
        {
            /* Open load diagnosis abort reason in disable mode */
            DiaActr_ElecHBrdgDiag_ReasOLAbort_mp = OlAbortReas;
        }
        else
        {
            /* Open load diagnosis - not configured or in active mode */
            DiaActr_ElecHBrdgDiag_ReasOLAbort_mp = FALSE;
        }
    }
    else
    {
        /* do nothing */
    }
}
