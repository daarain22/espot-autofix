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
* $Name______:rba_SyC_Cfg_SchM$
* $Variant___:14.03.00_COMMON$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/


#ifndef RBA_SYC_CFG_SCHM_H_
#define RBA_SYC_CFG_SCHM_H_

#include "rba_BswSrv.h"


/*
 * Mapping of enter & leave of critical sections to an implementation
 * currently a common-lock is used
 * in future the RTE mechanism with SchM_Enter/Exit can be used
 */

#define                RBA_SYC_POWERON_ENTER_CRITICAL_SECTION(X) rba_BswSrv_GetLockCommon()
#define                RBA_SYC_POWERON_LEAVE_CRITICAL_SECTION(X) rba_BswSrv_ReleaseLockCommon()

#define                 RBA_SYC_STATES_ENTER_CRITICAL_SECTION(X) rba_BswSrv_GetLockCommon()
#define                 RBA_SYC_STATES_LEAVE_CRITICAL_SECTION(X) rba_BswSrv_ReleaseLockCommon()

#define            RBA_SYC_STATES_INIT_ENTER_CRITICAL_SECTION(X) rba_BswSrv_GetLockCommon()
#define            RBA_SYC_STATES_INIT_LEAVE_CRITICAL_SECTION(X) rba_BswSrv_ReleaseLockCommon()

#define            RBA_SYC_STATES_WAIT_ENTER_CRITICAL_SECTION(X) rba_BswSrv_GetLockCommon()
#define            RBA_SYC_STATES_WAIT_LEAVE_CRITICAL_SECTION(X) rba_BswSrv_ReleaseLockCommon()

#define    RBA_SYC_STATES_PREPAREDRIVE_ENTER_CRITICAL_SECTION(X) rba_BswSrv_GetLockCommon()
#define    RBA_SYC_STATES_PREPAREDRIVE_LEAVE_CRITICAL_SECTION(X) rba_BswSrv_ReleaseLockCommon()

#define       RBA_SYC_STATES_POSTDRIVE_ENTER_CRITICAL_SECTION(X) rba_BswSrv_GetLockCommon()
#define       RBA_SYC_STATES_POSTDRIVE_LEAVE_CRITICAL_SECTION(X) rba_BswSrv_ReleaseLockCommon()

#define RBA_SYC_STATES_PREPARESHUTDOWN_ENTER_CRITICAL_SECTION(X) rba_BswSrv_GetLockCommon()
#define RBA_SYC_STATES_PREPARESHUTDOWN_LEAVE_CRITICAL_SECTION(X) rba_BswSrv_ReleaseLockCommon()

#define       RBA_SYC_SHUTDOWNSERVICES_ENTER_CRITICAL_SECTION(X) rba_BswSrv_GetLockCommon()
#define       RBA_SYC_SHUTDOWNSERVICES_LEAVE_CRITICAL_SECTION(X) rba_BswSrv_ReleaseLockCommon()

#define             RBA_SYC_ECUOFFTIME_ENTER_CRITICAL_SECTION(X) rba_BswSrv_GetLockCommon()
#define             RBA_SYC_ECUOFFTIME_LEAVE_CRITICAL_SECTION(X) rba_BswSrv_ReleaseLockCommon()

#define            RBA_SYC_WAKEUPTIMER_ENTER_CRITICAL_SECTION(X) rba_BswSrv_GetLockCommon()
#define            RBA_SYC_WAKEUPTIMER_LEAVE_CRITICAL_SECTION(X) rba_BswSrv_ReleaseLockCommon()

#define                   RBA_SYC_USER_ENTER_CRITICAL_SECTION(X) rba_BswSrv_GetLockCommon()
#define                   RBA_SYC_USER_LEAVE_CRITICAL_SECTION(X) rba_BswSrv_ReleaseLockCommon()

#define      RBA_SYC_POWERUNDERVOLATGE_ENTER_CRITICAL_SECTION(X) rba_BswSrv_GetLockCommon()
#define      RBA_SYC_POWERUNDERVOLATGE_LEAVE_CRITICAL_SECTION(X) rba_BswSrv_ReleaseLockCommon()


//Definition of a Function-Null-Pointer
#include "Std_Types.h"
#define RBA_SYC_FCN_NULL_PTR_B_V ((boolean (*)())NULL_PTR)


#endif /* RBA_SYC_CFG_SCHM_H_ */

/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* 14.03.00_COMMON; 0     14.03.2014 PBR4KOR
*   MDG1 BSW 14.03 Delivery
* 
* 13.11.00_COMMON; 0     25.11.2013 PBR4KOR
*   GIT Synchronization:
*   Tag: BASD_TRANSFER_13.11.00_2
*   SHA1 Id:  d8b8512618fd76bae32fb38cbf616f5e1114d6e2
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name______:rba_SyC_Cfg_SchM$
**********************************************************************************************************************
</BASDKey>*/
