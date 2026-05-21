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


/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "common.h"                       /* Common header for the project */

#include "devlib_psdiag_inf.h"            /* Own interface/imports header file */
#include "devlib_psdiag_priv.h"           /* private header file */

/**
 ***************************************************************************************************
 * Device library for error handling of power stages.
 *
 * \param  -  DFC_SCB       - DFC for short circuit to battery error
 *         -  DFC_SCG       - DFC for short circuit to ground error
 *         -  DFC_OL        - DFC for open load error
 *         -  DFC_OT        - DFC for Over temperature error
 *         -  *ParStruct    - Pointer to structure containing the diagnosis parameters
 *
 * \return - None (void)
 ***************************************************************************************************
 */

void DevLib_PsDiag
(  DSM_DFCType           DFC_SCB      /* DFC for short circuit to battery error */
  ,DSM_DFCType           DFC_SCG      /* DFC for short circuit to ground error*/
  ,DSM_DFCType           DFC_OL       /* DFC for open load error*/
  ,DSM_DFCType           DFC_OT       /* DFC for Over temperature error*/
  ,DevLib_PsDiag_t      *PsDiagStruct /* Pointer to structure containing the diagnosis parameters */
)
{
    uint32 stErr;        /* Local variable for the error info from HWE */
    uint32 stPsShOff;    /* for whether powerstage shutoff is to be requested or
                            not in this raster*/
    uint32 stTmrStrt;    /* for whether the timer has started or not */
    uint32 stCurrTstRslt;/* for current test result */
    uint   stSCBErrDeb;  /* for Debounce status of the SCB error */
    uint   stSCGErrDeb;  /* for Debounce status of the SCG error */
    uint   stOTErrDeb;   /* for Debounce status of the OT error */
    uint   stOLErrDeb;   /* for Debounce status of the OL error */
    sint16 tiDiffTmr;    /* for time elapsed */
    uint8  stTstImp;     /* for whether the test impulse is to be requested or not in this raster */
    uint8  stTstImpActv; /* indication for test impulse active state */

    stCurrTstRslt = (uint32)(*(PsDiagStruct->stPrevTstRslt)); /* Initialise the current test result
                                                                 with previous value */

    stTstImp = DEVLIB_PSDIAG_NO_TSTIMP; /* Initialise to no Test impulse request */

    /* Get the debounce status of all the errors */
    stSCBErrDeb = DSM_GetDebStatus(DFC_SCB);
    stOTErrDeb = DSM_GetDebStatus(DFC_OT);
    stOLErrDeb = DSM_GetDebStatus(DFC_OL);
    stSCGErrDeb = DSM_GetDebStatus(DFC_SCG);

    /* Is diagnosis enabled */
    if (PsDiagStruct->stPsDiaDisbl == FALSE)
    {

        stErr = PsDiagStruct->stError;  /* Powerstage error informtion from HWE*/

        /* Is Switch for test-impulse is disabled */
        if (PsDiagStruct->swtTstPls == FALSE)
        {
            SrvB_ClrBit((stCurrTstRslt),DEVLIB_PSDIAG_TSTIMP_BP);
        }

        /* Check if the test impulse is active and update the status into stTstImpActv */
        if ((((SrvB_GetBit(stCurrTstRslt, DEVLIB_PSDIAG_TSTIMP_BP)) != FALSE) ||
                (((SrvB_GetBit(stCurrTstRslt, DEVLIB_PSDIAG_TSTIMP_PROG_BP)) != FALSE))) &&
                ((stErr & DEVLIB_PSDIAG_TSTIMP_FINISHED_MSK) == FALSE))
        {
            /* test impulse is active */
            stTstImpActv = TRUE;
        }
        else
        {
            /* test impulse is not active */
            stTstImpActv = FALSE;
            /* clear test impulse progress bit */
            SrvB_ClrBit((stCurrTstRslt),DEVLIB_PSDIAG_TSTIMP_PROG_BP);
        }

        /* test impulse not active and SCB error is tested */
        /* MISRA RULE 36 VIOLATION: the warning is taken care */
        if ( (stTstImpActv == FALSE) && (stErr & DEVLIB_PSDIAG_SCB_TSTFLG_ERR_MSK) )
        {
            /* SCB error is tested atleast once since diagnosis is enabled */
            SrvB_SetBit(stCurrTstRslt,DEVLIB_PSDIAG_SCB_TSTDONCE_BP);

            /* update the SCB error status into stCurrTstRslt */
            if ((stErr & DEVLIB_PSDIAG_SCB_HWE_MSK) == FALSE)
            {
                SrvB_ClrBit(stCurrTstRslt,DEVLIB_PSDIAG_SCB_BP);
            }
            else
            {
                SrvB_SetBit(stCurrTstRslt,DEVLIB_PSDIAG_SCB_BP);
            }
            /* Report the SCB error to DSM */
            /* MISRA RULE 43 VIOLATION: The DSM_DebRepCheck() expects the last parameter to be of
            type uint32. But DT is defined of type sint32 in ESC. There will be no data loss as
            time cannot be -ve and uint32 can accomodate bigger value than sint32 */
            stSCBErrDeb = DSM_DebRepCheck(DFC_SCB,
                                          (((stCurrTstRslt & DEVLIB_PSDIAG_SCB_HWE_MSK) == FALSE) ?
                                                              DSM_FAULT_PERCENT_00
                                                             :DSM_FAULT_PERCENT_100),
                                          PsDiagStruct->stAttrbt_DFC_SCB,
                                          (uint32) DT
                                          );
        }
        else
        {
            /* Is Switch for test-impulse Enabled */
            if (PsDiagStruct->swtTstPls != FALSE)
            {
                /* SCB error is present AND the error is tested atleast once in current driving cycle */
                if ( ((stSCBErrDeb & (DSM_ST_DEB_PRELIM_DEF_MSK|DSM_ST_DEB_DEFECT_MSK|DSM_ST_DEB_PRELIM_HEAL_MSK))!=
                    FALSE) && (SrvB_GetBit((stCurrTstRslt),DEVLIB_PSDIAG_SCB_TSTDONCE_BP) != FALSE)
                   )
                {
                    /* Report the SCB error to DSM */
                    /* MISRA RULE 43 VIOLATION: The DSM_DebRepCheck() expects the last parameter to be of
                    type uint32. But DT is defined of type sint32 in ESC. There will be no data loss as
                    time cannot be -ve and uint32 can accomodate bigger value than sint32 */
                    stSCBErrDeb = DSM_DebRepCheck(DFC_SCB,
                                                  (((stCurrTstRslt & DEVLIB_PSDIAG_SCB_HWE_MSK) == FALSE) ?
                                                                      DSM_FAULT_PERCENT_00
                                                                     :DSM_FAULT_PERCENT_100),
                                                  PsDiagStruct->stAttrbt_DFC_SCB,
                                                  (uint32) DT
                                                  );
                }
            }

        }


        /* test impulse not active and OT error is tested */
        /* MISRA RULE 36 VIOLATION: the warning is taken care */
        if ( (stTstImpActv == FALSE) && (stErr & DEVLIB_PSDIAG_OT_TSTFLG_ERR_MSK) )
        {
            /* OT error is tested atleast once since diagnosis is enabled */
            SrvB_SetBit(stCurrTstRslt,DEVLIB_PSDIAG_OT_TSTDONCE_BP);

            /* update the OT error status into stCurrTstRslt */
            if ((stErr & DEVLIB_PSDIAG_OT_HWE_MSK) == FALSE)
            {
                SrvB_ClrBit(stCurrTstRslt,DEVLIB_PSDIAG_OT_BP);
            }
            else
            {
                SrvB_SetBit(stCurrTstRslt,DEVLIB_PSDIAG_OT_BP);
            }
            /* Report the OT error to DSM */
            /* MISRA RULE 43 VIOLATION: The DSM_DebRepCheck() expects the last parameter to be of
            type uint32. But DT is defined of type sint32 in ESC. There will be no data loss as
            time cannot be -ve and uint32 can accomodate bigger value than sint32 */
            stOTErrDeb = DSM_DebRepCheck(DFC_OT,
                                          (((stCurrTstRslt & DEVLIB_PSDIAG_OT_HWE_MSK) == FALSE) ?
                                                              DSM_FAULT_PERCENT_00
                                                             :DSM_FAULT_PERCENT_100),
                                          PsDiagStruct->stAttrbt_DFC_OT,
                                          (uint32) DT
                                          );
        }
        else
        {
            /* Is Switch for test-impulse Enabled */
            if (PsDiagStruct->swtTstPls != FALSE)
            {
                /* OT error is present AND the error is tested atleast once in current driving cycle */
                if ( ((stOTErrDeb & (DSM_ST_DEB_PRELIM_DEF_MSK|DSM_ST_DEB_DEFECT_MSK|DSM_ST_DEB_PRELIM_HEAL_MSK))!=
                    FALSE) && (SrvB_GetBit((stCurrTstRslt),DEVLIB_PSDIAG_OT_TSTDONCE_BP) != FALSE)
                   )
                {
                    /* Report the OT error to DSM */
                    /* MISRA RULE 43 VIOLATION: The DSM_DebRepCheck() expects the last parameter to be of
                    type uint32. But DT is defined of type sint32 in ESC. There will be no data loss as
                    time cannot be -ve and uint32 can accomodate bigger value than sint32 */
                    stOTErrDeb = DSM_DebRepCheck(DFC_OT,
                                                  (((stCurrTstRslt & DEVLIB_PSDIAG_OT_HWE_MSK) == FALSE) ?
                                                                      DSM_FAULT_PERCENT_00
                                                                     :DSM_FAULT_PERCENT_100),
                                                  PsDiagStruct->stAttrbt_DFC_OT,
                                                  (uint32) DT
                                                  );
                }
            }

        }

        /* test impulse not active and OL error is tested */
        /* MISRA RULE 36 VIOLATION: the warning is taken care */
        if ( (stTstImpActv == FALSE) && (stErr & DEVLIB_PSDIAG_OL_TSTFLG_ERR_MSK) )
        {
            /* OL error is tested atleast once since diagnosis is enabled */
            SrvB_SetBit(stCurrTstRslt,DEVLIB_PSDIAG_OL_TSTDONCE_BP);

            /* update the OL error status into stCurrTstRslt */
            if ((stErr & DEVLIB_PSDIAG_OL_HWE_MSK) == FALSE)
            {
                SrvB_ClrBit(stCurrTstRslt,DEVLIB_PSDIAG_OL_BP);
            }
            else
            {
                SrvB_SetBit(stCurrTstRslt,DEVLIB_PSDIAG_OL_BP);
            }
            /* Report the OL error to DSM */
            /* MISRA RULE 43 VIOLATION: The DSM_DebRepCheck() expects the last parameter to be of
            type uint32. But DT is defined of type sint32 in ESC. There will be no data loss as
            time cannot be -ve and uint32 can accomodate bigger value than sint32 */
            stOLErrDeb = DSM_DebRepCheck(DFC_OL,
                                          (((stCurrTstRslt & DEVLIB_PSDIAG_OL_HWE_MSK) == FALSE) ?
                                                              DSM_FAULT_PERCENT_00
                                                             :DSM_FAULT_PERCENT_100),
                                          PsDiagStruct->stAttrbt_DFC_OL,
                                          (uint32) DT
                                          );
        }
        else
        {
            /* Is Switch for test-impulse Enabled */
            if (PsDiagStruct->swtTstPls != FALSE)
            {
                /* OL error is present AND the error is tested atleast once in current driving cycle */
                if ( ((stOLErrDeb & (DSM_ST_DEB_PRELIM_DEF_MSK|DSM_ST_DEB_DEFECT_MSK|DSM_ST_DEB_PRELIM_HEAL_MSK))!=
                    FALSE) && (SrvB_GetBit((stCurrTstRslt),DEVLIB_PSDIAG_OL_TSTDONCE_BP) != FALSE)
                   )
                {
                    /* Report the OL error to DSM */
                    /* MISRA RULE 43 VIOLATION: The DSM_DebRepCheck() expects the last parameter to be of
                    type uint32. But DT is defined of type sint32 in ESC. There will be no data loss as
                    time cannot be -ve and uint32 can accomodate bigger value than sint32 */
                    stOLErrDeb = DSM_DebRepCheck(DFC_OL,
                                                  (((stCurrTstRslt & DEVLIB_PSDIAG_OL_HWE_MSK) == FALSE) ?
                                                                      DSM_FAULT_PERCENT_00
                                                                     :DSM_FAULT_PERCENT_100),
                                                  PsDiagStruct->stAttrbt_DFC_OL,
                                                  (uint32) DT
                                                  );
                }
            }

        }

        /* test impulse not active and SCG error is tested */
        /* MISRA RULE 36 VIOLATION: the warning is taken care */
        if ( (stTstImpActv == FALSE) && (stErr & DEVLIB_PSDIAG_SCG_TSTFLG_ERR_MSK) )
        {
            /* SCG error is tested atleast once since diagnosis is enabled */
            SrvB_SetBit(stCurrTstRslt,DEVLIB_PSDIAG_SCG_TSTDONCE_BP);

            /* update the SCG error status into stCurrTstRslt */
            if ((stErr & DEVLIB_PSDIAG_SCG_HWE_MSK) == FALSE)
            {
                SrvB_ClrBit(stCurrTstRslt,DEVLIB_PSDIAG_SCG_BP);
            }
            else
            {
                SrvB_SetBit(stCurrTstRslt,DEVLIB_PSDIAG_SCG_BP);
            }
            /* Report the SCG error to DSM only if the DGK is not active */
            if (PsDiagStruct->stDGKActv == DEVLIB_DGK_NOTACTV)
            {
                /* MISRA RULE 43 VIOLATION: The DSM_DebRepCheck() expects the last parameter to be of
                type uint32. But DT is defined of type sint32 in ESC. There will be no data loss as
                time cannot be -ve and uint32 can accomodate bigger value than sint32 */
                stSCGErrDeb = DSM_DebRepCheck(DFC_SCG,
                                              (((stCurrTstRslt & DEVLIB_PSDIAG_SCG_HWE_MSK) == FALSE) ?
                                                                  DSM_FAULT_PERCENT_00
                                                                 :DSM_FAULT_PERCENT_100),
                                              PsDiagStruct->stAttrbt_DFC_SCG,
                                              (uint32) DT
                                              );

            }
        }
        else
        {
            /* Is Switch for test-impulse Enabled */
            if (PsDiagStruct->swtTstPls != FALSE)
            {
                /* SCG error is present AND the error is tested atleast once in current driving cycle */
                if ( ((stSCGErrDeb & (DSM_ST_DEB_PRELIM_DEF_MSK|DSM_ST_DEB_DEFECT_MSK|DSM_ST_DEB_PRELIM_HEAL_MSK)) !=
                    FALSE) && (SrvB_GetBit((stCurrTstRslt),DEVLIB_PSDIAG_SCG_TSTDONCE_BP) != FALSE)
                   )
                {
                    /* Report the SCG error to DSM only if the DGK is not active */
                    if (PsDiagStruct->stDGKActv == DEVLIB_DGK_NOTACTV)
                    {
                        /* Report the SCG error to DSM */
                        /* MISRA RULE 43 VIOLATION: The DSM_DebRepCheck() expects the last parameter to be of
                        type uint32. But DT is defined of type sint32 in ESC. There will be no data loss as
                        time cannot be -ve and uint32 can accomodate bigger value than sint32 */
                        stSCGErrDeb = DSM_DebRepCheck(DFC_SCG,
                                                      (((stCurrTstRslt & DEVLIB_PSDIAG_SCG_HWE_MSK) == FALSE) ?
                                                                          DSM_FAULT_PERCENT_00
                                                                         :DSM_FAULT_PERCENT_100),
                                                      PsDiagStruct->stAttrbt_DFC_SCG,
                                                      (uint32) DT
                                                      );
                    }
                }
            }
        }

        /*********************** End of reporting of the Errors to DSM ************************/

        /********************** Evaluation of the frequency of the Test impulse ***************/
        /* Test impulse switch is disabled OR If there is no error */
        if ((PsDiagStruct->swtTstPls == FALSE) || (((stOLErrDeb |stSCBErrDeb|stSCGErrDeb|stOTErrDeb ) &
          (DSM_ST_DEB_PRELIM_DEF_MSK|DSM_ST_DEB_DEFECT_MSK|DSM_ST_DEB_PRELIM_HEAL_MSK))== FALSE))
        {
            stTstImp = DEVLIB_PSDIAG_NO_TSTIMP; /* No Test impulse request */
        }
        /* If there is preliminary error/heal of any error - Priority 1*/
        else if (((stOLErrDeb |stSCBErrDeb|stSCGErrDeb|stOTErrDeb ) &
                    (DSM_ST_DEB_PRELIM_DEF_MSK|DSM_ST_DEB_PRELIM_HEAL_MSK))!= FALSE)
        {
            stTstImp = DEVLIB_PSDIAG_TSTIMP_EVERYRASTER; /* Test impulse req in every raster */
        }
        /* If permanent OT error - Priority 2*/
        else if ((stOTErrDeb & DSM_ST_DEB_DEFECT_MSK ) != FALSE)
        {
            stTstImp = DEVLIB_PSDIAG_TSTIMP_OTERR; /* Test impulse once in tiBtwTstOT_C Secs */
        }
        /* Else, there is permanent SCB/SCG/OL error */
        else
        {
            stTstImp = DEVLIB_PSDIAG_TSTIMP_SCBSCGOLERR; /*Test imp once in tiBtwTstSCB_C ms */
        }
        /*****************End of evaluation of the frequency of the Test impulse **************/


        /* If there is any error (irrespective of debounce status) */
        if (stTstImp != DEVLIB_PSDIAG_NO_TSTIMP)
        {
            /* Set the bit to indicate that Test impulse needs to be sent. Further error
            reporting happens only when the test impulse is requested and completed */
            SrvB_SetBit((stCurrTstRslt),DEVLIB_PSDIAG_TSTIMP_BP);
        }
        else
        {
            SrvB_ClrBit((stCurrTstRslt),DEVLIB_PSDIAG_TSTIMP_BP);
        }


        /********************     Timing of the test impulse    *******************************/

        switch (stTstImp)
        {
            /* Permanent error or prelim heal of OT error is detected */
            case DEVLIB_PSDIAG_TSTIMP_OTERR:
            /* Permanent error or prelim heal of SCB/SCG/OL error is detected */
            case DEVLIB_PSDIAG_TSTIMP_SCBSCGOLERR:
            {
                /* If test impulse is permitted */
                if ((PsDiagStruct->numTstMax_C == (uint16)DEVLIB_PSDIAG_NUMTSTIMPMAX)
                    ||((*(PsDiagStruct->ctTstDne)) < PsDiagStruct->numTstMax_C)
					#if (DEVLIB_PSOFFOPNLD_SY == 0)
                    || (((stSCBErrDeb|stSCGErrDeb|stOTErrDeb) & DSM_ST_DEB_DEFECT_MSK ) == FALSE)
					#endif
					)
                {
                    stTmrStrt = (SrvB_TestSWTmrS16(PsDiagStruct->tmrTBtwTst)== FALSE);

                    /* Is the timer started */
                    if (stTmrStrt != FALSE)
                    {
                        tiDiffTmr = SrvB_DiffSWTmrS16(PsDiagStruct->tmrTBtwTst);
                    }
                    else
                    {
                        tiDiffTmr = 0;
                    }

                    if(  (stTmrStrt == FALSE)     /* Error made permanent for the first time */
                       ||(((stTstImp == DEVLIB_PSDIAG_TSTIMP_OTERR)/* Time interval for OT err*/
                          &&(tiDiffTmr >=((PsDiagStruct->tiBtwTstOT_C)))) /* has elapsed  */
                       ||((stTstImp == DEVLIB_PSDIAG_TSTIMP_SCBSCGOLERR)/* Time interval */
                          &&(tiDiffTmr >=((PsDiagStruct->tiBtwTstSCB_C))))) /* for SCB,SCG */
                                                                   /*and OL error has elapsed */
                      )
                    {
                        /* Check if the previous test impulse is completed */
                        if(SrvB_GetBit((stCurrTstRslt),DEVLIB_PSDIAG_TSTIMP_PROG_BP) == FALSE)
                        {
                            /* set the test impulse request bit */
                            SrvB_SetBit(stTstImp,DEVLIB_PSDIAG_TSTIMPREQ_BP);
                            SrvB_SetBit((stCurrTstRslt),DEVLIB_PSDIAG_TSTIMP_PROG_BP);

							/* The counter will be updated if unlimited number of test impulses are not */
							/*  allowed. For OL error if the system constant DEVLIB_PSOFFOPNLD_SY is FALSE, */
							/*  the counter will not be updated(unlimited test pulses are allowed). */
                            if((PsDiagStruct->numTstMax_C != (uint16)DEVLIB_PSDIAG_NUMTSTIMPMAX)
							#if (DEVLIB_PSOFFOPNLD_SY == 0)
                                && (((stSCBErrDeb|stSCGErrDeb|stOTErrDeb) & DSM_ST_DEB_DEFECT_MSK) != FALSE)
						    #endif
							  )
                            {
                                (*(PsDiagStruct->ctTstDne))++;
                            }
                        }
                        /* Restart the timer */
                        SrvB_StartSWTmrS16(PsDiagStruct->tmrTBtwTst);
                    }
                }
            }
            break;

            case DEVLIB_PSDIAG_TSTIMP_EVERYRASTER:
            {
                /* Check if the previous test impulse is completed */
                if(SrvB_GetBit((stCurrTstRslt),DEVLIB_PSDIAG_TSTIMP_PROG_BP) == FALSE)
                {
                    /* set the test impulse request bit */
                    SrvB_SetBit(stTstImp,DEVLIB_PSDIAG_TSTIMPREQ_BP);
                    SrvB_SetBit((stCurrTstRslt),DEVLIB_PSDIAG_TSTIMP_PROG_BP);
                }
                SrvB_StopSWTmrS16(PsDiagStruct->tmrTBtwTst);
            }
            break;

            case DEVLIB_PSDIAG_NO_TSTIMP:
            default:
            {
                SrvB_StopSWTmrS16(PsDiagStruct->tmrTBtwTst);
            }
            break;
        }/******************* End of Timing of the test impulse    ****************************/

    }

    /***********************            End of diagnosis enabled     *****************************/

    /****************** Diagnosis is disabled *****************************************************/
    else
    {
        /* Reset the debounce in the DFCs */
        DSM_ResetDebounce(DFC_SCB);
        DSM_ResetDebounce(DFC_SCG);
        DSM_ResetDebounce(DFC_OL);
        DSM_ResetDebounce(DFC_OT);

        /* clear those bits which indicates that errors are tested atleast once in current driving cycle */
        SrvB_ClrBit(stCurrTstRslt,DEVLIB_PSDIAG_SCB_TSTDONCE_BP);
        SrvB_ClrBit(stCurrTstRslt,DEVLIB_PSDIAG_OT_TSTDONCE_BP);
        SrvB_ClrBit(stCurrTstRslt,DEVLIB_PSDIAG_OL_TSTDONCE_BP);
        SrvB_ClrBit(stCurrTstRslt,DEVLIB_PSDIAG_SCG_TSTDONCE_BP);

        /* Stop the SW timer */
        SrvB_StopSWTmrS16(PsDiagStruct->tmrTBtwTst);

        /* clear the test impulse progress bit if the test impulse is not active */
        if (!( (SrvB_GetBit(stCurrTstRslt, DEVLIB_PSDIAG_TSTIMP_BP) != FALSE) &&
             ((PsDiagStruct->stError & DEVLIB_PSDIAG_TSTIMP_FINISHED_MSK) == FALSE)
             ) )
        {
            SrvB_ClrBit((stCurrTstRslt),DEVLIB_PSDIAG_TSTIMP_PROG_BP);
        }

    }

    /*********************** Powerstage shut off status evaluation  ****************************/

    /* Request powerstage shutoff incase of permanent error/preliminary heal in error DFCs */
    #if (DEVLIB_PSOFFOPNLD_SY != FALSE)
    stPsShOff = ((stSCBErrDeb | stSCGErrDeb | stOTErrDeb|stOLErrDeb) &
                (DSM_ST_DEB_DEFECT_MSK | DSM_ST_DEB_PRELIM_HEAL_MSK));
    #else
    stPsShOff = ((stSCBErrDeb | stSCGErrDeb | stOTErrDeb) &
                (DSM_ST_DEB_DEFECT_MSK | DSM_ST_DEB_PRELIM_HEAL_MSK));
    #endif


    SrvB_PutBit((stCurrTstRslt),DEVLIB_PSDIAG_SHTOFF_BP,
                 (stPsShOff!=FALSE));

    /*********************** End of powerstage shut off status evaluation **********************/

    /* Update whether Test impulse is to be requested in this raster or not and also the
    test impulse type */
    PsDiagStruct->stTstImp = stTstImp;

    /* Store the current test result to the static variable */
    *(PsDiagStruct->stPrevTstRslt) = (uint16) stCurrTstRslt;
}
