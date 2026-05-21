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


#define     DPS_TEMPLATE_ModId                  /* module identifier */

/* Include Headerfiles                                                  */
/* ===================                                                  */


#include   "common.h"      /* project specific header file              */

#include   "dsm.h"         /* methods of fault path management          */

#include   <dps_tmp.d>     /* DAMOS definitions and declarations:       */
                           /*  - definitions of local RAMs, exported    */
                           /*    RAMs and Application Parameters        */
                           /*  - declarations of imported RAMs and      */
                           /*    Application Parameters                 */

#include   "dps_tmp.h"


/************************************************************************/
/*                 Module Internal Definitions                          */
/************************************************************************/

/* Define-Constants                                                     */
/* ================                                                     */


#define START_SECTION_Task_r100ms
#include "pragma.h"

/* Masks for the different errors */
#define KSUBMASK        (1 << PMD_BP_KSUB)
#define LAMASK          (1 << PMD_BP_LA)
#define KSMMASK         (1 << PMD_BP_KSM)
#define SPIMASK         (1 << PMD_BP_SPI_ERR)
#define TI_REQ_MASK     (1 << PMD_BP_TIMP_REQ)
#define TI_RUN_MASK     (1 << PMD_BP_TIMP_RUN)
#define TI_END_MASK     (1 << PMD_BP_TIMP_END)


/************************************************************************/
/*             Definitions for DPS_StdDiag statemachine                 */
/************************************************************************/
/*{statemachine}*/

#define IDLE             0       /*  state 0 in the statemachine */
#define OBSERVING        1       /*  state 1 in the statemachine */
#define TIMESTATE1       2       /*  state 2 in the statemachine */
#define VERIFY           3       /*  state 3 in the statemachine */
#define TIMESTATE2       4       /*  state 4 in the statemachine */
#define RECOVERY         5       /*  state 5 in the statemachine */

#define RES_MAX_TIME     2     	 /* Max time between Testpulse request and Testpulse end */

#define MASK_UPDATED     0x00FF	 /* Mask used to keep only the error flags bits */


/*------------------------------------------------------------------------
 * Standard Method to verify error conditions of output stage selected
 *
 * Inputs:  sfpStatus - fault type status of output stage diagnosis function
 *          error_w   - bit coded fault type of previous detected error
 *          errStat_w - bit coded fault type after the Verify Test Impulse
 *
 * Output:  verified fault type status
 *------------------------------------------------------------------------*/
SfpType DPS_Verify(SfpType sfpStatus, uint16 error_w, uint16 errStat_w)
{
    errStat_w = errStat_w & (uint16) MASK_UPDATED;

    if ((errStat_w != 0) && ((errStat_w & SPIMASK) == 0))
    {
        /* Check the fault type */
        if (((error_w & KSUBMASK) != 0) && ((errStat_w & KSUBMASK) != 0))
        {
            /* short circuit against supply voltage */
            setErfMax(sfpStatus);
        }
        else
        {
            /* condition modified, because of NO_LD detection */
            if ((((error_w & LAMASK) != 0) && ((errStat_w & LAMASK) != 0))
                    || (((error_w & KSMMASK) != 0) && ((errStat_w & LAMASK) != 0)))
            {
                /* open load */
                setErfSig(sfpStatus);
            }
            else
            {
                if (((error_w & KSMMASK) != 0) && ((errStat_w & KSMMASK) != 0))
                {
                    /* short circuit against ground */
                    setErfMin(sfpStatus);
                }
            }
        }
    }
    else
    {
        /* No fault ==> The error flag and all errors type are cleared */
        clrErfTyp(sfpStatus);
    }

    /* Powerstage has been tested. Now we can set the cycle flag. */
    setSfpZyf(sfpStatus);
    return sfpStatus;
}


/*------------------------------------------------------------------------
 * Standard Method to verify recovery conditions of output stage selected
 *
 * Inputs:  sfpStatus - fault type status of output stage diagnosis function
 *          errStat_w - bit coded fault type after the Recovery Test Impulse
 *
 * Output:  verified fault type status of a recovery cycle
 *------------------------------------------------------------------------*/
