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
 * $Namespace_:\Comp\Mfx$
 * $Class_____:H$
 * $Name______:Mfx$
 * $Variant___:AR40.10.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/


#ifndef MFX_H
#define MFX_H


/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
 */
#include "Std_Types.h"
#include "Mfx_Types.h"
#include "Mfx_Cfg.h"

/* Patch to speed up the run of QAC tool */
#if (!defined(__QACDF__) || (defined(__QACDF__) && defined(__SRVLIBS__)))

#include "Mfx_Limit_Inl.h"
#include "Mfx_Stat_Inl.h"
#if ((MFX_CFG_OPTIMIZATION == MFX_CFG_TCCOMMON) || (MFX_CFG_OPTIMIZATION == MFX_CFG_TC27XX))
    #include "rba_MfxTCCommon_Stat_Inl.h"
#endif
#if ((MFX_CFG_OPTIMIZATION == MFX_CFG_MPCCOMMON) || (MFX_CFG_OPTIMIZATION == MFX_CFG_MPCCUT2))
    #include "rba_MfxMPCCommon_Stat_Inl.h"
#endif
#if (MFX_CFG_OPTIMIZATION == MFX_CFG_MPCCUT2)
    #include "rba_MfxMPCCut2_Stat_Inl.h"
#endif
#include "Mfx_Add_Inl.h"
#if ((MFX_CFG_OPTIMIZATION == MFX_CFG_TCCOMMON) || (MFX_CFG_OPTIMIZATION == MFX_CFG_TC27XX))
    #include "rba_MfxTCCommon_Add_Inl.h"
#endif
#if ((MFX_CFG_OPTIMIZATION == MFX_CFG_MPCCOMMON) || (MFX_CFG_OPTIMIZATION == MFX_CFG_MPCCUT2))
    #include "rba_MfxMPCCommon_Add_Inl.h"
#endif
#if (MFX_CFG_OPTIMIZATION == MFX_CFG_MPCCUT2)
    #include "rba_MfxMPCCut2_Add_Inl.h"
#endif
#include "Mfx_Div_Inl.h"
#if ((MFX_CFG_OPTIMIZATION == MFX_CFG_TCCOMMON) || (MFX_CFG_OPTIMIZATION == MFX_CFG_TC27XX))
    #include "rba_MfxTCCommon_Div_Inl.h"
#endif
#if (MFX_CFG_OPTIMIZATION == MFX_CFG_TC27XX)
    #include "rba_MfxTC27xx_Div_Inl.h"
#endif
#if (MFX_CFG_OPTIMIZATION == MFX_CFG_MPCCOMMON)
    #include "rba_MfxMPCCommon_Div_Inl.h"
#endif
#if (MFX_CFG_OPTIMIZATION == MFX_CFG_MPCCUT2)
    #include "rba_MfxMPCCut2_Div_Inl.h"
#endif
#include "Mfx_Mul_Inl.h"
#if ((MFX_CFG_OPTIMIZATION == MFX_CFG_TCCOMMON) || (MFX_CFG_OPTIMIZATION == MFX_CFG_TC27XX))
    #include "rba_MfxTCCommon_Mul_Inl.h"
#endif
#if ((MFX_CFG_OPTIMIZATION == MFX_CFG_MPCCOMMON) || (MFX_CFG_OPTIMIZATION == MFX_CFG_MPCCUT2))
    #include "rba_MfxMPCCommon_Mul_Inl.h"
#endif
#if (MFX_CFG_OPTIMIZATION == MFX_CFG_MPCCUT2)
    #include "rba_MfxMPCCut2_Mul_Inl.h"
#endif
#include "Mfx_Sub_Inl.h"
#if ((MFX_CFG_OPTIMIZATION == MFX_CFG_TCCOMMON) || (MFX_CFG_OPTIMIZATION == MFX_CFG_TC27XX))
    #include "rba_MfxTCCommon_Sub_Inl.h"
#endif
#if ((MFX_CFG_OPTIMIZATION == MFX_CFG_MPCCOMMON) || (MFX_CFG_OPTIMIZATION == MFX_CFG_MPCCUT2))
    #include "rba_MfxMPCCommon_Sub_Inl.h"
#endif
#if (MFX_CFG_OPTIMIZATION == MFX_CFG_MPCCUT2)
    #include "rba_MfxMPCCut2_Sub_Inl.h"
#endif

#endif


/*
 **********************************************************************************************************************
 * Module Version Information
 **********************************************************************************************************************
 */
#define MFX_MODULE_ID                   211
#define MFX_VENDOR_ID                   6
#define MFX_SW_MAJOR_VERSION            10
#define MFX_SW_MINOR_VERSION            0
#define MFX_SW_PATCH_VERSION            0
#define MFX_AR_RELEASE_MAJOR_VERSION    4
#define MFX_AR_RELEASE_MINOR_VERSION    0
#define MFX_AR_RELEASE_REVISION_VERSION 3


/*
 **********************************************************************************************************************
 * GetVersionInfo
 **********************************************************************************************************************
 */
#if (MFX_VERSIONINFOAPI == STD_ON)
    #define MFX_START_SEC_CODE
    #include "Mfx_MemMap.h"
    extern void Mfx_GetVersionInfo(Std_VersionInfoType* versionInfo);
    #define MFX_STOP_SEC_CODE
    #include "Mfx_MemMap.h"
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
 * AR40.9.0.0; 0     28.01.2015 MRE1COB
 *   Version Update
 *   U suffix for macro
 * 
 * AR40.8.3.0; 0     27.10.2014 MRE1COB
 *   Software Revision Updated
 * 
 * AR40.8.0.0; 1     28.08.2014 MRE1COB
 *   getversionInfoUpdated
 * 
 * AR40.8.0.0; 0     23.07.2014 MRE1COB
 *   SW Version Updated
 * 
 * AR40.7.0.0; 0     15.01.2014 MRE1COB
 *   Review Comments Incorporated
 * 
 * AR40.5.0.0; 0     14.12.2012 VKA2FE
 *   Fixed Point Math Routines Library
 * 
 * AR40.4.0.0; 0     29.06.2012 VKA2FE
 *   Fixed Point Math Routines Library
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:Mfx$
 **********************************************************************************************************************
</BASDKey>*/

/* MFX_H */
#endif
