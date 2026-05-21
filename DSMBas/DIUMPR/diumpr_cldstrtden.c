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
  *    Administrative Information (automatically filled in by [N]estor)   *
  *************************************************************************
  *
  * $Filename__:$
  *
  * $Author____:$
  *
  * $Function__:$
  *
  *************************************************************************
  * $Repository:$
  * $User______:$
  * $Date______:$
  * $Class_____:$
  * $Name______:$
  * $Variant___:$
  * $Revision__:$
  * $Type______:$
  * $State_____:$
  *************************************************************************
  *
  * $FDEF______:$
  *
  *************************************************************************
  * Points to be taken into consideration when/if the C-module is modified:
  *
  * $LinkTo____:$
  *
  *************************************************************************
  * List Of Changes
  *
  * $History$
  *
  *************************************************************************
 </RBHead>*/

/*
 *************************************************************************************************
 * Includes
 *************************************************************************************************
 */

#include "common.h" /* Project definitions*/
#include "diumpr_inf.h" /* DIUMPR declarations*/


/* check for system constants */
#ifndef IUMPR_SY
  #error >>>> 'IUMPR_SY' undefined!
#endif

#ifndef DIUMPR_COLDSTARTDEN_SC
  #error >>>> 'DIUMPR_COLDSTARTDEN_SC' undefined!
#endif


/*
 *************************************************************************************************
 * Variables
 *************************************************************************************************
 */


#if ((IUMPR_SY > 0) && (DIUMPR_COLDSTARTDEN_SC > 0))
/* Check if IUMPR data is not received from CAN */
#if(DIUMPR_DATAFROMCAN_SC == 0)
__PRAGMA_USE__dsm__1_5ms__RAM__x8__START
/* Condition: release of denominator increment */
bool DIUMPR_stCldStrtDen;
/* Status of ColdStart Denominator monitor  */
uint8 DIUMPR_stCldStrtMon;
__PRAGMA_USE__dsm__1_5ms__RAM__x8__END

__PRAGMA_USE__dsm__1_5ms__RAM__x16__START
/* Passed delay time since engine start detected */
uint16 DIUMPR_tiCldStrtDenEngStrtDelay;
__PRAGMA_USE__dsm__1_5ms__RAM__x16__END

/* If IUMPR data is received from CAN */
#else

__PRAGMA_USE__dsm__1_5ms__RAM__x8__START
/* Status of ColdStart Denominator monitor  */
uint8 DIUMPR_stCldStrtMonCmpl;
bool DIUMPR_stCldStrtDenCmplInh;
bool DIUMPR_stCldStrtDenCmplOld;      /* To detect rising edge on Cold Start denominator state */
bool DIUMPR_stCldStrtDenCmplInhOld;   /* To detect rising edge on Cold Start denominator locked state*/
__PRAGMA_USE__dsm__1_5ms__RAM__x8__END
/* endif of (DIUMPR_DATAFROMCAN_SC == 0) */
#endif
#endif   /* ((IUMPR_SY > 0) && (DIUMPR_COLDSTARTDEN_SC > 0)) */

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/**
 ***************************************************************************************************
 *
 * DIUMPR_CldStrtDen - Condition to increment the cold start denominator
 *
 *                  This process calculates the additional conditions for incrementing the
 *                  cold start denominator.
 *
 *
 * \param           void
 * \return          void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

#if ((IUMPR_SY > 0) && (DIUMPR_COLDSTARTDEN_SC > 0))
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DIUMPR_CldStrtDen_Proc(void)
{
    uint     stStrtEnd;    /* Local variable for End of Start detection */
