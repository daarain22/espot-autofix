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

#ifndef RBA_MRLY_CFG_H_
#define RBA_MRLY_CFG_H_

/*
 ***********************************************************************************************************************
 * Includes
 ***********************************************************************************************************************
 */
 
 
#include "Std_Types.h"
#include "rba_BswSrv.h" 


/*
 ***********************************************************************************************************************
 * PreCompile configuration
 ***********************************************************************************************************************
 */

#define RBA_MRLY_MEMMAP_H "rba_MRly_Cfg_MemMap.h"

/* Development error detection reports enabled */
#define RBA_MRLY_CFG_DEV_ERROR_DETECT


/* Get Version API enabled */
#define RBA_MRLY_CFG_VERSION_INFO_API


#define RBA_MRLY_CFG_MECHANICALDIAGNOSIS_INHIBITION 0


#endif /* RBA_MRLY_CFG_H_ */


