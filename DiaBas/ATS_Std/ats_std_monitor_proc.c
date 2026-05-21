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
#include "ats_inf.h"
#include "ats_priv.h"

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */
 
__PRAGMA_USE__ats__10ms__RAM__x16__START
uint16 ATS_stDemCntr;                                               /* Counter for tester Demands */
__PRAGMA_USE__ats__10ms__RAM__x16__END

__PRAGMA_USE__ats__10ms__RAM__x8__START
#ifdef ATS_SPCTMR_SUPPORT
#if ATS_SPCTMR_SUPPORT > 0
uint8 ATS_stMonTimeLimitSpc[ATS_SPCTMR_SIZE];               /* state of timer for spctmr elements */
uint8 TimeMonSpc[ATS_SPCTMR_SIZE];                  /* Time monitoring status for specific timers */
#endif
#endif
uint8 ATS_stDem;                                          /* Summary Status of all Tester Demands */
uint8 ATS_stReqMonDisable;                                 /* Status for disabling the monitoring */

__PRAGMA_USE__ats__10ms__RAM__x8__END

#ifdef ATS_SPCTMR_SUPPORT
#if ATS_SPCTMR_SUPPORT > 0
SrvB_SWTmrS32 ATS_SpcTmr[ATS_SPCTMR_SIZE];                                     /* Specific Timers */
#endif
#endif
SrvB_SWTmrS16 ATS_tiTstrReqTmr;                                                  /* Generic Timer */

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */


/**
 ***************************************************************************************************
 * ATS_Monitor_Proc_Ini - Initializes the periodic ATS Monitoring.
 *
 * This is the initializing process of ATS
 *
 * \param   void
 * \retval  void
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__ats__NormalSpeed__START
void ATS_Monitor_Proc_Ini (void)
{
    uint8 indexVal;
	for(indexVal = 0; indexVal < (ATS_Max_Tst_Num + 1); indexVal++)
    {
        ATS_EnaCond_u8[indexVal] = ATS_INTV_POSSIBLE;
    }
    ATS_stMonTimeLimit = ATS_TST_MON_IDLE;
    ATS_stReqMonDisable = ATS_MON_ACTIVE_CODE;
    ATS_stMon = ATS_LIMIT_NONE_MSK;                        /* Set ATS_stMon to 0 -> reset stLimit */
    ATS_ctCurRunTst = 0;
	ATS_stDemCntr = 0;                                      /* Initialise the demand counter to 0 */
    ATS_ResetAll();                                                  /* Set all tests to inactive */	
    #if ATS_SPCTMR_SUPPORT > 0 
	for(indexVal = 0; indexVal <= ATS_numSpcTmr ; indexVal++)          /* for all specific timers */
	{
	     ATS_stMonTimeLimitSpc[indexVal]=ATS_TST_MON_IDLE;       /* initialise the status to IDLE */
	}
	#endif
}
__PRAGMA_USE__CODE__ats__NormalSpeed__END


/**
 ***************************************************************************************************
 * ATS_Monitor_Proc - Monitors actuator test requests periodically.
 *                    Tests are limited in time, engine speed and vehicle speed.
 *
 * This is the monitoring process of ATS
 *
 * \param   void
 * \retval  void
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__ats__NormalSpeed__START


void ATS_Monitor_Proc (void)
{
    uint16 tiElapsed;                                                  /* buffer for elapsed time */
	uint16 stDemCntrLoc;                                          /* local copy of demand counter */
    uint8  LoopIndex;                                                       /* index for for loop */
    uint8  stMon_u8;                                         /* variable for status of monitoring */
    uint8  stActiveFound;                        /* buffer for status during scanning test status */

