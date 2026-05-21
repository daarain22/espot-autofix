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
#include "diumpr_inf.h" /*Diumpr declarations*/


/* check for system constants */
#ifndef IUMPR_SY
  #error >>>> 'IUMPR_SY' undefined!
#endif

#ifndef DIUMPR_EVAPDEN_SY
  #error >>>> 'DIUMPR_EVAPDEN_SY' undefined!
#endif

#ifndef HEVPLINAVL_SC
  #error >>>> 'HEVPLINAVL_SC' undefined!
#endif

#ifndef DIUMPR_EVAPDENOMTIPRPSYSOFF_SC
  #error >>>> 'DIUMPR_EVAPDENOMTIPRPSYSOFF_SC' undefined!
#endif

#ifndef DIUMPR_DATAFROMCAN_SC
  #error >>>> 'DIUMPR_DATAFROMCAN_SC' undefined!
#endif

/*
 *************************************************************************************************
 * Variables
 *************************************************************************************************
 */


#if ((IUMPR_SY > 0) && (DIUMPR_EVAPDEN_SY > 0))
/* Check if IUMPR data is not received from CAN */
#if(DIUMPR_DATAFROMCAN_SC == 0)

__PRAGMA_USE__dsm__1_5ms__RAM__x8__START
/* Condition: release of denominator increment */
bool DIUMPR_stEvapDen;
/* Status of Evap monitor  */
uint8 DIUMPR_stEvapMon;
__PRAGMA_USE__dsm__1_5ms__RAM__x8__END

__PRAGMA_USE__dsm__1_5ms__RAM__x16__START
/* Cumulative time since engine start with specific ambient conditions */
uint16 DIUMPR_tiEngStrtCum;
/* Passed delay time since engine start detected */
uint16 DIUMPR_tiEvapDenEngStrtDelay;
__PRAGMA_USE__dsm__1_5ms__RAM__x16__END
/* If IUMPR data is received from CAN */
#else

__PRAGMA_USE__dsm__1_5ms__RAM__x8__START
/* Status of Evap monitor  */
uint8 DIUMPR_stEvapMonCmpl;
bool DIUMPR_stEvapDenCmplInh;
bool DIUMPR_stEvapDenCmplOld;      /* To detect rising edge on EvapDen state */
bool DIUMPR_stEvapDenCmplInhOld;   /* To detect rising edge on EvapDen locked state*/
__PRAGMA_USE__dsm__1_5ms__RAM__x8__END
/* endif of (DIUMPR_DATAFROMCAN_SC == 0) */
#endif

#endif   /* ((IUMPR_SY > 0) && (DIUMPR_EVAPDEN_SY > 0)) */

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/**
 ***************************************************************************************************
 *
 * DIUMPR_EvapDen - Condition to increment the denominator of the EVAP-system
 *
 *                  This process calculates the additional conditions for incrementing the
 *                  denominator of the EVAP-system / Cold Start detection.
 *
 *
 * \param           void
 * \return          void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

#if ((IUMPR_SY > 0) && (DIUMPR_EVAPDEN_SY > 0))
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DIUMPR_EvapDen_Proc(void)
{
    uint     stStrtEnd;    /* Local variable for End of Start detection */
