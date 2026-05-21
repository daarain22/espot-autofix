

/*
********************************************************************************************************************** 
*
* COPYRIGHT RESERVED, 2016 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
********************************************************************************************************************** 
*/


#ifndef ECUM_CFG_PBEXT_H
#define ECUM_CFG_PBEXT_H

/*
****************************************************************************************************
* 									Includes
****************************************************************************************************
*/
#include "Std_Types.h"

#if (!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION) || (STD_TYPES_AR_RELEASE_MAJOR_VERSION != 4))
#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(STD_TYPES_AR_RELEASE_MINOR_VERSION) || (STD_TYPES_AR_RELEASE_MINOR_VERSION != 0))
#error “AUTOSAR minor version undefined or mismatched“
#endif

#include "rba_IoMcuDio.h"


/*****************************************************************************************************
 *                                   CONFIGURATION PARAMETERS
 ****************************************************************************************************/

#define ECUM_PBDETERMINE_VIA_PORT_ENABLE FALSE

/*This file is empty because the EcuMRbDeterminePb container in EcuMGeneral is not Configured*/

#endif /*EcuM_Cfg_PbExt_H*/
