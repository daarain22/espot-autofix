/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\rba_IoDiagPs$
 * $Class_____:H$
 * $Name______:rba_IoDiagPs_Cfg_SchM$
 * $Variant___:AR40.1.3.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

#ifndef SCHM_RBA_IODIAGPS_H
#define SCHM_RBA_IODIAGPS_H

#include "rba_BswSrv.h"

/* Global variables exclusive area
 * Due to access of signal specific global variables
 * => protection via RBA_BSWSRV_GET_LOCK_COMMON()
 *                   RBA_BSWSRV_RELEASE_LOCK_COMMON()
 */
#define SchM_Enter_rba_IoDiagPs_GlobalVariables()     RBA_BSWSRV_GET_LOCK_COMMON()
#define SchM_Exit_rba_IoDiagPs_GlobalVariables()      RBA_BSWSRV_RELEASE_LOCK_COMMON()


#endif

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.1.3.0; 0     29.11.2012 UNS2SI
 *   GIT-BASD Transfer E11/12
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:rba_IoDiagPs_Cfg_SchM$
 **********************************************************************************************************************
</BASDKey>*/

