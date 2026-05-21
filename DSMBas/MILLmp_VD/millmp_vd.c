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


#include "millmp_vd_inf.h"

/*
 ******************************************************************************
 * Check for System Constants
 ******************************************************************************
 */

/* Ensure that DSHBTESTSUPRT_SC is zero, because inhibit limits for FID
   are not available for this version. */
#if DSHBTESTSUPRT_SC > 0
  #error >>>> 'DSHBTESTSUPRT_SC > 0' is not supported!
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
/* state of the state machine */
uint8 MILLmp_stSt;
/* remaining state time [general timer] */
uint8 MILLmp_tiRmnSt;

/* MIL state (output based on current state) */
uint8 MILLmp_stMILWoTstr;

#if (DSMBAS_REINIMETHSELN_SC == 0)
static uint8 mySyCstSubOld;
#endif
__PRAGMA_USE__dsm__50ms_1s__RAM__x8__END


/* MIL on and blinking requests */
MEMLAY_USE_ENVRAM (uint16, MILLmp_stReqOn);
MEMLAY_USE_ENVRAM (uint16, MILLmp_stReqBln);





/*
 ******************************************************************************
 * Processes
 ******************************************************************************
 */

 /******************************************************************************
 * MILLmp_VD Process for initialization in IniDrv Task
 *
 * This process must be scheduled in IniDrv Task to ensure proper
 * initialization of the MilLmp_VD module.
 *
 * \param        void
 * \return       void
 * \seealso
 * \usedresources
 *****************************************************************************/
