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
/*<RBHead>
 ***************************************************************************************************
 *
 * (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
 *
 ***************************************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
 ***************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Filename__:$
 * $Author____:$
 * $Function__:$
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 * $FDEF______:$
 *
 * List of changes
 * $History$
 ***************************************************************************************************
 </RBHead>*/
#ifndef _APP_KICKDOWN_INL_H
#define _APP_KICKDOWN_INL_H

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
 /* Switch position for APP_swtKD_C*/

#define APP_SWTKDDIO 1
#ifndef DIAG_SVRPTCOL_SY                            /* system constant check */
    #error >>>> 'DIAG_SVRPTCOL_SY' undefined!
#endif
#if ((DIAG_SVRPTCOL_SY != 0) && (DIAG_SVRPTCOL_SY != 1))
    #error >>>> 'DIAG_SVRPTCOL_SY' not properly defined!
#endif
#ifndef APPSWTECU_SY                                /* system constant check */
    #error >>>> 'APPSWTECU_SY' undefined!
#endif
#ifndef MSAPP1_SY                                   /* system constant check */
    #error >>>> 'MSAPP1_SY' undefined!
#endif




/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
__PRAGMA_USE__vehdev__10ms__RAM__s32__START   /* Start Macro for resource optimisation           */
/* debouncestate KD from DIO */
 static SrvX_DebounceState_t stAPPKDDeb;
/* debouncestate KD from DIO */
 static SrvX_DebounceState_t stAPPDeb;
__PRAGMA_USE__vehdev__10ms__RAM__s32__END     /* End Macro for resource optimisation             */

__PRAGMA_USE__vehdev__10ms__RAM__x16__START  /* Start Macro for resource optimisation            */
 static sint16 uRawAPP_Old;
                                         /* Learned KD threshold value             */
 static sint16 uKDThres;
                                         /* EEPROM order state                     */
 static uint8  eepOrder;
                                         /* Upper threshold value for KD detection */
 static sint16 uKDHighAPP;
                                         /* Lower threshold value for KD detection */
 static sint16 uKDLowAPP;

 static SrvB_SWTmrS16 APP_TmrKDlrn;      /*       Counter for S/W timer            */
 static SrvB_SWTmrS16 APP_TmrKDTolc;     /*       Counter for S/W timer            */
__PRAGMA_USE__vehdev__10ms__RAM__x16__END    /* End  Macro for resource optimisation             */

__PRAGMA_USE__vehdev__10ms__RAM__x8__START     /* Start Macro for resource optimisation          */

 /* State of Kickdown APP1 signal */
 static   bool stKDApp1;
 /* State of Kickdown APP2 signal */
 static   bool stKDApp2;
 /* State of Kickdown APP2 signal */
 static   bool stKDErrIrev;
 /* text displayed on tester, raw 4 */
 static uint8  APP_KDTextData;
 /* Init value for tester, raw 2 */
 static uint8  stKDValueTester;
 /* status of kickdown learn start */
 static bool stKDlrnStart;
 /* status of kickdown learn */
 static uint8 stKDlrn;


__PRAGMA_USE__vehdev__10ms__RAM__x8__END       /* End  Macro for resource optimisation           */


/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */

LOCAL_INLINE void APP_Kickdown_Ini(void)
{
    stKDlrn = KDLRN_NOTSTARTED;
                                          /*     Read kickdown threshold value from EEPROM       */
    if (EEP_READRAM_I_SUCCEEDED != Eep_ReadRam(EEP_APP_KDLRN_S16,&uKDThres))
    {
        uKDThres = 0;
    }
                                          /*      read the status of the EEPROM block            */
    if(( uKDThres == 0 ) || (!((Eep_ReadBlockStatus(EEP_APP) & EEP_STAT_INI_ORGVAL_MSK) > 0)))
    {
         /* If EEprom Kickdown is not learnt,or learning has Error,the defaultvalue will be used */
        uKDThres = APP_uKDThresDfl_C;
        stKDValueTester = 0;
        APP_KDTextData = APP_DEFAULT;
    }
    else
    {
        stKDValueTester = 1;
        APP_KDTextData = APP_ADPIO;
    }
	    /* Initialize DSQ status */
    DSM_RepSignalQuality(DSQ_APPKdLrnActv,
                         DSM_QUAL_ALL_OK
                        );
    App_stSigQlyKD = APP_QUALINIT;

}