SfpType DPS_Recovery(SfpType sfpStatus, uint16 errStat_w)
{
    errStat_w = errStat_w & (uint16) MASK_UPDATED;

    if (errStat_w != 0)
    {
        /* check the current fault type against the previous reported fault type:
         If both are equal, the error is still alive. If the fault type has been modified,
         the error is still alive and the new fault type is set */
        /* Testpulse has been finished */

        /* Check the fault type */
        if ((errStat_w & KSUBMASK) != 0)
        {
            if (!getSfpMax(sfpStatus))
            {
                /* The fault type has been modified */
                /* short circuit against supply voltage */
                setErfMax(sfpStatus);
            }
        }
        else
        {
            if ((errStat_w & LAMASK) != 0 /* sequence modified, because of detection of NO_LD */)
            {
                if (!getSfpSig(sfpStatus))
                {
                    /* The fault type has been modified */
                    /* open load */
                    setErfSig(sfpStatus);
                }
            }
            else
            {
                if ((errStat_w & KSMMASK) != 0)
                {
                    if (!getSfpMin(sfpStatus))
                    {
                        /* The fault type has been modified */
                        /* short circuit against ground */
                        setErfMin(sfpStatus);
                    }
                }
            }
        }
    }
    else
    {
        /* The previous reported error has actually not been observed anymore.
         That means that the error is healed and the previous error report
         is removed from the Fault Path Memory. */
        clrSfpErf(sfpStatus);
        clrSfpTyp(sfpStatus);
    }

    /* Powerstage has been tested. Now we can set the cycle flag. */
    setSfpZyf(sfpStatus);
    return sfpStatus;
}


/*------------------------------------------------------------------------
 * Standard Method for observing error conditions of output stage selected
 *
 * Inputs: p         -  DPS_State pointer of the observed output stage
 *         sfpStatus -  actual fault path status of theobserved output stage
 *         numSignal -  enumerator of the observed output stage
 *
 * Output: bit coded fault type if any detected, zero otherwise
 *------------------------------------------------------------------------*/
