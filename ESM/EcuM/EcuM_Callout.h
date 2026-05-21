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
* $Namespace_:\Comp\EcuM$
* $Class_____:H$
* $Name______:EcuM_Callout$
* $Variant___:AR40.6.1.0$
* $Revision__:0$
* $History___:
* 
* AR40.6.1.0; 0     29.04.2015 RMU9COB
*   CSCRM00636819_ImplementationOfEcuMGoHalt
* 
* AR40.4.0.0; 9     10.01.2014 KEL1COB
*   Warnings removed -merging from AR40.4.0.0_CSCRM00594498
* 
* AR40.4.0.0; 8     07.01.2014 RMU9COB
*   CSCRM00571430_EcuM Common Developement For Review.
* 
* AR40.4.0.0; 7     03.01.2014 KEL1COB
*   CSCRM00602276 : Naming conflict.
* 
* AR40.4.0.0; 6     03.01.2014 RRJ2COB
*   CSCRM00536533:SLEEP PHASE_Review  Findings Fixed
* 
* AR40.4.0.0; 5     30.12.2013 RRJ2COB
*   CSCRM00536533:Sleep phase_Review Findings From Kelna_Corrected
* 
* AR40.4.0.0; 4     20.12.2013 RRJ2COB
*   CSCRM00536533:Sleep phase_ReviewPoints Updated
* 
* AR40.4.0.0; 3     03.12.2013 RRJ2COB
*   CSCRM00536533:Sleep phase_For Review
* 
* AR40.4.0.0; 2     21.11.2013 JNA5COB
*   CSCRM00589391:OffPreOS behaviour of EcuM
* 
* AR40.4.0.0; 1     20.08.2013 JNA5COB
*   CSCRM00523739:Review points updated
* 
* $
**********************************************************************************************************************
    CONTAINS CALLBACK/CALLOUT FUNCTION PROTOTYPES
    ALL DECLARATIONS NECESSARY TO INTERACT WITH CALLBACKS AND CALLOUTS OF ECUM MODULE
        - dont put any datatype declaration here if not used by this file. Put in EcuM.h</BASDKey>
***********************************************************************************************************************/

/* PRQA S 850 EOF */
/*MISRA RULE 19.8 VIOLATION: ECUM_CODE, ECUM_APPL_CODE, ECUM_CALLOUT_CODE, etc. is not defined. This is to be defined in Compiler_Cfg.h by integrator */

#ifndef ECUM_CALLOUT_H
#define ECUM_CALLOUT_H

/**************************************************************************************************/
/* Preprocessor includes                                                                          */
/**************************************************************************************************/
#include "EcuM_Generated_Types.h"
#include "EcuM_Types.h" /* Required for EcuM exported types */
#include "EcuM_PBcfg.h" /* Required for EcuM post build structures */

/**************************************************************************************************/
/* ALL DECLARATIONS NECESSARY TO INTERACT WITH CALLBACKS AND CALLOUTS OF ECUM MODULE                                                                          */
/**************************************************************************************************/
#define ECUM_START_SEC_CALLOUT_CODE
#include "EcuM_Cfg_MemMap.h"

/*************************************************************************************************
 CALLOUT FUNCTION PROTOTYPES
*************************************************************************************************/

extern FUNC( void, ECUM_CALLOUT_CODE ) EcuM_ErrorHook( uint16 reason );

extern FUNC( void , ECUM_CALLOUT_CODE ) EcuM_AL_SetProgrammableInterrupts( void );

extern FUNC( void , ECUM_CALLOUT_CODE ) EcuM_AL_DriverInitZero( void );

extern FUNC( void , ECUM_CALLOUT_CODE ) EcuM_AL_DriverInitOne( const EcuM_ConfigType * ConfigPtr );

extern FUNC (void , ECUM_CALLOUT_CODE ) EcuM_AL_DriverRestart ( const EcuM_ConfigType * ConfigPtr );

extern FUNC( const EcuM_ConfigType *, ECUM_CALLOUT_CODE ) EcuM_DeterminePbConfiguration( void );

extern FUNC( void , ECUM_CALLOUT_CODE ) EcuM_OnGoOffOne( void );

extern FUNC( void , ECUM_CALLOUT_CODE ) EcuM_OnGoOffTwo( void );

extern FUNC( void , ECUM_CALLOUT_CODE ) EcuM_AL_SwitchOff( void );

extern FUNC( void, ECUM_CALLOUT_CODE ) EcuM_AL_Reset( EcuM_ResetType reset );

extern FUNC( void, ECUM_CALLOUT_CODE ) EcuM_StartWakeupSources( EcuM_WakeupSourceType wakeupSource );

extern FUNC( void, ECUM_CALLOUT_CODE ) EcuM_StopWakeupSources( EcuM_WakeupSourceType wakeupSource );

#if ECUM_SLEEP_SUPPORT_ENABLE

extern FUNC( void, ECUM_CALLOUT_CODE ) EcuM_SleepActivity ( void );

extern FUNC( void, ECUM_CALLOUT_CODE ) EcuM_EnableWakeupSources ( EcuM_WakeupSourceType wakeupSource );

extern FUNC( void, ECUM_CALLOUT_CODE ) EcuM_DisableWakeupSources ( EcuM_WakeupSourceType wakeupSource );

extern FUNC( uint8, ECUM_CALLOUT_CODE )EcuM_CheckRamHash (void);

extern FUNC( void, ECUM_CALLOUT_CODE ) EcuM_GenerateRamHash(void);
#endif
extern FUNC( void, ECUM_CALLOUT_CODE ) EcuM_CheckValidation( EcuM_WakeupSourceType wakeupSource );

extern FUNC( void , ECUM_CALLOUT_CODE ) EcuM_SwitchOsAppMode( void );
#define ECUM_STOP_SEC_CALLOUT_CODE
#include "EcuM_Cfg_MemMap.h"

#endif /*ECUM_CALLOUT_H*/

