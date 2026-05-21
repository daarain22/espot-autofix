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
#endif

#ifndef HESRV_HETYP_SY
    #error >>>> 'HESRV_HETYP_SY' not defined!
#else
  #ifndef HESRV_MASTERSLAVE
    #error >>>> 'HESRV_MASTERSLAVE' not defined!
  #else
    #if (HESRV_HETYP_SY == HESRV_MASTERSLAVE)
      #ifndef HESRV_MASTER
        #error >>>> 'HESRV_MASTER' not defined!
      #endif
      #ifndef HESRV_SLAVE
        #error >>>> 'HESRV_SLAVE' not defined!
      #endif
    #endif
  #endif
#endif

#ifndef DSCHED_FIDMAXPRIOLST_SY
  #error >>>> 'DSCHED_FIDMAXPRIOLST_SY' undefined!
#else
    #if DSCHED_FIDMAXPRIOLST_SY > 20
        #error >>>> The codomain of 'DSCHED_FIDMAXPRIOLST_SY' is from 0 to 20. Please check the value!
    #endif
#endif

#ifndef DSCHED_WTT_SY
    #error >>>> 'DSCHED_WTT_SY' undefined!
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

#if (DSCHED_WTT_SY != 0)
__PRAGMA_USE__dsm__1_5ms__RAM__x16__START
/* time counter for windows time table */
uint16 DSCHED_tiWTT;
__PRAGMA_USE__dsm__1_5ms__RAM__x16__END
#endif

#if (CMBTYP_SY == CMBTYP_DS)
__PRAGMA_USE__dsm__1_5ms__RAM__x16__START
/* actual drive mode for scheduler */
uint16 DSCHED_stDrvMode;
__PRAGMA_USE__dsm__1_5ms__RAM__x16__END
#endif

#if (DSCHED_COEOM_SY != 0)
__PRAGMA_USE__dsm__1_5ms__RAM__x32__START
/* copy of the operation set mode */
uint32 DSCHED_stOpMode;
__PRAGMA_USE__dsm__1_5ms__RAM__x32__END
#endif


