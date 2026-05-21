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
#include "pspg_ddco_inf.h"
#include "reset.h"

void PSPG_DDCo_Proc_Ini (void);
#if((PSP_SWTDIGORPWM_SY == PSP_DIGOUTPUT)||(PSP_SWTDIGORPWM_SY == PSP_DIGANDPWM))
void PSPG_DDCo_Proc (void);
#endif
#if((PSP_SWTDIGORPWM_SY == PSP_PWMOUTPUT)||(PSP_SWTDIGORPWM_SY == PSP_DIGANDPWM))
void PSPG_DDPWMCo_Proc (void);
#endif

#if((PSP_SWTDIGORPWM_SY == PSP_DIGOUTPUT)||(PSP_SWTDIGORPWM_SY == PSP_DIGANDPWM))
static SrvB_SWTmrS16 tmrSwtOnDly;
static SrvB_SWTmrS16 tmrInlSwtOnDly;
#endif

#if((PSP_SWTDIGORPWM_SY == PSP_PWMOUTPUT)||(PSP_SWTDIGORPWM_SY == PSP_DIGANDPWM))
static DevLib_PWMOutStat_t PSP_PWMOutStat;    /* Static variable for psp power stage          */
static SrvB_SWTmrS16 tmrSCGDet;               /* Timer for SCG duration                       */
static SrvB_SWTmrS16 tmrfirstpulldown;        /* Timer for delay to set testedflags of PSP-electronicdevice  */
static uint8  stPrevPSPErr;                   /* previous error reported by fan controller    */
static uint8  numPSPErr;                      /* number of error messages from fan controller */
static sint32 tmrStrtDisblErr6;               /* Timer for Turnoff delay                      */
static bool   stFirstPullDownTimer;           /* Timer execution status                       */
static bool   stKPEErrDetected;               /* KPE error detected during driving cycle      */
#endif

/*
 ***************************************************************************************************
 *
 * Created     : 1999/03/02  K5/ESC3 - Aberle
 *
 * Description : This process is the device driver for the electrical pre-supply pump. It
 *               includes the following:
 *
 *                  1. Carry out the diagnostics with library function including sending test
 *                     impulse at SCB error
 *                  2. Output the fuel pump signal
 *
 *
 * Remarks     : none
 *
 * Exceptions  : none
 *
 ***************************************************************************************************
 */

void PSPG_DDCo_Proc_Ini (void)
{
#if((PSP_SWTDIGORPWM_SY == PSP_DIGOUTPUT)||(PSP_SWTDIGORPWM_SY == PSP_DIGANDPWM))
    /* No initialisation of Pins thus no toggle on output pin */
    SrvB_StartSWTmrS16(&tmrSwtOnDly);
    SrvB_StartSWTmrS16(&tmrInlSwtOnDly);
#endif
#if((PSP_SWTDIGORPWM_SY == PSP_PWMOUTPUT)||(PSP_SWTDIGORPWM_SY == PSP_DIGANDPWM))
        stFirstPullDownTimer = FALSE;  /* timer not finished yet        */
#endif
#if(((PSP_SWTDIGORPWM_SY == PSP_PWMOUTPUT)||(PSP_SWTDIGORPWM_SY == PSP_DIGANDPWM)) && (CMBTYP_SY == CMBTYP_DS))
        tmrStrtDisblErr6 = SrvB_Mul32(PSP_tiStrtDisblErr6OffDly_C, TIME_DEB_10MS);
#endif
}


