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

#include "common.h"
#include "dsmaux_inf.h"


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Process prototypes
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSMAUX_Clear(void);
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSMAUX_Proc(void);
__PRAGMA_USE__CODE__dsm__NormalSpeed__END



 /* check for system constants (and unsupported system conditions) */
#if (DSM_WUCDET_SY == 3) && (DFES_PDTC_SY == 0)
    #error >>>> eWUC feature without active PDTC not supported!
#endif
#if (DSM_WUCDET_SY == 255) && (DFES_PDTC_SY == 0)
    #error >>>> "WUC variant selection through calibration" without active PDTC not supported!
#endif
#if (DSM_WUCDET_SY > 4) && (DSM_WUCDET_SY != 255)
    #error >>>> current "DSM_WUCDET_SY" value not supported!
#endif

/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

__PRAGMA_USE__dsm__1_5ms__RAM__x16__START
#if (DSM_WUCDET_SY != 4)
sint16 DSMAUX_tClntStrt;             /* start coolant temperature                                 */
#endif
__PRAGMA_USE__dsm__1_5ms__RAM__x16__END

__PRAGMA_USE__dsm__1_5ms__RAM__x8__START
uint8  DSMAUX_stClearDemand;         /* buffer for last processed trigger status                  */
__PRAGMA_USE__dsm__1_5ms__RAM__x8__END

/* Implementation for Renesas Compiler requires #pragma section statement for ENVRAM */
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_START
#endif
MEMLAY_USE_ENVRAM(uint8, DSMAUX_ctWUC); /* warm up cycle counter since fault event storage clear */
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_END
#endif
/* OBD DrivingCycle counter since fault event storage clear
 * ENVRAM MSGs are currently not supported */
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_START
#endif
MEMLAY_USE_ENVRAM(uint16, DSMAUX_ctObdDCy);
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_END
#endif

__PRAGMA_USE__dsm__1_5ms__RAM__x8__START
#if (DSM_WUCDET_SY != 4)
bool  DSMAUX_stRefTemp;              /* status of reference temperature                           */
#endif
#if (DSM_WUCDET_SY == 4)             /* status of old warm-up cycle value                         */
bool  DSMAUX_stWUCOld;
#endif
bool  DSMAUX_stStrtEnd;              /* start end status is set if start is finished and stays set*/
__PRAGMA_USE__dsm__1_5ms__RAM__x8__END
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_START
#endif
MEMLAY_USE_ENVRAM(uint8, DSMAUX_stDCy); /* Flag for next Ignition Cycle: Driving Cycle complete */
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_END
#endif

/**
 ***************************************************************************************************
 * Background process for different auxiliary functions.
 *
 * This function contains the following functionalities:
 *     - Handle clear of DFES via calibration label
 *     - regognize warm up cycle and driving cycle
 *
 * \param       void
 * \return      void
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSMAUX_Proc(void)
{
    /********************************************/
    /* local variable declaration               */
    /********************************************/

    #if (DSM_WUCDET_SY < 3) || (DSM_WUCDET_SY == 255)
    bool flgvrnt_noneWUC; /* flag for non eWUC variant condition evaluation                       */
    #endif

    #if (DSM_WUCDET_SY == 1) || (DSM_WUCDET_SY == 255)
    bool flgvrnt_1; /* flag for variant 1 condition evaluation                                    */
    #endif

    #if (DSM_WUCDET_SY == 2) || (DSM_WUCDET_SY == 255)
    bool flgvrnt_2; /* flag for variant 2 condition evaluation                                    */
    #endif

    #if (DSM_WUCDET_SY == 3) || (DSM_WUCDET_SY == 255)
    bool flgvrnt_eWUC; /* flag for eWUC variant condition evaluation                              */
    #endif

    #if (DSM_WUCDET_SY == 4)
    bool stWUC; /* flag for warm up cycle trigger evaluation in case of Hybrid systems            */
    #endif

    bool flgWUCSetTrg; /* flag for warm up cycle trigger evaluation                               */
    
    
    /********************************************/
    /* local variable Initialization               */
    /********************************************/    
   

    #if (DSM_WUCDET_SY < 3) || (DSM_WUCDET_SY == 255)
    flgvrnt_noneWUC = FALSE;
    #endif

    #if (DSM_WUCDET_SY == 1) || (DSM_WUCDET_SY == 255)
    flgvrnt_1       = FALSE;
    #endif

    #if (DSM_WUCDET_SY == 2) || (DSM_WUCDET_SY == 255)
    flgvrnt_2       = FALSE;
    #endif

    #if (DSM_WUCDET_SY == 3) || (DSM_WUCDET_SY == 255)
    flgvrnt_eWUC    = FALSE;
    #endif
    
    /********************************************/
    /* handle clear by label                    */
    /********************************************/
    if(DSMAUX_stClearDemand != DSMAUX_xClearTrg_C)     /* if value has changed                 */
    {
        #if (DFES_EOLCLR_SY == 1)
        if(DSMAUX_xClearTrg_C == DSMAUX_CLR_INI_TRG)   /* clear and initialize DFES */
        {
            (void)DFES_ClrAllAndInit(DFES_CLR_USE_EOL_ONLY);
        }
        else if (DSMAUX_stClearDemand != DSMAUX_CLR_INI_TRG) /* except return from clear and init */
        #endif /* DFES_EOLCLR_SY */
        {
            /* if mode is 0 = no DFC then call clear all */
            if(DSMAUX_xClearMode_C == 0u)
            {
                /* clear all entries */
                (void)DFES_VisClr(DFES_VIS_CLS_ALL,DFES_VIS_ST_ALL);
            }
            else
            {
                /* single Entry is cleared, selected via the DFC */
                (void)DFES_ClrEntry( DSMAUX_xClearMode_C);
            }
        }
        #if (DFES_EOLCLR_SY == 1)
        else
        {
            /* satisfy misra */
            ;
        }
        #endif /* DFES_EOLCLR_SY */
        DSMAUX_stClearDemand = DSMAUX_xClearTrg_C;     /* update reference to new value        */
    }


    /********************************************/
    /* handle warm up cycle                     */
    /********************************************/

    /* only if input information is valid and normal engine operation is attained */
