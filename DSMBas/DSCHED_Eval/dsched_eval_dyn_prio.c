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
 * $Filename$
 *
 * $Author$
 *
 * $Function__:$
 *
 *************************************************************************
 * $Domain____:$
 * $User$
 * $Date______:$
 * $Class_____:$
 * $Name$
 * $Variant___:$
 * $Revision$
 * $Typ$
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

#include "common.h"
#include "dsched_inf.h"

/*
 ***************************************************************************************************
 *                 Check of system constants used in this module
 ***************************************************************************************************
*/

#ifndef CMBTYP_SY
    #error >>>> 'CMBTYP_SY' undefined!
#else
    #ifndef CMBTYP_DS
        #error >>>> 'CMBTYP_DS' undefined!
    #endif
#endif

#ifndef DSCHED_COEOM_SY
    #error >>>> 'DSCHED_COEOM_SY' undefined!
#else
    #ifndef DSCHED_COEOMEXT_SC
        #error >>>> 'DSCHED_COEOMEXT_SC' undefined!
    #endif
#endif

/* proving whether obsolete DSCHED_DFCSPEC_SY is used instead of new system constants
   DSCHED_PRIODFCSTTST_SY and DSCHED_PRIODFCSTLDF_SY */
#ifdef DSCHED_DFCSPEC_SY
    #if (DSCHED_DFCSPEC_SY != 0) && (DSCHED_PRIODFCSTTST_SY == 0 && DSCHED_PRIODFCSTLDF_SY == 0)
        #error >>>> "'DSCHED_DFCSPEC_SY' is obsolete! \
Please use 'DSCHED_PRIODFCSTTST_SY' and 'DSCHED_PRIODFCSTLDF_SY' instead."
    #endif
    #if (DSCHED_DFCSPEC_SY == 0) && (DSCHED_PRIODFCSTTST_SY != 0 || DSCHED_PRIODFCSTLDF_SY != 0)
        #error >>>> "'DSCHED_DFCSPEC_SY' is obsolete, please do not use it any longer! \
Please use 'DSCHED_PRIODFCSTTST_SY' and 'DSCHED_PRIODFCSTLDF_SY' instead."
    #endif
#endif

#ifndef DSCHED_PRIOACTVJMP_SY
    #error >>>> 'DSCHED_PRIOACTVJMP_SY' undefined!
#endif

#ifndef DSCHED_PRIODFCSTLDF_SY
    #error >>>> 'DSCHED_PRIODFCSTLDF_SY' undefined!
#endif

#ifndef DSCHED_PRIODFCSTTST_SY
    #error >>>> 'DSCHED_PRIODFCSTTST_SY' undefined!
#endif

#ifndef DSCHED_PRIOPHYSURGENCY_SY
    #error >>>> 'DSCHED_PRIOPHYSURGENCY_SY' undefined!
#endif

#ifndef DSCHED_PRIORMPCALC_SY
    #error >>>> 'DSCHED_PRIORMPCALC_SY' undefined!
#endif

#if DSCHED_PRIORMPCALC_SY != 0
    #if DSCHED_PRIOACTVJMP_SY == 0
        #error >>>> "If 'DSCHED_PRIORMPCALC_SY' is used 'DSCHED_PRIOACTVJMP_SY' has to be activated!"
    #endif
#endif

#ifndef DSCHED_RATECALC_SY
    #error >>>> 'DSCHED_RATECALC_SY' undefined!
#endif

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */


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


/**
 ***************************************************************************************************
 * This method calculates the base priority, the operation mode influence and priority for
 * diagnostic functions set.
 *
 * Because used twice in dynamic priority calculation created as inline function.
 *
 * \param       fid = reference number
 * \return      base value of dynamic priority
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS__INLINE(prio_basics)
#endif

#ifndef RENESAS_SHC
MEMLAY_USE_FORCE_INLINE( sint prio_basics(uint fid) )
#else
static sint prio_basics(uint fid)
#endif
{
#if ((DSCHED_PRIODFCSTTST_SY != 0) || (DSCHED_PRIODFCSTLDF_SY != 0))
    uint    idxDFC;
    uint8   stDfc;
#endif
    sint    valPrio;

    valPrio = (sint) DSCHED_GetBsPrio(fid);  /* init tmp_dynpr  with base prio */
    DSCHED_resetDynPrio(fid);

