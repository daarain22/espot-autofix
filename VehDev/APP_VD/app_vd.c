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
#ifndef _COMMON_H
#include "common.h"
#endif


#ifndef _APP_VD_INF_H
#include "app_vd_inf.h"
#endif


#ifndef APP_ENAADDLPSDPNT_SC
#error >>>> 'APP_ENAADDLPSDPNT_SC' undefined!
#endif




/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
#if (APP_MOVDET_SY != FALSE)


/* MovDet */
/* MISRA RULE 8.8 VIOLATION: external linkage but is being defined without any previous declaration */
MEMLAY_USE_ENVRAM(sint16, uMovDetThres2);



#endif

__PRAGMA_USE__vehdev__10ms__RAM__x8__START     /* Start Macro for resource optimisation          */
/* Counter value of APP Signal Drift Error */
static uint8 cntSigDrftDia;
/* High Impedance Signal 1 Detection State in Previous Driving Cycle */
static uint8 stHiImpdSig1DetPrev;
/* High Impedance Signal 2 Detection State in Previous Driving Cycle */
static uint8 stHiImpdSig2DetPrev;
/* High Impedance Signal 1 Detection Status*/
static uint8 stHiImpdSig1Det;
/* High Impedance Signal 2 Detection Status*/
static uint8 stHiImpdSig2Det;
/* Previous Status Value of Drift After Run Error Condition*/
static uint8 stDrftAftRunErrOld;
/* Previous Status Value of Drift After Run Ok Condition*/
static uint8 stDrftAftRunOkOld;
/* Flip Flop Status caused by High Impedance Raw 1 Input*/
static bool stHiImpdRaw1LimDebSet;
/* Flip Flop Status caused by High Impedance Raw 2 Input*/
static bool stHiImpdRaw2LimDebSet;
/*Flag used for DSM Clear */
static bool APP_flgClr;
__PRAGMA_USE__vehdev__10ms__RAM__x8__END       /* End  Macro for resource optimisation           */



#if (APP_MOVDET_SY != FALSE)

__PRAGMA_USE__vehdev__10ms__RAM__x32__START     /* Start Macro for resource optimisation          */
/* MovDet */
static sint32 stRaw2FltPT1;

__PRAGMA_USE__vehdev__10ms__RAM__x32__END       /* End  Macro for resource optimisation           */
#endif




/*
 ***************************************************************************************************
 * Initpart of APP - APP_VD_Proc
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__vehdev__NormalSpeed__START          /*Start  Macro for resource optimisation */
void APP_VD_Proc_Ini(void)
{
    /* Status of DFC_APPDiaDrft*/
    DSM_SFCType stDFCDiaDrft;
    /* Read status of EEPROM-Block */
    uint16  stEepBlock_u16;
    /* Local variable to store APP Drift Diagonastic status during After Run */
    uint8 stDiaDrftAftRun;
    /* Error Status of DFC_APPDiaDrft */
    uint stResDiaDrft;
    /* Status of current Diagnosis Drift Result */
    bool stCurResDiaDrft;

    /* initialisation of messages with status Diagonastic OFF */
    stDiaDrftAftRun = APP_DIADRFT_OFF;

    /* read the status of the EEPROM block NSCLdData */
    stEepBlock_u16 = (Eep_ReadBlockStatus(EEP_APP) & EEP_STAT_INI_ORGVAL_MSK);


    /* read counter value from EEPROM and store the value in a static variable*/
    if((EEP_READRAM_I_SUCCEEDED == Eep_ReadRam(EEP_APP_DIADRFT_U8, &cntSigDrftDia))
        && (stEepBlock_u16 != FALSE))
    {
        /* set the status message to ON */
        stDiaDrftAftRun = APP_DIADRFT_ON;

        /* If reporting of error is not disabled */
        if(APP_cntDebMax_C != MAXUINT8)
        {
            /*compare the deb counter with EEPROM val and set the dfc accordingly */
            if(cntSigDrftDia >= APP_cntDebMax_C)
            {
                /*set the current test result as true */
                stCurResDiaDrft = TRUE;
            }
            else
            {
                /*set the current test result as false */
                stCurResDiaDrft = FALSE;
            }

            /* report the error status */
            /* MISRA RULE 86 VIOLATION: the return value of DSM_DebRepCheck is not used  */
            DSM_DebRepCheck(DFC_APPDiaDrft, /* update status of fault check/debouncing*/
                           (stCurResDiaDrft) ? DSM_FAULT_PERCENT_100 : DSM_FAULT_PERCENT_00,
                           0,(uint32) DT);
        }
        else
        {
            /* Setting tested status of DFC and clearing the fault bits*/
            DSM_RepCheck( DFC_APPDiaDrft, 0, 1, 0, 0 );
        }
    }
    else
    {
        /* to get the status of the DFC */
        stDFCDiaDrft = DSM_GetCheckStatus(DFC_APPDiaDrft);

        stResDiaDrft = DSM_GetSFCErr(stDFCDiaDrft);

        /* Setting tested status of DFC and clearing the fault bits*/
        DSM_RepCheck( DFC_APPDiaDrft, stResDiaDrft, 1, 0, 0 );
    }

    /* update message with local variable*/
    APP_stDiaDrftAftRun = stDiaDrftAftRun;

    /* read counter value from EEPROM and store the value in a static variable*/
    if((EEP_READRAM_I_SUCCEEDED == Eep_ReadRam(EEP_APP_HIIMPDSIG1DET_U8, &stHiImpdSig1DetPrev)) && (stEepBlock_u16 != FALSE))
    {
        APP_stHiImpdSig1Det = stHiImpdSig1DetPrev;
    }
    else
    {
        APP_stHiImpdSig1Det = 0;
    }

    /* read counter value from EEPROM and store the value in a static variable*/
    if((EEP_READRAM_I_SUCCEEDED == Eep_ReadRam(EEP_APP_HIIMPDSIG2DET_U8, &stHiImpdSig2DetPrev)) && (stEepBlock_u16 != FALSE))
    {
        APP_stHiImpdSig2Det = stHiImpdSig2DetPrev;
    }
    else
    {
        APP_stHiImpdSig2Det = 0;
    }

    /*Initialize the Static Variables */
    stHiImpdSig1Det = 0;
    stHiImpdSig2Det = 0;
    stDrftAftRunErrOld = 0;
    stDrftAftRunOkOld = 0;
    stHiImpdRaw1LimDebSet = FALSE;
    stHiImpdRaw2LimDebSet = FALSE;

    #if (APP_MOVDET_SY != FALSE)

    if (Eep_EnvRamInvld != 0)
    {
        uMovDetThres2 = APP_uRaw2SRCLow_C;
    }
    APP_uMovDetThres2_mp = uMovDetThres2;
    /* Initialise the PT1 state */
    SrvX_PT1SetState(&stRaw2FltPT1, APP_uRaw2SRCLow_C);

    #endif


    /*Initialize messages */

    /* Initialisation with 0 not necessary when memorytest is done during startup */
    /* because of missing concept in this state of development */
    /* messages are initialized to assure initvalues are correct */
    APP_r        = 0;
    APP_rUnFlt   = 0;
    App_stSigQlyAppRat = APP_QUALINIT;
    APP_drUnFlt  = 0;
    APP_stSigSrc = 0;
    APP_stKD     = 0;
    APP_uRaw1    = 0;
    APP_uRaw2    = 0;
    APP_stMstMinSel = FALSE;
    APP_stHiImpdSig1Def = FALSE;
    APP_stHiImpdSig2Def = FALSE;
    APP_rUnFltShtrp     = 0 ;
    APP_uRaw2unLimWoNTP = 0;
    APP_rOBDPID5A       = 0;

                        /* call of  inline Kickdown_Ini function
                                              ( Initialize messages for kickdown functionality ) */
    /* Initialization  of PostDrive Drift status message */
    APP_stLrnDrftXPostDrv = FALSE;
    APP_Kickdown_Ini();
                                                                  /*Initialisation for app switch*/
    Dio_Set( APP1HWTyp_O_D, APP_swtHWTyp_C );
    Dio_Set( APP2HWTyp_O_D, APP_swtHWTyp_C );

    /* Initialize DSQ status */
    DSM_RepSignalQuality(DSQ_stAPP,
                         DSM_QUAL_1
                        );
    DSM_RepSignalQuality(DSQ_stAPP1,
                         DSM_QUAL_1
                        );
    DSM_RepSignalQuality(DSQ_stAPP2,
                         DSM_QUAL_1
                        );

}
__PRAGMA_USE__CODE__vehdev__NormalSpeed__END             /* End  Macro for resource optimisation */


