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
 * $Namespace_:\Comp\Mfl$
 * $Class_____:H$
 * $Name______:Mfl$
 * $Variant___:AR40.10.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/


#ifndef MFL_H
#define MFL_H


/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
 */
#include "Std_Types.h"
#include "Mfl_Types.h"
#include "Mfl_Cfg.h"

/* Patch to support the old name of the interface. Change of Mfl_ArcSin_f32 in Rev3 SWS.
   Autosar service name is different to expected name. */
#define  Mfl_arcSin_f32 Mfl_ArcSin_f32

/* Patch to support the old name of the interface. Change of Mfl_ArcCos_f32 in Rev3 SWS.
   Autosar service name is different to expected name. */
#define  Mfl_arcCos_f32 Mfl_ArcCos_f32

/* Patch to support the old name of the interface. Change of Mfl_ArcTan_f32 in Rev3 SWS.
   Autosar service name is different to expected name. */
#define  Mfl_arcTan_f32 Mfl_ArcTan_f32

/* Patch to support the old name of the interface. Change of Mfl_ArcTan2_f32 in Rev3 SWS.
   Autosar service name is different to expected name. */
#define  Mfl_arcTan2_f32 Mfl_ArcTan2_f32

/* Patch to support the old name of the interface. Change of Mfl_CtrlSetLimit in Rev3 SWS.
   Autosar service name is different to expected name. */
#define Mfl_CtrlSetLimits Mfl_CtrlSetLimit

/* Patch to support the old name of the interface. Change of Mfl_DebounceSetParam in Rev3 SWS.
   Autosar service name is different to expected name. */
#define  Mfl_DebounceSetparam Mfl_DebounceSetParam

/* Patch to support the old name of the interface. Change of Mfl_RampCalcSwitch in Rev3 SWS.
   Autosar service name is different to expected name. */
#define  Mfl_RampCalcSwitch_f32 Mfl_RampCalcSwitch

/* Patch to support the old name of the interface. Change of Mfl_ArrayAverage_f32_f32 in Rev3 SWS.
   Autosar service name is different to expected name. */
#define  Mfl_Array_Average_f32_f32 Mfl_ArrayAverage_f32_f32

/* Patch to speed up the run of QAC tool */
#if (!defined(__QACDF__) || (defined(__QACDF__) && defined(__SRVLIBS__)))

#include "Mfl_Control_Inl.h"
#include "Mfl_Controller_Inl.h"
#include "Mfl_Stat_Inl.h"
#include "Mfl_Limit_Inl.h"
#include "Mfl_Trig_Inl.h"

#endif


/*
 **********************************************************************************************************************
 * Module Version Information
 **********************************************************************************************************************
 */
#define MFL_MODULE_ID                   210
#define MFL_VENDOR_ID                   6
#define MFL_SW_MAJOR_VERSION            10
#define MFL_SW_MINOR_VERSION            0
#define MFL_SW_PATCH_VERSION            0
#define MFL_AR_RELEASE_MAJOR_VERSION    4
#define MFL_AR_RELEASE_MINOR_VERSION    0
#define MFL_AR_RELEASE_REVISION_VERSION 3


/*
 **********************************************************************************************************************
 * GetVersionInfo
 **********************************************************************************************************************
 */
#if (MFL_VERSIONINFOAPI == STD_ON)
    #define MFL_START_SEC_CODE
    #include "Mfl_MemMap.h"
    extern void Mfl_GetVersionInfo(Std_VersionInfoType* versionInfo);
    #define MFL_STOP_SEC_CODE
    #include "Mfl_MemMap.h"
#endif


/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.10.0.0; 0     26.07.2015 NDI1COB
 *   SW VERSION updated
 * 
 * AR40.9.1.0; 1     29.04.2015 NDI1COB
 *   SW_MINOR_VERSION updated
 * 
 * AR40.9.1.0; 0     02.04.2015 MRE1COB
 *   Patch for CChecker run
 * 
 * AR40.9.0.0; 0     27.01.2015 MRE1COB
 *   VersionUpdated
 * 
 * AR40.8.3.0; 0     27.10.2014 MRE1COB
 *   Software Version Updated
 * 
 * AR40.8.0.0; 0     23.07.2014 MRE1COB
 *   SW Version Updated
 * 
 * AR40.7.0.0; 1     15.01.2014 MRE1COB
 *   Software Version Updated
 * 
 * AR40.7.0.0; 0     24.12.2013 MRE1COB
 *   CSCRM00604365
 * 
 * AR40.5.0.0; 0     14.12.2012 VKA2FE
 *   Floating Point Math Routines Library
 * 
 * AR40.4.0.0; 0     29.06.2012 VKA2FE
 *   Floating Point Math Routines Library
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:Mfl$
 **********************************************************************************************************************
</BASDKey>*/

/* MFL_H */
#endif