#if ((DSM_WUCDET_SY != 3 ) || (DSM_WUCDET_SY == 255 ))
    if(
    #if (DSM_WUCDET_SY != 4) /*Special handling for Hybrid ECUs*/
    (DSM_GetDscPermission(FId_DSMWarmUpCycle))&&
    #endif
       (DSMAUX_stStrtEnd != FALSE))
    {
        #if (DSM_WUCDET_SY != 4) /*Special handling for Hybrid ECUs*/
        sint16 tClnt;                                 /* buffer for actual temperature            */

        tClnt = DSMAUX_GetTClnt();                    /* get coolant temperature from system      */

        /* no defect of coolant temperature!                                                      */
        /* Delayed storage of start Temperature, time for stabilized value                        */
        if(!DSMAUX_stRefTemp)                         /* reference temperature not stored already */
        {
            DSMAUX_stRefTemp = TRUE;                  /* memorize that reference is stored now    */
            DSMAUX_tClntStrt = tClnt;                 /* Start Temperature = Coolant Temperature  */
        }
        else                                          /* Start Temperature is valid               */
        #else
        stWUC = SrvB_EdgeRising_B(DSM_GetStWUC(),&DSMAUX_stWUCOld);
        #endif
        {
            if(DSM_GetTrigger(DTRG_WarmUpCycle) == FALSE) /* WUC trigger not yet set                  */
            {
                /* coolant temperature greater than or equal to minimum calibratable temperature
                          && difference in coolant temperature since end of start is greater than or
                             equal to minimum calibratable difference temperature                 */
                #if (DSM_WUCDET_SY < 3) || (DSM_WUCDET_SY == 255)
                flgvrnt_noneWUC = (bool) ((tClnt >= DSMAUX_tWUCMin_C)
                                          && ((tClnt - DSMAUX_dtWUCMin_C) >= DSMAUX_tClntStrt));
                #endif

                /* coolant temperature at end of start is less than minimum
                   calibratable temperature                                                       */
                /* set flag if conditions are met                                                 */
                #if (DSM_WUCDET_SY == 1) || (DSM_WUCDET_SY == 255)
                flgvrnt_1 = (bool) (DSMAUX_tClntStrt < DSMAUX_tWUCMin_C);
                #endif

                /* coolant temperature at end of start is less than or equal to
                   maximum calibratable temperature                                                  */
                /* set flag if conditions are met                                                 */
                #if (DSM_WUCDET_SY == 2) || (DSM_WUCDET_SY == 255)
                flgvrnt_2 = (bool) (DSMAUX_tClntStrt <= DSMAUX_tWUCStrtMax_C);
                #endif
            }
        }
    }
#endif    
                