/*
 ***************************************************************************************************
 * Bodypart of APP - APP_VD_Proc
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
__PRAGMA_USE__vehdev__10ms__RAM__s32__START     /* Start Macro for resource optimisation          */

/* SW timer for Drift After Run Error Condition */
static SrvB_SWTmrS32 tmrDrftAftRunDef;
/* SW timer for Drift After Run OK Condition */
static SrvB_SWTmrS32 tmrDrftAftRunOk;

__PRAGMA_USE__vehdev__10ms__RAM__s32__END       /* End  Macro for resource optimisation           */


__PRAGMA_USE__vehdev__10ms__RAM__x32__START     /* Start Macro for resource optimisation          */

/* Static state for PT1-Filter */
static sint32 PT1StateAPP;
/* timer for  APP High Impedance SRC Check - 1 */
static sint32 tmrHiImpdSRC1Deb;
/* timer for APP High Impedance SRC Check  - 2  */
static sint32 tmrHiImpdSRC2Deb;
#if (APP_MOVDET_SY != FALSE)
/* MovDet */
static sint32 tmrMovDetLowIdl;
static sint32 tmrMovDet;
#endif
__PRAGMA_USE__vehdev__10ms__RAM__x32__END       /* End  Macro for resource optimisation           */


__PRAGMA_USE__vehdev__10ms__RAM__x16__START     /* Start Macro for resource optimisation          */

/* Static raw voltage for unjitter */
static sint16 uUnJit;
/* Static raw voltage for APP1 to freeze in case of temporary error */
static sint16 uRaw1Old;
/* Static raw voltage for APP2 to freeze in case of temporary error */
static sint16 uRaw2Old;
/* Static APP1 value to calculate filterparameter */
static sint16 rAPPFlt;
/* Static raw voltage for APP2 to freeze in case of NTP */
static sint16 uRaw2WoNTPOld;

__PRAGMA_USE__vehdev__10ms__RAM__x16__END       /* End  Macro for resource optimisation           */


__PRAGMA_USE__vehdev__10ms__RAM__x8__START     /* Start Macro for resource optimisation          */

/* state of  Flip Flop Output */
static bool  stShtrp;

#if (APP_MOVDET_SY != FALSE)
/* Movdet */
static bool stMovDetUp;
static bool stMovDetLowIdl;
static bool stMovDetThres1;
static bool stMovDetCntErr;
static bool stMovDetCntOk;
static bool stMovDetErr;
static uint8 ctMovDet;
#endif

__PRAGMA_USE__vehdev__10ms__RAM__x8__END       /* End  Macro for resource optimisation           */


