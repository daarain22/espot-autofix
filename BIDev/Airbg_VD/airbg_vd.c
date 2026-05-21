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

#define _AIRBG_VD_C      /* Used by own header to determine that it is included by its owner.    */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
/* global types */
#include "common.h"
#include "airbg_vd_inf.h"
#include "airbg_vd_priv.h"

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
Airbg_DeclInt_VDVar_m    /* Macro for Interface declarations of virtual device variant */
#if(HEVTYP_SY > 0 )
static SrvX_DebounceState_t stAirbgCrshIntstyDisbl;   /* Debounce struct for Electric motor Shutoff */
static SrvX_DebounceState_t EmgcyShOffCrashDisbl;     /* Debounce struct for Electric motor Shutoff */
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

__PRAGMA_USE__vehdev__20ms__RAM__x8__START
static bool s_stAirbEna;  /* Static variable to enable/disable AIRBAG DE */
__PRAGMA_USE__vehdev__20ms__RAM__x8__END


/**
 ***************************************************************************************************
 * Airbg_VD_Proc_Ini.
 *
 * This process Output the Airbag Sensor value for Crash detection information.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__vehdev__LowSpeed__START

void Airbg_VD_Proc_Ini(void)
{
    /* Check if function coding is enabled for Airbag */
    if(SrvB_GetBit(BasSvrAppl_stFCodPresent,BASSVRAPPL_STPOS_AIRBG1_BP))
    {
        /* Enable or disable Airbag DE based on function coding */
        s_stAirbEna = BasSvrAppl_swtFCodAIRBG1;
    }
    else
    {
        /* Enable or disable Airbag DE based on application */
        s_stAirbEna = Airbg_stAirbgEna_C;
    }
    /* initialise the Airbag message */
    Airbg_st = Airbg_DDInit_m();

    /* Call the variant initiallisation function */
    AirBg_DDVar_Ini();

    /* If airbag is deactivated, mark all the DFCs as tested */
    if(s_stAirbEna == FALSE)
    {
        DSM_RepCheck( DFC_AirbgCrCtlDisbl,
                      DSM_FAULT_PERCENT_00,
                      DSM_TST_READY,
                      DSM_DEBOUNCE_PERCENT_00,
                      0
                    );

        DSM_RepCheck( DFC_AirbgFCO,
                      DSM_FAULT_PERCENT_00,
                      DSM_TST_READY,
                      DSM_DEBOUNCE_PERCENT_00,
                      0
                    );

        DSM_RepCheck( DFC_Airbg,
                      DSM_FAULT_PERCENT_00,
                      DSM_TST_READY,
                      DSM_DEBOUNCE_PERCENT_00,
                      0
                    );
        DSM_RepCheck( DFC_AirbgWrngCod,
                      DSM_FAULT_PERCENT_00,
                      DSM_TST_READY,
                      DSM_DEBOUNCE_PERCENT_00,
                      0
                    );

        /* compiler switch to select Hybrid electrical vehicle */
        #if(HEVTYP_SY > 0 )
        DSM_RepCheck( DFC_AirbgCrshHybrid,
                      DSM_FAULT_PERCENT_00,
                      DSM_TST_READY,
                      DSM_DEBOUNCE_PERCENT_00,
                      0
                    );
        DSM_RepCheck( DFC_AirbgDeactvHV,
                      DSM_FAULT_PERCENT_00,
                      DSM_TST_READY,
                      DSM_DEBOUNCE_PERCENT_00,
                      0
                    );
        #endif

    }
    /* Initialise debounce structure */
    SrvX_DebounceInit(&stEngStopRecg, FALSE, FALSE);
    /* compiler switch to select Hybrid electrical vehicle */
    #if(HEVTYP_SY > 0 )
    /* Initialise debounce structure */
    SrvX_DebounceInit(&stAirbgCrshIntstyDisbl, FALSE, FALSE);
    SrvX_DebounceInit(&EmgcyShOffCrashDisbl, FALSE, FALSE);
    #endif

    if ((Eep_ReadBlockStatus(EEP_AIRBG) & EEP_STAT_INI_ORGVAL_MSK) > 0)
    {
        /* Read the standing engine status detected in the last driving cycle from EEPROM */
        (void)Eep_ReadRam(EEP_AIRBG_STENGZRDET_U8, &s_stAirbEngZrDetn);
        /* Read the sure-crash detected status in the last driving cycle from the EEPROM */
        (void)Eep_ReadRam(EEP_AIRBG_STCRSHINFO_U8, &s_stAirbCrashInfoEep);
        /* Read the FCM reporting status in the last driving cycle from the EEPROM */
        (void)Eep_ReadRam(EEP_AIRBG_STFCMREP_U8, &s_stAirbFcmRprtEep);
    }
    else
    {
       /* For reading errors from the EEPROM, the substitute value FALSE is provided */
        s_stAirbEngZrDetn = FALSE ;
        s_stAirbCrashInfoEep = FALSE ;
        s_stAirbFcmRprtEep = FALSE ;
    }

    /* static variable initialisation */
    s_stAirbEngZrDetnOld = s_stAirbEngZrDetn;    /* initialise Old standing engine status with EEPROM data */
    s_stAirbEngStrtDet  = FALSE;         /* initialise engine start detected status */

    /* initialise crash information message with the value from EEP */
    s_stAirbCrashInfo     = s_stAirbCrashInfoEep;
    s_stAirbEepSt_u8  = NORMAL_DRIVE;
    s_stAirbEepOrdAbortCnt_u16  = 0;

    /* initialise FCM reporting status with the value from EEP */
    s_stAirbFcmRprt          = s_stAirbFcmRprtEep;
    s_stAirbEepStFcm_u8  = NORMAL_DRIVE;
    s_stEepOrdAbortCntFCM_u16  = 0;

    /* Update the measurment points */
    Airbg_stEngZrDetEEP_mp = s_stAirbEngZrDetn;
    Airbg_stCrshInfoEEP_mp = s_stAirbCrashInfoEep;
    Airbg_stFCMRepEEP_mp   = s_stAirbFcmRprtEep;

    if(s_stAirbEna != FALSE)
    {
        if (s_stAirbCrashInfo != FALSE)
        {
            /* Set the initial error status for Fuel Cutoff if a sure-crash was detected(eeprom) */
            DSM_RepCheck( DFC_AirbgFCO,
                          DSM_FAULT_PERCENT_100,
                          DSM_TST_READY,
                          DSM_DEBOUNCE_PERCENT_100,
                          0
                        );
        }
        if (s_stAirbFcmRprt != FALSE)
        {
            /* Set the initial error status for FCM-DFC if sure-crash was detected(eeprom) */
            DSM_RepCheck( DFC_Airbg,
                          DSM_FAULT_PERCENT_100,
                          DSM_TST_READY,
                          DSM_DEBOUNCE_PERCENT_100,
                          0
                        );
        }
        Airbg_stAirbgDetEna_mp = s_stAirbEna;
    }
    /* Initialization  of turn off delay timer to maximum delay, so that error is not reported in DFC_AirbgCrCtlDisbl for TL15 off/on */
    tiCrCtlDisblDebOk = MAXSINT32;
}

