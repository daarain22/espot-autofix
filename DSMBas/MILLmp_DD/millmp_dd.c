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


#include "millmp_dd_inf.h"

/*
 ******************************************************************************
 * Check for System Constants
 ******************************************************************************
 */
#ifndef MILLMP_SUPRT_ATS_SY
  #error >>>> 'MILLMP_SUPRT_ATS_SY' undefined!
#endif

#ifndef MILLMP_PWRSTG_SY
  #error >>>> 'MILLMP_PWRSTG_SY' undefined!
#endif

#ifndef DSMBAS_REINIMETHSELN_SC
  #error >>>> 'DSMBAS_REINIMETHSELN_SC' undefined!
#endif

/* Ensure that MILLMP_SUPRT_ATS_SY is zero */
#if MILLMP_SUPRT_ATS_SY > 0
  #error >>>> 'MILLMP_SUPRT_ATS_SY > 0' is not supported!
#endif

/* Ensure that MILLMP_PWRSTG_SY is zero */
#if MILLMP_PWRSTG_SY > 0
  #error >>>> 'MILLMP_PWRSTG_SY > 0' is not supported!
#endif





/*
 ******************************************************************************
 * Variables
 ******************************************************************************
 */
#if (MILLMP_PWRSTG_SY > 0)
/* Structure for power stage error handling */
DevLib_DigOutStat_t MILLmp_DigOutStatStruct;
#endif

__PRAGMA_USE__dsm__50ms_1s__RAM__x8__START
/* remaining time for switch of MIL state during MIL_BLINK */
uint8 MILLmp_tiRmnBln;

/* variable to store SyC state for the next raster */
#if (DSMBAS_REINIMETHSELN_SC == 0)
static uint8 mySyCstSubOld;
#endif

__PRAGMA_USE__dsm__50ms_1s__RAM__x8__END





/*
 ******************************************************************************
 * Processes
 ******************************************************************************
 */


/******************************************************************************
 * MILLmp_DD Process for initialization in IniDrv Task
 *
 * This process must be scheduled in IniDrv Task to ensure proper
 * initialization of the MilLmp_DD module.
 *
 * \param        void
 * \return       void
 * \seealso
 * \usedresources
 *****************************************************************************/
