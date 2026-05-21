/*************************************************************************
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
 * $Filename__:clth_vdautostrt_inl.h$
 *
 * $Author____:NESTORADMINSDOM$
 *
 * $Function__:This version is created by migration tool$
 *
 *************************************************************************
 * $Domain____:SDOM$
 * $User______:HAT82WI$
 * $Date______:16.08.2012$
 * $Class_____:SWHDR$
 * $Name______:clth_vdautostrt_inl$
 * $Variant___:1.30.0$
 * $Revision__:0$
 * $Type______:H$
 * $State_____:INEDIT$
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
 * $History
 *
 * 1.30.0; 0     16.08.2012 HAT82WI
 *   RQONE00042776 Vervollständigungen für LAH Funktionslastenheft für
 *   Kupplungsinformationsauswertung und Plausibilisierung V1.18
 *
 * 1.29.0; 3     16.05.2012 RAI4COB
 *   RQONE00032293:Anpassung ClthMin-Diagnose zur separaten Aktivierung der
 *   Diagnose-Logiken
 *
 * 1.29.0; 2     11.05.2012 RAI4COB
 *   RQONE00032293:Anpassung ClthMin-Diagnose zur separaten Aktivierung der
 *   Diagnose-Logiken
 *
 * 1.29.0; 1     10.05.2012 RAI4COB
 *   RQONE00032293:Anpassung ClthMin-Diagnose zur separaten Aktivierung der
 *   Diagnose-Logiken
 *
 * 1.29.0; 0     04.05.2012 RAI4COB
 *   Anpassung ClthMin-Diagnose zur separaten Aktivierung der Diagnose-Logiken
 *
 * 1.23.0; 0     24.08.2010 KEE2KOR
 *   RCMS00758641: Kupplungssignalquelle in der Interlockdiagnose DFC_ClthMax
 *
 * 1.22.0; 0     10.05.2010 MAT1COB
 *   RCMS00748826 : 1 - Entfernung der Abfrage der Zyklusflags Getestet seit
 *   Fehlerspeicher löschen
 *
 * 1.21.1; 1     05.03.2010 NIU1COB
 *   RCMS00741862 : BugFix: C5911 Falsche Umsetzung des Applikationsschalters
 *
 * 1.21.1; 0     03.03.2010 NIU1COB
 *   RCMS00740649 : BugFix: C5911 Falsche Umsetzung des Applikationsschalters
 *
 * 1.20.0; 0     24.12.2009 NIV2COB
 *   RCMS00732919 - PN-Diagnose Automatikgetriebe
 *
 * $
 *
 *************************************************************************
 </RBHead>*/

#if (TRA_INTERLOCK_SY == 1)

#ifndef _CLTH_VDAUTOSTRT_INL_H
#define _CLTH_VDAUTOSTRT_INL_H

/*
 ***************************************************************************************************
 * Implementation
 ***************************************************************************************************
 */

#if (CLTH_VDAUTOSTRT_INLINE_ENABLE != 0)
  #define CLTH_VDAUTOSTRT_INLINE LOCAL_INLINE       /* inline implementation for ClthAutoStrt on  */
#else
  #define CLTH_VDAUTOSTRT_INLINE                    /* inline implementation for ClthAutoStrt off */
#endif


/**********************************************************************************************/
/*                                                                                            */
/*                     Static Variables for MACRO                                             */
/*                                                                                            */
/**********************************************************************************************/
static SrvX_DebounceState_t Clth_DebAutoStrtState;
static SrvB_SWTmrS16 tmrILKPlaus;               /* Timer for Clutch Interlock Plausibility */

static uint8 stT50OldVal;
static bool  stMaxErr;
static bool flgERTstPrfmOld;                    /* old value of Clth_stTstPrfm */
static bool flgERT15Old;                        /* old value of T15_st */
static bool flgRSFFClthMaxErr;                  /* value of RSFF for DFC_ClthMaxErr */
static bool flgRSFFClthMinErr;                  /* value of RSFF for DFC_ClthMinErr  */


/*
****************************************************************************************************
* Prototype Declaration
****************************************************************************************************
*/

CLTH_VDAUTOSTRT_INLINE void Clth_VDAutoStrt_st(uint8 stVal, uint8 stAutoStrtCond);
CLTH_VDAUTOSTRT_INLINE void Clth_VDAutoStrt_Ini(void);

/*
****************************************************************************************************
* Implementation of Inline functions
****************************************************************************************************
*/