#if (DSMBAS_REINIMETHSELN_SC == 1)
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void MILLmp_VD_Proc_IniDrv (void)
{
    MILLmp_VD_Init();
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
#endif


/******************************************************************************
 * MILLmp_VD Process for cyclic processing in 200ms Task
 *
 * This process must be scheduled in 200ms Task to ensure proper
 * operation of the MilLmp_VD module.
 *
 * It contains the general distinction for the different system states (befor
 * T15 ON, while T15 ON and after T15 ON) and calls the respective functions
 * of MILLmp_VD implementation
 *
 * \param        void
 * \return       void
 * \seealso
 * \usedresources
 *****************************************************************************/

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void MILLmp_VD_Proc_200ms (void)
{
#if (DSMBAS_REINIMETHSELN_SC == 0)
	if ((SyC_stSub == SYC_DRIVE) && (mySyCstSubOld != SYC_DRIVE))
	{
		MILLmp_VD_Init();
	}
	mySyCstSubOld = SyC_stSub;

#endif

     switch (SyC_stSub)
    {
        case SYC_DRIVE:
        {
            MILLmp_VD_StM ();
            MILLmp_VD_DFESIn();
            MILLmp_VD_Calc();
        }
        break;

        case SYC_POSTDRIVE:
        {
            MILLmp_stSt = MILLMP_INACT_MSK;
            MILLmp_stMILWoTstr = MILLMP_MILOFF;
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
 * MILLmp_VD interface function MILLmp_VD_SetReq
 *
 * This function allows one single requester to submit its continuous or
 * blinking MIL request to the MILLmp_VD module.
 * Coding of the parameters:
 *   source: Each bit represents one ECU regarding to #defines provided in
 *           millmp_vd_pub.h
 *   req:    Bit zero represents continuous and bit one represents blinking
 *           MIL request. Further bits are reserved and not used currently.
 *
 * \param        source: ECU this request belongs to
 *               req:    request status
 * \return       void
 * \seealso
 * \usedresources
 *****************************************************************************/
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void MILLmp_VD_SetReq (uint16 source, uint8 req)
{
    /* save request */
  Cpu_SuspendInt();               /* Begin atomic */
    if ((req & MILLMP_MILON_MSK) > 0)
    {
        MILLmp_stReqOn |= source;
    }
    else
    {
        MILLmp_stReqOn &= (uint16)~source;
    }
    if ((req & MILLMP_MILBLN_MSK) > 0)
    {
        MILLmp_stReqBln |= source;
    }
    else
    {
        MILLmp_stReqBln &= (uint16)~source;
    }
  Cpu_ResumeInt();                /* End atomic */
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/******************************************************************************
 * MILLmp_VD interface function MILLmp_VD_GetMIL
 *
 * This function returns the current state of the MIL lamp.
 *
 * \param        void
 * \return       State of the MIL lamp (uint8)
 * \seealso
 * \usedresources
 *****************************************************************************/
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint8 MILLmp_VD_GetMIL (void)
{
    return MILLmp_stMILWoTstr;
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/******************************************************************************
 * MILLmp_VD interface function MILLmp_VD_GetSt
 *
 * This function returns the current state of the MILLmp_VD state machine.
 *
 * \param        void
 * \return       State of the MILLmp_VD state machine (uint8)
 * \seealso
 * \usedresources
 *****************************************************************************/
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint8 MILLmp_VD_GetSt (void)
{
    return MILLmp_stSt;
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/******************************************************************************
 * MILLmp_VD interface function MILLmp_VD_GetExtOnReq
 *
 * This function returns the request register for continuous MIL requests of
 * external ECUs. Although there are bits in the return value reserved for
 * internal ECU, these bits will also be zero even if there is an internal
 * continuous MIL request present.
 *
 * \param        void
 * \return       Request register for continuous MIL
 *               requests of external ECUs (uint16)
 * \seealso
 * \usedresources
 *****************************************************************************/
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint16 MILLmp_VD_GetExtOnReq(void)
{
  uint16 stReqOn;
    Cpu_SuspendInt();               /* Begin atomic */
  stReqOn = MILLmp_stReqOn;
    Cpu_ResumeInt();                /* End atomic */
    return (stReqOn & (uint16)(~MILLMP_OWNECU_MSK));
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/******************************************************************************
 * MILLmp_VD interface function MILLmp_VD_GetExtBlnReq
 *
 * This function returns the request register for blinking MIL requests of
 * external ECUs. Although there are bits in the return value reserved for
 * internal ECU, these bits will also be zero even if there is an internal
 * blinking MIL request present.
 *
 * \param        void
 * \return       Request register for blinking MIL
 *               requests of external ECUs (uint16)
 * \seealso
 * \usedresources
 *****************************************************************************/
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint16 MILLmp_VD_GetExtBlnReq(void)
{
  uint16 stReqBln;
    Cpu_SuspendInt();               /* Begin atomic */
  stReqBln = MILLmp_stReqBln;
    Cpu_ResumeInt();                /* End atomic */
    return (stReqBln & (uint16)(~MILLMP_OWNECU_MSK));
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/******************************************************************************
 * MILLmp_VD interface function MILLmp_VD_ExistMILOnReq
 *
 * This function returns in a boolean value, if there is a request for
 * continuous MIL by any internal or external ECU currently.
 *
 * \param        void
 * \return       Presence of a continuous MIL request (internal and external)
 * \seealso
 * \usedresources
 *****************************************************************************/
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
bool MILLmp_VD_ExistMILOnReq(void)
{
  uint16 stReqOn;
    Cpu_SuspendInt();               /* Begin atomic */
  stReqOn = MILLmp_stReqOn;
    Cpu_ResumeInt();                /* End atomic */
    return (bool)(stReqOn > 0);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/******************************************************************************
 * MILLmp_VD interface function MILLmp_VD_ExistMILBlnReq
 *
 * This function returns in a boolean value, if there is a request for
 * blinking MIL by any internal or external ECU currently.
 *
 * \param        void
 * \return       Presence of a blinking MIL request (internal and external)
 * \seealso
 * \usedresources
 *****************************************************************************/
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
bool MILLmp_VD_ExistMILBlnReq(void)
{
  uint16 stReqBln;
    Cpu_SuspendInt();               /* Begin atomic */
  stReqBln = MILLmp_stReqBln;
    Cpu_ResumeInt();                /* End atomic */
    return (bool)(stReqBln > 0);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/******************************************************************************
 * MILLmp_VD interface function MILLmp_VD_UpdtExtMilReq
 *
 * This function is used by DSMApl module FC: ExtEcuErrLampReq to submit the
 * continuous and blinking MIL request of all external ECUs to the  MILLmp_VD
 * module by only one function call.
 *
 * \param  reqContns: Pointer to structure containing request and validity info
 *                    for continuous MIL requests of external ECUs
 *         reqBlink:  Pointer to structure containing request and validity info
 *                    for blinking MIL requests of external ECUs
 * \return       void
 * \seealso
 * \usedresources
 *****************************************************************************/
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void MILLmp_VD_UpdtExtMilReq( const MILLmp_VD_LampReq * reqContns,
                              const MILLmp_VD_LampReq * reqBlink )
{

    /* selective update Mil modes according to the
       validity of the message received:
           bits representing valid external Mil requests are updated,
           bits representing invalid and internal Mil requests keep unchanged
    */

    Cpu_SuspendInt();                   /* Begin atomic */
    MILLmp_stReqBln &= ((reqBlink->stReq) | (~(reqBlink->stVld)));
    MILLmp_stReqBln |= ((reqBlink->stReq) & (reqBlink->stVld));

    MILLmp_stReqOn &= ((reqContns->stReq) | (~(reqContns->stVld)));
    MILLmp_stReqOn |= ((reqContns->stReq) & (reqContns->stVld));
  Cpu_ResumeInt();                    /* End atomic */

}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