LOCAL_INLINE bool APP_Kickdown(sint16 uRaw1, sint16 uRaw2)
{
    /* Local state of Kickdown signal */
    bool stKD;
    /* Raw value of KD DIO-signal */
    bool stKDRaw;
    /* current state of plausibility with APP value */
    bool stKDPlaErr;
    /* DSM state for APP signals */
    bool stKDSigOk;
    /* current state of KD error */
    bool stKDErr;
	/* local variable for Kickdown status from DIO switches */
    bool stKdHw;
    /* Old value  of APP1 used for KD learn */
    sint16 uRaw2dbl;

    stKDPlaErr = 0;
    stKdHw = FALSE;
    if (APP_swtKD_C != APP_SWTKDDIO)
    {
        /* Get KD information out of analogue signals */
        /* Calculating Sensor 2 Signal in Resolution of Signal 1*/
        uRaw2dbl  = (sint16) SrvB_MulDiv16( uRaw2, (sint32)APP_dRawSigFac_C, FACT_RES_REV);

        /* if(switch for kickdown high threshold high == 0) */
        if (!APP_swtKDHighAPP_C)
        {
            uKDHighAPP = SrvB_Sub16(uKDThres, APP_uKDCorrVal_C);
        }
        else
        {
            uKDHighAPP = APP_uKDHighAPP_C;
        }

        /* the lower threshold is calculated dependent on the upper threshold */
        uKDLowAPP = SrvB_Sub16(uKDHighAPP, APP_uKDLowAPP_C);


        /* Getting KD-state of both sensors */
        /* MISRA RULE 43 VIOLATION : Service library non-compiant to ISO standard */
        SrvB_SwitchHystLR_S32_B(uRaw1, uKDLowAPP,  uKDHighAPP, &stKDApp1);
        /* MISRA RULE 43 VIOLATION : Service library non-compiant to ISO standard */
        SrvB_SwitchHystLR_S32_B(uRaw2dbl, uKDLowAPP,  uKDHighAPP, &stKDApp2);


        /* Check if KD is permitted */
        if(DSM_GetDscPermission(FId_APProvDef) != FALSE)
        {
            /* KD is active if both signals are beyond threshold */
            stKD = stKDApp1 && stKDApp2;
        }
        else
        {
            /* No KD permitted */
            stKD = FALSE;
        }

    }
    else /*APP_swtKD_C == APP_SWTKDDIO*/
    {
        /* if DIO is present */
        if (APP_swtDIOKDPres_C != FALSE)
        {
            /* read Value from DIO */
            stKDRaw = Dio_Get(APPKD_I_D);

            /* Use invers logic if calibrated */
            if (APP_swtDIOInvKD_C != FALSE)
            {
                stKDRaw = !stKDRaw;
            }
        }
        else /* suppress KD info if DIO not present */
        {
           stKDRaw = FALSE;
        }

        /* write raw KD info to measurementpoint */
        APP_stKDDioRaw_mp = stKDRaw;

        /* Debounce the Raw Value */
        stKD = SrvX_Debounce( stKDRaw,
                              &stAPPKDDeb,
                              &APP_KDDioDeb,
                              DT );

        /* check for plausibility with APP filtered value */
        if ( (APP_rUnFltShtrp <= APP_rKDErrThres_C) && stKD )
        {
            stKDPlaErr  = TRUE;
        }
        else
        {
            stKDPlaErr = FALSE;
        }

        if(stKDErrIrev==FALSE)
        {
            /* set irreversible error (Flip-Flop), reset only with T15 during init */
            /* There is no explicit Init process, because */
            /* all static variables are set to 0 when initialised */
            stKDErrIrev = SrvX_Debounce( stKDPlaErr, &stAPPDeb, &APP_KDDeb, DT ) ;
        }
        else
        {
            /* Do nothing, latch to the set value */
        }
        stKDSigOk = (DSM_GetDscPermission(FId_APP1_Sens) != FALSE) &&
                    (DSM_GetDscPermission(FId_APP2_Sens) != FALSE);

        /* report error to DSM */
        /* MISRA RULE 16.10 VIOLATION: 'DSM_DebRepCheck' returns a value which is not being used */
        /*  The Diagnosis for DFC_APPKD is done during only single ECU is availabel */
	    /*  And if 2 ECU's are present,diagnosis is done if the sensor is connected to the ECU */
    	#if (APPSWTECU_SY == FALSE)

			DSM_DebRepCheck(DFC_APPKD,
            	((stKDErrIrev && stKDSigOk)?DSM_FAULT_PERCENT_100
                	:DSM_FAULT_PERCENT_00),
                    0,(uint32)DT);

		#else
			if (!(MSAPP1_SY != HESrv_stMSid))
			{
				DSM_DebRepCheck(DFC_APPKD,
            		((stKDErrIrev && stKDSigOk)?DSM_FAULT_PERCENT_100
                		:DSM_FAULT_PERCENT_00),
                      	0,(uint32)DT);
			}
			else
			{
				/* Dummy else part */
			}
	    #endif

        /* calculate error state for KD */
        stKDErr = (bool) (stKDErrIrev || !stKDSigOk);

        /* suppress KD info if error is detected */
        if (stKDErr != FALSE)
        {
            stKdHw = FALSE;
		}
        else
        {
            stKdHw = stKD;
        }

		#if (APPSWTECU_SY != FALSE)
			if (MSAPP1_SY != HESrv_stMSid)
			{
				stKD = Com_stKdHwMstSlave;
			}
			else
			{
				stKD = stKdHw;
			}
		#else
			stKD = stKdHw;
		#endif
	}/*end of APP_swtKD_C == APP_SWTKDDIO)*/

    /* suppress KD info through calibration */
    if (APP_swtKDDisable_C > 0)
    {
        App_stSigQlyKD = APP_SIGDSBLD;
        stKD = FALSE;
    }
    else
    {
          if(!(DSM_GetDscPermission(FId_AppKDErr)))
          {
               App_stSigQlyKD = APP_DBLSNSRDEF;
          }
          else
          {
               App_stSigQlyKD = APP_ALLOK;
          }
    }


    /*
     *********************************************************************************
     * Kickdown learning
     *********************************************************************************
     */
    /* state machine for KD Learning */
    switch (stKDlrn)
    {
        case KDLRN_INIT:
        {
            if (EEP_READRAM_I_SUCCEEDED != Eep_ReadRam(EEP_APP_KDLRN_S16,&uKDThres))
            {
                uKDThres = 0;
            }

            if( uKDThres == 0 )
            {
                /* If EEprom Kickdown is not learnt,or learning has Error,the defaultvalue will be used */
                uKDThres = APP_uKDThresDfl_C;

                /* display blank */
                stKDValueTester = 0;
                /* Display "blank" on tester */
                APP_KDTextData = APP_DEFAULT;
            }
            else
            {
                /* display value */
                stKDValueTester = 1;
                /* Display "ADP i.o." on tester */
                APP_KDTextData = APP_ADPIO;
            }
            stKDlrn = KDLRN_NOTSTARTED;
            break;
        }

        case KDLRN_NOTSTARTED:
        {
            /* kickdown learn start flag is set */
            if (stKDlrnStart != FALSE)
            {
                /* change status of kickdown learn to LEARN STARTED */
                stKDlrn = KDLRN_STARTED;

                /* Reset kickdown learn flag */
                stKDlrnStart = FALSE;
            }
            break;
        }

        case KDLRN_STARTED: /* Learn has started */
        {
            /* Check conditions for KickDown Threshold Learn Start
                 APP value >= Kickdown learn threshold
            */
			/* lock DSQ because KD threshold is not correct */
			DSM_RepSignalQuality(DSQ_APPKdLrnActv,
							DSM_QUAL_INVALID
							);

            if (APP_rUnFltShtrp >= APP_rKDlrnThres_C)
            {
                SrvB_StartSWTmrS16(&APP_TmrKDlrn);  /* Start Learn timer */
                SrvB_StartSWTmrS16(&APP_TmrKDTolc); /* Start tolerance timer */

                /* store the current APP1 raw voltage value to old value */
                uRawAPP_Old = APP_uRaw1;

                /* text output "ADP Lauft" on tester */
                APP_KDTextData = APP_ADPLAUFT;
                stKDlrn = KDLRN_INPROGRESS;
            }
            else
            {
                /* Display "Betatigen" on tester */
                APP_KDTextData = APP_BETATIGEN;
            }
            break;
        }

        case KDLRN_INPROGRESS: /* Learn is in progress */
        {
            /* if(Learn timer has not elapsed) */
			/* interrupt if pedal position will fall under minimum threshold */
            /* MISRA RULE 12.4 VIOLATION: The right hand operand of '&amp;&amp;' or '||' has side effects */
            if ((!SrvB_TestSWTmrS16 (&APP_TmrKDlrn)) &&
                (SrvB_DiffSWTmrS16 (&APP_TmrKDlrn) <= APP_tiKDlrnTimeout_C) &&
				(APP_rUnFltShtrp >= APP_rKDlrnThres_C)
               )
            {
                /* if(Tolerance timer for KD-learning function has not Elapsed) */
            /* MISRA RULE 12.4 VIOLATION: The right hand operand of '&amp;&amp;' or '||' has side effects */
                if ((!SrvB_TestSWTmrS16 (&APP_TmrKDTolc)) &&
                    (SrvB_DiffSWTmrS16 (&APP_TmrKDTolc) <= APP_tiKDTolcLim_C)
                   )
                {
                    /* if(APP raw voltage value has exceeded tolerance limit) */
                    if (SrvB_Abs16(SrvB_Sub16(uRawAPP_Old,APP_uRaw1)) > APP_uKDTolcLim_C)
                    {
                        SrvB_StartSWTmrS16(&APP_TmrKDTolc); /* Restart Tolerance timer */

                        /* store the current APP1 raw voltage value to old value */
                        uRawAPP_Old = APP_uRaw1;
                    }
                }
                else
                {
                    SrvB_StopSWTmrS16(&APP_TmrKDTolc); /* Stop tolerance timer */
                    SrvB_StopSWTmrS16(&APP_TmrKDlrn);  /* Stop Learn timer */

                    /* Write kickdown threshold value to EEPROM */
                    if (EEP_WRITE_I_ACCEPTED == Eep_Write(EEP_APP_KDLRN_S16, &uRawAPP_Old,
                                                          &eepOrder))
                    {
                        stKDlrn = KDLRN_STORE;
                    }
                    else
                    {
                        stKDlrn = KDLRN_ERROR;
                    }
                }
            }
            else
            {
                /* learn Timer : KD-learning was not OK */
                SrvB_StopSWTmrS16(&APP_TmrKDTolc); /* Stop tolerance timer */
                SrvB_StopSWTmrS16(&APP_TmrKDlrn);  /* Stop Learn timer */

                stKDlrn = KDLRN_ERROR;
            }
            break;
        }

        /* EEPROM storage is in progress */
        case KDLRN_STORE:
        {
            switch (eepOrder)
            {
                case EEP_ORDSTAT_I_PENDING: /* EEPROM routine has not yet finished */
                {
                    break;
                }
                case EEP_ORDSTAT_I_SUCCEEDED: /* EEPROM routine has finished successfully */
                {
                    /* learning successfull */
                    uKDThres = uRawAPP_Old; /* current value is learned value */

                    stKDValueTester = 1;
                    /* Display "ADP i.o." on tester */
                    APP_KDTextData = APP_ADPIO;
                    stKDlrn = KDLRN_FINISHED;
                    break;
                }
                default:
                {
                    /* EEPROM routine has finished unsuccessfully */
                    stKDlrn = KDLRN_ERROR;
                    break;
                }
            }
            break;
        }

        case KDLRN_ERROR:
        {
            /* Use the kickdown threshold Default value */
            uKDThres = APP_uKDThresDfl_C;

            stKDValueTester = 1;
            /* Display "Error" on tester */
            APP_KDTextData = APP_ERROR;
            stKDlrn = KDLRN_FINISHED;
            break;
        }

        case KDLRN_FINISHED:
        {
			/* release DSQ for KD Learning endet*/
			DSM_RepSignalQuality(DSQ_APPKdLrnActv,
								DSM_QUAL_ALL_OK
								);
            break;
        }

        default:
        {
            /* Reset the variables */
            stKDlrn = KDLRN_NOTSTARTED;
            APP_KDTextData = APP_DEFAULT;
			/* release DSQ for KD Learning */
			DSM_RepSignalQuality(DSQ_APPKdLrnActv,
						DSM_QUAL_ALL_OK
						);
            break;
        }
    }

    /*
     ************************************************************************
     * end kickdown learning
     ************************************************************************
    */
    /*
    ************************************************************************
    * implementation of measuring points
    ************************************************************************
    */
	App_stKdHw         = stKdHw;
    APP_KDlrnStart_mp  = stKDlrnStart;
    APP_KDlrn_mp       = stKDlrn;
    APP_uKDLowAPP_mp   = uKDLowAPP;
    APP_stKDErrIrev_mp = stKDErrIrev;
    APP_stKDPlaErr_mp  = stKDPlaErr;

    /*
    ************************************************************************
    * implementation of meassage
    ************************************************************************
    */
    APP_uKDHighAPP     = uKDHighAPP;
    APP_uKDThres       = uKDThres;

    return stKD;
}
#if (KDLRNREADENA_SC == 1)
LOCAL_INLINE uint8 APP_sndTip(uint8 cmd)
{
    uint8 stMode_u8;

    switch (cmd)
    {
        case APP_KDLRN_TIP_START:
        {
            /* if KD learn is already running */
            stMode_u8 = APP_BASADJ_COND_INCORRECT;

            if(stKDlrn == KDLRN_NOTSTARTED)
            {
                stMode_u8 = APP_BASADJ_OK;
            }
            if(stKDlrn == KDLRN_FINISHED)
            {
                stKDlrn = KDLRN_INIT;
                stMode_u8 = APP_BASADJ_OK;
            }
            break;
        }
        case APP_KDLRN_TIP_NEXT:
        {
             /* Check Preconditions for KickDown Threshold Learn Start
            Vehicle speed <= threshold  && No error in APP &&
            No Error in Calculation of car velocity &&
            Learn has not yet started */
            if ((VehV_v <= APP_vDflMin_C) &&
                 (DSM_GetDscPermission( FId_APPKD )) &&
                 (DSM_GetDscPermission( FId_APPKD_VSS )) &&
                 ((stKDlrn == KDLRN_NOTSTARTED) || (stKDlrn == KDLRN_FINISHED) || (stKDlrn == KDLRN_INIT)))
            {
                if (stKDlrn == KDLRN_FINISHED)
                {
                    stKDlrn = KDLRN_INIT; /* needs init before starting */
                }
                /* set kickdown learn flag */
                stKDlrnStart = TRUE;

                stMode_u8 = APP_BASADJ_OK;
            }
            else
            {
                /* Conditions incorrect for kickdown learn to start */
                stMode_u8 = APP_BASADJ_COND_INCORRECT;
            }
            break;
        }
        default:
        {
            stMode_u8 = APP_BASADJ_COND_INCORRECT;
            break;
        }
    }
    return stMode_u8;
}