#if((PSP_SWTDIGORPWM_SY == PSP_DIGOUTPUT)||(PSP_SWTDIGORPWM_SY == PSP_DIGANDPWM))
void PSPG_DDCo_Proc (void)
{
#if(PSP_SWTDIGORPWM_SY == PSP_DIGOUTPUT)
    static DevLib_DigOutStat_t PSP_DigOutStatStructInl;/* structure for power stage error handling */
    sint16 rPsInlineATSDio;                           /*ATS value via DIO port for inline-supply pump*/
#endif

#if(PSP_SWTDIGORPWM_SY == PSP_DIGANDPWM)
    static DevLib_PWMOutStat_t PSP_PWMOutStatDio;     /* Static variable for psp power stage      */
    sint16 rPSPSPOutDio;                               /*ATS value via PWM port for inline-supply pump*/
#endif
    static DevLib_DigOutStat_t PSP_DigOutStatStruct;  /* structure for power stage error handling */
    sint16 rPsATSDio;                                 /* ATS value for pre-supply pump            */
    uint16 stPwrStgDiaDis;                             /* powerstage diagnosis status check        */
    uint16 stPwrStgDiaDisInl;                          /* powerstage diagnosis status check        */
    uint8 stDSQ;                                      /* local variable for signal quality        */
    uint8 stDSQInline;                                /* local variable for signal quality        */
    bool  stPs;                                       /* output value for pre-supply pump         */
    bool  stPsInline;                                 /* output value for inline-supply pump      */


    /*Initilaize the local variable */
    stPs = FALSE;
    stPsInline = FALSE;
    rPsATSDio = DTY_CYC_MIN;
#if(PSP_SWTDIGORPWM_SY == PSP_DIGOUTPUT)
    rPsInlineATSDio = DTY_CYC_MIN;
#endif

#if(PSP_SWTDIGORPWM_SY == PSP_DIGANDPWM)
    rPSPSPOutDio = DTY_CYC_MIN;                        /*Initialize the local variable          */
#endif

    stDSQ = DSM_QUAL_ALL_OK;                          /* Initialize the signal quality to be OK */
    stDSQInline = DSM_QUAL_ALL_OK;                    /* Initialize the signal quality to be OK */

#if(PSP_SWTDIGORPWM_SY == PSP_DIGANDPWM)
 if (PSP_swtPWMPmp_C == PSP_DIGOUTPUT)
 {
#endif
    stPs = PSP_VDCoDig ();                               /* get state from virtual device            */
    stPsInline = PSP_VDCoInl ();                      /* get state from virtual device            */

    /* Delay turning on after ECU initialisation                                                  */
    if (!SrvB_TestSWTmrS16(&tmrSwtOnDly))
    {
        if (SrvB_DiffSWTmrS16(&tmrSwtOnDly) >= PSP_tiSwtOnDly_C)
        {
            SrvB_StopSWTmrS16(&tmrSwtOnDly);
        }
        else
        {
            /* Delay not elapsed, do not activate PSP                                             */
            stPs = FALSE;
        }
    }
    if (!SrvB_TestSWTmrS16(&tmrInlSwtOnDly))
    {
        if (SrvB_DiffSWTmrS16(&tmrInlSwtOnDly) >= PSP_tiInlSwtOnDly_C)
        {
            SrvB_StopSWTmrS16(&tmrInlSwtOnDly);
        }
        else
        {
            /* Delay not elapsed, do not activate Inline-PSP                                      */
            stPsInline = FALSE;
        }
    }

#if(PSP_SWTDIGORPWM_SY == PSP_DIGANDPWM)
    /*  Digital out via a PWM port  */

    if (stPsInline != FALSE)
    {
       rPSPSPOutDio = PSP_rPSInlineOn_C;
    }
    else
    {
       rPSPSPOutDio = PSP_rPSInlineOff_C;
    }
#endif

    /* Substitute the request status with actuator test (if active) request value */
    ATS_SubsVal (&rPsATSDio, PSP_O_P_ATS);
#if (PSP_SWTDIGORPWM_SY == PSP_DIGOUTPUT)
    /* Substitute the request status with actuator test (if active) request value */
    ATS_SubsVal (&rPsInlineATSDio, PSPINL_O_P_ATS);
#elif (PSP_SWTDIGORPWM_SY == PSP_DIGANDPWM)
    /* Substitute the request status with actuator test (if active) request value */
    ATS_SubsVal (&rPSPSPOutDio, PSPINL_O_P_ATS);            /* actuator test intervention               */
#endif

    /* Is tester demand active for the actuator ? */
    if (ATS_GetStatus(PSP_O_P_ATS) == ATS_ST_ACT )
    {
        stPs = (bool)((rPsATSDio < DTY_CYC_50) ? FALSE : TRUE);
    }

#if (PSP_SWTDIGORPWM_SY == PSP_DIGOUTPUT)
    /* Is tester demand active for the actuator ? */
    if (ATS_GetStatus(PSPINL_O_P_ATS) == ATS_ST_ACT )
    {
        stPsInline = (bool)((rPsInlineATSDio < DTY_CYC_50) ? FALSE : TRUE);

    }

#elif (PSP_SWTDIGORPWM_SY == PSP_DIGANDPWM)
    /* Is tester demand active for the actuator ? */
    if (ATS_GetStatus(PSPINL_O_P_ATS) == ATS_ST_ACT )
    {
        rPSPSPOutDio = (sint16)((rPSPSPOutDio < DTY_CYC_50) ? PSP_rPSInlineOff_C : PSP_rPSInlineOn_C);
              stPsInline = (bool)((rPSPSPOutDio < DTY_CYC_50) ? FALSE : TRUE);
    }
#endif

    stPwrStgDiaDis = (DevLib_stPwrStgEnaCond & PSP_stPsDiaDisbl_C);
                                                      /* check if diagnosis should be disabled    */
    stPwrStgDiaDisInl = (DevLib_stPwrStgEnaCond & PSP_stInlPsDiaDisbl_C);
                                                      /* check if diagnosis should be disabled    */

    DevLib_DigOutErrHndlr (Dio_GetErrorInfo(PSP_O_D), /* diagnosis information for the powerstage */
                       (uint8) (stPwrStgDiaDis != FALSE), /* switch to disable powerstage diagnosis   */
                       (Dio_Signal_t)PSP_O_D,         /* digital output signal name               */
                       DFC_PSPSCB,                    /* DFC for short circuit to battery error   */
                       DFC_PSPSCG,                    /* DFC for short circuit to ground error    */
                       DFC_PSPOL,                     /* DFC for open load error                  */
                       DFC_PSPOvrTemp,                /* DFC for over temperature error           */
                       &PSP_DigOut,                   /* parameter structure                      */
                       &PSP_DigOutStatStruct,         /* static structure                         */
                       DT );                          /* process scheduling time DT               */

#if (PSP_SWTDIGORPWM_SY == PSP_DIGOUTPUT)
    DevLib_DigOutErrHndlr (Dio_GetErrorInfo(PSPINL_O_D), /* diagnosis information for the powerstage */
                       (uint8) (stPwrStgDiaDisInl != FALSE), /* switch to disable powerstage diagnosis   */
                       (Dio_Signal_t)PSPINL_O_D,         /* digital output signal name               */
                       DFC_PSPInlineSCB,              /* DFC for short circuit to battery error   */
                       DFC_PSPInlineSCG,              /* DFC for short circuit to ground error    */
                       DFC_PSPInlineOL,               /* DFC for open load error                  */
                       DFC_PSPInlineOvrTemp,          /* DFC for over temperature error           */
                       &PSP_DigOutInline,             /* parameter structure                      */
                       &PSP_DigOutStatStructInl,      /* static structure                         */
                       DT );                          /* process scheduling time DT               */

#elif (PSP_SWTDIGORPWM_SY == PSP_DIGANDPWM)
    /* Call the device library for powerstage error handling */
    DevLib_PWMOutErrHndlr(&rPSPSPOutDio,                     /* pointer for the output duty cycle    */
                          (uint8) (stPwrStgDiaDisInl != FALSE), /* powerstage diagnosis status          */
                          BattU_facCor,                      /* battery correction factor            */
                          KPE_O_P,                           /* PWM output signal name               */
                          DFC_PSPInlineSCB,              /* DFC for short circuit to battery error   */
                          DFC_PSPInlineSCG,              /* DFC for short circuit to ground error    */
                          DFC_PSPInlineOL,               /* DFC for open load error                  */
                          DFC_PSPInlineOvrTemp,          /* DFC for over temperature error           */
                          &PSP_PwmOut,                    /* Diagnosis parameters                 */
                          &PSP_PWMOutStatDio,                /* Static structure                     */
                          DT );                          /* process scheduling time DT               */
#endif

    /* Is tester demand active for the actuator ? */
    if (ATS_GetStatus(PSP_O_P_ATS) == ATS_ST_ACT )
    {
        /* Update the signal quality to indicate tester intervention */
        stDSQ = DSM_QUAL_TESTER;
    }

    /* Is tester demand active for the actuator ? */
    if (ATS_GetStatus(PSPINL_O_P_ATS) == ATS_ST_ACT )
    {
        /* Update the signal quality to indicate tester intervention */
        stDSQInline = DSM_QUAL_TESTER;
    }

#if(PSP_SWTDIGORPWM_SY == PSP_DIGANDPWM)
 }
#endif


#if(PSP_SWTDIGORPWM_SY == PSP_DIGANDPWM)
    if(PSP_swtPWMPmp_C == PSP_PWMOUTPUT)
    {
       /* Delay not elapsed, do not activate PSP                                             */
        stPs = FALSE;
       /* Delay not elapsed, do not activate Inline-PSP                                      */
        stPsInline = FALSE;
        stDSQ = DSM_QUAL_INVALID;                     /* Signal quality is INVALID                */
        stDSQInline = DSM_QUAL_INVALID;               /* Signal quality is INVALID                */
    }
#endif

#if(PSP_SWTDIGORPWM_SY == PSP_DIGANDPWM)
 if (PSP_swtPWMPmp_C == PSP_DIGOUTPUT)
 {
#endif

   /*  MISRA RULE 12.4 VIOLATION:
       despite MISRA'S comment there aren't any side effects here */
    if ((((bool)(DevLib_stPwrStgEnaCond & PSP_stPsDisbl_C)) /* deactivation condition powerstage   */
        || (SrvB_GetBitU8_B(PSP_DigOutStatStruct.stPrevTstRslt, DEVLIB_DIO_SHTOFF_BP) != 0))
        && (!(ATS_GetStatus(PSP_O_P_ATS) == ATS_ST_ACT )))/* If the actuator needs to be disabled */
    {
        Dio_SwitchOffFunc ((Dio_Signal_t)PSP_O_D);    /* call the DIO shut-off function           */
        stDSQ = DSM_QUAL_INVALID;                     /* Signal quality is INVALID                */
        stPs = FALSE;                                 /* set output value to zero                 */
    }
    else
    {                                                 /* outputs fuel pump signal                 */
        /* MISRA RULE 43, 49 VIOLATION: These are in the scope of HWE */
        Dio_Set (PSP_O_D,                             /* selected power stage                     */
             stPs);                                   /* output value                             */
    }

    /* Conversion from digital to PWM before sending to ATS function */
    rPsATSDio = (sint16)((stPs == FALSE) ? DTY_CYC_MIN : DTY_CYC_MAX);

    /* Return the value passed to the actuator to the ATS function */
    ATS_UpdActrVal (rPsATSDio, PSP_O_P_ATS);


#if (PSP_SWTDIGORPWM_SY == PSP_DIGOUTPUT)

   /*  MISRA RULE 12.4 VIOLATION:
       despite MISRA'S comment there aren't any side effects here */
    if ((((bool)(DevLib_stPwrStgEnaCond & PSP_stInlPsDisbl_C)) /* deactivation condition powerstage   */
        || (SrvB_GetBitU8_B(PSP_DigOutStatStructInl.stPrevTstRslt, DEVLIB_DIO_SHTOFF_BP) != 0))
        && (!(ATS_GetStatus(PSPINL_O_P_ATS) == ATS_ST_ACT ))) /* If the actuator needs to be disabled */
    {
        Dio_SwitchOffFunc ((Dio_Signal_t)PSPINL_O_D);    /* call the DIO shut-off function           */
        stDSQInline = DSM_QUAL_INVALID;               /* Signal quality is INVALID                */
        stPsInline = FALSE;                           /* set output value to zero                 */
    }
    else
    {                                                 /* outputs fuel pump signal                 */
        /* MISRA RULE 43, 49 VIOLATION: These are in the scope of HWE */
        Dio_Set (PSPINL_O_D,                             /* selected power stage                     */
             stPsInline);                             /* output value                             */
    }

    /* Conversion from digital to PWM before sending to ATS function */
    rPsInlineATSDio = (sint16)((stPsInline == FALSE) ? DTY_CYC_MIN : DTY_CYC_MAX);
    /* Return the value passed to the actuator to the ATS function */
    ATS_UpdActrVal (rPsInlineATSDio, PSPINL_O_P_ATS);

#elif (PSP_SWTDIGORPWM_SY == PSP_DIGANDPWM)

   /*  MISRA RULE 12.4 VIOLATION:
       despite MISRA'S comment there aren't any side effects here */
    if ((((bool)(DevLib_stPwrStgEnaCond & PSP_stInlPsDisbl_C)) /* deactivation condition powerstage   */
        || (SrvB_GetBitU8_B(PSP_PWMOutStatDio.stPrevTstRslt, DEVLIB_SHTOFF_BP) != 0))
        && (!(ATS_GetStatus(PSPINL_O_P_ATS) == ATS_ST_ACT ))) /* If the actuator needs to be disabled */
    {
        Pwmout_SwitchOffFunc (KPE_O_P);               /* call the PWM shut-off function           */
        stDSQInline = DSM_QUAL_INVALID;               /* Signal quality is INVALID                */
        rPSPSPOutDio = PSP_rPSInlineOff_C;            /* set output value to off duty cycle       */
        stPsInline = FALSE;                           /* Set output value to zero                 */
    }
    else
    {                                                 /* outputs fuel pump signal                 */
        Pwm_Out(KPE_O_P,                              /* selected power stage                     */
                rPSPSPOutDio,                            /* output value                             */
                &PSP_Pwm);
    }

    /* Return the value passed to the actuator to the ATS function */
    ATS_UpdActrVal(rPSPSPOutDio, PSPINL_O_P_ATS);
#endif

#if(PSP_SWTDIGORPWM_SY == PSP_DIGANDPWM)
 }
#endif

    /* Report the Signal Quality to the DSM */
    DSM_RepSignalQuality(DSQ_PSPActr,stDSQ);

    /* Report the Signal Quality to the DSM */
    DSM_RepSignalQuality(DSQ_PSPInlineActr,stDSQInline);

    PSP_stPs = stPs;                               /* actuator output value                    */
    PSP_stPsInline = stPsInline;                /* actuator output value                    */

#if (PSP_SWTDIGORPWM_SY == PSP_DIGANDPWM)
    PSP_rPSPSPOutDio_mp= rPSPSPOutDio;             /*Check the value of PWM pin                */
#endif

}
#endif

