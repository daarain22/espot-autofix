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
* $Namespace_:\Development\Dev_MVC_B$
* $Class_____:H$
* $Name______:rba_SyC_Cfg_Prv$
* $Variant___:15.03.00_COMMON$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#ifndef RBA_SYC_CFG_PRV_H_
#define RBA_SYC_CFG_PRV_H_

/* This private header file contains extern declarations of variables used across multiple integration code files */


#include "Std_Types.h"
#include "NvM.h"


#define RBA_SYC_START_SEC_VAR_POWER_ON_CLEARED_8
#include "rba_SyC_Cfg_MemMap.h"
extern uint8 RBA_SYC_STATESTRANSITIONS_REQUESTWAIT_EXAMPLE_CFG;
#define RBA_SYC_STOP_SEC_VAR_POWER_ON_CLEARED_8
#include "rba_SyC_Cfg_MemMap.h"

extern boolean testmode;

/* indicate if NvM_WriteAll is finished via multiblock callback */
//not used anymore//extern boolean intEepWriteFinished_b;

extern uint32 intNvMReadAllTimestamp_u32;
extern uint32 intNvMReadAllLastStart_us_u32;
extern boolean intNvMWriteAllHasFinished_b;
extern boolean intPostDriveCompleted;

void intNvmMultiBlockOperationCallback (uint8 ServiceId, NvM_RequestResultType JobResult);
void intIndicateOsIniHasFinished(void);

/* RBA_SYC_CFG_PRV_H_*/
#endif

/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* 15.03.00_COMMON; 0     10.03.2015 NNR6KOR
*   BASD_TRANSFER_1503_#3
*   SHA1 ID: c01eb4fc409aed42fe89255cc96362f1495dbf95
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name______:rba_SyC_Cfg_Prv$
**********************************************************************************************************************
</BASDKey>*/
