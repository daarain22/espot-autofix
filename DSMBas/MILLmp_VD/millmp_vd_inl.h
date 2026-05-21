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

#ifndef MILLMP_VD_INL_H_
#define MILLMP_VD_INL_H_

/*
 ******************************************************************************
 * Check for System Constants
 ******************************************************************************
 */

/* Ensure that _dat.h file was included before _inl.h and system constant
   is available. */
#ifndef DSHBTESTSUPRT_SC
  #error >>>> 'DSHBTESTSUPRT_SC' not defined!!!
#endif





/*
 ******************************************************************************
 * Inline Functions
 ******************************************************************************
 */


 /******************************************************************************
 * MILLmp_VD internal function MILLmp_VD_Req2Ctl
 *
 * This function calculates the state of the MIL lamp according to requests.
 * This function is implemented as inline function.
 * It is called cyclically by MILLmp_VD_Calc
 *
 * \param        void
 * \return       void
 * \seealso
 * \usedresources
 *****************************************************************************/
#ifdef RENESAS_SHC
/* Implementation for Renesas Compiler requires #pragma inline statement */
__PRAGMA_USE__RENESAS__INLINE(MILLmp_VD_Req2Ctl)
#endif

#ifndef RENESAS_SHC
MEMLAY_USE_FORCE_INLINE( void MILLmp_VD_Req2Ctl (void) )
#else
static void MILLmp_VD_Req2Ctl (void)
#endif
{
    uint16 stReqOn;
    uint16 stReqBln;
    Cpu_SuspendInt();               /* Begin atomic */
    stReqOn = MILLmp_stReqOn;
    stReqBln = MILLmp_stReqBln;
    Cpu_ResumeInt();                /* End atomic */
    /* Create local mask and initialize with "internal and external" */
    uint16 reqMask = 0xFFFF;

    /* Check if internal requests shall be recognized */
    if ((MILLmp_cwReqActv_C & MILLMP_INTMIL_MSK) == 0)
    {
        /* internal Mil requests and Misfire blinking requests are disabled in NoOBD applications
           --> only external requests are considered, with MILLmp_cwReqActv_C.1 = 0 */
        reqMask = (uint16)(~(MILLMP_OWNECU_MSK));
    }

    /* Check if a blinking requests exist and mask it with request mask */
    if ((stReqBln & reqMask) > 0)
    {
        /* Set target state to blinking */
        MILLmp_stMILWoTstr = MILLMP_MIL1HZ;
    }
    else
    {
        /* Check if continuous requests exist and mask it with request mask */
        if ((stReqOn & reqMask) > 0)
        {
            /* Set target state to on */
            MILLmp_stMILWoTstr = MILLMP_MILON;
        }
        else
        {
            /* Set target state to off */
            MILLmp_stMILWoTstr = MILLMP_MILOFF;
        }
    }
}


/******************************************************************************
 * MILLmp_VD internal function MILLmp_VD_StM
 *
 * This function calculates the state machine of MILLmp_VD module.
 * This function is implemented as inline function.
 * It is called cyclically by MILLmp_VD_Proc_200ms in the 200ms task
 * if T15 is ON (system is in DRIVE state)
 *
 * \param        void
 * \return       void
 * \seealso
 * \usedresources
 *****************************************************************************/
#ifdef RENESAS_SHC
/* Implementation for Renesas Compiler requires #pragma inline statement */
__PRAGMA_USE__RENESAS__INLINE(MILLmp_VD_StM)
#endif

#ifndef RENESAS_SHC
MEMLAY_USE_FORCE_INLINE( void MILLmp_VD_StM(void) )
#else
static void MILLmp_VD_StM(void)
#endif
{
    /* optimization, state DISERRST is the final state of the state machine before T15 off */
    if ((MILLmp_stSt & MILLMP_DISERRST_MSK) > 0)
    {
        /* nothing to do */
    }
    else
    {
        if ((MILLmp_stSt & MILLMP_VISTST_MSK) > 0)
        {
            /* calculation of the remaining state time */
            /* special value 0xFF is defined as infinity and won't be decreased*/
            if ((MILLmp_tiRmnSt > 0) && (MILLmp_tiRmnSt < 0xFF))
            {
                MILLmp_tiRmnSt--;
            }

            /* state transitions */
#if(MILLMP_ENGSTRTWITH2SECCDN_SC == 0)
            if ((DSM_GetEngStrtMILLmp() > 0) && ((MILLmp_stSt & MILLMP_SYNTIMER_MSK) == 0))
#else
            if ((DSM_GetStStrtEnd() > 0) && ((MILLmp_stSt & MILLMP_SYNTIMER_MSK) == 0))
#endif
            {
                /* Engine is running, switch state to SynTimer or directly to DisErrSt */
                if (MILLmp_tiAftStrt_C > 0)
                {
                    MILLmp_tiRmnSt = MILLmp_tiAftStrt_C;
                    MILLmp_stSt = (MILLMP_VISTST_MSK | MILLMP_SYNTIMER_MSK);
                }
                else
                {
                    /* VisTest -> DisErrSt */
                    MILLmp_stSt = MILLMP_DISERRST_MSK;
                }
            }
            else /* in state sub-state VisTimer or SynTimer */
            {
                /* continuing VisTest or time based leaving VisTest*/
                if (MILLmp_tiRmnSt == 0)
                {
                    /* the state must be in VisTimer or SynTimer now, a transition happens VisTest -> DisErrSt */
                    MILLmp_stSt = MILLMP_DISERRST_MSK;
                }
                else
                {
                    /* remain in State VisTST */
                    /* nothing to do      */
                }
            }
        }
        else
        {
            /* no valid state */
        }
    }
}


