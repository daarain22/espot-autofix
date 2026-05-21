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
 *
 *************************************************************************
 </RBHead>*/
/*
 *
 *
 *
 *
 *
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "common.h"     /* common project specifics */
/*
 **************************************************************************************************
 * Component Includes
 **************************************************************************************************
 */
#include "diaactr_elecpsdiag_inf.h"     /* own include */
#include "diaactr_elecpsdiag_priv.h"    /* own private header */

/*
 ***************************************************************************************************
 * Method Definitions
 ***************************************************************************************************
 */
/**
 * \brief Initialize parameters for signal
 */
void DiaActr_ElecPsDiagInit( DiaActr_DiagSigClass_t * pDiagSignal, uint32 SigName, uint8 SigType )
{

    if (   (SigType == DIAACTR_SIGTYPE_PWMOUT)
        || (SigType == DIAACTR_SIGTYPE_DIGOUT)
        || (SigType == DIAACTR_SIGTYPE_PMD) )
    {

        /* Init signal with name and identification parameter */
        pDiagSignal->SigName = SigName; /* Name of signal */
        pDiagSignal->SigType = SigType; /* Kind of signal */

        /* initialize all configuration with default values */
        pDiagSignal->DiagDi = FALSE; /* Enable diagnosis as default */
        pDiagSignal->TstPlsDi = FALSE; /* Enable test pulses as default */
        pDiagSignal->RepDi = FALSE; /* Enable report for signal as default */

        /* Initialize all status information for new driving cycle */
        pDiagSignal->nrTstPls = DIAACTR_ELECPSDIAG_NRTSTPLS_INIT; /* Init number or test pulse done in current driving cycle */
        RstStdPwrStgDiagSigSts (pDiagSignal);

        /* Clear error information stored in RAM mirror in HWE */
        ClearErr (pDiagSignal); /* clear the error diagnostic register of chip */
    }
    else
    {
        pDiagSignal->stSig = DIAACTR_ELECPSDIAG_FLTSTATE_INVALID; /* Signal invalid */
    }
}

/**
 * \brief Runtime configuration if the diagnosis is active or inactive
 */
void DiaActr_ElecPsDiagCfgDiag (DiaActr_DiagSigClass_t * pDiagSignal,
    uint8 DiagDi)
{
    /* configure signal diagnosis */
    pDiagSignal->DiagDi = DiagDi; /* Enable/Disable diagnosis as default */
}

/**
 * \brief Runtime configuration if test pulse for signal shall be used
 */
void DiaActr_ElecPsDiagCfgTstPls (DiaActr_DiagSigClass_t * pDiagSignal,
    uint8 TstPlsDi)
{
    /* configure signal diagnosis */
    pDiagSignal->TstPlsDi = TstPlsDi; /* Enable/Disable test pulses as default */

}

/**
 * \brief Runtime configuration to enable or disable the error report to DSM
 */
void DiaActr_ElecPsDiagCfgRep (DiaActr_DiagSigClass_t * pDiagSignal, uint8 RepDi)
{
    /* configure signal diagnosis */
    pDiagSignal->RepDi = RepDi; /* Enable/Disable report for signal */
}

/*!
 * \brief Initialize the next undefined error in the error array assigned to the signal.
 * The function check if the first error is uninitialized and if this is the case than
 * it reserves this one for the requested error.
 * If the error already defined than the function checks the next position in the error
 * array until it find one to be initialized or the maximun number of elements in the array
 * is reached.
 */
uint8 DiaActr_ElecPsDiagErrorInit (DiaActr_DiagSigClass_t * pDiagSignal,
    DSM_DFCType DFCType, uint8 ErrorType)
{
    /* local variables */
    uint8 i_Initialized = FALSE;
    uint8 i_index = 0;

    if (ErrorType <= DIAACTR_ERRTYPE_NRMAX)
    {
        /* Check if next error can be initialized */
        /* and limit of defined errors are not exceeded */
        while ((i_Initialized == FALSE) && (i_index < pDiagSignal->nrDiagErr))
        {
            if (pDiagSignal->DiagErr[i_index].ErrorType == DIAACTR_ERRTYPE_UNDEFINED)
            {
                /* Initialize position in array */
                pDiagSignal->DiagErr[i_index].DFCType = DFCType;
                pDiagSignal->DiagErr[i_index].ErrorType = ErrorType;
                /* standard configuration */
                pDiagSignal->DiagErr[i_index].TstPlsDi = FALSE; /* Default enable test pulses */
                pDiagSignal->DiagErr[i_index].RepDi = FALSE;    /* Enable report as default */
                pDiagSignal->DiagErr[i_index].stAttrib = 0 ;

                /* Reset internal status */
                pDiagSignal->DiagErr[i_index].stErrorInfo = 0;  /* Reset error info */
                pDiagSignal->DiagErr[i_index].stErrTst = 0;  /* Reset error test status */
                pDiagSignal->DiagErr[i_index].stProcErrorInfo = 0;  /* Reset error not tested once */

                /* Error initialized */
                i_Initialized = TRUE;
            }
            else
            {
                /* Try to initialize next error */
                i_index++;
            }
        }

    }

    return (i_Initialized);
}

/*!
 * \brief The method performs runtime configuration for the given signal. It configures
 * the use of test pulses and if the fault has to be reported to the DSM. Therefore
 * all the signal related errors are checked if they have to be configured.
 */
uint8 DiaActr_ElecPsDiagErrorCfg (DiaActr_DiagSigClass_t * pDiagSignal,
    uint8 TstPlsDi, uint8 RepDi, uint8 ErrorType)
{
    /* local variables */
    uint8 i_Configured = FALSE;
    uint8 i_index = 0;

    /* Check if next error have to be configured */
    /* and limit of defined errors are not exceeded */
    while ((i_Configured == FALSE) && (i_index < pDiagSignal->nrDiagErr))
    {
        if (pDiagSignal->DiagErr[i_index].ErrorType == ErrorType)
        {
            /* Do the runtime configuration */
            pDiagSignal->DiagErr[i_index].TstPlsDi = TstPlsDi; /* Default enable test pulses */
            pDiagSignal->DiagErr[i_index].RepDi    = RepDi;    /* Enable report as default   */
            pDiagSignal->DiagErr[i_index].stAttrib = 0;        /* DSM Attribute is 0 */

            /* Error initialized */
            i_Configured = TRUE;
        }
        else
        {
            i_index++;
        }
    }

    return (i_Configured);
}

/*!
 * \brief The method performs runtime configuration for the given signal. It configures
 * the use of test pulses and if the fault has to be reported to the DSM. Therefore
 * all the signal related errors are checked if they have to be configured.
 */
uint8 DiaActr_ElecPsDiagErrorCfgExt (DiaActr_DiagSigClass_t * pDiagSignal,
    uint8 TstPlsDi, uint8 RepDi, uint stAttrib, uint8 ErrorType)
{
    /* local variables */
    uint8 i_Configured = FALSE;
    uint8 i_index = 0;

    /* Check if next error have to be configured */
    /* and limit of defined errors are not exceeded */
    while ((i_Configured == FALSE) && (i_index < pDiagSignal->nrDiagErr))
    {
        if (pDiagSignal->DiagErr[i_index].ErrorType == ErrorType)
        {
            /* Do the runtime configuration */
            pDiagSignal->DiagErr[i_index].TstPlsDi = TstPlsDi; /* Default enable test pulses */
            pDiagSignal->DiagErr[i_index].RepDi    = RepDi;    /* Enable report as default   */
            pDiagSignal->DiagErr[i_index].stAttrib = stAttrib; /* DSM Attribute */

            /* Error initialized */
            i_Configured = TRUE;
        }
        else
        {
            i_index++;
        }
    }

    return (i_Configured);
}

/*!
 * \brief Resets all the signal based data with init values. Additional the signal state will be set ot
 * NoTest to show that the signal was initialized from the using SW component.
 *
 * \param pDiagSignal: Points to the signal to be initialized
 *
 * \return void
 */
static void RstStdPwrStgDiagSigSts (DiaActr_DiagSigClass_t * pDiagSignal)
{
    /* initialize all data with init values for new diagnosis cycle */
    pDiagSignal->stSig = DIAACTR_ELECPSDIAG_FLTSTATE_NOTEST; /* Signal not tested in current diagnosis cycle */
    pDiagSignal->SigErrorInfo = DIAACTR_ELECPSDIAG_ERRORINFO_INIT; /* init no error information */
    pDiagSignal->stTstPls = DIAACTR_ELECPSDIAG_TSTPLS_NO; /* No test pulse active/requested/running */
    pDiagSignal->stTimeTstPls = DIAACTR_ELECPSDIAG_TSTPLSTMR_NO; /* No time status for test pulse as no test pulse set */
    pDiagSignal->cntTstPlsTsk = DIAACTR_ELECPSDIAG_NRTSTPLS_INIT; /* Reset test pulse raster counter */
    SrvB_StopSWTmrS16 (&pDiagSignal->tiTstPlsTime); /* reset time */
}


