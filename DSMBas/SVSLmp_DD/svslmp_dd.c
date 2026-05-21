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

#include "svslmp_dd_inf.h"

/*
 ******************************************************************************
 * Check for System Constants
 ******************************************************************************
 */

#ifndef SVSLMP_SUPRT_ATS_SY
  #error >>>> 'SVSLMP_SUPRT_ATS_SY' undefined!
#endif

#ifndef SVSLMP_PWRSTG_SY
  #error >>>> 'SVSLMP_PWRSTG_SY' undefined!
#endif

#ifndef SVSLMP_DISPSUPRT_SC
  #error >>>> 'SVSLMP_DISPSUPRT_SC' undefined!
#endif

#ifndef CMBTYP_SY
  #error >>>> 'CMBTYP_SY' undefined!
#endif

#ifndef CMBTYP_DS
  #error >>>> 'CMBTYP_DS' undefined!
#endif

#ifndef CMBTYP_GS
  #error >>>> 'CMBTYP_GS' undefined!
#endif


#ifndef DSMBAS_REINIMETHSELN_SC
  #error >>>> 'DSMBAS_REINIMETHSELN_SC' undefined!
#endif

/*
 ******************************************************************************
 * Variables
 ******************************************************************************
 */
#if (SVSLMP_PWRSTG_SY > 0)
/* Structure for power stage error handling */
DevLib_DigOutStat_t SVSLmp_DigOutStatStruct;
#endif

__PRAGMA_USE__dsm__50ms_1s__RAM__x8__START
/* remaining time for switch of SVS state during SVS_BLINK */
uint8 SVSLmp_tiRmnBln;

/* local copy of system state */
#if (DSMBAS_REINIMETHSELN_SC == 0)
static uint8 mySyCstSubOld;
#endif


#if (SVSLMP_DISPSUPRT_SC >0)
uint8 SVSLmp_tiRmnBln_Disp;
#endif
__PRAGMA_USE__dsm__50ms_1s__RAM__x8__END




/*
 ******************************************************************************
 * Processes
 ******************************************************************************
 */


/******************************************************************************
 * SVSLmp_DD Process for initialization in IniDrv Task
 *
 * This process must be scheduled in IniDrv Task to ensure proper
 * initialization of the SVSLmp_DD module.
 *
 * \param        void
 * \return       void
 * \seealso
 * \usedresources
 *****************************************************************************/
