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
 *             DSM - Initialization of DSQs
 *
 * \scope      INTERN
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "common.h"       /* Project definitions                                                */
#include "dsq_inf.h"

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

/**
 ***************************************************************************************************
 * init all Signal quality status to not available
 *
 * The init value must be not available, because at init the signal values are not valid.
 * As soon as the modules generate the first time their values they will set the quality to valid.
 *
 *
 * \param           void
 * \return           void
 * \retval
 * \retval
 * \seealso
 * \usedresources   status word in status array of signal qualities
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSQ_Proc_Ini(void)
{
    uint16    idx;

    /* Loop over all signal qualities */
    for(idx = 0; idx < (DSM_ctCfgDSQMax - DSM_ctCfgDFCMax); idx++)
    {
        DSQ_st[idx] = (uint8) DSM_ST_QUALITY_MAX;
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