/*!
 * \brief Resets all the signal based data with init values. Additional the signal state will be set ot
 * NoTest to show that the signal was initialized from the using SW component.
 *
 * \param pDiagSignal: Points to the signal to be initialized
 *
 * \return void
 */
static void RstStdPwrStgDiagErrSts (DiaActr_DiagSigClass_t * pDiagSignal)
{
    /* local variables */
    uint8 i_index = 0;

    /* Check if next error can be re-initialized */
    /* and limit of defined errors are not exceeded */
    while (i_index < pDiagSignal->nrDiagErr)
    {
        /* Reset internal status */
        pDiagSignal->DiagErr[i_index].stErrorInfo = 0;  /* Reset error info */
        pDiagSignal->DiagErr[i_index].stErrTst = 0;  /* Reset error test status */
        pDiagSignal->DiagErr[i_index].stProcErrorInfo = 0;  /* Reset error not tested once */

        /* Reset next error */
        i_index++;
    }
}



/**
 * \brief Service to perform the diagnosis
 */
uint8 DiaActr_ElecPsDiag (DiaActr_DiagSigClass_t * pDiagSignal,
    const DiaActr_SigPrmClass_t * pSigParams, sint32 tiDiff)
{
    /* define locals */
    uint32 DiagInternalErr = FALSE;
    sint32 RepDt = tiDiff;
    uint8 ui_index = 0;
    uint8 ui_TstPlsFinFlg = FALSE;


    /* Diagnosis for the signal is enabled? */
    if (pDiagSignal->DiagDi == FALSE)
    {
        /* HWE input information */
        /* hand over the actual HWE information, update information */
        pDiagSignal->SigErrorInfo = GetErrInfo (pDiagSignal);

        switch (pDiagSignal->stSig)
        {
            case DIAACTR_ELECPSDIAG_FLTSTATE_NOTEST: /* This state will be set during signal initialization */
            {
                /* The first error information from HWE will not be used, as it stores
                 * error information from the time diagnosis was disabled. From this time
                 * no information has to be used. The maximum time is two raster wherein
                 * invalid diagnosis information can be consist.
                 */

                /* Wait one additional state */
                pDiagSignal->stSig = DIAACTR_ELECPSDIAG_FLTSTATE_WAITSTATE;
                break;
            }
            case DIAACTR_ELECPSDIAG_FLTSTATE_WAITSTATE:
            {
                /* Read the fault status from DSM, there could be a fault from
                 * previous diagnosis cycle
                 */
                FltRead (pDiagSignal);

                /* Take care if already a fault is set in error objects */
                EvlnNxtSigSts (pDiagSignal);
                break;
            }
            case DIAACTR_ELECPSDIAG_FLTSTATE_PREFAULT:
            case DIAACTR_ELECPSDIAG_FLTSTATE_FAULT:
            case DIAACTR_ELECPSDIAG_FLTSTATE_HEALFAULT:
            case DIAACTR_ELECPSDIAG_FLTSTATE_NOFAULT:
            {
                /* At least one time error information was read by HWE */
                /* If report enabled than separate error information of the signal
                * to the particular error classes
                */
                if (pDiagSignal->RepDi == FALSE)
                {
                    /* Set state for test pulse to finished, when the finished flag of the
                    * signal error information (HWE) is set. To get current test pulse
                    * result. (Concurrent activity)
                    */

                    /* Check if test pulse for current run is finished */
                    ui_TstPlsFinFlg = EvlnTstPlsFnshd(pDiagSignal);

                    if (ui_TstPlsFinFlg)
                    {
                        /* Test pulse has finished */
                        pDiagSignal->stTstPls = DIAACTR_ELECPSDIAG_TSTPLS_FNSHD;

                        /* Store the latest test result into local buffer */
                        pDiagSignal->stPrvTstRslt = pDiagSignal->SigErrorInfo;

                        /*
                         * Test pulse can also be requested external the diagnosis function.
                         * For an external test pulse request also wait for finishing,
                         * count it for the maximum number of test pulse and set next
                         * test pulse state!
                         */
                    }
                    else /* Test pulse is running or requested or not requested*/
                    {
                        /* Test pulse is not requested */
                        if(DIAACTR_ELECPSDIAG_TSTPLSTMR_NO == pDiagSignal->stTimeTstPls)
                        {
                            /* *********************************
                            * Tested flag of SCB is set
                            * *********************************/
                            if(FALSE != ( PMD_GEI_TF_SCB_MSK & pDiagSignal->SigErrorInfo))
                            {
                                /* Set tested flag of SCB */
                                SrvB_SetBitMaskU32(&(pDiagSignal->stPrvTstRslt), PMD_GEI_TF_SCB_MSK);

                                /* Set or reset the error bit of SCB error */
                                SrvB_PutBitMaskU32(&(pDiagSignal->stPrvTstRslt), PMD_GEI_ERR_SCB_MSK,
                                SrvB_TstBitMaskU32_B( pDiagSignal->SigErrorInfo, PMD_GEI_ERR_SCB_MSK));
                            }
                            else
                            {
                                /* keep the previous error status as SCB is not testable */
                            }

                            /* *********************************
                            * Tested flag of SCG is set
                            * *********************************/
                            if(FALSE != ( PMD_GEI_TF_SCG_MSK & pDiagSignal->SigErrorInfo))
                            {
                                /* Set tested flag of SCG */
                                SrvB_SetBitMaskU32(&(pDiagSignal->stPrvTstRslt), PMD_GEI_TF_SCG_MSK);

                                /* Set or reset the error bit of SCG error */
                                SrvB_PutBitMaskU32(&(pDiagSignal->stPrvTstRslt), PMD_GEI_ERR_SCG_MSK,
                                SrvB_TstBitMaskU32_B( pDiagSignal->SigErrorInfo, PMD_GEI_ERR_SCG_MSK));
                            }
                            else
                            {
                                /* keep the previous error status as SCG is not testable */
                            }

                            /* *********************************
                            * Tested flag of OL is set
                            * *********************************/
                            if(FALSE != ( PMD_GEI_TF_OL_MSK & pDiagSignal->SigErrorInfo))
                            {
                                /* Set tested flag of OL */
                                SrvB_SetBitMaskU32(&(pDiagSignal->stPrvTstRslt), PMD_GEI_TF_OL_MSK);

                                /* Set or reset the error bit of OL error */
                                SrvB_PutBitMaskU32(&(pDiagSignal->stPrvTstRslt), PMD_GEI_ERR_OL_MSK,
                                SrvB_TstBitMaskU32_B( pDiagSignal->SigErrorInfo, PMD_GEI_ERR_OL_MSK));
                            }
                            else
                            {
                                /* keep the previous error status as OL is not testable */
                            }

                            /* *********************************
                            * Tested flag of OT is set
                            * *********************************/
                            if(FALSE != ( PMD_GEI_TF_OT_MSK & pDiagSignal->SigErrorInfo))
                            {
                                /* Set tested flag of OT */
                                SrvB_SetBitMaskU32(&(pDiagSignal->stPrvTstRslt), PMD_GEI_TF_OT_MSK);

                                /* Set or reset the error bit of OT error */
                                SrvB_PutBitMaskU32(&(pDiagSignal->stPrvTstRslt), PMD_GEI_ERR_OT_MSK,
                                SrvB_TstBitMaskU32_B( pDiagSignal->SigErrorInfo, PMD_GEI_ERR_OT_MSK));
                            }
                            else
                            {
                                /* keep the previous error status as OT is not testable */
                            }
                        }
                    }

                    /* Additionally it is only possible to evaluate and report the fault either if:
                    * - no test pulse is requested (timing state NO) OR
                    * - a test pulse has been finished (test pulse flag FINSHD)
                    */
                    if ((DIAACTR_ELECPSDIAG_TSTPLSTMR_NO == pDiagSignal->stTimeTstPls)
                       || (DIAACTR_ELECPSDIAG_TSTPLS_FNSHD == pDiagSignal->stTstPls))
                    {
                        /* Evaluate the errors and report them */
                        for (ui_index = 0; ui_index < pDiagSignal->nrDiagErr; ui_index++)
                        {
                            /* Evaluate fault */
                            DiagInternalErr |= EvlnFlt (pDiagSignal->SigErrorInfo, &pDiagSignal->DiagErr[ui_index]);
                            /* Report time since test pulse was requested */
                            RepDt = (sint32)(pDiagSignal->cntTstPlsTsk + 1) * tiDiff;
                            /* Report fault */
                            FltRprt (&pDiagSignal->DiagErr[ui_index], RepDt);
                        }
                    }

                    /* Set next signal state depending on separated fault information */
                    EvlnNxtSigSts (pDiagSignal);

                    /* Test Pulse evaluation and request */
                    DiagInternalErr |= EvlnTestPls (pDiagSignal, pSigParams);
                }
                break;
            }
            default:
            {
                /* Set signal to default */
                pDiagSignal->stSig = DIAACTR_ELECPSDIAG_FLTSTATE_INVALID;
                break;
            }
        }
    }
    else
    {
        /* Is the signal initialized already
         * and contains a valide signal state
         */
        if (   (pDiagSignal->stSig == DIAACTR_ELECPSDIAG_FLTSTATE_NOTEST)
            || (pDiagSignal->stSig == DIAACTR_ELECPSDIAG_FLTSTATE_NOFAULT)
            || (pDiagSignal->stSig == DIAACTR_ELECPSDIAG_FLTSTATE_FAULT)
            || (pDiagSignal->stSig == DIAACTR_ELECPSDIAG_FLTSTATE_PREFAULT)
            || (pDiagSignal->stSig == DIAACTR_ELECPSDIAG_FLTSTATE_HEALFAULT)
            || (pDiagSignal->stSig == DIAACTR_ELECPSDIAG_FLTSTATE_WAITSTATE))
        {
            /* Signal was already initialized correct
             * now initialize all static parameters
             */
            RstStdPwrStgDiagSigSts( pDiagSignal );
            /* Initialize all static parameter for
             * the errors which has to be initialized
             * new
             */
            RstStdPwrStgDiagErrSts( pDiagSignal );
        }
        else
        {
            /* Set signal to default */
            pDiagSignal->stSig = DIAACTR_ELECPSDIAG_FLTSTATE_INVALID;
        }
    }

    /* Only update measurement points if signal id is not equal 0xFFFFFFFF*/
    if (DiaActr_ElecPsDiag_DbgSigId_C != 0xFFFFFFFF)
    {
        /* Shall the diagnostic signal measurement points be udpated */
        if (   (pDiagSignal->SigName == DiaActr_ElecPsDiag_DbgSigId_C)
            && (pDiagSignal->SigType == DiaActr_ElecPsDiag_DbgSigTyp_C)
            && (DiaActr_ElecPsDiag_DbgSigTyp_C != 0)
            )
            {
                /* Update measurement point */
                UpdtMeasmInfo( pDiagSignal );
            }
    }

    /* return always TRUE as the return value will not be used at the
     * moment. For future the service can return FALSE in case diagnosis
     * was not possible
     */
    return TRUE;
}

