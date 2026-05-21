/*<BASDKey>
******************************************************************************************************************
*
* COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
******************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\EcuM$
* $Class_____:H$
* $Name______:EcuM_Types$
* $Variant___:AR40.6.1.0$
* $Revision__:0$
* $History___:
* 
* AR40.6.1.0; 0     29.04.2015 RMU9COB
*   CSCRM00636819_ImplementationOfEcuMGoHalt
* 
* AR40.5.1.0; 0     15.10.2014 RRJ2COB
*    CSCRM00636797:EcuM Auto Id Generation
* 
* AR40.4.0.0; 0     07.01.2014 RMU9COB
*   CSCRM00571430_EcuM Common Developement_Review Points Updated.
* 
* AR40.3.0.0; 2     07.01.2014 RMU9COB
*   CSCRM00571430_EcuM Common Developement For Review.
* 
* AR40.3.0.0; 1     23.05.2013 GNE1COB
*    CSCRM00528272:Modified after Review
* 
* AR40.3.0.0; 0     16.05.2013 GNE1COB
*   CSCRM00528272:Robert Bosch specific addons made "Code Stripper" tool 
*   compatible to support COMASSO
* 
* AR40.1.1.0; 0     17.10.2012 RRJ2COB
*   EcuM_Wakeup Requirements
* 
* AR40.1.0.0; 1     09.07.2012 KEL1COB
*   NvM Changes
* 
* AR40.1.0.0; 0     08.06.2012 KEL1COB
*   Initial
* 
* $
******************************************************************************************************************
</BASDKey>*/
#ifndef ECUM_TYPES_H
#define ECUM_TYPES_H
/**************************************************************************************************/
/* Preprocessor includes                                                                          */
/**************************************************************************************************/

#include "Rte_EcuM_Type.h" /*Require for ecuM Types common to both BSW's and Application SWC's*/

#include "Std_Types.h"
#if (!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION) || (STD_TYPES_AR_RELEASE_MAJOR_VERSION != 4))
#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(STD_TYPES_AR_RELEASE_MINOR_VERSION) || (STD_TYPES_AR_RELEASE_MINOR_VERSION != 0))
#error “AUTOSAR minor version undefined or mismatched“
#endif

/*
**************************************************************************************************
* Generated type declarations
**************************************************************************************************
*/

typedef uint32      EcuM_WakeupSourceType;
typedef uint8   	EcuM_ResetType;
typedef uint8       EcuM_WakeupStatusType;

typedef struct
{
    EcuM_StateType  ShutdownTarget;
    uint8   mode;
} EcuM_ShutdownTargetType;

typedef struct
{
    uint8 isValid; /*this is used to check if the stack is empty*/
    EcuM_ShutdownCauseType  cause;
    EcuM_ShutdownTargetType target;
    uint32  time;
} EcuM_Rb_dataShutdownInfo_t;




#endif /*ECUM_TYPES_H*/



