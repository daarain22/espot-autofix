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
 * Avs_GetCtlSize - Function returns the size of configured control bytes of the specified AdjVal
 *
 * With this function the user is able to check the size of the control bytes for anadjustment
 * value. Now he can checkwhether the size of his buffer is sufficient for the adjustment value
 * specified by idxAdjVal_ui.
 * In addition he can check during a diagnostic communication how much control bytes he has to
 * receive from the diagnosis tester for this AdjVal.
 *
 * \param           AVS_Id_t idAvs      - Index of the AdjVal from which size is requested
 * \return          uint numBytes_u32   - Size of specified AdjVal in bytes (0xFF if invalid)
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__avs__LowSpeed__START

uint8 Avs_GetCtlSize(AVS_Id_t idAvs)
{
    /*
    ************************************************************************************************
    * Local - Variables
    ************************************************************************************************
    */

    uint8 numBytes_u8;     /* Size of AdjVal in bytes. */
    uint8 RetVal_u8;       /* Return value                                                         */

    /*
    ************************************************************************************************
    * SourceCode
    ************************************************************************************************
    */

    /* Check whether the given index for the AdjVal is supported                                  */
    if( (idAvs > AVS_DEFAULT) && (idAvs < AVS_MAX_VAL ))
    {
        /* AdjVal is supported                                                                    */
        /* Get the configured size of control bytes                                               */
        numBytes_u8 = Avs_AdjValCfgTab_cs[idAvs].numCtlBytes_u8;
        RetVal_u8 = numBytes_u8;
    }
    else
    {
        RetVal_u8 = AVS_GETCTLSIZE_E_NOTSUPP_E;
    }
    return(RetVal_u8);
}

__PRAGMA_USE__CODE__avs__LowSpeed__END