/**
 * \brief Calculate the next state. If one error object has a permanent fault the signal is defined
 * as "Signal Fault". If the signal has no permanent fault but one error objectz is in preliminary defect the
 * signal is defined as "Preliminary Fault". If no permanent fault and no preliminary defect and one
 * error object is in preliminary heal the signal is defined as "Healing fault".
 *
 */
static void EvlnNxtSigSts( DiaActr_DiagSigClass_t * pDiagSignal )
{
    /* define locals */
    uint8 ui_index = 0;
    /* DSM SFC state */
    uint ui_fltlvl = 0;
    uint ui_lastdebflt = 0;
    uint ui_deblvl = 0;
    uint ui_tstflg = 0;

    /*
    * Fault priority for signal state
    *
    * Priority high
    * |
    * |        Permanent fault
    * |        Healing fault
    * |        Preliminary fault
    * |        No Fault
    * +-----------------------
    * Priority low
    *
    * The priority depends also on setting the shut off request. As during healing the
    * shut off is set the priority is higher.
    *
    */

    /* Next state the signal is tested once and signal state is no fault */
    pDiagSignal->stSig = DIAACTR_ELECPSDIAG_FLTSTATE_NOFAULT;

    /* Calculate next signal state */
    for (ui_index = 0; ui_index < pDiagSignal->nrDiagErr; ui_index++)
    {
        /* Get error level DFC */
        ui_fltlvl = DSM_GetSFCErr( pDiagSignal->DiagErr[ui_index].stDSMSFCType );
        /* Get last debounced fault state of DFC */
        ui_lastdebflt = DSM_GetSFCErD( pDiagSignal->DiagErr[ui_index].stDSMSFCType );
        /* Get debounce level of the DFC */
        ui_deblvl = DSM_GetSFCDeb( pDiagSignal->DiagErr[ui_index].stDSMSFCType );
        /* Get tested flag of the DFC*/
        ui_tstflg = DSM_GetSFCTst( pDiagSignal->DiagErr[ui_index].stDSMSFCType );

        /* If one permanent fault is active and tested flag of DFC is set, signal defined as defect */
        if ((ui_lastdebflt) && (ui_deblvl == DSM_DEBOUNCE_PERCENT_100))
        {
            /*Checking tested flag of DFC - set or reset by ON-OFF T15*/
            if (ui_tstflg != 0)
            {
                /* If tested flag of DFC is already set
                 --> Checked error has a permanent fault set signal as faulty
                */
                pDiagSignal->stSig = DIAACTR_ELECPSDIAG_FLTSTATE_FAULT;
            }
            else
            {
                /*In case tested flag of DFC is reset by ON-OFF T15 and error is permanent fault
                  1) DiaActr_ElecPsDiag will move state to PRELIMINARY FAULT
                  2) Requesting test pulse every raster
                */
                pDiagSignal->stSig = DIAACTR_ELECPSDIAG_FLTSTATE_PREFAULT;
            }
            /* with one permanent fault signal is faulty. Do not check next error class */
            break;
        }
        /* If one signal is in preliminary heal and no permanent fault
        * it is defined as healing fault
        */
        else if ((ui_lastdebflt) && (!(ui_deblvl == DSM_DEBOUNCE_PERCENT_100))
                )
        {
            /* One fault detected as healing fault */
            pDiagSignal->stSig = DIAACTR_ELECPSDIAG_FLTSTATE_HEALFAULT;
        }
        /* If one signal in preliminary defect and no permanent fault and no healing fault
        * it is defined as preliminary defect
        */
        else if ((pDiagSignal->stSig != DIAACTR_ELECPSDIAG_FLTSTATE_HEALFAULT) && (!ui_lastdebflt) &&
                ((!(ui_deblvl == DSM_DEBOUNCE_PERCENT_00)) || ((ui_fltlvl == DSM_FAULT_PERCENT_100)))
                )
        {
            /* One fault detected as preliminary defect */
            pDiagSignal->stSig = DIAACTR_ELECPSDIAG_FLTSTATE_PREFAULT;
        }
        else
        {
            /* empty else to reduce misra violation */
        }
    }
}

/**
 * \brief The function calculates the next timer state. If one error object has a preliminary defect
 * or preliminary heal, use DIAACTR_ELECPSDIAG_TSTPLSTMR_EVRYRSTR. If non electrical error object (OT) has a permanent
 * defect use timer class 1. If one electrical error object has a permanent defect use timer class 2.
 * Otherwise keep state as before.
 */