#if (DSCHED_COEOM_SY != 0)
    /* engine operation mode 16/32 bits */
    if (DSCHED_CoEOMCmpSt(fid, DSCHED_stOpMode) != FALSE)
    {
        /* Operation mode jump priority */
        /* preventing overflow during calculation */
        valPrio = SrvB_Add16(valPrio, (sint32)(DSCHED_GetOfsPrioOpMode()));
    }
#endif

#if (DSCHED_PRIOPHYSURGENCY_SY != 0)
    /* influence of physical urgency */
    /* preventing overflow during calculation */
    valPrio = SrvB_Add16(valPrio, ((sint32)DSCHED_PhysPrio[fid] * (sint32)DSCHED_GetFacPhys(fid)));
#endif

#if ((DSCHED_PRIODFCSTTST_SY != 0) || (DSCHED_PRIODFCSTLDF_SY != 0))
    /* get assigned DFC */
    idxDFC = (uint)DSCHED_GetAsgnCheck(fid);

    /* if assigned DFC is valid DFC number */
    if (idxDFC != (uint) DFC_NO_DFC)
    {
        /* single DFC_st read */
        stDfc = DFC_st[idxDFC];

        #if (DSCHED_PRIODFCSTTST_SY != 0)
        /* if not tested up to now in this cycle */
        if( (stDfc & DSM_ST_CHECK_INT_TST_MSK) == 0u)
        {
            /* idxDFC not tested */
            /* preventing overflow during calculation */
            valPrio = SrvB_Add16(valPrio, (sint32)(DSCHED_GetOfsPrioTst(fid)));
        }
        #endif

        #if (DSCHED_PRIODFCSTLDF_SY != 0)
        if( (stDfc & DSM_ST_CHECK_INT_LDF_MSK) > 0u)
        {
            /* idxDFC shows currently error */
            /* preventing overflow during calculation */
            valPrio = SrvB_Add16(valPrio, (sint32)(DSCHED_GetOfsPrioNoTst(fid)));
        }
        #endif
    }
#endif
    return(valPrio);
}


#if ((DSCHED_PRIORMPCALC_SY != 0) && (DSCHED_PRIOACTVJMP_SY != 0))
/**
 ***************************************************************************************************
 * Handling of Ramp increment (fid passive)..
 *
 *
 *
 * \param       fid = reference number of actual fid
 * \return      void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

#ifdef RENESAS_SHC
/* Implementation for Renesas Compiler requires #pragma inline statement */
__PRAGMA_USE__RENESAS__INLINE(ramp_up)
#endif

#ifndef RENESAS_SHC
MEMLAY_USE_FORCE_INLINE( void ramp_up(uint fid) )
#else
static void ramp_up(uint fid)
#endif
{
    uint16  valTmp;
#if (CMBTYP_SY == CMBTYP_DS)
    /* buffer for drive mode calibration */
    uint    valDrvCal;
#endif

    /* ramp priority is calculated after engine has started */
    if(DSMAUX_stStrtEnd != FALSE)
    {
#if (CMBTYP_SY == CMBTYP_DS)
        /* increment only if drive mode is either not relevant or suitable. If relevant, increment only
           if fid is ready */
        valDrvCal = (uint)DSCHED_GetDrvModeMsk(fid);
        if(   (valDrvCal == 0u)                                 /* Drive mode not relevant            */
/* MISRA RULE 13.5 VIOLATION: There are no side effects since the function calls have
                                           no other purpose than query of the actual status   */				
           ||                                                   /* or                                 */
              (((valDrvCal & (uint)DSCHED_stDrvMode) > 0u)      /* drive mode suitable                */
               &&(DSCHED_getReady(fid) > 0u    ) ))             /* and function ready to run          */
#endif
        {
            /* preventing overflow during calculation */
            valTmp = SrvB_AddU16((sint32)DSCHED_RmpPrio[fid], (sint32)DSCHED_GetRmpSlpPas(fid));

            if (valTmp > DSCHED_GetRmpUpLim(fid))
            {
                valTmp = DSCHED_GetRmpUpLim(fid);
            }
            DSCHED_RmpPrio[fid] = valTmp;
        }
    }
}
#endif /* ((DSCHED_PRIORMPCALC_SY != 0) && (DSCHED_PRIOACTVJMP_SY != 0)) */


#if (DSCHED_PRIOACTVJMP_SY != 0)
/**
 ***************************************************************************************************
 * Handling of Ramp decrement (fid active) and jump priority for active.
 *
 * Decrement changed to be independent from upper limit calibration. This needs not more coe
 * and not more runtime but is not so calibration dependent.
 *
 * \param       fid = reference number of actual fid
 * \param       valDynPrio value of temporary dynamic priority
 * \return      void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#ifdef RENESAS_SHC
/* Implementation for Renesas Compiler requires #pragma inline statement */
__PRAGMA_USE__RENESAS__INLINE(ramp_down)
#endif