#if (DSMBAS_REINIMETHSELN_SC == 1)
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void SVSLmp_DD_Proc_IniDrv(void)
{
    uint16 stReqBln;
    uint16 stReqOn;

    /* Normally SVSLmp_stReqBln and stReqOn should not be changed during */
    /* run of IniDrv task. However since they can be changed by API      */
    /* the protection is required due to BSW is running in parallel to   */
    /* IniDrv task and there is no rule that BSW may not call this API.  */

    Cpu_SuspendInt();               /* Begin atomic */
    stReqBln = SVSLmp_stReqBln;
    stReqOn = SVSLmp_stReqOn;
    Cpu_ResumeInt();                /* End atomic */

    /* Initialize SVSLmp_DD variables */
    SVSLmp_tiRmnBln = 0;
    SVSLmp_stSVS    = SVSLMP_SVSOFF;
    SVSLmp_stPs     = FALSE;

#if (CMBTYP_SY == CMBTYP_DS)
    if(SVSLmp_swtSVSEquGlwLmp_C != FALSE)
    {
      ErrLmp_stOrdGlwLmp = SVSLmp_stPs;
    }
#endif

    /* Calculate ErrLmp_stSVS from SVSLmp variables */
    ErrLmp_stSVS = SVSLmp_DD_ErrLmp_Adapt(SVSLmp_stSVS, SVSLmp_stPs, stReqOn, stReqBln);

#if (SVSLMP_DISPSUPRT_SC >0)
    SVSLmp_tiRmnBln_Disp = 0;
    SVSLmp_stSVS_Disp = SVSLMP_SVSOFF;
    SVSLmp_stPs_Disp = FALSE;
#endif
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
#endif


/******************************************************************************
 * SVSLmp_DD Process for cyclic processing in 50ms Task
 *
 * This process must be scheduled in 50ms Task to ensure proper
 * operation of the SVSLmp_DD module.
 *
 * Depending on the request information gathered by SVSLmp_VD, this process
 * activates / deactivates the SVS via powerstage or provides the message
 * to be send via CAN.
 * Additionally ATS intervention is performed here.
 *
 * \param        void
 * \return       void
 * \seealso
 * \usedresources
 *****************************************************************************/
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void SVSLmp_DD_Proc_50ms(void)
{
    uint16 stReqBln;
    uint16 stReqOn;

    Cpu_SuspendInt();               /* Begin atomic */
    stReqBln = SVSLmp_stReqBln;
    stReqOn = SVSLmp_stReqOn;
    Cpu_ResumeInt();                /* End atomic */

#if (DSMBAS_REINIMETHSELN_SC == 0)
  if ((SyC_stSub == SYC_DRIVE) && (mySyCstSubOld != SYC_DRIVE))
    {

		/* Initialize SVSLmp_DD variables */
		SVSLmp_tiRmnBln = 0;
		SVSLmp_stSVS    = SVSLMP_SVSOFF;
		SVSLmp_stPs     = FALSE;

		#if (CMBTYP_SY == CMBTYP_DS)
		if(SVSLmp_swtSVSEquGlwLmp_C != FALSE)
		{
		  ErrLmp_stOrdGlwLmp = SVSLmp_stPs;
		}
	    #endif

        /* Calculate ErrLmp_stSVS from SVSLmp variables */
         ErrLmp_stSVS = SVSLmp_DD_ErrLmp_Adapt(SVSLmp_stSVS, SVSLmp_stPs, stReqOn, stReqBln);

		#if (SVSLMP_DISPSUPRT_SC >0)
			SVSLmp_tiRmnBln_Disp = 0;
			SVSLmp_stSVS_Disp = SVSLMP_SVSOFF;
			SVSLmp_stPs_Disp = FALSE;
		#endif
    }
    mySyCstSubOld = SyC_stSub;

#endif


  switch (SyC_stSub)
    {
        case SYC_DRIVE:
        {
#if (SVSLMP_PWRSTG_SY > 0)
                /* state for powerstage diagnosis */
                uint16 stPwrStgDiaDis;
#endif

                /* Check if a blink interval is currently running */
                if (SVSLmp_tiRmnBln > 0)
                {
                    /* Decrement remaining time for current state in
                       blink interval */
                    SVSLmp_tiRmnBln--;
                }

                /* New 'if' and not an 'else' here to directly react
                   if blink interval is over now. */
                if (SVSLmp_tiRmnBln == 0)
                {
                    /* Get requested SVS status from SVSLmp_VD */
                    SVSLmp_stSVS = SVSLmp_VD_GetSVS();

#if (SVSLMP_SUPRT_ATS_SY > 0)
                    uint8 stSVS;
                    stSVS = SVSLmp_stSVS;
                    /* call ATS function to allow tester intervention  */
                    ATS_SubsVal8 (&stSVS, SVSLmp_ATS_ID);
                    SVSLmp_stSVS = stSVS;
#endif
                    /* Blinking generator: convert lamp status (on/off/blinking)
                        to lamp switching status (on/off ) */
                    SVSLmp_stPs = SVSLmp_DD_stSVS2stSWT(SVSLmp_stSVS, SVSLmp_stPs, &SVSLmp_tiRmnBln);


#if (CMBTYP_SY == CMBTYP_DS)
                    if(SVSLmp_swtSVSEquGlwLmp_C != FALSE)
                    {
                        /* SVS lamp output through glow lamp */
                        ErrLmp_stOrdGlwLmp = SVSLmp_stPs;
                        /* this message must be ored by GlwLamp  */
                    }
                    else
#endif
                    {
#if (SVSLMP_PWRSTG_SY > 0)
                /* SVS lamp output through powerstage */
                /* perform powerstage diagnosis */
                    stPwrStgDiaDis = DevLib_stPwrStgEnaCond & SVSLmp_stPsSVSDiaDisbl_C;
                    DevLib_DigOutErrHndlr (Dio_GetErrorInfo (SVSLmp_O_D),
                             (uint8)(stPwrStgDiaDis != FALSE),
                             SVSLmp_O_D,
                             DFC_SVSLmpSCB,
                             DFC_SVSLmpSCG,
                             DFC_SVSLmpOL,
                             DFC_SVSLmpOT,
                             &SVSLmp_DigOutPar_C,
                             &SVSLmp_DigOutStatStruct,
                             DT);


                        /* Check if powerstage output can be activated */
                    if (
#if (SVSLMP_SUPRT_ATS_SY > 0)
                            /* ATS active and mode to bypass powerstage diagnosis is set */
                            /* (in this case tester requests an output not depending on  */
                            /* calibration or power stage diagnosis result)              */
                            (
                             ( ATS_GetStatus(SVSLmp_ATS_ID) == ATS_ST_ACT )
                             &&
                             ( ERRLMP_ATSINTVMOD_SY == DE_ATSINTVMOD_SHOFFBYP )
                            )
                            ||
#endif
                            (
                                /* no disable of powerstage by calibration of Enable Condition */
                                ( ( DevLib_stPwrStgEnaCond & SVSLmp_stPwrStgEnaCond_C) == 0 )
                                &&
                                /* powerstage diagnosis did not detect any error */
                                ( SrvB_GetBit(SVSLmp_DigOutStatStruct.stPrevTstRslt, DEVLIB_DIO_SHTOFF_BP) == FALSE)
                             )
                            )
                        {
                            /* Powerstage output possible */
                            /* Perform powerstage output regarding SVS request */
                            Dio_Set (SVSLmp_O_D, SVSLmp_stPs);
                        }
                        else
                        {
                            /* Powerstage output not possible */
                            /* Perform switchOff command and set status variables to SVS off */
                            Dio_SwitchOffFunc (SVSLmp_O_D);
                            SVSLmp_stSVS = SVSLMP_SVSOFF;
                            SVSLmp_stPs = FALSE;
                        }
#endif

#if (SVSLMP_SUPRT_ATS_SY > 0)
                        /* send the current output value to ATS */
                        ATS_UpdActrVal8 (SVSLmp_stSVS, SVSLmp_ATS_ID);
#endif
                    }
                }

                /* SVS lamp output through CAN to instrument panel controller */

                /* calculate ErrLmp_stSVS from SVSLmp variables */
                ErrLmp_stSVS = SVSLmp_DD_ErrLmp_Adapt(SVSLmp_stSVS, SVSLmp_stPs, stReqOn, stReqBln);

#if (SVSLMP_DISPSUPRT_SC >0)
                /* Pictograph in the display concept: there is no support for the combination with
                    power stage, or for the combination with ATS intervention. */

                /* Check if a blink interval is currently running */
                if (SVSLmp_tiRmnBln_Disp > 0)
                {
                    /* Decrement remaining time for current state in
                       blink interval */
                    SVSLmp_tiRmnBln_Disp--;
                }

                /* New 'if' and not an 'else' here to directly react
                   if blink interval is over now. */
                if (SVSLmp_tiRmnBln_Disp == 0)
                {
                    /* Get requested SVS status from SVSLmp_VD */
                    SVSLmp_stSVS_Disp = SVSLmp_VD_GetSVS_Disp();

                    /* Blinking generator: convert lamp status (on/off/blinking)
                        to lamp switching status (on/off ) */
                    SVSLmp_stPs_Disp = SVSLmp_DD_stSVS2stSWT(SVSLmp_stSVS_Disp, SVSLmp_stPs_Disp, &SVSLmp_tiRmnBln_Disp);
                }
#endif
        }
        break;

        case SYC_POSTDRIVE:
        {
          /* disable the SVS in postdrive */
          SVSLmp_stPs = FALSE;
            SVSLmp_stSVS = SVSLMP_SVSOFF;

#if (CMBTYP_SY == CMBTYP_DS)
      if(SVSLmp_swtSVSEquGlwLmp_C != FALSE)
      {
        ErrLmp_stOrdGlwLmp = SVSLmp_stPs;
      }
#endif

#if (SVSLMP_PWRSTG_SY > 0)
      /* Switch off powerstage */
            Dio_SwitchOffFunc (SVSLmp_O_D);
#endif

#if (SVSLMP_SUPRT_ATS_SY > 0)
            /* send the current output value to ATS */
            ATS_UpdActrVal8 (SVSLmp_stSVS, SVSLmp_ATS_ID);
#endif

      /* Calculate ErrLmp_stSVS from SVSLmp variables */
            ErrLmp_stSVS = SVSLmp_DD_ErrLmp_Adapt(SVSLmp_stSVS, SVSLmp_stPs, stReqOn, stReqBln);

#if (SVSLMP_DISPSUPRT_SC >0)
             SVSLmp_stPs_Disp = FALSE;
          SVSLmp_stSVS_Disp = SVSLMP_SVSOFF;
#endif
        }
        break;

        default:
        {
            /* nothing to do */
        }
        break;
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END






/*
 ******************************************************************************
 * Functions
 ******************************************************************************
 */

/******************************************************************************
 * SVSLmp_DD Function SVSLmp_DD_ErrLmpAdapt
 *
 * This function calculates the variable ErrLmp_stSVS from data of SVSLmp
 * modules to support legacy Diesel implementations.
 * It is called in IniDrv and 50ms task.
 *
 * \param       stSVS:  status of SVS lamp (on/off/blinking)
 * \param       stPs:   status of lamp switch (on/off)
 * \param       stReqOn requests for SVS_ON
 * \param       stReqBln requests for SVS_BLINK
 * \return      result for ErrLmp_stSVS
 * \seealso
 * \usedresources
 *****************************************************************************/
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint8 SVSLmp_DD_ErrLmp_Adapt (uint8 stSVS, bool stPs, uint16 stReqOn, uint16 stReqBln)
{
    uint8 stReq = 0;

    /* ErrLmp_stSVS Bit 0: Internal continuous request */
    if ( (stReqOn & SVSLMP_OWNECU_MSK) > 0)
    {
        /* DFES or DMDSVS request SVS_ON */
        stReq |= SVSLMP_DD_SVSON_INTREQ_MSK;
    }

    /* ErrLmp_stSVS Bit 1: Internal blinking request */
    if ( (stReqBln & SVSLMP_OWNECU_MSK) > 0)
    {
        /* DFES or DMDSVS request SVS_BLINK */
        stReq |= SVSLMP_DD_SVSBLN_INTREQ_MSK;
    }

    /* ErrLmp_stSVS Bit 2: External continuous request */
    if ( (stReqOn & (uint16)(~SVSLMP_OWNECU_MSK)) > 0)
    {
        /* external ECU request SVS_ON */
        stReq |= SVSLMP_DD_SVSON_EXTREQ_MSK;
    }

    /* ErrLmp_stSVS Bit 3: External blinking request */
    if ( (stReqBln & (uint16)(~SVSLMP_OWNECU_MSK)) > 0)
    {
        /* external ECU request SVS_BLINK */
        stReq |= SVSLMP_DD_SVSBLN_EXTREQ_MSK;
    }

    /* ErrLmp_stSVS Bit 4: Lamptest running */
#if (CMBTYP_SY == CMBTYP_GS)
    if (MILLmp_VD_GetSt() & MILLMP_VISTST_MSK)
#else
    if (SVSLmp_VD_GetSt() & SVSLMP_VISTST_MSK)
#endif
    {
        stReq |= SVSLMP_DD_SVSTST_MSK;
    }

    /* ErrLmp_stSVS Bit 5: Not Used / Reserved */

    /* ErrLmp_stSVS Bit 6: Current lamp state */
    if (stPs)
    {
        stReq |= SVSLMP_DD_SVSON_MSK;
    }

    /* ErrLmp_stSVS Bit 7: Lamp state blinking */
    if ((stSVS != SVSLMP_SVSOFF) && (stSVS != SVSLMP_SVSON))
    {
        stReq |= SVSLMP_DD_SVSBLN_MSK;
    }

    /* Write result to ErrLmp_stSVS */
    return (stReq);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END




/******************************************************************************
 * SVSLmp_DD Function SVSLmp_DD_stSVS2stSWT
 *
 * This function calculates the current switching status (on/off) of SVS lamp
 * in terms of requested lamp status stSVS (on/off/blinking) and the remaining
 * time tiRmnBln for blinking.
 * It is called in 50ms task.
 *
 * \param       stSVS:  status of SVS lamp (on/off/blinking)
 * \param       stPs:   current status of lamp switch (on/off)
 * \param       tiRmnBln:  pointer to remaining blinking time
 * \return      stPs:   resulting status of lamp switch (on/off)
 * \seealso
 * \usedresources
 *****************************************************************************/
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
bool SVSLmp_DD_stSVS2stSWT(uint8 stSVS, bool stPs, uint8 *tiRmnBln)
{
    if (stSVS == SVSLMP_SVSON)
    {
    /* SVS is requested ON */
        /* Set boolean output state for SVS to TRUE */
        stPs = TRUE;
    }
    else
    {
        if (stSVS == SVSLMP_SVSOFF)
        {
      /* SVS is requested OFF */
            /* Set boolean output state for SVS to TRUE */
            stPs = FALSE;
        }
        else
        {
            /* SVS is requested Blinking */
            /* Toggle boolean output state and start new
               timer for blinking period. */
            stPs = !stPs;
            *tiRmnBln = stSVS;
        }
    }
    return (stPs);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