static uint8 EvlnNxtTimeTstPlsSts( const DiaActr_DiagSigClass_t * pDiagSignal )
{
    /* local definitions */
    uint8 ui_nextstate = DIAACTR_ELECPSDIAG_TSTPLSTMR_NO;
    uint8 ui_index = 0;
    /* DSM SFC state */
    uint ui_fltlvl = 0;
    uint ui_lastdebflt = 0;
    uint ui_deblvl = 0;
    uint ui_tstflg = 0;
    /*
     * Priority of timer states
     *
     * Priority high
     * |
     * |        DIAACTR_ELECPSDIAG_TSTPLSTMR_EVRYRSTR
     * |        DIAACTR_ELECPSDIAG_TSTPLSTMR_TM2
     * |        DIAACTR_ELECPSDIAG_TSTPLSTMR_TM1
     * |        DIAACTR_ELECPSDIAG_TSTPLSTMR_NO
     * +-----------------------
     * Priority low
     *
     */

    /* Calculate next test pulse timer state */
    for (ui_index = 0; ui_index < pDiagSignal->nrDiagErr; ui_index++)
    {
        if (FALSE == pDiagSignal->DiagErr[ui_index].TstPlsDi)
        {

            /* Get error level DFC */
            ui_fltlvl = DSM_GetSFCErr( pDiagSignal->DiagErr[ui_index].stDSMSFCType );
            /* Get last debounced fault state of DFC */
            ui_lastdebflt = DSM_GetSFCErD( pDiagSignal->DiagErr[ui_index].stDSMSFCType );
            /* Get debounce level of the DFC */
            ui_deblvl = DSM_GetSFCDeb( pDiagSignal->DiagErr[ui_index].stDSMSFCType );
            /* Get tested flag of the DFC*/
            ui_tstflg = DSM_GetSFCTst( pDiagSignal->DiagErr[ui_index].stDSMSFCType );

            /* If one error object has preliminary defect or heal set timer status */
            if ((ui_lastdebflt && (!(ui_deblvl == DSM_DEBOUNCE_PERCENT_100)))        /* Healing */
               || ((!ui_lastdebflt) && ((!(ui_deblvl == DSM_DEBOUNCE_PERCENT_00))    /* Preliminary */
                  || (ui_fltlvl == DSM_FAULT_PERCENT_100))))                         /* Preliminary */
            {
                /* Calculate next timer state, if one is detected as preliminary than stop */
                ui_nextstate = DIAACTR_ELECPSDIAG_TSTPLSTMR_EVRYRSTR;
                break;
            }
            /* If error object with higher timer class has an permanent error */
            else if ((pDiagSignal->DiagErr[ui_index].ErrorType == DIAACTR_ERRTYPE_OT)
                && ((ui_fltlvl == DSM_FAULT_PERCENT_100) && (ui_lastdebflt)))
            {
                /* Check the status tested flag of DFC */
                if (ui_tstflg != 0)
                {
                    /* Tested flag of DFC is set
                       One error object has a permanent error use timer class 2
                    */
                    ui_nextstate = DIAACTR_ELECPSDIAG_TSTPLSTMR_TM2;
                }
                else
                {
                    /* Tested flag of DFC is reset
                       Requesting test pulse every raster
                    */
                    ui_nextstate = DIAACTR_ELECPSDIAG_TSTPLSTMR_EVRYRSTR;
                }

            }
            /* If error object with lower timer class has an permanent error */
            else if ((ui_nextstate != DIAACTR_ELECPSDIAG_TSTPLSTMR_TM2)
                && ((ui_fltlvl == DSM_FAULT_PERCENT_100) && (ui_lastdebflt)))
            {
                /* Check the status tested flag of DFC */
                if (ui_tstflg != 0)
                {
                    /* Tested flag of DFC is set
                       --> One error object has a permanent error use timer class 1
                    */
                    ui_nextstate = DIAACTR_ELECPSDIAG_TSTPLSTMR_TM1;
                }
                else
                {
                    /* Tested flag of DFC is reset
                       --> Requesting test pulse every raster
                    */
                    ui_nextstate = DIAACTR_ELECPSDIAG_TSTPLSTMR_EVRYRSTR;
                }
            }
            else
            {
                /* empty else to avoid misra violation */
            }
        }
    }

    return (ui_nextstate);
}


/**
 * \brief
 */
static uint8 EvlnTstPlsTimer (uint8 stTimeTstPls, DiaActr_DiagSigClass_t * pDiagSig,
    const DiaActr_SigPrmClass_t * pDiagSigPrm)
{

    bool stTmrStrt;
    uint8 ret_val = FALSE;

    switch (stTimeTstPls)
    {
    /* Permanent error for timer class 2 (OT) or 1 (SCB/SCG/OL) detected */
    case DIAACTR_ELECPSDIAG_TSTPLSTMR_TM2:
        /* Read back if timer started */
        stTmrStrt = (SrvB_TestSWTmrS16 (&pDiagSig->tiTstPlsTime) == FALSE);
        /* Check if the timer started */
        if (stTmrStrt == TRUE)
        {
            /* check if timer exceeds requested time class */
            if (SrvB_DiffSWTmrS16 (&pDiagSig->tiTstPlsTime)
                >= pDiagSigPrm->tiBtwOTFlt_C)
            {
                ret_val = TRUE;
                SrvB_StartSWTmrS16 (&pDiagSig->tiTstPlsTime);
            }
        }
        else
        {
            /* Restart the timer */
            SrvB_StartSWTmrS16 (&pDiagSig->tiTstPlsTime);
            /* Send first raster test pulse and than after time exceeded */
            ret_val = TRUE;
        }
        break;
    case DIAACTR_ELECPSDIAG_TSTPLSTMR_TM1:
        /* Read back if timer started */
        stTmrStrt = (SrvB_TestSWTmrS16 (&pDiagSig->tiTstPlsTime) == FALSE);
        /* Check if the timer started */
        if (stTmrStrt == TRUE)
        {
            /* check if timer exceeds requested time class */
            if (SrvB_DiffSWTmrS16 (&pDiagSig->tiTstPlsTime)
                >= pDiagSigPrm->tiBtwElecFlt_C)
            {
                ret_val = TRUE;
                SrvB_StartSWTmrS16 (&pDiagSig->tiTstPlsTime);
            }
        }
        else
        {
            /* Restart the timer */
            SrvB_StartSWTmrS16 (&pDiagSig->tiTstPlsTime);
            /* Send first raster test pulse and than after time exceeded */
            ret_val = TRUE;
        }
        break;
    case DIAACTR_ELECPSDIAG_TSTPLSTMR_EVRYRSTR:
        ret_val = TRUE; /* Every raster elapse always, no timer is used */
        SrvB_StopSWTmrS16 (&pDiagSig->tiTstPlsTime);
        break;
    case DIAACTR_ELECPSDIAG_TSTPLSTMR_NO:
    default:
        ret_val = FALSE; /* No test pulse request */
        SrvB_StopSWTmrS16 (&pDiagSig->tiTstPlsTime);
        break;
    }

    return(ret_val);
}

/**
 * \brief The function evaluates depending on the timer state if a test pulse has
 * to be send or not. Therefore it evaluates the timer and the status and derives
 * there from the status for the test pulse.
 */