__PRAGMA_USE__CODE__vehdev__LowSpeed__END

/**
 ***************************************************************************************************
 * Airbg_VD_Proc
 *
 * This process performs the following actions
 *           -- Output the crash detection information
 *              The Crash information is bit coded in the message Com_stAirBg.
 *              Com_stAirBg.0 = Front Crash
 *              Com_stAirBg.1 = Rear Crash
 *              Com_stAirBg.2 = Driver Side Crash
 *              Com_stAirBg.3 = Passeneger Side Crash
 *              Com_stAirBg.4 = Rollover
 *              Com_stAirBg.5 = Actuator Test Active
 *
 *              The Crash Intensity, Com_stCrashIntsty can take the value, 1, 2 and 4.
 *
 *              1 = seatbelt tensioner threshold exeeded (no reaction in engine ECU)
 *              2 = emergency call activated (CrCtl shutoff)
 *              4 = RDW threshold active  (fuel shutoff)
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__vehdev__NormalSpeed__START

void Airbg_VD_Proc(void)
{
    uint8 stAirbg;           /* interface variable for Airbg_st                                   */
    bool  stCrshDet;         /* Sure-crash information, from the crash-detection logic            */
    Airbg_DeclLoc_VDVar_m    /* Macro for Local declarations of virtual device variant            */
    #if(HEVTYP_SY > 0 )
    bool EmgcyShOffCrash;    /* Local Variable for Cruise Control shutoff                         */
    bool stAirbgCrshIntsty;  /* Local Variable for Cruise Control shutoff                         */
	bool _flgShoffEna;       /* status used for FId_AirbgFrmErr                  			  	  */ 
	bool _flgHybEna;		 /* status used for FId_AirbgFrm2Err     						  	  */ 
	bool _flgHVDeactvEna;	 /* status used for FId_AirbgCrashHVFrm                 		  	  */ 
	bool _stCrCtlDi;		 /* status used for Airbag Crctl disable                          	  */ 
	bool _stCrCtlHyb;		 /* status used for Airbg_flgAirbgCrshHybrid                       	  */ 
	bool _stCrCtlHV;		 /* status used for Airbg_flgAirbgDeactvHV                     	      */ 
	bool _stCrCtlShOff;      /* status used for DFC_AIrbgCrCtlDisbl                            	  */
    #endif
	uint8 stRetEep_u8;           /* Return status of EEP_Write function */
    uint8 stRetEepFCM_u8;        /* Return status of EEP_Write function */
	
	if (Airbg_flgClr)
    {
    /* Re-Initialise the Crash-detected information - to be stored in EEPROM */
    s_stAirbCrashInfoEep  = FALSE;
    /* Avoid Multiple Write orders */
    if (s_stAirbCrashInfo != FALSE)
    {
        /* Avoid Multiple Write orders */
        s_stAirbCrashInfo     = FALSE;
        /* Clear the content of the EEPROM */
        stRetEep_u8 = Eep_Write(EEP_AIRBG_STCRSHINFO_U8, &s_stAirbCrashInfoEep, &s_stAirbEepOrd_u8);
        /* Check if this order is accepted by interpreting and update state machine */
        if (stRetEep_u8 == EEP_WRITE_I_ACCEPTED)
        {
            s_stAirbEepSt_u8 = WAIT_EEP_ORDER;
        }
        else
        {
            s_stAirbEepSt_u8 = PLACE_EEP_ORDER;
        }
    }
    else
    {
        /* No Code */
    }
    /* Re-Initialise the FCM reporting status information */
    s_stAirbFcmRprtEep  = FALSE;
    /* Avoid Multiple Write orders */
    if (s_stAirbFcmRprt != FALSE)
    {
        /* Avoid Multiple Write orders */
        s_stAirbFcmRprt     = FALSE;
        /* Clear the content of the EEPROM */
        stRetEepFCM_u8 = Eep_Write(EEP_AIRBG_STFCMREP_U8, &s_stAirbFcmRprtEep, &s_stAirbEepOrdFcm_u8);
        /* Check if this order is accepted by interpreting and update state machine */
        if (stRetEepFCM_u8 == EEP_WRITE_I_ACCEPTED)
        {
            s_stAirbEepStFcm_u8 = WAIT_EEP_ORDER;
        }
        else
        {
            s_stAirbEepStFcm_u8 = PLACE_EEP_ORDER;
        }
    }
    else
    {
        /* No Code */
    }
    /* update the no-crash information */
    Airbg_st = AIRBG_NO_CRASH_BMSK;
    /* Update the measurment points */
    Airbg_stCrshDet_mp     = FALSE;
    Airbg_stCrshSus_mp     = FALSE;
    Airbg_stCrshInfoEEP_mp = FALSE;
    Airbg_stFCMRepEEP_mp   = FALSE;

    /* Re-Initialise debounce structure */
    SrvX_DebounceInit(&stAirbgCrshDet, FALSE, FALSE);
    SrvX_DebounceInit(&stAirbgCrCtlDisbl, FALSE, FALSE);
	
	Airbg_flgClr = FALSE;
	
    }

    /* Check if airbag is activated */
    if(s_stAirbEna != FALSE)
    {
        stAirbg = Airbg_st;      /* Update the local variable with the message value       */

        /* Crash Information (Com_stAirBg) is read from COM via DD  */
        stAirbgCom = Airbg_DDGet_st();

        /* Sure-crash info based on Crash Intensity Info(Com_stCrshIntsty) read from COM via DD */
        stCrshDet = Airbg_DDGet_stCrshDet(&stAirbg);

        /* Bits 0-4 of the message Airbg_st are assigned with Bits 0-4 of the message Com_stAirBg*/

        /* The Front Crash Status, Airbg_st.0 is updated with Com_stAirBg.0 */
        SrvB_PutBit(stAirbg,AIRBG_FRNT_CRSH,SrvB_GetBit(stAirbgCom,COM_STAIRBG_FRT_CRSH));

        /* The rear Crash Status, Airbg_st.1 is updated with Com_stAirBg.1  */
        SrvB_PutBit(stAirbg,AIRBG_REAR_CRSH,SrvB_GetBit(stAirbgCom,COM_STAIRBG_RR_CRSH));

        /* The driver Side Crash Status, Airbg_st.2 is updated with Com_stAirBg.2  */
        SrvB_PutBit(stAirbg,AIRBG_DRVRSIDE_CRSH,SrvB_GetBit(stAirbgCom,COM_STAIRBG_DRVSIDE_CRSH));

        /* The Passenger Side Crash Status, Airbg_st.3 is updated with Com_stAirBg.3  */
        SrvB_PutBit(stAirbg, AIRBG_PASSGRSIDE_CRSH,
                             SrvB_GetBit(stAirbgCom,COM_STAIRBG_PASSGRSIDE_CRSH));

        /* The Rollover Status, Airbg_st.4 is updated with Com_stAirBg.4  */
        SrvB_PutBit(stAirbg,AIRBG_ROLLOVR_BAR,SrvB_GetBit(stAirbgCom,COM_STAIRBG_ROLLOVR));

        /* Macro for Error Monitoring */
        Airbg_VDErrMon
        /* compiler switch to select Hybrid electrical vehicle */
        #if(HEVTYP_SY > 0 )
        /* Macro for Electric Motor Shutoff Request */
        Airbg_VCrshHybridDisblMon
        /* Macro for deactive HV system */
        Airbg_DeactvHVMon
        #endif
		
		#if(HEVTYP_SY>0)
		
		_flgShoffEna = DSM_GetDscPermission(FId_AirbgFrmErr);
		
		_flgHybEna = DSM_GetDscPermission(FId_AirbgFrmErr) || DSM_GetDscPermission(FId_AirbgFrm2Err) ; 
		
		_flgHVDeactvEna = DSM_GetDscPermission(FId_AirbgChrshHVFrm) ;
		
		_stCrCtlDi = (_flgShoffEna) ? stCrCtl : FALSE;
		
		_stCrCtlHyb = (_flgHybEna) ?  Airbg_flgAirbgCrshHyb : FALSE;
		
		_stCrCtlHV  = (_flgHVDeactvEna) ? Airbg_flgAirbgDeactvHV: FALSE;
		
		 
		if(_flgShoffEna || _flgHybEna || _flgHVDeactvEna)
		{
			_stCrCtlShOff = _stCrCtlDi || _stCrCtlHyb || _stCrCtlHV ;      
			
			(void)DSM_DebRepCheck(DFC_AirbgCrCtlDisbl                                                      
                   ,((_stCrCtlShOff) ? DSM_FAULT_PERCENT_100 : DSM_FAULT_PERCENT_00 )                    
                   ,0                                                                              
                   ,(uint32)DT                                                                     
                   );
		}
		else
		{
			/* do nothing*/
		}
		#else
		if(DSM_GetDscPermission(FId_AirbgFrmErr))                                                          
		{                                                                                                  
			/*             Cruise Control Logic is active if actuator test is Active/Inactive                */
			/* The Cruise Control shutoff condition when Actuator test is active/inactive, is reported to*/
			/*     DSM through DFC_AirbgCrCtlDisbl, if Crash intensity (Com_stCrshIntsty) > 1 */            
			(void)DSM_DebRepCheck(DFC_AirbgCrCtlDisbl                                                      
                   ,((stCrCtl) ? DSM_FAULT_PERCENT_100 : DSM_FAULT_PERCENT_00 )                    
                   ,0                                                                              
                   ,(uint32)DT                                                                     
                   );                                                                              
		}
		else
		{
			/* do nothing*/
		}
		#endif
        /* The bit number 6 of the variable stAirbg is assigned with the flag status s_stAirbCrashInfo */
        SrvB_PutBit(stAirbg,AIRBG_FCO_ENBL,s_stAirbCrashInfo);

        /* Udpate the Fault reporting Status (EEPROM value of last driving cycle Or Current driving
           cycle value ) */
        Airbg_stFCMRep_mp   = s_stAirbFcmRprt;

        /* update the crash detection message */
        Airbg_st = stAirbg;
    }
    else
    {
        if (Airbg_bFrmRx != FALSE)
        {
            s_stAirbEna = 1;
            DSM_RepCheck( DFC_AirbgWrngCod,
                          DSM_FAULT_PERCENT_100,
                          DSM_TST_READY,
                          DSM_DEBOUNCE_PERCENT_100,
                          0
                        );
        }
        Airbg_stAirbgDetEna_mp = s_stAirbEna;
        Airbg_st = AIRBG_NO_CRASH_BMSK;
    }
}

__PRAGMA_USE__CODE__vehdev__NormalSpeed__END

/**
 ***************************************************************************************************
 * Airbg_VD_Proc_DSM_Clear.
 *
 * Airbag clear fault entry process.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__vehdev__LowSpeed__START

void Airbg_VD_Proc_DSM_Clear(void)
{
  /* DSM Clear */
    Airbg_flgClr = TRUE;
}

__PRAGMA_USE__CODE__vehdev__LowSpeed__END
