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

//---------------------------------------------------------------------------------------------------------------------
// Friends header for rba_IoDiagPs
//---------------------------------------------------------------------------------------------------------------------

#ifndef RBA_IOSIGDIO_RBA_IODIAGPS_H
#define RBA_IOSIGDIO_RBA_IODIAGPS_H

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------
#include "rba_IoSigDio.h"


#if (RBA_IOSIGDIO_CFG_MODULE_ACTIVE == STD_ON)
# if (RBA_IOSIGDIO_CFG_CALIBRATION_SUPPORT == STD_ON)

//---------------------------------------------------------------------------------------------------------------------
// Function prototypes
//---------------------------------------------------------------------------------------------------------------------
#define  RBA_IOSIGDIO_START_SEC_CODE
#include RBA_IOSIGDIO_CFG_MEMMAP_H
extern uint16 rba_IoSigDio_Cal(uint16 idAswSignal_u16);
#define  RBA_IOSIGDIO_STOP_SEC_CODE
#include RBA_IOSIGDIO_CFG_MEMMAP_H

# endif // # if (RBA_IOSIGDIO_CFG_CALIBRATION_SUPPORT == STD_ON)
#endif // #if (RBA_IOSIGDIO_CFG_MODULE_ACTIVE == STD_ON)


#endif