/******************************************************************************
 * MILLmp_VD internal function MILLmp_VD_Calc
 *
 * This function calculates the state of the MIL lamp.
 * This function is implemented as inline function.
 * It is called cyclically by MILLmp_VD_Proc_200ms in the 200ms task
 * if T15 is ON (system is in DRIVE state)
 *
 * \param        void
 * \return       void
 * \seealso
 * \usedresources
 *****************************************************************************/
#ifdef RENESAS_SHC
/* Implementation for Renesas Compiler requires #pragma inline statement */
__PRAGMA_USE__RENESAS__INLINE(MILLmp_VD_Calc)
#endif

#ifndef RENESAS_SHC
MEMLAY_USE_FORCE_INLINE( void MILLmp_VD_Calc(void) )
#else
static void MILLmp_VD_Calc(void)
#endif
{
    if ((MILLmp_cwReqActv_C & MILLMP_CFGMIL_MSK) == 0)
    {
        /* all Mil requests are disabled */
        MILLmp_stMILWoTstr = MILLMP_MILOFF;
    }
    else
    {
        /* check for state of the state machine */
        if ((MILLmp_stSt & MILLMP_VISTST_MSK) > 0)
        {
            if ((MILLmp_cwReqActv_C & MILLMP_INTMIL_MSK) > 0)
            /* internal requests and bulb check are not disabled */
            {
                MILLmp_stMILWoTstr = MILLMP_MILON;
            }
        }
        else    /* the state must be in DisErrSt now */
        {
#if (DSHBTESTSUPRT_SC >0)
            if ((Com_stDsplActrTst == FALSE) || (!DSM_GetDscPermission(FId_MILLmp_VD_DsplActrTst)))
                /* Kombi test is not active */
#endif
            {
                /* MIL control according to the requests */
                MILLmp_VD_Req2Ctl();
            }
#if (DSHBTESTSUPRT_SC >0)
            else
            {
                /* Kombi test is active. Reset all switch on requests */
                MILLmp_stMILWoTstr = MILLMP_MILOFF;
            }
#endif
        }
    }
}


/******************************************************************************
 * MILLmp_VD internal function MILLmp_VD_DFESIn
 *
 * This function polls the DFES module for continuous and
 * blinking MIL requests and transfers them to the internal data handling.
 * This function is implemented as inline function.
 * It is called cyclically by MILLmp_VD_Proc_200ms in the 200ms task
 * if T15 is ON (system is in DRIVE state)
 *
 * \param        void
 * \return       void
 * \seealso
 * \usedresources
 *****************************************************************************/
/* Reads the requests from the DFES and calls the setReq function */
#ifdef RENESAS_SHC
/* Implementation for Renesas Compiler requires #pragma inline statement */
__PRAGMA_USE__RENESAS__INLINE(MILLmp_VD_DFESIn)
#endif

#ifndef RENESAS_SHC
MEMLAY_USE_FORCE_INLINE( void MILLmp_VD_DFESIn (void) )
#else
static void MILLmp_VD_DFESIn (void)
#endif
{
    if (DFES_stOutstate)
    {
        uint8 dfes_mil_req;

        /* calculate MIL request */
        dfes_mil_req = MILLMP_NOREQ_MSK;

        if ((DFES_stErrLamp & DFES_ST_LAMP_OUT_MIL) > 0)
        {
            dfes_mil_req |= MILLMP_MILON_MSK;
        }

        if ((DFES_stErrLamp & DFES_ST_LAMP_OUT_MIL_BLINK) > 0)
        {
            dfes_mil_req |= MILLMP_MILBLN_MSK;
        }

        /* do request */
        MILLmp_VD_SetReq (MILLMP_LMPREQ_ECM_MSK, dfes_mil_req);
    }
}



/******************************************************************************
 * MILLmp_VD internal function initializes the state machine as well as
 * the bulb check time parameter
 *
 * This function is called by IniDrv and ReIni.
 *
 * \param        void
 * \return       void
 * \seealso
 * \usedresources
 *****************************************************************************/
#ifdef RENESAS_SHC
/* Implementation for Renesas Compiler requires #pragma inline statement */
__PRAGMA_USE__RENESAS__INLINE(MILLmp_VD_Init)
#endif

#ifndef RENESAS_SHC
MEMLAY_USE_FORCE_INLINE( void MILLmp_VD_Init(void) )
#else
static void MILLmp_VD_Init(void)
#endif
{
    /* Initialize State Machine to perform bulb check */
    MILLmp_stSt = (MILLMP_VISTST_MSK | MILLMP_VISTIMER_MSK);

    /* Since with the first call, this timer is decremented before being checked
       it must be incremented by 1. Since the maximum value (0xFF) is treated
       special and a overflow must be prevented, this increment must not happen,
       if the value is >= 0xFE */
    if (MILLmp_tiVisTst_C < 0xFE)
    {
      MILLmp_tiRmnSt = MILLmp_tiVisTst_C + 1;
      /* increment by 1, because the first decrement is at execution time 0 */
    }
    else
    {
      MILLmp_tiRmnSt = MILLmp_tiVisTst_C;
    }
}

#endif /* MILLMP_VD_INL_H_ */
