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
* $Name______:rba_IoExtFscDcdc_Cfg_SchM$
* $Variant___:13.05.00_COMMON$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#ifndef SCHM_RBA_IOEXTFSCDCDC_H
#define SCHM_RBA_IOEXTFSCDCDC_H

#include "rba_BswSrv.h"


/* Note on exclusive area "SetRequest":
 * If at least one rba_IoExtFscSrv interface function is called from other cores than the rba_IoExtFscSrv processes,
 * then this exclusive area must be expanded to a CommonLock (Spinlock + Interrupt Lock).
 * Else this exclusive can be expanded to a interrupt lock
 */
#define SchM_Enter_rba_IoExtFscDcdc_StatusGetVar()        rba_BswSrv_GetLockCommon()
#define SchM_Exit_rba_IoExtFscDcdc_StatusGetVar()         rba_BswSrv_ReleaseLockCommon()

#define SchM_Enter_rba_IoExtFscDcdc_StatusSetVar()     rba_BswSrv_GetLockCommon()
#define SchM_Exit_rba_IoExtFscDcdc_StatusSetVar()      rba_BswSrv_ReleaseLockCommon()

#define SchM_Enter_rba_IoExtFscDcdc_CErr()     rba_BswSrv_GetLockCommon()
#define SchM_Exit_rba_IoExtFscDcdc_CErr()      rba_BswSrv_ReleaseLockCommon()

#define SchM_Enter_rba_IoExtFscDcdc_Diag()     rba_BswSrv_GetLockCommon()
#define SchM_Exit_rba_IoExtFscDcdc_Diag()      rba_BswSrv_ReleaseLockCommon()


/* endif SCHM_RBA_IOEXTFSCDCDC_H */
#endif

/*<BASDKey>
**********************************************************************************************************************
* $History__:$
**********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name___:$
**********************************************************************************************************************
</BASDKey>*/
