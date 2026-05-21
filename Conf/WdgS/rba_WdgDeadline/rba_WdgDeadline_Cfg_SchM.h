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
* $Namespace_:\Deliveries\DGS_MDG1$
* $Class_____:H$
* $Name______:rba_WdgDeadline_Cfg_SchM$
* $Variant___:13.11.00_COMMON$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/


#ifndef RBA_WDGDEADLINE_CFG_SCHM_H
#define RBA_WDGDEADLINE_CFG_SCHM_H

#include "rba_BswSrv.h"

#define SchM_Enter_rba_WdgDeadline(RBA_WDGDEADLINE_RESOURCE)        RBA_BSWSRV_GET_LOCK_COMMON()
#define SchM_Exit_rba_WdgDeadline(RBA_WDGDEADLINE_RESOURCE)         RBA_BSWSRV_RELEASE_LOCK_COMMON()

#endif /* RBA_WDGDEADLINE_CFG_SCHM_H */

/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* 13.11.00_COMMON; 0     25.11.2013 PBR4KOR
*   GIT Synchronization:
*   Tag: BASD_TRANSFER_13.11.00_2
*   SHA1 Id:  d8b8512618fd76bae32fb38cbf616f5e1114d6e2
* 
* 13.05.00_COMMON; 0     29.05.2013 SMT6KOR
*   Git synchronization of the May 2013 delivery
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name______:rba_WdgDeadline_Cfg_SchM$
**********************************************************************************************************************
</BASDKey>*/