#if ATS_SPCTMR_SUPPORT > 0
    const  ATS_CfgDataSINT16TimerHeal_s *ATS_CfgData_p   ;                   /* structure pointer */
    sint32 tiElapsedSpc[ATS_SPCTMR_SIZE];         /* buffer for elapsed time for spectmr elements */
	sint32 thdtme;                                                              /* threshold time */
    sint32 healtme;                                                               /* healing time */
	uint8 SpcDemand;                                      /* local copy of demand for the element */
	uint8 stActiveFoundSpc[ATS_SPCTMR_SIZE];     /* buffer for status during scanning test status */
    uint8 numActrID;                                                               /* actuator ID */
    uint8 tmrbehvr;                                                            /* timer behaviour */
    bool  HealFlag;                                           /* flag to set when healing enabled */
	
	/* Initialisation */
	thdtme = 0;
	healtme = 0;
	tmrbehvr = 0;
 #endif

    /**********************************************************************************************/
    /* Process state machine for time limit                                                       */
    /**********************************************************************************************/
    stMon_u8 = ATS_LIMIT_NONE_MSK;                         /* set ATS_stMon to 0 -> reset stLimit */
	stDemCntrLoc = ATS_stDemCntr;                                 /* Copy the count to local copy */
	

#if ATS_SPCTMR_SUPPORT > 0
    for(LoopIndex=1; LoopIndex <= ATS_numSpcTmr; LoopIndex++)
    {
            numActrID=LoopIndex;                                               /* for readability */
			HealFlag=FALSE;
            TimeMonSpc[numActrID]=ATS_LIMIT_NONE_MSK;                       /* no time timit mask */
			SpcDemand = SpcTmrFlag_u8[numActrID];        /* local copy of the message for consistency */
            ATS_CfgData_p = ATS_GetConfigByID(numActrID);             /* get configuration by ID */
     
            if(numActrID < ATS_borderSensorHeal)  /* elements with specific timer without Healing */
            {
                thdtme = ATS_CfgData_p->TmrThrshld_C;
                tmrbehvr = ATS_CfgData_p->TmrBehvr_C;
            }
                                                     /* elements with specific timer with Healing */
            else 
            {
                HealFlag = TRUE;
                thdtme = ATS_CfgData_p->TmrThrshld_C;
                tmrbehvr = ATS_CfgData_p->TmrBehvr_C;
                healtme = ATS_CfgData_p->TmrHeal_C;
            }
            switch (ATS_stMonTimeLimitSpc[numActrID])
            {
                case ATS_TST_MON_IDLE:                                 /* no tester demand active */


				if(FALSE!=SpcDemand)                                         /* demand is recognized  */
                {
                    ATS_stMonTimeLimitSpc[numActrID] = ATS_TST_MON_PEND; /* move state to pending */
                    SrvB_StartSWTmrS32(&ATS_SpcTmr[numActrID]);          /* start timer for limit */
                }
                break;

                case ATS_TST_MON_PEND:                /* tester demand active, limit time running */
				

				stActiveFoundSpc[numActrID] = FALSE;                                /* initialisation */
				if (ATS_TstStatus[numActrID] == ATS_ST_ACT)
                {
					stActiveFoundSpc[numActrID] = TRUE;
                }

                if(FALSE!=stActiveFoundSpc[numActrID])
                {
                     /* test if restart of timer is necessary, depending on applicated behaviour  */
                    if((FALSE!=(SpcDemand & ATS_TST_DEM_ACT))
                    	&& (tmrbehvr == ATS_TST_DEM_ACT))   /* demand refreshed and tmrbehvr is 1 */
                    {
                        SrvB_StartSWTmrS32(&ATS_SpcTmr[numActrID]);              /* restart timer */
                    }
                                      /* test if limit for next state reached buffer elapsed time */
                    tiElapsedSpc[numActrID] =  SrvB_DiffSWTmrS32(&ATS_SpcTmr[numActrID]);
                    if (tiElapsedSpc[numActrID] >= thdtme)            /* calculate remaining time */
                    {
                        SrvB_StopSWTmrS32(&ATS_SpcTmr[numActrID]);                  /* Stop timer */
                        ATS_stMonTimeLimitSpc[numActrID] = ATS_TST_MON_LOCK;    /* move to locked */
						TimeMonSpc[numActrID]= ATS_LIMIT_TIME_MSK;       /* set monitoring locked */
                    }
                    else
                      
                    {
                       /* do nothing */
                    }
                }
                else                                  /* no demand active, stop timer, goto idle  */
                {
                    SrvB_StopSWTmrS32(&ATS_SpcTmr[numActrID]);                  /* Stop the timer */
                    ATS_stMonTimeLimitSpc[numActrID] = ATS_TST_MON_IDLE;         /* timer stopped */
                }
                break;

                case ATS_TST_MON_LOCK:                   /* tester demand locked due to time limit*/

				if(SpcDemand == FALSE)                                /* no demand any longer present */
                {
                    if(HealFlag==TRUE)
                    {
                        ATS_stMonTimeLimitSpc[numActrID] = ATS_TST_MON_HEAL;   /* move to healing */
                        SrvB_StartSWTmrS32(&ATS_SpcTmr[numActrID]);   /* start timer for healing  */
                    }
                    else
                    {
                        ATS_stMonTimeLimitSpc[numActrID] = ATS_TST_MON_IDLE;     /* timer stopped */
                    }
                }
				TimeMonSpc[numActrID]= ATS_LIMIT_TIME_MSK;               /* set monitoring locked */
                break;

                case ATS_TST_MON_HEAL:       /* no tester demand present, recovering from locking */
				
				TimeMonSpc[numActrID]= ATS_LIMIT_TIME_MSK;               /* set monitoring locked */

				if(FALSE!=SpcDemand)                        /* tester demand present again */
                {
                    SrvB_StopSWTmrS32(&ATS_SpcTmr[numActrID]);                   /* stop sw timer */
                    ATS_stMonTimeLimitSpc[numActrID] = ATS_TST_MON_LOCK;   /* move back to locked */
                }
                else                                                         /* no demand present */
                {
                    if (SrvB_DiffSWTmrS32(&ATS_SpcTmr[numActrID]) >= healtme)  /* healing elapsed */
                    {
                        ATS_stMonTimeLimitSpc[numActrID] = ATS_TST_MON_IDLE;     /* timer stopped */
						SrvB_StopSWTmrS32(&ATS_SpcTmr[numActrID]);               /* stop sw timer */
                    }
                }
                break;

                default:
                {
                    ATS_stMonTimeLimitSpc[numActrID] = ATS_TST_MON_IDLE;  /* switch state to idle */
					TimeMonSpc[numActrID]= ATS_LIMIT_TIME_MSK;           /* set monitoring locked */
                    break;
                }
            }  /* end of switch */
        
		SpcTmrFlag_u8[LoopIndex]=FALSE;
    }
