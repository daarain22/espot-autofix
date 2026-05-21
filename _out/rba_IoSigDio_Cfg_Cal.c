/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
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
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *
 ***************************************************************************************************
</RBHead>*/

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
#include "rba_IoSigDio.h"
#include "rba_IoSigDio_Prv.h"

#if (RBA_IOSIGDIO_CFG_MODULE_ACTIVE == STD_ON)
# if (RBA_IOSIGDIO_CFG_CALIBRATION_SUPPORT == STD_ON)
// include RTA-RTE generated file with access functions for calibration variables
#  include "SchM_rba_IoSigDio.h"


/*
 **********************************************************************************************************************
 * Function prototypes
 **********************************************************************************************************************
*/
#define  RBA_IOSIGDIO_START_SEC_CODE
#include RBA_IOSIGDIO_CFG_MEMMAP_H
uint16 rba_IoSigDio_Cal(uint16 idAswSignal_u16)
{
    uint16 idCalSignal_u16 = idAswSignal_u16;

    if (NULL_PTR != rba_IoSigDio_Prv_PbConfig_pcst)
    {
    }
    else
    {
        // no post build initialisation performed up to now, return the signal id 1:1
        // and let the service function handle this
    }

    return idCalSignal_u16;
}
#define  RBA_IOSIGDIO_STOP_SEC_CODE
#include RBA_IOSIGDIO_CFG_MEMMAP_H

# endif // # if (RBA_IOSIGDIO_CFG_CALIBRATION_SUPPORT == STD_ON)
#endif // #if (RBA_IOSIGDIO_CFG_MODULE_ACTIVE == STD_ON)