static uint8 EvlnTestPls (DiaActr_DiagSigClass_t * pDiagSig,
                          const DiaActr_SigPrmClass_t * pSigPrm)
{
    uint8 ret_val = FALSE;
    uint8 next_stTstPls;
    uint8 next_stTimeTstPls;
    uint8 timer_exceeded;

    /* initialize with next state */
    next_stTstPls = pDiagSig->stTstPls;
    next_stTimeTstPls = pDiagSig->stTimeTstPls;

    /*
     * Evaluate if the maximum number of test pulses is reached.
     * For endless testing the maximum value of uint32 0xFFFFFFFF
     * has to be set in calibration parameter nrTstPls_C
     */
    if (  (pDiagSig->TstPlsDi == FALSE)                  /* test pulse is global NOT disabled */
       && ((pDiagSig->nrTstPls < pSigPrm->nrTstPls_C)    /* maximum number of test pulses not exceed */
          || (pSigPrm->nrTstPls_C == DIAACTR_ELECPSDIAG_TSTPLS_ENDLESS)))   /* or endless test pulse required */
    {
        /* Evaluate the test pulse timing state */
        next_stTimeTstPls = EvlnNxtTimeTstPlsSts (pDiagSig);
    }
    else
    {
        /* Keep timing state at no timer needed */
        next_stTimeTstPls = DIAACTR_ELECPSDIAG_TSTPLSTMR_NO;
    }

    /* Evaluate the timing of the fault */
    timer_exceeded = EvlnTstPlsTimer (next_stTimeTstPls, pDiagSig, pSigPrm);

    switch (next_stTstPls)
    {
    case DIAACTR_ELECPSDIAG_TSTPLS_NO:
        ret_val = TRUE;
        /* Reset variable to count raster a test pulse was not finished */
        pDiagSig->cntTstPlsTsk = 0;

        if (timer_exceeded == TRUE) /* timer exceed */
        {
            /* request a test pulse */
            /* MISRA RULE 16.10 VIOLATION: Return value not used as if a test pulse
             * can not be requested the re-request mechanism is used.
             */
            ExecTstPls (pDiagSig->SigName, pDiagSig->SigType);
            /* test pulse could be requested from HWE - go into TstPls_Rqst state */
            next_stTstPls = DIAACTR_ELECPSDIAG_TSTPLS_RQSTD;
        }
        break;
    case DIAACTR_ELECPSDIAG_TSTPLS_RQSTD:
        ret_val = TRUE;
        if ((pDiagSig->SigErrorInfo & PMD_GEI_TST_TRU_MSK) == PMD_GEI_TST_TRU_MSK)
        {
            /* HWE tst pls running flag has been set */
            pDiagSig->cntTstPlsTsk++;
            next_stTstPls = DIAACTR_ELECPSDIAG_TSTPLS_RUN;
        }
        else if (pDiagSig->cntTstPlsTsk >= DIAACTR_ELECPSDIAG_TSTPLSRSTRNUMMAX)
        {
            /* max. amount of rasters waited until tst pulse finishs */
            pDiagSig->cntTstPlsTsk = 0;

            /* request a test pulse */
            /* MISRA RULE 16.10 VIOLATION: Return value not used as if a test pulse
             * can not be requested the re-request mechanism is used.
             */
            ExecTstPls (pDiagSig->SigName, pDiagSig->SigType);
            next_stTstPls = DIAACTR_ELECPSDIAG_TSTPLS_RETRGRD;
        }
        else if (((pDiagSig->SigErrorInfo & PMD_GEI_TST_TRU_MSK) == FALSE)
            && ((pDiagSig->SigErrorInfo & PMD_GEI_TST_FIN_MSK) == FALSE)
            && ((pDiagSig->SigErrorInfo & PMD_GEI_TST_TRQ_MSK) == FALSE))
        {
            /* Tst pulse can be requested again */
            pDiagSig->cntTstPlsTsk++;
            /* request a test pulse */
            /* MISRA RULE 16.10 VIOLATION: Return value not used as if a test pulse
             * can not be requested the re-request mechanism is used.
             */
            ExecTstPls (pDiagSig->SigName, pDiagSig->SigType);
            /* Test pulse re requested */
            next_stTstPls = DIAACTR_ELECPSDIAG_TSTPLS_RETRGRD;
        }
        else
        {
            /* wait until tst pulse finish - stay in this state */
            pDiagSig->cntTstPlsTsk++;
        }
        break;
    case DIAACTR_ELECPSDIAG_TSTPLS_RUN:
        ret_val = TRUE;
        if (pDiagSig->cntTstPlsTsk >= DIAACTR_ELECPSDIAG_TSTPLSRSTRNUMMAX)
        {
            /* max. amount of rasters waited until tst pulse finishs */
            /* Tst pulse can be requested again */
            pDiagSig->cntTstPlsTsk = 0;
            /* request a test pulse */
            /* MISRA RULE 16.10 VIOLATION: Return value not used as if a test pulse
             * can not be requested the re-request mechanism is used.
             */
            ExecTstPls (pDiagSig->SigName, pDiagSig->SigType);
            /* Test pulse re requested */
            next_stTstPls = DIAACTR_ELECPSDIAG_TSTPLS_RETRGRD;
        }
        else if (((pDiagSig->SigErrorInfo & PMD_GEI_TST_TRU_MSK) == FALSE)
            && ((pDiagSig->SigErrorInfo & PMD_GEI_TST_FIN_MSK) == FALSE)
            && ((pDiagSig->SigErrorInfo & PMD_GEI_TST_TRQ_MSK) == FALSE))
        {
            /* Tst pulse can be requested again */
            pDiagSig->cntTstPlsTsk ++;
            /* request a test pulse */
            /* MISRA RULE 16.10 VIOLATION: Return value not used as if a test pulse
             * can not be requested the re-request mechanism is used.
             */
            ExecTstPls (pDiagSig->SigName, pDiagSig->SigType);
            /* Test pulse re requested */
            next_stTstPls = DIAACTR_ELECPSDIAG_TSTPLS_RETRGRD;
        }
        else
        {
            /* wait until test pulse finishes - stay in this state */
            pDiagSig->cntTstPlsTsk++;
        }
        break;
    case DIAACTR_ELECPSDIAG_TSTPLS_FNSHD:
        ret_val = TRUE;
        pDiagSig->nrTstPls++;
        pDiagSig->cntTstPlsTsk = 0;

        /* If the timing status requested in every raster the test pulse
        * than directly goto the test pulse requested state!
        */
        if (timer_exceeded == TRUE)
        {
            /* request a test pulse */
            /* MISRA RULE 16.10 VIOLATION: Return value not used as if a test pulse
             * can not be requested the re-request mechanism is used.
             */
            ExecTstPls (pDiagSig->SigName, pDiagSig->SigType);
            next_stTstPls = DIAACTR_ELECPSDIAG_TSTPLS_RQSTD;
        }
        /*
        * Else the timing of test pulse is not requested in every raster so
        * go back to no test pulse requested state.
        */
        else
        {
            next_stTstPls = DIAACTR_ELECPSDIAG_TSTPLS_NO;
        }

        break;
    case DIAACTR_ELECPSDIAG_TSTPLS_RETRGRD:
        ret_val = FALSE;
        if (pDiagSig->cntTstPlsTsk >= DIAACTR_ELECPSDIAG_TSTPLSRSTRNUMMAX)
        {
            /* max. amount of rasters waited until test pulse finishes */
            /* stop waiting - start from beginning */
            pDiagSig->cntTstPlsTsk = 0;
            /* MISRA RULE 16.10 VIOLATION: Return value not used as if a test pulse
             * can not be requested the re-request mechanism is used.
             */
            ExecTstPls (pDiagSig->SigName, pDiagSig->SigType);
        }
        else if (((pDiagSig->SigErrorInfo & PMD_GEI_TST_TRU_MSK) == FALSE)
            && ((pDiagSig->SigErrorInfo & PMD_GEI_TST_FIN_MSK) == FALSE)
            && ((pDiagSig->SigErrorInfo & PMD_GEI_TST_TRQ_MSK) == FALSE))
        {
            /* Tst pulse can be requested again */
            pDiagSig->cntTstPlsTsk ++;
            /* request a test pulse */
            /* MISRA RULE 16.10 VIOLATION: Return value not used as if a test pulse
             * can not be requested the re-request mechanism is used.
             */
            ExecTstPls (pDiagSig->SigName, pDiagSig->SigType);
        }
        else
        {
            /* wait until tst pulse finish - stay in this state */
            pDiagSig->cntTstPlsTsk++;
        }
        break;
    default:
        break;
    }
    /* set state as next state */
    pDiagSig->stTstPls = next_stTstPls;
    pDiagSig->stTimeTstPls = next_stTimeTstPls;

    return ret_val;
}

/**
 * \brief Reset the error for the given signal in the lower level driver (HWE) of the device
 */
static void ClearErr (const DiaActr_DiagSigClass_t * DiagSigName)
{
    if (DiagSigName->SigType == DIAACTR_SIGTYPE_PWMOUT)
    {
        PARAM_UNUSED(PwmOut_GetErrorInfo ((Pwmout_signal_t)DiagSigName->SigName));
    }
    else if (DiagSigName->SigType == DIAACTR_SIGTYPE_DIGOUT)
    {
        PARAM_UNUSED(Dio_GetErrorInfoFunc ((Dio_Signal_t)DiagSigName->SigName));
    }
    else if (DiagSigName->SigType == DIAACTR_SIGTYPE_PMD)
    {
        PARAM_UNUSED(Pmd_GetErr ((uint16)DiagSigName->SigName));
    }
    else
    {
        /* #error >>>>>>>>>> Signal type unsupported <<<<<<<<<<<< */
    }
}

/**
 * \brief Call the correct function for the signal for the error information of HWE
 */