#endif

    switch (ATS_stMonTimeLimit)
    {
        case ATS_TST_MON_IDLE:                                        /* no tester demand active  */


        if(FALSE!=ATS_stDem)                                            /* demand is recognized   */
        {
            ATS_stMonTimeLimit = ATS_TST_MON_PEND;                    /* switch state to pending  */
            SrvB_StartSWTmrS16(&ATS_tiTstrReqTmr);                       /* start timer for limit */
        }
        break;

        case ATS_TST_MON_PEND:                        /* tester demand active, limit time running */

                                                     /* scan all test status wether still active  */
        stActiveFound = FALSE;
#if ATS_SPCTMR_SC > 0
		for(LoopIndex = (ATS_numSpcTmr+1); LoopIndex <  (ATS_Max_Tst_Num + 1); LoopIndex++)
#else
        for(LoopIndex = 1; LoopIndex <  (ATS_Max_Tst_Num + 1); LoopIndex++)
#endif
        {
                                          /* CAUTION: TstStatus=0 now means that test is active!! */
                                          /* Meaning changed from EDC16 to EDC17                  */
            if (ATS_TstStatus[LoopIndex] == ATS_ST_ACT)
            {
                stActiveFound = TRUE;
            }
        }

        if (FALSE!=stActiveFound)                                   /* tester demand still active */
        {
                    /* test if restart of timer is necessare, depending on applicated behaviour   */
            if( ((FALSE!=(ATS_stDem & ATS_TST_DEM_NEW))              /* if new demand occured and */
                  && (ATS_TmrBehaviour_C ==  ATS_TST_DEM_NEW))      /* restart for this case appl.*/

                ||                                                                          /* OR */
                ((FALSE!=(ATS_stDem & ATS_TST_DEM_ACT))           /* demand refreshed from tester */
                  && (ATS_TmrBehaviour_C == ATS_TST_DEM_ACT)))                /* and restart appl.*/
            {
                SrvB_StartSWTmrS16(&ATS_tiTstrReqTmr);             /* start timer for limit again */
            }

                                                          /* test if limit for next state reached */
            tiElapsed =  (uint16)SrvB_DiffSWTmrS16(&ATS_tiTstrReqTmr);     /* buffer elapsed time */
            if (tiElapsed >= ATS_tiTstDemMax_C)                       /* calculate remaining time */
            {
                SrvB_StopSWTmrS16(&ATS_tiTstrReqTmr);                               /* Stop timer */
                ATS_stMonTimeLimit = ATS_TST_MON_LOCK;                     /* switch state locked */
                stMon_u8|= ATS_LIMIT_TIME_MSK;                    /* set status locked */
            }
            else
               
            {
                /* do nothing */
            }
        }
        else                                         /* no demand active, stopp timer, goto idle  */
        {
            SrvB_StopSWTmrS16(&ATS_tiTstrReqTmr);
            ATS_stMonTimeLimit = ATS_TST_MON_IDLE;                   /* switch state back to idle */
        }
        break;

        case ATS_TST_MON_LOCK:                         /* tester demand locked due to time limit  */

        if(ATS_stDem == FALSE)                                     /* no demand anylonger present */
        {
            ATS_stMonTimeLimit = ATS_TST_MON_HEAL;               /* switch state back to healing  */
            SrvB_StartSWTmrS16(&ATS_tiTstrReqTmr);                    /* start timer for healing  */
        }
        stMon_u8 |= ATS_LIMIT_TIME_MSK;                                    /* set status locked   */
        break;


        case ATS_TST_MON_HEAL:               /* no tester demand present, recovering from locking */

        stMon_u8 |= ATS_LIMIT_TIME_MSK;                                      /* set status locked */

        if(FALSE!=ATS_stDem)                                       /* tester demand present again */
        {
            SrvB_StopSWTmrS16(&ATS_tiTstrReqTmr);                                /* stop sw timer */
            ATS_stMonTimeLimit = ATS_TST_MON_LOCK;                 /* switch back to state locked */
        }
        else                                                                 /* no demand present */
        {
            if (SrvB_DiffSWTmrS16(&ATS_tiTstrReqTmr) >= ATS_tiTstDemHeal_C)
                                                                       /* if healing time reached */
            {
                ATS_stMonTimeLimit = ATS_TST_MON_IDLE;               /* switch state back to idle */
				SrvB_StopSWTmrS16(&ATS_tiTstrReqTmr);                            /* stop sw timer */
            }
        }
        break;

        default:
        {
            ATS_stMonTimeLimit = ATS_TST_MON_IDLE;                        /* switch state to idle */
            stMon_u8          |= ATS_LIMIT_NONE_MSK;                       /* set status unlocked */
            break;
        }
    }  /* end of switch */

	ATS_stMon =  ATS_checkMonitoring (stMon_u8);
	if(stDemCntrLoc == ATS_stDemCntr)            /* local copy of demand and global copy are same */
	{                                     /* there is no occurrence of demand in between the proc */ 
        ATS_stDem = 0;                                       /* reset the test demand to inactive */
	}
	else                         /* there is a demand in between the proc do not reset the demand */ 
	{
	         /* do nothing don't reset demand for next proc latest copy of ATS_stDem will be used */
	}
}

