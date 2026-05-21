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


#include "svslmp_vd_inf.h"

/*
 ******************************************************************************
 * Check for System Constants
 ******************************************************************************
 */

/* Ensure that DSHBTESTSUPRT_SC is zero, because inhibit limits for FID
   are not available for this version. */
#ifndef DSHBTESTSUPRT_SC
  #error >>>> 'DSHBTESTSUPRT_SC' not defined!!!
#endif

#if DSHBTESTSUPRT_SC > 0
  #error >>>> 'DSHBTESTSUPRT_SC > 0' is not supported!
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

#ifndef SVSLMP_DISPSUPRT_SC
  #error >>>> 'SVSLMP_DISPSUPRT_SC' undefined!
#endif

#ifndef DSMBAS_REINIMETHSELN_SC
  #error >>>> 'DSMBAS_REINIMETHSELN_SC' undefined!
#endif

/*
 ******************************************************************************
 * Variables
 ******************************************************************************
 */

__PRAGMA_USE__dsm__50ms_1s__RAM__x8__START
#if (CMBTYP_SY == CMBTYP_DS)
/* state of the state machine */
uint8 SVSLmp_stSt;
/* remaining state time [general timer] */
uint8 SVSLmp_tiRmnSt;
#endif

/* SVS state (output based on current state) */
uint8 SVSLmp_stSVSWoTstr;

/* variable to store T15 status for next raster */
#if (DSMBAS_REINIMETHSELN_SC == 0)
static uint8 mySyCstSubOld;
#endif

#if (SVSLMP_DISPSUPRT_SC >0)
uint8 SVSLmp_stSt_Disp;
uint8 SVSLmp_stSVSWoTstr_Disp;
#endif
__PRAGMA_USE__dsm__50ms_1s__RAM__x8__END


/* SVS on and blinking requests from DFES and external ECUs */
MEMLAY_USE_ENVRAM (uint16, SVSLmp_stReqOn);
MEMLAY_USE_ENVRAM (uint16, SVSLmp_stReqBln);


__PRAGMA_USE__dsm__50ms_1s__RAM__x16__START
#if (CMBTYP_SY == CMBTYP_DS)
/* SVS on and blinking requests from ECM without fault memory storage  */
uint16 SVSLmp_stExtrReqOn;
uint16 SVSLmp_stExtrReqBln;
#endif
__PRAGMA_USE__dsm__50ms_1s__RAM__x16__END





/*
 ******************************************************************************
 * Processes
 ******************************************************************************
 */

/******************************************************************************
 * SVSLmp_VD Process for initialization in IniDrv Task
 *
 * This process must be scheduled in IniDrv Task to ensure proper
 * initialization of the SVSLmp_VD module.
 *
 * \param        void
 * \return       void
 * \seealso
 * \usedresources
 *****************************************************************************/