static uint32 GetErrInfo (const DiaActr_DiagSigClass_t * DiagSigName)
{

    uint32 loc_buffer = 0;
    uint16 loc_pmdbuffer = 0;

    if (DiagSigName->SigType == DIAACTR_SIGTYPE_PWMOUT)
    {
        loc_buffer = PwmOut_GetErrorInfo ((Pwmout_signal_t)DiagSigName->SigName);
    }
    else if (DiagSigName->SigType == DIAACTR_SIGTYPE_DIGOUT)
    {
        loc_buffer = Dio_GetErrorInfoFunc ((Dio_Signal_t)DiagSigName->SigName);
    }
    else if (DiagSigName->SigType == DIAACTR_SIGTYPE_PMD)
    {
        /* Read error information of 16 bit pmd function */
        loc_pmdbuffer = Pmd_GetErr ((uint16)DiagSigName->SigName);
        /* Set corresponding bits in 32 bit meaning */
        /* For the error information */
        SrvB_PutBitMaskU32(&loc_buffer, PMD_GEI_ERR_SCB_MSK, SrvB_TstBitMaskU16_B(loc_pmdbuffer, PMD_GE_ERR_SCB_MSK));
        SrvB_PutBitMaskU32(&loc_buffer, PMD_GEI_ERR_SCG_MSK, SrvB_TstBitMaskU16_B(loc_pmdbuffer, PMD_GE_ERR_SCG_MSK));
        SrvB_PutBitMaskU32(&loc_buffer, PMD_GEI_ERR_OT_MSK, SrvB_TstBitMaskU16_B(loc_pmdbuffer, PMD_GE_ERR_SCB_OT_MSK));
        SrvB_PutBitMaskU32(&loc_buffer, PMD_GEI_ERR_SCBOT_MSK, SrvB_TstBitMaskU16_B(loc_pmdbuffer, PMD_GE_ERR_SCB_OT_MSK));
        SrvB_PutBitMaskU32(&loc_buffer, PMD_GEI_ERR_OV_MSK, SrvB_TstBitMaskU16_B(loc_pmdbuffer, PMD_GE_ERR_SCB_OT_OV_MSK));
        SrvB_PutBitMaskU32(&loc_buffer, PMD_GEI_ERR_OL_MSK, SrvB_TstBitMaskU16_B(loc_pmdbuffer, PMD_GE_ERR_OL_MSK));
        /* For communication errors */
        SrvB_PutBitMaskU32(&loc_buffer, PMD_GEI_ERR_COM_MSK, SrvB_TstBitMaskU16_B(loc_pmdbuffer, PMD_GE_ERR_COM_MSK));
        SrvB_PutBitMaskU32(&loc_buffer, PMD_GEI_ERR_SPI_MSK, SrvB_TstBitMaskU16_B(loc_pmdbuffer, PMD_GE_ERR_SPI_MSK));
        /* For the tested information */
        SrvB_PutBitMaskU32(&loc_buffer, PMD_GEI_TF_SCB_MSK, SrvB_TstBitMaskU16_B(loc_pmdbuffer, PMD_GE_TF_SCB_MSK));
        SrvB_PutBitMaskU32(&loc_buffer, PMD_GEI_TF_SCG_MSK, SrvB_TstBitMaskU16_B(loc_pmdbuffer, PMD_GE_TF_SCG_MSK));
        SrvB_PutBitMaskU32(&loc_buffer, PMD_GEI_TF_OT_MSK, SrvB_TstBitMaskU16_B(loc_pmdbuffer, PMD_GE_TF_OT_MSK));
        SrvB_PutBitMaskU32(&loc_buffer, PMD_GEI_TF_OL_MSK, SrvB_TstBitMaskU16_B(loc_pmdbuffer, PMD_GE_TF_OL_MSK));
        /* diagnosis running information combined in 16 bit information */
        SrvB_PutBitMaskU32(&loc_buffer, PMD_GEI_TST_DRQ_MSK, SrvB_TstBitMaskU16_B(loc_pmdbuffer, PMD_GE_TST_TRU_MSK));
        SrvB_PutBitMaskU32(&loc_buffer, PMD_GEI_TST_DRU_MSK, SrvB_TstBitMaskU16_B(loc_pmdbuffer, PMD_GE_TST_TRU_MSK));
        SrvB_PutBitMaskU32(&loc_buffer, PMD_GEI_TST_TRU_MSK, SrvB_TstBitMaskU16_B(loc_pmdbuffer, PMD_GE_TST_TRU_MSK));
        /* test pulse finished flag */
        SrvB_PutBitMaskU32(&loc_buffer, PMD_GEI_TST_TRQ_MSK, SrvB_TstBitMaskU16_B(loc_pmdbuffer, PMD_GE_TST_TRQ_MSK));
        SrvB_PutBitMaskU32(&loc_buffer, PMD_GEI_TST_FIN_MSK, SrvB_TstBitMaskU16_B(loc_pmdbuffer, PMD_GE_TST_FIN_MSK));
        /* New diagnosis error information received */
        SrvB_PutBitMaskU32(&loc_buffer, PMD_GEI_NEW_MSK, SrvB_TstBitMaskU16_B(loc_pmdbuffer, PMD_GE_NEW_MSK));
    }
    else
    {
        /* #error >>>>>>>>>> Signal type unsupported <<<<<<<<<<<< */
    }

    return (loc_buffer);
}

/**
 * \brief Execute the test pulse for given signal
 */
uint32 DiaActr_ElecPsDiag_ExecTstPls (const DiaActr_DiagSigClass_t * pDiagSignal)
{
    /* locals */
    uint32 loc_buffer = 0;

    loc_buffer = ExecTstPls (pDiagSignal->SigName, pDiagSignal->SigType);

    /* return (loc_buffer); */
    return loc_buffer;
}

/**
 * \brief Is calibrated number of test pulse reached, return TRUE
 */
uint8 DiaActr_ElecPsDiag_NrTestPlsExs( const DiaActr_DiagSigClass_t * pDiagSignal, const DiaActr_SigPrmClass_t * pSigParams )
{
    /* define locals */
    uint8 loc_retval = FALSE;

    if ((pSigParams->nrTstPls_C != DIAACTR_ELECPSDIAG_TSTPLS_ENDLESS)
        && (pDiagSignal->nrTstPls >= pSigParams->nrTstPls_C))
    {
        loc_retval = TRUE;
    }

    /* return if maximum number of test pulse exceed */
    return (loc_retval);
}



/**
 * \brief Execute the test pulse corresponding to the signal type
 */
static uint32 ExecTstPls (uint32 SignalName, uint8 SignalType)
{
    /* locals */
    uint32 loc_buffer = 0;

    if (SignalType == DIAACTR_SIGTYPE_PWMOUT)
    {
        loc_buffer = PwmOut_TstImp ((Pwmout_signal_t)SignalName);
    }
    else if (SignalType == DIAACTR_SIGTYPE_DIGOUT)
    {
        loc_buffer = Dio_TstImpFunc ((Dio_Signal_t)SignalName);
    }
    else if (SignalType == DIAACTR_SIGTYPE_PMD)
    {
        loc_buffer = (uint32) Pmd_TstImp((uint16)SignalName);
    }
    else
    {
        /* #error >>>>>>>>>> Signal type unsupported <<<<<<<<<<<< */
    }

    /* return (loc_buffer); */
    return loc_buffer;
}

/**
 * \brief Report the error to the DSM
 */
static void FltRprt (DiaActr_DiagErrClass_t * pErrorDiagnosis, sint32 tiDiff)
{
    /* Is the error type supported */
    if ((pErrorDiagnosis->ErrorType <= DIAACTR_ERRTYPE_NRMAX)
     && (pErrorDiagnosis->ErrorType != DIAACTR_ERRTYPE_UNDEFINED))
    {
        /* Check if report for signal is enabled and the testability is given */
        if ((pErrorDiagnosis->RepDi == FALSE) && (pErrorDiagnosis->stErrTst != FALSE))
        {
            /* Report error only if report is enabled
            * and error was in testable state */
            /* MISRA RULE 10.1 VIOLATION: The DSM_DebRepCheck() expects the last parameter to be of
             * type uint32. But DT is defined of type sint32 in ESC. There will be no data loss as
             * time cannot be -ve and uint32 can accomodate bigger value than sint32
             */
            pErrorDiagnosis->stDSMDebRep
                = DSM_DebRepCheck ( pErrorDiagnosis->DFCType,
                ((pErrorDiagnosis->stErrorInfo == FALSE) ? DSM_FAULT_PERCENT_00 : DSM_FAULT_PERCENT_100),
                pErrorDiagnosis->stAttrib,
                (uint32) tiDiff);
        }
        else
        {
            /* Read fault status from DSM, until report disabled */
            pErrorDiagnosis->stDSMDebRep = DSM_GetDebStatus (
                pErrorDiagnosis->DFCType);
        }

        /* Read current status of the DFC into SFC variable */
        pErrorDiagnosis->stDSMSFCType = DSM_GetCheckStatus(
                pErrorDiagnosis->DFCType );
    }
    else
    {
        /* default value */
        pErrorDiagnosis->stDSMDebRep = 0;
        /* default value */
        pErrorDiagnosis->stDSMSFCType = 0;
    }
}

/**
 * \brief Read the fault information from the DSM
 */
static void FltRead (DiaActr_DiagSigClass_t * pDiagSignal)
{
    /* define locals */
    uint8 ui_index = 0;

    if (   (pDiagSignal->SigType == DIAACTR_SIGTYPE_PWMOUT)
        || (pDiagSignal->SigType == DIAACTR_SIGTYPE_DIGOUT)
        || (pDiagSignal->SigType == DIAACTR_SIGTYPE_PMD) )
    {
        /* Read for all errors the status */
        for (ui_index = 0; ui_index < pDiagSignal->nrDiagErr; ui_index++)
        {
            if (pDiagSignal->DiagErr[ui_index].ErrorType != DIAACTR_ERRTYPE_UNDEFINED)
            {
                /* Read debounce status from DSM */
                pDiagSignal->DiagErr[ui_index].stDSMDebRep = DSM_GetDebStatus (
                    pDiagSignal->DiagErr[ui_index].DFCType);
                /*
                 * A value of the type DSM_SFCType is returned, which represents
                 * a copy of the DSM internal Status word. This information is
                 * necessary to have a plausible value in case the debounce in
                 * manipulated externel (reset, or debounce switched off)
                 */
                pDiagSignal->DiagErr[ui_index].stDSMSFCType = DSM_GetCheckStatus(
                    pDiagSignal->DiagErr[ui_index].DFCType );
            }
            else
            {
                /* Signal not supported clear DSM internal information */
                pDiagSignal->DiagErr[ui_index].stDSMDebRep = 0;
                pDiagSignal->DiagErr[ui_index].stDSMSFCType = 0;
            }
        }
    }
    else
    {
        for (ui_index = 0; ui_index < pDiagSignal->nrDiagErr; ui_index++)
        {
            /* Signal not supported clear DSM internal information */
            pDiagSignal->DiagErr[ui_index].stDSMDebRep = 0;
            pDiagSignal->DiagErr[ui_index].stDSMSFCType = 0;
        }
    }
}

