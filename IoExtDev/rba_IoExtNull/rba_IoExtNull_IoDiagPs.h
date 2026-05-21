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

#ifndef RBA_IOEXTNULL_IODIAGPS_H
#define RBA_IOEXTNULL_IODIAGPS_H

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoExtNull.h"

#if (RBA_IOEXTNULL_CFG_MODULE_ACTIVE == STD_ON)

#if (RBA_IOEXTNULL_CFG_IODIAGPS_API == STD_ON)
# include "rba_IoDiagPs.h"
# if ((!defined(RBA_IODIAGPS_AR_RELEASE_MAJOR_VERSION)) ||                                                            \
               (RBA_IODIAGPS_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTNULL_AR_RELEASE_MAJOR_VERSION))
#  error "AUTOSAR major version undefined or mismatched"
# endif
# if ((!defined(RBA_IODIAGPS_AR_RELEASE_MINOR_VERSION)) ||                                                            \
               (RBA_IODIAGPS_AR_RELEASE_MINOR_VERSION != RBA_IOEXTNULL_AR_RELEASE_MINOR_VERSION))
#  error "AUTOSAR minor version undefined or mismatched"
# endif
#endif

//---------------------------------------------------------------------------------------------------------------------
// Constants
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTNULL_START_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTNULL_MEMMAP_H

#if (RBA_IOEXTNULL_CFG_IODIAGPS_API == STD_ON)
extern const rba_IoDiagPs_DeviceInterfaceDio_tst rba_IoExtNull_IoDiagPsInterfaceDio_cst;
extern const rba_IoDiagPs_DeviceInterfacePwm_tst rba_IoExtNull_IoDiagPsInterfacePwm_cst;
#endif

#define  RBA_IOEXTNULL_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTNULL_MEMMAP_H

#endif

#endif
