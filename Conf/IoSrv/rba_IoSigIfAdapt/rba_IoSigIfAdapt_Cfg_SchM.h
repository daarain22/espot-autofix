/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, 2011 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Deliveries\DGS_MDG1$
* $Class_____:H$
* $Name______:rba_IoSigIfAdapt_Cfg_SchM$
* $Variant___:13.11.00_COMMON$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#ifndef RBA_IOSIGIFADAPT_CFG_SCHM_H
#define RBA_IOSIGIFADAPT_CFG_SCHM_H

#include "rba_BswSrv.h"

#define SchM_Enter_rba_IoSigIfAdapt_CopyBuffer()      RBA_BSWSRV_GET_LOCK_COMMON()
#define SchM_Exit_rba_IoSigIfAdapt_CopyBuffer()       RBA_BSWSRV_RELEASE_LOCK_COMMON()

/* endif RBA_IOSIGIFADAPT_CFG_SCHM_H */
#endif
