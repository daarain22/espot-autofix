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
#include "avs_inf.h"
#include "avs_priv.h"
/**
 ***************************************************************************************************
 * Avs_GetValueSize - Function returns the size in bytes of the specified AdjVal
 *
 * With this function the user is able to check the size of the adjustment value. Now he can check
 * whether the size of his buffer is sufficient for the adjustment value specified by idxAdjVal_ui.
 * In addition he can check during a diagnostic communication how much bytes he has to receive from
 * the diagnosis tester for this AdjVal.
 *
 * \param           AVS_Id_t idAvs      - Index of the AdjVal from which size is requested
 * \return          uint numBytes_u32   - Size of specified AdjVal in bytes
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__avs__LowSpeed__START

uint16 Avs_GetValueSize(AVS_Id_t idAvs)
{
    /*
    ************************************************************************************************
    * Local - Variables
    ************************************************************************************************
    */

    uint16 numBytes_u16 = 0; /* Size of AdjVal in bytes. Zero if the AdjVal is not supported */

    /*
    ************************************************************************************************
    * SourceCode
    ************************************************************************************************
    */

    /* Check whether the given index for the AdjVal is supported */
    if( (idAvs > AVS_DEFAULT) && (idAvs < AVS_MAX_VAL) )
    {
        /* AdjVal is supported */
        /* Get the configured size */
        numBytes_u16 = Avs_AdjValCfgTab_cs[idAvs].numBytes_u16;
    }
    return(numBytes_u16);
}

__PRAGMA_USE__CODE__avs__LowSpeed__END
