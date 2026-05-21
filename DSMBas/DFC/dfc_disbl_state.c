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
 *  DSM Native fault check interface implementation.
 *
 *  This function gets the disable state of a DFC.
 *
 * \scope           API
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

/* no configuration headers are allowed here, because the lib can't be adopted to them             */
#include "common.h"         /* Project definitions                                              */
#include "dfc_inf.h"



/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/**
 ***************************************************************************************************
 * DSM_GetDFCDisblSt - Get disable state of a DFC
 *
 * This function returns the current disable state of a DFC
 *
 *  Bit assignment: (MSB)7 6 5 4 3 2 1 0 (LSB)
 *                       | | | | | | | |
 *                       | | | | | | | \_  -- Dynamic disable (enable modes /tester influence)
 *                       | | | | | | \___  -- Static disable (Unused DFC)
 *                       | | | | | \_____  -- DFC assigned to fault class 0
 *                       | | | | \_______  -- Unused
 *                       | | | \_________  -- Unused
 *                       | | \___________  -- Unused
 *                       | \_____________  -- Unused
 *                        \______________  -- Unused
 *
 *
 *
 *
 * \param        idxDFC           - index of DFC
 * \return       uint             - Disable state of DFC
 * \retval
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DSM_GetDFCDisblSt(uint idxDFC)
{
    uint retVal;
    uint32 stClbDisblMsk;         /* buffer for DFC specific disbale mask (application value)       */
    uint32 stEnMode;              /* buffer for enable status of disable handling                   */

    retVal = 0;

    /* get DFC specific mask with relevant disable conditions (calibration value) */
    stClbDisblMsk = DFC_GetCtlDisableMsk(idxDFC);

    /* get current enable modes from DSM configuration */
    #if (DFC_DISBLMSKBYTES_SY != 4)
    stEnMode = (uint32)DFC_GetEnModes();
    #else
    stEnMode = DFC_GetEnModes32();
    #endif

    /* Dynamic disable state - either due to operating condition or tester influence */
    /* Unused DFC bit should be masked as it is  static disable and not dynamic */
    if (  ((stClbDisblMsk & stEnMode & (~DFC_DISBL_MSK_DFC_UNUSED_MSK)) > 0)
        ||(DFES_stCtlSetting > 0)
       )
    {
        retVal |= (uint)(DSM_ST_DFC_DYN_DISBL_MSK);
    }

    /* Unused DFC - both DFC_DisblMsk_C and DSMAppl_DFCDisblGrp%_CA are considered */
    if ((stClbDisblMsk & DFC_DISBL_MSK_DFC_UNUSED_MSK) > 0u)
    {
        retVal |= (uint)(DSM_ST_DFC_STAT_DISBL_MSK);
    }

    /* Fault class calibrated to zero */
    if (DFES_GetFltCls(idxDFC) == 0)
    {
        retVal |= (uint)(DSM_ST_DFC_FLTCLS_DISBL_MSK);
    }

    return (retVal);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
