/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, 2013 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\BswM$
 * $Class_____:H$
 * $Name______:BswM_Prv_ProcessDelayedReqst$
 * $Variant___:AR40.6.0.0$
 * $Revision__:1$
 **********************************************************************************************************************
</BASDKey>*/

#ifndef BSWM_PROCESSDELAYEDREQST_H
#define BSWM_PROCESSDELAYEDREQST_H

#include "Std_Types.h"

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"

/* function to process the delayed requests stored in the queue. */
extern FUNC(void, BSWM_CODE) BswM_Prv_ProcessDelayedReqst( void );

#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#endif /* BSWM_PROCESSDELAYEDREQST_H */

/*
<BASDKey>
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $History___:
 * 
 * AR40.6.0.0; 1     06.06.2014 PMR1KOR
 *   CSCRM00631842: To Do points
 * 
 * AR40.6.0.0; 0     28.03.2014 GJR1KOR
 *   CSCRM00627438: Support for SplitBSW
 * 
 * $
 **********************************************************************************************************************

 **********************************************************************************************************************
 * End of header file: $Name______:BswM_Prv_ProcessDelayedReqst$
 **********************************************************************************************************************
</BASDKey>
*/
