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
* $Name______:SchM_Dcm$
* $Variant___:13.03.00_JDP4_BGA_416$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/


#ifndef __SCHM_DCM_H__
#define __SCHM_DCM_H__

#include "rba_BswSrv.h"

/* The integrator shall implement the particular services SchM_Enter and SchM_Exit.  */
#undef __E_TARTYP_H
#define __use64integers__

#define DCM_RESOURCE   0x00u
#define DCM_RESOURCE_1 0x01u

#define SchM_Enter_DCM(DCM_RESOURCE)     rba_BswSrv_GetLockCommon()
#define SchM_Exit_DCM(DCM_RESOURCE)      rba_BswSrv_ReleaseLockCommon()

// #define SchM_Enter_Dcm_ExclusiveArea_0()   rba_BswSrv_GetLockCommon()
// #define SchM_Exit_Dcm_ExclusiveArea_0()    rba_BswSrv_ReleaseLockCommon()

#define SchM_Enter_Dcm_ExclusiveArea_1()   rba_BswSrv_GetLockCommon()
#define SchM_Exit_Dcm_ExclusiveArea_1()    rba_BswSrv_ReleaseLockCommon()

#endif /* __SCHM_DCM_H__ */
