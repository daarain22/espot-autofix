/*<RBHead>
*************************************************************************
* *
* ROBERT BOSCH GMBH *
* STUTTGART *
* *
* Alle Rechte vorbehalten - All rights reserved *
* *
*************************************************************************
*************************************************************************
* Administrative Information (automatically filled in by eASEE) *
*************************************************************************
*
* $Filename__:$
*
* $Author____:$
*
* $Function__:$
*
*************************************************************************
* $Domain____:$
* $User______:$
* $Date______:$
* $Class_____:$
* $Name______:$
* $Variant___:$
* $Revision__:$
* $Type______:$
* $State_____:$
* $Generated_:$
*************************************************************************
*
* $UniqueName:$
* $Component_:$
*
*
*************************************************************************
* List Of Changes
*
* $History$
*
*************************************************************************
</RBHead>*/
#ifndef _RBPTCEL_LOCKING_H
#define _RBPTCEL_LOCKING_H

#include "rba_BswSrv.h"

/* Legacy API's for migration from MEDC17 to MDG1 */
#define Cpu_ResumeInt       rba_BswSrv_ReleaseLockCommon
#define Cpu_SuspendInt      rba_BswSrv_GetLockCommon
#define STD_RESUME_INTERRUPTS     Cpu_ResumeInt();
#define STD_SUSPEND_INTERRUPTS    Cpu_SuspendInt();
#define Cpu_DisableInt()          Cpu_SuspendInt()
#define Cpu_EnableInt()           Cpu_ResumeInt()

/* First proposal for implementation - shall be deleted after final dicision
#define RBPTCEL_ACQUIRE_LOCK      Cpu_SuspendInt();          
#define RBPTCEL_RELEASE_LOCK      Cpu_ResumeInt();
*/
/* new APIs for Multicore locking */
LOCAL_INLINE void RBPtCel_AcquireLock(void) { rba_BswSrv_GetLockCommon(); }
LOCAL_INLINE void RBPtCel_ReleaseLock(void) { rba_BswSrv_ReleaseLockCommon(); }


#endif /* _RBPTCEL_LOCKING_H */