/* Check if IUMPR data is not received from CAN */
#if(DIUMPR_DATAFROMCAN_SC == 0)
    uint     tiDT;         /* local variable for difference time of time slice */
    uint32   stEnaDenomMsk;/* local variable to select DIUMPR mask with or without fueled engine op time*/
    sint16   tEnvT;        /* Local variable for ambient temparature */
    sint16   cldStrtDet;   /* Local variable for Cold start detection */
    sint16   tCEngDsTStrt; /* Local variable for coolant temparature */

    if (
          /* calculate only if the condition to increment the denominator is not yet
             fulfilled in this driving cycle */
         ((DIUMPR_stEvapMon & DIUMPR_EVAP_COND_MSK) == 0u)
         /* calculate only if monitoring is not locked for the driving cycle*/
         &&((DIUMPR_stEvapMon & DIUMPR_LCK_EVAPMON_MSK) == 0u)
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
               (DINH_GetFIdSrv7Visibility(FId_DIUMPREvapMon.id) > 0u))
            {
                /* lock monitoring for rest of the driving cycle */
                DIUMPR_stEvapMon |= DIUMPR_LCK_EVAPMON_MSK;
            }

            if(/* Evaluate only if cold start detection not done yet */
               ((DIUMPR_stEvapMon & DIUMPR_CLDSTRT_EVAL_PASSED_MSK) == 0u))
            {
                /* Set engine start detected bit */
                DIUMPR_stEvapMon |= DIUMPR_VLD_ENGSTRT_MSK;

                /* Add time since last call */
                DIUMPR_tiEvapDenEngStrtDelay = (uint16)DSM_MinU((uint32)DIUMPR_tiEvapDenEngStrtDelay + (uint32)tiDT,
                                                                (uint32)DIUMPR_CNT_16_FUL);

                /* Check if delay time since engine start passed */
                if(DIUMPR_tiEvapDenEngStrtDelay >= DIUMPR_tiEvapDenEngStrtDelay_C)
                {
                    /* Set cold start detection passed bit */
                    DIUMPR_stEvapMon |= DIUMPR_CLDSTRT_EVAL_PASSED_MSK;

                    /* If FId not inhibited by service $07 visible error */
                    if (!(DINH_GetFIdSrv7Visibility(FId_DIUMPREvapMon.id) > 0u))
                    {

                        cldStrtDet = (SrvB_Add16((sint32)DIUMPR_tCldStrtOfs_C, (sint32)tEnvT)
                                      + (sint16)FACT_TEMP);

                        if(
                                /* perform the check only if coolant temperature at start is within
                               valid range */
#if ((HEVPLINAVL_SC == 0) || (DIUMPR_EVAPDENOMTIPRPSYSOFF_SC == 0))
                               ((tCEngDsTStrt >= DIUMPR_tEvapDenMin_C)
                               && (tCEngDsTStrt <= DIUMPR_tEvapDenMax_C))
                               && (cldStrtDet >= tCEngDsTStrt)
#else

                               ((tCEngDsTStrt >= DIUMPR_tEvapDenMin_C)
                               && (tCEngDsTStrt <= DIUMPR_tEvapDenMax_C))
                               /* (DIUMPR_cwEvapDenTiPrpSysOff_C == 1)
                                * removes the ambient temperature condition */
                               && (  (DIUMPR_cwEvapDenTiPrpSysOff_C == 1u)
                                   ||(cldStrtDet >= tCEngDsTStrt))
#endif
                           )
                        {
                            DIUMPR_stEvapMon |= DIUMPR_CLDSTRT_COND_MSK;
                        }
                    }
                }
            }

            if(/* Check if FId_DIUMPREvapMon is mode 7 visible */
               !(DINH_GetFIdSrv7Visibility(FId_DIUMPREvapMon.id) > 0u) &&
               /* Check if monitoring is not locked */
               ((DIUMPR_stEvapMon & DIUMPR_LCK_EVAPMON_MSK) == 0u)
               )
            {
                if(
                   /* Increment cumulative time if the ambient temperature is within valid range */
                   ((tEnvT >= DIUMPR_tEvapDenMin_C) && (tEnvT <= DIUMPR_tEvapDenMax_C))
                   && ((DIUMPR_stEvapMon & DIUMPR_TI_CUM_COND_MSK) == 0u)
                   )
                {
                    DIUMPR_tiEngStrtCum = (uint16)DSM_MinU((uint32)DIUMPR_tiEngStrtCum + (uint32)tiDT,
                                                                (uint32)DIUMPR_CNT_16_FUL);
                }

                /* Check if cumulative time condition met */
                if(DIUMPR_tiEngStrtCum >= DIUMPR_tiEngStrtCum_C)
                {
                    DIUMPR_stEvapMon |= DIUMPR_TI_CUM_COND_MSK;
                }

#if ((HEVPLINAVL_SC > 0) && (DIUMPR_EVAPDENOMTIPRPSYSOFF_SC > 0))
                /* evaluate 6h PrpSysInactive condition */
                if ((DIUMPR_stEvapMon & DIUMPR_TIPRPSYSOFF_EVAL_PASSED_MSK) == 0u)/* in case of evaluation takes more than one calc step */
                {
                    if (DIUMPR_cwEvapDenTiPrpSysOff_C == 0u)
                    {
                       /* set PrpSysInactive condition directly to fulfilled */
                        DIUMPR_stEvapMon |= (uint8)
                                (DIUMPR_TIPRPSYSOFF_COND_MSK|DIUMPR_TIPRPSYSOFF_EVAL_PASSED_MSK);
                    }
                    else
                    {
                        /* Check if evaluation FId is inhibited by service $07 visible error */
                        if((DINH_GetFIdSrv7Visibility(FId_DIUMPREvapMonTiPrpSysOff.id) > 0u))
                        {
                            /* lock monitoring for rest of the driving cycle */
                            DIUMPR_stEvapMon |= DIUMPR_LCK_EVAPMON_MSK;
                        }
                        else
                        {
                            sint32 time_temp;
                            bool   validTime;
                            validTime = DSM_GetTiPrpSysOff(&time_temp);
                            if (validTime)
                            {
                                if (time_temp >= DIUMPR_tiEvapDenPrpSysOffMin_C)
                                {
                                    DIUMPR_stEvapMon |= (uint8)
                                    (DIUMPR_TIPRPSYSOFF_COND_MSK|DIUMPR_TIPRPSYSOFF_EVAL_PASSED_MSK);
                                }
                                else
                                {
                                    /* condition not met, do not check again */
                                    DIUMPR_stEvapMon |= (uint8)
                                    (DIUMPR_TIPRPSYSOFF_EVAL_PASSED_MSK);
                                }
                            }
                        }

                    }
                }
#endif
                if(
                   /* check release conditions for evap system */
#if ((HEVPLINAVL_SC == 0) || (DIUMPR_EVAPDENOMTIPRPSYSOFF_SC == 0))
                   (DIUMPR_stEvapMon & (DIUMPR_CLDSTRT_COND_MSK | DIUMPR_TI_CUM_COND_MSK )) ==
                   (DIUMPR_CLDSTRT_COND_MSK | DIUMPR_TI_CUM_COND_MSK)
#else
                   (DIUMPR_stEvapMon &
                   (DIUMPR_CLDSTRT_COND_MSK|DIUMPR_TI_CUM_COND_MSK|DIUMPR_TIPRPSYSOFF_COND_MSK ))==
                   (DIUMPR_CLDSTRT_COND_MSK|DIUMPR_TI_CUM_COND_MSK|DIUMPR_TIPRPSYSOFF_COND_MSK)
#endif
                )
                {
                    DIUMPR_stEvapDen = TRUE;
                    DIUMPR_stEvapMon |= DIUMPR_EVAP_COND_MSK;
                }
            }
        }
    }


