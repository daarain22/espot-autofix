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

#include "common.h"
#include "dsmdur_inf.h"

#ifndef DSMDUR_MIL_GLB_SY
  #error >>>> 'DSMDUR_MIL_GLB_SY' undefined!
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
 * Reset of DSMDUR on tester request.
 *
 * This function must be scheduled by the DSM clear task. It resets all counters.
 *
 * !!! You may call this function only in context of central cooperative DSM actor !!!
 * OS_DSM_Clear_Task belongs to cooperative central DSM actor, currently.
 *
 * \param     void
 * \return    void
 * \usedresources
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSMDur_DSMClearTaskProc(void)
{
    #if (DSMDUR_GLB_CNT_ENBL > 0)
    uint idx;     /* loop variable */
    #endif
    /* set the counter reference values to invalid */
    DSMDur_lRef    = DSMDUR_CTR_INVLD;
    DSMDur_lRef10m = DSMDUR_CTR_INVLD;
    DSMDur_tiRef   = DSMDUR_CTR_INVLD;
    #if((DSMDUR_SUPPID4D_SC > 0) ||(DSMDUR_SUPPID4E_SC >0))
    DSMDur_tiRef60s = DSMDUR_CTR_INVLD;
    #endif

    #if (DSMDUR_GLB_CNT_ENBL > 0)
    /* reset the global counters */
    for(idx = 0; idx < (uint) DSMDur_numGlbCnt ; idx++)
    {
        DSMDur_ctGlb[idx] = 0;
    }
    #endif

    /* reset the PID counters */
    DSMDur_ctPID21h = 0;
    DSMDur_ctPID31h = 0;
    #if(DSMDUR_SUPPID4D_SC > 0)
    DSMDur_cntrPID4Dh = 0;
    #endif
    #if(DSMDUR_SUPPID4E_SC > 0)
    DSMDur_cntrPID4Eh = 0;
    #endif

#if (DSMDUR_MIL_GLB_SY > 0)
    /* reset the counter for Mode3 info of external ECUs */
    DSMDur_ct40WUC = 0;
    DSMDur_st40WUCLck = FALSE;
#endif
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