#if (DSMBAS_REINIMETHSELN_SC == 1)
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void MILLmp_DD_Proc_IniDrv(void)
{
    uint16 stReqOn;
    uint16 stReqBln;

    /* Normally MILLmp_stReqBln and stReqOn should not be changed during */
    /* run of IniDrv task. However since they can be changed by API      */
    /* the protection is required due to BSW is running in parallel to   */
    /* IniDrv task and there is no rule that BSW may not call this API.  */

    Cpu_SuspendInt();               /* Begin atomic */
    stReqOn = MILLmp_stReqOn;
    stReqBln = MILLmp_stReqBln;
    Cpu_ResumeInt();                /* End atomic */

    /* Initialize MILLmp_DD variables */
    MILLmp_tiRmnBln = 0;
    MILLmp_stMIL    = MILLMP_MILOFF;
    MILLmp_stPs     = FALSE;

    /* Calculate ErrLmp_stMIL from MILLmp variables */
    ErrLmp_stMIL = MILLmp_DD_ErrLmp_Adapt(MILLmp_stMIL, MILLmp_stPs, stReqOn, stReqBln);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
#endif


/******************************************************************************
 * MILLmp_DD Process for cyclic processing in 50ms Task
 *
 * This process must be scheduled in 50ms Task to ensure proper
 * operation of the MilLmp_DD module.
 *
 * Depending on the request information gathered by MILLmp_VD, this process
 * enables / disables the MIL via power stage or provides the message
 * to be send via CAN.
 * Additionally ATS intervention is performed here.
 *
 * \param        void
 * \return       void
 * \seealso
 * \usedresources
 *****************************************************************************/
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void MILLmp_DD_Proc_50ms(void)
{
    uint16 stReqOn;
    uint16 stReqBln;

    Cpu_SuspendInt();               /* Begin atomic */
    stReqOn = MILLmp_stReqOn;
    stReqBln = MILLmp_stReqBln;
    Cpu_ResumeInt();                /* End atomic */

#if (DSMBAS_REINIMETHSELN_SC == 0)
  if ((SyC_stSub == SYC_DRIVE) && (mySyCstSubOld != SYC_DRIVE))
    {
		/* Initialize MILLmp_DD variables */
		MILLmp_tiRmnBln = 0;
		MILLmp_stMIL    = MILLMP_MILOFF;
		MILLmp_stPs     = FALSE;

		/* Calculate ErrLmp_stMIL from MILLmp variables */
		ErrLmp_stMIL = MILLmp_DD_ErrLmp_Adapt(MILLmp_stMIL, MILLmp_stPs, stReqOn, stReqBln);
    }
    mySyCstSubOld = SyC_stSub;

#endif

    switch (SyC_stSub)
    {
        case SYC_DRIVE:
        {
#if (MILLMP_PWRSTG_SY > 0)
                /* state for power stage diagnosis */
                uint16 stPwrStgDiaDis;
#endif

                /* Check if a blink interval is currently running */
                if (MILLmp_tiRmnBln > 0)
                {
                    /* Decrement remaining time for current state in
                       blink interval */
                    MILLmp_tiRmnBln--;
                }

                /* New 'if' and not an 'else' here to directly react
                   if blink interval is over now. */
                if (MILLmp_tiRmnBln == 0)
                {
                    /* Get requested MIL state from MILLmp_VD */
                    MILLmp_stMIL = MILLmp_VD_GetMIL();

#if (MILLMP_SUPRT_ATS_SY > 0)
                    uint8 stMIL = MILLmp_stMIL;
                    /* call ATS function to allow tester intervention */
                    ATS_SubsVal8 (&stMIL, MILLmp_ATS_ID);
                    MILLmp_stMIL = stMIL;
#endif

                    /* Check final request status for MIL lamp */
                    if (MILLmp_stMIL == MILLMP_MILON)
                    {
                        /* MIL is requested ON */
                        /* Set boolean output state for MIL to TRUE */
                        MILLmp_stPs = TRUE;
                    }
                    else
                    {
                        if (MILLmp_stMIL == MILLMP_MILOFF)
                        {
                            /* MIL is requested OFF */
                            /* Set boolean output state for MIL to TRUE */
                            MILLmp_stPs = FALSE;
                        }
                        else
                        {
                            /* MIL is requested Blinking */
                            /* Toggle boolean output state and start new
                               timer for blinking period. */
                            MILLmp_stPs = !MILLmp_stPs;
                            MILLmp_tiRmnBln = MILLmp_stMIL;
                        }
                    }

                }

#if (MILLMP_PWRSTG_SY > 0)
                /* perform power stage diagnosis */
                stPwrStgDiaDis = DevLib_stPwrStgEnaCond & MILLmp_stPsMILDiaDisbl_C;

                DevLib_DigOutErrHndlr (Dio_GetErrorInfo (MILLmp_O_D),
                             (uint8)(stPwrStgDiaDis != FALSE),
                             MILLmp_O_D,
                             DFC_MILLmpSCB,
                             DFC_MILLmpSCG,
                             DFC_MILLmpOL,
                             DFC_MILLmpOT,
                             &MILLmp_DigOutPar_C,
                             &MILLmp_DigOutStatStruct,
                             DT);


                /* Check if power stage output can be performed */
                if (
#if (MILLMP_SUPRT_ATS_SY > 0)
                    /* ATS active and mode to bypass power stage diagnosis is set */
                    /* (in this case tester requests an output not depending on  */
                    /* calibration or power stage diagnosis result)              */
                    (
                     ( ATS_GetStatus(MILLmp_ATS_ID) == ATS_ST_ACT )
                     &&
                     ( ERRLMP_ATSINTVMOD_SY == DE_ATSINTVMOD_SHOFFBYP )
                    )
                    ||
#endif
                    (
                       /* no disable of power stage by calibration of Enable Condition */
                       ( (DevLib_stPwrStgEnaCond & MILLmp_stPwrStgEnaCond_C) == 0 )
                       &&
                       /* power stage diagnosis did not detect an error */
                       ( SrvB_GetBit(MILLmp_DigOutStatStruct.stPrevTstRslt, DEVLIB_DIO_SHTOFF_BP) == FALSE )
                    )
                   )
                {
                    /* power stage output possible */
                    /* Perform power stage output regarding MIL request */
                    Dio_Set (MILLmp_O_D, MILLmp_stPs);
                }
                else
                {
                    /* power stage output not possible */
                    /* Perform switchOff command and set status variables to MIL off */
                    Dio_SwitchOffFunc (MILLmp_O_D);
                    MILLmp_stMIL = MILLMP_MILOFF;
                    MILLmp_stPs = FALSE;
                }
#endif

#if (MILLMP_SUPRT_ATS_SY > 0)
                /* send the current output value to ATS */
                ATS_UpdActrVal8 (MILLmp_stMIL, MILLmp_ATS_ID);
#endif

            /* Calculate ErrLmp_stMIL from MILLmp variables */
            ErrLmp_stMIL = MILLmp_DD_ErrLmp_Adapt(MILLmp_stMIL, MILLmp_stPs, stReqOn, stReqBln);
        }
        break;

        case SYC_POSTDRIVE:
        {
            /* disable the MIL in postdrive */
          MILLmp_stPs  = FALSE;
          MILLmp_stMIL = MILLMP_MILOFF;

#if (MILLMP_PWRSTG_SY > 0)
            /* Switch off power stage */
          Dio_SwitchOffFunc (MILLmp_O_D);
#endif

#if (MILLMP_SUPRT_ATS_SY > 0)
            /* send the current output value to ATS */
            ATS_UpdActrVal8 (MILLmp_stMIL, MILLmp_ATS_ID);
#endif

          /* Calculate ErrLmp_stMIL from MILLmp variables */
          ErrLmp_stMIL = MILLmp_DD_ErrLmp_Adapt(MILLmp_stMIL, MILLmp_stPs, stReqOn, stReqBln);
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
 * MILLmp_DD Function MILLmp_DD_ErrLmpAdapt
 *
 * This function calculates the variable ErrLmp_stMIL from data of MILLmp
 * modules to support legacy Diesel implementations.
 * It is called in 50ms task.
 *
 * \param        stMIL: status of MIL lamp(ON/OFF/BLINKING)
 * \param        stPs: status of lamp switch(ON/OFF)
 * \param        stReqOn: request for MIL ON
 * \param        stReqOn: request for MIL BLINK
 * \return       result of ErrLmp_stMIL(uint8)
 * \seealso
 * \usedresources
 *****************************************************************************/
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint8 MILLmp_DD_ErrLmp_Adapt (uint8 stMIL, bool stPs, uint16 stReqOn, uint16 stReqBln)
{
    uint8 stReq = 0;

    /* ErrLmp_stMIL Bit 0: Internal continuous request */
    if ( (stReqOn & MILLMP_OWNECU_MSK) > 0)
    {
        /* DFES or DMDMIL request MIL_ON */
        stReq |= MILLMP_DD_MILON_INTREQ_MSK;
    }

    /* ErrLmp_stMIL Bit 1: Internal blinking request */
    if ( (stReqBln & MILLMP_OWNECU_MSK) > 0)
    {
        /* DFES or DMDMIL request MIL_BLINK */
        stReq |= MILLMP_DD_MILBLN_INTREQ_MSK;
    }

    /* ErrLmp_stMIL Bit 2: External continuous request */
    if ( (stReqOn & (uint16)(~MILLMP_OWNECU_MSK)) > 0)
    {
        /* external ECU request MIL_ON */
        stReq |= MILLMP_DD_MILON_EXTREQ_MSK;
    }

    /* ErrLmp_stMIL Bit 3: External blinking request */
    if ( (stReqBln & (uint16)(~MILLMP_OWNECU_MSK)) > 0)
    {
        /* external ECU request MIL_BLINK */
        stReq |= MILLMP_DD_MILBLN_EXTREQ_MSK;
    }

    /* ErrLmp_stMIL Bit 4: Lamptest running */
    if (MILLmp_VD_GetSt() & MILLMP_VISTST_MSK)
    {
        stReq |= MILLMP_DD_MILTST_MSK;
    }

    /* ErrLmp_stMIL Bit 5: Not Used / Reserved */

    /* ErrLmp_stMIL Bit 6: Current lamp state */
    if (stPs)
    {
        stReq |= MILLMP_DD_MILON_MSK;
    }

    /* ErrLmp_stMIL Bit 7: Lamp state blinking */
    if ((stMIL != MILLMP_MILOFF) && (stMIL != MILLMP_MILON))
    {
        stReq |= MILLMP_DD_MILBLN_MSK;
    }

    /* Write result to ErrLmp_stMIL */
    return(stReq);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