LOCAL_INLINE uint32 APP_getStatus(uint8 cmd)
{
#if (DIAG_SVRPTCOL_SY == 0) /* UDS protocol is active */
    uint32 stKDlret = 0;

    PARAM_UNUSED(cmd) /* No need of semicolon (;) it will lead MISRA 14.3 */

    stKDlret = (uint32)APP_KDTextData;
    stKDlret = stKDlret << 8;         /* stKDlret = APP_KDTextData + stKDlrn */
    stKDlret = stKDlret |(uint32)stKDlrn;

    return (stKDlret);

#else                       /* KWP is active */
    uint32 b_u32;

    switch (cmd)
    {
        case APP_KDLRN_STATUS_ROW2:
        {
            if (stKDValueTester == 1)
            {
                b_u32 = APP_SigNr_C;
            }
            else
            {   /* blank */
                b_u32 = 0;
            }
            break;
        }

        case APP_KDLRN_STATUS_ROW4:
        {
            b_u32 = APP_FORMTXTTAB;
            b_u32 = (b_u32 << 8 ) + APP_NORMTAB1;
            b_u32 = (b_u32 << 8 ) + APP_KDTextData;
            break;
        }

        case APP_KDLRN_STATUS:
        {
            if ((stKDlrn == KDLRN_NOTSTARTED) ||
                (stKDlrn == KDLRN_FINISHED) ||
                (stKDlrn == KDLRN_INIT))
            {
                b_u32 = 0; /* KD learn inactive / not started */
            }
            else
            {
                b_u32 = 1; /* KD learn active */
            }
            break;
        }

        default:
        {
            b_u32 = 0xFFFFFFFF;
            break;
        }
    }
    return b_u32;
#endif   /* DIAG_SVRPTCOL_SY == 0*/
}
#endif
#endif