#if (DSM_WUCDET_SY == 3) || (DSM_WUCDET_SY == 255)
    /* operation condition
    && vehicle speed condition
    && idle time condition                                                         */
    /* set flag if conditions are met                                                 */
    if ( (DSMAUX_stStrtEnd > 0) &&  (DSM_GetTrigger(DTRG_WarmUpCycle)== 0) )
    {
    flgvrnt_eWUC = (bool) ((DIUMPR_stEnaPDTC &
                            (DIUMPR_ST_ENG_OP_COND_MSK | DIUMPR_ST_VEH_SPD_COND_MSK
                                | DIUMPR_ST_IDL_TI_COND_MSK ))
                                == (DIUMPR_ST_ENG_OP_COND_MSK | DIUMPR_ST_VEH_SPD_COND_MSK
                                | DIUMPR_ST_IDL_TI_COND_MSK ));
    }                           
#endif

    /* for variant 0
       set WUC trigger flag if variant 0 conditions met                                  */
    #if (DSM_WUCDET_SY == 0)
     flgWUCSetTrg = flgvrnt_noneWUC;

    /* for variant 1
    set WUC trigger flag if variant 1 conditions met                                  */
    #elif (DSM_WUCDET_SY == 1)
     flgWUCSetTrg = (bool) (flgvrnt_noneWUC && flgvrnt_1);

    /* for variant 2
    set WUC trigger flag if variant 2 conditions met                              */
    #elif (DSM_WUCDET_SY == 2)
    flgWUCSetTrg = (bool) (flgvrnt_noneWUC && flgvrnt_2);

    /* for variant eWUC
    set WUC trigger flag if variant eWUC conditions met                              */
    #elif (DSM_WUCDET_SY == 3)
    flgWUCSetTrg = flgvrnt_eWUC;

    /* for variant eWUC
    set WUC trigger flag if trigger from CAN conditions met(Hybrid ECUs)           */
    #elif (DSM_WUCDET_SY == 4)
    flgWUCSetTrg = stWUC;

    /* use of calibratable switch to choose between variants
    when (DSM_WUCDET_SY == 255)                                                    */
    #elif (DSM_WUCDET_SY == 255)
    if (DSMAUX_SwtWucVrnt_C == DSMAUX_WUC_VRNT_0) /* for variant 0                    */
    {
        flgWUCSetTrg = flgvrnt_noneWUC;
    }
    else if (DSMAUX_SwtWucVrnt_C == DSMAUX_WUC_VRNT_1) /* for variant 1               */
    {
        flgWUCSetTrg = (bool) (flgvrnt_noneWUC && flgvrnt_1);
    }
    else if (DSMAUX_SwtWucVrnt_C == DSMAUX_WUC_VRNT_2) /* for variant 2               */
    {
        flgWUCSetTrg = (bool) (flgvrnt_noneWUC && flgvrnt_2);
    }
    else if (DSMAUX_SwtWucVrnt_C == DSMAUX_WUC_VRNT_EWUC) /* for eWUC variant         */
    {
        flgWUCSetTrg = flgvrnt_eWUC;
    }
    else
    {
        flgWUCSetTrg = FALSE;
    }
    #endif

    /* if flag is set due to above conditions being satisfied                         */
    if ((flgWUCSetTrg != FALSE) && (DSM_GetTrigger(DTRG_WarmUpCycle)== FALSE))
    {
        DSM_SetTrigger(DTRG_WarmUpCycle);    /* Trigger warm up cycle                 */
                    /* count the number of warm up cycles since last clear of fault event storage */
        if(DSMAUX_ctWUC < (uint8)MAXUINT8)       /* limited to 8bit                       */
        {
            DSMAUX_ctWUC ++;
        }
    }



    /**********************************************************************/
    /* handle OBD Driving Cycle state and Start End / Ready for Driving   */
    /**********************************************************************/

    /* no change of DCy state during DSM ReInit to avoid inconsistencies */
    if(DSM_stReInit==DSM_REINIT_IDLE)
    {
        /* DSMAUX_stDCy determins: start of new DC or continuation of last DCY */
        switch(DSMAUX_stDCy)
        {
             /*  DSMAUX_DCY_NEW: Waiting for Engine Start/ Ready for Driving
                 engine start never occurred this DCY,continue unqualified driving cycle */
             case DSMAUX_DCY_NEW :
             {
                /* Start End / Ready for Driving detected? */
                if(DSM_GetStStrtEnd() > 0u)
                {
                    /* Start End / Ready for Driving detected, set StartEnd marker */
                    DSMAUX_stStrtEnd = TRUE;

                    /* set trigger for fault counter as soon as engine start / Ready for Driving
                       i.e OBD DCy qualification is attained */
                    DSM_SetTrigger(DTRG_DrivingCycleFLC);

                    /* increment OBD DCy counter at qualification because of
                     * downwards compatibility to former dcycnt at DTRG2MED
                     */
                    if(DSMAUX_ctObdDCy < (uint16)MAXUINT16)
                    {
                        DSMAUX_ctObdDCy++;
                    }

                    /* set ENVRAM indicator for OBD DCy qualification reached;
                       go to DSMAUX_DCY_QUALIFIED to wait for DCy completion */
                    DSMAUX_stDCy = DSMAUX_DCY_QUALIFIED;
                }
                else
                {
                    /* First DSM Afterrun stage completed? */
                    if((DSM_stPostDrive > DSM_PSTDRV_IDLE) && (DSM_stPostDrive != DSM_PSTDRV_BLOCKED))
                    {
                        /* the cycle ended without qualification by engine start,
                         * it is an operation cycle. Next [re]init continues the current OBD DCY
                         */
                       DSMAUX_stDCy = DSMAUX_DCY_OPCYC;
                    }
                }
                break;
             }

             /*  DSMAUX_DCY_QUALIFIED: engine start occurred but no DCy-end, bookkeeping continue DCY
                 in case of reset - prevent start of new DCy */
             case DSMAUX_DCY_QUALIFIED :
             {
                /* First DSM Afterrun stage completed? */
                if((DSM_stPostDrive > DSM_PSTDRV_IDLE) && (DSM_stPostDrive != DSM_PSTDRV_BLOCKED))
                {
                   /* first DSM Afterrun stage completed, so consider also DCy as completed.
                      go to DSMAUX_DCY_COMPLETE to wait for next DSM [re]init.
                      Remark: If a DSM ReInit or a Reset comes now or later (intended reset with T15 On
                      (SYC_T15POSTPREDRV_SWRST_SY==1 or recovery reset) then a New DCy is started.
                      In contrast a recovery reset from SYC_DRIVE state will not trigger a New DCy */
                   DSMAUX_stDCy = DSMAUX_DCY_COMPLETE;
                }

                /* Start End detected, set StartEnd marker (only needed in recovery reset case) */
                DSMAUX_stStrtEnd = TRUE;

                break;
             }

             /*  DSMAUX_DCY_COMPLETE: start new DCy at next [re]init */
             case DSMAUX_DCY_COMPLETE :
             {
                /* StartEnd marker reset in DSM Init or ReInit? */
                if (DSMAUX_stStrtEnd == FALSE)
                {
                    /* StartEnd marker is reset,
                       New OBD DCy has been initialised,
                       go to DSMAUX_DCY_NEW to wait for next Engine Start/ Ready for Driving */
                    DSMAUX_stDCy = DSMAUX_DCY_NEW;
                }
                break;
             }

             /* DSMAUX_DCY_OPCYC: continue with same DCy at next [re]init */
             case DSMAUX_DCY_OPCYC :
             {
                 /* DSM_PSTDRV_IDLE reset in DSM Init or ReInit?
                  * detection must run before DSMAUX_PostDrv_Proc enters postdrive again
                  * otherwise DSMAUX_stDCy stays in DSMAUX_DCY_OPCYC and cannot reach
                  * DSMAUX_DCY_COMPLETE in this situation
                  * ALTERNATIVE solution: do reset to DSMAUX_DCY_NEW from DSMAUX_DCY_OPCYC,DSMAUX_DCY_COMPLETE,
                  * at end of init/ReInit transition and not via cyclic observation */
                 if (DSM_stPostDrive == DSM_PSTDRV_IDLE)
                 {
                     /* StartEnd marker is reset,
                        New OBD DCy has been initialised,
                        go to DSMAUX_DCY_NEW to wait for next Engine Start/ Ready for Driving */
                     DSMAUX_stDCy = DSMAUX_DCY_NEW;
                 }
                 break;
             }

             default:
             {
               /* Reset StartEnd marker */
               DSMAUX_stStrtEnd = FALSE;

               /* go to DSMAUX_DCY_NEW to wait for next Engine Start/ Ready for Driving */
               DSMAUX_stDCy = DSMAUX_DCY_NEW;

               break;
             }
        }
    }
    DSMAUX_MsgCopy();
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

/**
 ***************************************************************************************************
 *
 *
 *
 * \param       void
 * \return      void
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSMAUX_Clear(void)
{
    /* Reset counters in case of a clear error memory */
    DSMAUX_ctWUC    = (uint8)0x00;
    DSMAUX_ctObdDCy = (uint16)0x00;
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
