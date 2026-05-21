/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\BswM$
 * $Class_____:H$
 * $Name______:BswM_Cfg_SchM$
 * $Variant___:AR40.5.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

#ifndef BSWM_CFG_SCHM_H_
#define BSWM_CFG_SCHM_H_

#include "SchM.h"
#include "rba_BswSrv.h"

#define SchM_Enter_BswM(X) RBA_BSWSRV_GET_LOCK_COMMON()
#define SchM_Exit_BswM(X)  RBA_BSWSRV_RELEASE_LOCK_COMMON()

#endif /* BSWM_CFG_SCHM_H_ */

/*
<BASDKey>
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $History___:
 * 
 * AR40.5.0.0; 0     10.01.2014 PMR1KOR
 *   CSCRM00564146: ToDo Points
 * 
 * $
 **********************************************************************************************************************
 
 **********************************************************************************************************************
 * End of header file: $Name______:BswM_Cfg_SchM$
 **********************************************************************************************************************
</BASDKey>
*/
