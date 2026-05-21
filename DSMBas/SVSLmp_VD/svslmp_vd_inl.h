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


#ifndef SVSLMP_VD_INL_H_
#define SVSLMP_VD_INL_H_      /* Prevent this header from further inclusions.                  */



/*
 ******************************************************************************
 * Check for System Constants
 ******************************************************************************
 */

/* Ensure that _dat.h file was included before _inl.h and system constant
   is available. */



/*
 ******************************************************************************
 * Inline Functions
 ******************************************************************************
 */

/******************************************************************************
 * SVSLmp_VD internal function SVSLmp_VD_StM
 *
 * This function calculates the state machine of SVSLmp_VD module.
 * This function is implemented as inline function.
 * It is called cyclically by SVSLmp_VD_Proc_200ms in the 200ms task
 * if T15 is ON (system is in DRIVE state)
 *
 * \param        void
 * \return       void
 * \seealso
 * \usedresources
 *****************************************************************************/
#if (CMBTYP_SY == CMBTYP_DS)
#ifdef RENESAS_SHC
/* Implementation for Renesas Compiler requires #pragma inline statement */
__PRAGMA_USE__RENESAS__INLINE(SVSLmp_VD_StM)
#endif

#ifndef RENESAS_SHC
MEMLAY_USE_FORCE_INLINE( void SVSLmp_VD_StM (void) )
#else
static void SVSLmp_VD_StM (void)
#endif
{
    /* optimization, state DISERRST is the final state of the state machine before T15 off */
    if ((SVSLmp_stSt & SVSLMP_DISERRST_MSK)>0)
    {
        /* nothing to do */
    }
    else
    {
		if ((SVSLmp_stSt & SVSLMP_VISTST_MSK)>0)
		{
			/* calculation of the remaining state time */
            /* no value of infinity is allowed here, otherwise the FSM will be trapped in this state */
			if (SVSLmp_tiRmnSt > 0)
			{
				SVSLmp_tiRmnSt--;
			}

			/* state transitions */

			/* continuing VisTest or time based leaving VisTest*/
			if (SVSLmp_tiRmnSt == 0)
			{
				/* A transition happens VisTest -> DisErrSt */
				SVSLmp_stSt = SVSLMP_DISERRST_MSK;
			}
			else
			{
				/* remain in State VisTST */
				/* nothing to do      */
			}
		}
	}
}
#endif


/******************************************************************************
 * SVSLmp_VD internal function SVSLmp_VD_DFESIn
 *
 * This function polls the DFES module for continuous and
 * blinking SVS requests and transfers them to the internal data handling.
 * This function is implemented as inline function.
 * It is called cyclically by SVSLmp_VD_Proc_200ms in the 200ms task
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
__PRAGMA_USE__RENESAS__INLINE(SSVSLmp_VD_DFESIn)
#endif

#ifndef RENESAS_SHC
MEMLAY_USE_FORCE_INLINE( void SVSLmp_VD_DFESIn (void) )
#else
static void SVSLmp_VD_DFESIn (void)
#endif
{
    if (DFES_stOutstate)
    {
        uint8 dfes_svs_req;

        /* calculate SVS request */
        dfes_svs_req = SVSLMP_NOREQ_MSK;

        if ((DFES_stErrLamp & DFES_ST_LAMP_OUT_SVS) > 0)
        {
            dfes_svs_req |= SVSLMP_SVSON_MSK;
        }

        if ((DFES_stErrLamp & DFES_ST_LAMP_OUT_SVS_BLINK) > 0)
        {
            dfes_svs_req |= SVSLMP_SVSBLN_MSK;
        }

        /* do request */
        SVSLmp_VD_SetReq (SVSLMP_LMPREQ_ECM_MSK, dfes_svs_req);
    }
}


/******************************************************************************
 * SVSLmp_VD internal function initializes the state machine as well as
 * the bulb check time parameter and Extr requests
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
__PRAGMA_USE__RENESAS__INLINE(SVSLmp_VD_Init)
#endif

#ifndef RENESAS_SHC
MEMLAY_USE_FORCE_INLINE( void SVSLmp_VD_Init(void) )
#else
static void SVSLmp_VD_Init(void)
#endif
{

#if (CMBTYP_SY == CMBTYP_DS)
      /* Initialize State Machine to perform bulb check */
      SVSLmp_stSt = SVSLMP_VISTST_MSK;

      /* Since with the first call, this timer is decremented before being checked
         it must be incremented by 1. */
      if (SVSLmp_tiVisTst_C < 0xFF)
      {
        SVSLmp_tiRmnSt = SVSLmp_tiVisTst_C + 1;
        /* increment by 1, because the first decrement is at execution time 0 */
      }
      else
      {
        SVSLmp_tiRmnSt = SVSLmp_tiVisTst_C;
      }

      /* Initialize registers for DSM exterior requests of ECM */
      Cpu_SuspendInt();               /* Begin atomic */
      SVSLmp_stExtrReqOn = 0;
      SVSLmp_stExtrReqBln = 0;
      Cpu_ResumeInt();                /* End atomic */
#endif

#if (SVSLMP_DISPSUPRT_SC >0)
      /* directly enter the state "DisErrSt" of the FSM */
      SVSLmp_stSt_Disp = SVSLMP_DISERRST_MSK;
#endif
}

#endif /* SVSLMP_VD_INL_H_ */