SfpType DPS_StdDiag(DPS_State* p, SfpType sfpStatus, uint16 numSignal)
{
    uint8 recoveryTime, verifyTime;
    uint8 tmpState, tmpState_old = 0;
    uint16 error_w;
    uint16 errStat_w;
    uint16 temp_u16;

    if (!GET_B_PmdInit_msg)
    {
        /* Which state is to be computed ?*/
        tmpState = p->tmpState;
    }
    else /* B_PmdInit_msg is set */
    {
        /* B_PmdInit_msg shows that the diagnosis has just been released by the %DECJ. */
        /* It shows a rising edge of B_desee, and is TRUE during 100ms only.       */
        tmpState = IDLE;
    }

    /* Memorize the state that is about to be computed for debugging info */
    if (numSignal == KW_DPSWATCHINDEX)
    {
        tmpState_old = tmpState;
    }

    /********************************************************/
    /* Start Transitioncode of the statemachine DPS_StdDiag */
    /********************************************************/
    switch (tmpState)
    {

        case IDLE: /*  case 0  */
        {
            /* Initialization of the variables */
            p->error = 0;
            p->errStat = 0;
            p->WaitTime = 0;

            /* Start Transitioncode of the statemachine DPS_StdDiag */

            if (!getSfpErf(sfpStatus))
            {
                tmpState = OBSERVING; /*  case 1  */
            }
            else
            {
                tmpState = TIMESTATE2; /*  case 4  */
            }
        }
            break;

        case OBSERVING: /*  case 1  */
        {
            /* Everything is ok or suspicious, things need investigation. */

            error_w = Pm_GetErr(numSignal);

            if ((error_w & (uint16) MASK_UPDATED) == FALSE)
            {
                tmpState = OBSERVING; /*  case 1  */
            }
            else
            {
                tmpState = TIMESTATE1; /*  case 2  */
            }

            p->errStat = 0;
            /* Init timer for the verify check cycle */
            p->WaitTime = 0;

            /* Save the current state of the output stage. In case of error detection
             the current fault type must emerge a second time during the verify check
             cycle before storing in the Fault Path Memory. */
            p->error = error_w;
        }
            break;

        case TIMESTATE1: /*  case 2  */
        {
            /* Suspicious: Start the verify check cycle */

            uint8 TVP_tmp_U8;

            verifyTime = p->WaitTime;
            ++verifyTime;

            TVP_tmp_U8 = KW_TVP - RES_MAX_TIME;
            /* Minus 1 to count 100ms for the transition to TIMESTATE1 */
            /* Minus (RES_MAX_TIME - 1) to count 100ms for the transition from TIMESTATE1 to VERIFY   */
            /* So : TVP_tmp_U8 = KW_TVP - 1 - (RES_MAX_TIME - 1) = KW_TVP - RES_MAX_TIME */

            if (verifyTime < TVP_tmp_U8)
            {
                tmpState = TIMESTATE1; /*  case 2  */
            }
            else /* if (verifyTime >= TVP_tmp_U8) */
            {
                /* The error buffer contains all errors that occured since the last call
                 of Pm_GetErr() so we must clear the buffer before the testpulse execution */
                Pm_ClrErr(numSignal);

                /* Testpulse allowed */
                PARAM_UNUSED(Pm_TstImp(numSignal));

                /* Initialization of pointer error status */
                p->errStat = 0;

                /* verifyTime must be reset in order to wait for the TI end */
                verifyTime = 0;
                tmpState = VERIFY; /*  case 3  */

            }

            /* Save timer current value */
            p->WaitTime = verifyTime;
        }
            break;

        case VERIFY: /*  case 3  */
        {
            /* Now it should be clear what kind of fault type is to report. The current
             state will be compared with the previous detected saved in error_w  */
            verifyTime = p->WaitTime;

            /* Read from the powerstage structure */
            error_w = p->error;
            temp_u16 = p->errStat;

            /* Read from the powerstage register  */
            errStat_w = Pm_GetErr(numSignal);

            /* dps_errStat shows the result of the last lecture from the register */
            if (numSignal == KW_DPSWATCHINDEX)
            {
                dps_errStat = errStat_w;
            }

            errStat_w = (errStat_w | temp_u16);
            /* Now errStat_w is the sum of the lectures from the register since TI was requested */
            if (numSignal == KW_DPSWATCHINDEX)
            {
                dps_errStat_sum_ver = errStat_w;
            }

            /* Is the Test pulse finished ? */
            if (errStat_w & TI_END_MASK)
            {
                sfpStatus = DPS_Verify(sfpStatus, error_w, errStat_w);

                if (!getSfpErf(sfpStatus))
                {
                    /* Error has not been confirmed or SPI error occured */
                    tmpState = OBSERVING; /*  case 1  */
                    /* Initialization of the variables */
                    p->error = 0;
                    p->errStat = 0;
                }
                else
                {
                    tmpState = TIMESTATE2; /*  case 4  */
                }

                /* In both cases WaitTime must be reinitialized */
                verifyTime = 0;
            }
            else /* Test pulse is not finished */
            {
                /* No need to ask another TestImpulse until RES_MAX_TIME is reached, we remain in VERIFY
                 state. If WaitTime reaches RES_MAX_TIME, then TI End Flag Bit has not been set : some
                 problem may have occured, another TI must be requested,  we go back to TIMESTATE1 */

                ++verifyTime;

                if (verifyTime < RES_MAX_TIME)
                {
                    tmpState = VERIFY; /*  case 3  */
                }
                else
                {
                    tmpState = TIMESTATE1; /*  case 4  */
                    /* In this case must WaitTime be reinitialized */
                    verifyTime = KW_TVP;
                }
            }

            p->WaitTime = verifyTime;
        }
            break;

        case TIMESTATE2: /*  case 4  */
        {
            if (!(getSfpZyf(sfpStatus)))
            {
                /* E_xxx = TRUE and Z_xxx = FALSE ==> The fault is already memorized.
                 Previous State is IDLE State (or RECOVERY in case.
                 In that case, there is no need to wait THP before testpulse execution */

                /* Let us check the output stage with an additional testpulse to see what
                 has happened with the previous reported error. */

                /* The error buffer contains all errors that occured since the last call of
                 Pm_GetErr(). We must clear the error buffer before the testpulse execution */
                Pm_ClrErr(numSignal);

                /* Testpulse allowed */
                PARAM_UNUSED(Pm_TstImp(numSignal));

                /* Initialization of pointer error status */
                p->errStat = 0;

                /* recoveryTime must be reset in order to wait for the TI end */
                recoveryTime = 0;
                tmpState = RECOVERY; /*  case 5  */
            }
            else /*  The Cyclus Flag was set in DPS_Verify() */
            {

                uint8 THP_tmp_U8;

                THP_tmp_U8 = KW_THP - 1;
                /* Minus 1 to count 100ms for the transition from TIMESTATE2 to RECOVERY */

                recoveryTime = p->WaitTime;
                ++recoveryTime;

                if (recoveryTime < THP_tmp_U8)
                {
                    tmpState = TIMESTATE2; /*  case 4  */
                }
                else /* if (recoveryTime >= TVP_tmp_U8) */
                {
                    /* Let us check the output stage with an additional testpulse to see what
                     has happened with the previous reported error. */

                    /* The error buffer contains all errors that occured since the last call of
                     Pm_GetErr(). We must clear the error buffer before the testpulse execution */
                    Pm_ClrErr(numSignal);

                    /* Testpulse allowed */
                    PARAM_UNUSED(Pm_TstImp(numSignal));

                    /* Initialization of pointer error status */
                    p->errStat = 0;

                    tmpState = RECOVERY; /*  case 5  */
                    /* recoveryTime must be reset in order to wait for the TI end */
                    recoveryTime = 0;
                }
            }

            /* Save timer current value */
            p->WaitTime = recoveryTime;
        }
            break;

        case RECOVERY: /*  case 5  */
        {
            recoveryTime = p->WaitTime;

            /* Read from the powerstage structure */
            temp_u16 = p->errStat;

            /* Read from the powerstage register  */
            errStat_w = Pm_GetErr(numSignal);

            /* dps_errStat shows the result of the last lecture from the register */
            if (numSignal == KW_DPSWATCHINDEX)
            {
                dps_errStat = errStat_w;
            }

            errStat_w = (errStat_w | temp_u16);
            /* Now errStat_w is the sum of the lectures from the register since TI was requested */
            if (numSignal == KW_DPSWATCHINDEX)
            {
                dps_errStat_sum_rec = errStat_w;
            }

            /* Is the Test pulse finished ? */
            if (errStat_w & TI_END_MASK)
            {
                /* Has a SPI error occured ? */
                if ((errStat_w & SPIMASK) == 0)
                {
                    /* Testpulse is finished. No SPI error has occured.
                     The output stage reported the actual error state. */
                    sfpStatus = DPS_Recovery(sfpStatus, errStat_w);

                    if (!getSfpErf(sfpStatus))
                    {
                        tmpState = OBSERVING; /*  case 1  */
                        /* Initialization of the variables */
                        p->error = 0;
                        p->errStat = 0;
                    }
                    else
                    {
                        tmpState = TIMESTATE2; /*  case 4  */
                    }
                }
                else
                {
                    /* TestImpulse is finished but a SPI error has occured. Recovery check
                     cycle must be started again, so we must go back to TIMESTATE2 state
                     in order to send another TestImpulse */
                    tmpState = TIMESTATE2; /*  case 4  */
                }

                /* Init timer for the Recovery check cycle */
                recoveryTime = 0;

            }
            else /* Test pulse is not finished */
            {
                /* No need to ask another TestImpulse until RES_MAX_TIME is reached, we remain in RECOVERY
                 state. If WaitTime reaches RES_MAX_TIME, then TI End Flag Bit has not been set : some
                 problem may have occured, another TI must be requested,  we go back to TIMESTATE2 */

                ++recoveryTime;

                if (recoveryTime < RES_MAX_TIME)
                {
                    tmpState = RECOVERY; /*  case 5  */
                }
                else
                {
                    recoveryTime = KW_THP;
                    tmpState = TIMESTATE2; /*  case 4  */
                }
            }

            p->WaitTime = recoveryTime;
        }
            break;

        default:
        {
            /* Initialization of the variables */
            p->error = 0;
            p->errStat = 0;
            p->WaitTime = 0;
            tmpState = IDLE; /*  case 0  */
        }
            break;
    } /* End transitioncode of the statemachine DPS_StdDiag */

    p->tmpState = tmpState; /* Save the next statemachine state */

    if (numSignal == KW_DPSWATCHINDEX)
    {
        dps_state = tmpState_old; /* Indicates which state machine case was lastly computed */
        dps_index = KW_DPSWATCHINDEX; /* Indicates which powerstage is being observed */

        if (tmpState_old == TIMESTATE1)
        {
            dps_verifyTime = p->WaitTime;
            dps_recoveryTime = 0;
            dps_errStat = p->errStat;
        }
        else if (tmpState_old == VERIFY)
        {
            dps_verifyTime = p->WaitTime;
            dps_recoveryTime = 0;
        }
        else if (tmpState_old == TIMESTATE2)
        {
            dps_verifyTime = 0;
            dps_recoveryTime = p->WaitTime;
            dps_errStat = p->errStat;
        }
        else if (tmpState_old == RECOVERY)
        {
            dps_verifyTime = 0;
            dps_recoveryTime = p->WaitTime;
        }
        else /* Observing case or default case */
        {
            dps_error = p->error;
            dps_errStat = p->errStat;
            dps_verifyTime = 0;
            dps_recoveryTime = 0;
            dps_errStat_sum_ver = 0;
            dps_errStat_sum_rec = 0;
        }
    }

    return sfpStatus;
}
#define STOP_SECTION_Task_r100ms
#include "pragma.h"

