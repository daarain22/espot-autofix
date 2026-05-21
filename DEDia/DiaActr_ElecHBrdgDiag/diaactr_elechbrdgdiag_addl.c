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

/*
 *************************************************************************************************************
 * Includes
 *************************************************************************************************************
 */
#include "common.h"     /* common project specifics */
/*
 *************************************************************************************************************
 * Component Includes
 *************************************************************************************************************
 */
#include "diaactr_elechbrdgdiag_inf.h"     /* own include */
#include "diaactr_elechbrdgdiag_priv.h"    /* own private header */

/************************************************************************************************************/
/*                                                                                                          */
/* DiaActr_ElecHBrdgDiagSigIni -- Initialise the signal with default values                                 */
/* Input parameters - Signal object (pDiagSignal)                                                           */
/*                  - Hbr Signal Name (SigId)                                                               */
/*                                                                                                          */
/************************************************************************************************************/

void DiaActr_ElecHBrdgDiagSigIni
            (DiaActr_ElecHBrdgDiagSigClass_t * pDiagSignal,                 /* Pointer to Signal object     */
             Hbr_Signal_t SigId)                                            /* HBridge signal name          */
{
    /* Initialise the signal only if the signal is not initialized before                                   */
    if( DIAACTR_ELECHBRDGDIAG_SIGINI != (pDiagSignal->SigIniSts) )
    {
        /* Initialise the signal with HBridge signal name                                                       */
        pDiagSignal->SigId          = SigId;                                    /* Name of signal               */

        pDiagSignal->SigIniSts      = DIAACTR_ELECHBRDGDIAG_SIGINI;             /* Signal Initialised           */
        pDiagSignal->i_openload     = DIAACTR_ELECHBRDGDIAG_ERRIDXMAX;          /* Index of OL not set          */ 
        pDiagSignal->stOLDiagMode   = DIAACTR_ELECHBRDGDIAG_OLMODNOTCFG;        /* OL not configured            */
    }

    SrvB_StopSWTmrS16 (&pDiagSignal->tmrTiBtwTest);                         /* Reset timer for short circuit*/
    SrvB_StopSWTmrS16 (&pDiagSignal->tmrTstPls);                            /* Reset timer for test pulse   */

    /* initialize all configuration with default values                                                     */
    pDiagSignal->SigErrInfo     = FALSE;                                    /* No error information         */
    pDiagSignal->OLSigErrInfo   = FALSE;                                    /* No error information         */
    pDiagSignal->stIniTestPls   = FALSE;                                    /* No Initialise of test pulse  */  

    pDiagSignal->TestPlsReq     = FALSE;                                    /* Test pulse not requested     */
    pDiagSignal->stDiagCtrl     = DIAACTR_ELECHBRDGDIAG_CTRLNOT;            /* Not controlled by diag sw    */

    pDiagSignal->StsTestPlsRunngNotCmpl=FALSE;                          /* Test Pulse running and completed */
    pDiagSignal->TestPlsRqrd    = FALSE;                                /* Test pulse not required          */
    pDiagSignal->stTestPlsRejctd= FALSE;                                /* Test pulse not rejected by HWE   */ 
    
    pDiagSignal->stDiagRes      = DIAACTR_ELECHBRDGDIAG_RESNOTOK;           /* Initial HWE result not valid */

    pDiagSignal->stOLAbortReq   = FALSE;                                    /* OL Abort request not accepted*/
    pDiagSignal->stOLDiag       = DIAACTR_ELECHBRDGDIAG_OLNOTREQD;          /* OL diagnosis not requested   */
    pDiagSignal->stAddOLDiag    = DIAACTR_ELECHBRDGDIAG_OLDIAGNOTRUNNG;     /* OL diag not running          */
    
    pDiagSignal->stOlTestFlg    = FALSE;                                    /* Clear open load tested flag  */
}