__PRAGMA_USE__CODE__vehdev__NormalSpeed__START          /*Start  Macro for resource optimisation */
void APP_VD_Proc(void)
{
    /* Local value for PT1-filter-parameter*/
    sint32 tiFltPar;
    /* Local raw voltage for signal APP1 */
    sint16 uRaw1;
    /* Local raw voltage for signal APP2 */
    sint16 uRaw2;
    /* Local raw voltage for signal APP */
    sint16 uRaw;
    /* Local value for signal APP */
    sint16 rAPP;
    /* Local value for APP with substitute reaction */
    sint16 rAppChk;
    /* Local value for APP gradient  */
    sint16 drAPP;
    /* Local value for change in raw voltage for unjitter*/
    sint16 uDiffJit;
    /* local raw voltage value for unlimited APP2 without NTP */
    sint16 uRaw2unLimWoNTP;
    /* local copy of APP_rLinAPP_CUR for PID$5A calculation */
    sint16 rLinPID5A_CUR[5];
    /* local raw voltage value for unlimited minimum of APP1 and APP2 */
    sint16 uRawUnLimMin;
    /* Local state for signal source */
    uint8 stSigSrc;
    /* Local value for After Run Drift Error Condition */
    uint8 stDrftAftRunErr;
    /* Local value for After Run Drift Ok Condition */
    uint8 stDrftAftRunOk;
    /* Local value for After Run Drift Condition */
    uint8 stDrftAftRun;
    /* local variable to hold afterrun drift diagnosis start status */
    uint8 stDiaDrftAftRun;
    /* Local state for APP signalquality  */
    bool stAPP;
    /* Local state of Kickdown */
    bool stKD;
    /* Local state for APP from plausibility with brake  */
    bool stPla;
    /* Local State of Unlimited High Impedance Raw Value 1 */
    bool stHiImpdRaw1UnLim;
    /* Local State of Linited and Debounced High Impedance Raw Value 1 */
    bool stHiImpdRaw1LimDeb;
    /* Local State of Unlimited High Impedance Raw Value 2 */
    bool stHiImpdRaw2UnLim;
    /* Local State of Linited and Debounced High Impedance Raw Value 2 */
    bool stHiImpdRaw2LimDeb;
    /* Local State of High Impedance Signal 1 Defect */
    bool stHiImpdSig1Def;
    /* Local State of High Impedance Signal 2 Defect */
    bool stHiImpdSig2Def;
    /* Local State of High Impedance 1 2 Defect */
    bool stHiImpdSig12Det;
    /* Local Variable of APP_uRaw2Dbl value */
    sint16 uRaw2dbl;
    /* Local State of High Impedance Synchronisation Check */
    bool stHiImpdSyncCheck;
    /* Local State of High Impedance Enable */
    bool stHiImpdCal;
    /* local state for set FlipFlop */
    bool stShtrpSet;
    /* local state  for reset FlipFlop */
    bool stShtrpRst;
    /* local variable for PostDrive Drift status message */
    uint8 stLrnDrftXPostDrv;
    /* local variable for quality flag */
    uint8 stSigQlyAppRat;
    /* Local signal quality of APP - Drift Diagnosis */
    uint stAPPDiaDrft;
    /* Local signal quality of APP - High Impedance Defect Detection Signal 1 */
    uint stAPPSig1DefDet;
    /* Local signal quality of APP - High Impedance Defect Detection Signal 2 */
    uint stAPPSig2DefDet;
	/* local vaiable for EEP Write return value */
	uint8 _stEepWrite;


    #if (APP_MOVDET_SY != FALSE)
    /* MovDet */
    sint16 uRaw2Flt;
    bool stMovDetThres2;
    bool stMovDetDwnNoPlaus;
    bool stMovDetNoPlaus;
    #endif

    /*DSM Clear Part*/
    if(APP_flgClr != FALSE)
    {
        /* Resetting the High Impedance Detect Status for Signal 1*/
        stHiImpdSig1Det = 0;
        stHiImpdSig1DetPrev = 0;
        /* APP_stHiImpdSig1Det = 0; */

        /* Resetting the EEPROM entry */
        /* MISRA RULE 86 VIOLATION: Not a critical proc, ret val not chkd  */
        _stEepWrite = Eep_WriteRam(EEP_APP_HIIMPDSIG1DET_U8, &stHiImpdSig1Det);
		/* Check for the return value */
		if(_stEepWrite != EEP_WRITERAM_I_SUCCEEDED)
		{
		APP_stEepHiImpdSig1 = FALSE;
		}
		else
		{
		APP_stEepHiImpdSig1 = TRUE;
		}
		
        /* Resetting the High Impedance Detect Status for Signal 2*/
        stHiImpdSig2Det = 0;
        stHiImpdSig2DetPrev = 0;
        /* APP_stHiImpdSig2Det = 0; */

        /* Resetting the EEPROM entry */
        /* MISRA RULE 86 VIOLATION: Not a critical proc, ret val not chkd  */
        _stEepWrite = Eep_WriteRam(EEP_APP_HIIMPDSIG2DET_U8, &stHiImpdSig2Det);
		/* Check for the return value */
        if(_stEepWrite != EEP_WRITERAM_I_SUCCEEDED)
		{
		APP_stEepHiImpdSig2 = FALSE;
		}
		else
		{
		APP_stEepHiImpdSig2 = TRUE;
		}
        APP_flgClr = FALSE;
    }

    /* set the local variable always to false, to indicate no post drive drift */
    stLrnDrftXPostDrv = FALSE;

    /* Setting initial values for Flip Flop States */
    stShtrpSet = 0;
    stShtrpRst = 0;

    /*Updating Status Variable with Message*/
    stDiaDrftAftRun = APP_stDiaDrftAftRun;

    /* Logic to see whether High Impedance Calculation should be done or not */
    stHiImpdCal = (!APP_stSigSrc) && (SrvB_GetBit(APP_swtHiImpdEna_C, APP_HIIMPDENA));

    APP_stHiImpdCal_mp = stHiImpdCal;

    /* Execute Device Driver 1 to get raw value of sensor 1 */
    uRaw1 = APP_DD1(stHiImpdCal);

    /* Execute Device Driver 2 to get raw value of sensor 2 */
    uRaw2 = APP_DD2(stHiImpdCal);

    /* update messages with local variable*/
    APP_uRaw1unLim = uRaw1;
    APP_uRaw2unLim = uRaw2;

    /* get raw value of APP2 without NTP for OBD */
#if (APPSWTECU_SY == 1)
    if ((((MSAPP2_SY == HESrv_stMSid) ? MoCADC_stMsg : Com_stMsgMoCADC)
        & ( MOCADC_NTP_ACTV_MSK | MOCADC_NTP_REL_MSK )) != 0)
#else
    if ((MoCADC_stMsg & ( MOCADC_NTP_ACTV_MSK | MOCADC_NTP_REL_MSK )) != 0)
#endif
    {
        uRaw2unLimWoNTP = uRaw2WoNTPOld;
    }
    else
    {
        uRaw2unLimWoNTP = uRaw2;
        uRaw2WoNTPOld = uRaw2; /* no NTP, store value for next cycle */
    }

    APP_uRaw2unLimWoNTP = uRaw2unLimWoNTP;

#if ((APP_SIGREADINGSRC_SC == 1) || (APP_SIGREADINGSRC_SC == 2))    
	/* APP_uRawApp1OBD is updated with max value in case of error */
    if(App_flgSentErr1 != FALSE)
    {
        APP_uRawApp1OBD = MAXINT16;
    }
    else
    {
        /* If there is no error on Sensor 1 The calculated raw value is updated */
        APP_uRawApp1OBD = APP_uRaw1unLim;
    }

    /* APP_uRawApp2OBD is updated with max value in case of error */
    if(App_flgSentErr2 != FALSE)
    {
        APP_uRawApp2OBD = MAXINT16;
    }
    else
    {
        /* If there is no error on Sensor 2 The calculated raw value is updated */
        APP_uRawApp2OBD = APP_uRaw2unLimWoNTP;
    }
#endif

    /*Selection between Master and Minimum */
    if (APP_swtMstMinSel_C != FALSE)
    {
        APP_stMstMinSel = TRUE;
    }
    else
    {
        APP_stMstMinSel = FALSE;
    }

    /* High Impedance Calculation */

    /* Check to see if High Impedance Calculation is enabled or not */
    if (stHiImpdCal != FALSE)
    {

        uRaw2dbl  = (sint16) SrvB_MulDiv16( uRaw2unLimWoNTP, (sint32)APP_dRawSigFac_C, FACT_RES_REV);

        if ((uRaw1 > APP_uHiImpdSyncCheckThres_C) && (uRaw2dbl > APP_uHiImpdSyncCheckThres_C))
        {
            stHiImpdSyncCheck = TRUE;
        }
        else
        {
            stHiImpdSyncCheck = FALSE;
        }

        /* Status of High Impedance of Signal 1 */
        if (uRaw1 < APP_uRaw1SRCLow_C)
        {
            stHiImpdRaw1UnLim = TRUE;
        }
        else
        {
            stHiImpdRaw1UnLim = FALSE;
        }

        /* Debouncing of High Impedance Raw Input 1 */
        stHiImpdRaw1LimDeb = (bool)SrvX_TrnOnDly(  (stHiImpdRaw1UnLim != FALSE),
                                             &tmrHiImpdSRC1Deb,
                                             APP_tiHiImpdSRCDeb_C,
                                             DT);

        /* Flip Flop for storing status*/
        if (stHiImpdRaw1LimDebSet == FALSE)
        {
            stHiImpdRaw1LimDebSet = stHiImpdRaw1LimDeb;
        }
        else
        {
            /* else stHiImpdRaw1LimDebSet already set */
        }

        /* Status of High Impedance of Signal 2 */
        if (uRaw2unLimWoNTP < APP_uRaw2SRCLow_C)
        {
            stHiImpdRaw2UnLim = TRUE;
        }
        else
        {
            stHiImpdRaw2UnLim = FALSE;
        }

        /* Debouncing of High Impedance Raw Input 2 */
        stHiImpdRaw2LimDeb = (bool)SrvX_TrnOnDly(  (stHiImpdRaw2UnLim != FALSE),
                                              &tmrHiImpdSRC2Deb,
                                              APP_tiHiImpdSRCDeb_C,
                                              DT);

        /* Flip Flop for storing status */
        if (stHiImpdRaw2LimDebSet == FALSE)
        {
            stHiImpdRaw2LimDebSet = stHiImpdRaw2LimDeb;
        }
        else
        {
            /* else stHiImpdRaw2LimDebSet already set */
        }

        /* High Impedance Signal 1 Detection */

        /* Check if High Impedance was detected in previous cycle */
        if (stHiImpdSig1DetPrev != FALSE)
        {
            stHiImpdSig1Det = TRUE;
        }
        else
        {
            /* Flip Flop for High Impedance Signal 1 Detection */
            if (stHiImpdSig1Det == FALSE)
            {
                stHiImpdSig1Det = (stHiImpdRaw1LimDebSet && stHiImpdSyncCheck);
            }
            else
            {
                /* else stHiImpdSig1Det already set */
            }
        }

        /* Writing back the Signal Detection Status */
        /* MISRA RULE 86 VIOLATION: Not a critical proc, ret val not chkd  */
        _stEepWrite = Eep_WriteRam(EEP_APP_HIIMPDSIG1DET_U8, &stHiImpdSig1Det);
		/* Check for the return value */
		if(_stEepWrite != EEP_WRITERAM_I_SUCCEEDED)
		{
		APP_stEepHiImpdSig1 = FALSE;
		}
		else
		{
		APP_stEepHiImpdSig1 = TRUE;
		}

        APP_stHiImpdSig1Det = stHiImpdSig1Det;

        /* High Impedance Signal 2 Detection */

        /* Check if High Impedance was detected in previous cycle */
        if (stHiImpdSig2DetPrev != FALSE)
        {
            stHiImpdSig2Det = TRUE;
        }
        else
        {
            /* Flip Flop for High Impedance Signal 2 Detection */
            if (stHiImpdSig2Det == FALSE)
            {
                stHiImpdSig2Det = (stHiImpdRaw2LimDebSet && stHiImpdSyncCheck);
            }
            else
            {
                /* else stHiImpdSig2Det already set */
            }
        }

        /* Writing back the Signal Detection Status */
        /* MISRA RULE 86 VIOLATION: Not a critical proc, ret val not chkd  */
        _stEepWrite = Eep_WriteRam(EEP_APP_HIIMPDSIG2DET_U8, &stHiImpdSig2Det);
		/* Check for the return value */
        if(_stEepWrite != EEP_WRITERAM_I_SUCCEEDED)
		{
		APP_stEepHiImpdSig2 = FALSE;
		}
		else
		{
		APP_stEepHiImpdSig2 = TRUE;
		}
        APP_stHiImpdSig2Det = stHiImpdSig2Det;

        /* High Impedance Defect Detection */

        stHiImpdSig12Det =  (stHiImpdRaw1UnLim && stHiImpdRaw2UnLim);

        APP_stHiImpdSig12Det_mp = stHiImpdSig12Det;

        if (SrvB_GetBit(APP_swtHiImpdEna_C, APP_PLUGDROP) == FALSE)
        {
            stHiImpdSig12Det = FALSE;
        }

        stHiImpdSig1Def = ((stHiImpdRaw1UnLim &&
                           (!(bool)stHiImpdSig1Det) &&
                           (!DSM_GetDscPermission(FId_APPSyncProvDef)))
                          ||
                          stHiImpdSig12Det);

        APP_stHiImpdSig1Def = stHiImpdSig1Def;

        /* Signal Quality Representation of High Impedance Defect Detection for Signal 1 */
        if(stHiImpdSig1Def != FALSE)
        {
            stAPPSig1DefDet = APP_HIIMPDDETFINALDEF;
        }
        else
        {
            if (stHiImpdRaw1LimDeb != FALSE)
            {
                stAPPSig1DefDet = APP_HIIMPDDETTEMPDEF;
            }
            else
            {
                stAPPSig1DefDet = APP_HIIMPDDETOK;
            }
        }

        stHiImpdSig2Def = ((stHiImpdRaw2UnLim &&
                           (!(bool)stHiImpdSig2Det) &&
                           (!DSM_GetDscPermission(FId_APPSyncProvDef)))
                          ||
                          stHiImpdSig12Det);

        APP_stHiImpdSig2Def = stHiImpdSig2Def;

        /* Signal Quality Representation of High Impedance Defect Detection for Signal 2 */
        if(stHiImpdSig2Def != FALSE)
        {
            stAPPSig2DefDet = APP_HIIMPDDETFINALDEF;
        }
        else
        {
            if (stHiImpdRaw2LimDeb != FALSE)
            {
                stAPPSig2DefDet = APP_HIIMPDDETTEMPDEF;
            }
            else
            {
                stAPPSig2DefDet = APP_HIIMPDDETOK;
            }
        }

    }
    else
    {
        stAPPSig1DefDet = APP_HIIMPDDETOK;
        stAPPSig2DefDet = APP_HIIMPDDETOK;
        /* Resetting all the measuring values to zero except for HiImpd Detection */
        stHiImpdSyncCheck = FALSE;
        stHiImpdRaw1UnLim = FALSE;
        stHiImpdRaw1LimDeb = FALSE;
        stHiImpdRaw2UnLim = FALSE;
        stHiImpdRaw2LimDeb = FALSE;
        APP_stHiImpdSig1Det = TRUE;
        APP_stHiImpdSig2Det = TRUE;
        APP_stHiImpdSig1Def = FALSE;
        APP_stHiImpdSig2Def = FALSE;
        APP_stHiImpdSig12Det_mp = FALSE;
    }

    /* Assigning Local Variables to Measuring Points */
    APP_stHiImpdSyncCheck_mp = stHiImpdSyncCheck;
    APP_stHiImpdRaw1UnLim_mp = stHiImpdRaw1UnLim;
    APP_stHiImpdRaw1LimDeb_mp = stHiImpdRaw1LimDeb;
    APP_stHiImpdRaw2UnLim_mp = stHiImpdRaw2UnLim;
    APP_stHiImpdRaw2LimDeb_mp = stHiImpdRaw2LimDeb;

    /* Report Signal Quality to DSM */
    DSM_RepSignalQuality(DSQ_APPHiImpdSig1DefDet,
                         stAPPSig1DefDet
                        );

    /* Report Signal Quality to DSM */
    DSM_RepSignalQuality(DSQ_APPHiImpdSig2DefDet,
                         stAPPSig2DefDet
                        );

    /* If Signalquality shows defect or NTP set substitutereaction */
    if(DSM_GetDscPermission(FId_APP1FinalDef) == FALSE)
        {
        /* APP1 defect, set APP1 to 0*/
        uRaw1 = APP_uRaw1Def_C;
        }
    /* MISRA RULE 33 VIOLATION: Function calls around operator doesnt affect functionality */
    else if((DSM_GetDscPermission(FId_APP1ProvDef) == FALSE)||
             ((APP_stNTP!=FALSE) &&
              (DSM_GetDscPermission(FId_APP2ProvDef) != FALSE))
           )
        {
        /* APP1 temp defect or NTP, freeze APP1 */
        uRaw1 = uRaw1Old;
        }
    else
        {
        /* APP1 is ok, store value for next cycle */
        uRaw1Old = uRaw1;
        }

    if(DSM_GetDscPermission(FId_APP2FinalDef) == FALSE)
        {
        /* APP2 defect, set APP12 to 0*/
        uRaw2 = APP_uRaw2Def_C;
        }
    else if((APP_stNTP!=FALSE) ||(DSM_GetDscPermission(FId_APP2ProvDef)==FALSE))

        {
        /* APP2 temp defect or NTP, freeze APP2 */
        uRaw2 = uRaw2Old;
        }
    else
        {
        /* APP2 is ok, store value for next cycle */
        uRaw2Old = uRaw2;
        }

    APP_uRaw1 = uRaw1;
    APP_uRaw2 = uRaw2;

    /* Check plausibility between raw value 1 and raw value 2 */
    APP_Plaus12( uRaw1, uRaw2 );

    /* Select raw value for calculation of acceleration pedal position */
    stSigSrc = APP_stSigSrc;
    uRaw = APP_SelectSig( uRaw1, uRaw2, &stSigSrc);

    APP_uRaw_mp = uRaw;

    /* APP_stMstAPP1 is updated in  APP_SelectSig function */
    if(APP_stMstAPP1 != FALSE)
    {
        uRawUnLimMin = APP_uRaw1unLim;
    }
    else
    {
        /* OBD PID$5A */
        uRawUnLimMin = SrvB_Min_S16(APP_uRaw1unLim,
                            SrvB_MulDiv16(uRaw2unLimWoNTP, (sint32)APP_dRawSigFac_C, FACT_RES_REV));
    }

    /* create local copy of linearisation curve (APP_rLinAPP_CUR number of axispoints = 2) */
    (void) SrvB_MemCopy(rLinPID5A_CUR, APP_rLinAPP_CUR, 10);
    /* set higher axis point to supply voltage */
    rLinPID5A_CUR[2] = APP_uSply_C;
    /* calculate new OBD value for PID$5A */
    APP_rOBDPID5A = SrvX_IpoCurveS16(uRawUnLimMin, rLinPID5A_CUR);

    #if (APP_MOVDET_SY != FALSE)
    /* Movement Detection */
    if ((APP_swtMovDet_C == 1) && (!stSigSrc))
    {
        if (uRaw2 < SrvX_PT1Out(stRaw2FltPT1))
        {
            /* don't filer negative gradients */
            SrvX_PT1SetState(&stRaw2FltPT1, uRaw2);
            uRaw2Flt = uRaw2;
        }
        else
        {
            /* filter positive gradients */
            uRaw2Flt = SrvX_PT1S16( uRaw2
                       , &stRaw2FltPT1
                       , APP_tiRaw2Flt_C
                       , DT );
        }
        APP_uRaw2Flt_mp = uRaw2Flt;

        /* stMovDetLowIdl: old value from last cycle */
        if ((uRaw1 > APP_uMovDetLowIdl1_C) && (stMovDetLowIdl))
        {
            uMovDetThres2 = uRaw2Flt;
            APP_uMovDetThres2_mp = uMovDetThres2;
        }
        /* stored for old value */
        /* MISRA RULE 42 VIOLATION: The comma operator should be avoided  */
        stMovDetLowIdl = (bool)SrvX_TrnOnDly(  (uRaw1 <= APP_uMovDetLowIdl1_C),
                                    &tmrMovDetLowIdl,
                                    APP_tiMovDetLowIdl_C,
                                    DT);

        stMovDetThres2 = (bool)(SrvB_Add16(uMovDetThres2, APP_uMovDetTrvl2_C) > uRaw2);
         /* stMovDetThres1: old value from last cycle */
        if ((uRaw1 > APP_uMovDetThres1_C) && (!stMovDetThres1))
        {
            stMovDetUp = stMovDetThres2;
        }
        APP_stMovDetUp_mp = stMovDetUp;
        /* stored for old value */
        stMovDetThres1 = (bool)(uRaw1 > APP_uMovDetThres1_C);

        /* MISRA RULE 42 VIOLATION: The comma operator should be avoided  */
        stMovDetDwnNoPlaus = (bool)SrvX_TrnOnDly(  (stMovDetThres2 && stMovDetThres1),
                                    &tmrMovDet,
                                    APP_tiMovDet_C,
                                    DT);
        APP_stMovDetDwnNoPlaus_mp = stMovDetDwnNoPlaus;

        stMovDetNoPlaus = (stMovDetDwnNoPlaus || (stMovDetUp && stMovDetThres1));
        APP_stMovDetNoPlaus_mp = stMovDetNoPlaus;

        stMovDetNoPlaus = stMovDetNoPlaus || (ctMovDet == APP_ctMovDetMax_C);
        /* Flip Flop */
        if (stMovDetNoPlaus)
        {
            stMovDetErr = TRUE;
        }
        if ((!stMovDetNoPlaus) && (uRaw1 <= APP_uMovDetLowIdl1_C))
        {
            stMovDetErr = FALSE;
        }

        /* stMovDetCntErr, stMovDetCntOk: old value from last cycle */
        if (((uRaw1 >= APP_uMovDetErrThres_C) && stMovDetErr) && (!stMovDetCntErr))
        {
            if (ctMovDet < APP_ctMovDetMax_C)
            {
                ctMovDet++;
            }
        }
        if (((uRaw1 >= APP_uMovDetErrThres_C) && (!stMovDetErr)) && (!stMovDetCntOk))
        {
            if ((ctMovDet > 0) && (ctMovDet != APP_ctMovDetMax_C))
            {
                ctMovDet--;
            }
        }
        /* stored for old value */
        stMovDetCntErr = (bool)((uRaw1 >= APP_uMovDetErrThres_C) && stMovDetErr);
        stMovDetCntOk = (bool)((uRaw1 >= APP_uMovDetErrThres_C) && (!stMovDetErr));
    }
    else
    {
        ctMovDet = 0;
        stMovDetErr = FALSE;
    }
    (void) DSM_DebRepCheck(DFC_APPMovDet,
           (ctMovDet == APP_ctMovDetMax_C) ? DSM_FAULT_PERCENT_100 : DSM_FAULT_PERCENT_00,
           0, (uint32)DT);

    APP_ctMovDet_mp = ctMovDet;
    APP_stMovDetErr_mp = stMovDetErr;

    #endif

    /* Unjitter raw signal if enabled */
    if (APP_swtEnaUnJit_C != FALSE)
        {
        /* calculate difference to last value */
        uDiffJit = SrvB_Sub16( uUnJit, uRaw);
        /* Difference smaller than threshold */
        if ( SrvB_Abs16(uDiffJit) <= APP_uJitter_C)
            {
            /* use last value for uUnJit */
            }
        /* Difference greater than 2*threshold */
        else if ( SrvB_Abs16(uDiffJit) > SrvB_Mul16( APP_uJitter_C, 2))
            {
            /* take new value for uUnJit */
            uUnJit = uRaw;
            }
        /* Difference between threshold and 2*threshold */
        else
            {
            /* add (sub) threshold to uUnJit */
            if (uDiffJit > 0)
                {
                uUnJit = SrvB_Sub16( uUnJit, APP_uJitter_C);
                }
            else
                {
                uUnJit = SrvB_Add16( uUnJit, APP_uJitter_C);
                }
            }

        }
    /* Unjitter disabled by switch */
    else
        {
        uUnJit = uRaw;
        }

    APP_uUnJit_mp = uUnJit;

#if (APP_MOVDET_SY != FALSE)

    if ((((APP_stMstMinSel != FALSE) && (SrvB_GetBit(stSigSrc, APPLIMP_BP) != FALSE)) ||
            (DSM_GetDscPermission(FId_APPDiaDrft) == FALSE)) || (stMovDetErr))
#else
    if (((APP_stMstMinSel != FALSE) && (SrvB_GetBit(stSigSrc, APPLIMP_BP) != FALSE)) ||
            (DSM_GetDscPermission(FId_APPDiaDrft) == FALSE))
#endif
    {
        /* liniarisation and normalisation */
        rAPP  = SrvX_IpoCurveS16(uUnJit, APP_rLinAPP2_CUR);
        /* Set Renormalization bit */
        SrvB_SetBit(stSigSrc, APPNORM_BP);
    }
    else
    {
        /* liniarisation and normalisation */
        rAPP  = SrvX_IpoCurveS16(uUnJit, APP_rLinAPP_CUR);
    }

    APP_rUnFltShtrp = rAPP;

    /* Flip - Flop for Short Trip active */

    /* Set */
#if ( ECU_GENR_SY == 6)

    if ((BasSvrAppl_St_stTstMode == SHTRP_RLS_WD) || (BasSvrAppl_St_stTstMode == SHTRP_RLS_WOD)
        ||(BasSvrAppl_St_stTstMode == SHTRP_NORLS_WD))
    {
       stShtrpSet = TRUE;
    }
#else
	 if ((Shtrp_stTstMode == SHTRP_RLS_WD) || (Shtrp_stTstMode == SHTRP_RLS_WOD)
        ||(Shtrp_stTstMode == SHTRP_NORLS_WD))
    {
       stShtrpSet = TRUE;
    }
#endif

#if ( CMBTYP_SY == CMBTYP_DS )
    {
        if((SrvB_GetBit(PFltSrv_stMode8Srv,PFLTSRV_MODE8RGNDEM_BP)) || (SrvB_GetBit(PFltSrv_stMode8Srv,PFLTSRV_MODE8RGNACTV_BP)))
        {
            stShtrpSet = TRUE;
        }
        else
        {
            /* To avoid MISRA warning */
        }
    }
#endif

    /* Reset */
    if ((rAPP == PRC_ZERO)
        &&
        (!(stShtrpSet)))
    {
        stShtrpRst = TRUE;
    }
    /* Output FlipFlop */

    /* if set condition is true */
    if(stShtrpSet)
    {
        /*set state alive detection */
        stShtrp = TRUE;
    }
    /* else if reset condition is true */
    else if(stShtrpRst)
    {
        /* reset state alive detection */
        stShtrp = FALSE;
    }
    else
    {
        /* To avoid MISRA warning */
    }

    /* Set rAPP = 0 (APP_rUnFlt), if Short Trip active */
    if (stShtrp || (DSM_GetDscPermission(FId_APPExtBlk) == FALSE))
    {
        rAPP = PRC_ZERO;
    }

    /* Filter if signal is ok */
    if (SrvB_GetBit(stSigSrc, APPDEF_BP) == FALSE)
        {
        if((APP_swtNoFlt_C == FALSE) ||
           (SrvB_GetBit(Clth_st, CLTH_ST_OPN_BP) == FALSE))
            {
            /* Calculating filter parameter */
            if (rAPP > rAPPFlt)
            /* pos. Slope */
                {
                if (rAPPFlt < APP_rThresFltLowPos_C)
                    {
                    /* Low range */
                    tiFltPar = APP_tiLowPosPT1_C;
                    }
                else if (rAPPFlt < APP_rThresFltMidPos_C)
                    {
                    /* Mid range */
                    tiFltPar = APP_tiMidPosPT1_C;
                    }
                else
                    {
                    /* Upp range */
                    tiFltPar = APP_tiUppPosPT1_C;
                    }
                }
            else
            /* neg. Slope */
                {
                if (rAPPFlt < APP_rThresFltLowNeg_C)
                    {
                    /* Low range */
                    tiFltPar = APP_tiLowNegPT1_C;
                    }
                else if (rAPPFlt < APP_rThresFltMidNeg_C)
                    {
                    /* Mid range */
                    tiFltPar = APP_tiMidNegPT1_C;
                    }
                else
                    {
                    /* Upp range */
                    tiFltPar = APP_tiUppNegPT1_C;
                    }
                }
            /* Filtering of APP Signal */

            rAPPFlt = SrvX_PT1S16(rAPP, &PT1StateAPP, tiFltPar, DT);
            } /* end if */
        /* Clutch pressed, filter is disabled*/
        else
            {
            rAPPFlt = rAPP;
            /* Set Filter to current value to avoid jumps when clutch is released */
            SrvX_PT1SetState(&PT1StateAPP,rAPP);
            }
        }
    /* APP defect, filter is disabled*/
    else
        {
        rAPPFlt = rAPP;
        /* Set Filter to current value to avoid jumps when error is healed */
        SrvX_PT1SetState(&PT1StateAPP,rAPP);
        }

    APP_rFlt_mp = rAPPFlt;

    /* Calculating signal gradient */
    drAPP = SrvB_Sub16( rAPP, APP_rUnFlt);

    /* Checking plausibility with brake signal */
    stPla = APP_PlausAPPBrk( rAPP, drAPP );

    APP_stPlaBrk_mp = stPla;

    APP_stPlaBrk = stPla;

    /* Calculate error reaction and substitute values */
    rAppChk = APP_CheckSig( rAPPFlt, stPla, stSigSrc);

    /* Get Kickdowndemand */
    stKD = APP_Kickdown( uRaw1, uRaw2);

    /* Calculate signalquality of APP */

    /* Check if signal is ok */
    /* MISRA RULE 33 VIOLATION: Function calls around operator doesnt affect functionality */
        if ((DSM_GetDscPermission(FId_APP2ProvDef) != FALSE) && (DSM_GetDscPermission(FId_APP1ProvDef) != FALSE)    &&
            (DSM_GetDscPermission(FId_APPSyncProvDef) != FALSE) &&
            (stPla == FALSE))
            {
            stAPP = APP_SIGOK;
            }
    /* Check if plausibility between APP and brake detected*/
    else if((stPla!= FALSE))
        {
        stAPP = APP_PLAUSBRKDEF;
        }
    /* Check if both signals are finaly defect */
    /* MISRA RULE 33 VIOLATION: Function calls around operator doesnt affect functionality */
    else if((DSM_GetDscPermission(FId_APP1FinalDef) == FALSE) &&
            (DSM_GetDscPermission(FId_APP2FinalDef) == FALSE))
        {
        stAPP = APP_DBLSIGDEF;
        }
    /* Check if if one signal is finaly and the other preliminary defect */
    /* MISRA RULE 33 VIOLATION: Function calls around operator doesnt affect functionality */
    else if( ((DSM_GetDscPermission(FId_APP1FinalDef) == FALSE) &&
              (DSM_GetDscPermission(FId_APP2ProvDef) == FALSE)) ||
             ((DSM_GetDscPermission(FId_APP2FinalDef) == FALSE) &&
              (DSM_GetDscPermission(FId_APP1ProvDef) == FALSE)))
        {
        stAPP = APP_LIMPPRELIMDEF;
        }
    /* Check if one signal is finaly defect and the other one ok, */
    /* or plausibility is finaly defect */
    /* MISRA RULE 33 VIOLATION: Function calls around operator doesnt affect functionality */
    else if( ((DSM_GetDscPermission(FId_APP1FinalDef) == FALSE) &&
              (DSM_GetDscPermission(FId_APP2ProvDef) != FALSE)) ||
             ((DSM_GetDscPermission(FId_APP2FinalDef) == FALSE) &&
              (DSM_GetDscPermission(FId_APP1ProvDef) != FALSE)) ||
              (DSM_GetDscPermission(FId_APPSyncDef) == FALSE))
        {
        stAPP = APP_FINALLIMP;
        }
    /* Check if both signals or plausibility between signals are preliminary defect */
    /* MISRA RULE 33 VIOLATION: Function calls around operator doesnt affect functionality */
    else if(((DSM_GetDscPermission(FId_APP1ProvDef) == FALSE) &&
             (DSM_GetDscPermission(FId_APP2ProvDef) == FALSE))||
            (DSM_GetDscPermission(FId_APPSyncProvDef) == FALSE))
        {
        stAPP = APP_DBLSIGPRELIMDEF;
        }
    /* Check if at least one signal is preliminary defect*/
    /* MISRA RULE 33 VIOLATION: Function calls around operator doesnt affect functionality */
    else if((DSM_GetDscPermission(FId_APP1ProvDef) == FALSE) ||
            (DSM_GetDscPermission(FId_APP2ProvDef) == FALSE))
        {
        stAPP = APP_SNGLSIGPRELIMDEF;
        }
    /* default else, should never be reached */
    else
        {
        stAPP = APP_PLAUSBRKDEF;
        }

    /* Report Signal Quality to DSM */
    DSM_RepSignalQuality(DSQ_stAPP,
                         stAPP
                        );


    /* Drift Diagnosis during After Run*/

    /* no error reported in any fid due to signal APP1 and APP2 , set status TRUE*/
    /* MISRA RULE 33 VIOLATION: Function calls around operator doesnt affect functionality */
    if((DSM_GetDscPermission(FId_APP1FinalDef) == FALSE)
         || (DSM_GetDscPermission(FId_APP2FinalDef) == FALSE)
         || (DSM_GetDscPermission(FId_APPSyncDef) == FALSE))
    {
        /* deactivate drift diagnosis */
        stDiaDrftAftRun = APP_DIADRFT_OFF;
    }

    /* test if ECU in afterrun state and no Read error from EEPROM value of error counter*/
    if(  (CoEng_st == COENG_FINISH )
       &&(stDiaDrftAftRun != APP_DIADRFT_OFF))
    {
        switch(stDiaDrftAftRun)
        {
            case APP_DIADRFT_ON:
            {
                /* When APP1 signal is outside low idle range and APP2 signal is inside low idle
                range or vice-versa, set the error condition true*/
                stDrftAftRunErr = (bool) (  ((uRaw1 > APP_uSig1_C)
                                         &&(uRaw2 <= APP_uMaxLowIdlSig2_C))
                                       ||((uRaw2 > APP_uSig2_C)
                                         &&(uRaw1 <= APP_uMaxLowIdlSig1_C)));
                /* When both signal are inside low idle range , set the Ok condition true*/
                stDrftAftRunOk  = (bool) (  (uRaw1 <= APP_uMaxLowIdlSig1_C)
                                   &&(uRaw2 <= APP_uMaxLowIdlSig2_C));

                /* if error condition changes from 0 to 1 */
                if(stDrftAftRunErr && (!stDrftAftRunErrOld))
                {
                    /* Start error debouncing timer */
                    SrvB_StartSWTmrS32(&tmrDrftAftRunDef);
                }/* else do nothing*/

                /* if Ok condition changes from 0 to 1 */
                if(stDrftAftRunOk && (!stDrftAftRunOkOld))
                {
                    /* Start Ok condition debouncing timer */
                    SrvB_StartSWTmrS32(&tmrDrftAftRunOk);
                }/* else do nothing*/

                /* if error condition becomes 0  or timer has elapsed*/
               /* MISRA RULE 12.4 VIOLATION: The right hand operand of '&amp;&amp;' or '||' has side effects  */
                if(  (!stDrftAftRunErr) || ( (!SrvB_TestSWTmrS32(&tmrDrftAftRunDef))
                     &&(SrvB_DiffSWTmrS32(&tmrDrftAftRunDef) >= APP_tiDrftAftRunDef_C)))
                {
                    /* Stop error condition timer */
                    SrvB_StopSWTmrS32(&tmrDrftAftRunDef);

                    APP_stDrftAftRunErr_mp = stDrftAftRunErr;
                }/* else do nothing*/

                /* if Ok condition becomes 0 or timer has elapsed*/
                /* MISRA RULE 12.4 VIOLATION: The right hand operand of '&amp;&amp;' or '||' has side effects  */
                if(  (!stDrftAftRunOk) || ( (!SrvB_TestSWTmrS32(&tmrDrftAftRunOk))
                     &&(SrvB_DiffSWTmrS32(&tmrDrftAftRunOk) >= APP_tiDrftAftRunOk_C)))
                {
                    /* Stop error condition timer */
                    SrvB_StopSWTmrS32(&tmrDrftAftRunOk);

                    APP_stDrftAftRunOk_mp = stDrftAftRunOk;
                }/* else do nothing*/

                /* If both timer are stopped */
                /* MISRA RULE 12.4 VIOLATION: The right hand operand of '&amp;&amp;' or '||' has side effects  */
                if( SrvB_TestSWTmrS32(&tmrDrftAftRunDef) && SrvB_TestSWTmrS32(&tmrDrftAftRunOk))
                {
                    /* generate a status code for switch-case */
                    /* MISRA RULE 12.4 VIOLATION: The right hand operand of '&amp;&amp;' or '||' has side effects  */
                    stDrftAftRun = (uint8)SrvB_Add8((sint32)(stDrftAftRunOk << 1),
                                                    (sint32)stDrftAftRunErr);

                    /* update the error counter */
                    switch(stDrftAftRun)
                    {
                        case APP_OK_COND :
                        case APP_OK_COND_ERROR_COND:
                        {
                            /* reset the counter*/
                            cntSigDrftDia = 0;
                            break;
                        }
                        case APP_ERROR_COND :
                        {
                            /* If the counter value is less than maximium allowed*/
                            if(cntSigDrftDia < APP_cntDebMax_C)
                            {
                                /* increment the counter */
                                cntSigDrftDia ++ ;
                            }/* else do nothing*/
                            break;
                        }
                        default:
                            /* do nothing*/
                            break;
                    }
                    /* Writing back the Counter Value */
                    if(EEP_WRITERAM_I_SUCCEEDED == Eep_WriteRam(EEP_APP_DIADRFT_U8, &cntSigDrftDia))
                    {
                        /* Set the status variable to disabled*/
                        stDiaDrftAftRun = APP_DIADRFT_OFF;
                    }
                    else
                    {
                        /* retry to store the counter */
                        stDiaDrftAftRun = APP_DIADRFT_WRITE_EEPROM;
                    }
                }
                else
                {
                    /* Update local value to the static var*/
                    stDrftAftRunErrOld = stDrftAftRunErr;
                    stDrftAftRunOkOld = stDrftAftRunOk;
                }

                /* Delay the post drive until both the After Run Drift Diagnosis is done */
                SyC_WaitPostDrv();
                #if (NMTYP_SY == 3)
                NMHigh_SetPostDrvReas(NMHIGH_POSTDRV_DIAG);
                #endif /* (NMTYP_SY == 3) */
                /* set the local variable always to TRUE, to indicate post drive drift */
                stLrnDrftXPostDrv = TRUE;
                break;
            }

            case APP_DIADRFT_WRITE_EEPROM:
            {
                /* wait until success or afterrun finished, no delay of afterrun */
                if(EEP_WRITERAM_I_SUCCEEDED == Eep_WriteRam(EEP_APP_DIADRFT_U8, &cntSigDrftDia))
                {
                    /* Set the status variable to disabled*/
                    stDiaDrftAftRun = APP_DIADRFT_OFF;
                }
                break;
            }

            default:
                /* do nothing*/
                break;

        }
    }
    else
    {
        /* Stop timer */
        SrvB_StopSWTmrS32(&tmrDrftAftRunDef);
        SrvB_StopSWTmrS32(&tmrDrftAftRunOk);
    }

    APP_cntDebSigDrftDia_mp = cntSigDrftDia;

    /* If reporting of error is not disabled */
    if(APP_cntDebMax_C != MAXUINT8)
    {
        /* Signal Quality Representation of Drift Diagnosis */
        if(cntSigDrftDia == 0)
        {
            stAPPDiaDrft = APP_DIADRFTOK;
        }
        else if (cntSigDrftDia < APP_cntDebMax_C)
        {
            stAPPDiaDrft = APP_DIADRFTTEMPDEF;
        }
        else if(cntSigDrftDia >= APP_cntDebMax_C)
        {
            stAPPDiaDrft = APP_DIADRFTFINALDEF;
        }
        else
        {
            /* To avoid MISRA warning */
        }
    }
    else
    {
        stAPPDiaDrft = APP_DIADRFTOK;
    }

    if( (stSigSrc != APP_ALLOK) && !(SrvB_GetBit(stSigSrc, APPDEF_BP)))
    {
            stSigQlyAppRat = APP_SNGLSNSRDEF;
    }
    else if((SrvB_GetBit(stSigSrc, APPDEF_BP) != FALSE))
    {
            stSigQlyAppRat = APP_DBLSNSRDEF;
    }
    else
    {
            stSigQlyAppRat = APP_ALLOK;
    }
    /* Report Signal Quality to DSM */
    /* MISRA RULE 9.1 VIOLATION: The variable 'stAPPDiaDrft' is apparently unset at this point  */
    DSM_RepSignalQuality(DSQ_APPDiaDrft, stAPPDiaDrft);

    /*Bypass interface*/
    #if defined (APP_VD_END_BYP)
    APP_VD_END_BYP
    #endif

    #if (APP_ENAADDLPSDPNT_SC)
    App_ActrEner_Calc();
    #endif

    /* Send messages for application software */
    APP_stLrnDrftXPostDrv = stLrnDrftXPostDrv;
    APP_stDiaDrftAftRun = stDiaDrftAftRun;
    APP_r  = rAppChk;
    APP_drUnFlt = drAPP;
    APP_rUnFlt  = rAPP;
    App_stSigQlyAppRat = stSigQlyAppRat;
    APP_stSigSrc = stSigSrc;
    APP_stKD = stKD;

}
__PRAGMA_USE__CODE__vehdev__NormalSpeed__END             /* End  Macro for resource optimisation */

/*
 ***************************************************************************************************
 * Deleting EEPROM enteries for High Impedance Detection when the DSM enteries are cleared through
 * the tester.
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__vehdev__NormalSpeed__START          /*Start  Macro for resource optimisation */
void APP_VD_DSM_Clear(void)
{
    APP_flgClr = TRUE;
}
__PRAGMA_USE__CODE__vehdev__NormalSpeed__END             /* End  Macro for resource optimisation */

#if(KDLRNREADENA_SC == 1 )
uint8 APP_sndInfoTip(uint8 cmd)
{
    return APP_sndTip(cmd);
}

uint32 APP_getInfoStatus(uint8 cmd)
{
    return APP_getStatus(cmd);
}
#endif