CLTH_VDAUTOSTRT_INLINE void Clth_VDAutoStrt_Ini(void)
{
    DSM_SFCType stDFCClthT15;

    stT50OldVal= SrvB_GetBit(T50_st,0);          /*update the value of T50 old val static variable*/
    /* reset edge rising and rsff */
    /* reset EdgeRising for Test_iO (Clth_stTstsPrfm) */
    flgERTstPrfmOld = FALSE;
    /* reset EdgeRising for T15_st */
    flgERT15Old = FALSE;
    /* reset rsflipflop for DFC_ClthMax */
    /* set rsflipflop for DFC_ClthMax to last debounced fault status of DFC_ClthMax */
    stDFCClthT15 = DSM_GetCheckStatus(DFC_ClthMax);
    flgRSFFClthMaxErr = DSM_GetSFCErD(stDFCClthT15);

    /* set rsflipflop for DFC_ClthMin to last debounced fault status of DFC_ClthMin */
    stDFCClthT15 = DSM_GetCheckStatus(DFC_ClthMin);
    flgRSFFClthMinErr = DSM_GetSFCErD(stDFCClthT15);

}

/**************************************************************************************************/

CLTH_VDAUTOSTRT_INLINE void Clth_VDAutoStrt_st(uint8 stVal, uint8 stAutoStrtCond)
{
    static SrvB_SWTmrS16 tmrClthMinErrEPB;    /* timer to detect ClutchMinErr       */
	static SrvB_SWTmrS16 tmrClthMaxErrEPB;     /* timer to detect ClutchMaxErr       */
    static bool flgClthMinErrEPBRaw=0;        /* Status of ClutchMinErr undebounced */
    static bool flgClthMinErr=0;              /* Status of ClutchMinErr debounced */
    static bool flgERT15=0;                   /* TRUE: risign eddge of T!5_st detected */
    static bool flgClthMaxErr=0;              /* Status of ClutchMaxErr debounced */


    bool flgTstPrfmER;                      /* TRUE: rising edge of Clth_stTstPrfm */
    SrvX_DebounceParam_t Clth_DebAutoStrt;
    uint8 stClthPNSig;
    uint8 stClthSensSig;
    uint8 stClthComSig;
    uint8 stClthComErr;
    uint8 stAutoStrtVal;
    uint8 stLocErr;
    uint8 stNplErr;
    uint8 stT50Val;
    uint8 stGearLvr;
    uint8 stDioVal;
    uint8 bMnlStrtRls;
    bool bErrMon;
    bool  stMaxErrCond;
    bool  stDebVal;
    bool  temp;
    bool ext_start;

    bool bStmLck = Clth_bStmLck;
    uint8 ctCounterVal = Clth_ctStrt;

    stT50Val     = 0;      /* Initialise the T50 status local variable - COMPILER WARNING REMOVAL */
    ext_start = FALSE;
    stMaxErrCond = FALSE;
    bMnlStrtRls = FALSE;
    temp = FALSE;
    stClthPNSig = DSM_GetDscPermission(FId_ClthPNSig);
    stAutoStrtVal = FALSE;
    stDioVal = 0;

    /* If Manual Transmission is selected */
    if ( PT_stTraType == GEARBX_TYPE_MT)
    {

        /*update the status of the Clutch pedal error in the local variable*/
        stClthSensSig = DSM_GetDscPermission(FId_ClthSensSig);
        stDioVal = SrvB_GetBit(Clth_st,CLTH_ST_DIO_BP);

        if ( (stClthSensSig) && (stClthPNSig) )
        {
            stAutoStrtVal = ((stVal || stDioVal) && stAutoStrtCond);
            bMnlStrtRls = FALSE;
        }
        else
        {
            if ( (!stClthSensSig) && (!stClthPNSig) )
            {
                stAutoStrtVal = FALSE;
                bMnlStrtRls = FALSE;
            }
            else
            {
                temp = TRUE;
            }
        }

        if ( temp != FALSE )
        {
            /*Error in Clth_st.0 */
            if ((!stClthSensSig) && (stClthPNSig) )
            {
                stAutoStrtVal = stAutoStrtCond;
                bMnlStrtRls = FALSE;
            }
            else
            {
                /*Error in InterLock*/
                if ((!stClthPNSig) )
                {
                    if ( (stClthSensSig) )
                    {
                        stAutoStrtVal = FALSE;
                        bMnlStrtRls = (stVal || stDioVal) ;
                    }
                    else
                    {
                        stAutoStrtVal = FALSE;
                        bMnlStrtRls = FALSE;
                    }
                }
            }
        }

        /*update the autostrt bit*/
        SrvB_PutBit(Clth_st,CLTH_ST_AUTOSTRT_BP,stAutoStrtVal);

        /*update the Clth_bMnlStrtRls message */
        Clth_bMnlStrtRls = bMnlStrtRls;


        /* If condition for Error monitoring for MT is set */


        #if (AUTOSTRT_SY)
        {
            ext_start = (SrvB_GetBit(StrtCtl_stStA, EXT_START));
        }
        #endif
        if(!ext_start)
        {
            if(SyC_stSub == SYC_DRIVE)
            {
                if (stClthSensSig != FALSE)
                {
                    /* If Battery voltage is plausible to activate the Clutch Diagnosis */
                    if (Clth_bDiaEna != FALSE)
                    {

                        flgERT15 = SrvB_EdgeRising((bool)(T15_st != FALSE), &flgERT15Old);
						
						/**********************************************************************************/
                        /*                       Diagnosis of Clutch Max Error                            */
                        /**********************************************************************************/
                        /* Check condition for Interlock timer start */
                        stMaxErrCond = (!(stVal || stDioVal) && (stAutoStrtCond));
						
						/**********************************************************************************/
                        /* start of code for the checking of ILK plausibilisation                         */
                        /**********************************************************************************/

                        /* Check if timer has stopped */
                        if ( SrvB_TestSWTmrS16(&tmrILKPlaus) )
                        {
                            if ( (stMaxErrCond != FALSE) && (Clth_stNoILKPlaus == FALSE) )
                            {
                                /* Start the timer */
                                SrvB_StartSWTmrS16(&tmrILKPlaus);
                            }
                        }
                        else  /* If the timer is running */
                        {
                            if (stMaxErrCond == FALSE)
                            {
                                /* If the condition for timer start doesnot exist, then stop the timer */
                                SrvB_StopSWTmrS16(&tmrILKPlaus);
                            }
                            else
                            {
                                /* Check if the timer has elapsed for Clth_tiErrILK_C time */
                                if ( SrvB_DiffSWTmrS16(&tmrILKPlaus) >= Clth_tiErrILK_C )
                                {
                                    SrvB_StopSWTmrS16(&tmrILKPlaus);

                                    /* Set interlock plausibility status */
                                    Clth_stNoILKPlaus = TRUE;
                                }
                            }
                        }
						
                        if (stMaxErrCond == FALSE)
                        {
                            /* Clear the interlock plausibility status if the condition doesnot exist */
                            Clth_stNoILKPlaus = FALSE;
                        }
                        /**********************************************************************************/
                        /*   End of Code for the checking of ILK plausibilisation                         */
                        /**********************************************************************************/

                        /* Check for the activation of EPB diagnosis */
                        if ( SrvB_GetBit(Clth_stDiag, CLTH_STDIAG_EPB_BP) != FALSE )
                        {
                            /* Check the validity of the clutch signal */
                            stMaxErr = (bool)(   (Clth_stEPBSigVld != FALSE)
                                              && (Com_rClthPos < Clth_rEPBThresNoPrsd_C)
                                              && (stMaxErrCond != FALSE));
                        }
                        else
                        {
                            stMaxErr = (bool)(stMaxErrCond != FALSE);
                        }

                        /* Check for the activation of EPB diagnosis and Interlock SCG diagnosis */
                        if ( (SrvB_GetBit(Clth_stDiag, CLTH_STDIAG_EPB_BP) != FALSE) &&
                             (SrvB_GetBit(Clth_stDiag, CLTH_STDIAG_EPBILK_BP) != FALSE) )
                        {
                            /* Check for the EPB signal validity */
                            stMaxErr = (bool) ( stMaxErr
                                               || ((stVal != FALSE)
                                               && (stAutoStrtCond != FALSE)
                                               && (Clth_stEPBSigVld != FALSE)
                                               && (Com_rClthPos > Clth_rEPBThresClth_C)
                                               && (Com_rClthPos < Clth_rEPBThresILKPsbl_C)) );
                        }
						if(flgERT15 != FALSE)
						{
							SrvB_StopSWTmrS16(&tmrClthMaxErrEPB);
						}
						else
						{   /* do nothing */
						}
						/* debounce the error */
						if ( SrvB_TestSWTmrS16(&tmrClthMaxErrEPB) != FALSE )
						{
							if ( stMaxErr != FALSE )
							{
								SrvB_StartSWTmrS16(&tmrClthMaxErrEPB);
							}
							else
							{   /* do nothing */
							}
						}
						else
						{
							if ( stMaxErr != FALSE )
							{
								if (SrvB_DiffSWTmrS16(&tmrClthMaxErrEPB) >= Clth_tiClthMaxEPB_C)
								{
									/* stop timer */
									SrvB_StopSWTmrS16(&tmrClthMaxErrEPB);
									/* set marker for Test perform signal */
									flgClthMaxErr = TRUE;
									/* healing only allowed after T15 reset */
									
								} 
							}
							else
							{   /* stop timer */
								SrvB_StopSWTmrS16(&tmrClthMaxErrEPB);
							}
						}
						if(stMaxErr == FALSE)
						{
							flgClthMaxErr = FALSE;
						}
					    /* End of Implementation of TurnOnDelay for ClthMaxErr */

					    /* check rising edge of Test_iO (Clth_stTstPrfm) */
                        flgTstPrfmER = SrvB_EdgeRising((bool)(Clth_stTstPrfm != FALSE), &flgERTstPrfmOld);
                        /* evaluate state of RSFF */
                        if((SrvB_RSFF((bool)(flgTstPrfmER), (bool)(flgClthMaxErr), &flgRSFFClthMaxErr)) != FALSE)
                        {
                            (void)DSM_DebRepCheck( DFC_ClthMax
                                 ,DSM_CHECK_RESULT_DEF
                                 ,0
                                 ,(uint32)DT
                                 );
                        }
                        else
                        {
                            (void)DSM_DebRepCheck( DFC_ClthMax
                                 ,DSM_CHECK_RESULT_OK
                                 ,0
                                 ,(uint32)DT
                                 );

                        }

                        /**********************************************************************************/
                        /*                       Diagnosis of Clutch Min Error                            */
                        /**********************************************************************************/
                        /* Check if the EPB diagnosis not activated */
                        if ( SrvB_GetBit(Clth_stDiag, CLTH_STDIAG_EPB_BP) == FALSE )
                        {   /* EPB dignosis not activated */
                            stT50Val = SrvB_GetBit(T50_st,0);
                            SrvX_DebounceSetparam(&Clth_DebAutoStrt,(sint32)0,(sint32)Clth_tiDebAutoStrtLoHi_C);
                            if (SrvB_GetBit(Clth_swtClthMin_CW,0) != FALSE )
                            {
                                /* if there is a try to start the car */
                                if(SrvB_EdgeRising(stT50Val, &stT50OldVal))
                                {
                                    /* If condition for Min error monitoring is set i.e. if clutch is pressed
                                    and if Clth_bAutoStrtEnaCond is false*/
                                    if ((stVal != FALSE) && (stAutoStrtCond == FALSE))
                                    {
                                         /* Increment the counter */
                                         ctCounterVal = SrvB_Counter8(&Clth_ctStrt);
                                    }
                                    else
                                    {   /* For MISRA */
                                    }
                                }
                                else
                                {   /* For MISRA */
                                }
                                if ((stVal != FALSE) && (stAutoStrtCond !=FALSE))
                                {
                                    /* debounce the Clth_bAutoStrtEnaCond enable signal */
                                    stDebVal = SrvX_Debounce( stAutoStrtCond
                                                       ,&Clth_DebAutoStrtState
                                                       ,&Clth_DebAutoStrt
                                                       ,DT
                                                     );
                                    /* If the debounced Clth_bAutoStrtEnaCond enable condition is true */
                                    if(stDebVal != FALSE)
                                    {
                                        /* reset the counter */
                                        Clth_ctStrt = 0;
                                        ctCounterVal = 0;
                                        flgClthMinErr = FALSE;
                                    }
                                }
                                else
                                {   /* Reset the state of debounce */
                                    SrvX_DebounceInit(&Clth_DebAutoStrtState,
                                                     0,0
                                                     );
                                }

                                if((ctCounterVal >= Clth_ctLim_C) != FALSE)
                                {
                                    flgClthMinErr = TRUE;
                                    /* error found - no healing till T15 reset */
                                }
                                else
                                {   /* do nothing */
                                }
                            }
                            else
                            {
                                Clth_ctStrt = 0;
                                /* diagnosis is not switched active -> no error */
                                flgClthMinErr = FALSE;
                                /* enabled healing */
                            }

                            /* Write the value of the counter to the EEPROM RAM mirror */
                            (void)Eep_WriteRam(EEP_CLTHAUTOSTRT_CTSTRT_U8, &Clth_ctStrt);
                        }
                        else
                        {   /* EPB diagnosis is activated */
                            if((SrvB_GetBit(Clth_swtClthMin_CW,1) != FALSE ))
                            {
                                flgClthMinErrEPBRaw = ((stVal != FALSE)
                                             && (!bStmLck)
                                             && (Com_rClthPos >= Clth_rEPBThresILK_C)
                                             && (Clth_stEPBSigVld != FALSE));

                                /* Implementation of TurnOnDelay for ClthMinErr */
                                /* init TurnOnDelay on T15 reset */
                                if(flgERT15 != FALSE)
                                {
                                    SrvB_StopSWTmrS16(&tmrClthMinErrEPB);
                                }
                                else
                                {   /* do nothing */
                                }
                                /* debounce the error */
                                if ( SrvB_TestSWTmrS16(&tmrClthMinErrEPB) != FALSE )
                                {
                                    if ( flgClthMinErrEPBRaw != FALSE )
                                    {
                                        SrvB_StartSWTmrS16(&tmrClthMinErrEPB);
                                    }
                                    else
                                    {   /* do nothing */
                                    }
                                }
                                else
                                {
                                    if ( flgClthMinErrEPBRaw != FALSE )
                                    {
                                        if (SrvB_DiffSWTmrS16(&tmrClthMinErrEPB) >= Clth_tiClthMinEPB_C)
                                        {
                                            /* stop timer */
                                            SrvB_StopSWTmrS16(&tmrClthMinErrEPB);
                                            /* set marker for Test perform signal */
                                            flgClthMinErr = TRUE;
                                        }
                                    }
                                    else
                                    {   /* stop timer */
										SrvB_StopSWTmrS16(&tmrClthMinErrEPB);
                                    }
                                }
                                if(flgClthMinErrEPBRaw == FALSE)
                                {
                                    flgClthMinErr = FALSE;
                                }
                                /* End of Implementation of TurnOnDelay for ClthMinErr */
                            }
                            else
                            {   /* diagnosis is not switched active -> no error */
                                flgClthMinErr = FALSE;
                            }
                        }
                        /* computation of edge rising for Clth_StTstPrfm done in DFC_ClthMax calc */
                        /* evaluate state of RSFF */
                        if(SrvB_RSFF((bool)(flgTstPrfmER != FALSE),
                               (bool)(flgClthMinErr),
                               &flgRSFFClthMinErr) != FALSE)
                        {
                            (void)DSM_DebRepCheck( DFC_ClthMin
                                 ,DSM_CHECK_RESULT_DEF
                                 ,0
                                 ,(uint32)DT
                                 );
                        }
                        else
                        {
                            (void)DSM_DebRepCheck( DFC_ClthMin
                                 ,DSM_CHECK_RESULT_OK
                                 ,0
                                 ,(uint32)DT
                                 );

                        }
                    }
                    else
                    {   /* Freeze the status of DFCs */
                    }
                }

                /* if monitoring conditions for MT is not satisfied, reset debounce flags of the DFCs */
                else
                {
                    (void)DSM_ResetDebounce(DFC_ClthMax);
                    (void)DSM_ResetDebounce(DFC_ClthMin);
                }

                /* update the static variable with the current value of T50_st */
                stT50OldVal =  stT50Val;
            }
        }
        else
        {
            (void)DSM_ResetDebRep(DFC_ClthMax, DSM_CHECK_RESULT_OK, (DSM_ATTR_NON_AUTO | DSM_ATTR_TESTED));
            (void)DSM_ResetDebRep(DFC_ClthMin, DSM_CHECK_RESULT_OK, (DSM_ATTR_NON_AUTO | DSM_ATTR_TESTED));
        }
		/* if the condition for diagnosis is not fulfilled */
		if(!(!ext_start && (SyC_stSub == SYC_DRIVE) && (stClthSensSig != FALSE) && (Clth_bDiaEna != FALSE)))
		{  /* stop ILK- DFC_ClthMax- and DFC_ClthMin delay timers */
            SrvB_StopSWTmrS16(&tmrILKPlaus);
            SrvB_StopSWTmrS16(&tmrClthMaxErrEPB);
			SrvB_StopSWTmrS16(&tmrClthMinErrEPB);
			/* if the condition for debouncing for Clth_ctStrt reset (DFC_ClthMin, not EPB path) is not fulfilled */
			if(!((SrvB_GetBit(Clth_stDiag, CLTH_STDIAG_EPB_BP) == FALSE) && (SrvB_GetBit(Clth_swtClthMin_CW,0) != FALSE)))
            {   /* Reset the state of debounce */
                SrvX_DebounceInit(&Clth_DebAutoStrtState,0,0);
            }
		}
    }

    /* Else - Any Automatic Shift Transmission is selected */
    else
    {
        /*update the status of Com error */
        stClthComSig =  DSM_GetDscPermission(FId_ClthComPNSig);

        if ( (stClthComSig) && (stClthPNSig) )
        {
            stAutoStrtVal = (stVal && stAutoStrtCond);
            bMnlStrtRls = FALSE;
        }
        else
        {
            if ( (!stClthComSig) && (!stClthPNSig) )
            {
                stAutoStrtVal = FALSE;
                bMnlStrtRls = FALSE;
            }
            else
            {
                temp = TRUE;
            }
        }

        if ( temp != FALSE )
        {
            /*Error in Gbs_stPNPos*/

            stGearLvr = (uint8)((Gbx_stGearLvr == GBX_GEARLVR_PN) || (!stClthComSig));

            if ( stGearLvr && stClthPNSig )
            {
                stAutoStrtVal = stAutoStrtCond;
                bMnlStrtRls = FALSE;
            }
            else
            {
                /*Error in InterLock*/
                if ( !stClthPNSig )
                {
                    if ( (stClthComSig) || (!(Gbx_stGearLvr == GBX_GEARLVR_PN)) )
                    {
                        stAutoStrtVal = FALSE;
                        bMnlStrtRls = stVal;
                    }
                    else
                    {
                        stAutoStrtVal = FALSE;
                        bMnlStrtRls = FALSE;
                    }
                }
                else
                {
                    /* For MISRA */
                }
            }
        }

        /*update the autostrt bit*/
        SrvB_PutBit(Clth_st,CLTH_ST_AUTOSTRT_BP,stAutoStrtVal);

        /*update the Clth_bMnlStrtRls message */
        Clth_bMnlStrtRls = bMnlStrtRls;

        stClthComErr = (uint8)((!stClthComSig) || (Gbx_stGearLvr == GBX_GEARLVR_PN));
        /* If condition for Error monitioring for AT is set */
        ext_start = (SrvB_GetBit(StrtCtl_stStA, EXT_START));
        if ((stClthComErr == FALSE) && (!(ext_start)))
        {
            /* Check for the Battery voltage threshold to activate the Clutch diagnosis */
            if (Clth_bDiaEna != FALSE)
            {
                /* If condition for Loc error monitoring is set */
                if (stVal == FALSE)
                {
                    /* Check for local Signal Error */
                    stLocErr = ((stAutoStrtCond != FALSE)? TRUE: FALSE);

                    (void)DSM_DebRepCheck( DFC_ClthPNSigLoc
                                   ,( (stLocErr!=FALSE)? DSM_CHECK_RESULT_DEF: DSM_CHECK_RESULT_OK )
                                   , 0
                                   , (uint32)DT
                                   );
                }
                else
                {
                    /* For MISRA */
                }

                bErrMon = (bool)((Clth_swtDiagGbx_C != FALSE)? (Gbx_stGearLvr != GBX_GEARLVR_N): TRUE);

                /* Condition for Npl error monitoring is set  if(Clth_bStmLck == TRUE) */
                if (bErrMon)
                {
                    if(stVal != FALSE)
                    {
                        /* Check for NPl Error in case of AT */
                        stNplErr = ((bStmLck == FALSE)? TRUE: FALSE);

                        (void)DSM_DebRepCheck( DFC_ClthPNSigNpl
                                       ,( (stNplErr!=FALSE)? DSM_CHECK_RESULT_DEF : DSM_CHECK_RESULT_OK )
                                       , 0
                                       , (uint32)DT
                                       );
                    }
                    else
                    {
                        /* For MISRA */
                    }
                }

                else
                {
                    (void)DSM_ResetDebounce(DFC_ClthPNSigNpl);
                }
            }
            else
            {
                /* Freeze the status of DFCs */
            }
        }

        /*if monitoring conditions for AT is not satisfied, reset debounce for the DFCs*/
        else
        {
            (void)DSM_ResetDebounce(DFC_ClthPNSigLoc);
            (void)DSM_ResetDebounce(DFC_ClthPNSigNpl);
        }

    }
    /* END - Any Automatic Shift Transmission is selected */
}

#endif    /* End of _CLTH_VDAUTOSTRT_INL_H */

#endif    /* End of TRA_INTERLOCK_SY */