/**
 * \brief Evaluate the signal error information to the corresponding error object
 */
static uint32 EvlnFlt (uint32 ErrorInfo, DiaActr_DiagErrClass_t * pErrorDiagnosis)
{
    /* local return value */
    uint32 ret_val = FALSE;


    /* Check for communication or spi error if the diagnosis information can be read */
    if (ErrorInfo & (PMD_GEI_ERR_COM_MSK | PMD_GEI_ERR_SPI_MSK))
    {
        /* A communication or spi error was detected, do not evaluate the error
        * current error information. Return "0" to signalize evaluation was not possible
        * this information can be used for a common diagnosis error - diagnosis not possible
        */
        ret_val = TRUE;

        /* Error not in testable state */
        pErrorDiagnosis->stErrTst = FALSE;
    }
    else
    {
        /* no communication error and new information available */
        /* Check if any error is existing in fault entries */
        if (ErrorInfo & PMD_GEI_TF_MSK)
        {
            /* At minimum one fault was testable, evaluate for the error type the fault */
            switch (pErrorDiagnosis->ErrorType)
            {
            case (DIAACTR_ERRTYPE_SCB): /* Error type is short circuit to battery */
            {
                /* Store error information */
                pErrorDiagnosis->stErrorInfo = ErrorInfo & PMD_GEI_ERR_SCB_MSK;
                /* Store test information */
                pErrorDiagnosis->stErrTst = ErrorInfo & PMD_GEI_TF_SCB_MSK;
                /* Was error at least tested once in current diagnosis cycle */
                pErrorDiagnosis->stProcErrorInfo |= pErrorDiagnosis->stErrTst;
                /* No internal diagnosis error */
                ret_val = FALSE;
                break;
            }
            case (DIAACTR_ERRTYPE_SCG):
            {
                /* Store error information */
                pErrorDiagnosis->stErrorInfo = ErrorInfo & PMD_GEI_ERR_SCG_MSK;
                /* Store test information */
                pErrorDiagnosis->stErrTst = ErrorInfo & PMD_GEI_TF_SCG_MSK;
                /* Was error at least tested once in current diagnosis cycle */
                pErrorDiagnosis->stProcErrorInfo |= pErrorDiagnosis->stErrTst;
                /* No internal diagnosis error */
                ret_val = FALSE;
                break;

            }
            case (DIAACTR_ERRTYPE_OL):
            {
                /* Store error information */
                pErrorDiagnosis->stErrorInfo = ErrorInfo & PMD_GEI_ERR_OL_MSK;
                /* Store test information */
                pErrorDiagnosis->stErrTst = ErrorInfo & PMD_GEI_TF_OL_MSK;
                /* Was error at least tested once in current diagnosis cycle */
                pErrorDiagnosis->stProcErrorInfo |= pErrorDiagnosis->stErrTst;
                /* No internal diagnosis error */
                ret_val = FALSE;
                break;

            }
            case (DIAACTR_ERRTYPE_OT):
            {
                /* Store error information */
                pErrorDiagnosis->stErrorInfo = ErrorInfo & PMD_GEI_ERR_OT_MSK;
                /* Store test information */
                pErrorDiagnosis->stErrTst = ErrorInfo & PMD_GEI_TF_OT_MSK;
                /* Was error at least tested once in current diagnosis cycle */
                pErrorDiagnosis->stProcErrorInfo |= pErrorDiagnosis->stErrTst;
                /* No internal diagnosis error */
                ret_val = FALSE;
                break;

            }
            default:
                ret_val = TRUE;
                break;
            }
        }
        else
        {
            /* Fault was not in testable state, set signal to DIAACTR_ELECPSDIAG_FLTSTATE_NOTEST */
            ret_val = TRUE;

            /* Error not in testable state */
            pErrorDiagnosis->stErrTst = FALSE;
        }
    }

    return ret_val;
}

/**
 * \brief Calculate shut-off depending on the current fault status in the
 * DSM.
 *
 * When an open load is in permanent fault state the signal have not to
 * be switched off. With the calibration parameter DiaActr_ElecPsDiag_SigOutDurgOpenLd_C
 * the shut off request for the open load is not evaluated!
 *
 * This can be used for service/testing in garage
 *
 */
uint8 DiaActr_ElecPsDiag_EvlnShtOff (const DiaActr_DiagSigClass_t * pDiagSignal)
{
    /* locals */
    uint8  RetVal_ui8 = 0;
    uint8  LoopCounter_ui8 = 0;
    DSM_SFCType local_stDSMSFCType = 0;

    if (pDiagSignal->SigType != DIAACTR_SIGTYPE_UNDEFINED)
    {
        /* Read for all errors the status */
        for (LoopCounter_ui8 = 0; LoopCounter_ui8 < pDiagSignal->nrDiagErr; LoopCounter_ui8++)
        {

          /* If the current error type is an open load error and the Signal shall
           * be applied during an defect is permanent than doesn't take care of
           * the OL for Shut-Off request.
           */
          if ((pDiagSignal->DiagErr[LoopCounter_ui8].ErrorType != DIAACTR_ERRTYPE_UNDEFINED) &&
              ((pDiagSignal->DiagErr[LoopCounter_ui8].ErrorType != DIAACTR_ERRTYPE_OL) ||
               (DiaActr_ElecPsDiag_SigOutDurgOpenLd_C == FALSE)))
            {
              /* Read fault status from DSM */
              local_stDSMSFCType = DSM_GetCheckStatus( pDiagSignal->DiagErr[LoopCounter_ui8].DFCType );

              /* Check if a preliminary heal or permanent error exists with LDF */
              if ( DSM_GetSFCErD( local_stDSMSFCType ) )
              {
                  RetVal_ui8 = 1;       /* Set shut off request */
              }
            }
        }
    }

    return (RetVal_ui8);
}

/**
 * \brief Returns the current stored error information for the signal
 */
uint32 DiaActr_ElecPsDiag_stErrInfo( const DiaActr_DiagSigClass_t * pDiagSignal )
{
#ifdef DIAACTR_ELECPSDIAGERRINFO_SC

#if (DIAACTR_ELECPSDIAGERRINFO_SC == 0)
    return ( pDiagSignal->SigErrorInfo );
#else
    return ( pDiagSignal->stPrvTstRslt );
#endif /* end #if (DIAACTR_ELECPSDIAGERRINFO_SC == 0) */

#else /* if system constant DIAACTR_ELECPSDIAGERRINFO_SC is not defined */
    return ( pDiagSignal->SigErrorInfo );

#endif /* end #ifdef DIAACTR_ELECPSDIAGERRINFO_SC */
}


/**
 * \brief Has the test pulse finished
 */
static uint8 EvlnTstPlsFnshd( const DiaActr_DiagSigClass_t * pDiagSignal )
{
    /* Local variables */
    uint8 ui_locReturn = FALSE;

    /* For 32 bit defined return value of HWE error info */
    if ((pDiagSignal->SigErrorInfo & PMD_GEI_TST_FIN_MSK) == PMD_GEI_TST_FIN_MSK)
    {
        ui_locReturn = TRUE;
    }

    return( ui_locReturn );
}


/**
 * \brief Updates the measurement points for debugging.
 */