/************************************************************************************************************/
/*                                                                                                          */
/* DiaActr_ElecHBrdgDiagErrIni -- Initialise the next undefined error in the error array                    */
/* Input parameter - Signal Object  (pDiagSignal)                                                           */
/*                 - DFC name for the error  (DFCTyp)                                                       */
/*                 - Error type  (ErrTyp)                                                                   */
/*                                                                                                          */
/* Return value: 0 --> Initialisation successful.                                                           */
/* Return value: 1 --> Initialisation failed [Error object array full]                                      */
/* Return value: 2 --> Initialisation failed [Unsupported error type]                                       */
/* Return value: 3 --> Initialisation failed [More than one DFC for the same error type]                    */
/* Return value: 4 --> Initialisation failed [More than one error type for the same DFC]                    */
/*                                                                                                          */
/************************************************************************************************************/

uint8 DiaActr_ElecHBrdgDiagErrIni( DiaActr_ElecHBrdgDiagSigClass_t * pDiagSignal,
                                   DSM_DFCType DFCTyp,
                                   uint8 ErrTyp)
{
    /* Declaration of variables */
    uint8 intialise;                                                    /* Error initialisation             */
    uint8 i_index;                                                      /* Index                            */
    uint8 retval;                                                       /* Return value                     */

    /* Initialistion of local variables */
    intialise = TRUE;                                                   /* Error not initialised            */
    i_index   = FALSE;
    retval    = DIAACTR_ELECHBRDGDIAG_ERRINI_FAIL_ERRARYFULL;           /* Initialise to error array full   */

    if ((ErrTyp > DIAACTR_ELECHBRDGDIAG_ERRNONE) && (ErrTyp < DIAACTR_ELCHBRDGDIAG_ERRNRMAX))
    {
        while ((intialise == TRUE) && (i_index < pDiagSignal->nrDiagErr) &&
            (i_index < DIAACTR_ELCHBRDGDIAG_ERRNRMAX ))
        {
            /* Check if error is initialised                                                                */
            if (pDiagSignal->DiagHBrdgErr[i_index].ErrTyp == DIAACTR_ELECHBRDGDIAG_ERRNONE)
            {
                /* Intialise the signal error array                                                         */
                pDiagSignal->DiagHBrdgErr[i_index].DFCTyp = DFCTyp;
                pDiagSignal->DiagHBrdgErr[i_index].ErrTyp = ErrTyp;

                /* Open load error */
                if (ErrTyp == DIAACTR_ELECHBRDGDIAG_ERROPENLOAD)
                {
                    /* Store index of open load to static element */
                    pDiagSignal->i_openload = i_index;
                }
                else
                {
                    /* do nothing */
                }

                /* Intialisation done                                                                       */
                intialise = FALSE;

                /* Error initialisation successfull */
                retval = DIAACTR_ELECHBRDGDIAG_ERRINI_SUC;
            }
            else
            {
                /* Avoid duplicate entries - Check for the same DFC */
                if (pDiagSignal->DiagHBrdgErr[i_index].DFCTyp.id == DFCTyp.id)
                {
                    /* More than one error type for the same DFC */
                    retval = DIAACTR_ELECHBRDGDIAG_ERRINI_FAIL_MPLERRTYP;
                }
                else if(pDiagSignal->DiagHBrdgErr[i_index].ErrTyp == ErrTyp)
                {
                    /* More than one DFC for the same error type */
                    retval = DIAACTR_ELECHBRDGDIAG_ERRINI_FAIL_MPLDFC;
                }
                else
                {
                    /* do nothing */
                }

                if ((retval == DIAACTR_ELECHBRDGDIAG_ERRINI_FAIL_MPLDFC) ||
                    (retval == DIAACTR_ELECHBRDGDIAG_ERRINI_FAIL_MPLERRTYP))
                {
                    break;
                }
                else
                {
                    /* do nothing */
                }
            }
            /* Move to next array index to intialise the error                                              */
            i_index++;
         }
    }
    else
    {
        /* Unsupported error type */
        retval = DIAACTR_ELECHBRDGDIAG_ERRINI_FAIL_INVLDERRTYPE;
    }
    return (retval);
}