#if (DSMBAS_REINIMETHSELN_SC == 1)
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void SVSLmp_VD_Proc_IniDrv (void)
{
    SVSLmp_VD_Init();
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
#endif


/******************************************************************************
 * SVSLmp_VD Process for cyclic processing in 200ms Task
 *
 * This process must be scheduled in 200ms Task to ensure proper
 * operation of the SVSLmp_VD module.
 *
 * It contains the general distinction for the different system states (before
 * T15 ON, while T15 ON and after T15 ON) and calls the respective functions
 * of SVSLmp_VD implementation
 *
 * \param        void
 * \return       void
 * \seealso
 * \usedresources
 *****************************************************************************/
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void SVSLmp_VD_Proc_200ms (void)
{
    uint8       state;
#if (DSMBAS_REINIMETHSELN_SC == 0)
  /* Check for broken after-run */
    if ((SyC_stSub == SYC_DRIVE) && (mySyCstSubOld != SYC_DRIVE))
    {
        SVSLmp_VD_Init();
    }
    mySyCstSubOld = SyC_stSub;
#endif

    switch (SyC_stSub)
    {
        case SYC_DRIVE:
        {
            SVSLmp_VD_DFESIn();
#if (CMBTYP_SY == CMBTYP_GS)
            /* For gasoline systems, no separate FSM for SVS lamp is needed */
                state = MILLmp_VD_GetSt();
#else
                SVSLmp_VD_StM ();
                state = SVSLmp_stSt;

                /* special case: SVS request redirected to Glow lamp */
                if ( SVSLmp_swtSVSEquGlwLmp_C != FALSE)
                {
                    SVSLmp_SetBlnGlwLmp();
                }
#endif
                SVSLmp_VD_multCalc(state, &SVSLmp_stSVSWoTstr, 0xFFFF);

#if (SVSLMP_DISPSUPRT_SC >0)
                /* With a pictogram in dashboard, a reduced FSM without visibility check
                is applied. The converted request due to redirection to glow lamp is excluded. */
                SVSLmp_VD_multCalc(SVSLmp_stSt_Disp, &SVSLmp_stSVSWoTstr_Disp, (uint16)(~SVSLMP_GLW_MSK));
#endif
        }
        break;

        case SYC_POSTDRIVE:
        {
#if (CMBTYP_SY == CMBTYP_DS)
            SVSLmp_stSt = SVSLMP_INACT_MSK;
#endif
            SVSLmp_stSVSWoTstr = SVSLMP_SVSOFF;
#if (SVSLMP_DISPSUPRT_SC >0)
            SVSLmp_stSt_Disp = SVSLMP_INACT_MSK;
            SVSLmp_stSVSWoTstr_Disp = SVSLMP_SVSOFF;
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
 * Interface Functions
 ******************************************************************************
 */

/******************************************************************************
 * SVSLmp_VD internal function SVSLmp_VD_multCalc
 *
 * This function calculates the state of the SVS lamp.
 * It is called cyclically by SVSLmp_VD_Proc_200ms in the 200ms task
 * if T15 is ON (system is in DRIVE state)
 *
 * \param
 * \return       void
 * \seealso
 * \usedresources
 *****************************************************************************/
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
static void SVSLmp_VD_multCalc (uint8 fsm_state, uint8* lamp_status, uint16 relevMsk)
{
    uint16 stReqBln;
    uint16 stReqOn;
    uint16 stExtrReqBln;
    uint16 stExtrReqOn;

    Cpu_SuspendInt();               /* Begin atomic */
    stReqBln = SVSLmp_stReqBln;
    stReqOn = SVSLmp_stReqOn;
    stExtrReqBln = SVSLmp_stExtrReqBln;
    stExtrReqOn = SVSLmp_stExtrReqOn;
    Cpu_ResumeInt();                /* End atomic */

#if (CMBTYP_SY == CMBTYP_GS)
    PARAM_UNUSED (relevMsk);
#endif

  /* check for state of the state machine */
  if ((fsm_state & SVSLMP_VISTST_MSK) > 0)
  {
        *lamp_status = SVSLMP_SVSON;
  }
  else  /* the state must be in DisErrSt now */
  {
#if (DSHBTESTSUPRT_SC >0)
        if ((Com_stDsplActrTst == FALSE)|| (!DSM_GetDscPermission(FId_SVSLmp_DsplActrTst)))
        /* Kombi test is not active */
#endif
      {
      /* SVS control according to the requests */
             if ((stReqBln > 0)
#if (CMBTYP_SY == CMBTYP_DS)
                /* Diesel optional function to collect direct SVS requests from various sources
                is implemented in DSM_Conf and interface given by SVSLmp_stExtrReqOn, SVSLmp_stExtrReqBln */
                    || ((stExtrReqBln & relevMsk) > 0 )

#endif
            )
             {
               *lamp_status = SVSLmp_tiBln_C;
             }
             else
             {
               if ((stReqOn > 0)
#if (CMBTYP_SY == CMBTYP_DS)
                /* Diesel optional function to collect direct SVS requests from various sources
                is implemented in DSM_Conf and interface given by SVSLmp_stExtrReqOn, SVSLmp_stExtrReqBln */
                    || ((stExtrReqOn & relevMsk) > 0 )
#endif
                )
               {
                 *lamp_status = SVSLMP_SVSON;
               }
               else
               {
                 *lamp_status = SVSLMP_SVSOFF;
               }
          }
       }
#if (DSHBTESTSUPRT_SC >0)
        else
         {
             /* Kombi test is active. Reset all switch on requests */
            *lamp_status = SVSLMP_SVSOFF;
         }
#endif
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END



/******************************************************************************
 * SVSLmp_VD interface function SVSLmp_VD_SetReq
 *
 * This function allows one single requestor to submit its continuous or
 * blinking SVS request to the SVSLmp_VD module.
 * Coding of the parameters:
 *   source: Each bit represents one ECU regarding to #defines provided in
 *           svslmp_vd_pub.h
 *   req:    Bit zero represents continuous and bit one represents blinking
 *           SVS request. Further bits are reserved and not used currently.
 *
 * \param        source: ECU this request belongs to
 *               req:    request status
 * \return       void
 * \seealso
 * \usedresources
 *****************************************************************************/
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void SVSLmp_VD_SetReq (uint16 source, uint8 req)
{
    /* save request */
  Cpu_SuspendInt();               /* Begin atomic */
    if ((req & SVSLMP_SVSON_MSK)>0)
    {
        SVSLmp_stReqOn |= source;
    }
    else
    {
        SVSLmp_stReqOn &= (uint16)~source;
    }
    if ((req & SVSLMP_SVSBLN_MSK)>0)
    {
        SVSLmp_stReqBln |= source;
    }
    else
    {
        SVSLmp_stReqBln &= (uint16)~source;
    }
  Cpu_ResumeInt();                /* End atomic */
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/******************************************************************************
 * SVSLmp_VD interface function SVSLmp_VD_GetSVS
 *
 * This function returns the current state of the SVS lamp.
 *
 * \param        void
 * \return       State of the SVS lamp (uint8)
 * \seealso
 * \usedresources
 *****************************************************************************/
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint8 SVSLmp_VD_GetSVS (void)
{
    return SVSLmp_stSVSWoTstr;
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/******************************************************************************
 * SVSLmp_VD interface function SVSLmp_VD_GetSt
 *
 * This function returns the current state of the SVSLmp_VD state machine.
 *
 * \param        void
 * \return       State of the SVSLmp_VD state machine (uint8)
 * \seealso
 * \usedresources
 *****************************************************************************/
 #if (CMBTYP_SY == CMBTYP_DS)
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint8 SVSLmp_VD_GetSt (void)
{
    return SVSLmp_stSt;
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
#endif


/******************************************************************************
 * SVSLmp_VD interface function SVSLmp_VD_GetExtOnReq
 *
 * This function returns the request register for continuous SVS requests of
 * external ECUs. Although there are bits in the return value reserved for
 * internal ECU, these bits will also be zero even if there is an internal
 * continuous SVS request present.
 *
 * \param        void
 * \return       Request register for continuous SVS
 *               requests of external ECUs (uint16)
 * \seealso
 * \usedresources
 *****************************************************************************/
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint16 SVSLmp_VD_GetExtOnReq(void)
{
    uint16 stReqOn;
    Cpu_SuspendInt();               /* Begin atomic */
    stReqOn = SVSLmp_stReqOn;
    Cpu_ResumeInt();                /* End atomic */
    return (stReqOn & (uint16)~SVSLMP_OWNECU_MSK);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/******************************************************************************
 * SVSLmp_VD interface function SVSLmp_VD_GetExtBlnReq
 *
 * This function returns the request register for blinking SVS requests of
 * external ECUs. Although there are bits in the return value reserved for
 * internal ECU, these bits will also be zero even if there is an internal
 * blinking SVS request present.
 *
 * \param        void
 * \return       Request register for blinking SVS
 *               requests of external ECUs (uint16)
 * \seealso
 * \usedresources
 *****************************************************************************/
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint16 SVSLmp_VD_GetExtBlnReq(void)
{
    uint16 stReqBln;
    Cpu_SuspendInt();               /* Begin atomic */
    stReqBln = SVSLmp_stReqBln;
    Cpu_ResumeInt();                /* End atomic */
    return (stReqBln & (uint16)~SVSLMP_OWNECU_MSK);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/******************************************************************************
 * SVSLmp_VD interface function SVSLmp_VD_ExistSVSOnReq
 *
 * This function returns in a boolean value, if there is a request for
 * continuous SVS by any internal or external ECU currently.
 *
 * \param        void
 * \return       Presence of a continuous SVS request (internal and external)
 * \seealso
 * \usedresources
 *****************************************************************************/
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
bool SVSLmp_VD_ExistSVSOnReq(void)
{
    uint16 stReqOn;
    Cpu_SuspendInt();               /* Begin atomic */
    stReqOn = SVSLmp_stReqOn;
    Cpu_ResumeInt();                /* End atomic */
    return (bool)(stReqOn > 0);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/******************************************************************************
 * SVSLmp_VD interface function SVSLmp_VD_ExistSVSBlnReq
 *
 * This function returns in a boolean value, if there is a request for
 * blinking SVS by any internal or external ECU currently.
 *
 * \param        void
 * \return       Presence of a blinking SVS request (internal and external)
 * \seealso
 * \usedresources
 *****************************************************************************/
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
bool SVSLmp_VD_ExistSVSBlnReq(void)
{
    uint16 stReqBln;
    Cpu_SuspendInt();               /* Begin atomic */
    stReqBln = SVSLmp_stReqBln;
    Cpu_ResumeInt();                /* End atomic */
    return (bool)(stReqBln > 0);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/******************************************************************************
 * SVSLmp_VD interface function SVSLmp_VD_UpdtExtSVSReq
 *
 * This function is used by DSMApl module FC: ExtEcuErrLampReq to submit the
 * continuous and blinking SVS request of all external ECUs to the  SVSLmp_VD
 * module by only one function call.
 *
 * \param  reqContns: Pointer to structure containing request and validity info
 *                    for continuous SVS requests of external ECUs
 *         reqBlink:  Pointer to structure containing request and validity info
 *                    for blinking SVS requests of external ECUs
 * \return       void
 * \seealso
 * \usedresources
 *****************************************************************************/
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void SVSLmp_VD_UpdtExtSVSReq( const SVSLmp_VD_LampReq * reqContns,
                const SVSLmp_VD_LampReq * reqBlink )
{

    /* selective update SVS modes according to the
       validity of the message received:
        bits representing valid external SVS requests are updated,
        bits representing invalid and internal SVS requests keep unchanged
    */

    Cpu_SuspendInt();                   /* Begin atomic */
    SVSLmp_stReqBln &= ((reqBlink->stReq) | (~(reqBlink->stVld)));
    SVSLmp_stReqBln |= ((reqBlink->stReq) & (reqBlink->stVld));

    SVSLmp_stReqOn &= ((reqContns->stReq) | (~(reqContns->stVld)));
    SVSLmp_stReqOn |= ((reqContns->stReq) & (reqContns->stVld));
  Cpu_ResumeInt();                    /* End atomic */

}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/******************************************************************************
 * SVSLmp_VD interface function SVSLmp_SetBlnGlwLmp
 *
 * This function converts SVS request submission from continuous to blinking if
 * a glow lamp services as SVS lamp. The considered requests, being selective
 * by calibration, are submitted by internal or external ECUs.
 *
 * \param       void
 * \return      void
 * \seealso
 * \usedresources
 *****************************************************************************/
#if (CMBTYP_SY == CMBTYP_DS)
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void SVSLmp_SetBlnGlwLmp(void)
{
    uint16 stReqOn;
    Cpu_SuspendInt();               /* Begin atomic */
    stReqOn = SVSLmp_stReqOn;
    Cpu_ResumeInt();                /* End atomic */

    if ( (stReqOn & SVSLmp_stEcuGlwLmp_C) > 0 )
  /* Presence of a continuous SVS request (internal and selected external)*/
    {
    /* Sys Lamp blinking */
      SVSLmp_VD_SetExtrReq(SVSLMP_GLW_MSK, SVSLMP_SVSBLN_MSK);
  }
  else
  {
        SVSLmp_VD_SetExtrReq(SVSLMP_GLW_MSK, SVSLMP_NOREQ_MSK);
  }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
#endif


/******************************************************************************
 * SVSLmp_VD interface function SVSLmp_VD_SetExtrReq
 *
 * This function is used by DSM_Conf and allows internal requests for special
 * application without fault memory storage, such as SVS blinking during
 * particle filter regeneration. The request submits its continuous or
 * blinking SVS request to the SVSLmp_VD module.
 * Coding of the parameters:
 *   source: Each bit represents one usage regarding to #defines provided in
 *           dsm_conf_pub.h
 *   req:    Bit zero represents continuous and bit one represents blinking
 *           SVS request. Further bits are reserved and not used currently.
 *
 * \param        source: ECU this request belongs to
 *               req:    request status
 * \return       void
 * \seealso
 * \usedresources
 *****************************************************************************/
 #if (CMBTYP_SY == CMBTYP_DS)
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void SVSLmp_VD_SetExtrReq (uint16 source, uint8 req)
{
    /* save request */
  Cpu_SuspendInt();               /* Begin atomic */
    if ((req & SVSLMP_SVSON_MSK)>0)
    {
        SVSLmp_stExtrReqOn |= source;
    }
    else
    {
        SVSLmp_stExtrReqOn &= (uint16)~source;
    }
    if ((req & SVSLMP_SVSBLN_MSK)>0)
    {
        SVSLmp_stExtrReqBln |= source;
    }
    else
    {
        SVSLmp_stExtrReqBln &= (uint16)~source;
    }
  Cpu_ResumeInt();                /* End atomic */
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
#endif


/******************************************************************************
 * SVSLmp_VD interface function SVSLmp_VD_GetSVS_Disp
 *
 * This function returns the current state of the SVS lamp which is an icon in
 * display of the dashboard.
 *
 * \param        void
 * \return       State of the SVS icon (uint8)
 * \seealso
 * \usedresources
 *****************************************************************************/
#if (SVSLMP_DISPSUPRT_SC >0)
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint8 SVSLmp_VD_GetSVS_Disp (void)
{
    return SVSLmp_stSVSWoTstr_Disp;
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
#endif