static void UpdtMeasmInfo( const DiaActr_DiagSigClass_t * pDiagSignal )
{
    /* local variables */
    uint8 locDiaActrElecPsDiag_stSigCfg_mp = 0;

    uint8 ui_index = 0;
    uint8 locDiaActrElecPsDiag_stErrCfgScb_mp = 0;
    uint8 locDiaActrElecPsDiag_stErrCfgScg_mp = 0;
    uint8 locDiaActrElecPsDiag_stErrCfgOpenLoad_mp = 0;
    uint8 locDiaActrElecPsDiag_stErrCfgOverT_mp = 0;

    /* BitCode of dynamic signal configuration: DiagDi, TstPlsDi, RepDi
     *          +---+---+---+---+---+---+---+---+
     * Index:   | 7 | 6 | 5 | 4 | 3 | 2 | 1 | 0 |
     *          +---+---+---+---+---+---+---+---+
     *            |   |   |   |   |   |   |   |
     *            |   |   |   |   |   |   |   DiagDi: Diagnosis disabled bit (TRUE: Diagnosis
     *            |   |   |   |   |   |   |           is disabled; FALSE: Diagnosis enabled)
     *            |   |   |   |   |   |   TstPlsDi: Test pulse disable bit  (TRUE: Test pulse
     *            |   |   |   |   |   |             is disabled; FALSE: Test pulse enabled)
     *            |   |   |   |   |   RepDi: Fault report disabled bit (TRUE: Report disabled;
     *            X   X   X   X   X          FALSE: Fault report enabled)
     */
    SrvB_PutBitU8( &locDiaActrElecPsDiag_stSigCfg_mp, DIAACTR_ELECPSDIAG_MP_SIGCFG_DIAG_BP,( pDiagSignal->DiagDi != FALSE ));
    SrvB_PutBitU8( &locDiaActrElecPsDiag_stSigCfg_mp, DIAACTR_ELECPSDIAG_MP_SIGCFG_TSTPLS_BP,( pDiagSignal->TstPlsDi != FALSE ));
    SrvB_PutBitU8( &locDiaActrElecPsDiag_stSigCfg_mp, DIAACTR_ELECPSDIAG_MP_SIGCFG_REP_BP,( pDiagSignal->RepDi != FALSE ));
    DiaActrElecPsDiag_stSigCfg_mp = locDiaActrElecPsDiag_stSigCfg_mp;
    /* Measure diagnosis signal status */
    DiaActrElecPsDiag_stSig_mp = pDiagSignal->stSig;

    /* Measure signal error information from power stage IC */
    DiaActrElecPsDiag_stSigErrInfo_mp = pDiagSignal->SigErrorInfo;

    /* Measure the latest test pulse result  */
    DiaActrElecPsDiag_stPrvTstRslt_mp = pDiagSignal->stPrvTstRslt;

    /* Measure test pulse status */
    DiaActrElecPsDiag_stTestPls_mp = pDiagSignal->stTstPls;

    /* Measure the number of test pulse executed in current driving cycle */
    DiaActrElecPsDiag_nrTestPls_mp = pDiagSignal->nrTstPls;

    /* Measure the number of tasks in which the test pulse execustion is delayd */
    DiaActrElecPsDiag_cntTestPlsTsk_mp = pDiagSignal->cntTstPlsTsk;

    /* Measure the current time between test pulse */
    DiaActrElecPsDiag_tiTstPls_mp = (sint16)pDiagSignal->tiTstPlsTime.tiStrd;

    /* Measure status of the timing of test pulse */
    DiaActrElecPsDiag_stTmngTestPls_mp = pDiagSignal->stTimeTstPls;

    /* Measure number of defined errors for the signal */
    DiaActrElecPsDiag_nrDiagErr_mp = pDiagSignal->nrDiagErr;

    /* Part for error specific measurement points, same for every defined error */
    /* BitCode of dynamic error configuration: TstPlsDi, RepDi
     *      +---+---+---+---+---+---+---+---+
     * Idx. | 7 | 6 | 5 | 4 | 3 | 2 | 1 | 0 |
     *      +---+---+---+---+---+---+---+---+
     *        |   |   |   |   |   |   |   |
     *        |   |   |   |   |   |   |   TstPlsDi: Test pulse disable bit  (TRUE: Test pulse
     *        |   |   |   |   |   |   |             is disabled; FALSE: Test pulse enabled)
     *        |   |   |   |   |   |   RepDi: Fault report disabled bit (TRUE: Report disabled;
     *        |   X   X   X   X   X          FALSE: Fault report enabled)
     *        |
     *        If the bit is set than the error is configured.
     */
    /* Current DSM debounce status */

    /*
     * Evaluate the error configuration and the DSM status
     * SCG, SCB, OL, OT error- and tested once bits
     */
    for ( ui_index = 0; ui_index < pDiagSignal->nrDiagErr; ++ui_index )
    {
        switch ( pDiagSignal->DiagErr[ ui_index ].ErrorType )
        {
            case DIAACTR_ERRTYPE_SCB:
            {
                /* SCB measurement data */
                locDiaActrElecPsDiag_stErrCfgScb_mp = 0x80;
                SrvB_PutBitU8( &locDiaActrElecPsDiag_stErrCfgScb_mp, DIAACTR_ELECPSDIAG_MP_ERRCFG_TSTPLS_BP,( pDiagSignal->DiagErr[ ui_index ].TstPlsDi != FALSE ));
                SrvB_PutBitU8( &locDiaActrElecPsDiag_stErrCfgScb_mp, DIAACTR_ELECPSDIAG_MP_ERRCFG_REP_BP,( pDiagSignal->DiagErr[ ui_index ].RepDi != FALSE ));
                DiaActrElecPsDiag_stDsmDebScb_mp = pDiagSignal->DiagErr[ ui_index ].stDSMDebRep;
                DiaActrElecPsDiag_stAttribSCB_mp = (uint32) pDiagSignal->DiagErr[ ui_index ].stAttrib;
                break;
            }
            case DIAACTR_ERRTYPE_SCG:
            {
                /* SCG measurement data */
                locDiaActrElecPsDiag_stErrCfgScg_mp = 0x80;
                SrvB_PutBitU8( &locDiaActrElecPsDiag_stErrCfgScg_mp, DIAACTR_ELECPSDIAG_MP_ERRCFG_TSTPLS_BP,( pDiagSignal->DiagErr[ ui_index ].TstPlsDi != FALSE ));
                SrvB_PutBitU8( &locDiaActrElecPsDiag_stErrCfgScg_mp, DIAACTR_ELECPSDIAG_MP_ERRCFG_REP_BP,( pDiagSignal->DiagErr[ ui_index ].RepDi != FALSE ));
                DiaActrElecPsDiag_stDsmDebScg_mp = pDiagSignal->DiagErr[ ui_index ].stDSMDebRep;
                DiaActrElecPsDiag_stAttribSCG_mp = (uint32) pDiagSignal->DiagErr[ ui_index ].stAttrib;
                break;
            }
            case DIAACTR_ERRTYPE_OL:
            {
                /* OL measurement data */
                locDiaActrElecPsDiag_stErrCfgOpenLoad_mp = 0x80;
                SrvB_PutBitU8( &locDiaActrElecPsDiag_stErrCfgOpenLoad_mp, DIAACTR_ELECPSDIAG_MP_ERRCFG_TSTPLS_BP,( pDiagSignal->DiagErr[ ui_index ].TstPlsDi != FALSE ));
                SrvB_PutBitU8( &locDiaActrElecPsDiag_stErrCfgOpenLoad_mp, DIAACTR_ELECPSDIAG_MP_ERRCFG_REP_BP,( pDiagSignal->DiagErr[ ui_index ].RepDi != FALSE ));
                DiaActrElecPsDiag_stDsmDebOpenLoad_mp = pDiagSignal->DiagErr[ ui_index ].stDSMDebRep;
                DiaActrElecPsDiag_stAttribOL_mp = (uint32) pDiagSignal->DiagErr[ ui_index ].stAttrib;
                break;
            }
            case DIAACTR_ERRTYPE_OT:
            {
                /* OT measurement data */
                locDiaActrElecPsDiag_stErrCfgOverT_mp = 0x80;
                SrvB_PutBitU8( &locDiaActrElecPsDiag_stErrCfgOverT_mp, DIAACTR_ELECPSDIAG_MP_ERRCFG_TSTPLS_BP,( pDiagSignal->DiagErr[ ui_index ].TstPlsDi != FALSE ));
                SrvB_PutBitU8( &locDiaActrElecPsDiag_stErrCfgOverT_mp, DIAACTR_ELECPSDIAG_MP_ERRCFG_REP_BP,( pDiagSignal->DiagErr[ ui_index ].RepDi != FALSE ));
                DiaActrElecPsDiag_stDsmDebOverT_mp = pDiagSignal->DiagErr[ ui_index ].stDSMDebRep;
                DiaActrElecPsDiag_stAttribOT_mp = (uint32) pDiagSignal->DiagErr[ ui_index ].stAttrib;
                break;
            }
            /* undefined type - ignore it */
            case DIAACTR_ERRTYPE_UNDEFINED:
            default:
            {
                break;
            }
        }
    }

    /* Update the measurement points */
    DiaActrElecPsDiag_stErrCfgScb_mp      = locDiaActrElecPsDiag_stErrCfgScb_mp;
    DiaActrElecPsDiag_stErrCfgScg_mp      = locDiaActrElecPsDiag_stErrCfgScg_mp;
    DiaActrElecPsDiag_stErrCfgOpenLoad_mp = locDiaActrElecPsDiag_stErrCfgOpenLoad_mp;
    DiaActrElecPsDiag_stErrCfgOverT_mp    = locDiaActrElecPsDiag_stErrCfgOverT_mp;

}