#if((PSP_SWTDIGORPWM_SY == PSP_PWMOUTPUT)||(PSP_SWTDIGORPWM_SY == PSP_DIGANDPWM))
void PSPG_DDPWMCo_Proc (void)
{
    sint16 rPSPSPOut;
    sint16 tiDiffSCG;
    uint8  stDSQ;                                 /* local variable for signal quality            */
    uint8  stPSPErr;
    uint16  stPwrStgDiaDis;
    uint8  cntErr;
    uint8  stPSPErr6;

#if(CMBTYP_SY == CMBTYP_DS)
    uint8  stStrtDisblErr6;
    bool   stDvolLim;   /* status Variable needed for DS GS variant switch */
    sint16 facCldStrt = 0;                        // init neccessary to pass compiler
    sint16 rCldStrt;
#endif

    stPSPErr6 = FALSE;

    stDSQ = DSM_QUAL_ALL_OK;                          /* Initialize the signal quality to be OK   */

    /* check if diagnosis should be disabled    */
    stPwrStgDiaDis = (DevLib_stPwrStgEnaCond & PSP_stPsDiaDisbl_C);

#if(PSP_SWTDIGORPWM_SY == PSP_DIGANDPWM)
if (PSP_swtPWMPmp_C == PSP_PWMOUTPUT)
{
#endif

#if(CMBTYP_SY == CMBTYP_GS)
#if (FLSPLG_VAR_SY == 3)  // VW
if (   (PSP_stEnaPspOffCrash_C == 1)
   &&  (GET_B_airbag_msg)
   )
{
    rPSPSPOut = PSP_rPspOffCrash_C;
}
else
{
    rPSPSPOut = PSPCtl_rDem;
}
#else
    rPSPSPOut = PSPCtl_rDem;
#endif
#else
    {
        sint32 tRmp  = (sint32)PSP_tCor;

        // determine fuel temperature correction (returns tCor in "Kelvin" to ease subsequent arithmetics)
        sint16 tDiff = SrvB_Sub_S32S32_S16(FuelT_tFlSys, EnvT_tSens);
        sint16 tCor  = PSP_tCor_MAP_Get(Epm_nEng, tDiff);
        PSP_tDiff_mp = tDiff;

        (void)SrvX_RampSwitch( SrvB_Sub_S32S32_S16(FuelT_tFlSys, tCor),          // corrected temp. for PCV-mode
                               FuelT_tFlSys,                            // temp as provided by FuelT_tFlSys
                               (Rail_stCtlLoop == RAIL_CTL_PCV),        // ramp activation condition
                               &PSP_dtRmp,                              // ramp parameters
                               &tRmp,                                   // resulting "current" fuel temp
                               &PSP_stRmp,                              // ramp status
                               DT );                                    // sample time
        PSP_tCor = (sint16)tRmp;

        // conversion from l/h to dtycyc
        rPSPSPOut = PSP_rCnv_MAP_Get(PSPCtl_dvolDem, PSP_tCor);
    }

    PSP_rCnv_mp     = rPSPSPOut;

    facCldStrt = PSP_facCldStrt_MAP_Get(Epm_nEng, FuelT_tFlSys);
    rCldStrt = PSP_rCldStrt_MAP_Get(Epm_nEng, InjCtl_qSetUnBal);
    if (facCldStrt != FACT_ZERO)
    {
        sint16 rPSPSPOutCor = SrvB_Sub_S32S32_S16(rPSPSPOut, rCldStrt);
        rPSPSPOutCor = SrvB_MulDiv_S32S32S32_S16(rPSPSPOutCor, facCldStrt, FACT_RES_REV);
        rPSPSPOutCor = SrvB_Sub_S32S32_S16(rPSPSPOut, rPSPSPOutCor);
        rPSPSPOut = SrvB_Max_S16(rPSPSPOut, rPSPSPOutCor);
    }
    else
    {
        // do nothing
    }
    PSP_rCldStrt_mp = rCldStrt;
    PSP_facCldStrt_mp = facCldStrt;
#endif

    rPSPSPOut       = SrvB_RangeLimiter_S16(rPSPSPOut,PSP_rPSPMinOn_C,PSP_rPSPMaxOn_C);
    PSP_rCnvLim_mp  = rPSPSPOut;


    /* Call the device library for powerstage error handling */
    DevLib_PWMOutErrHndlr(&rPSPSPOut,                     /* pointer for the output duty cycle    */
                          (uint8) (stPwrStgDiaDis != FALSE), /* powerstage diagnosis status          */
                          BattU_facCor,                   /* battery correction factor            */
                          KPE_O_P,                        /* PWM output signal name               */
                          DFC_PSPSCB,                     /* DFC for short circuit to battery     */
                          DFC_PSPSCG,                     /* DFC for short circuit to ground      */
                          DFC_PSPOL,                      /* DFC for open load                    */
                          DFC_PSPOvrTemp,                 /* DFC for over temperature             */
                          &PSP_PwmOut,                    /* Diagnosis parameters                 */
                          &PSP_PWMOutStat,                /* Static structure                     */
                          DT
                         );

#if(CMBTYP_SY == CMBTYP_DS)
    rPSPSPOut = PSP_VDCoPwm (rPSPSPOut);                 /* get state from virtual device            */
    stDvolLim = (PSPCtl_dvolDem <= PSP_dvolLim_C);
    /* check if powerstage should be disabled */
    if ((bool)(((DevLib_stPwrStgEnaCond & PSP_stPsDisbl_C)!= 0) || stDvolLim))
    {
        stDSQ = DSM_QUAL_INVALID;                     /* Signal quality is INVALID                */
        rPSPSPOut = PSP_rPSPOff_C;                    /* set output value to off duty cycle       */
    }
    /* Check if MoCSOP is Active */
    if((bool)(((DevLib_stPwrStgEnaCond & PSP_stMoCSOPDisbl_C)!= 0)
       && stDvolLim))                                     {
        stDSQ = DSM_QUAL_REDUCED;                     /* Signal quality is REDUCED                */
        rPSPSPOut = PSP_rPSPPsOff_C;                  /* Set the calibrated dutycycle as output   */
    }
#else
    /* check if powerstage should be disabled */
    if ((bool)((DevLib_stPwrStgEnaCond & PSP_stPsDisbl_C)!= 0))
    {
        stDSQ = DSM_QUAL_INVALID;                     /* Signal quality is INVALID                */
        rPSPSPOut = PSP_rPSPOff_C;                    /* set output value to off duty cycle       */
    }
    /* Check if MoCSOP is Active */
    if((bool)((DevLib_stPwrStgEnaCond & PSP_stMoCSOPDisbl_C)!= 0))                                     {
        stDSQ = DSM_QUAL_REDUCED;                     /* Signal quality is REDUCED                */
        rPSPSPOut = PSP_rPSPPsOff_C;                  /* Set the calibrated dutycycle as output   */
    }
#endif

    ATS_SubsVal (&rPSPSPOut, PSP_O_P_ATS);            /* actuator test intervention               */

    /* Is tester demand active for the actuator ? */
    if (ATS_GetStatus(PSP_O_P_ATS) == ATS_ST_ACT)
    {
        rPSPSPOut = SrvB_RangeLimiter_S16(rPSPSPOut, PSP_PwmOut.rMin_C, PSP_PwmOut.rMax_C);
        stDSQ = DSM_QUAL_TESTER;
    }

   /*  MISRA RULE 12.4 VIOLATION:
       despite MISRA'S comment there aren't any side effects here */
    if (((SrvB_GetBitU8_B(PSP_PWMOutStat.stPrevTstRslt, DEVLIB_SHTOFF_BP) != 0))
        && (!(ATS_GetStatus(PSP_O_P_ATS) == ATS_ST_ACT )))/* If the actuator needs to be disabled */
    {
        Pwmout_SwitchOffFunc (KPE_O_P);               /* call the PWM shut-off function           */
        stDSQ = DSM_QUAL_INVALID;                     /* Signal quality is INVALID                */
        rPSPSPOut = PSP_rPSPOff_C;                    /* set output value to off duty cycle       */
    }
    else
    {                                                 /* outputs fuel pump signal                 */
        Pwm_Out(KPE_O_P,                              /* selected power stage                     */
                rPSPSPOut,                            /* output value                             */
                &PSP_Pwm);
    }

    /* Return the value passed to the actuator to the ATS function */
    ATS_UpdActrVal(rPSPSPOut, PSP_O_P_ATS);

    /* Report the Signal Quality to the DSM */
    DSM_RepSignalQuality(DSQ_PSPActr,stDSQ);

    PSP_rPs = rPSPSPOut;                           /* actuator output value                    */
#if(PSP_SWTDIGORPWM_SY == PSP_DIGANDPWM)
 }
#endif

/**************************************************************************************************/
/*  Diagnosis of the KPE errors                                                                   */
/**************************************************************************************************/
#if(PSP_SWTDIGORPWM_SY == PSP_DIGANDPWM)
 if (PSP_swtPWMPmp_C == PSP_PWMOUTPUT)
 {
#endif

#if(CMBTYP_SY == CMBTYP_DS)
    stStrtDisblErr6 = (uint8) ( (facCldStrt > FACT_ZERO) || (FuelT_tFlSys < PSP_tFlDisblErr6_C) );

    /* (turnoff) delay for disabling of Err6 i.c.o. Coldstart */
    PSP_stStrtDisblErr6 = (uint8) SrvX_TrnOffDlyBoolean_B(stStrtDisblErr6,
                                                 &tmrStrtDisblErr6,
                                                 SrvB_Mul_S32S32_S32(PSP_tiStrtDisblErr6OffDly_C, TIME_DEB_10MS),
                                                 DT);
#endif


    if(DSM_GetDscPermission(FId_PSPPsErr) && !stPwrStgDiaDis &&
       (rPSPSPOut >= PSP_rPSPMinOn_C) && (rPSPSPOut <= PSP_rPSPMaxOn_C))
    {

        if(SrvB_GetBitU8_B(PSP_PWMOutStat.stPrevTstRslt, DEVLIB_SCG_BP))
        {
            /* Is NO powerstge specific error already present / detected / being debounced  and the   */
            /* software timer is not running                                                          */
            if (SrvB_TestSWTmrS16(&tmrSCGDet))
            {
                /* SCG detected for the first time - Start the software timer for SCG detected */
                SrvB_StartSWTmrS16 (&tmrSCGDet);
            }
        }
        else  /* no SCG error detected */
        {
            if (!SrvB_TestSWTmrS16(&tmrSCGDet))
            {
                /* Get the time duration for which SCG was present */
                tiDiffSCG = SrvB_DiffSWTmrS16 (&tmrSCGDet);
                /* Stop the timer for SCG duration check */
                SrvB_StopSWTmrS16(&tmrSCGDet);
                /* measuring point for SCG duration */
                PSP_tiPSPErr_mp = tiDiffSCG;

                stPSPErr = 0;

                for (cntErr=0;cntErr<PSP_NUMERR_SY;cntErr++)
                {
                    /*  MISRA RULE 12.4 VIOLATION:
                        despite MISRA'S comment there aren't any side effects here */
                    if(SrvB_IntervalClosed_S32_B( SrvB_Sub_S32S32_S16(PSP_tiPSPErrDef_CA[cntErr],PSP_tiPSPTol_C)
                                       ,tiDiffSCG
                                       ,SrvB_Add_S32S32_S16(PSP_tiPSPErrDef_CA[cntErr],PSP_tiPSPTol_C)))
                    {
                        SrvB_SetBitU8(&stPSPErr,cntErr);

                        if(stPSPErr != stPrevPSPErr)
                        {
                            /* Reset error counter */
                            numPSPErr = 0;
                        }
                        stPrevPSPErr = stPSPErr;

                        if(numPSPErr < MAXUINT8)
                        {
                            numPSPErr++;
                        }

                        // Disable DFC_PSPErr6 for PSP_tiStrtDisblErr6_C since engine start
                        if((cntErr == 6) && (PSP_swtStrtDisblErr6_C != FALSE))

                        {
                            // Prevent setting a fault if the engine went from cranking to running
                            if( (CoEng_tiNormal > PSP_tiStrtDisblErr6_C) &&
                                (CoEng_st == COENG_RUNNING) &&
                                (PSP_stStrtDisblErr6 == FALSE) )

                            {
                                if ((numPSPErr>=PSP_ctErrDeb_C))
                                {

                                   DSM_RepCheck( DSM_DFCArray(DFC_PSPErr,cntErr)
                                          ,DSM_FAULT_PERCENT_100
                                          ,DSM_TST_READY
                                          ,DSM_DEBOUNCE_PERCENT_100
                                          ,0
                                          );

                                   stKPEErrDetected = TRUE;  /* flag to prevent healing during a driving cycle */
                                                          /* needed to cover different KPE behaviour        */
                                }
                                else
                                {
                                      /* do nothing */
                                }

                            }
                            else
                            {
                                // Prevent an increment of numPSPErr, if DFC_PSPErr6 is disabled
                                numPSPErr = 0;
                            }
                            // DFC status without engine start deactivation
                            stPSPErr6 = TRUE;
                        }
                        else
                        {
                            if ((numPSPErr>=PSP_ctErrDeb_C))
                            {
                                DSM_RepCheck( DSM_DFCArray(DFC_PSPErr,cntErr)
                                     ,DSM_FAULT_PERCENT_100
                                     ,DSM_TST_READY
                                     ,DSM_DEBOUNCE_PERCENT_100
                                     ,0
                                     );

                                stKPEErrDetected = TRUE;  /* flag to prevent healing during a driving cycle */
                                                          /* needed to cover different KPE behaviour        */

                            }
                            else
                            {
                                /* do nothing */
                            }

                        }
                    }
                    else
                    {
                        if((cntErr == 6) && (PSP_swtStrtDisblErr6_C != FALSE))
                        {
                            /*  Prevent setting tested flag if the engine went from cranking to running etc.   */
                            if( (CoEng_tiNormal > PSP_tiStrtDisblErr6_C) &&
                                (CoEng_st == COENG_RUNNING) &&
                                (PSP_stStrtDisblErr6 == FALSE))

                            {
                                DSM_RepCheck( DSM_DFCArray(DFC_PSPErr,cntErr)
                                     ,DSM_FAULT_PERCENT_00
                                     ,DSM_TST_READY
                                     ,DSM_DEBOUNCE_PERCENT_00
                                     ,0
                                     );
                            }
                        }
                        else
                        {
                            DSM_RepCheck( DSM_DFCArray(DFC_PSPErr,cntErr)
                                 ,DSM_FAULT_PERCENT_00
                                 ,DSM_TST_READY
                                 ,DSM_DEBOUNCE_PERCENT_00
                                 ,0
                                 );
                        }
                    }
                }
                /* Measuring point for error type */
                PSP_stPSPErr_mp = stPSPErr;
                /* Measuring point for error counter */
                PSP_numPSPErr_mp = numPSPErr;
            }
            else /* no SCG error detected and no timer for SCG duration running  */
            {
                /* Tested flag may be set only if its ensured that PSP-electronic device (KPE) */
                /* does no pull down of the signal due to errors */
                if (stFirstPullDownTimer == FALSE)
                {
                   if (SrvB_TestSWTmrS16(&tmrfirstpulldown))
                   {
                       SrvB_StartSWTmrS16 (&tmrfirstpulldown);
                   }
                   else /* pulldown detection timer already running */
                   {
                       if (SrvB_DiffSWTmrS16(&tmrfirstpulldown) > PSP_tiFirstPullDown_C)
                       {
                          SrvB_StopSWTmrS16(&tmrfirstpulldown);
                          stFirstPullDownTimer = TRUE;            /* timer may not be started twice */

                       }
                   }
                }
                else  /* pulldowntimer has finished, now tested ok flags can be set  */
                {
                   if ((Reset_Env.xId == SWRESET_POWERON_E) && (stKPEErrDetected == FALSE))
                      /* ensure that an error from psp-electronic devices which are not permanently pull down the */
                      /* PWM to ground, is not healed after Kl.15 off/on without mainrelay off and */
                      /* is not healed after an error found during this driving cycle */
                   {
                       for (cntErr=0;cntErr<PSP_NUMERR_SY;cntErr++)
                       {
                           if((cntErr == 6) && (PSP_swtStrtDisblErr6_C != FALSE))
                           {
                               /*  Prevent setting tested flag if the engine went from cranking to running etc.   */
                               if( (CoEng_tiNormal > PSP_tiStrtDisblErr6_C) &&
                                   (CoEng_st == COENG_RUNNING) &&
                                   (PSP_stStrtDisblErr6 == FALSE))

                               {
                                   DSM_RepCheck( DSM_DFCArray(DFC_PSPErr,cntErr)
                                        ,DSM_FAULT_PERCENT_00
                                        ,DSM_TST_READY
                                        ,DSM_DEBOUNCE_PERCENT_00
                                        ,0
                                        );
                               }
                           }
                           else
                           {
                               DSM_RepCheck( DSM_DFCArray(DFC_PSPErr,cntErr)
                                    ,DSM_FAULT_PERCENT_00
                                    ,DSM_TST_READY
                                    ,DSM_DEBOUNCE_PERCENT_00
                                    ,0
                                    );
                           }
                       }
                   }
                }


            }
        }
    }
    else
    {
        /* Stop the timer for SCG duration check */
        SrvB_StopSWTmrS16(&tmrSCGDet);
        stPSPErr = 0;
    }
#if(PSP_SWTDIGORPWM_SY == PSP_DIGANDPWM)
 }
#endif
    PSP_stPSPErr6_mp = stPSPErr6;
}
#endif

#ifndef CMBTYP_GS
#error >>>> 'CMBTYP_GS' undefined!
#endif
#ifndef PSP_PWMOUTPUT
#error >>>> 'PSP_PWMOUTPUT' undefined!
#endif
