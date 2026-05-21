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
 * $Namespace_:\Comp\rba_IoDiagPwr$
 * $Class_____:H$
 * $Name______:rba_IoDiagPwr_Cfg_SchM$
 * $Variant___:AR40.3.1.0$
 * $Revision__:1$
 **********************************************************************************************************************
</BASDKey>*/

#ifndef RBA_IODIAGPWR_CFG_SCHM_H
#define RBA_IODIAGPWR_CFG_SCHM_H

#include "rba_BswSrv.h"

/* Global variables exclusive area
 * Due to access of signal specific global variables
 * => protection via RBA_BSWSRV_GET_LOCK_COMMON()
 *                   RBA_BSWSRV_RELEASE_LOCK_COMMON()
 */
#define SchM_Enter_rba_IoDiagPwr_GlobalVariables()     RBA_BSWSRV_GET_LOCK_COMMON()
#define SchM_Exit_rba_IoDiagPwr_GlobalVariables()      RBA_BSWSRV_RELEASE_LOCK_COMMON()

#endif

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.3.1.0; 1     29.10.2013 MCH1FE
 *   AR40.3.1.0 Findings after review and test
 * 
 * AR40.3.1.0; 0     25.10.2013 MCH1FE
 *   
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:rba_IoDiagPwr_Cfg_SchM$
 **********************************************************************************************************************
</BASDKey>*/
