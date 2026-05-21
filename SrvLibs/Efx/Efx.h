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
 * $Namespace_:\Comp\Efx$
 * $Class_____:H$
 * $Name______:Efx$
 * $Variant___:AR40.10.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/


#ifndef EFX_H
#define EFX_H


/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
 */
#include "Std_Types.h"
#include "Efx_Types.h"
#include "Mfx.h"
#include "Efx_Cfg.h"

/* Patch to support the old name of the interface. Change of Efx_Prv_RampCalcSwitch in Rev3 SWS.
   Autosar service name is different to expected name. */
#define Efx_RampCalcSwitch_s32 Efx_RampCalcSwitch

/* Patch to support the old name of the interface. Change of Efx_Moving_Average to Efx_MovingAverage in AR41Rev2 SWS.
This patch will be removed in a major release. */
#define Efx_Moving_Average_s32_s32 Efx_MovingAverage_s32_s32

/* Patch to support the old name of the interface. Change of Efx_Moving_Average to Efx_MovingAverage in AR41Rev2 SWS.
This patch will be removed in a major release. */
#define Efx_Moving_Average_s16_s16 Efx_MovingAverage_s16_s16

/* Patch to support the old name of the interface. Change of Efx_PCalc in Rev3 SWS.
   Autosar service name is different to expected name. */
#define Efx_PCalc_s32 Efx_PCalc

/* Patch to support the old name of the interface. Change of Efx_CtrlSetLimit in Rev3 SWS.
   Autosar service name is different to expected name. */
#define Efx_CtrlSetLimit Efx_CtrlSetLimits

/* Patch to speed up the run of QAC tool */
#if (!defined(__QACDF__) || (defined(__QACDF__) && defined(__SRVLIBS__)))

#include "Efx_Limit_Inl.h"
#if ((EFX_CFG_OPTIMIZATION == EFX_CFG_TCCOMMON) || (EFX_CFG_OPTIMIZATION == EFX_CFG_TC27XX))
    #include "rba_EfxTCCommon_Limit_Inl.h"
#endif
#if (EFX_CFG_OPTIMIZATION == EFX_CFG_MPCCOMMON)
    #include "rba_EfxMPCCommon_Limit_Inl.h"
#endif
#if (EFX_CFG_OPTIMIZATION == EFX_CFG_MPCCUT2)
    #include "rba_EfxMPCCut2_Limit_Inl.h"
#endif
#include "Efx_Add_Inl.h"
#include "Efx_Div_Inl.h"
#if ((EFX_CFG_OPTIMIZATION == EFX_CFG_TCCOMMON) || (EFX_CFG_OPTIMIZATION == EFX_CFG_TC27XX))
    #include "rba_EfxTCCommon_Div_Inl.h"
#endif
#if (EFX_CFG_OPTIMIZATION == EFX_CFG_MPCCOMMON)
    #include "rba_EfxMPCCommon_Div_Inl.h"
#endif
#if (EFX_CFG_OPTIMIZATION == EFX_CFG_MPCCUT2)
    #include "rba_EfxMPCCut2_Div_Inl.h"
#endif
#include "Efx_Mul_Inl.h"
#include "Efx_Filter_Inl.h"
#include "Efx_Control_Inl.h"
#if ((EFX_CFG_OPTIMIZATION == EFX_CFG_TCCOMMON) || (EFX_CFG_OPTIMIZATION == EFX_CFG_TC27XX))
    #include "rba_EfxTCCommon_Control_Inl.h"
#endif
#if (EFX_CFG_OPTIMIZATION == EFX_CFG_MPCCOMMON)
    #include "rba_EfxMPCCommon_Control_Inl.h"
#endif
#if (EFX_CFG_OPTIMIZATION == EFX_CFG_MPCCUT2)
    #include "rba_EfxMPCCut2_Control_Inl.h"
#endif
#include "Efx_Controller_Inl.h"
#if ((EFX_CFG_OPTIMIZATION == EFX_CFG_TCCOMMON) || (EFX_CFG_OPTIMIZATION == EFX_CFG_TC27XX))
    #include "rba_EfxTCCommon_Controller_Inl.h"
#endif
#include "Efx_Stat_Inl.h"
#if ((EFX_CFG_OPTIMIZATION == EFX_CFG_TCCOMMON) || (EFX_CFG_OPTIMIZATION == EFX_CFG_TC27XX))
    #include "rba_EfxTCCommon_Stat_Inl.h"
#endif
#if ((EFX_CFG_OPTIMIZATION == EFX_CFG_MPCCOMMON) || (EFX_CFG_OPTIMIZATION == EFX_CFG_MPCCUT2))
    #include "rba_EfxMPCCommon_Stat_Inl.h"
#endif
#include "Efx_Trig_Inl.h"

#endif


/*
 **********************************************************************************************************************
 * Module Version Information
 **********************************************************************************************************************
 */
#define EFX_MODULE_ID                   208
#define EFX_VENDOR_ID                   6
#define EFX_SW_MAJOR_VERSION            10
#define EFX_SW_MINOR_VERSION            0
#define EFX_SW_PATCH_VERSION            0
#define EFX_AR_RELEASE_MAJOR_VERSION    4
#define EFX_AR_RELEASE_MINOR_VERSION    0
#define EFX_AR_RELEASE_REVISION_VERSION 3


/*
 **********************************************************************************************************************
 * GetVersionInfo
 **********************************************************************************************************************
 */
#if (EFX_VERSIONINFOAPI == STD_ON)
    #define EFX_START_SEC_CODE
    #include "Efx_MemMap.h"
    extern void Efx_GetVersionInfo(Std_VersionInfoType* versionInfo);
    #define EFX_STOP_SEC_CODE
    #include "Efx_MemMap.h"
#endif


/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.10.0.0; 0     26.07.2015 NDI1COB
 *   Updated for MISRA 2012 warnings
 * 
 * AR40.9.1.0; 1     29.04.2015 NDI1COB
 *   SW_MINOR_VERSION updated
 * 
 * AR40.9.1.0; 0     02.04.2015 MRE1COB
 *   Patch for CChecker run
 * 
 * AR40.9.0.0; 0     27.01.2015 MRE1COB
 *   Version updated
 * 
 * AR40.8.1.0; 0     28.08.2014 MRE1COB
 *   GetVersionInfo Updated
 * 
 * AR40.8.0.0; 0     23.07.2014 MRE1COB
 *   SW Version Updated
 * 
 * AR40.7.0.0; 0     15.01.2014 MRE1COB
 *   Cut2 Controller Modifications
 * 
 * AR40.5.0.0; 0     14.12.2012 VKA2FE
 *   Extended Fixed Point Routines Library
 * 
 * AR40.4.0.0; 0     29.06.2012 AFL8FE
 *   Extended Fixed Point Routines Library
 * 
 * AR40.2.0.0; 0     09.08.2011 VKA2FE
 *   Extended Fixed Point Routines Library
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:Efx$
 **********************************************************************************************************************
</BASDKey>*/

/* EFX_H */
#endif