#ifndef RENESAS_SHC
MEMLAY_USE_FORCE_INLINE( void ramp_down(uint fid, sint *valDynPrio) )
#else
static void ramp_down(uint fid, sint *valDynPrio)
#endif
{
#if(DSCHED_PRIORMPCALC_SY != 0)
    /* Buffer for calibration value */
    uint16 valRmpSlp;

    /* buffer the calibration value local  */
    valRmpSlp  = DSCHED_GetRmpSlpActv(fid);

    /* ramp priority is calculated after engine has started */
    if(DSMAUX_stStrtEnd != FALSE)
    {
        /* preventing overflow during calculation */
        DSCHED_RmpPrio[fid] = SrvB_SubU16((sint32)DSCHED_RmpPrio[fid], (sint32)valRmpSlp);
    }
#endif

    /* activation state priority jump */
    /* preventing overflow during calculation */
    *valDynPrio = SrvB_Add16(*valDynPrio, (sint32)DSCHED_GetJmpActvPrio(fid));
}
#endif /* (DSCHED_PRIOACTVJMP_SY != 0) */


#if (DSCHED_RATECALC_SY != 0)
/**
 ***************************************************************************************************
 * Handling of rate active (fid active)..
 *
 *
 *
 * \param       fid = reference number of actual fid
 * \return      void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#ifdef RENESAS_SHC
/* Implementation for Renesas Compiler requires #pragma inline statement */
__PRAGMA_USE__RENESAS__INLINE(rate_active)
#endif

#ifndef RENESAS_SHC
MEMLAY_USE_FORCE_INLINE( void rate_active(uint fid) )
#else
static void rate_active(uint fid)
#endif
{
    if (DSCHED_TiActv[fid] > 0u)
    {
        /* reduce active time */
        DSCHED_TiActv[fid] --;
    }
}


/**
 ***************************************************************************************************
 * Handling of rate passive (fid passive)..
 *
 *
 *
 * \param       fid = reference number of actual fid
 * \return      void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#ifdef RENESAS_SHC
/* Implementation for Renesas Compiler requires #pragma inline statement */
__PRAGMA_USE__RENESAS__INLINE(rate_passive)
#endif

#ifndef RENESAS_SHC
MEMLAY_USE_FORCE_INLINE( void rate_passive(uint fid) )
#else
static void rate_passive(uint fid)
#endif
{
    /* if passive time elapsed, start a new cycle and release active time again */
    if ( DSCHED_TiPas[fid] == 0u )
    {
        DSCHED_TiPas[fid] = DSCHED_GetSetPointRatePas(fid);
        DSCHED_TiActv[fid] = DSCHED_GetSetPointRateActv(fid);
    }
    else
    {
        DSCHED_TiPas[fid]--;
    }
}
#endif /* (DSCHED_RATECALC_SY != 0) */


/**
 ***************************************************************************************************
 * Merge the ramp priority to dynamic priority and limit result based on rate mechanism.
 *
 * If active time is consumed apply the lower limit, if active time remained, apply higher limit.
 *
 * \param       fid = reference number of actual fid
 * \return      void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#ifdef RENESAS_SHC
/* Implementation for Renesas Compiler requires #pragma inline statement */
__PRAGMA_USE__RENESAS__INLINE(limit_prio)
#endif