/**
 ***************************************************************************************************
 * ATS_checkMonitoring - Checks the monitorings performed by ATS. If the monitoring
 *                       fails set the Test Status to ATS_SETINTV_INACT_MON
 *
 *
 * \param   MonStatus  Status of test after Time monitoring
 * \retval  MonStatus  Status of test after checking all monitorings
 ***************************************************************************************************
 */

uint8 ATS_checkMonitoring (uint8 MonStatus)
{
    uint32 stBuffer;                                       /* Buffer for generating collecting mp */
    uint8  LoopIndex;                                                       /* index for for loop */
    uint8  ctCurRunTst;                   /* temp variable for number of current active actuators */
	#if ATS_RCCACT_SC > 0
	#if ATS_RCC_SUPPORT > 0
	uint8  ctCurRunTstRCC = 0;                 /* temp variable for number of current active RCC test */
	#endif
	#endif

    /**********************************************************************************************/
    /* Process engine speed limit                                                                 */
    /**********************************************************************************************/

    if(Epm_nEngLRes > ATS_TstDemMaxEngN_C ) /* CURRENTLY there is no Fid available for N */
    /* if engine speed Epm_nEngLRes is above the limit ATS_TstDemMaxEngN_C                */
    /* or if enginge speed is defect = unknown whether engine speed is above limit */
    {
        MonStatus |= ATS_LIMIT_ENG_SPEED_MSK; /* bound ATS_stMon up with ATS_LIMIT_ENG_SPEED_MSK */
    }


    /**********************************************************************************************/
    /* Process vehicle speed limit                                                                */
    /**********************************************************************************************/

    /* if vehicle speed VSSCD_v is above the limit ATS_TstDemMaxVSSCDV_C,
       bound ATS_stMon up with ATS_LIMIT_VEH_SPEED_MSK */
    if(VehV_v > ATS_TstDemMaxVSSCDV_C )
    {
        MonStatus |= ATS_LIMIT_VEH_SPEED_MSK; /* bound ATS_stMon up with ATS_LIMIT_VEH_SPEED_MSK */
    }
    /* Brake,acceleration and "engine speed not less than zero" monitoring is enabled */
    #if (ATS_BRK_APP_SC== 1)
    /**********************************************************************************************/
    /* Process brake pedal condition                                                              */
    /**********************************************************************************************/

    /* if brake pedal pressed (correspond to != 0)
       bound ATS_stMon up with ATS_LIMIT_BRK_MSK */
    if(Brk_st != BRK_ST_1)
    {
        MonStatus |= ATS_LIMIT_BRK_MSK; /* bound ATS_stMon up with ATS_LIMIT_BRK_MSK */
    }

    /**********************************************************************************************/
    /* Process accelerator pedal condition                                                        */
    /**********************************************************************************************/

    /* if accelerator pedal pressed,
       bound ATS_stMon up with ATS_LIMIT_APP_MSK */
    if(APP_r > 0)
    {
        MonStatus |= ATS_LIMIT_APP_MSK; /* bound ATS_stMon up with ATS_LIMIT_APP_MSK */
    }


    /**********************************************************************************************/
    /* Process engine speed to zero condition                                                     */
    /**********************************************************************************************/

    /* if engine speed is not zero,
       bound ATS_stMon up with ATS_LIMIT_ENG_NOTZERO_MSK */
    if(Epm_nEngLRes !=  0)
    {
        MonStatus |= ATS_LIMIT_ENG_NOTZERO_MSK; /* bound ATS_stMon up with ATS_LIMIT_ENG_NOTZERO_MSK */
    }
    #endif
	
	
	/**********************************************************************************************/
    /* Process T15 monitoring condition                                                     */
    /**********************************************************************************************/
	/* If T15 is off then bound ATS_stMon up with ATS_LIMIT_T15_MSK */
	if(T15_st != TRUE)         
    {
        MonStatus |= ATS_LIMIT_T15_MSK; /* bound ATS_stMon up with ATS_LIMIT_T15_MSk */
    }
    
	
	
	
	
    MonStatus = ATS_additionalMonitorings(MonStatus);

    /**********************************************************************************************/
    /* reset the monitoring status if disable of monitoring is requested by message               */
    /**********************************************************************************************/

                                                                      /* check disable monitoring */
    if(ATS_stReqMonDisable == ATS_MON_NOT_ACTIVE_CODE)       /* request was to disable monitoring */
    {
        MonStatus = ATS_LIMIT_NONE_MSK;                                  /* Reset all found limits */
    }

    ctCurRunTst = 0;                                             /* reset messages for monitoring */
    stBuffer = 0;                                                           /* reset at beginning */

    for(LoopIndex = 1; LoopIndex < (ATS_Max_Tst_Num + 1); LoopIndex++)
    {

#ifdef DIABAS_ATSSUSP_SC
             /* this is part of the code is included if DIABAS_ASTSUSP_SC is defined and included */

       #if (DIABAS_ATSSUSP_SC == 2)
      /* Note: checking for ASW Monitoring condtion for all actuators if any monitoring condition */
      /* fails then we are setting INACT_MON for that particular actuator                         */
        if (ATS_GetEnaCond(LoopIndex) != TRUE)
        {
            ATS_TstStatus[LoopIndex] = ATS_SETINTV_INACT_MON;
            ATS_tmpTstStatus[LoopIndex] = FALSE;
        }
        else
        {
            ATS_tmpTstStatus[LoopIndex] = TRUE;
        }

       #endif

    #endif
                                                      /* note: ATS_CfgDataArray_p[0] is  not used */
        /******************************************************************************************/
        /* Enable or disable tester demand depending on callback status                           */
        /******************************************************************************************/

#ifdef DIABAS_ATSSUSP_SC

    #if (DIABAS_ATSSUSP_SC == 2)
                        /* Check the call back function status only if ASW conditions are all fine*/
        if((ATS_tmpTstStatus[LoopIndex]) != FALSE)
        {
    #endif

#endif

    ATS_CallBackFunc_monitoring(LoopIndex); /* callback monitoring function called */

#ifdef DIABAS_ATSSUSP_SC
    #if (DIABAS_ATSSUSP_SC == 2)
        }
    #endif
#endif

        /******************************************************************************************/
        /* Enable or disable tester demand depending on monitoring status                         */
        /******************************************************************************************/

          /* if one of the current limit bits is applicated for the test, i.e violates limit mask */
          /* then set ATS_TstStatus to ATS_ST_INACT_LIM                                           */

#if ATS_SPCTMR_SUPPORT > 0
        if(LoopIndex < ATS_borderSensorGen)
		{                                                 /* time monitoring and other monitoring */
		    if((FALSE!=(TimeMonSpc[LoopIndex] & (ATS_GetConfigByID(LoopIndex)->LimitTypeMsk_C))) ||
	 (FALSE!=((MonStatus & ATS_IGNORE_TIMEMON)&(ATS_GetConfigByID(LoopIndex)->LimitTypeMsk_C))))
		    {
		       ATS_TstStatus[LoopIndex] = ATS_SETINTV_INACT_MON;
		    }
		}
		else
		{
#endif
			if(FALSE!=(MonStatus & (ATS_GetConfigByID(LoopIndex)->LimitTypeMsk_C)))
			{
				ATS_TstStatus[LoopIndex] = ATS_SETINTV_INACT_MON;
			}
#if ATS_SPCTMR_SUPPORT > 0
		}
#endif
        if(ATS_TstStatus[LoopIndex] == ATS_ST_ACT)                       /* if test status is set */
        {
            ctCurRunTst++;                                    /* count number of active actuators */
                                                /* collect all test status bitcoded within buffer */
		   stBuffer |= (uint32)(0x01  <<  LoopIndex);
        }
		#if ATS_RCCACT_SC > 0
		#ifdef ATS_RCC_SUPPORT
		#if ATS_RCC_SUPPORT > 0
        /* count number of active RCC actuators */
        if(ATS_TstStatusRCC[LoopIndex] == ATS_ST_RCC_INTV_ON)
        {
           ctCurRunTstRCC++;
        }
		#endif
		#endif
		#endif
    }

   
    ATS_ctCurRunTst = ctCurRunTst;
	#if ATS_RCCACT_SC > 0
	#ifdef ATS_RCC_SUPPORT
	#if ATS_RCC_SUPPORT > 0
	ATS_ctCurRunTstRCC = ctCurRunTstRCC;
    #endif
	#endif
	#endif
    return MonStatus;
}

__PRAGMA_USE__CODE__ats__NormalSpeed__END


/**
 ***************************************************************************************************
 * ATS_Monitor_Enable - Enable the periodic ATS Monitoring.
 *
 * \param   void
 * \retval  void
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__ats__NormalSpeed__START
void ATS_Monitor_Enable (void)
{
    ATS_stReqMonDisable = ATS_MON_ACTIVE_CODE;                             /* set tests to active */
}
__PRAGMA_USE__CODE__ats__NormalSpeed__END


/**
 ***************************************************************************************************
 * ATS_Monitor_Disable - Disable the periodic ATS Monitoring.
 *
 * \param   void
 * \retval  void
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__ats__NormalSpeed__START
void ATS_Monitor_Disable (void)
{
    ATS_stReqMonDisable = ATS_MON_NOT_ACTIVE_CODE;                       /* set tests to inactive */
}
__PRAGMA_USE__CODE__ats__NormalSpeed__END