/**
 ***************************************************************************************************
 * DSM scheduler process for operating system.
 *
 * Because two processes must be called in 200 ms raster alternatively every 100 ms, this process
 * is scheduled in the 100 ms raster and calls the real processes alternating.
 *
 *
 * \param      void
 * \return     void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSCHED_Proc( void)
{
    static uint8 ctDispatch;

    if(ctDispatch > 0u)
    {
        DSCHED_Proc2();
    }
    else
    {
        /* this must be called first. Because static variables are initialised with 0, this
           condition is fulfilled for the first call */
        DSCHED_Proc1();
    }

    ctDispatch++;
    /* modulo operation by bitwise and is possible. Because real modulo needs division it takes
       to much time */
    ctDispatch =  (ctDispatch & 0x01u);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * DSM scheduler split in two parts (to minimize jitter).
 *
 * This part calculates the priorities for all scheduled FId
 *
 *
 * \param      void
 * \return     void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void    DSCHED_Proc1( void)
{
    /* update calibration parameter pointers */
    DSCHED_SetCalPt();

#if (DSCHED_WTT_SY != 0)
    /* WTT is only applied after engine has started */
    if(DSMAUX_stStrtEnd > 0u)
    {
        /* If 2 ECU feature is enabled then scheduling information is computed only in the master */
    #if (HESRV_HETYP_SY == HESRV_MASTERSLAVE)
        if (HESrv_stMSid == HESRV_MASTER) /* MASTER-ECU */
    #endif
        {
            /* update window timer, overflow must not be handled because the time table is processed
              only once. If the time table reached its end it is locked for the rest of the cycle.*/
            DSCHED_tiWTT = DSCHED_tiWTT + DSM_WIND_RES;
        }
    }
#endif

    /* If 2 ECU feature is enabled then scheduling information is computed only in the master */
#if (HESRV_HETYP_SY == HESRV_MASTERSLAVE)
    if (HESrv_stMSid == HESRV_MASTER) /* MASTER-ECU */
#endif
    {
        /* call all functions which are necessary to calculate a new dynamic priority */
        DSCHED_TstReq       ();
        DSCHED_UpdDynPrio   ();
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * Process of Scheduler which does all the necessary calculations.
 *
 * First the functions which calculate the dynamic priority are called.
 * Then the highest priority is searched and and the scheduling is calculated based on this search.
 * The calculation process is repeated as long as non exclusive physical ready FId exist. So the
 * maximum of parallel permissions possible is granted.
 *
 * \param       void
 * \return      void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void    DSCHED_Proc2( void)
{
    uint  idxFId;            /* fid loop variable                                                */
    uint  idxFIdMaxPrio;     /* buffer for fid number with highest priority                      */
    uint  idxFIdLst;         /* buffer for fid number                                            */
    uint  stRls;             /* buffer for release status                                        */
    sint  valMaxPrio;        /* buffer for highest prio value found                              */
#if (DSCHED_COEOM_SY != 0)
    uint  stPrmsOpMode;      /* local copy of the allowed operation modes                        */
#endif
#if (DSCHED_FIDMAXPRIOLST_SY != 0)
    uint idxFidSchedMaxPrio; /* loop index used to access array DSCHED_fidSchedMaxPrio_mp        */
    uint idxFidSchedRst;     /* loop index to reset array DSCHED_fidSchedMaxPrio_mp              */
#endif


    /* update calibration parameter pointers */
    DSCHED_SetCalPt();

    /* In 2 ECU systems , in slave ECU only the permission bit is computed based on GDI modes.
       The scheduling computation happens in the master */
#if (HESRV_HETYP_SY == HESRV_MASTERSLAVE)
    if (HESrv_stMSid == HESRV_SLAVE) /* SLAVE-ECU */
    {
        #if (DSCHED_COEOM_SY != 0)
        DSCHED_OpModeFlt();
        #endif
        return;
    }
#endif

    /* init to avoid warning (not really necessary) */
    idxFIdMaxPrio = 0;


#if (DSCHED_COEOM_SY != 0)
    if ((uint)DSCHED_GetMode() > 0u)
    {
        stPrmsOpMode = DSCHED_stPrmsOpModeIn;
    }
    else
    {
        stPrmsOpMode = DSCHED_NO_MODE;
    }
#endif
    valMaxPrio  = (sint) DSCHED_MIN_PRIO;


    /* Scheduling starts with ignition on, except WTT and ramp calculation */
    /**************************************************************************************/
    /* for all scheduled FId: mark the ones which can not run for different reasons and
       evaluate the highest priority of the others */
    for (idxFId = 1; idxFId < DSCHED_numFIdMaxNoAckn; idxFId++)
    {
        DSCHED_resetExCause(idxFId);
        /* MISRA RULE 13.5 VIOLATION: There are no side effects since the function calls have
                                       no other purpose than query of the actual status   */
        if(FID_CAN_RUN(idxFId) != FALSE)
        {
#if (DSCHED_COEOM_SY != 0)
            if (((uint)DSCHED_GetOpModeMsk(idxFId) & stPrmsOpMode) > 0u)
#endif
            {
                /* prio-sign must be positive (mark-bit not set) */
                if (DSCHED_DynPrio[idxFId] <= (sint16)DSCHED_MIN_PRIO)
                {
                    /* prio too low - don't run */
                    DSCHED_setMark (idxFId);
                    DSCHED_setExCause( idxFId, DSCHED_NO_PRIO);
                    DO_STOP_FID(idxFId);
                }
                else
                {
                    /* if prio higher than reference make it new max prio */
                    if (DSCHED_DynPrio[ idxFId ] > valMaxPrio)
                    {
                        valMaxPrio      = DSCHED_DynPrio[ idxFId ];
                        idxFIdMaxPrio   = idxFId;
                    }
                }
            }
#if (DSCHED_COEOM_SY != 0)
            else
            {
                /* Exclusion due to operation mode */
                DSCHED_setMark (idxFId);
                DSCHED_setExCause( idxFId, DSCHED_MODE_IMPOSSIBLE);
                DO_STOP_FID(idxFId);
            }
#endif
        }
        else
        {
            /* can not run (ready, inhibit or lock) */
            DSCHED_setMark    ( idxFId);
            DSCHED_setExCause ( idxFId, DSCHED_NO_RUN);
            DO_STOP_FID(idxFId);
        }
    } /* end of for (idxFId) */


#if (DSCHED_FIDMAXPRIOLST_SY != 0)
    /* Reset the array DSCHED_fidSchedMaxPrio_mp
    which comprises the scheduled fid with the highest priority. */
    for (idxFidSchedRst=0; idxFidSchedRst < DSCHED_FIDMAXPRIOLST_SY; idxFidSchedRst++)
    {
        DSCHED_fidSchedMaxPrio_mp[idxFidSchedRst] = 0;
    }

    idxFidSchedMaxPrio = 0;
#endif
    /******************************************************************************************/
    /* process loop as long a FId with high enough priority is available which can run,
       evaluate during each pass the highest priority for the next pass */
    while (valMaxPrio > (sint)DSCHED_MIN_PRIO)
    {
        /* eliminate the last highest priority for next scan and remember the index */
        DSCHED_setMark ( idxFIdMaxPrio);
        idxFIdLst      = idxFIdMaxPrio;

    /* Add an fid to the array DSCHED_fidSchedMaxPrio_mp
    which comprises the scheduled fid with the highest priority. */
#if (DSCHED_FIDMAXPRIOLST_SY != 0)
        if (idxFidSchedMaxPrio < DSCHED_FIDMAXPRIOLST_SY)
        {
            DSCHED_fidSchedMaxPrio_mp[idxFidSchedMaxPrio] = (uint16)idxFIdMaxPrio;
            idxFidSchedMaxPrio++;
        }
#endif

#if (DSCHED_COEOM_SY != 0)
        /* allow for the following FIds only such ones which have operation modes compatible
           with the higher priority FIds */
        stPrmsOpMode  &= (uint)DSCHED_GetOpModeMsk ( idxFIdMaxPrio );
#endif
        valMaxPrio = (sint) DSCHED_MIN_PRIO;
        stRls   = 1;


        /* Now scan all FId with acknowledge */
        for (idxFId = 1; idxFId < DSCHED_numFIdMaxAckn; idxFId++)
        {
            /* if actual scanned FID is not compatible with the highest priority FId from
               last scan */
            if (    (IS_INCOMPATIB (idxFIdLst, idxFId) > 0u)
            /* MISRA RULE 13.5 VIOLATION: There are no side effects since the function calls have
                                        no other purpose than query of the actual status   */
                 && (DSCHED_getActive ( idxFId) > 0u)        )
            {
                stRls   = 0;
                DSCHED_setExCause (idxFIdLst, idxFId);
            }

#if (DSCHED_COEOM_SY != 0)
            if (    (IS_INCOMPATIB (idxFIdLst, idxFId) > 0u)
                 || (  ( (uint)DSCHED_GetOpModeMsk(idxFId) & stPrmsOpMode) == 0u))
#else
            if (IS_INCOMPATIB (idxFIdLst, idxFId))
#endif
            {
                DSCHED_setMark    ( idxFId);
                DSCHED_setExCause ( idxFId, idxFIdLst);
                DO_STOP_FID( idxFId);
            }
            else
            {
                if (DSCHED_DynPrio[ idxFId ] > valMaxPrio)
                {
                    valMaxPrio = DSCHED_DynPrio [ idxFId ];
                    idxFIdMaxPrio = idxFId;
                }
            }
        }

        /* scan all FId without acknowledge */
        for (idxFId = DSCHED_numFIdMaxAckn; idxFId < DSCHED_numFIdMaxNoAckn; idxFId++)
        {
#if (DSCHED_COEOM_SY != 0)
            if (    (   (IS_INCOMPATIB (idxFIdLst, idxFId) > 0u)
                     && (stRls > 0u))
                 || (((uint)DSCHED_GetOpModeMsk(idxFId) & stPrmsOpMode) == 0u))
#else
            if ( IS_INCOMPATIB (idxFIdLst, idxFId) && (stRls > 0u))
#endif
            {
                DSCHED_setMark    ( idxFId);
                DSCHED_setExCause ( idxFId, idxFIdLst);
                DO_STOP_FID ( idxFId);
            }
            else
            {
                if (DSCHED_DynPrio[ idxFId ] > valMaxPrio)
                {
                    valMaxPrio = DSCHED_DynPrio[idxFId];
                    idxFIdMaxPrio = idxFId;
                }
            }
        } /* end of for (idxFId) */


        /* process scanning result */
        if (stRls > 0u)
        {
            DO_START_FID ( idxFIdLst);
        }
        else
        {
            DO_STOP_FID ( idxFIdLst);
        }
    } /* end of while (valMaxPrio) */

    /* reset all help marks to suppress their visibility on INCA */
    for (idxFId = 1; idxFId < DSCHED_numFIdMaxNoAckn ; idxFId++)
    {
        DSCHED_resetMark ( idxFId);   /* reset -> only positive value in VS100 */
    }
#if ((DSCHED_COEOM_SY != 0) || (CMBTYP_SY == CMBTYP_DS))
    DSCHED_OpModeFlt();
#endif


#if (DSCHED_COEOM_SY != 0)
    if ((uint)DSCHED_GetMode() > 0u)
    {
        DSCHED_SetOpModeDem((uint16) stPrmsOpMode);
    }
    else
    {
        DSCHED_SetOpModeDem(DSCHED_GetDflOpMode());
    }
#endif
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END




/**
 ***************************************************************************************************
 * Scheduler 20 ms process which assures that a change in operation mode will cause the stop
 * of all incompatible FId.
 *
 *
 * \param      void
 * \return     void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */


__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void    DSCHED_20msProc ( void)
{
#if (DSCHED_COEOM_SY != 0)
    static uint16 stSelOpModeOld;
#endif
#if (CMBTYP_SY == CMBTYP_DS)
    static uint16 stDrvModeOld;

    /* get actual drive mode */
    DSCHED_stDrvMode = (uint16)DSCHED_GetDrvMode();

    /* assures drive-mode is feasible for all scheduled FID */
    /* detect change */
    if (DSCHED_stDrvMode != stDrvModeOld) /* drive mode has changed */
    {
        /* call update of final permission */
        DSCHED_OpModeFlt();
        stDrvModeOld   = DSCHED_stDrvMode;
    }
#endif

#if (DSCHED_COEOM_SY != 0)      /* function must always exist to make configuration easy */
    /* assures operation-mode is feasible for all scheduled FID */
    /* detect change */
    if ((uint16)DSCHED_stSelOpMode != stSelOpModeOld) /* if active operation mode has changed  */
    {
        /* call update of final permission */
        DSCHED_OpModeFlt();
        stSelOpModeOld = (uint16)DSCHED_stSelOpMode;
    }
#endif
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