/************************************************************************************************************/
/* DiaActr_ElecHBrdgDiag_SetOpenLoadMod - Interface to set open load diagnosis mode                         */
/* Input parameters - Signal object  (pDiagSignal)                                                          */
/*                  - Open load diagnosis mode  (DiagMod)                                                   */
/* Interface returns the following values                                                                   */
/* Return value = 0 - Open load diagnosis mode is set  [Successfull]                                        */
/* Return value = 1 - Open load diagnosis mode not set [Not successfull]                                    */
/* Return value = 2 - Open load diagnosis mode not switchable [Not successfull]                             */
/************************************************************************************************************/

uint8 DiaActr_ElecHBrdgDiag_SetOpenLoadMod(DiaActr_ElecHBrdgDiagSigClass_t * pDiagSignal, uint8 DiagMod)
{
    /* Declare variable */
    uint8 retval = 0;

    /* Open Load diagnosis mode is not configured */
    if (pDiagSignal->stOLDiagMode == DIAACTR_ELECHBRDGDIAG_OLMODNOTCFG)
    {
        /*Open Load diagnosis mode requested is Active */
        if (DiagMod == DIAACTR_ELECHBRDGDIAG_OLMODACTV)
        {
            /* Open load diagnosis mode set to active mode */
            pDiagSignal->stOLDiagMode = DiagMod;
            /* Open load diagnosis mode set */
            retval = DIAACTR_ELECHBRDGDIAG_SETOLMOD_SUC;
        }
        else if (DiagMod == DIAACTR_ELECHBRDGDIAG_OLMODSWTOFF)/* OL mode requested is Switchoff */
        {
            /* Open load diagnosis mode set to Switch off mode */
            pDiagSignal->stOLDiagMode = DiagMod;
            /* Open load diagnosis mode set */
            retval = DIAACTR_ELECHBRDGDIAG_SETOLMOD_SUC;
        }
        else
        {
            /* Open load diagnosis mode not set reason invalid mode */
            retval = DIAACTR_ELECHBRDGDIAG_SETOLMOD_FAIL_INVLDMOD;
        }
    }
    else
    {
        if ((pDiagSignal->stOLDiagMode == DIAACTR_ELECHBRDGDIAG_OLMODSWTOFF) ||
            (pDiagSignal->stOLDiagMode == DIAACTR_ELECHBRDGDIAG_OLMODACTV))
        {
            if (pDiagSignal->stOLDiagMode != DiagMod)
            {
                /* Open load diagnosis mode not set reason Mode not switchable */
                retval = DIAACTR_ELECHBRDGDIAG_SETOLMOD_FAIL_OLMODNOTSWIL;
            }
            else if (pDiagSignal->stOLDiagMode == DiagMod)
            {
                /* Open load diagnosis mode set */
                retval = DIAACTR_ELECHBRDGDIAG_SETOLMOD_SUC;
            }
            else
            {
                /* do nothing */
            }
        }
        else
        {
            /* Open load diagnosis mode not set reason invalid mode */
            retval = DIAACTR_ELECHBRDGDIAG_SETOLMOD_FAIL_INVLDMOD;
        }
    }
    return(retval);
}

/************************************************************************************************************/
/* DiaActr_ElecHBrdgDiag_GetOpenLoadMod - Interface to get open load diagnosis mode configured              */
/* Input parameter - Signal object  (pDiagSignal)                                                           */
/* Return value - DIAACTR_ELECHBRDGDIAG_OLMODNOTCFG   [OL diagnosis mode not configured                     */
/* Return value - DIAACTR_ELECHBRDGDIAG_OLMODSWTOFF   [OL diag configured - SwitchOff/Disable mode          */
/* Return value - DIAACTR_ELECHBRDGDIAG_OLMODACTV     [OL diag configured - Active/Normal drive mode        */
/************************************************************************************************************/

uint8 DiaActr_ElecHBrdgDiag_GetOpenLoadMod(const DiaActr_ElecHBrdgDiagSigClass_t * pDiagSignal)
{
    return(pDiagSignal->stOLDiagMode);
}

