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


/**************************************************************************************************/
/*                                                                                                */
/* FUNCTIONAL DESCRIPTION: This is the DD functionality for Alternator for EDC17                  */
/*                                                                                                */
/*                                                                                                */
/*                                                                                                */
/**************************************************************************************************/

#define __ALTIO_DD_C

/**************************************************************************************************/
/* INCLUDES:                                                                                      */
/*                                                                                                */
/**************************************************************************************************/

 #include "common.h"
 #include "altio_dd_inf.h"

/*************************************************************************************************/
/*                                                                                                */
/*STATIC DECLARATIONS THAT ARE USED ONLY IN THIS FILE:                                            */
/*                                                                                                */
/**************************************************************************************************/

/* PT1 filter state */
__PRAGMA_USE__elecdev__20ms__RAM__x32__START
static sint32 AltPT1state;
__PRAGMA_USE__elecdev__20ms__RAM__x32__END

/* Alternator excited or not */
__PRAGMA_USE__elecdev__20ms__RAM__x8__START
static bool stAltExcitement;
__PRAGMA_USE__elecdev__20ms__RAM__x8__END

/* Static structure for Output power stage error handling */
__PRAGMA_USE__elecdev__20ms__RAM__s32__START
static DevLib_DigOutStat_t AltIO_DigOutStatStruct;
/* trans stage structure */
static DevLib_TransStageState AltIO_TransStageState;
__PRAGMA_USE__elecdev__20ms__RAM__s32__END

/**************************************************************************************************/
/* Process Name     :    AltIO_DD_Proc_Ini()                                                      */
/* Process description : This process performs the following actions                              */
/*                       - Initialisation of all messages for DD layer                            */
/* Input parameters    : Name                 Description                                         */
/*                                                                                                */
/*                                                                                                */
/* Return value        : Name                 Description                                         */
/*                                                                                                */
/**************************************************************************************************/
/* Initialisation Process                                                                         */
__PRAGMA_USE__CODE__elecdev__LowSpeed__START
void AltIO_DD_Proc_Ini(void)
{
    /* Alternator load */
    AltIO_rAlt = DTY_CYC_MIN;
    AltIO_rAltLoad = DTY_CYC_MIN;
    /* Control value to the alternator */
    AltIO_stPs = !FALSE;
    /* Alternator not excited */
    stAltExcitement = FALSE;
    /* PT1 state initialisation */
    SrvX_PT1SetState( &AltPT1state, DTY_CYC_MIN);

    /* Initiallise the static strcuture for Ps error handling */
    AltIO_DigOutStatStruct.ctTstDne      = 0;    /* No. of test done = 0                          */
    AltIO_DigOutStatStruct.stPrevTstRslt = 0;    /* Previous test result initiallised to no error */

}
__PRAGMA_USE__CODE__elecdev__LowSpeed__END

/* Initialisation completed */

/**************************************************************************************************/
/* Process Name     :    AltIO_DD_Proc()                                                          */
/* Process description : This process performs the following actions                              */
/*                       -- Output control value to the alternator                                */
/*                       -- Error handling of power stages                                        */
/*                       -- Read PWM load signal                                                  */
/*                       -- Filtering                                                             */
/*                       -- Conversion to physical value                                          */
/*                                                                                                */
/* Input parameters    : Name                        Description                                  */
/*                       DevLib_stPwrStgEnaCond       Engine and battery  conditions              */
/*                       AltIO_st                     Alternator control value from VD layer      */
/* Return value        : Name                        Description                                  */
/*                                                                                                */
/*                       AltIO_stPs                   Control value to the alternator             */
/*                                                    (Excitation Impulse)                        */
/*                       AltIO_rAlt                   Alternator Load                             */
/*                       AltIO_rAltLoad               Load on the alternator after the            */
/*                                                    transstage function                         */
/**************************************************************************************************/
 /* Process body */
