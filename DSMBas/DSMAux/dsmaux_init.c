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


/**
 ***************************************************************************************************
 * \moduledescription
 *              DSM - Auxiliary handle trigger condtions
 *                   Initialization
 *
 *
 * \scope       INTERN
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "common.h"       /* Project definitions                                                */
#include "dsmaux_inf.h"


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/* check for system constants (and unsupported system conditions) */

#ifndef DSMBAS_KEYONCYCFLCTRIG_SC
  #error >>>> 'DSMBAS_KEYONCYCFLCTRIG_SC' undefined!
#endif

/*
 ***************************************************************************************************
 * Process prototypes
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSMAUX_Proc_Ini(void);
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSMAUX_Proc_Last_Ini(void);
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

 /*
 ***************************************************************************************************
 * Interface functions
 ***************************************************************************************************
 */

/**
 ***************************************************************************************************
 * DSMAUX Init Process
 *
 * Initialisation of DSMAUX values and Triggers
 * Triggers are reset depending on completed DCy.
 *
 * param            -
 * \return          -.
 * \retval
 * \retval
 * \seealso
 * \usedresources
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSMAUX_Proc_Ini(void)
{
   if(DSMAUX_stDCy == DSMAUX_DCY_COMPLETE)
   {
      /* Driving Cycle complete */
      DSMAUX_Init(DSMAUX_INITDC);
   }
   else
   {
      /* Driving Cycle not complete */
      DSMAUX_Init(DSMAUX_INIT);
   }
   DSMAUX_MsgCopy();

}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

/**
 ***************************************************************************************************
 * DSMAUX Init Process
 *
 * Final process of DSM initialization
 *
 * param            -
 * \return          -.
 * \retval
 * \retval
 * \seealso
 * \usedresources
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSMAUX_Proc_Last_Ini(void)
{
    /* Signalize ASW that initialization is finished and DSM is ready: */
    DSM_TripChgFinshd = TRUE;
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END



/**
 ***************************************************************************************************
 * Init the Trigger states
 *
 * Set the allways on Trigger and the 200ms time trigger to fullfilled
 * and reset all the others (in case of completed DCy)
 *
 * param            stInit: DCy complete or not complete
 * \return          -.
 * \retval
 * \retval
 * \seealso
 * \usedresources
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSMAUX_Init(uint stInit)
{
    uint  curr_trig;
#if (DSM_INIT_MONITORS_FUNCTION_NR >0)
    uint idxInitMonEvtCalls;
#endif

    /* reset triggers only if DCy has been completed before.
       For most triggers reset at every  Ini/Reini (and hence allocation in volatile RAM) were sufficient.
       But some triggers like Misfire Heal Simcond should not get lost if they are set in
       a key on cycle w/o completed engine start detection.
    */
    if (stInit == DSMAUX_INITDC)
    {
        /* reset of all trigger (including all trigger allocated via *conf.xml)   */
        for (curr_trig = 0; curr_trig < DSMAUX_CT_DTRG; curr_trig++)
        {
            DSMAUX_DTRG[curr_trig] = 0;
        }
    }
    #if (DSM_WUCDET_SY == 4)
    /* Also update old buffered value to detect new rising edge on WUC */
    DSMAUX_stWUCOld = FALSE;
    #endif

    /* Set the 200ms Time Trigger and the AlwaysTrue Trigger immediately to fullfilled */
    DSMAUX_DTRG[DTRG_Time200ms.id] = 1;
    DSMAUX_DTRG[DTRG_AlwaysTrue.id] = 1;

    #if (DSMBAS_KEYONCYCFLCTRIG_SC > 0)
    /* Set trigger for fault counter as soon as a new key-on cycle is started */
    DSMAUX_DTRG[DTRG_KeyOnCycleFLC.id] = 1;
    #endif


    /* store the initialization state for the clear calibration label, to make it possible to
       detect changes                                                                             */
    DSMAUX_stClearDemand = DSMAUX_xClearTrg_C;

    #if (DSM_WUCDET_SY != 4)
    /* reset the marker to storage start temperature for warm up cycle detection,
       after cancelled postdrive the start temperature have to read out again */
    DSMAUX_stRefTemp = FALSE;

    /* reset start coolant temperature to zero */
    DSMAUX_tClntStrt = 0;
    #endif

    /* reset the marker for engine start finished detection */
    DSMAUX_stStrtEnd = FALSE;



#if (DSM_INIT_MONITORS_FUNCTION_NR >0)
    if(
         ((uint)DSM_stReInit == DSM_REINIT_IDLE) )
    {
    /* trigger InitMonitorForEvent from DSMAUX_Init only at real startup,
       otherweise it is handled by responsible transition state machines */
        for(idxInitMonEvtCalls=0u;
                idxInitMonEvtCalls < DSM_INIT_MONITORS_FUNCTION_NR;
                idxInitMonEvtCalls++ )
        {
            (*DSM_InitMonEvtFunc[idxInitMonEvtCalls])(DEM_INIT_MONITOR_RESTART);
        }
    }
#endif
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