/************************************************************************************************************/
/* DiaActr_ElecHBrdgDiag_OpenLoadDiagReq - Interface used for requesting open load diagnosis                */
/* Input parameter - Signal object  (pDiagSignal)                                                           */
/* Interface returns the following values                                                                   */
/* Return value = 0 - Request accepted                                                                      */
/* Return value = 1 - Request not accepted (Signal initialization [by calling function                      */
/*                              DiaActr_ElecHBrdgDiagSigIni()] is not done                                  */
/* Return value = 2 - Request not accepted (Open load diag mode is other than Switchoff/Disable)            */
/* Return value = 3 - Request not accepted (Open load error not initialised)                                */
/* Return value = 4 - Request not accepted (Reason can be OL diag is already requested/running)             */
/************************************************************************************************************/

uint8 DiaActr_ElecHBrdgDiag_OpenLoadDiagReq(DiaActr_ElecHBrdgDiagSigClass_t * pDiagSignal)
{
    /* Declare variable */
    uint8 retval;

    /* Signal initialised */
    if (pDiagSignal->SigIniSts != DIAACTR_ELECHBRDGDIAG_SIGNOTINI)
    {
        if (pDiagSignal->stOLDiagMode == DIAACTR_ELECHBRDGDIAG_OLMODSWTOFF)        /*Switch off/Disable mode*/
        {
            /* Open load error initialised */
            if (pDiagSignal->i_openload != DIAACTR_ELECHBRDGDIAG_ERRIDXMAX)
            {
                if (((pDiagSignal->stOLDiag == DIAACTR_ELECHBRDGDIAG_OLNOTREQD) ||
                    (pDiagSignal->stOLDiag == DIAACTR_ELECHBRDGDIAG_OLOVER) ||
                    (pDiagSignal->stOLDiag == DIAACTR_ELECHBRDGDIAG_OLABORT)) != FALSE )
                {
                    /* Set open load diagnosis state to REQUESTED state */
                    pDiagSignal->stOLDiag = DIAACTR_ELECHBRDGDIAG_OLREQD;
                    /* Open load diagnosis request accepted */
                    retval = DIAACTR_ELECHBRDGDIAG_OLREQ_ACCPT;
                }
                else
                {
                    /* Open load diagnosis is already running / requested */
                    retval = DIAACTR_ELECHBRDGDIAG_OLREQ_REJ_OLDIAGACTV;
                }
            }
            else
            {
                /* Open load error not initialised */
                retval = DIAACTR_ELECHBRDGDIAG_OLREQ_REJ_OLERRNOTINI;
            }
        }
        else
        {
            /* Open load diagnosis mode other than Switchoff/Disable mode */
            retval = DIAACTR_ELECHBRDGDIAG_OLREQ_REJ_OLMODINCOR;
        }
    }
    else
    {
        /* Signal initialisation not done */
        retval = DIAACTR_ELECHBRDGDIAG_OLREQ_REJ_SIGNOTINI;
    }
    return(retval);
}

/************************************************************************************************************/
/* DiaActr_ElecHBrdgDiag_OpenLoadDiagAbort - interface for aborting open load diagnosis                     */
/* Input parameter - Signal object  (pDiagSignal)                                                           */
/* Interface returns the following values                                                                   */
/* Return value = 0 - Request accepted                                                                      */
/* Return value = 1 - Request not accepted (Signal initialization [by calling function                      */
/*                              DiaActr_ElecHBrdgDiagSigIni()] is not done)                                 */
/* Return value = 2 - Request not accepted (Open load diag mode is other than Switchoff/Disable)            */
/* Return value = 3 - Request not accepted (Open load error not initialised)                                */
/* Return value = 4 - Request not accepted (Open load diag is not in requested/running state)               */
/************************************************************************************************************/

