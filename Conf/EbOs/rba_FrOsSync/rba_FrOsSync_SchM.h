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
* $Namespace_:\Deliveries\DGS_MDG1$
* $Class_____:H$
* $Name______:rba_FrOsSync_SchM$
* $Variant___:13.11.00_COMMON$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#ifndef __RBA_FROSSYNC_SCHM_H_
#define __RBA_FROSSYNC_SCHM_H_

/** Includes **/
#include "rba_BswSrv.h"

/******************************************************************************/
/** Configuration of the project specific int lock                           **/
/******************************************************************************/
#define rba_FrOsSync_SuspendInt()     rba_BswSrv_SuspendCoreLocalInt()
#define rba_FrOsSync_ResumeInt()      rba_BswSrv_ResumeCoreLocalInt() 

/* CLOSE INCLUDE PROTECTION */
#endif

/* <BASDKey>
*********************************************************************************************************
* $History___:
* 
* 13.11.00_COMMON; 0     25.11.2013 PBR4KOR
*   GIT Synchronization:
*   Tag: BASD_TRANSFER_13.11.00_2
*   SHA1 Id:  d8b8512618fd76bae32fb38cbf616f5e1114d6e2
* 
* $
*********************************************************************************************************
</BASDKey>*/