/* Check if IUMPR data is not received from CAN */
#if(DIUMPR_DATAFROMCAN_SC == 0)
    uint     tiDT;         /* local variable for difference time of time slice */
    sint16   tEnvT;        /* Local variable for ambient temparature */
    sint16   cldStrtDet;   /* Local variable for Cold start detection */
    sint16   tCEngDsTStrt; /* Local variable for coolant temparature */

    if (
          /* calculate only if the condition to increment the denominator is not yet
             fulfilled in this driving cycle */
         ((DIUMPR_stCldStrtMon & DIUMPR_CLDSTRTDEN_COND_MSK) == 0u)
         /* calculate only if monitoring is not locked for the driving cycle*/
         &&((DIUMPR_stCldStrtMon & DIUMPR_CLDSTRTDEN_LCK_CLDSTRTMON_MSK) == 0u)
       )
    {
        /* Get the status of end of start reached and postdrive not entered */
        stStrtEnd = ((((DIUMPR_stEnaDenom & DIUMPR_STRTEND_MSK) > 0u) &&
                                         ((uint)DSM_stPostDrive == DSM_PSTDRV_IDLE)) ? 1u : 0u);

        /* Check if start end is reached */
        if(stStrtEnd > 0u)
        {
            /* get DT of time slice in specific conversion (1 bit = 100ms) */
            tiDT = (uint)DIUMPR_CnvUS2Res((uint32)DT);

            /* Get current ambient temperature */
            tEnvT = DSM_GetTEnv();

            /* Get current coolant temperature */
            tCEngDsTStrt = DSMAUX_GetTClnt();


            if(/* Check if FId is inhibited by service $07 visible error */
               (DINH_GetFIdSrv7Visibility(FId_DIUMPRCldStrtMon.id) > 0u))
            {
                /* lock monitoring for rest of the driving cycle */
                DIUMPR_stCldStrtMon |= DIUMPR_CLDSTRTDEN_LCK_CLDSTRTMON_MSK;
            }

            if(/* Evaluate only if cold start detection not done yet */
               ((DIUMPR_stCldStrtMon & DIUMPR_CLDSTRTDEN_CLDSTRT_EVAL_PASSED_MSK) == 0u))
            {
                /* Set engine start detected bit */
                DIUMPR_stCldStrtMon |= DIUMPR_CLDSTRTDEN_VLD_ENGSTRT_MSK;

                /* Add time since last call */
                DIUMPR_tiCldStrtDenEngStrtDelay = (uint16)DSM_MinU(
                                                      (uint32)DIUMPR_tiCldStrtDenEngStrtDelay + (uint32)tiDT,
                                                      (uint32)DIUMPR_CNT_16_FUL);

                /* Check if delay time since engine start passed */
                if(DIUMPR_tiCldStrtDenEngStrtDelay >= DIUMPR_tiCldStrtDenEngStrtDelay_C)
                {
                    /* Set cold start detection passed bit */
                    DIUMPR_stCldStrtMon |= DIUMPR_CLDSTRTDEN_CLDSTRT_EVAL_PASSED_MSK;

                    /* If FId not inhibited by service $07 visible error */
                    if (!(DINH_GetFIdSrv7Visibility(FId_DIUMPRCldStrtMon.id) > 0u))
                    {
                        cldStrtDet = (SrvB_Add16((sint32)DIUMPR_tCldStrtDenCldStrtOfs_C, (sint32)tEnvT)
                                      + (sint16)FACT_TEMP);

                        if(
                                /* perform the check only if coolant temperature at start is within
                               valid range */
                               ((tCEngDsTStrt <= DIUMPR_tCldStrtDenECTMax_C))
                               && (cldStrtDet >= tCEngDsTStrt)
                           )
                        {
                            DIUMPR_stCldStrtMon |= DIUMPR_CLDSTRTDEN_COND_MSK;
                            DIUMPR_stCldStrtDen = TRUE;
                        }
                    }
                }
            }

        }
    }

    /*message updated depending on conditions for increment of General denominator and coldstart denominator are set*/
    if (((DIUMPR_stEnaDenom & DIUMPR_DENOM_MSK) == DIUMPR_DENOM_MSK) && (DIUMPR_stCldStrtDen != FALSE))
    {
        SET_DIUMPR_stCldStrtDenCmpl;
    }
    else
    {
        CLR_DIUMPR_stCldStrtDenCmpl;
    }
/* If IUMPR data is received from CAN */
#else
    if (
          /* calculate only if the condition to increment the denominator is not yet
             fulfilled in this driving cycle */
         ((DIUMPR_stCldStrtMonCmpl & DIUMPR_CLDSTRTDEN_COND_CAN_MSK) == 0u)
         /* calculate only if monitoring is not locked for the driving cycle*/
         &&((DIUMPR_stCldStrtMonCmpl & DIUMPR_CLDSTRTDEN_LCK_CLDSTRTMON_CAN_MSK) == 0u)
       )
    {
        /* Get the status of end of start reached and postdrive not entered */
        stStrtEnd = ((((DIUMPR_stEnaDenom & DIUMPR_STRTEND_MSK) > 0u) &&
                                         ((uint)DSM_stPostDrive == DSM_PSTDRV_IDLE)) ? 1u : 0u);
        /* end of start reached and postdrive not entered */
        if(stStrtEnd > 0u)
        {
          /* Evaluate the locked condition : If FId not inhibited by service $07 visible error
             and Detection of edge rising condition for locking of Coldstart denominator
             for the current Dcy */
          DIUMPR_stCldStrtDenCmplInh = ((DINH_GetFIdSrv7Visibility(FId_DIUMPRCldStrtMon.id) > 0u) 
                                       || (SrvB_EdgeRising_B(DSM_GetStCldStrtDenCmplInh()
                                                          , &DIUMPR_stCldStrtDenCmplInhOld)));
            /* If still not locked */
            if(DIUMPR_stCldStrtDenCmplInh == 0)
            {
                /* Check if Coldstart Den condition is met */
                if(SrvB_EdgeRising_B(DSM_GetStCldStrtDenCmpl(),&DIUMPR_stCldStrtDenCmplOld))
                {
                    SET_DIUMPR_stCldStrtDenCmpl;
                    DIUMPR_stCldStrtMonCmpl |= DIUMPR_CLDSTRTDEN_COND_CAN_MSK ;
                }
            }
            else
            {
                DIUMPR_stCldStrtMonCmpl |=  DIUMPR_CLDSTRTDEN_LCK_CLDSTRTMON_CAN_MSK ;
            }
        }
    }
/* endif of (DIUMPR_DATAFROMCAN_SC == 0) */
#endif
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
#endif  /* ((IUMPR_SY > 0) && (DIUMPR_COLDSTARTDEN_SC > 0)) */