uint8 DiaActr_ElecHBrdgDiag_OpenLoadDiagAbort(DiaActr_ElecHBrdgDiagSigClass_t * pDiagSignal)
{
    /* Declare variable */
    uint8 retval;

    /* Signal initialised */
    if (pDiagSignal->SigIniSts != DIAACTR_ELECHBRDGDIAG_SIGNOTINI)
    {
        if ( pDiagSignal->stOLDiagMode == DIAACTR_ELECHBRDGDIAG_OLMODSWTOFF)        /*Switchoff/Disable mode*/
        {
            /* Open load error initialised */
            if (pDiagSignal->i_openload != DIAACTR_ELECHBRDGDIAG_ERRIDXMAX)
            {
                if((pDiagSignal->stOLDiag == DIAACTR_ELECHBRDGDIAG_OLREQD) ||
                    (pDiagSignal->stOLDiag ==DIAACTR_ELECHBRDGDIAG_OLRUNNG))
                {
                    /* Set open load diagnosis abort */
                    pDiagSignal->stOLAbortReq = TRUE;

                    /* Open load diagnosis in running/requested state */
                    retval = DIAACTR_ELECHBRDGDIAG_OLABORT_ACCPT;
                }
                else
                {
                    /* Open load diagnosis is not in running / requested state */
                    retval = DIAACTR_ELECHBRDGDIAG_OLABORT_REJ_OLDIAGNOTACTV;
                }
            }
            else
            {
                /* Open load error not initialised */
                retval = DIAACTR_ELECHBRDGDIAG_OLABORT_REJ_OLERRNOTINI;
            }
        }
        else
        {
            /* open load diagnosis mode is other than Switchoff/Disable mode */
            retval = DIAACTR_ELECHBRDGDIAG_OLABORT_REJ_OLMODINCOR;
        }
    }
    else
    {
        /* Signal initialisation not done */
        retval = DIAACTR_ELECHBRDGDIAG_OLABORT_REJ_SIGNOTINI;
    }
    return(retval);
}

/************************************************************************************************************/
/* DiaActr_ElecHBrdgDiag_GetOpenLoadDiagSts - Interface to get the status of open load diagnosis            */
/* Input parameter - Signal object  (pDiagSignal)                                                           */
/* Interface returns the following values                                                                   */
/* Return value =0 --> Open load diagnosis not requested                                                    */
/* Return value =1 --> Open load diagnosis requested                                                        */
/* Return value =2 --> Open load diagnosis running                                                          */
/* Return value =3 --> Open load diagnosis over                                                             */
/* Return value =4 --> Open load diagnosis aborted                                                          */
/************************************************************************************************************/

uint8 DiaActr_ElecHBrdgDiag_GetOpenLoadDiagSts(const DiaActr_ElecHBrdgDiagSigClass_t * pDiagSignal)
{
    /* return the open load diagnosis state */
    return(pDiagSignal->stOLDiag);
}


/************************************************************************************************************/
/* DiaActr_ElecHBrdgDiag_GetSigQly - Method to return the signal quality                                    */
/* Input parameter - Signal object (pDiagSignal)                                                            */
/* Return value 0  - Signal Quality Ok                                                                      */
/*              6  - Signal quality REDUCED                                                                 */
/*              15 - Signal quality INVALID                                                                 */
/************************************************************************************************************/

