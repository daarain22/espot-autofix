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
* $Namespace_:\Comp\rba_EcuM$
* $Class_____:H$
* $Name______:rba_EcuM_FixedCompatibility$
* $Variant___:AR40.4.0.0$
* $Revision__:0$
* $History___:
* 
* AR40.4.0.0; 0     07.08.2013 JNA5COB
*   CSCRM00523739: [ESM] Provide a MemMap header for each COMP (AR4.0.x)
* 
* AR40.1.0.0; 2     21.06.2013 JNA5COB
*   CSCRM00528276: Review points updated - EI100332FOR0140
* 
* AR40.1.0.0; 1     18.06.2013 JNA5COB
*   CSCRM00528276: Review points updated
* 
* AR40.1.0.0; 0     05.06.2013 JNA5COB
*   Initial version
* 
* $
**********************************************************************************************************************

 ***************************************************************************************************
 </BASDKey>*/

/* PRQA S 850 EOF */
/*MISRA RULE 19.8 VIOLATION: RBA_ECUM_CODE, RBA_ECUM_APPL_CODE, RBA_ECUM_CALLOUT_CODE, etc. is not defined.
 * This is to be defined in Compiler_Cfg.h by integrator */

#ifndef RBA_ECUM_FIXEDCOMPATIBILITY_H
#define RBA_ECUM_FIXEDCOMPATIBILITY_H

/**************************************************************************************************/
/* Preprocessor includes                                                                          */
/**************************************************************************************************/

/*****************************************************************************************************
*                                   Includes
*****************************************************************************************************/


#include "rba_EcuM_FixedCompatibility_Types.h"
#include "rba_EcuM_FixedCompatibility_Cfg.h"
#include "rba_EcuM_FixedCompatibility_Version.h"

/***************************************************************************************************
 * Fix Type declarations
 ***************************************************************************************************/

/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************/



/***************************************************************************************************
 * Function Prototypes
 ***************************************************************************************************/

#define RBA_ECUM_START_SEC_CODE
#include "rba_EcuM_Cfg_MemMap.h"

extern FUNC(Std_ReturnType, RBA_ECUM_CODE) EcuM_RequestRUN(rba_EcuM_UserType user);
extern FUNC(Std_ReturnType, RBA_ECUM_CODE) EcuM_ReleaseRUN(rba_EcuM_UserType user);
extern FUNC(Std_ReturnType, RBA_ECUM_CODE) EcuM_RequestPOST_RUN(rba_EcuM_UserType user);
extern FUNC(Std_ReturnType, RBA_ECUM_CODE) EcuM_ReleasePOST_RUN(rba_EcuM_UserType user);
extern FUNC(void, RBA_ECUM_CODE) EcuM_KillAllRUNRequests( void );
extern FUNC(void, RBA_ECUM_CODE) rba_EcuM_GetVersionInfo (Std_VersionInfoType * versioninfo);
extern FUNC(void, RBA_ECUM_CODE) rba_EcuM_MainFunction(void);

#define RBA_ECUM_STOP_SEC_CODE
#include "rba_EcuM_Cfg_MemMap.h"

#endif /*RBA_ECUM_FIXEDCOMPATIBILITY_H*/

/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name______:rba_EcuM_FixedCompatibility$
**********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.4.0.0; 0     07.08.2013 JNA5COB
*   CSCRM00523739: [ESM] Provide a MemMap header for each COMP (AR4.0.x)
* 
* AR40.1.0.0; 2     21.06.2013 JNA5COB
*   CSCRM00528276: Review points updated - EI100332FOR0140
* 
* AR40.1.0.0; 1     18.06.2013 JNA5COB
*   CSCRM00528276: Review points updated
* 
* AR40.1.0.0; 0     05.06.2013 JNA5COB
*   Initial version
* 
* $
**********************************************************************************************************************
</BASDKey>*/




