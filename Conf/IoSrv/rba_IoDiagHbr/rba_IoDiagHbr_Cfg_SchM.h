/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2013. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Deliveries\DGS_MDG1$
* $Class_____:H$
* $Name______:rba_IoDiagHbr_Cfg_SchM$
* $Variant___:14.03.00_MDG1_COMMON$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#ifndef RBA_IODIAGHBR_CFG_SCHM_H
#define RBA_IODIAGHBR_CFG_SCHM_H

#include "rba_BswSrv.h"

/* Global variables exclusive area
 * Due to access of signal specific global variables
 * => protection via RBA_BSWSRV_GET_LOCK_COMMON()
 *                   RBA_BSWSRV_RELEASE_LOCK_COMMON()
 */
#define SchM_Enter_rba_IoDiagHbr_GlobalVariables()     RBA_BSWSRV_GET_LOCK_COMMON()
#define SchM_Exit_rba_IoDiagHbr_GlobalVariables()      RBA_BSWSRV_RELEASE_LOCK_COMMON()

#endif

/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* 14.03.00_MDG1_COMMON; 0     14.03.2014 SMT6KOR
*   Git Synchronization:Tag: BASD_TRANSFER_14.03.00_1
*   SHA1 ID: ae83fdb8fdf7a22e339c24fd0933fa6abbc004e6
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name______:rba_IoDiagHbr_Cfg_SchM$
**********************************************************************************************************************
</BASDKey>*/