uint DiaActr_ElecHBrdgDiag_GetSigQly
            (const DiaActr_ElecHBrdgDiagSigClass_t * pDiagSignal)             /* Pointer to Signal object   */
{
    /* Declaration of variables */
    uint  stSigQly;                                             /* Signal quality status                    */
    uint  stCurrDebSts;                                         /* Current Debounce status of signal error  */
    uint8 i_index;                                              /* Signal index                             */

    /* Initialisation of variables */
    stSigQly    = DSM_QUAL_0;                                                       /* Signal quality is OK */

    if (pDiagSignal->SigIniSts == DIAACTR_ELECHBRDGDIAG_SIGINI)
    {
        i_index     = 0;

        while ((i_index < pDiagSignal->nrDiagErr) && (stSigQly != DSM_QUAL_INVALID)
            && (i_index < DIAACTR_ELCHBRDGDIAG_ERRNRMAX ) &&
            (pDiagSignal->DiagHBrdgErr[i_index].ErrTyp != DIAACTR_ELECHBRDGDIAG_ERRNONE))
        {
            /* Get debounce status */
            stCurrDebSts = DSM_GetDebStatus(pDiagSignal->DiagHBrdgErr[i_index].DFCTyp);

            switch (pDiagSignal->DiagHBrdgErr[i_index].ErrTyp)
            {
                case (DIAACTR_ELECHBRDGDIAG_ERRCURRREDN):                           /* Current Reduction    */
                case (DIAACTR_ELECHBRDGDIAG_ERRCURRLIMN):                           /* Current Limitation   */
                {
                    if ((stCurrDebSts & (DSM_ST_DEB_PRELIM_DEF_MSK |
                            DSM_ST_DEB_PRELIM_HEAL_MSK | DSM_ST_DEB_DEFECT_MSK)) != FALSE)
                    {
                        stSigQly = DSM_QUAL_6;                      /* Signal qulaity REDUCED               */
                    }
                    else
                    {
                        /* do nothing  */
                    }
                    break;
                }
                case (DIAACTR_ELECHBRDGDIAG_ERRSCB1):             /* Short circuit error to battery at OUT1 */
                case (DIAACTR_ELECHBRDGDIAG_ERRSCG1):             /* Short circuit error to ground at OUT1  */
                case (DIAACTR_ELECHBRDGDIAG_ERRSCB2):             /* Short circuit error to battery at OUT2 */
                case (DIAACTR_ELECHBRDGDIAG_ERRSCG2):             /* Short circuit error to ground at OUT2  */
                case (DIAACTR_ELECHBRDGDIAG_ERRSCOL):             /* Short circuit over load                */
                case (DIAACTR_ELECHBRDGDIAG_ERROVERT):            /* Over Temperature                       */
                case (DIAACTR_ELECHBRDGDIAG_ERRUNDRU):            /* Under Voltage                          */
                case (DIAACTR_ELECHBRDGDIAG_ERROPENLOAD):         /* Open Load                              */
                {
                    if ((stCurrDebSts & (DSM_ST_DEB_PRELIM_DEF_MSK)) != FALSE)
                    {
                        stSigQly = DSM_QUAL_6;                      /* Signal quality REDUCED               */
                    }
                    else if ((stCurrDebSts & ( DSM_ST_DEB_PRELIM_HEAL_MSK | DSM_ST_DEB_DEFECT_MSK)) != FALSE)
                    {
                        stSigQly = DSM_QUAL_15;                     /* Signal quality INVALID               */
                    }
                    else
                    {
                        /* do nothing   */
                    }
                    break;
                }
                default:
                    break;
            }
               i_index++;   /* Next error */
        }
        if (DiaActr_ElecHBrdgDiag_DbgSigId_C == (uint16)pDiagSignal->SigId )
        {
            /* Update measuring point */
            DiaActr_ElecHBrdgDiag_stSigQly_mp = (uint8)stSigQly;
        }
    }
    /* Return the signal quality */
    return (stSigQly);
}

/************************************************************************************************************/
/* DiaActr_ElecHBrdgDiag_GetDiagCtrl - Method to indicate whether the H-Bridge output is                    */
/*                                     controlled by Diagnosis software                                     */
/* Input parameter - Signal object  (pDiagSignal)                                                           */
/* Return value  0 - Diagnosis software is not controlling the H-Bridge output                              */
/* Return value >0 - Diagnosis software is controlling the H-Bridge output                                  */
/*               1 - H-Bridge output switched off for protection of powerstage (SC/OT err exist)            */
/*               2 - Test pulse requested and awaited for it's completion (SC/OT err exist)                 */
/*               3 - Switchoff mode diagnosis is active (OL diagnosis in disable/swtoff mode)               */
/* Note: In case of test pulse requested but no more the diagnosis software is                              */
/* waiting for it's completion, then the return value will be '0'                                           */
/************************************************************************************************************/

uint8 DiaActr_ElecHBrdgDiag_GetDiagCtrl
            (const DiaActr_ElecHBrdgDiagSigClass_t * pDiagSignal)     /* Pointer to Signal object   */
{
    return (pDiagSignal->stDiagCtrl);
}