#ifndef RENESAS_SHC
MEMLAY_USE_FORCE_INLINE( void limit_prio(uint fid, sint *valDynPrio) )
#else
static void limit_prio(uint fid, sint *valDynPrio)
#endif
{
#if ((DSCHED_PRIORMPCALC_SY != 0) && (DSCHED_PRIOACTVJMP_SY != 0))
    /* Add ramp priority part to dynamic priority. Ramp priority is divided by 8 through shifting */
    /* preventing overflow during calculation */
    uint16 temp;
    temp = (uint16)(DSCHED_RmpPrio[fid] >> 3u);
    *valDynPrio = SrvB_Add16(*valDynPrio, (sint32)(temp));
#endif

#if (DSCHED_RATECALC_SY != 0)
    /* limit priority and assign priority to global */
    if (DSCHED_TiActv[fid] == 0u)
    {
        /* active rate/counter sufficient: use low priority limit */
        /* preventing overflow during calculation */
        *valDynPrio = (sint)DSM_MinS((sint32)*valDynPrio, (sint32)DSCHED_GetUpLimRateOk(fid));
    }
    else
    {
        /* active rate/counter insufficient: use high priority limit */
        /* preventing overflow during calculation */
        *valDynPrio = (sint)DSM_MinS((sint32)*valDynPrio, (sint32)DSCHED_GetUpLimRateLow(fid));
    }
#else
    /* apply priority limitation */
    /* preventing overflow during calculation */
    *valDynPrio = (sint)DSM_MinS((sint32)*valDynPrio, (sint32)DSCHED_GetLimPrio(fid));
#endif

    /* limiting calculated priority to 13 bit */
    /* 2 lines since one line must not exceed 120 characters */
    DSCHED_DynPrio[fid] =
           SrvB_Add16((sint32)DSCHED_DynPrio[fid], (sint32)DSM_MinS((sint32)*valDynPrio, (sint32)DSCHED_MAXRATE_LIMIT) );

}


/**
 ***************************************************************************************************
 * Calculate Dynamic Priority for all scheduled FId.
 *
 * First the ramp priority and fault check influence is calculated. Based on this the
 * over all priority is calculated.
 *
 * DSCHED_TstReq must run before this function to deliver the WTT and function tester part of the
 * priority.
 *
 * \param       void
 * \return      void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void  DSCHED_UpdDynPrio(void)
{
    uint   idxFId;        /* loop variable for FId access */
    sint   valDynPrio;    /* local buffer for ?? */

#if (DSCHED_COEOM_SY != 0)
    #if (DSCHED_COEOMEXT_SC > 0)    /* in case of extended operation mode all 32 bits are needed */
        DSCHED_stOpMode = DSCHED_GetCoOpMode32();
    #else    /* in case of DSCHED_COEOMEXT_SC == 0 only the lower 16 bits relevant */
        DSCHED_stOpMode = (uint32)DSCHED_GetCoOpMode();
    #endif

#endif

    /* Mode A -fids (protocol with supported active-flag)  = with handshake */
    for (idxFId = 1; idxFId < DSCHED_numFIdMaxAckn; idxFId++)
    {
        /* Init dynamic prio with Baseprio, pyhsical prio and tested state influence */
        valDynPrio = prio_basics(idxFId);

        /* Do ramp and rate handling based on release status of FId */
        if ((DSCHED_getPermission(idxFId)) > 0u)
        {
            /* FId is released */
            #if (DSCHED_PRIOACTVJMP_SY != 0)
            ramp_down(idxFId, &valDynPrio); /* necessary because of  valDynPrio */
            #endif

            #if (DSCHED_RATECALC_SY != 0)
            if (DSCHED_getActive(idxFId) > 0u)
            {
                rate_active(idxFId);
            }
            #endif
        }
        else
        {
            /* FId is not released */
            /* is FId still really inactive */
            if (DSCHED_getActive(idxFId) == 0u)
            {
                #if ((DSCHED_PRIOACTVJMP_SY != 0) && (DSCHED_PRIORMPCALC_SY != 0))
                ramp_up(idxFId);
                #endif

                #if (DSCHED_RATECALC_SY != 0)
                rate_passive(idxFId);
                #endif
            }
        }
        limit_prio( idxFId, &valDynPrio);
    }

    /* Mode B -fids (protocol without supported active-flag)  = without handshake */
    for (idxFId = DSCHED_numFIdMaxAckn; idxFId < DSCHED_numFIdMaxNoAckn; idxFId++) /* Mode B*/
    {
        /* Init dynamic prio with Baseprio, pyhsical prio and tested state influence */
        valDynPrio = prio_basics(idxFId);

        /* Do ramp and rate handling based on release status of FId */
        if (DSCHED_getPermission(idxFId) > 0u)
        {
            #if (DSCHED_PRIOACTVJMP_SY != 0)
            /* FId is released */
            ramp_down(idxFId, &valDynPrio); /* necessary because of  valDynPrio */
            #endif

            #if (DSCHED_RATECALC_SY != 0)
            rate_active(idxFId);
            #endif
        }
        else
        {
            /* FId is not released */
            #if ((DSCHED_PRIOACTVJMP_SY != 0) && (DSCHED_PRIORMPCALC_SY != 0))
            ramp_up(idxFId);
            #endif

            #if (DSCHED_RATECALC_SY != 0)
            rate_passive(idxFId);
            #endif
        }
        limit_prio( idxFId, &valDynPrio);
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