__PRAGMA_USE__CODE__elecdev__NormalSpeed__START
void AltIO_DD_Proc(void)
{

    /* Local structure for holding inputs to transstage function*/
    DevLib_TransStageInput AltIO_TransStageInput;

    uint8  stSigQ; /* local variable to store signal quality of alternator load */
    uint8 stErr ; /*local variable to store the error status*/


    Pwmin_DcResult_t Altload;           /* Variable to hold the alternator load(in duty cycle)    */
    #if !(PCP_SY == 1)
    Pwmin_Result_t tmpAltload;          /* holds values of Altload for use in function            */
    #endif

    #if (ALTIO_SWTHWORCAN_SY != ALTIO_HW_SEL)
    sint16 rAltLoad;                    /* local variable for alternator load ratio           */
    #endif

    uint   tmpMisra;                    /* Dummy variable used to remove MISRA warning */
    uint8 stAlt;                        /* control value to alternator form VD layer              */
    uint8 stPwrStgDiaDis;               /* status of power stage diagnosis                        */
    uint8 stDSQ;                        /* local variable for signal quality                      */
    uint8 stCANOK;                     /* local variable for FID status CAN error                */

    stErr = FALSE ;
    tmpMisra = 0;
    Altload.Pwmin_rDutycycle = 0;
    Altload.Pwmin_stSignal   = 0;

    /* Local structure for holding inputs to transstage function Initialized*/
    AltIO_TransStageInput.stSig  = DSM_QUAL_ALL_OK;

    stDSQ = DSM_QUAL_ALL_OK;     /* Initialize the signal quality to be OK */

    /* Get control value from VD layer */
    stAlt = AltIO_st;

    /* Substitute the request status with actuator test (if active) request value */
    ATS_SubsVal8 (&stAlt, AltIO_O_D_ATS);

    /* Check if diagnosis is to be disabled */
    stPwrStgDiaDis = (uint8)(DevLib_stPwrStgEnaCond & AltIO_stPsDiaDisbl_C);

    /* Call the Device Library for error handling */
    DevLib_DigOutErrHndlr( Dio_GetErrorInfo(AltIO_O_D)   // Diagnosis information for the Ps.
                        ,stPwrStgDiaDis                  // Switch to disable Ps diagnosis
                        ,AltIO_O_D                       // Digital output signal name
                        ,DFC_AltIOSCB                    // DFC for short circuit to battery error
                        ,DFC_AltIOSCG                    // DFC for short circuit to ground error
                        ,DFC_AltIOOL                     // DFC for open load error
                        ,DFC_AltIOOvrTemp                // DFC for Over temperature error
                        ,&AltIO_DigOut                   // Parameter structure
                        ,&AltIO_DigOutStatStruct         // Static structure
                        ,DT                              // Process scheduling time DT
                       );

    /* Is tester demand active for the actuator ? */
    if (ATS_GetStatus(AltIO_O_D_ATS) == ATS_ST_ACT )
    {
       /* Update the signal quality to indicate tester intervention */
       stDSQ = DSM_QUAL_TESTER;
    }

    /* Check if power stage is to be shut-down */
    if (  ((DevLib_stPwrStgEnaCond & AltIO_stPsDisbl_C) > 0)
        ||(SrvB_GetBit(AltIO_DigOutStatStruct.stPrevTstRslt, DEVLIB_DIO_SHTOFF_BP) != 0))
    {
        /* Call the DIO shut-off function */
        Dio_SwitchOffFunc(AltIO_O_D);

        /* Output message status is zero  */
        stAlt = FALSE;

        /* Signal quality is INVALID */
        stDSQ = DSM_QUAL_INVALID;
    }
    else
    {
        /* Out put the final digital output to the powerstage*/
        Dio_Set (
                 AltIO_O_D,
                 stAlt              /* Digital Output */
                );
    }

/**************************************************************************************************/
/*                                                                                                */
/*                               UPDATE MESSAGE                                                   */
/*                                                                                                */
/**************************************************************************************************/

    AltIO_stPs = stAlt;

    /* Return the value passed to the actuator to the ATS function */
    ATS_UpdActrVal8 (stAlt, AltIO_O_D_ATS);

    /* Report the Signal Quality to the DSM */
    DSM_RepSignalQuality(DSQ_AltIOActr,stDSQ);

/**************************************************************************************************/
/*

                                                                                         */
/*                                READING ALTERNATOR LOAD                                         */
/*                                                                                                */
/**************************************************************************************************/
    /* Check if the alternator load is not available over CAN */
    #if (ALTIO_SWTHWORCAN_SY != ALTIO_CAN_SEL)

    if( (ALTIO_SWTHWORCAN_SY == ALTIO_HW_SEL)
        #if(ALTIO_SWTHWORCAN_SY == ALTIO_HWANDCAN_SEL)
           || (AltIO_swtPwrCAN_C == 0)
        #endif
      )
    {
        #if (PCP_SY == 1)
        Pwm_GetGenLoad( &Altload );
        #else
        tmpAltload.Pwmin_rDutycycle = Altload.Pwmin_rDutycycle;
        tmpAltload.Pwmin_stSignal   = Altload.Pwmin_stSignal;
        Pwm_In(AltIO_I_P, &tmpAltload);
        Altload.Pwmin_rDutycycle    = tmpAltload.Pwmin_rDutycycle;
        Altload.Pwmin_stSignal      = tmpAltload.Pwmin_stSignal;
        #endif /* (#PCP_SY == 1) */

        /******************************************************************************************/
        /*                                CHECK WHETHER ALTERNATOR EXCITED                        */
        /******************************************************************************************/

        if( stAltExcitement == FALSE ) /* not excited and control value goes LOW */
        {
            if( stAlt == FALSE )
            {
                stAltExcitement = !FALSE;
            }

        }

        /* Update the measurment point */
        AltIO_dcycUnFltLoad_mp = (sint16)(Altload.Pwmin_rDutycycle);

        /******************************************************************************************/
        /*                                FILTER THE PWM SIGNAL                                   */
        /******************************************************************************************/
        AltIO_dcycFltLoad = SrvX_PT1S16( (sint32)Altload.Pwmin_rDutycycle,
                                   &AltPT1state,
                                   AltIO_tiPT1_C,
                                   DT);


        /******************************************************************************************/
        /*                                SRC                                                     */
        /******************************************************************************************/

        if( stAltExcitement == !FALSE)
        {
            AltIO_rAlt = DevLib_SRCMnMx(
                                         AltIO_dcycFltLoad,           /* Filtered value                 */
                                         DFC_AltIOLdSRCMin,     /* DFC for SRC min error          */
                                         DFC_AltIOLdSRCMax,     /* DFC for SRC max error          */
                                         &AltIO_SRCData,        /* constant data structure for SRC*/
                                         AltIO_rTransf_CUR,     /* Transformation curve           */
                                         DT                     /* Process time period            */
                                      );

        }
        else
        {
            /* if alternator not excited do not perform SRC */
            DSM_ResetDebounce(DFC_AltIOLdSRCMin);
            DSM_ResetDebounce(DFC_AltIOLdSRCMax);
        }
    }
    #endif

    #if(ALTIO_SWTHWORCAN_SY != ALTIO_HW_SEL)
        AltIO_swtPwrCAN = AltIO_swtPwrCAN_C;
    #endif

    #if (ALTIO_SWTHWORCAN_SY != ALTIO_HW_SEL)

    /* Check if the alternator load is available over CAN */
    if( (ALTIO_SWTHWORCAN_SY == ALTIO_CAN_SEL)
        #if(ALTIO_SWTHWORCAN_SY == ALTIO_HWANDCAN_SEL)
           || (AltIO_swtPwrCAN_C != 0)
        #endif
      )
    {
        if(AltIO_swtPwrCAN > 1)
        {
           rAltLoad = Com_rAltLoadBEM;
           stCANOK =  DSM_GetDscPermission(FId_AltIOBEMDef);
        }
        else
        {
           rAltLoad = Com_rAltLoad;
           stCANOK = DSM_GetDscPermission(FId_AltIOCANDef);
        }

        /* updating alternator load with CAN value */
        /* AltIO is with DTY_CYC_RES and Com message is with PRC_RES, so conversion is required */
        AltIO_rAlt = SrvB_MulDiv16 (rAltLoad, DTY_CYC_RES_REV, PRC_RES_REV) ;


        if (stCANOK)
        {
           if(AltIO_swtPwrCAN > 1)
           {
            /* MAX value error of CAN message */
            tmpMisra = DSM_DebRepCheck( DFC_AltIODef
                           , (Com_stAltLoadBEM) ?
                             DSM_FAULT_PERCENT_100
                           : DSM_FAULT_PERCENT_00
                           , 0
                           , (uint32)DT
                            );
           }
           else
           {
            /* MAX value error of CAN message */
            tmpMisra = DSM_DebRepCheck( DFC_AltIODef
                           , (Com_rAltLoad == MAXSINT16) ?
                             DSM_FAULT_PERCENT_100
                           : DSM_FAULT_PERCENT_00
                           , 0
                           , (uint32)DT
                            );
           }
        }
        else
        {
           DSM_ResetDebounce(DFC_AltIODef);
        }
    }
    #endif


    /******************************************************************************************/
    /*                               Evaluate FIDs for Transstage function                    */
    /******************************************************************************************/


    /* Check if the alternator load is not available over CAN */
    #if (ALTIO_SWTHWORCAN_SY != ALTIO_CAN_SEL)

    if( (ALTIO_SWTHWORCAN_SY == ALTIO_HW_SEL)
        #if(ALTIO_SWTHWORCAN_SY == ALTIO_HWANDCAN_SEL)
           || (AltIO_swtPwrCAN == 0)
        #endif
      )
    {
        /* Temporary defect ? */
        if (DSM_GetDscPermission(FId_AltIOFrzVal) == FALSE)
        {
            /* Final defect ? */
            if (DSM_GetDscPermission(FId_AltIORplVal) == FALSE)
            {
                SrvB_SetBit(stErr, FINAL_DEFECT);
            }
            SrvB_SetBit(stErr, TEMP_DEFECT);
        }
    }
    #endif /* end of reporting errors when HW is selected */

    /*  Check if the alternator load is available over CAN */
    #if (ALTIO_SWTHWORCAN_SY != ALTIO_HW_SEL)

    if( (ALTIO_SWTHWORCAN_SY == ALTIO_CAN_SEL)
           || (AltIO_swtPwrCAN != 0)
      )
    {
        if( AltIO_swtPwrCAN > 1)
        {
            /* when the can message has been received from some other ECU(BEM) */
            /* Temporary defect ? */
            if (DSM_GetDscPermission(FId_AltIOBEMFrzVal) == FALSE)
            {

                /* Final defect ? */
                if (DSM_GetDscPermission(FId_AltIOBEMRplVal) == FALSE)
                {
                    SrvB_SetBit(stErr, FINAL_DEFECT);
                }
                SrvB_SetBit(stErr, TEMP_DEFECT);
            }
        }
        else
        {
            /* Temporary defect ? */
            if (DSM_GetDscPermission(FId_AltIOCANFrzVal) == FALSE)
            {

                /* Final defect ? */
                if (DSM_GetDscPermission(FId_AltIOCANRplVal) == FALSE)
                {
                    SrvB_SetBit(stErr, FINAL_DEFECT);
                }
                SrvB_SetBit(stErr, TEMP_DEFECT);
            }
        }
    }
    #endif /* end of reporting errors when CAN is selected */



/**************************************************************************************************/
/*                                                                                                */
/*                               TRANSSTAGE FUNCTION                                              */
/*                                                                                                */
/**************************************************************************************************/

    /* Input value is set */
    AltIO_TransStageInput.InVal = AltIO_rAlt;

    /*  model value from inline function  */
    AltIO_TransStageInput.ModVal = NULL;

    /* Get the error status from DD through the inline function */
    AltIO_TransStageInput.stErr = stErr;

    /* output is generated based on the error status */
    AltIO_rAltLoad = DevLib_TransStage(
                                      &AltIO_TransStageState   /*    static state structure       */
                                     ,&AltIO_TransStageInput   /*    Input Structure              */
                                     ,&AltIO_TransStagePar     /*    Parameter Structure          */
                                     ,&AltIO_RmpSlp            /*    Ramp slopes                  */
                                     ,DT                       /*    Sampling time                */
                                    );

    stSigQ = AltIO_TransStageInput.stSig;

    /* Report DSM Signal Quality */
    DSM_RepSignalQuality(DSQ_AltIOLoad, stSigQ);

}
__PRAGMA_USE__CODE__elecdev__NormalSpeed__END
