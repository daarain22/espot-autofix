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

/**
 ***************************************************************************************************
 * Initialisation of DSMDUR.
 *
 * The counter event detection is initialised with the actual values of distance and operation
 * time.
 *
 * !!! You may call this function only in context of central cooperative DSM actor !!!
 *
 * \param     void
 * \return    void
 * \usedresources    ATTENENTION: the values of the counters must be available at time of
 *                                initialization, otherwise allways the full distance will
 *                                be added as soon as counting starts.
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSMDur_Init(void)
{
    /* set the counter reference values to invalid */
    DSMDur_lRef    = DSMDUR_CTR_INVLD;
    DSMDur_lRef10m = DSMDUR_CTR_INVLD;
    DSMDur_tiRef   = DSMDUR_CTR_INVLD;
    #if((DSMDUR_SUPPID4D_SC > 0) ||(DSMDUR_SUPPID4E_SC >0))
    DSMDur_tiRef60s = DSMDUR_CTR_INVLD;
    #endif
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * Reinitialisation of DSMDUR.
 *
 * Resets the marker for warm up cycle detection.
 *
 * !!! You may call this function only in context of central cooperative DSM actor !!!
 *
 * \param     void
 * \return    void
 * \usedresources
 *
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSMDur_ReInit(void)
{
    /* reset the marker for warm up cycle detection */
    DSMDur_stWUCLst = 0;

#if (DSMDUR_MIL_GLB_SY > 0)
    /* reset the lock for the 40 WUC counter for this drive */
    DSMDur_st40WUCLck = FALSE;
#endif
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