#if(((HEVPLINAVL_SC)> 0) && ((DIUMPR_EVAPDENOMTIPRPSYSOFF_SC)> 0))

    #if ((HEVTYP_SY == 0) || (DIUMPR_FUENGOPERTI_SC == 0))
    stEnaDenomMsk = DIUMPR_COND_WO_FUENGOP_MSK;
    #else
    if(DIUMPR_cwEvapDenTiPrpSysOff_C == 0u)
    {
        stEnaDenomMsk = DIUMPR_COND_WITH_FUENGOP_MSK;
    }
    else
    {
        stEnaDenomMsk = DIUMPR_COND_WO_FUENGOP_MSK;
    }
    #endif

#else /* (((HEVPLINAVL_SC)== 0) || ((DIUMPR_EVAPDENOMTIPRPSYSOFF_SC) == 0))*/

    #if ((HEVTYP_SY == 0) || (DIUMPR_FUENGOPERTI_SC == 0))
        stEnaDenomMsk = DIUMPR_COND_WO_FUENGOP_MSK;
    #else
        stEnaDenomMsk = DIUMPR_COND_WITH_FUENGOP_MSK;
    #endif

#endif
    /*message updated depending on conditions for increment of General denominator and Evap denominator are set*/
    if (((DIUMPR_stEnaDenom & stEnaDenomMsk) == stEnaDenomMsk ) && (DIUMPR_stEvapDen != FALSE))
    {
        SET_DIUMPR_stEvapDenCmpl;
    }
    else
    {
        CLR_DIUMPR_stEvapDenCmpl;
    }

/* If IUMPR data is received from CAN */
#else

    if (
          /* calculate only if the condition to increment the denominator is not yet
             fulfilled in this driving cycle */
         ((DIUMPR_stEvapMonCmpl & DIUMPR_EVAP_COND_CAN_MSK) == 0u)
         /* calculate only if monitoring is not locked for the driving cycle*/
         &&((DIUMPR_stEvapMonCmpl & DIUMPR_LCK_EVAPMON_CAN_MSK) == 0u)
       )
    {
        /* Get the status of end of start reached and postdrive not entered */
        stStrtEnd = ((((DIUMPR_stEnaDenom & DIUMPR_STRTEND_MSK) > 0u) &&
                            ((uint)DSM_stPostDrive == DSM_PSTDRV_IDLE)) ? 1u : 0u);
        /* End of start reached and postdrive not entered
           and If FId not inhibited by service $07 visible error*/
        if(stStrtEnd > 0u)
        {
            /* Evaluate the locked condition */
            DIUMPR_stEvapDenCmplInh = ((DINH_GetFIdSrv7Visibility(FId_DIUMPREvapMon.id) > 0u) ||
                                       (SrvB_EdgeRising_B(DSM_GetStEvapDenCmplInh()
                                                       , &DIUMPR_stEvapDenCmplInhOld)));
            /* If still not locked */
            if(DIUMPR_stEvapDenCmplInh == 0u)
            {
                /* Check if Evap Den condition is met */
                if(SrvB_EdgeRising_B(DSM_GetStEvapDenCmpl(),&DIUMPR_stEvapDenCmplOld))
                {
                    SET_DIUMPR_stEvapDenCmpl;
                    DIUMPR_stEvapMonCmpl |= DIUMPR_EVAP_COND_CAN_MSK ;
                }
            }
                else
                {
                    DIUMPR_stEvapMonCmpl |=  DIUMPR_LCK_EVAPMON_CAN_MSK ;
                }
        }
    }
/* endif of (DIUMPR_DATAFROMCAN_SC == 0) */
#endif
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
#endif  /* ((IUMPR_SY > 0) && (DIUMPR_EVAPDEN_SY > 0)) */
